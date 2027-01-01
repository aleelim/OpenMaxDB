#!/usr/bin/env python3
# link_cons_direct.py — cons 直链 v3 (迭代 93 收敛版).
#   spec 全量 + 显式缺口 TU (精确 profile/defines) + shim + venishim 客户端复用.
#   P46: compile_tu 的 incdirs 原地 += 泄漏已修; 本脚本无 chase, 编译完全确定.
import os, re, subprocess, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

OUT = '/tmp/opencode/cons'
SRC = descinc.SRC

LZU_RE = re.compile(r'(Console/RTECons_|^eo/veo07\.|^eo/veo92\.|KernelInterface\.cpp|RTETask_TCB)')

# 显式缺口 TU: (relpath, profile, extra_defines, 期望符号)
EXTRA_TUS = [
    ('eo/venishim.c',                'cons', None, ['NiInit']),
    ('eo/veo420.c',                  'cons', None, ['eo420ReceiveCommPacket', 'eo420SendCommPacket']),
    ('eo/veo60k.c',                  'cons', None, ['eo60k_Message']),
    ('eo/veo600.c',                  'lzu',  None, ['vmessage']),
    ('eo/veo670.c',                  'cons', None, ['eo670_GetAddressInfo']),
    ('eo/veo44_0.c',                 'cons', None, ['eo44anyError']),
    ('en/ven42.c',                   'cons', None, ['en42pingRequest']),
    ('en/ven23.c',                   'cons', None, ['sql23_replyavailable']),
    ('en/ven43.c',                   'cons', None, ['sql43_get_official_node_name']),
    ('en/ven931.c',                  'cons', None, ['c_main']),
    ('en/ven92.c',                   'lzu',  ['-DUSE_KGS', '-DMAIN'], ['XConsBuildNumber', 'e92_print_param']),
    ('sp/vsp100bn.cpp',              'cons', None, ['s100buildnumber']),
    ('SAPDB/RunTime/System/RTESys_Spinlock.c', 'cons', None, ['RTESys_AtomicModifyInt8']),
    ('SAPDB/RunTime/RTE_ConsoleDataCommunication.cpp',    'cons', None, None),
    ('SAPDB/RunTime/RTE_ConsoleRequestCommunication.cpp', 'cons', None, None),
    ('SAPDB/RunTime/RTE_ConsoleSemaphoreTimeoutList.cpp',         'cons', None, None),
    ('SAPDB/RunTime/RTE_ConsoleCommon.cpp',         'cons', None, ['RTE_ConsoleUNIXError']),
    ('SAPDB/RunTime/Threading/RTEThread_ConsoleStandardWorker.cpp', 'cons', None, ['RTE_ConvertEventToMessageList']),
    ('SAPDB/RunTime/Synchronisation/RTESync_RWRegion.cpp', 'cons', None, ['RTESync_GetRWRegionReader']),
    ('SAPDB/RunTime/RTE_KGS.cpp',    'lzu',  None, None),   # RTE_KGS::Instance
    ('SAPDB/RunTime/RTE_ConsoleTraceTopic.cpp', 'cons', None, ['Console_Trace']),
    ('SAPDB/RunTime/Tasking/RTETask_TCB.cpp', 'lzu', None, ['RTETask_Yield']),
    ('SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.cpp', 'lzu', None,
     ['_ZN23RTEConf_ParameterAccess8InstanceEv']),
    ('en/ven34.c', 'cons', None, None),
    ('SAPDB/RunTime/RTE_GetDBRootOfDB.c', 'cons', None, ['RTE_GetDBRootOfDB']),
    ('SAPDB/RunTime/RTE_FileUser.cpp', 'cons', None, ['RTE_FileUser']),  # 含 RTE_ProcInfo 全族
    ('SAPDB/RunTime/Tasking/RTETask_Context.cpp', 'cons', None, None),   # RTETask_Context 族
    ('SAPDB/RunTime/Tasking/RTETask_SchedulingUNIX.cpp', 'cons', None, None),
    ('SAPDB/RunTime/Threading/RTEThread_Context.cpp', 'cons', None, None),
    ('SAPDB/RunTime/RTE_MySQLProxy.cpp', 'cons', None,
     ['_ZN17RTE_MySQLCrypting8InstanceEv']),  # MySQLCrypting/Scrypting 单例
]

