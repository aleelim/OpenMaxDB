#!/usr/bin/env python3
# legacycompile.py — B5 driver: systematic scan of legacy kernel TUs
# (two-letter dirs outside SAPDB/). Classifies each TU: clean / windows-only /
# missing-generated-header / real error. C files via gcc -std=gnu89 (2006 era).
import os, re, subprocess, sys, json, collections, fnmatch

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

# --- minimal concom emulation: strip vmake `&if/&elsif/&else/&endif/&set` ---
CC_VARS = {'OS': 'UNIX', 'OSSPEC': 'LINUX', 'MACH': 'Intel', 'BIT64': 'YES'}
CC_DIR = '/tmp/opencode/cc_shadow'

def cc_eval(expr):
    e = expr.strip()
    m = re.match(r'^(\$\w+)\s+not\s+in\s+\[(.*?)\]$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return v not in [x.strip() for x in m.group(2).split()] if v else False
    m = re.match(r'^(\$\w+)\s+in\s+\[(.*?)\]$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return v in [x.strip() for x in m.group(2).split()]
    m = re.match(r'^(\$\w+)\s*(=|!=)\s*(\S+)$', e)
    if m:
        v = CC_VARS.get(m.group(1)[1:], '')
        return (v == m.group(3)) if m.group(2) == '=' else (v != m.group(3))
    m = re.match(r'^\$(\w+)$', e)
    if m:
        return bool(CC_VARS.get(m.group(1)))
    return False

def concom_text(text):
    # 委托 descinc (单一事实源; 本地旧副本缺 &undef 处理曾致 ven38a 回归, 迭代 70)
    import descinc
    return descinc.concom_text(text)

CC_CTRL_RE = re.compile(r'^[ \t]*&(if|elsif|else|endif|set|undef)\b', re.M)

def concom_file(path):
    """Return path to concom-processed copy if the file has vmake control lines."""
    text = open(path, errors='ignore').read()
    if not CC_CTRL_RE.search(text):
        return path
    dst = os.path.join(CC_DIR, os.path.relpath(path, SRC))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, 'w').write(concom_text(text))
    return dst

# full shadow mirror of the legacy tree: plain files become symlinks, files
# carrying concom control lines become processed copies. Compiling from the
# mirror makes every include (even dir-relative ones) resolve to the
# concom-processed version, matching what the real build did in-place.
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    rel_root = os.path.relpath(root, SRC)
    dst_root = CC_DIR if rel_root == '.' else os.path.join(CC_DIR, rel_root)
    os.makedirs(dst_root, exist_ok=True)
    for f in files:
        if not f.endswith(('.h', '.hpp', '.c', '.cpp')):
            continue
        srcf = os.path.join(root, f)
        dst = os.path.join(dst_root, f)
        text = open(srcf, errors='ignore').read()
        if CC_CTRL_RE.search(text):
            processed = concom_text(text)
            open(dst, 'w').write(processed)
            # basename layout too: bare `#include "x.h"` from other dirs must
            # hit the processed copy (CC_DIR is first in -I order)
            bdst = os.path.join(CC_DIR, f)
            if bdst != dst and not os.path.lexists(bdst):
                os.makedirs(CC_DIR, exist_ok=True)
                open(bdst, 'w').write(processed)
        elif os.path.lexists(dst):
            pass
        else:
            # real copy, not symlink: gcc re-anchors quoted includes at the
            # symlink's resolved target, which would escape the shadow tree
            open(dst, 'w').write(text)

# every mirror subdir as -I (before the originals) so bare-name includes
# resolve to mirrored copies and dir-relative chains stay inside the mirror
mir_dirs = []
for root, dirs, files in os.walk(CC_DIR):
    mir_dirs.append(root)
incdirs = ['-I' + CC_DIR, '-I' + SHADOW, '-I/tmp/opencode/shims'] + ['-I' + d for d in sorted(mir_dirs)] + \
    ['-I' + SRC, '-I' + os.path.join(SRC, 'SAPDB')]
for sub in sorted(os.listdir(os.path.join(SRC, 'SAPDB'))):
    p = os.path.join(SRC, 'SAPDB', sub)
    if os.path.isdir(p):
        incdirs.append('-I' + p)
for d in sorted(os.listdir(SRC)):
    p = os.path.join(SRC, d)
    if os.path.isdir(p) and len(d) <= 3 and d.islower():
        incdirs.append('-I' + p)

DEFS = ['-DREL30', '-DLINUX', '-DX86_64', '-DSAG', '-DBIT64', '-DSAPDB_FAST',
        '-DASSERTION_FAST_CODE', '-DKERNEL', '-DSOCKETS', '-DUSE_KGS',
        '-D_GNU_SOURCE']  # O_DIRECT/CLK_TCK 等 POSIX 扩展 (现代 glibc 需显式)
BASE_CPP = ['g++', '-std=c++03', '-fpermissive', '-w', '-c', '-O0'] + incdirs + DEFS
BASE_C = ['gcc', '-std=gnu89', '-w', '-c', '-O0'] + incdirs + DEFS

# cut per REVIVAL.md §3: webdbm/WebDAV (wd), liveCache (livecache, lctools),
# precompiler + its runtime (pc, pr — application-dev tool, deferred: not part
# of the kernel target), plus the already-green SAPDB layer and build output
SKIP_DIRS = {'SAPDB', 'MaxDB_DEV', 'livecache', 'lctools', 'wd', 'instdist',
             'fastout', 'tools', 'Iconfig', 'pc', 'pr'}
WIN_MARKERS = ('windows.h', 'WINDOWS.H', 'afx.h', 'afxwin.h', 'afxdisp.h', 'oaidl.h',
               'winerror.h', 'wtypes.h', 'objbase.h', 'comdef.h', 'comutil.h',
               'sapdbwa_define.h', 'io.h', 'conio.h', 'direct.h', 'psapi.h',
               "unknown type name 'LONG'", "unknown type name 'DWORD'",
               "unknown type name 'PHANDLE'", "unknown type name 'HANDLE'",
               "'BOOL'", 'WINAPI', '_bstr_t', 'lcbasetypes.h', 'ilivecachesink')

tus = []
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in SKIP_DIRS]
    for f in files:
        if f.endswith('.cpp') or f.endswith('.c'):
            tus.append(os.path.join(root, f))
