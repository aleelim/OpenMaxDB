#!/usr/bin/env python3
# genvdnc.py — VDN 模块 → C++ 生成管线 (route C)
# collect (递归依赖) → translate_module (vdnpas) → .cpp
import os, re, sys, subprocess, glob
sys.path.insert(0, '/work/maxdb/tools')
import descinc
import vdnpas
from vdnpas import _c_param_type

SRC = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'
TOOL = '/work/maxdb/maxdb-buildtools'
PGM = os.path.join(TOOL, 'pgm')
PTOC32 = '/tmp/opencode/debext/usr/lib/maxdb/devtools/pgm/ptoc'
OUT = '/tmp/opencode/genimpl'
WORK = '/tmp/opencode/genimpl/work'
ENV = dict(os.environ)
ENV.update({'TOOL': TOOL, 'TOOLSHELL': '', 'TOOLEXT': '', 'RELVER': 'R75',
            'DBROOT': '/tmp/opencode/dbroot', 'SRC': SRC, 'OWN': SRC,
            'VMAKE_PATH': SRC + ',' + TOOL + '/sys/src',
            'PYTHONPATH': os.path.join(TOOL, 'sys/src/Python')})

_vdn_cache = {}
def vdn_path(name):
    if name in _vdn_cache:
        return _vdn_cache[name]
    p = None
    for root, dirs, files in os.walk(SRC):
        dirs[:] = [d for d in dirs if d not in ('MaxDB_DEV',)]
        if name in files:
            p = os.path.join(root, name)
            break
    _vdn_cache[name] = p
    return p

def run(cmd, **kw):
    kw.setdefault('stdin', subprocess.DEVNULL)
    kw.setdefault('timeout', 120)
    return subprocess.run(cmd, capture_output=True, text=True, errors='ignore', env=ENV, **kw)

def mfspl(name):
    src = vdn_path(name)
    if not src:
        return None
    os.makedirs(WORK, exist_ok=True)
    d, u, c = (os.path.join(WORK, name + x) for x in ('.def', '.use', '.cod'))
    # 原子写: 并行 worker 可能同时在 mfspl 同一依赖模块, 直接写目标会让
    # 另一进程读到半截 .def (导出全局 extern 丢失). 先写临时名再 replace.
    td, tu, tc = (os.path.join(WORK, '.tmp%d-%s%s' % (os.getpid(), name, x))
                  for x in ('.def', '.use', '.cod'))
    for f in (td, tu, tc):
        if os.path.exists(f):
            os.remove(f)
    run([os.path.join(PGM, 'mfspl'), src, td, tu, tc])
    if not os.path.isfile(tc):
        for f in (td, tu, tc):
            if os.path.exists(f):
                os.remove(f)
        return None
    for tmp, dst in ((td, d), (tu, u), (tc, c)):
        os.replace(tmp, dst)
    parts = []
    for f in (d, u, c):
        parts.append(open(f, errors='ignore').read() if os.path.isfile(f) else '')
    # mfspl 产物混有 C 风格注释 ('/* conversion function return codes */' 会被
    # FUNCTION 声明扫描误捕出 'return' 过程名 — vpr00c); 注释不承载语义, 统一剥离
    parts = tuple(re.sub(r'/\*.*?\*/', ' ', t, flags=re.S) for t in parts)
    return tuple(parts)

def use_modules(use_text):
    mods = []
    for m in re.finditer(r'FROM\s+\S+\s*:\s*([^;]+);', use_text, re.I):
        for tok in m.group(1).split(','):
            tok = tok.strip().lower()
            if tok:
                mods.append(tok)
    return mods

def concom(text, extra_vars=None):
    import descinc
    saved = dict(descinc.CC_VARS)
    if extra_vars:
        descinc.CC_VARS.update(extra_vars)
    try:
        return descinc.concom_text(text)
    finally:
        descinc.CC_VARS.clear()
        descinc.CC_VARS.update(saved)

def strip_use_from_lines(u):
    return re.sub(r'FROM\s+\S+\s*:\s*\w+\s*;', '', u, flags=re.I)

def collect(name, acc, depth=0, vars_extra=None):
    if name in acc or depth > 8:
        return
    acc[name] = None
    parts = mfspl(name)
    if parts is None:
        return
    d, u, c = (concom(t, vars_extra) for t in parts)
    u = strip_use_from_lines(u)
    acc[name] = (d, u, c)
    for dep in use_modules(u):
        collect(dep, acc, depth + 1, vars_extra)

_CPP_KW = {'int', 'float', 'double', 'char', 'bool', 'long', 'short', 'true', 'false',
           'signed', 'unsigned', 'void', 'union', 'enum', 'new', 'delete',
           'operator', 'template', 'class', 'struct', 'const', 'static',
           'this', 'virtual', 'public', 'private', 'protected', 'friend',
           'inline', 'explicit', 'mutable', 'namespace', 'using', 'try',
           'catch', 'throw', 'typeid', 'register', 'volatile', 'extern',
           'default', 'case', 'switch', 'do', 'while', 'for', 'return',
           'break', 'continue', 'sizeof', 'typedef', 'goto', 'auto',
           'compl', 'bitand', 'bitor', 'asm', 'wchar_t', 'exit', 'main', 'abs'}

_DEF_GVARS = None
_DEF_SIGS = None

