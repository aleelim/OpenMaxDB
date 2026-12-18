#!/usr/bin/env python3
# legacycompile.py — B5 driver: systematic scan of legacy kernel TUs
# (two-letter dirs outside SAPDB/). Classifies each TU: clean / windows-only /
# missing-generated-header / real error. C files via gcc -std=gnu89 (2006 era).
import os, re, subprocess, sys, json, collections

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
OBJ = '/tmp/opencode/legacy_obj'

PLACEHOLDER_RE = re.compile(r'<(?:PERSINFO:[^>]+|MAJOR_VERSION|MINOR_VERSION|CORRECTION_LEVEL|LC_STATE|RELSTAT|BUILD_STATE|BUILD_PREFIX|PATCHNO|PATCH_DATE|COMPANY_NAME|COPYRIGHT_RESOURCE_STRING|COPYRIGHT_STRING|PRODUCT_NAME|SAPDB_PURPOSE)>')
SHADOW = '/tmp/opencode/ph_sub'
for src_rel, shadow_rel in (('sp/gsp100.h', 'gsp100.h'),
                            ('sp/gsp100.h', 'sp/gsp100.h'),
                            ('SAPDB/KernelCommon/Kernel_MigrationMatrix.hpp',
                             'SAPDB/KernelCommon/Kernel_MigrationMatrix.hpp'),
                            ('SAPDB/KernelCommon/Kernel_MigrationMatrix.hpp',
                             'KernelCommon/Kernel_MigrationMatrix.hpp')):
    f = os.path.join(SRC, src_rel)
    if os.path.isfile(f):
        dst = os.path.join(SHADOW, shadow_rel)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        open(dst, 'w').write(PLACEHOLDER_RE.sub('0', open(f, errors='ignore').read()))

incdirs = ['-I' + SHADOW, '-I' + SRC, '-I' + os.path.join(SRC, 'SAPDB')]
for d in sorted(os.listdir(SRC)):
    p = os.path.join(SRC, d)
    if os.path.isdir(p) and len(d) <= 3 and d.islower():
        incdirs.append('-I' + p)

DEFS = ['-DREL30', '-DLINUX', '-DX86_64', '-DSAG', '-DBIT64', '-DSAPDB_FAST',
        '-DASSERTION_FAST_CODE', '-DKERNEL', '-DSOCKETS', '-DUSE_KGS']
BASE_CPP = ['g++', '-std=c++03', '-fpermissive', '-w', '-c', '-O0'] + incdirs + DEFS
BASE_C = ['gcc', '-std=gnu89', '-w', '-c', '-O0'] + incdirs + DEFS

# cut per REVIVAL.md §3: webdbm/WebDAV (wd), liveCache (livecache, lctools),
# plus the already-green SAPDB layer and build output
SKIP_DIRS = {'SAPDB', 'MaxDB_DEV', 'livecache', 'lctools', 'wd', 'instdist',
             'fastout', 'tools', 'Iconfig'}
WIN_MARKERS = ('windows.h', 'WINDOWS.H', 'afx.h', 'afxwin.h', 'afxdisp.h', 'oaidl.h',
               'winerror.h', 'wtypes.h', 'objbase.h', 'comdef.h', 'comutil.h',
               'sapdbwa_define.h', 'io.h', 'conio.h', 'direct.h', 'psapi.h',
               "unknown type name 'LONG'", "unknown type name 'DWORD'",
               "unknown type name 'PHANDLE'", "unknown type name 'HANDLE'",
               "'BOOL'", 'WINAPI', '_bstr_t', 'lcbasetypes.h')

tus = []
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
    for f in files:
        if f.endswith('.cpp') or f.endswith('.c'):
            tus.append(os.path.join(root, f))
tus.sort()
print('legacy TU count:', len(tus))

os.makedirs(OBJ, exist_ok=True)
limit = int(sys.argv[1]) if len(sys.argv) > 1 else len(tus)
clean, errs = [], collections.OrderedDict()

def classify(stderr):
    for m in WIN_MARKERS:
        if m in stderr:
            return 'windows-only (cut per REVIVAL §3)'
    if re.search(r'unknown type name ‘(LONG|DWORD|PHANDLE|HANDLE|BOOL|WINAPI)’', stderr):
        return 'windows-only (cut per REVIVAL §3)'
    for g in ('livecachetypes.h', 'sqlcatype.h', 'hsp02.h', 'gsp02.h'):
        if g in stderr:
            return 'missing generated header'
    fm = re.search(r'error: (.+)', stderr)
    if fm:
        key = re.sub(r"'[^']*'", "X", fm.group(1))[:70]
        return key
    return 'other (non-zero rc)'

for path in tus[:limit]:
    comp = BASE_CPP if path.endswith('.cpp') else BASE_C
    obj = os.path.join(OBJ, os.path.relpath(path, SRC).replace('/', '_')[:-4] + '.o')
    r = subprocess.run(comp + [path, '-o', obj], capture_output=True, text=True,
                       errors='ignore')
    if r.returncode == 0 and not r.stderr.count('error:'):
        clean.append(path)
    else:
        errs.setdefault(classify(r.stderr), []).append(path)

nerr = sum(len(v) for v in errs.values())
print('clean=%d error=%d' % (len(clean), nerr))
for k, v in sorted(errs.items(), key=lambda kv: -len(kv[1]))[:20]:
    print('%4d x %s  e.g. %s' % (len(v), k, os.path.relpath(v[0], SRC)))
json.dump({'clean': clean,
           'errs': {k: [os.path.relpath(p, SRC) for p in v] for k, v in errs.items()}},
          open('/tmp/opencode/b5_legacy_report.json', 'w'), indent=1)
