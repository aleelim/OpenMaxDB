#!/usr/bin/env python3
# link_omx_util.py — utility-session client (M2d): omx_util.
# Direct: main + real protocol TUs (ven32/33/41/42, cons profile = SOCKETS).
# Iterative undefined-symbol chase (grep source tree, compile, relink).
import os, re, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

OUT = '/tmp/opencode/omx_util'
ARCH = '/tmp/opencode/arch'

DIRECT_TUS = [
    ('en/ven32.c', 'cons'),
    ('en/ven33.c', 'cons'),
    ('en/ven41.c', 'cons'),
    ('en/ven42.c', 'cons'),
    ('en/ven40.c', 'cons'),   # sqlerrs
    ('SAPDB/RunTime/System/RTESys_Time.c', 'cons'),   # RTESys_FillProtocolTimeStamp
]

SHIMS = [
    ('/tmp/opencode/shims/cons_kernel_fns.c', ['-DSOCKETS']),
]


SYSLIBS = ['-ldl', '-lpthread', '-lrt', '-lm', '-lcrypt']


def compile_main():
    out = '/tmp/opencode/linkobj/_omx_util_main.o'
    cmd = ['gcc', '-c', '/tmp/opencode/shims/omx_util_main.c', '-o', out] \
        + descinc.incdirs + ['-I' + descinc.SRC] + descinc.DEFS_BASE + ['-DSOCKETS']
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print('MAIN FAIL:', r.stderr[-2000:])
        sys.exit(1)
    return out


def compile_tu(rel, prof):
    o, err = descinc.compile_tu(rel, kernel_profile=prof)
    if not o:
        print('TU FAIL', rel, (err or '')[-1500:])
    return o


def references_kgs(obj):
    nm = subprocess.run(['nm', obj], capture_output=True, text=True, errors='ignore')
    return re.search(r'^\s*U kgs\s*$', nm.stdout, re.M) is not None


def link(direct, extras):
    archives = []
    if extras:
        a = os.path.join(ARCH, '_omx_chase.a')
        if os.path.exists(a):
            os.remove(a)
        subprocess.run(['ar', 'rcs', a] + extras, capture_output=True)
        archives.append(a)
    r = subprocess.run(['g++', '-o', OUT] + direct +
                       ['-Wl,--start-group'] + archives + ['-Wl,--end-group'] +
                       SYSLIBS, capture_output=True, text=True, errors='ignore')
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    return r, undef


def chase_candidates(symbol):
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
           '/wd/', '/Studio/', '/WebDAV/', '/Scripting/', '/DBanalyzer/',
           '/ContentStorage/', '/ls/', '/pa/', 'NTService', 'NTAWE', '/bw/',
           'livecachetypes.h', 'ilivecachesink')
    SKIP_BASE = getattr(descinc, 'CHASE_SKIP_BASENAMES', set()) | {'veo42_0', 'veo42_1', 'veo44_0'}
    hits = [h for h in r.stdout.splitlines()
            if not any(c in h for c in CUT)
            and not any(b in os.path.basename(h) for b in SKIP_BASE)
            and 'Test' not in os.path.basename(h)]

    def rank(h):
        base = os.path.basename(h).rsplit('.', 1)[0]
        if base == cls:
            return 0
        digits = re.findall(r'\d+', cls)
        if digits and any(d in base for d in digits if len(d) >= 2):
            return 1
        return 2
    hits.sort(key=rank)
    return hits[:4]


def main():
    direct = [compile_main()]
    for spath, extra in SHIMS:
        out = '/tmp/opencode/linkobj/_omx_' + os.path.basename(spath)[:-2] + '.o'
        cmd = ['gcc', '-c', spath, '-o', out] + descinc.incdirs + ['-I' + descinc.SRC] \
            + descinc.DEFS_BASE + extra
        r2 = subprocess.run(cmd, capture_output=True, text=True)
        if r2.returncode == 0:
            direct.append(out)
        else:
            print('SHIM FAIL', spath, r2.stderr[-600:])
    compiled = set()
    for rel, prof in DIRECT_TUS:
        o = compile_tu(rel, prof)
        if o and not references_kgs(o):
            direct.append(o)
            compiled.add(rel)

    extras = []
    r, undef = link(direct, extras)
    print('link round 0: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for round_i in range(1, 40):
        if not undef:
            break
        added = 0
        for sym in undef:
            if sym == 'main':
                continue
            tried = 0
            for cand in chase_candidates(sym):
                rel = os.path.relpath(cand, descinc.SRC)
                if rel in compiled:
                    tried += 1
                    continue
                _, dl = descinc.tu_inc_def(rel)
                if any('USE_KGS' in d for d in dl):
                    compiled.add(rel)
                    tried += 1
                    continue
                o = compile_tu(rel, 'cons')
                compiled.add(rel)
                tried += 1
                if o and not references_kgs(o):
                    extras.append(o)
                    added += 1
                if tried >= 4:
                    break
        if not added:
            break
        r, undef = link(direct, extras)
        print('link round %d: rc=%d undefined=%d (+%d)' % (round_i, r.returncode, len(undef), added))
    open('/tmp/opencode/omx_util_ld.log', 'w').write(r.stderr[-20000:])
    print('FINAL: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:30]:
        print('  ', u)
    if os.path.isfile(OUT):
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))


main()