def _def_sigs():
    """各模块 .def Define 段的导出过程: 名字 -> Pascal 参数文本 (属主接口声明).
    vpc14b 只在形式参数位提到 next_symbol (vpc14 的属主过程), 本模块 .use 无
    声明文本 → extern 没有出处 (迭代 77). 与 _def_globals 同源: .def 优先于 .use."""
    global _DEF_SIGS
    if _DEF_SIGS is not None:
        return _DEF_SIGS
    out = {}
    for f in glob.glob('/tmp/opencode/genimpl/work/*.def'):
        try:
            txt = open(f, errors='ignore').read()
        except OSError:
            continue
        txt = re.sub(r'\(\*.*?\*\)', ' ', txt, flags=re.S)
        for m in re.finditer(r'(?:PROCEDURE|FUNCTION)\s+(\w+)\s*'
                             r'((?:\(([^()]*(?:\([^()]*\)[^()]*)*)\))?)'
                             r'\s*(:\s*(\w+))?', txt, re.S):
            nm = m.group(1)
            if nm in out:
                continue  # 首个声明为准 (concom 变体的重复声明)
            out[nm] = (m.group(3) or '', m.group(5) or 'void')
    _DEF_SIGS = out
    return out
_HDR_PROTOS = None
_HDR_PROTO_PARAMS = {}

def _hdr_proto_params():
    """SAP 头原型参数 (typ, name) 对 — 定义跟随 SAP 原型用 (迭代 79)."""
    _hdr_protos()
    return _HDR_PROTO_PARAMS

# 实验性机制, 默认关闭 (迭代 62 在 37 个模块上回归, 二分确认全部出自这里)。
# 方向是对的: .use 的 Pascal 签名与 SAP 实际 C 原型会不一致 (s30eq: VAR a,b : tsp00_C3
# vs const void*), vak73 的根因即此。但开启后调用点包装要处理的类型不匹配形态很多,
# 自动补进来的头也有在 VDN TU 里编不过的。待后续用那 37 个模块作测试集逐类完成。
SAPPROTO = os.environ.get('VDN_SAPPROTO', '0') == '1'   # 调用点以 SAP 头原型为准
SAPINJECT = os.environ.get('VDN_SAPINJECT', '0') == '1'  # 自动补 include 声明该过程的 SAP 头

# VDN C++ TU 需要、desc inc= (Pascal 语义) 不提供的前置头 (同款模式见 descinc.
# TU_PREPEND_INCLUDES)。vkb7x 包络族: 经 hak01→vak001 用 tsp1_* 类型, C++ 定义在
# vsp001.h (含 tak_param_spec_ptr ← tsp1_param_spec_list, 迭代 76)。
# vkb05/61/71/75 转换缓存族: 经 hak01→vak001 用 tak00_colinfo_ptr/cak00_maxsources/
# tak00_PrivilegeSet, C++ 定义在 gak00.h (迭代 77)
VDN_PREPEND_INCLUDES = {
    'vkb73': ['vsp001.h'], 'vkb74': ['vsp001.h'],
    'vkb720': ['vsp001.h'], 'vkb721': ['vsp001.h'],
    'vkb05': ['gak00.h', 'ggg92.h'], 'vkb61': ['gak00.h'],
    'vkb71': ['gak00.h'], 'vkb75': ['gak00.h'],
}

def _types_known(tl):
    """原型里的类型是否都在 VDN 类型体系内 (可安全注入 VDN TU)。"""
    mem = vdnpas._load_sap_members()
    builtin = {'void', 'char', 'integer', 'pasbool', 'boolean', 'short', 'int',
               'long', 'unsigned', 'const', 'signed'}
    for typ in tl:
        for tok in re.findall(r'[A-Za-z_]\w*', re.sub(r'<[^>]*>', ' ', typ)):
            if tok == 'const':
                continue
            if tok in builtin or tok in mem[5] or tok in mem[4] \
                    or tok.startswith(('tsp00_', 'tsp1_', 'tgg0', 'tgg9', 'tak0')):
                continue
            return False
    return True

def _hdr_protos():
    """SAP 头 (cc_shadow/*/*.h) 的 externPascal 原型: 名字 -> [C 参数类型]。
    调用点的参数包装以此为准: .use 的 Pascal 签名与 SAP 实际 C 原型会不同
    (s30eq: .use 写 VAR a,b : tsp00_C3, 头是 const void*)。"""
    global _HDR_PROTOS
    if _HDR_PROTOS is not None:
        return _HDR_PROTOS
    protos = {}
    for f in glob.glob('/tmp/opencode/cc_shadow/*/*.h'):
        try:
            txt = open(f, errors='ignore').read()
        except OSError:
            continue
        here = []
        for m in re.finditer(r'externPascal\s+[\w:\s&*]+?\s(\w+)\s*\(', txt):
            name, i = m.group(1), m.end()
            depth, j = 1, i
            while j < len(txt) and depth:
                depth += txt[j] == '('
                depth -= txt[j] == ')'
                j += 1
            if depth or ';' not in txt[j:j + 4]:
                continue  # 不是原型 (函数体等)
            tl, pairs = [], []
            for seg in txt[i:j - 1].split(','):  # C 原型用逗号分隔参数
                toks = seg.split()
                if not toks:
                    continue
                typ = ' '.join(x for x in toks[:-1]
                               if x not in ('VAR_VALUE_REF', 'VAR_ARRAY_REF'))
                if not typ:
                    continue
                typ = re.sub(r'\*(?!\*)', ' *', typ)  # 'const void*' → 'const void *'
                if 'VAR_VALUE_REF' in toks or 'VAR_ARRAY_REF' in toks:
                    typ += ' &'
                tl.append(typ)
                pairs.append((typ, toks[-1].lstrip('&')))
            if tl:
                here.append((name, tl))
                _HDR_PROTO_PARAMS.setdefault(name, pairs)
        # 注入是按文件进行的: 文件里只要有一个原型用到 VDN 体系外的类型
        # (hkb560.h 的 Log_IOSequenceNo), 整个头就不能注入 → 其原型一概不收录
        if all(_types_known(tl) for _n, tl in here):
            for name, tl in here:
                protos.setdefault(name, tl)
    _HDR_PROTOS = protos
    return protos