tus.sort()
print('legacy TU count:', len(tus))

# --- emulate vmake desc `inc=`: global `* inc=` + per-module `inc=` + -D flags ---
DESC = SRC.replace('/src', '/desc')
findex = {}
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    for f in files:
        findex.setdefault(f, os.path.join(root, f))
DISABLED, INC_MAP, DEF_MAP, WILD = set(), {}, {}, []

def parse_com(path):
    raws, buf = [], ''
    for line in open(path, errors='ignore'):
        s = line.rstrip('\n')
        if s.endswith('\\'):
            buf += s[:-1] + ' '
            continue
        raws.append(buf + s)
        buf = ''
    ginc, gdef, entries = [], [], []
    for s in raws:
        st = s.strip()
        if not st or st.startswith('#') or st.startswith('*-') or st.startswith('&') \
           or st.startswith('regex(') or st.startswith('.'):
            continue
        m = re.match(r'^\*\s+inc=(\S+)\s*(.*)$', st)
        if m:
            ginc = [x for x in m.group(1).split(',') if x]
            gdef = re.findall(r'-D\S+', m.group(2))
            continue
        m = re.match(r'^([\w*.\-]+)\s+(.*)$', st)
        if not m:
            continue
        pat, rest = m.group(1), m.group(2)
        if not (re.match(r'^[vhgsp]?[a-z]{1,4}\d', pat) or '*' in pat
                or pat.endswith(('.c', '.cpp', '.h'))):
            continue
        incs = re.search(r'inc=(\S+)', rest)
        ilist = [x for x in incs.group(1).split(',') if x] if incs else []
        defs = re.findall(r'-D\S+', rest)
        entries.append((pat, ilist, defs, '-NO' in rest.split()))
    return ginc, gdef, entries

