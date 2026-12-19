#!/usr/bin/env python3
# link_dbmcli.py — archive-per-group link with iterative undefined-symbol
# chasing: link, grep the source tree for each undefined symbol's defining TU,
# compile it (descinc), add to its group archive, relink. Report what's left.
import os, re, subprocess, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

ARCH = '/tmp/opencode/arch'
OUT = '/tmp/opencode/dbmcli'

def obj_for(relpath):
    if relpath.startswith('SAPDB/'):
        cand = os.path.join(descinc.OBJ_SAPDB, os.path.basename(relpath)[:-4] + '.o')
        return cand if os.path.isfile(cand) else None
    cand = os.path.join(descinc.OBJ_LEGACY, relpath.replace('/', '_')[:-4] + '.o')
    return cand if os.path.isfile(cand) else None

def build_archives(spec, have_obj, extras):
    """Archive per group. Kernel-only members (desc defines USE_KGS) are
    excluded from client targets like dbmcli — pulling them drags in the
    kernel global section (kgs) which only exists in the kernel build."""
    os.makedirs(ARCH, exist_ok=True)
    archives, direct, skipped = [], [], []
    for g in spec['group_order']:
        objs = []
        for t in spec['groups'].get(g, []):
            o = have_obj.get(t)
            if not o:
                continue
            info = spec['have'].get(t, {})
            if g != 'direct' and any('USE_KGS' in d for d in info.get('defines', [])):
                skipped.append(t)
                continue
            objs.append(o)
        if g == 'direct':
            direct = objs
            continue
        if not objs:
            continue
        a = os.path.join(ARCH, g + '.a')
        if os.path.exists(a):
            os.remove(a)
        subprocess.run(['ar', 'rcs', a] + objs, capture_output=True)
        archives.append(a)
    if extras:
        a = os.path.join(ARCH, '_chase.a')
        if os.path.exists(a):
            os.remove(a)
        subprocess.run(['ar', 'rcs', a] + extras, capture_output=True)
        archives.append(a)
    if skipped:
        print('kernel-only members excluded:', len(skipped))
    return direct, archives

def link(direct, archives, syslibs):
    r = subprocess.run(['g++', '-o', OUT] + direct +
                       ['-Wl,--start-group'] + archives + ['-Wl,--end-group'] +
                       syslibs + ['-lpthread', '-lrt', '-lm', '-lcrypt'],
                       capture_output=True, text=True, errors='ignore')
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    return r, undef

def chase_candidates(symbol):
    """Source files likely DEFINING `symbol` (class::method or plain).
    Files whose basename matches the class/function name come first — grep
    hits include call sites, which would otherwise shadow the definition.
    SAP sources write `Class :: method` with spaces, so match flexibly."""
    if '::' in symbol:
        cls, meth = symbol.split('::', 1)
        meth = meth.split('(')[0].strip()
        cls = cls.strip()
        pat = re.escape(cls) + r'\s*::\s*' + re.escape(meth)
        grep_args = ['-rlE', pat]
    else:
        cls = symbol.split('(')[0].strip()
        if len(cls) < 4:
            return []
        grep_args = ['-rlF', cls]
    r = subprocess.run(['grep'] + grep_args + [descinc.SRC, '--include=*.cpp',
                        '--include=*.c'], capture_output=True, text=True, errors='ignore')
    CUT = ('/Oms/', '/LVCSimulator/', '/CppSQL/', '/liveCache/', '/pc/', '/pr/',
           '/wd/', '/Studio/')
    hits = [h for h in r.stdout.splitlines()
            if not any(c in h for c in CUT) and 'Test' not in os.path.basename(h)]

    def rank(h):
        base = os.path.basename(h).rsplit('.', 1)[0]
        return 0 if base == cls else 1
    hits.sort(key=rank)
    return hits[:4]

def main():
    spec = json.load(open('/tmp/opencode/dbmcli_resolved.json'))
    have_obj = {}
    src2tok = {}
    for tok, info in spec['have'].items():
        src2tok[info['src']] = tok
        o = obj_for(info['src'])
        if o:
            have_obj[tok] = o
    # direct modules must exist as objects: compile any missing ones
    for tok in spec['groups'].get('direct', []):
        if tok in have_obj:
            continue
        info = spec['have'].get(tok)
        if not info:
            continue
        o, err = descinc.compile_tu(info['src'])
        if o:
            have_obj[tok] = o
        else:
            print('DIRECT FAIL', info['src'])
    extras = []
    direct, archives = build_archives(spec, have_obj, extras)
    print(f'pool: {len(have_obj)} objects, {len(archives)} archives')
    r, undef = link(direct, archives, spec['syslibs'])
    print('link round 0: rc=%d undefined=%d' % (r.returncode, len(undef)))
    compiled_for_chase = {}
    for round_i in range(1, 25):
        if not undef:
            break
        added = 0
        for sym in undef:
            if sym == 'main':
                continue  # comes from the spec's own main module; never chase
            tried = 0
            for cand in chase_candidates(sym):
                rel = os.path.relpath(cand, descinc.SRC)
                if rel in compiled_for_chase:
                    tried += 1
                    continue
                # skip kernel-only modules (USE_KGS): their deps (kgs) only
                # resolve inside the kernel target
                _, dl = descinc.tu_inc_def(rel)
                if any('USE_KGS' in d for d in dl):
                    tried += 1
                    continue
                o, err = descinc.compile_tu(rel)
                compiled_for_chase[rel] = (o, err)
                tried += 1
                if o:
                    tok = src2tok.get(rel)
                    if tok:
                        have_obj[tok] = o
                    else:
                        extras.append(o)
                    added += 1
                if tried >= 3:
                    break
        if not added:
            break
        direct, archives = build_archives(spec, have_obj, extras)
        r, undef = link(direct, archives, spec['syslibs'])
        print('link round %d: rc=%d undefined=%d (compiled %d new)' %
              (round_i, r.returncode, len(undef), added))
    print('FINAL: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:40]:
        print('  ', u)
    json.dump({'undefined': undef, 'chase': {k: bool(v[0]) for k, v in compiled_for_chase.items()}},
              open('/tmp/opencode/dbmcli_link_report.json', 'w'), indent=1)
    if os.path.isfile(OUT):
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))

main()