def _pascal_sig_to_types(params_text):
    """Pascal 参数文本 → C 类型列表 (call-点包装的 sig 形态, 与 ext_sigs 同构)."""
    tl = []
    if not params_text:
        return tl
    for seg in _split_params(params_text):
        s2 = seg.strip()
        m_fp = re.match(r'^PROCEDURE\s+(\w+)?\s*\((.*)\)\s*$', s2, re.S | re.I)
        if m_fp:
            tl.append('void (*)(%s)' % pascal_params_to_c(m_fp.group(2)))
            continue
        is_var = s2.startswith('VAR')
        mm = re.search(r':\s*([\w<>,\s]+?)\s*$', s2)
        if mm:
            t0 = mm.group(1).strip()
            n_names = len([x for x in re.findall(r'\w+', s2[:mm.start()])
                           if x != 'VAR']) or 1
            entry = t0 + (' &' if is_var
                          or _c_param_type(t0, False).endswith(' &')
                          else '')
            tl.extend([entry] * n_names)
    return tl

def _def_globals():
    """各模块 .def VAR 段的导出全局: 名字 -> C 类型文本 (与 read_type 同一约定, 数组带 __DIMS__)。
    跨模块引用这些全局时据此补 extern (vak44 用 vak40 的 a40yes_no); 此前只索引了 .use。"""
    global _DEF_GVARS
    if _DEF_GVARS is not None:
        return _DEF_GVARS
    out = {}
    for f in glob.glob('/tmp/opencode/genimpl/work/*.def'):
        try:
            txt = open(f, errors='ignore').read()
        except OSError:
            continue
        txt = re.sub(r'\(\*.*?\*\)', ' ', txt, flags=re.S)
        # 模块级 VAR 段只可能出现在第一个 PROCEDURE/FUNCTION 之前。此前用
        # re.search 找任意 'VAR', 把过程参数表里的 (VAR p1 : T) 和过程局部的
        # VAR year : integer 也当成了导出全局 → 给无关模块发出伪 extern
        m = re.match(r'\s*VAR\b(.*?)(?=\b(?:PROCEDURE|FUNCTION|TYPE|CONST|BEGIN)\b|$)',
                     txt, flags=re.S)

        def _collect(varseg):
            for em in re.finditer(r'(\w+)\s*:\s*([^;]+);', varseg):
                gn, pty = em.group(1), em.group(2).strip()
                if gn in out or not pty:
                    continue
                try:
                    pp = vdnpas.P(None)
                    pp.toks = vdnpas.tokenize(pty)
                    pp._fold_ranges()
                    out[gn] = pp.read_type(pp)
                except Exception:
                    continue

        if m:
            _collect(m.group(1))
        # P53: 模块级 VAR 也可能在过程之后 (vgg01 的 g01hashprime) — 括号深度 0
        # 的 VAR 关键字都收 (过程头/过程局部的 VAR 在括号或过程体内, 不会误收:
        # 过程体的 VAR 在 BEGIN..END 内, .def 只含头与模块级段, 无过程体)
        i2 = 0
        depth2 = 0
        n2 = len(txt)
        while i2 < n2:
            ch = txt[i2]
            if ch == '(':
                depth2 += 1
            elif ch == ')':
                depth2 -= 1
            elif depth2 == 0 and txt.startswith('VAR', i2) \
                    and (i2 == 0 or not (txt[i2 - 1].isalnum() or txt[i2 - 1] == '_')) \
                    and (i2 + 3 >= n2 or not (txt[i2 + 3].isalnum() or txt[i2 + 3] == '_')):
                m2 = re.match(
                    r'VAR\b\s*(.*?)(?=\b(?:PROCEDURE|FUNCTION|TYPE|CONST|BEGIN)\b|$)',
                    txt[i2:], flags=re.S)
                if m2:
                    _collect(m2.group(1))
            i2 += 1
    _DEF_GVARS = out
    return out

def _split_params(params_text):
    """';' 切分参数段, 括号深度 0 才切 (过程类型参数的内层 ';' 不切, vpc14b)."""
    out, buf, depth = [], '', 0
    for ch in params_text:
        if ch == '(':
            depth += 1
        elif ch == ')':
            depth -= 1
        if ch == ';' and depth == 0:
            out.append(buf)
            buf = ''
        else:
            buf += ch
    if buf.strip():
        out.append(buf)
    return out

def pascal_params_to_c(params_text):
    """'val : tsp00_Int4; VAR dest : tsp00_C4' → 'tsp00_Int4 val, tsp00_C4 &dest'"""
    out = []
    for part in _split_params(params_text.strip().strip(';')):
        part = part.strip()
        if not part:
            continue
        m_fp = re.match(r'^PROCEDURE\s+(\w+)?\s*\((.*)\)\s*$', part, re.S | re.I)
        if m_fp:
            # 过程类型参数 (vpc14b: PROCEDURE next_symbol (VAR p1: ...; p3: integer))
            # → 函数指针, 内层参数走同一映射
            inner = pascal_params_to_c(m_fp.group(2))
            pname = m_fp.group(1) or ''
            if pname in _CPP_KW or pname in vdnpas._load_sap_members()[6]:
                pname += '_p'
            out.append('void (*%s)(%s)' % (pname, inner))
            continue
        m = re.match(r'^(VAR\s+)?([\w\s,]+?)\s*:\s*(.+)$', part, re.S | re.I)
        if m:
            is_var = bool(m.group(1))
            # 一个类型带多个名字 (VAR fn, next_fn : T): 每个名字一条参数。
            # 旧正则只认单个名字, 整段被丢弃 → 声明少参数 (vbd01 b17succ_fdir)
            for pname in [x.strip() for x in m.group(2).split(',') if x.strip()]:
                out.append(_one_param(pname, m.group(3).strip(), is_var))
    return ', '.join(out)

