#!/usr/bin/env python3
# descinc.py — shared vmake-desc machinery: concom emulation, shadow mirror,
# inc=/-D maps, TU compile helper. Imported by legacycompile.py / link drivers.
import os, re, subprocess, json

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
DESC = SRC.replace('/src', '/desc')
SHADOW = '/tmp/opencode/ph_sub'
CC_DIR = '/tmp/opencode/cc_shadow'
OBJ_SAPDB = '/tmp/opencode/obj'
OBJ_LEGACY = '/tmp/opencode/legacy_obj'
OBJ_NEW = '/tmp/opencode/linkobj'

DEFS_BASE = ['-DREL30', '-DLINUX', '-DX86_64', '-DSAG', '-DBIT64', '-DSAPDB_FAST',
             '-DASSERTION_FAST_CODE', '-D_REENTRANT']
# -D_REENTRANT: SAP Linux 构建必备 (veo07.c 整文件包在 #if defined(_REENTRANT)
# 里 — 缺它 = 空对象零错误静默病; glibc 线程安全声明也依赖它, 迭代 91)
# kernel-target-only flags: applying them to client TUs activates kernel-only
# code paths (kgs references etc.) that cannot link in client executables
KERNEL_EXTRA = ['-DKERNEL', '-DUSE_KGS', '-DSOCKETS', '-DLINUX']
DEFS = DEFS_BASE + KERNEL_EXTRA  # legacy kernel-profile scan (batchcompile parity)

# --- concom emulation: vmake &if/&elsif/&else/&endif/&set control lines ---
CC_VARS = {'OS': 'UNIX', 'OSSPEC': 'LINUX', 'MACH': 'Intel', 'BIT64': 'YES'}
# trace 不默认开: vpr01 的 trace 块引用全库无声明的 kapacount, vsp47 有 writeln —
# SAP 生产构建 trace 是关的; 个别模块 (vak725: 声明在 &ifdef trace 内, 调用在
# 守卫外) 由 genvdnc.TRACE_ON 白名单按模块开
CC_CTRL_RE = re.compile(r'^[ \t]*&\s*(if|elsif|elif|else|endif|set|undef)\b', re.M | re.I)

def cc_eval(expr):
    # 控制行与变量名大小写不敏感 (源里有 & IFDEF TRACE 全大写形态); 值保持精确比较
    ccv_lower = {k.lower(): v for k, v in CC_VARS.items()}
    e = expr.strip()
    m = re.match(r'^(n?def)\s+(\w+)$', e, re.I)
    if m:
        d = m.group(2).lower() in ccv_lower
        return d if m.group(1).lower() == 'def' else (not d)
    m = re.match(r'^(\$\w+)\s+not\s+in\s+\[(.*?)\]$', e, re.I)
    if m:
        v = ccv_lower.get(m.group(1)[1:].lower(), '')
        return v not in [x.strip().rstrip(',').strip()
                         for x in m.group(2).split(',')] if v else False
    m = re.match(r'^(\$\w+)\s+in\s+\[(.*?)\]$', e, re.I)
    if m:
        v = ccv_lower.get(m.group(1)[1:].lower(), '')
        # 列表是逗号分隔 (vpc16 $OS in [ UNIX, OS2, WIN32 ]): 空白切分留尾逗号,
        # 恒 False → 分支被静默剥离
        return v in [x.strip().rstrip(',').strip()
                     for x in m.group(2).split(',')]
    m = re.match(r'^(\$\w+)\s*(=|==|!=)\s*(\S+)$', e, re.I)
    if m:
        v = ccv_lower.get(m.group(1)[1:].lower(), '')
        return (v == m.group(3)) if m.group(2) in ('=', '==') else (v != m.group(3))
    m = re.match(r'^\$(\w+)$', e, re.I)
    if m:
        v = ccv_lower.get(m.group(1)[1:].lower(), '')
        return bool(v)
    return False

