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
    """Archive per group. Members whose object references `kgs` (the kernel
    global section, only defined in the kernel build) are excluded from
    client targets like dbmcli — precise via nm, not by flag."""
    os.makedirs(ARCH, exist_ok=True)
    archives, direct, skipped = [], [], []
    for g in spec['group_order']:
        objs = []
        for t in spec['groups'].get(g, []):
            o = have_obj.get(t)
            if not o:
                continue
            if g != 'direct':
                nm = subprocess.run(['nm', o], capture_output=True, text=True, errors='ignore')
                if re.search(r'^\s*U kgs\s*$', nm.stdout, re.M):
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
        print('kgs-referencing members excluded:', len(skipped))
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
# dbmsrv/kernel-startup modules never belong in a client target; pa/ is the
# precompiler/ODBC layer (DWORD/WINDOWS types) — same for the others
    CUT = ('/Oms/', '/LVCSimulator/', '/CppSQL/', '/liveCache/', '/pc/', '/pr/',
           '/wd/', '/Studio/', '/WebDAV/', '/Scripting/', '/DBanalyzer/',
           '/ContentStorage/', '/ls/', '/pa/', 'NTService', 'NTAWE', '/bw/',
           'livecachetypes.h', 'ilivecachesink')
    SKIP_BASE = descinc.CHASE_SKIP_BASENAMES | {'veo42_0', 'veo42_1', 'veo44_0'}
    hits = [h for h in r.stdout.splitlines()
            if not any(c in h for c in CUT)
            and not any(b in os.path.basename(h) for b in SKIP_BASE)
            and 'Test' not in os.path.basename(h)]

    def rank(h):
        base = os.path.basename(h).rsplit('.', 1)[0]
        if base == cls:
            return 0
        # SAP naming: eo49*/en41* functions live in ven49/ven41x modules —
        # matching module number is a strong definition signal
        digits = re.findall(r'\d+', cls)
        if digits and any(d in base for d in digits if len(d) >= 2):
            return 1
        return 2
    hits.sort(key=rank)
    return hits[:4]

LZU_RE = re.compile(r'(Console/RTECons_|^eo/veo07\.|^eo/veo92\.|^en/ven92\.)')


def main():
    global OUT
    target = sys.argv[1] if len(sys.argv) > 1 else 'dbmcli'
    OUT = '/tmp/opencode/' + target

    spec = json.load(open('/tmp/opencode/%s_resolved.json' % target))
    src2tok = {info['src']: tok for tok, info in spec['have'].items()}
    have_obj = {}   # token -> obj (spec members, lazily compiled)
    extras = []     # chased objects outside the spec
    compiled = {}   # relpath -> (obj|None, stderr)

    def compile_and_store(rel):
        if rel in compiled:
            return compiled[rel][0]
        # 按 TU 覆盖: cons 的 RTECons_* 直读 KGS 布局, 需 KERNEL_LZU; 其余 client-profile
        if target == 'cons':
            prof = 'lzu' if LZU_RE.search(rel) else 'cons'
        else:
            prof = 'cons'  # dbmcli/dbmsrv: client+SOCKETS (sql23/43/en42 族在 #ifdef SOCKETS 内)
        o, err = descinc.compile_tu(rel, kernel_profile=prof)
        compiled[rel] = (o, err)
        if o and target != 'kernel' and not (target == 'cons' and LZU_RE.search(rel)):
            # 客户端目标: 引用 kgs 的对象 = 内核专属 TU (chase 误入内核依赖树,
            # 其自身未定义引用级联放大) — 弃用; 唯一豁免 = cons 的 RTECons_*
            # (shm 挂接客户端, kgs 定义由 shim 提供)
            nm = subprocess.run(['nm', o], capture_output=True, text=True, errors='ignore')
            if re.search(r'^\s*U kgs\s*$', nm.stdout, re.M):
                compiled[rel] = (None, 'references kgs (kernel-only)')
                return None
        if o:
            tok = src2tok.get(rel)
            if tok:
                have_obj[tok] = o
            else:
                extras.append(o)
        return o

    # 显式 shim TU (客户端共用: kgs 指针 / RTEBuildNumber+en81_dbname+htons 族 / 内核输出桩)
    COMMON_SHIMS = [
        ('/tmp/opencode/shims/cons_kgs.c', ['-DKERNEL_LZU']),
        ('/tmp/opencode/shims/cons_buildnumber.c', ['-DSOCKETS', '-DKERNEL_LZU']),
        ('/tmp/opencode/shims/cons_kernel_fns.c', ['-DSOCKETS']),
    ]
    for shim in COMMON_SHIMS:
        spath, extra = shim
        import descinc as _d
        # 直接用 gcc + incdirs
        cmd = ['gcc', '-c', spath, '-o', '/tmp/opencode/linkobj/_shim_' + os.path.basename(spath)[:-2] + '.o'] \
              + _d.incdirs + ['-I' + _d.SRC] + _d.DEFS_BASE + extra
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode == 0:
            extras.append('/tmp/opencode/linkobj/_shim_' + os.path.basename(spath)[:-2] + '.o')
            print('shim compiled:', spath)
        else:
            print('SHIM FAIL', spath, r.stderr[-400:])

    # direct modules first (they anchor the link)
    for tok in spec['groups'].get('direct', []):
        info = spec['have'].get(tok)
        if info:
            o = compile_and_store(info['src'])
            if o and 'RTECons_' not in info['src']:
                nm = subprocess.run(['nm', o], capture_output=True, text=True, errors='ignore')
                if re.search(r'^\s*U kgs\s*$', nm.stdout, re.M):
                    print('direct kgs-referencing member dropped:', info['src'])
                    o = None
            if not o:
                print('DIRECT FAIL', info['src'])
    direct, archives = build_archives(spec, have_obj, extras)
    print('pool start: %d direct objects, %d archives' % (len(have_obj), len(archives)))
    r, undef = link(direct, archives, spec['syslibs'])
    print('link round 0: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for round_i in range(1, 40):
        if not undef:
            break
        added = 0
        for sym in undef:
            if sym == 'main':
                continue  # comes from the spec's own main module; never chase
            tried = 0
            for cand in chase_candidates(sym):
                rel = os.path.relpath(cand, descinc.SRC)
                if rel in compiled:
                    tried += 1
                    continue
                # kernel-only TU (desc marks USE_KGS): cannot link in a client
                # target — its kgs/UKT dependencies don't exist client-side
                _, dl = descinc.tu_inc_def(rel)
                if any('USE_KGS' in d for d in dl):
                    compiled[rel] = (None, 'kernel-only (USE_KGS)')
                    tried += 1
                    continue
                o = compile_and_store(rel)
                tried += 1
                if o:
                    added += 1
                if tried >= 4:
                    break
        if not added:
            break
        direct, archives = build_archives(spec, have_obj, extras)
        r, undef = link(direct, archives, spec['syslibs'])
        print('link round %d: rc=%d undefined=%d (compiled %d new)' %
              (round_i, r.returncode, len(undef), added))
    open('/tmp/opencode/%s_ld.log' % target, 'w').write(r.stderr[-20000:])
    print('FINAL: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:40]:
        print('  ', u)
    json.dump({'undefined': undef,
               'compile_fail': sorted(k for k, v in compiled.items() if not v[0])},
              open('/tmp/opencode/%s_link_report.json' % target, 'w'), indent=1)
    if os.path.isfile(OUT):
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))

main()