def _one_param(pname, ptype_pascal, is_var):
    """单个 Pascal 参数 → C 参数文本 (ptocProto 惯例)。"""
    if pname in _CPP_KW or pname in vdnpas._load_sap_members()[6]:
        pname += '_p'  # C++ 关键字或 SAP 宏名: 避免展开污染签名
    ptype0 = vdnpas._c_param_type(ptype_pascal, is_var)
    ptype = ptype0
    if ptype.endswith(' &'):
        ptype = ptype[:-2]  # 引用标记由下方统一加 &
    if ptype == 'void *':
        return f'void *{pname}'
    if is_var:
        return f'{ptype} &{pname}'
    return f'{ptype0} {pname}'  # 值传串/数组: ptocProto 也是引用

_GSIGS = None
_HDR_TEXT_CACHE = {}

def _hdr_text(hdr):
    """头文件文本: genhdr 与 cc_shadow 各子目录."""
    t = _HDR_TEXT_CACHE.get(hdr)
    if t is not None:
        return t
    for p in ('/tmp/opencode/genhdr/' + hdr,) + tuple(
            glob.glob('/tmp/opencode/cc_shadow/*/' + hdr)):
        try:
            t = open(p, errors='ignore').read()
            if t:
                break
        except OSError:
            continue
    _HDR_TEXT_CACHE[hdr] = t or ''
    return t or ''

def _hdr_declares_g(hdr, name):
    """头文件里是否有该名字的真原型 (name 后紧跟 '(')。
    仅按名字出现判定会误判: 注释/别处提到的名字 (s80uni_trans 族) 并无声明,
    误跳过我方 extern 会导致 not declared。"""
    return re.search(r'\b%s\s*\(' % name, _hdr_text(hdr))
def _global_sigs():
    """全部 .use 文件的签名索引 (跨模块调用的参数类型可用)."""
    global _GSIGS
    if _GSIGS is not None:
        return _GSIGS
    cands = {}
    for f in glob.glob('/tmp/opencode/genimpl/work/*.use'):
        try:
            u = open(f, errors='ignore').read()
        except OSError:
            continue
        u_clean = re.sub(r'\(\*.*?\*\)', ' ', u, flags=re.S)
        u_clean = re.sub(r'\{.*?\}', ' ', u_clean, flags=re.S)
        for m in re.finditer(r'(?:PROCEDURE|FUNCTION)\s+(\w+)\s*((?:\(([^()]*(?:\([^()]*\)[^()]*)*)\))?)',
                             u_clean, re.S):
            tl = []
            for seg in re.split(r';', m.group(2) or ''):
                s2 = seg.strip()
                if s2.endswith(')'):
                    s2 = s2[:-1].rstrip()  # group(2) 含闭括号
                s2 = s2.lstrip('(').strip()  # group(2) 含首 '(' (长线 bug: 首参数 VAR 丢失)
                is_var = s2.startswith('VAR')
                mm = re.search(r':\s*([\w<>,\s]+?)\s*$', s2)
                if mm:
                    t0 = mm.group(1).strip()
                    # 名字表 (VAR fn, next_fn : T): 每个名字一项, 签名长度才与实参数对齐
                    n_names = len([x for x in re.findall(r'\w+', s2[:mm.start()])
                                   if x != 'VAR']) or 1
                    entry = t0 + (' &' if is_var
                                  or _c_param_type(t0, False).endswith(' &')
                                  else '')
                    tl.extend([entry] * n_names)
            cands.setdefault(m.group(1), []).append(tl)
    # 同名多签名 (跨模块 .use 不一致): 取参数最多者 (最完整)
    s = {k: max(v, key=len) for k, v in cands.items()}
    _GSIGS = s
    return s

_GVARS = None
def _global_vars():
    """全部 .use 的 VAR 段全局变量索引 (类型注册用)."""
    global _GVARS
    if _GVARS is not None:
        return _GVARS
    v = {}
    for f in glob.glob('/tmp/opencode/genimpl/work/*.use'):
        try:
            u = open(f, errors='ignore').read()
        except OSError:
            continue
        u_clean = re.sub(r'\(\*.*?\*\)', ' ', u, flags=re.S)
        u_clean = re.sub(r'\{.*?\}', ' ', u_clean, flags=re.S)
        uparts = re.split(r'(-{5,}|PROCEDURE)', u_clean)
        for k in range(0, len(uparts), 2):
            if k > 0 and uparts[k - 1] == 'PROCEDURE':
                continue
            seg = uparts[k]
            iv = seg.find('VAR')
            if iv < 0:
                continue
            seg_scan = re.sub(r'\([^)]*\)', '(?)', seg)  # 剥过程参数表: 其中的 VAR 是参数
            iv2 = seg_scan.find('VAR')
            if iv2 < 0:
                continue
            for em in re.finditer(r'(\w+)\s*:\s*([\w<>,\s]+?)\s*;',
                                  seg_scan[iv2:]):
                v.setdefault(em.group(1), em.group(2).strip())
    _GVARS = v
    return v