for f in sorted(os.listdir(DESC)):
    if not f.endswith('.com'):
        continue
    ginc, gdef, entries = parse_com(os.path.join(DESC, f))
    for pat, ilist, defs, disabled in entries:
        bare = re.sub(r'\.(c|cpp|h)$', '', pat)
        if disabled:
            DISABLED.add(bare)
            continue
        # only TU-file lines (or bare module names) drive TU compilation;
        # .h lines belong to header-units and would hijack same-named TUs
        if not pat.endswith(('.c', '.cpp')):
            continue
        if bare in INC_MAP:
            continue
        INC_MAP[bare] = ginc + ilist
        DEF_MAP[bare] = gdef + defs
        if '*' in bare:
            WILD.append((bare, INC_MAP[bare], DEF_MAP[bare]))

def resolve_inc(name):
    if not name.endswith(('.h', '.hpp', '.cpp', '.c')):
        name += '.h'
    p = findex.get(name) or findex.get(os.path.basename(name))
    if p is None and '/' in name:
        p2 = os.path.join(SRC, name)
        p = p2 if os.path.isfile(p2) else None
    if p:
        rel = os.path.relpath(p, SRC)
        m = os.path.join(CC_DIR, rel)
        if os.path.lexists(m):
            return m
    sh = os.path.join('/tmp/opencode/shims', os.path.basename(name))
    if os.path.isfile(sh):
        return sh  # IDL shim (livecachetypes/ilivecachesink/ilivecachespec, 迭代 79)
    return p

os.makedirs(OBJ, exist_ok=True)
limit = int(sys.argv[1]) if len(sys.argv) > 1 else len(tus)
if os.environ.get('LEGACY_DEBUG'):
    for m in os.environ['LEGACY_DEBUG'].split(','):
        print('DEBUG', m, 'INC:', INC_MAP.get(m), 'DEF:', DEF_MAP.get(m), 'disabled:', m in DISABLED)
    sys.exit(0)
