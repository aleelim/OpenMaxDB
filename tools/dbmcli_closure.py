#!/usr/bin/env python3
# dbmcli_closure.py — DBMCli C++ 闭包自动迭代: 链接→缺失符号→定位定义者→编译→重链.
import os, re, subprocess, sys, json

ARCH = '/tmp/opencode/arch'
LJ = '/tmp/opencode/linkobj'
SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
OUT = '/tmp/opencode/dbmcli'

def link(objects):
    cmd = ['g++', '-o', OUT] + objects + ['-Wl,--start-group'] + \
          [ARCH + '/_chase.a', ARCH + '/SAPDBRTE.a', ARCH + '/cservlib.a',
           ARCH + '/enalib.a', ARCH + '/eoxlib.a', ARCH + '/splib.a',
           ARCH + '/libcpptrace.a', ARCH + '/DBMClient.a', ARCH + '/DBMSrv.a',
           ARCH + '/PacketInterface.a', ARCH + '/zlib.a'] + ['-Wl,--end-group'] + \
          ['-Wl,-z,now', '-lpthread', '-lrt', '-lm', '-lcrypt', '-ldl', '-lncurses']
    r = subprocess.run(cmd, capture_output=True, text=True, errors='ignore')
    undef = sorted(set(re.findall(r'undefined reference to [`\']([^\' ]+)', r.stderr)))
    if r.returncode != 0:
        print('LD tail:', r.stderr[-2000:], flush=True)
    return r, undef

def definer_candidates(sym):
    """符号 → 可能定义源 (类::方法 拆分 grep)."""
    if '::' in sym:
        cls, meth = sym.split('::', 1)
        meth = meth.split('(')[0].strip()
        pat = re.escape(cls) + r'\s*::\s*' + re.escape(meth)
    else:
        base = sym.split('(')[0].strip()
        if len(base) < 5:
            return []
        pat = re.escape(base)
    r = subprocess.run(['grep', '-rlE', pat, SRC, '--include=*.cpp', '--include=*.c'],
                       capture_output=True, text=True, errors='ignore')
    hits = [h for h in r.stdout.splitlines()
            if '/Oms/' not in h and '/liveCache/' not in h and '/wd/' not in h
            and 'Test' not in h and '/DBanalyzer/' not in h
            and not h.endswith('.h') and not h.endswith('.hpp')]
    # basename 与类名一致者优先
    cls = sym.split('::')[0]
    hits.sort(key=lambda h: 0 if cls in os.path.basename(h) else 1)
    return hits[:5]

base_objects = [l.strip() for l in open('/tmp/opencode/dbmcli_final_objects.txt').read().split() if l.strip()]
compiled = {}
for rnd in range(1, 9):
    r, undef = link(base_objects)
    print('round %d: rc=%d undefined=%d' % (rnd, r.returncode, len(undef)), flush=True)
    if r.returncode == 0 or not undef:
        break
    added = 0
    tried = set()
    for sym in undef[:80]:
        cands = definer_candidates(sym)
        got = False
        for h in cands:
            rel = os.path.relpath(h, SRC)
            if rel in tried:
                continue
            tried.add(rel)
            if rel in compiled:
                continue
            o, err = subprocess.run(['echo'], capture_output=True, text=True), None
            # 用 descinc 编 (cons profile; 脚本内直接子进程太重 → 借 descinc)
            break
        if not cands:
            continue
        # 用 descinc 逐个编译 (取第一个能出符号的)
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import descinc
        for h in cands:
            rel = os.path.relpath(h, SRC)
            if rel in compiled:
                o = compiled[rel][0]
            else:
                oo, err = descinc.compile_tu(rel, kernel_profile='cons')
                compiled[rel] = (oo, err)
                o = oo
            if o:
                nm = subprocess.run(['nm', o], capture_output=True, text=True).stdout
                key = meth = sym.split('::')[-1].split('(')[0].strip() if '::' in sym else sym.split('(')[0]
                if key in nm or ('::' not in sym and key in nm):
                    base_objects.append(o)
                    added += 1
                    got = True
                    break
        if got:
            break
    if not added:
        print('no progress; stop')
        break

r, undef = link(base_objects)
print('FINAL: rc=%d undefined=%d' % (r.returncode, len(undef)), flush=True)
for u in undef[:20]:
    print('  ', u)
if r.returncode == 0:
    print('EXECUTABLE:', OUT, os.path.getsize(OUT))
