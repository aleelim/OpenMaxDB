#!/usr/bin/env python3
# batchgen.py — B5 批量线: 416 个 VDN 模块 gen_c + 编译, 错误按模块归档,
# 0 错误模块产 .o 入链接池并刷新符号索引. 复现 /tmp/opencode/batch_gen.py
# (迭代 4 起的临时脚本, 现入库). 输出 /tmp/opencode/batch_result.json.
import glob, json, os, re, subprocess, sys
from concurrent.futures import ProcessPoolExecutor

sys.path.insert(0, '/work/maxdb/tools')

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
OUT = '/tmp/opencode/genimpl'
ERRDIR = '/tmp/opencode/batch_errors'
OBJDIR = '/tmp/opencode/vdnobj'
RES = '/tmp/opencode/batch_result.json'
IDX = '/tmp/opencode/vdn_symbol_index.json'


# 排除模块 (迭代 65/67 定性): 编译器代差墙, SAP 侧无 C++ 实现
# - vos04u/vos38a: os 适配层, gos00k.h/CHAR 段为 Windows/IA64 专属 (vos38a desc &if IA64)
# - vxt02: vxt02.h trace_record union 成员含非平凡拷贝赋值 (OldPascalString 系),
#   C++03/g++11 不可编译; SAP 侧仅 Pascal 编译, 无 C++ 先例可循
EXCLUDE = {'vos04u', 'vos38a', 'vxt02'}


def vdn_modules():
    mods = [l.strip() for l in open('/tmp/opencode/v_impl_all.txt') if l.strip()]
    if mods:
        return [m for m in mods if m not in EXCLUDE]
    mods = []
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        for f in files:
            if '.' not in f and f.startswith('v'):
                mods.append(f)
    return sorted(set(mods))


def compile_inc():
    import descinc
    # descinc.incdirs: 每个 cc_shadow 子目录一个 -I + src 侧全部路径.
    # genhdr 排在 shadow 之后: 同名头 SAP 侧 (已修复) 赢得解析, genhdr 只兜底
    # SAP 缺失/损坏的头 (vin56 guard 等).
    return descinc.incdirs + ['-I/tmp/opencode/genhdr']


INC = None


def one(mod):
    import genvdnc, descinc
    global INC
    if INC is None:
        INC = compile_inc()
    r = {'mod': mod, 'gen': False, 'err': None, 'syms': None}
    os.makedirs(ERRDIR, exist_ok=True)
    os.makedirs(OBJDIR, exist_ok=True)
    try:
        base = ['gsp00', 'vsp001'] if mod.startswith('vsp') else ['gsp00']
        genvdnc.gen_c(mod, base_includes=base, kernel=True)
        r['gen'] = True
    except Exception as e:
        open(os.path.join(ERRDIR, mod + '.txt'), 'w').write('GEN EXCEPTION: %s\n' % (str(e)[:500]))
        r['err'] = -1
        return r
    cpp = os.path.join(OUT, mod + '.cpp')
    obj = os.path.join(OBJDIR, mod + '.o')
    _il, dl = descinc.tu_inc_def(mod + '.cpp')
    defines = ['-DKERNEL', '-DUSE_KGS', '-DSOCKETS', '-DUNIX'] + descinc.DEFS_BASE + dl
    if os.environ.get('VDN_DBG_QUICK'):
        defines += ['-DSAPDB_QUICK']  # P53-DBG: 范围检查模式
    try:
        p = subprocess.run(['g++', '-std=c++03', '-fpermissive', '-w', '-c', '-O0']
                           + defines + INC + [cpp, '-o', obj],
                           capture_output=True, text=True, errors='ignore', timeout=180)
    except subprocess.TimeoutExpired:
        p = None
    if p is None or p.returncode != 0 or not os.path.isfile(obj):
        if os.path.isfile(obj):
            os.remove(obj)
        out = (p.stderr + p.stdout) if p else 'COMPILE TIMEOUT'
        errs = [l for l in (out or '').split('\n') if 'error' in l]
        open(os.path.join(ERRDIR, mod + '.txt'), 'w').write(out or '')
        r['err'] = len(errs)
        return r
    nm = subprocess.run(['nm', '--defined-only', obj], capture_output=True, text=True)
    syms = set()
    for line in nm.stdout.split('\n'):
        m = re.match(r'^[0-9a-fA-F]*\s*\w+\s+(\S+)$', line.strip())
        if m:
            dem = subprocess.run(['c++filt', m.group(1)], capture_output=True,
                                 text=True).stdout.strip()
            syms.add(dem or m.group(1))
    open(os.path.join(ERRDIR, mod + '.txt'), 'w').write('')
    r['err'] = 0
    r['syms'] = sorted(syms)
    return r


def main():
    mods = sys.argv[1:] or vdn_modules()
    results = []
    with ProcessPoolExecutor(max_workers=8) as ex:
        for r in ex.map(one, mods):
            results.append(r)
            tag = 'OK ' if r['err'] == 0 else ('GEN!' if r['err'] < 0 else 'E%-4d' % r['err'])
            sys.stderr.write('%s %s\n' % (tag, r['mod']))
    ok = [r for r in results if r['err'] == 0]
    union = set()
    for r in ok:
        union.update(r['syms'] or [])
    summary = {r['mod']: {'err': r['err']} for r in results}
    json.dump(summary, open(RES, 'w'), indent=0)
    # 合并而非覆盖: 局部跑 (指定模块) 不能清掉其它模块的符号 (chase 依赖全量索引)
    try:
        prev = json.load(open(IDX))
    except Exception:
        prev = {}
    prev.update({r['mod']: r['syms'] for r in ok})
    json.dump(prev, open(IDX, 'w'))
    zero = [r['mod'] for r in ok]
    open('/tmp/opencode/batch_zero.txt', 'w').write('\n'.join(sorted(zero)) + '\n')
    print('DONE %d/%d zero-err (排除 %d: %s), syms(union)=%d'
          % (len(ok), len(results), len(EXCLUDE), ','.join(sorted(EXCLUDE)), len(union)))
    errs = sorted((r['err'], r['mod']) for r in results if r['err'] and r['err'] > 0)
    for n, m in errs[:30]:
        print('%5d %s' % (n, m))


if __name__ == '__main__':
    main()