SHIMS = [
    ('/tmp/opencode/shims/cons_kgs.c', ['-DKERNEL_LZU']),      # kgs 指针定义
    ('/tmp/opencode/shims/cons_singletons.cpp', []),           # RTE_IGlobal::Instance (C++)
    ('/tmp/opencode/shims/cons_buildnumber.c', []),            # RTEBuildNumber/en81_dbname/en88/htons 族
    ('/tmp/opencode/shims/cons_kernel_fns.c', ['-DSOCKETS']),   # sql60kc_msg/sqldbgwrite/vabort/e38_*/eo92Print*/RTESys_AtomicModifyInt8
]

# 内核专属 spec 成员 (kernel 类型/全局, 客户端无解) — 跳过
SPEC_SKIP = {'en/ven45.c', 'en/ven381.c'}

def main():
    spec = json.load(open('/tmp/opencode/cons_resolved.json'))
    objects, fails = [], []
    seen = set()
    extra_map = {rel: (prof, ed, expect) for rel, prof, ed, expect in EXTRA_TUS}

    # 1) spec 成员 (EXTRA 覆盖的跳过)
    for tok, info in spec['have'].items():
        rel = info['src']
        if rel in seen or rel in extra_map or rel in SPEC_SKIP:
            continue
        seen.add(rel)
        prof = 'lzu' if LZU_RE.search(rel) else 'cons'
        o, err = descinc.compile_tu(rel, kernel_profile=prof)
        if o:
            objects.append(o)
        else:
            fails.append((rel, (err or '')[-150:]))

    # 2) 显式 TU + 符号后验 (不符 → 直接 gcc/g++ 用 SRC 原文重编)
    for rel, prof, ed, expect in EXTRA_TUS:
        if rel in seen:
            continue
        seen.add(rel)
        o, err = descinc.compile_tu(rel, kernel_profile=prof, extra_defines=ed)
        if o and expect:
            nm = subprocess.run(['nm', o], capture_output=True, text=True).stdout
            missing = [s for s in expect if s not in nm]
            if missing:
                print('MISMATCH %s missing %s → direct recompile' % (rel, missing), flush=True)
                extra = ['-DKERNEL_LZU', '-DSOCKETS'] if prof == 'lzu' else ['-DSOCKETS']
                cc = 'g++' if rel.endswith('.cpp') else 'gcc'
                std = ['-std=c++03', '-fpermissive'] if cc == 'g++' else ['-std=gnu89', '-Dstrings', '-fcommon']
                cmd = [cc] + std + ['-w', '-c', '-O0'] + descinc.incdirs + ['-I' + SRC] \
                    + descinc.DEFS_BASE + (ed or []) + extra + [os.path.join(SRC, rel), '-o', o]
                r = subprocess.run(cmd, capture_output=True, text=True)
                nm2 = subprocess.run(['nm', o], capture_output=True, text=True).stdout
                if r.returncode == 0 and all(s in nm2 for s in expect):
                    print('  direct recompile OK', flush=True)
                else:
                    print('  direct recompile FAILED:', r.stderr[-200:], flush=True)
                    o = None
        if o:
            objects.append(o)
        else:
            fails.append((rel, (err or '')[-150:]))

    # 3) shims
    for shim_src, extra in SHIMS:
        shim_o = '/tmp/opencode/linkobj/_shim_' + os.path.basename(shim_src)[:-2] + '.o'
        cmd = ['gcc', '-c', shim_src, '-o', shim_o] \
              + descinc.incdirs + ['-I' + SRC] + descinc.DEFS_BASE + extra
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode == 0:
            objects.append(shim_o)
        else:
            print('SHIM FAIL:', shim_src, r.stderr[-200:])

    # 4) 链接 (bind-now: 缺符号启动即报, 不留 PLT 炸弹)
    r = subprocess.run(['g++', '-o', OUT] + objects
                       + ['-Wl,-z,now',
                          '-lpthread', '-lrt', '-lm', '-lcrypt', '-ldl', '-lncurses'],
                       capture_output=True, text=True, errors='ignore')
    if r.returncode != 0:
        print('LD STDERR tail:', r.stderr[-1200:])
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    print('link rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:25]:
        print('  ', u)
    if r.returncode == 0:
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))
    json.dump({'undefined': undef, 'fails': fails},
              open('/tmp/opencode/cons_direct_report.json', 'w'), indent=1)

main()