def concom_text(text):
    out, stack, taken = [], [True], [False]
    for line in text.splitlines(True):
        st = line.lstrip()
        if st.startswith('&'):
            ctrl = st[1:].strip()
            low = ctrl.lower()
            if low.startswith('if'):
                act = stack[-1] and cc_eval(ctrl[2:].strip())
                stack.append(act); taken.append(act)
                continue
            if low.startswith(('elsif', 'elif')):
                if taken[-1]:
                    stack[-1] = False
                elif stack[-2]:
                    stack[-1] = taken[-1] = cc_eval(ctrl[5:].strip())
                continue
            if low.startswith('else'):
                if stack[-2]:
                    stack[-1] = not taken[-1]; taken[-1] = True
                continue
            if low.startswith('endif') or re.match(r'end\b', low):
                # SAP concom 终结符有 &endif / &end 两种变体 (vpc14 混用):
                # 只认 endif 时 &end 不弹栈, 后续块在失衡深度上误判
                stack.pop(); taken.pop()
                continue
            if low.startswith('set') and stack[-1]:
                m = re.match(r'set\s+(\w+)\s*=\s*(\S+)', ctrl, re.I)
                if m:
                    CC_VARS[m.group(1)] = m.group(2)
                continue
            if low.startswith('undef'):
                if stack[-1]:
                    m = re.match(r'undef\s+(\w+)', ctrl, re.I)
                    if m:
                        out.append('#undef %s\n' % m.group(1))
                continue
        if all(stack):
            out.append(line)
    return ''.join(out)

def concom_file(path):
    """Return path to concom-processed copy if the file has control lines."""
    text = open(path, errors='ignore').read()
    if not CC_CTRL_RE.search(text):
        return path
    dst = os.path.join(CC_DIR, os.path.relpath(path, SRC))
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    open(dst, 'w').write(concom_text(text))
    return dst

# --- file index over the whole source tree ---
findex = {}
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    for f in files:
        findex.setdefault(f, os.path.join(root, f))

# --- shadow mirror: concom-processed copies for templated files, real copies
#     for the rest (symlinks would re-anchor relative includes via realpath).
#     Per-file stat: refresh only when the source is newer than the copy. ---
PLACEHOLDER_RE = re.compile(r'<(?:PERSINFO:[^>]+|MAJOR_VERSION|MINOR_VERSION|CORRECTION_LEVEL|LC_STATE|RELSTAT|BUILD_STATE|BUILD_PREFIX|PATCHNO|PATCH_DATE|COMPANY_NAME|COPYRIGHT_RESOURCE_STRING|COPYRIGHT_STRING|PRODUCT_NAME|SAPDB_PURPOSE)>')
for root, dirs, files in os.walk(SRC):
    dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
    rel_root = os.path.relpath(root, SRC)
    dst_root = CC_DIR if rel_root == '.' else os.path.join(CC_DIR, rel_root)
    if not os.path.isdir(dst_root):
        os.makedirs(dst_root, exist_ok=True)
    for f in files:
        if not f.endswith(('.h', '.hpp', '.c', '.cpp')):
            continue
        srcf = os.path.join(root, f)
        dst = os.path.join(dst_root, f)
        try:
            if os.path.exists(dst) and os.path.getmtime(dst) >= os.path.getmtime(srcf):
                continue  # copy up to date, skip read+process entirely
        except OSError:
            pass
        text = open(srcf, errors='ignore').read()
        if CC_CTRL_RE.search(text):
            text = concom_text(text)
        if PLACEHOLDER_RE.search(text):
            # setbuildinfo.pl emu — P42 (M2, 迭代 91): COMMA_FORMATED 的 PERSINFO 是
            # Kernel_Version(VersionNumbers) 的版本号元组实参, 替 0 会变成
            # Kernel_Version(0) = NULL CompactVersionString* → 静态构造 SIGSEGV
            # (Kernel_MigrationMatrix m_ChangeInfos 首崩)
            text = PLACEHOLDER_RE.sub(
                lambda m: '7, 5, 0, 0' if ':COMMA_FORMATED' in m.group(0) else '0', text)
        # atomic write: concurrent descinc imports could interleave writes and
        # leave truncated copies behind (mtime check would then skip forever)
        tmp = dst + ('.%d.tmp' % os.getpid())
        open(tmp, 'w').write(text)
        os.replace(tmp, dst)

# every mirror subdir as -I, originals as fallback
MIR_DIRS = []
for root, dirs, files in os.walk(CC_DIR):
    MIR_DIRS.append(root)
MIR_DIRS.sort()

incdirs = ['-I' + CC_DIR, '-I' + SHADOW, '-I/tmp/opencode/shims'] + \
    ['-I' + d for d in MIR_DIRS] + \
    ['-I' + SRC, '-I' + os.path.join(SRC, 'SAPDB')]
for sub in sorted(os.listdir(os.path.join(SRC, 'SAPDB'))):
    p = os.path.join(SRC, 'SAPDB', sub)
    if os.path.isdir(p):
        incdirs.append('-I' + p)
for d in sorted(os.listdir(SRC)):
    p = os.path.join(SRC, d)
    if os.path.isdir(p) and len(d) <= 3 and d.islower():
        incdirs.append('-I' + p)

