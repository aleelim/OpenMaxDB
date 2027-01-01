#!/usr/bin/env python3
# link_dbmcli.py — archive-per-group link with iterative undefined-symbol
# chasing: link, grep the source tree for each undefined symbol's defining TU,
# compile it (descinc), add to its group archive, relink. Report what's left.
import os, re, subprocess, sys, json, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

ARCH = '/tmp/opencode/arch_kernel'
OUT = '/tmp/opencode/kernel'

def obj_for(relpath):
    if relpath.startswith('SAPDB/'):
        cand = os.path.join(descinc.OBJ_SAPDB, os.path.basename(relpath)[:-4] + '.o')
        return cand if os.path.isfile(cand) else None
    cand = os.path.join(descinc.OBJ_LEGACY, relpath.replace('/', '_')[:-4] + '.o')
    return cand if os.path.isfile(cand) else None

def build_archives(spec, have_obj, extras):
    """Archive per group. For the KERNEL target everything links (kgs refs
    resolve here — the kernel defines the global section); only the cut
    liveCache group is dropped (REVIVAL §3)."""
    os.makedirs(ARCH, exist_ok=True)
    archives, direct = [], []
    for g in spec['group_order']:
        # liveCache 组在规格内且 TU 现已可编译 (迭代 79 shim), 不再排除
        objs = []
        for t in spec['groups'].get(g, []):
            o = have_obj.get(t)
            if o:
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
    # NOTE: the SAP ptoc test .org.c translations are NOT integrated for now —
    # their test objects reference ak-family functions (a05*/a06*) whose VDN
    # generation is pending, net-negative for the link. See integrate_orgc.py.
    return direct, archives

