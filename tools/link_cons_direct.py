#!/usr/bin/env python3
# link_cons_direct.py — cons 直链 v2: 无 chase, 全显式 TU + 精确 profile.
# 迭代 93: chase 对 cons 的候选排序不可复现 (veo420 ping-only 变体), 改为:
#   spec 全量 + 手列缺口 TU + shim (kgs 指针/RTEBuildNumber) + Ni 客户端复用 venishim.
# kgs 引用不再剔除 — shim 提供定义 (cons 是 shm 挂接诊断客户端, 自赋值 kgs).
import os, re, subprocess, sys, json
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import descinc

ARCH = '/tmp/opencode/arch'
OUT = '/tmp/opencode/cons'
SRC = descinc.SRC

LZU_RE = re.compile(r'(Console/RTECons_|^eo/veo07\.|^eo/veo92\.|^en/ven92\.|'
                    r'KernelInterface\.cpp|RTETask_TCB)')

EXTRA_TUS = [
    # (TU, profile) — chase 缺口的手工闭合清单 (迭代 93)
    ('eo/venishim.c',                'cons'),  # P28: Ni* + A7sToUcs + CTrc (BSD socket shim, 客户端复用)
    ('eo/veo420.c',                  'cons'),  # eo420*CommPacket/ConnectPacket 族
    ('eo/veo60k.c',                  'cons'),  # eo60k_Message
    ('eo/veo670.c',                  'cons'),  # eo670_GetAddressInfo 族
    ('en/ven42.c',                   'cons'),  # en42pingRequest
    ('en/ven23.c',                   'cons'),  # sql23_replyavailable
    ('en/ven43.c',                   'cons'),  # sql43_*
    ('en/ven69.c',                   'cons'),  # (spec 内有 kgs 引用, 保留)
    ('sp/vsp100bn.cpp',              'cons'),  # P29: s100buildnumber
    ('SAPDB/RunTime/System/RTESys_Spinlock.c', 'cons'),  # RTESys_AtomicModifyInt8
    ('SAPDB/RunTime/RTE_ConsoleDataCommunication.cpp',               'cons'),
    ('SAPDB/RunTime/RTE_ConsoleRequestCommunication.cpp',            'cons'),
    ('SAPDB/RunTime/RTE_ConsoleSemaphoreTimeoutList.cpp',            'cons'),
    ('SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.cpp', 'lzu'),  # Instance/m_Instance
    ('en/ven92.c',                   'lzu'),   # vmessage/vtable/XConsBuildNumber/e92_print_param
    ('eo/veo92.c',                   'lzu'),   # eo92GetTaskStateName/e92_set_new_param
    ('SAPDB/RunTime/Tasking/RTETask_TCB.cpp', 'lzu'),  # RTETask_Yield
]

def nm_refs_kgs(obj):
    nm = subprocess.run(['nm', obj], capture_output=True, text=True, errors='ignore')
    return re.search(r'^\s*U kgs\s*$', nm.stdout, re.M) is not None