TU_DEFS = {
    'OMS_DbpError': ['-DOMS_IMPLEMENTATION'],
    'LVC_LoadLibrary': ['-DOMS_IMPLEMENTATION'],
    'vcn90': ['-D_VSP009C_'],
    # OMS_Oid.hpp 的 equalExceptGeneration/isDirectPredOf 在 OMS_IMPLEMENTATION 块内
    'SQL_': ['-DOMS_IMPLEMENTATION'], 'SQL_SessionContext': ['-DOMS_IMPLEMENTATION'],
    'SQL_Statement': ['-DOMS_IMPLEMENTATION'],
    # CppSQL 实现侧: SQLCLS_IMPL 门控私有成员/friend 声明 (SAP 仅实现 TU 定义)
    'SQL_': ['-DSQLCLS_IMPL'], 'SQL_SessionContext': ['-DSQLCLS_IMPL'],
    'SQL_Statement': ['-DSQLCLS_IMPL'], 'SQL_Handle': ['-DSQLCLS_IMPL'],
    'SQL_Column': ['-DSQLCLS_IMPL'], 'SQL_ColumnDesc': ['-DSQLCLS_IMPL'],
    'SQL_ErrorHandler': ['-DSQLCLS_IMPL'],
}
TU_PREPEND = {
    'vcn90': ['gsp09.h'],
    'vkb521': ['gak00.h', 'vsp001.h'], 'vkb522': ['gak00.h', 'vsp001.h'],
    'vkb391': ['SAPDB/Logging/Log_Types.hpp'],
    'vkb560': ['SAPDB/Logging/Log_Types.hpp', 'SAPDB/Logging/Log_Transaction.hpp'],
    'vbd401': ['gbd300.h', 'gbd600.h'],
    'vbd495': ['gbd500.h', 'hbd400.h'],
    'vbd930': ['gbd900.h', 'gbd920.h'],
    'LVCMem_Allocator': ['new.h', 'gak00.h', 'ggg04.h', 'hak01.h'],
    'LVCMem_Allocator': ['new.h', 'gak00.h', 'ggg04.h', 'hak01.h'],
    'vgg999': ['SAPDB/Logging/Log_Types.hpp', 'gak00.h', 'vsp001.h'],
    'vgg06': ['ggg92.h'],
    'vbd04': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'veo38': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SysView_OMSLocks': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SysView_SysViewBase': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SysView_PascalTableObj': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'LVC_Dispatcher': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'LVC_InProcDispatcher': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'LVC_LoadLibrary': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'LVC_DispatcherParams': ['gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'LVC_KernelInterfaceInstance': ['gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
}

def run_compile():
    clean, errs = [], collections.OrderedDict()

    def classify(stderr):
        for m in WIN_MARKERS:
            if m in stderr:
                return 'windows-only (cut per REVIVAL §3)'
        if re.search(r'unknown type name ‘(LONG|DWORD|PHANDLE|HANDLE|BOOL|WINAPI)’', stderr):
            return 'windows-only (cut per REVIVAL §3)'
        if 'This Module is NMP' in stderr:
            return 'platform-excluded (NMP/Reliant Unix only)'
        for g in ('livecachetypes.h', 'sqlcatype.h', 'hsp02.h', 'gsp02.h'):
            if g in stderr:
                return 'missing generated header'
        fm = re.search(r'error: (.+)', stderr)
        if fm:
            key = re.sub(r"'[^']*'", "X", fm.group(1))[:70]
            return key
        return 'other (non-zero rc)'

    for path in tus[:limit]:
        mod = os.path.basename(path)[:-4]
        if mod in DISABLED:
            errs.setdefault('disabled in desc (-NO)', []).append(path)
            continue
        comp = BASE_CPP if path.endswith('.cpp') else BASE_C
        base_len = len(comp)
        inc_list, def_list = INC_MAP.get(mod), DEF_MAP.get(mod)
        if inc_list is None:
            for pat, il, dl in WILD:
                if fnmatch.fnmatch(mod, pat):
                    inc_list, def_list = il, dl
                    break
        for d in (def_list or []) + TU_DEFS.get(mod, []):
            comp.append(d)
        extra = []
        # 前置头 (desc inc= 缺失的类型上下文, 同 VDN 线 VDN_PREPEND_INCLUDES 模式):
        # PASCAL_BASE 基座先行 (tak00_PrivilegeSet 等 typedef 依赖 gsp00_2 宏),
        # 再 TU 专属头, 最后 desc inc= 清单
        import descinc as _dc
        for h in _dc.PASCAL_BASE + TU_PREPEND.get(mod, []):
            p = resolve_inc(h)
            if p:
                extra += ['-include', p]
        for h in (inc_list or []):
            p = resolve_inc(h)
            if p:
                extra += ['-include', p]
        src_path = os.path.join(CC_DIR, os.path.relpath(path, SRC))
        if not os.path.lexists(src_path):
            src_path = concom_file(path)  # fallback: process TU in place of mirror
        obj = os.path.join(OBJ, os.path.relpath(path, SRC).replace('/', '_')[:-4] + '.o')
        r = subprocess.run(comp + extra + [src_path, '-o', obj], capture_output=True, text=True,
                           errors='ignore')
        if os.environ.get('DUMP_CMD') and mod in os.environ['DUMP_CMD'].split(','):
            with open('/tmp/opencode/dump_%s.txt' % mod, 'w', errors='ignore') as df:
                df.write(' '.join(comp + extra) + '\n' + src_path + '\n=== stderr ===\n' + r.stderr[:3000])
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


if __name__ == '__main__':
    run_compile()