def link(direct, archives, syslibs):
    with open('/tmp/opencode/last_link_cmd.txt', 'w') as cf:
        cf.write(' '.join(direct + archives) + '\n')
    r = subprocess.run(['g++', '-o', OUT] + direct +
                       ['-Wl,--start-group'] + archives + ['-Wl,--end-group'] +
                       syslibs + ['-lpthread', '-lrt', '-lm', '-lcrypt', '-lncurses'],
                       capture_output=True, text=True, errors='ignore')
    with open('/tmp/opencode/last_ld_stderr.txt', 'w', errors='ignore') as lf:
        lf.write(r.stderr[-200000:])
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
    # liveCache/Oms 组在 kernel.shm 规格内 (22 模块) — 不再排除 (迭代 79)
    CUT = ('/LVCSimulator/', '/pc/', '/pr/',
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

VDN_OBJ_DIR = '/tmp/opencode/vdn_obj'

def build_vdn_inc():
    inc = ['-I/tmp/opencode/cc_shadow', '-I/tmp/opencode/genhdr',
           '-I/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src',
           '-I/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/SAPDB']
    for d in sorted(glob.glob('/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/*/')):
        b = d.rstrip('/').rsplit('/', 1)[-1]
        if b in ('MaxDB_DEV', 'SAPDB'):
            continue
        inc.append('-I' + d)
    inc.append('-I/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/sp')
    return inc

VDN_IDX = None

def vdn_for_symbol(symbol):
    """未定义符号 → 0 错误 VDN 模块 (symbol_index)."""
    global VDN_IDX
    if VDN_IDX is None:
        try:
            VDN_IDX = json.load(open('/tmp/opencode/vdn_symbol_index.json'))
        except Exception:
            VDN_IDX = {}
    dem = subprocess.run(['c++filt', symbol], capture_output=True,
                         text=True).stdout.strip()
    for mod, syms in VDN_IDX.items():
        if dem in syms or symbol in syms:
            return mod
    return None

def compile_vdn_mod(mod):
    """VDN 模块 gen_c + 编译 → .o (kernel profile)."""
    o = os.path.join(VDN_OBJ_DIR, mod + '.o')
    if os.path.isfile(o):
        return o
    os.makedirs(VDN_OBJ_DIR, exist_ok=True)
    import genvdnc, descinc
    base = ['gsp00', 'vsp001'] if mod.startswith('vsp') else ['gsp00']
    genvdnc.gen_c(mod, base_includes=base, kernel=True)
    cpp = os.path.join('/tmp/opencode/genimpl', mod + '.cpp')
    _il, dl = descinc.tu_inc_def(mod + '.cpp')
    defines = ['-DKERNEL', '-DUSE_KGS', '-DSOCKETS', '-DUNIX'] + descinc.DEFS_BASE + dl
    p = subprocess.run(['g++', '-std=c++03', '-fpermissive', '-w', '-c', '-O0']
                       + defines + build_vdn_inc() + [cpp, '-o', o],
                       capture_output=True, text=True, errors='ignore', timeout=180)
    if p.returncode != 0 and not os.path.isfile(o):
        return None
    return o

def main():
    spec = json.load(open('/tmp/opencode/kernel_resolved.json'))
    src2tok = {info['src']: tok for tok, info in spec['have'].items()}
    have_obj = {}   # token -> obj (spec members, lazily compiled)
    extras = []     # chased objects outside the spec
    # 三池全量入链: legacy_obj + vdnobj + linkobj 的全部 clean 对象 + chase 新编译的
    # (archive 按需拉取, 未用成员不会强制引入; cn90/DBMCli/ven54/vsp77/sp81 等
    #  定义 TU 曾因 chase 不中而长期缺席, 迭代 87-90)
    for _pool in ('/tmp/opencode/legacy_obj', '/tmp/opencode/vdnobj', '/tmp/opencode/linkobj'):
        for _o in sorted(glob.glob(_pool + '/*.o')):
            if _o not in extras:
                # P40: SAPDB_PascalMoveClient 是客户端 TU — Kernel 侧已有同符号定义
                # (PascalMoveKernel.cpp), 双入池 = multiple definition
                if 'PascalMoveClient' in _o:
                    continue
                # P52: RTEDiag_SymbolResolutionLock 的池对象会与 have_obj 版本重复
                # (spec 编译已在 direct/archive 侧) — 池侧仍跳过; veo670 池对象
                # 同理 (have_obj 版本已 objcopy 处理)
                if 'RTEDiag_SymbolResolutionLock' in _o:
                    continue
                if 'veo670' in os.path.basename(_o):
                    continue
                extras.append(_o)
    compiled = {}   # relpath -> (obj|None, stderr)

    def compile_and_store(rel):
        if rel in compiled:
            return compiled[rel][0]
        import os as _od
        if _od.environ.get('VDN_DBG') and 'RequestWriter' in rel:
            import sys as _s
            print('DBG store compiling', rel, file=_s.stderr)
        o, err = descinc.compile_tu(rel, kernel_profile=True)
        compiled[rel] = (o, err)
        if o:
            tok = src2tok.get(rel)
            if tok:
                have_obj[tok] = o
            else:
                extras.append(o)
        return o

    # direct modules first (they anchor the link)
    for tok in spec['groups'].get('direct', []):
        info = spec['have'].get(tok)
        if info:
            o = compile_and_store(info['src'])
            if not o:
                print('DIRECT FAIL (skipped):', info['src'])
    # pre-compile ALL spec members in parallel before the first link —
    # chasing from an empty pool oscillates (each object exposes more refs)
    from concurrent.futures import ThreadPoolExecutor
    remaining = [info['src'] for info in spec['have'].values()
                 if info['src'] not in compiled]
    print('pre-compiling %d modules (8 workers)...' % len(remaining))
    # P52: veo60k.c 的 vmessage/vtime_in_seconds/vutilprot/eo60InsertEvent 全在
    # #ifdef KERNEL_LZU 内 (M2 内核即以 lzu 编译此 TU 入池); kernel_profile=True
    # 会剥掉这组符号 (4 undefined 反复回滚). veo600.c 同族.
    LZU_TUS = {'eo/veo60k.c', 'eo/veo600.c'}
    with ThreadPoolExecutor(max_workers=8) as ex:
        for rel, (o, err) in zip(remaining, ex.map(
                lambda r: descinc.compile_tu(r, kernel_profile='lzu' if r in LZU_TUS else True),
                remaining)):
            compiled[rel] = (o, err)
    # publish pre-compiled objects into the pool (compile_tu doesn't do it)
    for rel, (o, err) in compiled.items():
        if not o:
            continue
        tok = src2tok.get(rel)
        if tok:
            have_obj[tok] = o
        elif o not in extras:
            extras.append(o)
    nfail = sum(1 for o, e in compiled.values() if not o)
    # P52c: eo/veo670.c 与 RTEDiag_SymbolResolutionLock.cpp 有 3 个同名 RTEDiag
    # 函数; 但两者都不可丢 — veo670.c 另有 eo670_* 地址族 (LVCMem 需要),
    # C++ 侧另有 Created/LockCalls (ven81/veo922 需要). objcopy 重命名 veo670
    # 侧的 3 个死符号 (调用方全部走 C++ 实现)
    v670_tok = src2tok.get('eo/veo670.c')
    v670_obj = have_obj.get(v670_tok) if v670_tok else None
    if v670_obj and os.path.isfile(v670_obj):
        for s in ('RTEDiag_SymbolResolutionInit', 'RTEDiag_SymbolResolutionLock',
                  'RTEDiag_SymbolResolutionUnlock'):
            subprocess.run(['objcopy', '--redefine-sym', '%s=veo670_dup_%s' % (s, s),
                            v670_obj], capture_output=True)
        print('P52: eo_veo670.o kept, 3 dup RTEDiag syms renamed (callers use C++ impl)')
    else:
        print('P52 WARNING: veo670 object missing', v670_obj)
    print('pre-compile done: ok=%d fail=%d' % (len(compiled) - nfail, nfail))
    for rel, (o, err) in sorted(compiled.items()):
        if not o:
            e1 = re.search(r'error: (.+)', err)
            print('   FAIL', rel, ':', (e1.group(1)[:70] if e1 else 'rc!=0'))
    if os.environ.get('VDN_ALL'):
        # 实验: 全部零错误 VDN 模块对象入池
        import json as _json
        batch = _json.load(open('/tmp/opencode/batch_all.json'))
        zeromods = [r['mod'] for r in batch if r['errs'] == 0]
        nadd = 0
        nearzero = ['vbd20', 'vbd17', 'vbd73', 'vbd14', 'vkb50', 'vbd01',
                    'vbd30', 'vbd34', 'ven04', 'vkb79', 'vgg17', 'vin59']
        for m in zeromods + nearzero:
            o = '/tmp/opencode/vdnobj/%s.o' % m
            if os.path.isfile(o) and o not in extras:
                extras.append(o)
                nadd += 1
        for pat in ('ven75', 'ven04', 'ven73', 'ven71', 'ven81'):
            for o in glob.glob('/tmp/opencode/legacy_obj/en_' + pat + '.o'):
                if o not in extras:
                    extras.append(o)
                    nadd += 1
        for o in glob.glob('/tmp/opencode/linkobj/bd_vbd04.o'):
            if o not in extras:
                extras.append(o)
                nadd += 1
        # LVC/OMS/SystemViews 对象 (IDL stub 解锁)
        for pat in ('LVC_Dispatcher', 'LVC_DispatcherParams', 'LVC_InProcDispatcher',
                    'OMS_DbpError', 'SysView_OMSLocks', 'SysView_MemoryHolders'):
            for o in glob.glob('/tmp/opencode/linkobj/*' + pat + '*.o'):
                if o not in extras:
                    extras.append(o)
                    nadd += 1
        print('VDN_ALL: %d objects added (%d zero mods)' % (nadd, len(zeromods)))
    direct, archives = build_archives(spec, have_obj, extras)
    print('pool start: %d direct objects, %d archives' % (len(have_obj), len(archives)))
    r, undef = link(direct, archives, spec['syslibs'])
    print('link round 0: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for round_i in range(1, 1):  # 迭代 90: chase 全禁 — 全池 round 0 = 真实缺口 (206), chase 轮编译调用点 TU 反而引入 392 噪音
        if not undef:
            break
        added = 0
        for sym in undef:
            if sym == 'main':
                continue  # comes from the spec's own main module; never chase
            # C++ 重整名先 demangle (chase_candidates 的 grep/`::` 切分都需要可读名)
            sym_c = subprocess.run(['c++filt', sym], capture_output=True,
                                   text=True).stdout.strip()
            tried = 0
            for cand in chase_candidates(sym_c):
                rel = os.path.relpath(cand, descinc.SRC)
                if rel in compiled:
                    continue
                # USE_KGS 不再跳过: 内核链接目标本就含 kgs (该跳过逻辑是
                # dbmcli 客户端目标的, 内核 chase 照搬曾把 DBM/Cli 族全部跳掉, 迭代 84)
                o = compile_and_store(rel)
                tried += 1
                if o:
                    added += 1
                    break  # 该符号已闭合 (候选按定义可能性排序)
                if tried >= 120:
                    break
            # VDN fallback: 符号在 0 错误 VDN 模块的导出符号里
            vmod = vdn_for_symbol(sym)
            if vmod:
                o = compile_vdn_mod(vmod)
                if o and o not in extras:
                    extras.append(o)
                    added += 1
                    print('   VDN chase:', sym, '->', vmod)
        if not added:
            break
        direct, archives = build_archives(spec, have_obj, extras)
        r, undef = link(direct + extras, archives, spec['syslibs'])
        print('link round %d: rc=%d undefined=%d (compiled %d new)' %
              (round_i, r.returncode, len(undef), added))
    print('FINAL: rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:40]:
        print('  ', u)
    json.dump({'undefined': undef,
               'compile_fail': sorted(k for k, v in compiled.items() if not v[0])},
              open('/tmp/opencode/kernel_link_report.json', 'w'), indent=1)
    if os.path.isfile(OUT):
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))

if __name__ == '__main__':
    main()