# --- desc inc=/-D maps (TU-file lines, wildcards supported) ---
DISABLED, INC_MAP, DEF_MAP, WILD = set(), {}, {}, []

def _parse_com(path):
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
        entries.append((pat, ilist, re.findall(r'-D\S+', rest), '-NO' in rest.split()))
    return ginc, gdef, entries

GLOBAL_INC = {}
for f in sorted(os.listdir(DESC)):
    if f.endswith('.com'):
        ginc, gdef, entries = _parse_com(os.path.join(DESC, f))
        for pat, ilist, defs, disabled in entries:
            bare = re.sub(r'\.(c|cpp|h)$', '', pat)
            if disabled:
                DISABLED.add(bare)
                continue
            if not pat.endswith(('.c', '.cpp')):
                # VDN 裸名行 (vak10 inc=...) 也收进 INC_MAP, 供翻译器注入 include
                if not re.fullmatch(r'[vhgsp]?[a-z]{1,4}\d+', bare):
                    continue
            if bare in INC_MAP:
                continue
            incs_all = [x.lstrip('+') for x in ginc + ilist]
            excl = {x.lstrip('-') for x in incs_all if x.startswith('-')}
            INC_MAP[bare] = [x for x in incs_all
                             if not x.startswith('-') and x not in excl]
            if ginc:
                gexcl = {x.lstrip('-') for x in ginc if x.startswith('-')}
                ginc2 = [x.lstrip('+') for x in ginc
                         if not x.startswith('-') and x.lstrip('+') not in gexcl]
                GLOBAL_INC[os.path.basename(f)[:-4]] = ginc2
            DEF_MAP[bare] = gdef + defs
            if '*' in bare:
                WILD.append((bare, INC_MAP[bare], DEF_MAP[bare]))

def tu_inc_def(relpath):
    """desc inc list + defines for a TU, by exact then wildcard match."""
    mod = os.path.basename(relpath)[:-4]
    ilist = INC_MAP.get(mod)
    defs = DEF_MAP.get(mod)
    if ilist is None:
        for pat, il, dl in WILD:
            if fnmatch.fnmatch(mod, pat):
                ilist, defs = il, dl
                break
    return ilist or [], defs or []

import fnmatch  # noqa: E402

# B4-verified pascal base set; auto-retry prepend when a TU fails to compile
PASCAL_BASE = ['ggg00.h', 'ggg04.h', 'gak00.h', 'vsp001.h']
PREPEND_CACHE_FILE = '/tmp/opencode/tu_prepend.json'
PREPEND_CACHE = json.load(open(PREPEND_CACHE_FILE)) if os.path.isfile(PREPEND_CACHE_FILE) else {}
COMP_CACHE_FILE = '/tmp/opencode/tu_compiler.json'
COMP_CACHE = json.load(open(COMP_CACHE_FILE)) if os.path.isfile(COMP_CACHE_FILE) else {}