def main():
    spec = json.load(open('/tmp/opencode/cons_resolved.json'))
    objects, fails = [], []
    seen = set()

    for tok, info in spec['have'].items():
        rel = info['src']
        if rel in seen:
            continue
        seen.add(rel)
        prof = 'lzu' if LZU_RE.search(rel) else 'cons'
        o, err = descinc.compile_tu(rel, kernel_profile=prof)
        if o and 'veo420' in rel:
            import subprocess as _sp
            _n = _sp.run(['nm', o], capture_output=True, text=True).stdout
            print('DEBUG %s prof=%s size=%d full=%s' % (rel, prof, os.path.getsize(o), 'T eo420ReceiveCommPacket' in _n))
        if o:
            objects.append(o)
        else:
            fails.append((rel, (err or '')[-150:]))

    # (TU, profile, 必须出现的符号) — 编译后验证, 不符则直接 gcc 重编 (compile_tu
    # 在长跑中对个别 TU 产出错误变体的幽灵问题, 绕过而非治愈)
    EXTRA_TUS_EXPECT = {
        'eo/veo420.c': ['eo420ReceiveCommPacket', 'eo420SendCommPacket'],
        'eo/veo60k.c': ['eo60k_Message'],
        'en/ven42.c': ['en42pingRequest'],
        'en/ven23.c': ['sql23_replyavailable'],
        'en/ven43.c': ['sql43_get_official_node_name'],
        'eo/veo670.c': ['eo670_GetAddressInfo'],
        'SAPDB/RunTime/System/RTESys_Spinlock.c': ['RTESys_AtomicModifyInt8'],
        'sp/vsp100bn.cpp': ['s100buildnumber'],
        'SAPDB/RunTime/Configuration/RTEConf_ParameterAccessKernelInterface.cpp': ['_ZN23RTEConf_ParameterAccess8InstanceEv'],
        'en/ven92.c': ['vmessage'],
        'SAPDB/RunTime/Tasking/RTETask_TCB.cpp': ['RTETask_Yield'],
    }
    for rel, prof in EXTRA_TUS:
        if rel in seen:
            continue
        seen.add(rel)
        o, err = descinc.compile_tu(rel, kernel_profile=prof)
        need = EXTRA_TUS_EXPECT.get(rel, [])
        if o and need:
            nm = subprocess.run(['nm', o], capture_output=True, text=True).stdout
            missing = [s for s in need if s not in nm]
            if missing:
                print('SYMBOL-MISMATCH %s (missing %s) — direct gcc recompile' % (rel, missing))
                extra = ['-DKERNEL_LZU', '-DSOCKETS'] if prof == 'lzu' else ['-DSOCKETS']
                cc = 'g++' if rel.endswith('.cpp') else 'gcc'
                std = ['-std=c++03', '-fpermissive'] if cc == 'g++' else ['-std=gnu89', '-Dstrings', '-fcommon']
                cmd = [cc] + std + ['-w', '-c', '-O0'] + descinc.incdirs + ['-I' + SRC] \
                    + descinc.DEFS_BASE + extra + [os.path.join(SRC, rel), '-o', o]
                r = subprocess.run(cmd, capture_output=True, text=True)
                nm2 = subprocess.run(['nm', o], capture_output=True, text=True).stdout
                ok = r.returncode == 0 and all(s in nm2 for s in need)
                print('  direct recompile %s' % ('OK' if ok else 'STILL WRONG'))
                o = o if ok else None
        if o:
            objects.append(o)
        else:
            fails.append((rel, (err or '')[-150:]))

    # shim: kgs 指针定义 + RTEBuildNumber (vmake 生成 TU 快照缺席, P41 同类)
    shim_c = '/tmp/opencode/shims/cons_kgs.c'
    with open(shim_c, 'a') as f:
        pass  # 内容已在; RTEBuildNumber 单独写
    shim2 = '/tmp/opencode/shims/cons_buildnumber.c'
    with open(shim2, 'w') as f:
        f.write('/* cons shim: RTEBuildNumber — vmake BuildNrFunction 生成 TU, 快照缺席 (P29 同类) */\n'
                '#include "gsp00.h"\n'
                'externC char *RTEBuildNumber(void) { return "UNKNOWN"; }\n')
    for shim_src, extra in ((shim_c, ['-DKERNEL_LZU']), (shim2, [])):
        shim_o = '/tmp/opencode/linkobj/_shim_' + os.path.basename(shim_src)[:-2] + '.o'
        cmd = ['gcc', '-c', shim_src, '-o', shim_o] \
              + descinc.incdirs + ['-I' + SRC] + descinc.DEFS_BASE + extra
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode == 0:
            objects.append(shim_o)
        else:
            print('SHIM FAIL:', shim_src, r.stderr[-200:])

    r = subprocess.run(['g++', '-o', OUT] + objects
                       + ['-lpthread', '-lrt', '-lm', '-lcrypt', '-ldl', '-lncurses'],
                       capture_output=True, text=True, errors='ignore')
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    print('link rc=%d undefined=%d' % (r.returncode, len(undef)))
    for u in undef[:25]:
        print('  ', u)
    if r.returncode == 0:
        print('EXECUTABLE:', OUT, os.path.getsize(OUT))
    json.dump({'undefined': undef, 'fails': fails},
              open('/tmp/opencode/cons_direct_report.json', 'w'), indent=1)
    for f, e in fails:
        print('FAIL', f)

main()
