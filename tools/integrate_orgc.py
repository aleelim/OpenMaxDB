#!/usr/bin/env python3
# integrate_orgc.py — integrate the SAP ptoc test .org.c translations into the
# kernel pool. The .org.c files are SAP's own ptoc output for test modules
# mirroring kernel modules; they conflict with ptoc.h macros (the open-source
# ptoc.h implements some runtime functions as macros). Fix loop: compile ->
# parse 'redeclared'/'macro requires' errors -> #undef/comment -> retry.
import os, re, subprocess, shutil, sys

TESTDIR = '/work/maxdb/maxdb-buildtools/sys/src/base/ptoc/test'
PTOC_H_DIR = '/work/maxdb/maxdb-buildtools/sys/src/base/ptoc/include'
CC_DIR = '/tmp/opencode/cc_shadow'
WORKDIR = '/tmp/opencode/orgc'
OUTOBJ = '/tmp/opencode/orgc_obj'
INC = ['-I/tmp/opencode/cc_shadow', '-I/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src',
       '-I/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/SAPDB', '-I' + PTOC_H_DIR]

FILES = ['vak10', 'vak42', 'vak43', 'vak641', 'vak65', 'vak660', 'vak73',
         'vak505', 'vak506', 'vpc14']

def compile_one(path, obj):
    # C89 (K&R definitions legal); the .org.c are SAP's ptoc output for C
    r = subprocess.run(['gcc', '-std=gnu89', '-w', '-c', '-O0'] + INC +
                       [path, '-o', obj], capture_output=True, text=True, errors='ignore')
    return r

def fixup(srcpath):
    """C89 编译; 注释与 ptoc.h 宏冲突的声明行. Returns (fixed?, remaining_errors)."""
    lines = open(srcpath, errors='ignore').read().splitlines(keepends=True)
    comments = set()
    r = subprocess.run(['gcc', '-std=gnu89', '-w', '-c', '-O0'] + INC +
                       [srcpath, '-o', '/tmp/orgc_probe.o'],
                       capture_output=True, text=True, errors='ignore')
    for l in r.stderr.splitlines():
        m = re.search(r'orgc/(\w+)\.c:(\d+):\d+: error: (.+)', l)
        if not m:
            continue
        lineno, msg = int(m.group(2)), m.group(3)
        mm = re.search(r'macro "(\w+)" requires', msg)
        if mm and lineno not in comments:
            comments.add(lineno)
    if comments:
        for ln in sorted(comments, reverse=True):
            if ln <= len(lines):
                lines[ln - 1] = '/* OpenMaxDB: decl of ptoc.h macro */\n'
        open(srcpath, 'w').write(''.join(lines))
        return True, []
    r2 = subprocess.run(['gcc', '-std=gnu89', '-w', '-c', '-O0'] + INC +
                        [srcpath, '-o', '/tmp/orgc_probe.o'],
                        capture_output=True, text=True, errors='ignore')
    rest = [l for l in r2.stderr.splitlines() if 'error:' in l]
    return False, rest


def header_return_type(name):
    """SAP 头文件里函数 X 的权威返回类型 (来自 externPascal 声明)."""
    r = subprocess.run(['grep', '-rnE', r'\b' + name + r'\s*\(', CC_DIR,
                        '--include=*.h', '--include=*.hpp'],
                       capture_output=True, text=True, errors='ignore')
    KNOWN = {'void', 'int', 'long', 'bool', 'char', 'short', 'unsigned', 'SAPDB_Bool',
             'SAPDB_Int4', 'SAPDB_UInt4', 'SAPDB_Long'}
    for hit in r.stdout.splitlines():
        m = re.search(r'(\w+)\s*\**\s*\b' + name + r'\s*\(', hit)
        if m and m.group(1) in KNOWN:
            return m.group(1)
    return None

def main():
    os.makedirs(WORKDIR, exist_ok=True)
    os.makedirs(OUTOBJ, exist_ok=True)
    objs = []
    for name in FILES:
        src = os.path.join(WORKDIR, name + '.c')
        if not os.path.isfile(src):
            shutil.copy(os.path.join(TESTDIR, name + '.org.c'), src)
        obj = os.path.join(OUTOBJ, name + '.o')
        for it in range(60):
            r = compile_one(src, obj)
            if r.returncode == 0 and os.path.isfile(obj):
                n = subprocess.run(['nm', obj], capture_output=True, text=True).stdout
                print(f'{name}: OK, T symbols = {n.count(" T ")}')
                objs.append(obj)
                break
            changed, rest = fixup(src)
            if not changed:
                print(f'{name}: STUCK after fixes, {len(rest)} errors remain:')
                for l in rest[:3]:
                    print('   ', l[:120])
                break
        else:
            continue
    print('integrated objects:', len(objs))
    with open('/tmp/opencode/orgc_objects.txt', 'w') as f:
        f.write('\n'.join(objs))


if __name__ == '__main__':
    main()