# 声明在 &ifdef trace 内而调用在守卫外的模块: 编译其 .use/.cod 时局部开 trace
# (vpr01/vsp47 等的 trace 块不可编译, 全局开是错的 — 见 REVIVAL 迭代 65)
TRACE_ON = {'vak725'}
# 按模块 concom 变量: SAP 自身的 C 孪生文件 vpc14Fetch.c 第 42 行 #define PREPSTMT
# — vpc14 族按 PREPSTMT-ON 编译 (PREPSTMT-OFF 变体引用了只在该变体声明的变量,
# Pascal 侧不可能这样编译, 迭代 78)
CC_VARS_EXTRA = {'vpc14': {'PREPSTMT': 'YES'}}
# 定义跟随 SAP 原型的确认清单 (体已逐模块验证编译干净):
CONFIRMED_SWAP_PROCS = {'kb51IsObjTransUsed', 'k71inv_col_select', 'k71join_comparison'}

_PTOC_H = '/work/maxdb/maxdb-buildtools/sys/src/base/ptoc/include/ptoc.h'
_PTOC_MACRO_RETS = None

def _ptoc_macro_rets():
    """ptoc.h 指针运算宏的返回类型 (首 cast): s35inc_st → tgg_st_entry_addr 等."""
    global _PTOC_MACRO_RETS
    if _PTOC_MACRO_RETS is None:
        out = {}
        try:
            txt = open(_PTOC_H, errors='ignore').read()
        except OSError:
            txt = ''
        for m in re.finditer(r'#define\s+(\w+)\s*\([^)]*\)\s*\\\s*\n\s*\(\(\s*([\w:]+)\s*\)',
                             txt):
            out.setdefault(m.group(1), m.group(2))
        _PTOC_MACRO_RETS = out
    return _PTOC_MACRO_RETS