# desc include context that cn.com's wildcard lines don't provide (verified
# empirically per TU; gsp09.h defines _VSP009C_ overloads + tsp9_rte_xerror)
TU_DEFS_MAP = {
    'sp/vsp100.cpp': ['-DVSP100_CPP'],   # P100 版本宏须在任何 gsp100.h 首含前定义 (迭代 90)
    'SAPDB/Oms/OMS_DbpError.cpp': ['-DOMS_IMPLEMENTATION'],
    'SAPDB/liveCache/LVC_LoadLibrary.cpp': ['-DOMS_IMPLEMENTATION'],
    'SAPDB/CppSQL/SQL_.cpp': ['-DSQLCLS_IMPL', '-DOMS_IMPLEMENTATION'],
    'SAPDB/CppSQL/SQL_SessionContext.cpp': ['-DSQLCLS_IMPL', '-DOMS_IMPLEMENTATION'],
    'SAPDB/CppSQL/SQL_Statement.cpp': ['-DSQLCLS_IMPL', '-DOMS_IMPLEMENTATION'],
    'SAPDB/CppSQL/SQL_Handle.cpp': ['-DSQLCLS_IMPL'],
    'SAPDB/CppSQL/SQL_Column.cpp': ['-DSQLCLS_IMPL'],
    'SAPDB/CppSQL/SQL_ColumnDesc.cpp': ['-DSQLCLS_IMPL'],
    'SAPDB/CppSQL/SQL_ErrorHandler.cpp': ['-DSQLCLS_IMPL'],
}
TU_PREPEND_INCLUDES = {
    'gg/vgg942.cpp': ['SAPDB/Logging/Log_Types.hpp'],   # hgg999 的 Log_IOSequenceNo (迭代 91)
    'kb/vkb521.cpp': ['gak00.h', 'vsp001.h'],
    'kb/vkb522.cpp': ['gak00.h', 'vsp001.h'],
    'kb/vkb391.cpp': ['SAPDB/Logging/Log_Types.hpp'],
    'kb/vkb560.cpp': ['SAPDB/Logging/Log_Types.hpp', 'SAPDB/Logging/Log_Transaction.hpp'],
    'bd/vbd401.cpp': ['gbd300.h', 'gbd600.h'],
    'bd/vbd495.cpp': ['gbd500.h', 'hbd400.h'],
    'bd/vbd930.cpp': ['gbd900.h', 'gbd920.h'],
    'gg/vgg999.cpp': ['SAPDB/Logging/Log_Types.hpp', 'gak00.h', 'vsp001.h'],
    'gg/vgg06.cpp': ['ggg92.h'],
    'bd/vbd04.cpp': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'eo/veo38.cpp': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/SystemViews/SysView_OMSLocks.cpp': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SAPDB/SystemViews/SysView_SysViewBase.cpp': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SAPDB/SystemViews/SysView_PascalTableObj.cpp': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SAPDB/SystemViews/SysView_MemoryHolders.cpp': ['gak00.h', 'ggg04.h', 'hak01.h', 'gbd00.h', 'vsp001.h'],
    'SAPDB/liveCache/LVC_Dispatcher.cpp': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/liveCache/LVC_InProcDispatcher.cpp': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/liveCache/LVC_LoadLibrary.cpp': ['ilivecachespec.h', 'gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/liveCache/LVC_DispatcherParams.cpp': ['gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/liveCache/LVC_KernelInterfaceInstance.cpp': ['gak00.h', 'gbd00.h', 'ggg04.h', 'vsp001.h'],
    'SAPDB/liveCache/MemoryManagement/LVCMem_Allocator.cpp': ['new.h', 'gak00.h', 'ggg04.h', 'hak01.h'],
    'cn/vcn10.cpp': ['gsp09.h'],
    'cn/vcn10-cli.cpp': ['gsp09.h'],
    'cn/vcn31.cpp': ['ggg00.h', 'gkb00.h'],
    'cn/vcn41.cpp': ['gsp09.h'],
    'cn/vcn52.cpp': ['gsp05.h', 'geo47.h'],
    'cn/vcn80.cpp': ['gsp09.h'],
    'cn/vcn90.cpp': ['gsp09.h'],
    'eo/veo950.c': ['heo95.h'],
    'SAPDB/DBM/Srv/Backup/Label/DBMSrvBLabel_Label.cpp': ['ggg00.h', 'gkb00.h'],
}

# dbmsrv-only modules that must never be pulled into client targets
CHASE_SKIP_BASENAMES = {'vcn12dbm'}

def resolve_inc(name):
    if not name.endswith(('.h', '.hpp')):
        name += '.h'
    p = findex.get(name) or findex.get(os.path.basename(name))
    if p is None and '/' in name:
        p2 = os.path.join(SRC, name)
        p = p2 if os.path.isfile(p2) else None
    if p:
        m = os.path.join(CC_DIR, os.path.relpath(p, SRC))
        if os.path.isfile(m):
            return m
    sh = os.path.join('/tmp/opencode/shims', os.path.basename(name))
    if os.path.isfile(sh):
        return sh  # IDL shim (livecachetypes/ilivecachesink/ilivecachespec, 迭代 79)
    return p

def compile_tu(relpath, extra_defines=None, kernel_profile=True):
    """Compile one TU. kernel_profile=True adds the kernel-only flags (KERNEL,
    USE_KGS, SOCKETS) — use False for client targets like dbmcli.
    On failure retries once with the pascal base headers forced first (B4
    pattern), caching what worked. Returns (obj|None, stderr)."""
    import json as _json
    src = os.path.join(CC_DIR, relpath)
    if not os.path.isfile(src):
        # variant source fallback: 'vcn10-cli.cpp' compiles vcn10.cpp content
        base = re.sub(r'-[a-z]+(\.c(pp)?)$', r'\1', relpath)
        src = os.path.join(CC_DIR, base) if os.path.isfile(os.path.join(CC_DIR, base)) \
            else concom_file(os.path.join(SRC, relpath))
    comp0_base = list(incdirs)  # 拷贝! 原地 += 会把前一 TU 的 -D 泄漏给后所有 TU (P46 幽灵: lzu 的 KERNEL_LZU 污染后续 client 编译)
    comp0_base += DEFS_BASE + (KERNEL_EXTRA if kernel_profile is True else [])
    # P53-DBG: VDN_DBG_QUICK=1 → SAPDB_QUICK 范围检查模式 (operator[] 越界即
    # sqlk_rangeviolation 带文件行号中止 — 定位索引基残留 bug 用)
    if os.environ.get('VDN_DBG_QUICK'):
        comp0_base += ['-DSAPDB_QUICK']
    if kernel_profile == 'cons':
        # cons/xcons 客户端: 无内核面但 NI/网络层需 SOCKETS (ven23/ven42/ven43 的
        # sql23_*/sql43_*/en42_* 全在 #ifdef SOCKETS 里, 缺它 = 符号静默消失)
        comp0_base += ['-DSOCKETS']
    if kernel_profile == 'lzu':
        # SAP -k 变体: 内核结构类型可见 (KERNEL_LZU → geo50_0.h 自定义 KERNEL),
        # 不加 SOCKETS/USE_KGS 内核链接面 — cons/xcons 类诊断客户端用它读 KGS 布局
        comp0_base += ['-DKERNEL_LZU', '-DSOCKETS']
    ilist, defs = tu_inc_def(relpath)
    comp0_base += (defs or []) + (extra_defines or [])
    # fix object name: [:-4] corrupted .c files (stripped 2 extra chars)
    objname = relpath.replace('/', '_')
    objname = objname[:-4] if objname.endswith('.cpp') else objname[:-2]
    os.makedirs(OBJ_NEW, exist_ok=True)
    obj = os.path.join(OBJ_NEW, objname + '.o')

    # PASCAL_BASE 基座先行 (tak00_PrivilegeSet 等 typedef 依赖 gsp00_2 宏, 迭代 79)
    pre = TU_PREPEND_INCLUDES.get(relpath)
    if pre is not None:
        prepend = PASCAL_BASE + pre
    else:
        prepend = PREPEND_CACHE.get(relpath, [])
    comp0_base += TU_DEFS_MAP.get(relpath, [])

    def _includes(prepend):
        extra = []
        for h in prepend + ilist:
            p = resolve_inc(h)
            if p:
                extra += ['-include', p]
        return extra

    # compile attempts: .c files may actually be C++ (SAP era: 'class' in .c);
    # each attempt = (compiler, prepend-list); cached winning combo first
    if relpath.endswith('.cpp'):
        attempts = [('g++', ['-std=c++03', '-fpermissive'], prepend),
                    ('g++', ['-std=c++03', '-fpermissive'], PASCAL_BASE)]
    else:
        gcc_flags = ['-std=gnu89', '-Dstrings', '-fcommon']
        # -fcommon (P40, 迭代 91): SAP 时代 GCC 默认合并 common symbol;
        # 新 GCC (-fno-common) 下 sp81CodePage 等tentative 全局在多 TU 重复 → 链接错
        attempts = [('gcc', gcc_flags, prepend),
                    ('gcc', gcc_flags, PASCAL_BASE),
                    ('g++', ['-std=c++03', '-fpermissive'], prepend),
                    ('g++', ['-std=c++03', '-fpermissive'], PASCAL_BASE)]
    if relpath in COMP_CACHE:
        try:
            cached = COMP_CACHE[relpath]
            cc, cp = cached[0], list(cached[1]) if isinstance(cached[1], (list, tuple)) else []
            attempts = [(cc, ['-std=c++03', '-fpermissive'] if cc == 'g++' else ['-std=gnu89'], cp)] + \
                       [(c, p) for c, p in attempts if (c, tuple(p)) != (cc, tuple(cp))]
        except Exception:
            pass
    last_err = None
    for comp_name, std_flags, prep in attempts:
        comp = [comp_name] + std_flags + ['-w', '-c', '-O0'] + comp0_base
        if 'veo420' in relpath and os.environ.get('VEO420_DEBUG'):
            print('CMD: %s' % ' '.join(comp + _includes(prep) + [src, '-o', obj]), flush=True)
        r = subprocess.run(comp + _includes(prep) + [src, '-o', obj],
                           capture_output=True, text=True, errors='ignore')
        last_err = r.stderr
        if r.returncode == 0 and os.path.isfile(obj):
            if (comp_name, tuple(prep)) != (attempts[0][0], tuple(attempts[0][2])):
                COMP_CACHE[relpath] = (comp_name, prep)
                json.dump(COMP_CACHE, open(COMP_CACHE_FILE, 'w'))
            return obj, r.stderr
    return None, last_err