def gen_c(name, base_includes=(), kernel=False):
    """生成模块及依赖的 .cpp. 返回 (cpp_paths, externs, log)."""
    log = []
    acc = {}
    ve = {'kernel': 'YES'} if kernel else None
    if name in TRACE_ON:
        ve = dict(ve or {})
        ve['trace'] = 'YES'
    for k2, v2 in CC_VARS_EXTRA.get(name, {}).items():
        ve = dict(ve or {})
        ve[k2] = v2
    collect(name, acc, vars_extra=ve)
    if acc.get(name) is None:
        return [], [], ['no VDN source for ' + name]
    os.makedirs(OUT, exist_ok=True)
    vmode = {'kernel': 'YES'} if kernel else None
    cpps, externs = [], []
    pending_externs = []
    ext_vars = {}  # mod -> {全局变量名: 类型} (.use VAR 段)
    for mod, parts in acc.items():
        d, u, c = parts
        concat = d + '\n' + c
        # .use 的 extern 签名 → 枚举实参包装用
        u_clean0 = re.sub(r'\(\*.*?\*\)', ' ', u, flags=re.S)
        ev = {}
        uparts0 = re.split(r'(-{5,}|PROCEDURE)', u_clean0)
        for k in range(0, len(uparts0), 2):
            if k > 0 and uparts0[k - 1] == 'PROCEDURE':
                continue
            iv = uparts0[k].find('VAR')
            if iv < 0:
                continue
            for em in re.finditer(r'(\w+)\s*:\s*([\w<>,\s]+?)\s*;',
                                  uparts0[k][iv:]):
                ev[em.group(1)] = em.group(2).strip()
        ext_vars[mod] = ev
        ext_sigs = {}
        for m in re.finditer(r'(?:PROCEDURE|FUNCTION)\s+(\w+)\s*((?:\(([^()]*(?:\([^()]*\)[^()]*)*)\))?)',
                             u_clean0, re.S):
            tl = []
            for seg in re.split(r';', m.group(2) or ''):
                s2 = seg.strip()
                if s2.endswith(')'):
                    s2 = s2[:-1].rstrip()  # group(2) 含闭括号
                s2 = s2.lstrip('(').strip()  # group(2) 含首 '(' (长线 bug: 首参数 VAR 丢失)
                is_var = s2.startswith('VAR')
                mm = re.search(r':\s*([\w<>,\s]+?)\s*$', s2)
                if mm:
                    t0 = mm.group(1).strip()
                    # 名字表 (VAR fn, next_fn : T): 每个名字一项, 签名长度才与实参数对齐
                    n_names = len([x for x in re.findall(r'\w+', s2[:mm.start()])
                                   if x != 'VAR']) or 1
                    entry = t0 + (' &' if is_var
                                  or _c_param_type(t0, False).endswith(' &')
                                  else '')
                    tl.extend([entry] * n_names)
            ext_sigs[m.group(1)] = tl  # 无参函数也注册 (作值用需 ()); VAR 形参标 &
        # SAP 头已声明的过程: 调用点包装以头的 C 原型为准 (.use 签名可能与头不同)
        _hp = _hdr_protos()
        if SAPPROTO:  # 调用点包装以 SAP 头的 C 原型为准 (实验性, 默认关闭)
            for _pn in ext_sigs:
                if _pn in _hp:
                    ext_sigs[_pn] = list(_hp[_pn])
        d_clean0 = re.sub(r'\(\*.*?\*\)', ' ', d, flags=re.S)
        exported = set(re.findall(r'(?:PROCEDURE|FUNCTION)\s+(\w+)', d_clean0))
        exported |= set(re.findall(r'(?:PROCEDURE|FUNCTION)\s+(\w+)', u_clean0))
        merged_sigs = dict(_global_sigs())
        merged_sigs.update(ext_sigs)
        for _dk, _dv in _def_sigs().items():
            # 只补缺: .def 的过程签名不覆盖 .use/_global (vpc14b p05up2casebuf 的
            # .use 形态与实参类型更贴, def 覆盖曾致 buffer 取址误判)
            if _dk not in merged_sigs:
                merged_sigs[_dk] = _pascal_sig_to_types(_dv[0])
        merged_vars = dict(_global_vars())
        merged_vars.update(_def_globals())  # .def 是属主的声明, 优先于 .use 文本
        merged_vars.update(ext_vars.get(mod, {}))
        _rets = dict(_ptoc_macro_rets())
        _rets.update({k: v[1] for k, v in _def_sigs().items() if v[1] != 'void'})
        def _norm_sig_t(t):
            return re.sub(r'\s+', '', t.replace('&', ''))
        # 定义跟随 SAP 原型仅对确认清单开放: swap 改变形参 C 类型, 体内语义
        # (set/串/字节访问判定) 按 Pascal 类型翻译 — 盲目 swap 会让 41 个模块
        # 体内类型失配 (迭代 79 全量回守)。清单内 = 体已逐模块验证。
        _spt = {}
        for _sn, _pairs in _hdr_proto_params().items():
            if _sn not in CONFIRMED_SWAP_PROCS:
                continue
            _sig0 = merged_sigs.get(_sn)
            if _sig0 is None or len(_sig0) != len(_pairs):
                continue  # 无可比签名 (非本模块导入) → 不动
            if all(_norm_sig_t(t5) == _norm_sig_t(s5)
                   for (t5, _n5), s5 in zip(_pairs, _sig0)):
                continue  # 签名已一致: 无冲突
            _spt[_sn] = list(_pairs)
        cpp = vdnpas.translate_module(concat, mod, extern_sigs=merged_sigs,
                                      exported=exported,
                                      extern_vars=merged_vars,
                                      proc_rets=_rets,
                                      sap_param_types={k: dict(v) for k, v in _spt.items()} if _spt else {})
        # desc inc= 列表 → 类型头 include 注入 (tak/ggg 等类型来源)
        try:
            import descinc
            incs, _defs = descinc.tu_inc_def(mod + '.cpp')
        except Exception:
            incs = []
        incs = VDN_PREPEND_INCLUDES.get(mod, []) + incs
        if not incs:
            # desc 无条目 → 模块所在目录 .com 的全局 inc 行
            try:
                import descinc
                p = vdn_path(mod)
                d = os.path.basename(os.path.dirname(p)) if p else ''
                incs = descinc.GLOBAL_INC.get(d, [])
            except Exception:
                incs = []
        if not incs:
            # 仍无 → ptoc00 生成的 <mod>.h 的 include 链
            h = os.path.join('/tmp/opencode/genhdr', mod + '.h')
            if os.path.isfile(h):
                incs = [m.group(1) for m in
                        re.finditer(r'#include "([^"]+)"', open(h, errors='ignore').read())]
                incs = [x for x in incs if x not in ('gsp00.h', mod + '.h')]
        # 类型头注入补充: 模块自身 typedef 引用的类型 / externPascal 全局 → 其定义头
        try:
            tsrc = vdnpas._TYPEDEF_SRC
            esrc = vdnpas._EXTERN_SRC
        except AttributeError:
            tsrc, esrc = {}, {}
        have_inc = set(re.findall(r'#include "([^"]+)"', cpp))
        _hdr_cache = {}

        def _hdr_declares(hdr, name):
            return _hdr_declares_g(hdr, name)

        need = []
        for tm in re.finditer(r'^typedef\s+([^{;]+)\s(\w+)\s*;', cpp, re.M):
            for tok in re.findall(r'\b[A-Za-z_]\w*\b', tm.group(1)):
                hdr = tsrc.get(tok)
                if hdr and hdr not in have_inc and hdr not in need:
                    need.append(hdr)
        try:
            tneed = vdnpas._TYPE_INC_NEED
        except AttributeError:
            tneed = {}
        def _hdr_declares_type(hdr, name):
            # typedef ... name; / ENUM_TYPE_MSP00 (name / SET_TYPE_MSP00 (name —— 不含前向声明 typedef struct X X;
            return re.search(r'\btypedef\s+(?!struct\s+%s\s+%s\s*;)[^;]*\b%s\s*;'
                             r'|(?:ENUM|SET)_TYPE_MSP00\s*\(\s*%s\b' % ((re.escape(name),) * 4),
                             _hdr_text(hdr))
        for tn, hdr in sorted(tneed.items()):
            if hdr in have_inc or hdr in need or hdr == mod + '.h':
                continue  # 自身的头不注入: 会与本模块的类型/前向声明重复, 且 SAP 原头 guard 缺 #endif (vin56)
            if re.search(r'\b%s\s+\w+\s*[;,()\[]' % re.escape(tn), cpp) \
                    and not any(_hdr_declares_type(h, tn) for h in have_inc):
                need.append(hdr)  # genhdr 已有的枚举在声明里当类型用 (vsp41 zoned_type ← vsp40.h)
        for gname, hdr in sorted(esrc.items()):
            if hdr in have_inc or hdr in need:
                continue
            if re.search(r'\b%s\b' % gname, cpp) \
                    and not any(_hdr_declares(h, gname) for h in have_inc):
                need.append(hdr)
        # 宏常量出处注入已回退 (迭代 65): 宏名与普通标识符撞名, 拖入 22 个无关头
        # (gos00k.h winsock 类连锁); vpr00 类需求由 desc 全局 inc 行 (GLOBAL_INC) 覆盖
        _eps = sorted(getattr(vdnpas, '_EXTERN_PROC_SRC', {}).items()) if SAPINJECT else []
        for pname, hdr in _eps:
            if pname not in ext_sigs or pname not in _hp \
                    or hdr in have_inc or hdr in need:
                continue  # _hp: 只注入类型都在 VDN 体系内的头
            if re.search(r'\b%s\s*\(' % pname, cpp):
                need.append(hdr)  # 本模块调用了 SAP 头声明的过程: 补上该头
        for hdr in need:
            cpp = cpp.replace('#include "gsp00.h"',
                              '#include "gsp00.h"\n#include "%s"' % hdr, 1)
            have_inc.add(hdr)

        # 前向声明去重: SAP 头已声明的过程, 删我们的 extern "C" 前向 (翻译差异会冲突)
        lines2 = cpp.split('\n')
        seen_fc = set()
        keep = []
        for l in lines2:
            m4 = re.match(r'extern "C" \w+ (\w+)\(.*\);\s*$', l)
            if m4:
                nm4 = m4.group(1)
                if nm4 in seen_fc:
                    continue
                if any(_hdr_declares(h, nm4) for h in have_inc):
                    continue
                seen_fc.add(nm4)
            keep.append(l)
        cpp = '\n'.join(keep)

        # 导出过程定义跟随 SAP 头原型 (迭代 79: vkb71 k71inv_col_select 族 —
        # ptocProto 对个别参数重定型 tsp00_KeyAddr→tsp00_KeyPtr / boolean→pasbool,
        # 定义不改则 conflicting declaration 永不闭合; 参数名 ptocProto 保持不变,
        # 函数体不受影响)。仅当声明头在本 TU 的 include 集里 (冲突真实存在)。
        _hparams = _hdr_proto_params()
        lines3 = cpp.split('\n')
        for li, l3 in enumerate(lines3):
            m5 = re.match(r'extern "C" [\w:<>\s]+?\s(\w+)\s*\(', l3)
            if not m5 or m5.group(1) not in _spt:
                continue
            nm5 = m5.group(1)
            if not any(_hdr_declares(h, nm5) for h in have_inc):
                continue
            # 参数表: 从行内首个 '(' 到 ' {' / ');' 前的配对 ')' (括号感知)
            p0 = l3.index('(')
            depth, p1 = 0, p0
            for ch5 in l3[p0:]:
                depth += ch5 == '('
                depth -= ch5 == ')'
                if depth == 0:
                    break
                p1 += 1
            new_params = ', '.join('%s %s' % (t5, n5) for t5, n5 in _spt[nm5])
            lines3[li] = l3[:p0 + 1] + new_params + l3[p1:]
            # 形参变 void * 的: 体内 `* pn` 解引用失效 → 裸指针直传 (被调方 SAP
            # 原型同为指针; kb71comparison(sel, op, workbuf, * buf1, ...) 族)
            void_ps = [n5 for t5, n5 in _spt[nm5]
                       if re.search(r'void\s+\*', t5)]
            if void_ps:
                for lj in range(li + 1, len(lines3)):
                    l7 = lines3[lj]
                    if re.match(r'extern "C" [\w:<>\s]+?\s\w+\s*\(', l7) or \
                            re.match(r'static [\w:<>\s]+?\s\w+\s*\(', l7):
                        break
                    n7 = l7
                    for pn7 in void_ps:
                        n7 = re.sub(r'\*\s*\b%s\b' % re.escape(pn7), pn7, n7)
                    lines3[lj] = n7
        cpp = '\n'.join(lines3)

        if incs:
            inc_lines = '\n'.join('#include "%s"'
                                  % (x if x.endswith(('.h', '.hpp')) else x + '.h')
                                  for x in incs)
            cpp = cpp.replace('#include "gsp00.h"',
                              '#include "gsp00.h"\n' + inc_lines, 1)
        cpp_path = os.path.join(OUT, mod + '.cpp')
        open(cpp_path, 'w').write(cpp)
        cpps.append(cpp_path)
        if mod == name:
            u_clean = re.sub(r'\(\*.*?\*\)', ' ', u, flags=re.S)  # 剥 Pascal 注释
            u_clean = re.sub(r'\{.*?\}', ' ', u_clean, flags=re.S)
            for m in re.finditer(r'(PROCEDURE|FUNCTION)\s+(\w+)\s*(\(([^()]*(?:\([^()]*\)[^()]*)*)\))?\s*(:\s*(\w+))?', u_clean, re.S):
                fname = m.group(2)
                params = m.group(4) or ''
                params_c = pascal_params_to_c(params)
                ret = m.group(6) if m.group(1) == 'FUNCTION' and m.group(6) else 'void'
                pending_externs.append(f'{ret} {fname}({params_c});')
            # .def 属主过程被本模块引用 (仅形式参数位提到的 next_symbol 族):
            # 本模块 .use 无声明文本, extern 以属主 .def 签名补发 (迭代 77)
            exported_self = set(re.findall(r'(?:PROCEDURE|FUNCTION)\s+(\w+)', d_clean0))
            for dn, (dparams, dret) in _def_sigs().items():
                if dn in exported_self or dn in ext_sigs:
                    continue  # 属主自己的导出 / 本模块 .use 已有文本
                if not re.search(r'\b%s\b' % dn, cpp):
                    continue  # 本模块没引用
                params_c = pascal_params_to_c(dparams)
                pending_externs.append(f'{dret} {dn}({params_c});')
            # .use VAR 段 → 外部全局变量声明 (跳过 PROCEDURE 段内的参数 VAR)
            uparts = re.split(r'(-{5,}|PROCEDURE)', u_clean)
            for k in range(0, len(uparts), 2):
                seg = uparts[k]
                if k > 0 and uparts[k - 1] == 'PROCEDURE':
                    continue  # PROCEDURE 段: 其中的 VAR 是参数
                iv = seg.find('VAR')
                if iv < 0:
                    continue
                seg_scan = re.sub(r'\([^)]*\)', '(?)', seg)  # 剥过程参数表: 其中的 VAR 是参数不是全局
                iv2 = seg_scan.find('VAR')
                if iv2 < 0:
                    continue
                varseg = seg_scan[iv2:]
                _own = getattr(vdnpas, '_LAST_CONSTS', {})
                for em in re.finditer(r'(\w+)\s*:\s*([\w<>,\s]+?)\s*;', varseg):
                    if em.group(1) in _own:
                        continue  # 本模块常量: extern 会被展开破坏 (跨模块的不跳)
                    gn = em.group(1)
                    if gn in _CPP_KW:
                        gn += '_p'  # C++ 关键字全局 (this/exit): 统一改名
                    ty = em.group(2).strip()
                    if '__DIMS__' in ty:
                        base, dim = ty.split('__DIMS__', 1)
                        dim = dim.split('|BASES=')[0]  # P53: 下标基附注不进 C 数组尺寸
                        ext = 'extern %s %s%s;' % (base.strip(), gn, dim)
                    else:
                        ext = 'extern %s %s;' % (ty, gn)
                    if ext not in externs:
                        externs.append(ext)
    # .use 过程 extern: SAP 头已声明者跳过 (其 C 原型为准, Pascal/C 翻译差异会冲突)
    have_inc = set(re.findall(r'#include "([^"]+)"', open(
        os.path.join(OUT, name + '.cpp'), errors='ignore').read()))
    _hdr_cache2 = {}

    def _hdr_declares2(hdr, nm2):
        return _hdr_declares_g(hdr, nm2)

    def _ext_proc_name(e):
        m3 = re.match(r'\w+\s+(\w+)\s*\(', e)
        return m3.group(1) if m3 else None

    externs = [e for e in externs
               if not (not e.startswith('extern ')
                       and _ext_proc_name(e)
                       and any(_hdr_declares2(h, _ext_proc_name(e))
                               for h in have_inc))]
    externs.extend(e for e in pending_externs
                   if not (_ext_proc_name(e)
                           and any(_hdr_declares2(h, _ext_proc_name(e))
                                   for h in have_inc)))
    main_cpp = os.path.join(OUT, name + '.cpp')
    t = open(main_cpp, errors='ignore').read()
    # VDN FROM 隐式导入的全局: 其他模块的模块级 VAR 全局被本模块引用
    # 且非本模块所有 → 补 extern 声明 (vak651 的 d_sparr / vin01 的 i01g 族)
    _own_g = getattr(vdnpas, '_LAST_GVARS', set())
    _mem_types = vdnpas._load_sap_members()
    for gn2, ty2 in merged_vars.items():
        if gn2 in _own_g or gn2 in _CPP_KW:
            continue
        if gn2 in _mem_types[5] or gn2 in _mem_types[4] or gn2 in _mem_types[7]:
            continue  # 类型名/类名 (宏参数泄漏进 .use VAR 表): 不是全局变量
        if gn2 not in getattr(vdnpas, '_LAST_FOREIGN_REFS', ()):
            continue  # 只给确实被当作全局引用的名字补 extern (不是在文本里出现就算)
        ty2 = ty2.strip()
        if '__DIMS__' in ty2:
            b2, dim2 = ty2.split('__DIMS__', 1)
            dim2 = dim2.split('|BASES=')[0].strip()  # P53: 基附注不进尺寸
            if not dim2.startswith('['):
                dim2 = '[%s]' % dim2  # read_type 的维度不带括号
            ext2 = 'extern %s %s%s;' % (b2.strip(), gn2, dim2)
        else:
            ext2 = 'extern %s %s;' % (ty2, gn2)
        if ext2 not in externs:
            externs.append(ext2)
    if externs:
        # 同名冲突: 变量 extern 与无参函数声明并存 (g01optimize_outer_join
        # 在 .use 的 VAR 与 PROC 段都出现) → SAP 全局变量优先
        var_names = set()
        for e in externs:
            m2 = re.match(r'extern\s+[\w:<>,\s]+?\s(\w+)\s*;', e)
            if m2:
                var_names.add(m2.group(1))
        func_names = getattr(vdnpas, '_EXTERN_FUNC', set())
        def _ext_name(e):
            m3 = re.search(r'\b(\w+)\s*(\(|;)', e)
            return m3.group(1) if m3 else None
        externs = [e for e in externs
                   if not ((_ext_name(e) or '') in func_names
                           and e.startswith('extern '))
                   and not (re.match(r'\w+\s+\w+\s*\(\s*\)\s*;', e)
                            and (_ext_name(e) or '') in var_names
                            and (_ext_name(e) or '') not in func_names)]
        # extern 声明必须位于所有 include (含 inc= 注入的类型头) 之后,
        # 否则签名里的 tak/ggg 类型未声明
        lines = t.split('\n')
        last_inc = max(i for i, l in enumerate(lines) if l.startswith('#include'))
        # 过程 extern 包进 extern "C": 属主定义是 extern "C" (exported), 声明侧
        # 若是 C++ 链接则 mangle 不匹配 → 链接 undefined (a011u_next_symbol 族)
        proc_ext = [e for e in externs if '(' in e]
        var_ext = [e for e in externs if '(' not in e]
        block = var_ext + (['extern "C" {'] + proc_ext + ['}'] if proc_ext else [])
        lines[last_inc + 1:last_inc + 1] = [''] + block
        open(main_cpp, 'w').write('\n'.join(lines))
    return cpps, externs, log

if __name__ == '__main__':
    mod = sys.argv[1] if len(sys.argv) > 1 else 'vsp26'
    kf = '--kernel' in sys.argv
    base = ['gsp00', 'vsp001'] if mod.startswith('vsp') else ['gsp00']
    cpps, externs, log = gen_c(mod, base_includes=base, kernel=kf)
    print('generated .cpp:', cpps)
    print('externs:', len(externs))
    for l in log:
        print('log:', l[-400:])
