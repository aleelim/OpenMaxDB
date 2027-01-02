#!/usr/bin/env python3
# vdnpas.py — VDN pascal subset → C++ translator (route C, recursive descent).
# Subset: CONST/PROCEDURE/VAR/BEGIN..END/IF..THEN..ELSE/FOR/WHILE/REPEAT..
# UNTIL/WITH/assignments/calls/@/^/chr/ord/NIL.
# Conventions: VAR params → C++ references; field access → SAP accessor
# calls (name()); char-array assignment → memcpy (error-driven refinement).
import os, re, sys

KEYWORDS = {'CONST', 'TYPE', 'PROCEDURE', 'FUNCTION', 'BEGIN', 'END', 'IF',
            'THEN', 'ELSE', 'ELSIF', 'FOR', 'TO', 'DOWNTO', 'DO', 'WHILE',
            'REPEAT', 'UNTIL', 'WITH', 'VAR', 'CASE', 'OF', 'NIL', 'NOT',
            'MOD', 'DIV', 'TRUE', 'FALSE', 'IN', 'EXTERNAL', 'FORWARD'}

PASCAL_KW = {'BEGIN', 'END', 'IF', 'THEN', 'ELSE', 'ELSIF', 'GOTO', 'WHILE',
             'DO', 'FOR', 'REPEAT', 'UNTIL', 'CASE', 'OF', 'WITH', 'VAR',
             'CONST', 'TYPE', 'PROCEDURE', 'FUNCTION', 'LABEL', 'AND', 'OR',
             'NOT', 'DIV', 'MOD', 'IN', 'NIL', 'TRUE', 'FALSE', 'SET',
             'RECORD', 'ARRAY', 'PACKED', 'TO', 'DOWNTO', 'OTHERS', 'OTHERWISE'}

TOKEN_RE = re.compile(r'''    (?P<ws>\s+)
  | (?P<comment>\(\*.*?\*\)|\{.*?\})
  | (?P<pp>\#[^\n]*)            # ppline: Pascal 无 #, 预处理行整行跳过
  | (?P<str>'(?:\\[0-9A-Fa-f]{2}|\\|[^'\\]|'')*')
  | (?P<num>\d+\.\d+(?:[eE][+-]?\d+)?|\$[0-9A-Fa-f]+|\d+[eE][+-]?\d+|\d+)
  | (?P<id>[A-Za-z_][A-Za-z0-9_]*)
  | (?P<sym>:=|<=|>=|<>|\.\.|[-+*/%=<>()\[\],;:^@&.])
''', re.X | re.S)

_SAP_MEMBERS = None
_STR_TYPES = set()  # 字符串类类型名 (typedef 链 → OldPascalString)
_CHAR_TYPES = {'char', 'teo00_Byte', 'tsp00_Byte', 'tsp00_Code', 'unsigned char'}  # Pascal char 的 C 类型
_CI_GG = ('ci2_gg00', 'ci4_gg00', 'ci6_gg00', 'ci8_gg00')  # tgg90_Cint<N> 的 Pascal 侧串字段名
_ENUM_MAXIMA = {}  # 枚举类型名 -> 最大成员名
_LAST_CONSTS = {}  # 最近一次 translate_module 的模块自身常量
_LAST_GVARS = set()  # 最近一次 translate_module 的模块自身全局变量名
_LAST_FOREIGN_REFS = set()  # 最近一次 translate_module 里被当作全局裸名发射的名字
_TYPEDEF_SRC = {}  # typedef 名 -> 所在头文件 (include 注入)
_TYPE_INC_NEED = {}  # 模块 TYPE 段跳过的类型名 -> 定义头 (声明里当类型用时要注入)
_ANON_ENUMS = []  # 匿名枚举局部 VAR 的值 (vkb51 ReqKind : (tab_req, row_req, nil_req)): 发射为模块级 enum
_DEFINE_SRC = {}   # 头文件对象宏名 -> 所在头 (生成码引用未 include 的宏时要注入)
_ACC_RT = {}       # accessor 名 -> 返回类型 (头文件 inline accessor 声明)
_MOD_ARRAYS = {}    # 模块级 ARRAY 类型名 -> 元素类型 (chain 的 (*p)[i] 判定)
_PASCAL_ARR_BASES = None  # P53: Pascal TYPE 名(大写) -> 每维下标基 (None=未扫)
_PASCAL_FIELD_BASES = None  # P53: (记录类型大写, 字段名大写) -> 每维基
_CHAR_DEFINES = {}        # P53d: 单引号字符宏 (#define csp_x 'c') -> C 字面量
_PASCAL_SRC_ROOT = '/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src'


def _pascal_arr_bases():
    """P53: 扫 Pascal 源码树, 收集 TYPE n = ARRAY [lo..hi(,...)] OF 的每维下界.
    SAP Pascal 下标 1 基为惯例 (源树统计 2282 个 [1..] vs ~110 个 [0..]),
    少数 0/2 基按声明记录; 非字面量下界保守记 1. chain() 的 [i] 发射据此
    发射 (i)-lo, 修正 1 基语义直落 0 基容器的系统性 off-by-one.
    同时解析类型别名链 (tsp00_Region = tsp00_C8 → 指向串/数组的基)."""
    global _PASCAL_ARR_BASES
    if _PASCAL_ARR_BASES is not None:
        return _PASCAL_ARR_BASES
    reg = {}
    alias = {}  # 别名: name.upper() -> 目标类型名.upper()
    for root, dirs, files in os.walk(_PASCAL_SRC_ROOT):
        dirs[:] = [d for d in dirs if d != 'MaxDB_DEV']
        for f in files:
            if '.' in f or not f.startswith(('v', 'h', 'a', 'g', 'k', 'b', 't', 'c', 's', 'p', 'r', 'l', 'n', 'd', 'e')):
                continue
            try:
                txt = open(os.path.join(root, f), errors='ignore').read()
            except Exception:
                continue
            for m in re.finditer(r'(\w+)\s*=\s*(PACKED\s+)?ARRAY\s*\[([^\]]+)\]\s*OF', txt):
                name, dims = m.group(1).upper(), m.group(3)
                bases = []
                for d in dims.split(','):
                    mm = re.match(r'\s*([+-]?\w+)\s*\.\.', d)
                    if mm and mm.group(1).lstrip('+-').isdigit():
                        bases.append(int(mm.group(1)))
                    elif mm:
                        bases.append(0)  # 枚举/常量下界: 0 (不调整, 避免错误 -1)
                if bases:
                    reg[name] = bases
            for m in re.finditer(r'^\s*(\w+)\s*=\s*(PACKED\s+)?([A-Za-z_]\w*)\s*;', txt, re.M):
                a, tgt = m.group(1).upper(), m.group(3).upper()
                if a != tgt:
                    alias.setdefault(a, tgt)
    # 别名链解析: tsp00_Region = tsp00_C8 → [1]
    for _ in range(8):  # 链深上限
        grew = False
        for a, tgt in list(alias.items()):
            if a in reg:
                continue
            if tgt in reg:
                reg[a] = reg[tgt]
                grew = True
            elif tgt in alias and tgt not in reg:
                pass  # 下轮再追
        if not grew:
            break
    # 记录字段内联数组: TYPE n = RECORD ... f : ARRAY [lo..hi] OF ...
    field_bases = {}
    for m in re.finditer(r'(\w+)\s*=\s*(?:PACKED\s+)?RECORD\b(.*?)(?=\nEND\b|\bEND\s*[\n;]|$)', txt, re.S):
        rec, body = m.group(1).upper(), m.group(2)
        for fm in re.finditer(r'(\w+)\s*:\s*(?:PACKED\s+)?ARRAY\s*\[([^\]]+)\]\s*OF', body):
            fld, dims = fm.group(1).upper(), fm.group(2)
            bases = []
            for d in dims.split(','):
                mm = re.match(r'\s*([+-]?\w+)\s*\.\.', d)
                if mm and mm.group(1).lstrip('+-').isdigit():
                    bases.append(int(mm.group(1)))
                elif mm:
                    bases.append(0)  # 非字面量下界: 不调整
            if bases:
                field_bases.setdefault(rec, {})[fld] = bases
    globals()['_PASCAL_FIELD_BASES'] = field_bases
    _PASCAL_ARR_BASES = reg
    return reg


_MOD_SETS = set()    # 模块级 SET OF 类型名 (集合判定用)
_EXTERN_SRC = {}   # externPascal 全局变量名 -> 所在头文件 (include 注入)
_EXTERN_PROC_SRC = {}  # externPascal 过程名 -> 所在头 (缺则补 include, 原型以头为准)
_EXTERN_PROC_NOARG = set()  # externPascal 无参过程名: 当值用时须加 () (g01maxuser)
_EXTERN_FUNC = set()  # externPascal 无参函数名 (作值用需 ())

def _load_sap_members():
    """扫描头文件: ACC=inline accessor, FIELDS=数据成员, ENUMC=枚举值."""
    global _SAP_MEMBERS
    if _SAP_MEMBERS is not None:
        return _SAP_MEMBERS
    import glob, os
    acc, flds, enumc = set(), set(), set()
    defines = {}
    defines_str = {}
    typedefs = set()
    class_map = {}
    field_types = {}   # class -> {member: type}
    fields_pure = {}   # class -> set(纯数据字段名, 非 accessor)
    typedef_target = {}  # typedef 名 -> 目标类型 (追指针)
    accessor_mem = {}  # class -> set(accessor 成员 (有函数体))
    acc_re = re.compile(r'[&\s](\w+)\s*\(\s*\)\s*(?:const\s*)?\{')
    accrt_re = re.compile(r'^\s*([\w:<>,\s]+?)\s*&*\s*(\w+)\s*\(\s*\)\s*(?:const\s*)?\{', re.M)
    extproc_re = re.compile(r'^\s*externPascal\s+[\w:\s&*]+?\s(\w+)\s*\(', re.M)
    extproc_noarg_re = re.compile(r'^\s*externPascal\s+[\w:\s&*]+?\s(\w+)\s*\(\s*\)', re.M)
    fld_re = re.compile(r'^\s*[\w:<>,\s&*]+?\s(\w+)\s*;\s*$')
    enum_re = re.compile(r'^\s*(\w+)\s*,?\s*$')
    def_re = re.compile(r'^\s*#define\s+(\w+)\s*\S')
    pats = glob.glob('/tmp/opencode/genhdr/*.h')
    pats += glob.glob('/tmp/opencode/cc_shadow/*/*.h')
    pats += glob.glob('/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/*/*.h')
    for f in pats:
        try:
            txt = open(f, errors='ignore').read()
        except OSError:
            continue
        _tsrc = os.path.basename(f)
        for m in extproc_re.finditer(txt):
            _EXTERN_PROC_SRC.setdefault(m.group(1), _tsrc)
        for m in extproc_noarg_re.finditer(txt):
            _EXTERN_PROC_NOARG.add(m.group(1))
        if '()  { return' in txt or '() { return' in txt:
            for m in acc_re.finditer(txt):
                acc.add(m.group(1))
            for m in accrt_re.finditer(txt):
                # accessor 返回类型 (链尾类型传播/赋值 cast 依据)
                rt = m.group(1).strip()
                if rt and rt not in ('void', 'bool', 'inline'):
                    _ACC_RT.setdefault(m.group(2), rt)        # per-class 成员映射 (WITH 嵌套时按字段归属选宿主)
        for m in re.finditer(r'(?:typedef\s+)?(?:struct|class)\s+(\w+)[^;{()]*\{', txt):
            cname = m.group(1)
            typedefs.add(cname)  # 结构名也是 typedef 名 (ptoc00 多行形式)
            i, depth, members, lbuf = m.end() - 1, 0, set(), []
            while i < len(txt):
                c = txt[i]
                if c == '{':
                    depth += 1
                elif c == '}':
                    depth -= 1
                    if depth == 0:
                        break
                if c == '\n' and depth >= 1:
                    seg = ''.join(lbuf).strip()
                    s2 = seg[:-1].rstrip() if seg.endswith(';') else seg
                    # SAP 宏成员 (ARRAY_VAR_MSP00 (name, ...) 等): 第一参数=成员名
                    mm = re.match(r'^(ARRAY2?_(?:VAR|TYPE)_MSP00)\s*\(\s*(\w+)'
                                  r'\s*,\s*([^,)]+)\s*(?:,\s*([^,)]+)\s*)?'
                                  r'(?:,\s*([^,)]+)\s*)?\)', s2)
                    if mm:
                        args = [a.strip() for a in mm.groups()[1:] if a]
                        members.add(args[0])
                        if mm.group(1).startswith('ARRAY2'):
                            e, s0, s1 = args[1], args[2], args[3]
                            ft = 'tsp00_Array<tsp00_Array<%s, %s, %s>, %s, %s>' \
                                % (e, s1, s1, s0, s0)
                        else:
                            e = args[1]
                            s0 = args[2] if len(args) > 2 else '0'
                            ft = 'tsp00_Array<%s, %s, %s>' % (e, s0, s0)
                        field_types.setdefault(cname, {})[args[0]] = ft
                        fields_pure.setdefault(cname, set()).add(args[0])
                        lbuf = []
                        continue
                    sm2 = re.match(r'^((?:OLD)?(?:PASCAL|C)STRING)_VAR_MSP00\s*\(\s*(\w+)\s*,\s*(\w+)\s*\)', s2)
                    if sm2:
                        # 串类字段宏 (vpr00 sqlext): 类型进 field_types, rawAssign 判定有据
                        _kind2, _nm2, _sz2 = sm2.groups()
                        _cpp2 = {'OLDPASCALSTRING': 'tsp00_OldPascalString<%s>',
                                 'PASCALSTRING': 'tsp00_PascalString<%s>',
                                 'CSTRING': 'tsp00_CString<%s>'}[_kind2] % _sz2
                        members.add(_nm2)
                        field_types.setdefault(cname, {})[_nm2] = _cpp2
                        fields_pure.setdefault(cname, set()).add(_nm2)
                        lbuf = []
                        continue
                    sm = re.match(r'^(SET|SMALLSET)_VAR_MSP00\s*\(\s*(\w+)\s*,\s*(\w+)\s*,'
                                  r'\s*(\w+)(?:\s*,\s*(\w+))?\s*\)', s2)
                    if sm:
                        # 字段级集合: SET_VAR_MSP00(var, elem, max, bytes) → tsp00_Set<...>
                        # (vta01 states_td.debugging: 字段类型文本此前为空, 集合比较分支失效)
                        if sm.group(1) == 'SET':
                            ft = 'tsp00_Set<%s, %s, %s>' % (sm.group(3), sm.group(4), sm.group(5))
                        else:
                            ft = 'tsp00_SmallSet<%s, %s>' % (sm.group(3), sm.group(4))
                        field_types.setdefault(cname, {})[sm.group(2)] = ft
                        fields_pure.setdefault(cname, set()).add(sm.group(2))
                        lbuf = []
                        continue
                    mm = re.match(r'^([A-Z][A-Z0-9_]+)\s*\(\s*(\w+)', s2)
                    if mm and not ('&' in s2 or '()' in s2):
                        # 成员定义宏; 含 & / () 的是 accessor 返回类型 (ARRAY_TYPESTRING 族),
                        # 其首参是类型名, 不得当成员 (否则污染 WITH 匹配)
                        members.add(mm.group(2))
                        field_types.setdefault(cname, {})[mm.group(2)] = ''
                        fields_pure.setdefault(cname, set()).add(mm.group(2))
                        lbuf = []
                        continue
                    lm = re.search(r'(\w+)\s*\(\s*\)\s*(?:const\s*)?(\{.*\})?\s*$', s2)
                    if lm:
                        mname = lm.group(1)
                        members.add(mname)
                        mtype = s2[:lm.start()].strip().rstrip('&').strip()
                        if mtype.startswith('const '):
                            mtype = mtype[6:].strip()
                        field_types.setdefault(cname, {})[mname] = mtype
                        # `name ()` / `name () const` 结尾的行都是 accessor (体在行内或
                        # 下一行) — 不可能是纯数据字段; fields_pure 曾把多行体 accessor
                        # 误归纯字段, is_acc 排除后丢 () (vpr10 descnew)
                        fields_pure.setdefault(cname, set())
                        accessor_mem.setdefault(cname, set()).add(mname)
                    else:
                        lm = re.search(r'(\w+)\s*;\s*$', seg)
                        if lm and '(' not in seg.split(lm.group(1))[-1]:
                            mname = lm.group(1)
                            members.add(mname)
                            mtype = seg[:lm.start()].strip().rstrip('&').strip()
                            if mtype.startswith('const '):
                                mtype = mtype[6:].strip()
                            field_types.setdefault(cname, {})[mname] = mtype
                            fields_pure.setdefault(cname, set()).add(mname)
                    lbuf = []
                elif depth >= 1:
                    lbuf.append(c)
                i += 1
            if members:
                class_map.setdefault(cname, set()).update(members)
        # 匿名 ARRAY-of-RECORD 头 typedef (P10 形态): 名字进 typedefs → cpp 侧
        # _type_body 同名豁免 (头侧已修正为前提, 迭代 70); 成员双键注册 (typedef 名
        # + 结构体全文 — chain 下标经 _MOD_ARRAYS/_elem_class 落到哪个键都要能查到),
        # 否则 cpp 豁免后字段类型无出处 (vak10 mblock_info.addr 丢 cast, 迭代 71)
        for m2 in re.finditer(r'typedef\s+struct\s*\{([^{}]*)\}\s*(\w+)\s*\[[^;]*;', txt):
            aname = m2.group(2)
            typedefs.add(aname)
            body2 = m2.group(1).strip()
            skey = 'struct { %s }' % body2
            if aname not in typedef_target:
                typedef_target[aname] = skey
            mm7, fp7 = {}, set()
            for seg in body2.split(';'):
                seg = seg.strip()
                if not seg:
                    continue
                lm = re.search(r'([\w:<>,\s&*]+?)\s*&?\s*(\w+)\s*(\[[^\]]*\])?\s*$', seg)
                if lm and lm.group(2) and '(' not in seg:
                    ty = lm.group(1).strip()
                    if lm.group(3):
                        ty = ty + ' __DIMS__' + lm.group(3)
                    mm7[lm.group(2)] = ty
                    fp7.add(lm.group(2))
            if mm7:
                for rk in (aname, skey):
                    class_map.setdefault(rk, set()).update(mm7)
                    field_types.setdefault(rk, {}).update(mm7)
                    fields_pure.setdefault(rk, set()).update(fp7)
        for line in txt.splitlines():
            # 串类型宏 typedef: OLDPASCALSTRING/CSTRING/PASCALSTRING_TYPE_MSP00 (name, size)
            # → typedef_target[name] = C++ 形态 (迭代 4 的 typedef 正则不识别带 '(' 的宏 typedef,
            #   _STR_TYPES 的 typedef 链遍历因此断链 — vin09 tin_date_mask_string)
            mst = re.match(r'^\s*typedef\s+((?:OLD)?(?:PASCAL|C)STRING)_TYPE_MSP00\s*\(\s*(\w+)\s*,\s*(\w+)\s*\)', line)
            if mst:
                _kind, _nm, _sz = mst.groups()
                _cpp = {'OLDPASCALSTRING': 'tsp00_OldPascalString<%s>',
                        'PASCALSTRING': 'tsp00_PascalString<%s>',
                        'CSTRING': 'tsp00_CString<%s>'}[_kind] % _sz
                typedef_target[_nm] = _cpp
            if '(' not in line:
                m = fld_re.match(line)
                if m:
                    flds.add(m.group(1))
                m = enum_re.match(line)
                if m:
                    enumc.add(m.group(1))
            m = re.match(r'^\s*#define\s+(\w+)\s+(".*")\s*(?:/\*.*?\*/)?\s*$', line)
            if m:
                defines_str[m.group(1)] = m.group(2)
                _DEFINE_SRC[m.group(1)] = _tsrc
                continue
            m = def_re.match(line)
            if m:
                defines[m.group(1)] = line
                _DEFINE_SRC[m.group(1)] = _tsrc
                # P53d: 单引号字符宏 (#define x 'c'/'\0') → 字符注册表
                mc = re.match(r"^\s*#define\s+(\w+)\s+('(?:\\(?:x[0-9A-Fa-f]+|[0-7]{1,3}|.)|[^'\\])')\s*(?:/\*.*?\*/)?\s*$", line)
                if mc:
                    _CHAR_DEFINES[mc.group(1)] = mc.group(2)
            m = re.match(r'^\s*typedef\s+([\w:<>,\s]+?)\s*\*\s*(\w+)\s*;\s*$', line)
            if m:  # X *Y (指针 typedef): 目标带 * 保留指针信息
                typedefs.add(m.group(2))
                _TYPEDEF_SRC[m.group(2)] = _tsrc
                tgt = m.group(1).replace('struct', '').strip()
                if tgt != m.group(2):
                    typedef_target[m.group(2)] = tgt + ' *'
            else:
                m = re.match(r'^\s*typedef\s+([\w:<>,\s]+?)\s+(\w+)\s*;\s*$', line)
                if m:
                    typedefs.add(m.group(2))
                    _TYPEDEF_SRC[m.group(2)] = _tsrc
                    tgt = m.group(1).replace('struct', '').strip()
                    if tgt != m.group(2) and m.group(2) not in typedef_target:
                        typedef_target[m.group(2)] = tgt
            # 宏 typedef: *_TYPE_MSP00 (name, ...) 按宏族展开
            m = re.match(r'^\s*(?:typedef\s+)?(\w*_TYPE_MSP00)\s*\(\s*(\w+)'
                         r'\s*,\s*([^,)]+)\s*(?:,\s*([^,)]+)\s*)?'
                         r'(?:,\s*([^,)]+)\s*)?(?:,\s*([^,)]+)\s*)?\)', line)
            if m:
                is_enum = m.group(1).startswith('ENUM')
                if not is_enum and m.group(2) in typedef_target:
                    continue  # 非 ENUM 宏: 已有定义 (plain typedef 等) 优先
                typedefs.add(m.group(2))
                _TYPEDEF_SRC[m.group(2)] = _tsrc
                mac, a2, a3, a4, a5 = m.group(1), m.group(2), \
                    (m.group(3) or '').strip(), (m.group(4) or '').strip(), \
                    (m.group(5) or '').strip()
                if mac.startswith('OLDPASCALSTRING'):
                    typedef_target[a2] = 'tsp00_OldPascalString<%s>' % a3
                elif mac.startswith('SMALLSET') or mac.startswith('SET_'):
                    typedef_target[a2] = 'tsp00_SmallSet<%s, %s>' % (a3, a4 or a3)
                elif mac.startswith('ENUM'):
                    typedef_target[a2] = 'tsp00_Enum<%s, %s, %s>' % (a3, a4 or '255', a5 or 'unsigned char')
                else:
                    typedef_target[a2] = 'tsp00_Array<%s>' % a3
        # 枚举最大成员 (SET OF EnumType 的 maxSymbol): 单行/多行两种形式
        global _ENUM_MAXIMA
        for m in re.finditer(r'typedef\s+enum\s*(?:\w+\s*)?\{([^}]*)\}\s*(\w+)', txt,
                             re.S):
            members = [x.strip().rstrip(',') for x in m.group(1).split(',')
                       if x.strip()]
            if members:
                _ENUM_MAXIMA[m.group(2)] = members[-1]
        last_mem = None
        for line in txt.splitlines():
            m = re.match(r'^\s*typedef\s+enum\s+(\w+)', line)
            if m:
                last_mem = None
                continue
            m = re.match(r'^\s*\}\s*(\w+)\s*;', line)
            if m:
                if last_mem and 'enum' not in m.group(1):
                    _ENUM_MAXIMA[m.group(1)] = last_mem
                last_mem = None
                continue
            m = enum_re.match(line)
            if m:
                last_mem = m.group(1)
            m = re.match(r'^\s*externPascal\s+[\w:<>,\s]+?\s(\w+)\s*\(\s*\)\s*;\s*$', line)
            if m:
                _EXTERN_FUNC.add(m.group(1))
                continue
            m = re.match(r'^\s*externPascal\s+[\w:<>,\s]+?\s(\w+)\s*\(\s*\)\s*;\s*$', line)
            if m:
                _EXTERN_FUNC.add(m.group(1))
                continue
            m = re.match(r'^\s*externPascal\s+[\w:<>,\s]+?\s(\w+)\s*;\s*$', line)
            if m:
                _EXTERN_SRC[m.group(1)] = _tsrc
    # #else 双分支: 同名成员既有 struct 纯字段又有 class accessor → accessor 优先
    for c, accs in accessor_mem.items():
        fields_pure[c] -= accs
    # 字符串类集合: typedef 链终点为 OldPascalString 的类型名
    global _STR_TYPES
    _STR_TYPES = {'OldPascalString'}
    for n in list(typedef_target):
        tgt0 = (typedef_target.get(n) or '')
        if '*' in tgt0 or n.endswith('Ptr') or n.endswith('ptr'):
            continue  # 指针形态不是串类: tsp00_MoveObjPtr=MoveObj* 入集合曾致
                      # pointer.rawAssign 回归 (vak01/vak061, 迭代 67)
        cur, seen = n, 0
        while seen < 8:
            cur = typedef_target.get(cur)
            if cur is None:
                break
            cur = cur.replace('*', '').strip()
            if 'OldPascalString' in cur:
                _STR_TYPES.add(n)
                break
            seen += 1
    _SAP_MEMBERS = (acc, flds, enumc, defines_str, class_map, typedefs, defines, field_types, typedef_target, fields_pure)
    return _SAP_MEMBERS

def _norm_type(t):
    t = (t or '').strip()
    while t.startswith('const '):
        t = t[6:].strip()
    # 尾部 const 同样是限定符: const 重载 accessor 的返回类型带 `const` 结尾
    # (vpr10 tpr_sqlld * const → _deref_class 失败, 链类型全盲)
    return re.sub(r'\s+const$', '', t)

def _balanced_outer(s):
    """s 以 '(' 开头且该括号包住整个表达式 (中途不闭合到 0)。"""
    depth = 0
    for i, c in enumerate(s):
        if c == '(':
            depth += 1
        elif c == ')':
            depth -= 1
            if depth == 0:
                return i == len(s.rstrip()) - 1
    return False

def _resolve_t(t):
    """类型名沿 typedef 链追到底 (剥 & * const); 非 typedef 原样返回。"""
    tt = _load_sap_members()[8]
    cur = _norm_type(t).replace('&', '').replace('*', '').strip()
    for _ in range(8):
        nxt = tt.get(cur)
        if not nxt or nxt == cur:
            break
        cur = _norm_type(nxt).replace('&', '').replace('*', '').strip()
    return cur

def _strip_qual(t):
    """类型文本去掉引用标记 & 和 const 限定词 (整词; 'tak_constraintrecord' 里的 const 子串不能动)."""
    return re.sub(r'\bconst\b|&', '', t or '').strip()


def _set_params(T):
    """集合类型的 (元素类型, 上界): 沿 typedef 链找 tsp00_Set<E, M, n> / SmallSet<E, M>."""
    cur = T
    for _ in range(6):
        m = re.search(r'tsp00_(?:Small)?Set\s*<\s*([\w:]+)\s*,\s*([\w:]+|\d+)', _norm_type(cur or ''))
        if m:
            return m.group(1), m.group(2)
        nxt = _load_sap_members()[8].get(_norm_type(cur or ''))
        if not nxt or nxt == cur:
            return None
        cur = nxt
    return None


def _is_set_type(t):
    """类型是否为 SAP 集合 (tsp00_Set / tsp00_SmallSet 模板, SET_TYPE_MSP00 宏,
    或 typedef 链/模块级 SET OF 指向它们)。不用子串启发式:
    'MAX_COLUMNOFFSETS' 里的 "sets" 曾让算术赋值被当成集合运算。"""
    t = (t or '').strip()
    if not t:
        return False
    if t in _MOD_SETS:
        return True
    cur = t
    for _ in range(6):
        cur = _norm_type(cur).replace('&', '').strip()
        if re.search(r'tsp00_(Small)?Set\s*<', cur):
            return True
        if re.search(r'\b(SMALLSET_)?SET_TYPE_MSP00\s*\(', cur):
            return True
        nxt = _load_sap_members()[8].get(cur)
        if not nxt or nxt == cur:
            return False
        cur = nxt
    return False

def _is_ptr(t):
    t = _norm_type(t)
    if not t:
        return False
    mem = _load_sap_members()
    if t in mem[8]:  # typedef: 目标含 * 则是指针
        return '*' in mem[8][t]
    if t in mem[7]:   # 类型本身是已知类/union → 值语义
        return False
    tl = t.lower()
    return ('*' in t or tl.endswith('ptr') or tl.endswith('pointer')
            or tl.endswith('_p'))

def _deref_class(t):
    """指针类型 → 所指类 (typedef 目标优先). 剥不出已知类则原样返回."""
    mem = _load_sap_members()
    tt, ft = mem[8], mem[7]
    was_ptr = '*' in t          # 原始类型带 *: 指向数组时只解到数组本身 (需 (*p)[i])
    t = _norm_type(t).rstrip('*').strip()
    if '__DIMS__' in t:
        t = t.split('__DIMS__')[0].strip()  # 内联数组 VAR 注册形式
    if t in tt:
        tgt = _norm_type(tt[t]).rstrip('*').strip()
        # 数组 typedef: tsp00_Array<Elem, ...> → Elem
        m2 = re.match(r'tsp00_Array<\s*([\w:]+)', tgt)
        if m2:
            # 值数组字段 (rec.arr[i]) 直接给元素; 指针字段 (seq : ^arr) 保留数组名,
            # 由下标分支补 (*p)[i] (vkb57 k57.seq^[ix])
            ptr_form = was_ptr or '*' in _norm_type(tt[t])
            return t if ptr_form else m2.group(1)
        return tgt
    base = re.sub(r'_?ptr$', '', t, flags=re.I)
    if base != t and (base in ft or base in tt):
        return base
    return t

_BUFFER_TYPES = ('tsp00_MoveObj', 'tsp00_Buf')

# SAP Pascal basetypes 的 C++ 名映射 (源树内无 Pascal 侧声明, ptocProto 经 .typ 链解析;
# VDN 线只见 .use 文本 → 显式别名表, vsp10a/vsp32a)
_TYPE_ALIASES = {'moveobject': 'tsp00_MoveObj', 'takcachebuf': 'tsp00_TakCacheBuf',
                 'c_table': 'tsp00_Ctable', 'lcomp_result': 'tsp00_LcompResult',
                 'tgg_st_entry_addr': 'tgg00_StEntryAddr',
                 'tsp_moveobj_ptr': 'tsp00_MoveObjPtr'}

_TYPE_INTRINSICS = ('char', 'integer', 'boolean', 'real')

def _canonical_type(t):
    """类型名归一: SAP 别名 + 头文件 typedef 大小写不敏感回退 (Pascal 语义).
    内建名 (char/integer/...) 短路 — 不得被同名异大小写的头 typedef 劫持."""
    t = (t or '').strip()
    if not t or not re.fullmatch(r'[A-Za-z_]\w*', t):
        return t
    if t.lower() in _TYPE_ALIASES:
        return _TYPE_ALIASES[t.lower()]
    if t.lower() in _TYPE_INTRINSICS:
        return t.lower()
    tt = _load_sap_members()[8]
    if t in tt:
        return t
    lowmap = getattr(_canonical_type, '_lowmap', None)
    if lowmap is None or getattr(_canonical_type, '_n', 0) != len(tt):
        lowmap = {}
        for k in tt:
            lowmap.setdefault(k.lower(), k)
        _canonical_type._lowmap = lowmap
        _canonical_type._n = len(tt)
    hit = lowmap.get(t.lower())
    if hit:
        tgt = _norm_type(tt.get(hit, '') or '')
        if re.fullmatch(r'[A-Za-z_]\w*', tgt):
            return tgt  # int4→INT4→tsp00_Int4: 给 C++ 侧名 (INT4 所在头未必被 include)
        return hit
    return t

def _c_param_type(typ, is_var):
    """ptocProto 惯例: VAR buffer 类型 → void *; VAR 指针类型 → 引用;
    值传枚举包装 → _Param; 值传数组/字符串 → 引用 (ptocProto 的 arrayRefType)."""
    typ = _canonical_type((typ or '').strip())
    if typ == 'sysint':
        typ = 'tsp00_Int4'  # SAP-C RTE 机器字类型 (ven12a 汇编桩, 全库无 typedef)
    if is_var and typ in _BUFFER_TYPES:
        return 'void *'
    if is_var and _is_ptr(typ):
        return typ + ' &'  # ptocProto: VAR 指针参数 = Type VAR_VALUE_REF
    tt = _load_sap_members()[8].get(typ)
    if tt and ('tsp00_SmallSet' in tt or 'tsp00_Set' in tt):
        return typ + ' &'  # ptocProto: set 参数 → arrayRefType (引用)
    if not is_var and tt and 'tsp00_Enum' in tt:
        return typ + '_Param'
    cur = tt
    for _ in range(4):  # typedef 链追到串/数组类 → 值传也用引用 (ptocProto arrayRefType)
        if cur is None:
            break
        if cur in _STR_TYPES or 'tsp00_OldPascalString' in cur \
                or 'tsp00_Array' in cur:
            return typ + ' &'
        cur = _load_sap_members()[8].get(cur)
    return typ

def _c_type_name(e0):
    """SET 元素名的 C 类型名: typedef 链目标若也是已注册名则用之 (kb3_all_states→tkb3_all_states)."""
    tt = _load_sap_members()[8]
    t = tt.get(e0)
    if t and '*' not in t and t in tt and t in _load_sap_members()[5] \
            and not t.startswith('tsp00_'):
        return t
    return e0

def _set_max(elem):
    """SET OF <elem> 的 maxSymbol (ptoc00 setInfo 惯例: 枚举最大成员/char=255)."""
    if elem.lower() == 'char':
        return '255'
    if elem.lower() == 'boolean':
        return '1'  # ARRAY[boolean] OF T: false..true → 2 个元素
    cur, seen = elem, 0
    while seen < 8:
        for cand in (cur, cur + '_Enum', cur.rstrip('_Param')):
            if cand in _ENUM_MAXIMA:
                return _ENUM_MAXIMA[cand]
        nxt = _load_sap_members()[8].get(cur)
        if nxt is None:
            break
        cur = nxt.replace('*', '').strip()
        seen += 1
    return '255'

def _elem_class(cls, _d=0):
    """数组类型的元素类 (tsp00_Array<Elem, ...> → Elem; X_ptr 先剥壳)."""
    if _d > 8:
        return cls
    cls = _norm_type(cls)
    if '__DIMS__' in cls:  # 内联数组 VAR 的注册形式 → 元素类
        return _elem_class(cls.split('__DIMS__')[0].strip(), _d + 1)
    m = re.match(r'tsp00_Array\s*<\s*([\w:]+\s*\*?)', cls)
    if m:
        return m.group(1).strip()  # 直接的数组类型 (宏成员注册形式)
    tt = _load_sap_members()[8]
    tgt = tt.get(cls)
    if tgt:
        m = re.match(r'tsp00_Array\s*<\s*([\w:]+\s*\*?)', tgt)
        if m:
            return m.group(1).strip()  # 元素 (含指针元素 tsp00_Void*)
        # 非 typedef 指针: 追目标 (tsp00_MoveObj → tsp00_Void → operator[])
        # 直接别名也追 (tsp_decimal_presentation → tsp00_DecimalPresentation, vsp44);
        # 原守卫 `clean in tt` 要求目标也是 typedef 名, 值别名链在此断裂
        clean = _norm_type(tgt)
        if clean != cls:
            return _elem_class(clean, _d + 1)
    low = cls.lower()
    if '*' in cls or low.endswith('ptr') or low.endswith('pointer'):
        nxt = _deref_class(cls)
        if nxt == cls:
            return cls  # 自引用 typedef
        return _elem_class(nxt, _d + 1)
    return cls

def _field_type(cls, fld):
    """查类的成员类型 (含 _F 后缀字段). 类域优先, _ACC_RT 仅兜底."""
    if not cls:
        return None
    mem = _load_sap_members()
    ft = mem[7].get(_norm_type(cls), {})
    if fld in ft:
        return ft[fld]
    if fld + '_F' in ft:
        return ft[fld + '_F']
    # 数组类型: 元素类的同名字段
    elem = _elem_class(cls)
    if elem != cls:
        r = _field_type(elem, fld)
        if r is not None:
            return r
    # 指针 typedef: 剥壳后查所指类
    if _is_ptr(_norm_type(cls)):
        nxt = _deref_class(cls)
        if nxt != cls:
            return _field_type(nxt, fld)
    # 类域未命中: 全局 accessor 返回类型兜底 (跨类同名 accessor 会污染,
    # 因此最后才查)
    return _ACC_RT.get(fld)

def _member(name, cls=None):
    """链式成员名: 统一返回裸名 (token 流的 () 自然跟随 accessor)."""
    return name

def tokenize(text):
    toks, i, n = [], 0, len(text)
    while i < n:
        m = TOKEN_RE.match(text, i)
        if not m:
            raise SyntaxError(f'lex error at {i}: {text[i:i+30]!r}')
        kind = m.lastgroup
        if kind not in ('ws', 'comment', 'pp'):
            v = m.group()
            if kind == 'id' and v.upper() in PASCAL_KW:
                v = v.upper()  # 小写关键字源 (vkb71) → 统一大写匹配
            toks.append((kind, v))
        i = m.end()
    toks.append(('eof', ''))
    return toks

class P:
    """Recursive-descent translator for one module."""

    def __init__(self, type_sizes=None):
        self.tsizes = type_sizes or {}
        self.consts = {}
        self.out = []
        self.indent = 0
        self.with_stack = []       # (prefix, is_ptr)
        self.consts = {}           # 常量名 -> C 字面量
        self.const_sizes = {}      # 常量名 -> 字节数
        self.proc_sigs = {}        # 过程名 -> [参数类型]
        self._sr_n = 0             # 集合区间循环计数
        self._last_record_fields = []  # read_type 未走到记录分支时也要可读 (vak16/vak361)
        self.foreign_refs = set()     # 被当作全局裸名发射的名字 (跨模块全局补 extern 用)
        self.imported_names = set()  # extern_vars 的名字 (导入的全局)
        self.own_mod = set()       # 本模块声明的模块级变量名
        self.own_fn = set()        # 当前函数声明的参数/局部变量名
        self.enum_val_params = set()  # 当前函数值传的枚举形参 (C++ 类型 X_Param)
        self.last_arg_vals = []
        self.var_types = [{}]      # name → type
        self.var_ptr = [{}]        # name → bool (pointer semantics)
        self.pos = 0
        self.toks = []
        self.log = []              # 翻译期警告 (gen_c 侧收集)

    # ---- token helpers ----
    def tk(self, off=0):
        i = min(self.pos + off, len(self.toks) - 1)
        return self.toks[i]

    def accept(self, kw):
        k, v = self.tk()
        if v == kw:
            self.pos += 1
            return True
        return False

    def expect(self, kw):
        if not self.accept(kw):
            raise SyntaxError(f'expected {kw} at line {self.tk(0)[2] if len(self.tk(0)) > 2 else self.pos}, got {self.tk()[1]!r}')

    # ---- lexer-level: comments/strings already tokenized ----
    def strip_cs(text):
        out, i, n = [], 0, len(text)
        while i < n:
            c = text[i]
            if c == '/' and i + 1 < n and text[i+1] == '/':
                j = text.find('\n', i); i = n if j < 0 else j
            elif c == '/' and i + 1 < n and text[i+1] == '*':
                j = text.find('*/', i+2); i = n if j < 0 else j+2; out.append(' ')
            elif c in '"\'':
                q = c; i += 1
                while i < n and text[i] != q:
                    if text[i] == '\\': i += 1
                    i += 1
                i += 1; out.append('X')
            else:
                out.append(c); i += 1
        return ''.join(out)

    # ---- expression translation (tokens → C text until stop) ----
    EXPR_STOP_EXTRA = {'THEN', 'DO', 'ELSE', 'ELSIF', 'TO', 'DOWNTO', 'UNTIL',
                       'END', ';', 'OTHERWISE', 'OTHERS'}  # OTHERWISE: 无分号的 ELSE 分支后紧跟 (vgg03)

    def expr(self, stops=()):
        return self.parse_expr(stops=stops)

    def parse_expr(self, stops=()):
        """Collect the expression tokens until a stop token (top level).
        Returns the C text; advances pos past it."""
        parts = []
        start_pos = self.pos
        depth = 0
        while self.pos < len(self.toks):
            k, v = self.tk()
            if k == 'eof':
                break
            import os as _od
            if _od.environ.get('VDN_DBG') and v == 'THEN':
                import sys as _s2
                print('DBG-THEN depth=%d pos=%d parts=%r' % (depth, self.pos, ' '.join(parts)[:120]), file=_s2.stderr)
            if depth == 0:
                if k == 'id' and (v in self.EXPR_STOP_EXTRA or v in stops):
                    break
                if k == 'sym' and v in (';', ',', ')', ':') and stops:
                    if ')' in stops or ';' in stops or ',' in stops:
                        if v in (stops or ()):
                            break
                        if v in (';',):
                            break
            if v in ('(', '['):
                depth += 1
            elif v in (')', ']'):
                depth -= 1
                if depth < 0 and ('' ')' in stops or ']' in stops):
                    break
            if k == 'id':
                vu = v.upper()
                if vu in ('SUCC', 'PRED', 'CHR', 'ODD', 'TRUNC', 'ROUND'):
                    if self.tk(1)[1] == '(':
                        self.pos += 1
                        arg, self.pos, _, _t = self.call_args(self.pos, stops={')'} | set(stops))
                        tpl = {'SUCC': '((%s) + 1)', 'PRED': '((%s) - 1)',
                               'CHR': '(char) (%s)', 'ODD': '((((%s) %% 2)) != 0)',
                               'TRUNC': '(tsp00_Int4) (%s)', 'ROUND': '(tsp00_Int4) (%s)'}
                        parts.append(tpl[vu] % arg)
                        continue
                    # 无括号: 是同名变量 (如局部 trunc), 走普通 chain
                if vu == 'ORD':
                    self.pos += 1
                    if self.tk()[1] == '(':
                        arg, self.pos, _, _t = self.call_args(self.pos, stops={')'} | set(stops))
                        # P53b: ord('x') → (int)'x' — 单字符串字面量是 char, 不是地址
                        mo0 = re.fullmatch(r'"(\\[^"]*|\\.|[^"\\])"', arg.strip())
                        if mo0:
                            parts.append("(int) '%s'" % mo0.group(1))
                        else:
                            parts.append('(int) (%s)' % arg)
                    else:
                        t2, self.pos = self.chain(self.pos)
                        mo0 = re.fullmatch(r'"(\\[^"]*|\\.|[^"\\])"', t2.strip())
                        if mo0:
                            parts.append("(int) '%s'" % mo0.group(1))
                        else:
                            parts.append('(int) (%s)' % t2)
                    continue
                if vu == 'IN':
                    # x in [a,b] → ((x)==(a)||...);  x in s → s.includes(x)
                    end = len(parts) - 1
                    if end >= 0 and parts[end].endswith(')'):
                        depth2, start = 0, end
                        while start >= 0:
                            t = parts[start]
                            depth2 += t.count(')') - t.count('(')
                            if depth2 == 0:
                                break
                            start -= 1
                        lhs = ' '.join(parts[start:end + 1])
                        del parts[start:]
                    else:
                        lhs = parts.pop() if parts else ''
                    self.pos += 1
                    k2, v2 = self.tk()
                    if k2 == 'sym' and v2 == '[':
                        self.pos += 1
                        elems = []
                        while True:
                            elems.append(self.expr(stops={',', ']'}))
                            if self.accept(']'):
                                break
                            if not self.accept(','):
                                break
                        conds = []
                        for e in elems:
                            lo_hi = re.split(r'\s*\.{2,3}\s*', e)
                            if len(lo_hi) == 2:
                                conds.append('((%s) >= (%s) && (%s) <= (%s))'
                                             % (lhs, lo_hi[0], lhs, lo_hi[1]))
                            else:
                                conds.append('(%s) == (%s)' % (lhs, e))
                        parts.append('(' + ' || '.join(conds) + ')')
                    else:
                        paren = self.tk() == ('sym', '(')
                        paren_close_pending = False
                        if paren:
                            # x in ( SET ): 括号裹集合 — 剥括号后取链
                            # (vak685: chain 起点在 '(' 把括号当链文本, sset 位置
                            #  错乱 → 括号失衡 → 整模块原文倾倒)
                            self.pos += 1
                            sset, self.pos = self.chain(self.pos)
                            # accept 失败 (= '+' 等) 时闭括号悬挂, ± 循环后补消费
                            paren_close_pending = not self.accept(')')
                        else:
                            sset, self.pos = self.chain(self.pos)
                        # x in (s ± [lits] ± s2 ...) → includes/== 链 (免临时)
                        # s 里有未翻译的区间字面量 ([vt_enter..vt_cmd_key] * S, vin57):
                        # g++ 把 [a...b] 当 lambda → 临时集包装 (类型取最后一个
                        # 集合操作数 — 括号表达式 chain_tail 解析不了)
                        rngs = re.findall(r'\[\s*[^\[\]]*\.\.[^\[\]]*\]', sset)
                        if rngs:
                            # x in ([区间] * S) ⟺ x∈区间 ∧ x∈S — 合取直出,
                            # 免临时集免积 (Set/SmallSet 实例化不同无 operator*, vin57)
                            conds3 = []
                            s3 = sset
                            for L3 in rngs:
                                lo_hi3 = re.split(r'\s*\.{2,3}\s*', L3[1:-1].strip())
                                if len(lo_hi3) == 2:
                                    conds3.append(
                                        '((int)(%s) >= (int)(%s) && (int)(%s) <= (int)(%s))'
                                        % (lhs, lo_hi3[0], lhs, lo_hi3[1]))
                                s3 = s3.replace(L3, '', 1)
                            s3 = re.sub(r'\(\s*\*\s*', '(', s3)
                            s3 = re.sub(r'\s*\*\s*\)', ')', s3).strip()
                            s3 = re.sub(r'^[\s*+\-]+|[\s*+\-]+$', '', s3)
                            if s3.startswith('(') and s3.endswith(')'):
                                s3 = s3[1:-1].strip()
                            if s3 and s3 != '*':
                                conds3.append('(%s).includes(%s)' % (s3, lhs))
                            parts.append('(' + ' && '.join(conds3) + ')')
                            continue
                        pos_terms = ['(%s).includes(%s)' % (sset, lhs)]
                        neg_terms = []
                        while self.tk()[0] == 'sym' and self.tk()[1] in ('+', '-'):
                            vop = self.tk()[1]
                            save = self.pos
                            self.pos += 1
                            if self.tk() == ('sym', '['):
                                self.pos += 1
                                elems = []
                                while True:
                                    elems.append(self.expr(stops={',', ']'}))
                                    if self.accept(']'):
                                        break
                                    if not self.accept(','):
                                        break
                                conds = []
                                for e in elems:
                                    lo_hi = re.split(r'\s*\.{2,3}\s*', e)
                                    if len(lo_hi) == 2:
                                        conds.append('((%s) >= (%s) && (%s) <= (%s))'
                                                     % (lhs, lo_hi[0], lhs, lo_hi[1]))
                                    else:
                                        conds.append('(%s) == (%s)' % (lhs, e))
                                term = '(' + ' || '.join(conds) + ')' if conds else 'false'
                            else:
                                o, self.pos = self.chain(self.pos)
                                if not _is_set_type(self.last_type or ''):
                                    self.pos = save  # 普通算术 +/-: 交还外层表达式
                                    break
                                term = '(%s).includes(%s)' % (o, lhs)
                            (pos_terms if vop == '+' else neg_terms).append(term)
                        if paren_close_pending and self.tk() == ('sym', ')'):
                            self.pos += 1  # IN 裹括号闭合 (accept 在 '+' 失败未消费)
                        parts.append('(' + ' || '.join(pos_terms)
                                     + ''.join(' && !%s' % t for t in neg_terms) + ')')
                    continue
                if v in ('AND', 'OR'):
                    parts.append('&&' if v == 'AND' else '||')
                elif v == 'NOT':
                    parts.append('!')
                elif v == 'MOD':
                    parts.append('%')
                elif v == 'DIV':
                    parts.append('/')
                elif v == 'NIL':
                    parts.append('0')
                elif v in ('TRUE', 'FALSE'):
                    parts.append(v.lower())
                elif v in self.EXPR_STOP_EXTRA or v in stops:
                    # 关键字但不是操作符 (如 ord 的参数里的?) — passthrough
                    parts.append(v)
                else:
                    txt, self.pos = self.chain(self.pos)
                    # 有签名的函数调用 (RHS 侧): 参数包装 → g++ 语句表达式
                    if self.tk()[1] == '(':
                        base0 = txt.split()[0].split('.')[0].split('->')[0].strip()
                        # P53c: s35func_ptr(proc(args)) = SAP Pascal 过程参数半应用 —
                        # ptoc 惯例: 只取过程地址经整数中转, 绝不执行调用
                        # (vkb71 kb71op_call[op] := s35func_ptr(kb71op_nextval(_t,_s,_st));
                        #  直译会真的跑一次 nextval → vbegexcl(g08surrogate) SEGV)
                        if base0 == 's35func_ptr':
                            args, self.pos, vals, tys = self.call_args(self.pos, stops)
                            m_fp = re.match(r'\s*([A-Za-z_]\w*)\s*\(', vals[0]) if vals else None
                            fp = m_fp.group(1) if m_fp else (vals[0].strip() if vals else '')
                            parts.append('s35func_ptr((tgg00_BasisError)%s)' % fp)
                            continue
                        self._last_call_base = base0
                        sig0 = self.proc_sigs.get(base0)
                        import os as _o9
                        if _o9.environ.get('VDN_DBG') and base0 == 'kb50IsValidCollisionEntry':
                            import sys as _s9
                            print('DBG call base0=%r sig0=%r' % (base0, sig0), file=_s9.stderr)
                        if sig0:
                            args, self.pos, vals, tys = self.call_args(self.pos, stops)
                            tmps, nv = [], []
                            for vi, av in enumerate(vals):
                                nv.append(self._wrap_arg(
                                    av, sig0[vi] if vi < len(sig0) else '', tmps))
                            call = '%s(%s)' % (txt, ', '.join(nv))
                            if self.tk() == ('sym', '[') or \
                                    (self.tk() == ('sym', '^') and self.tk(1) == ('sym', '[')):
                                # ptoc 指针宏调用结果的 [i] (^ [i]) 是字节访问 (vkb71
                                # s35add_moveobj_ptr(...) [1] / (...)^ [1]; void* 索引在
                                # C++ 非法) — 剥 ^ 按 ((char *)call)[i] 发
                                rt1 = _strip_qual(_canonical_type(
                                    getattr(self, 'proc_rets', {}).get(base0, '') or '')) \
                                    if getattr(self, 'proc_rets', None) else ''
                                if rt1 and _is_ptr(rt1) \
                                        and _deref_class(rt1) in ('tsp00_Void', 'tsp00_MoveObj'):
                                    self.pos += 1 + (1 if self.tk() == ('sym', '^') else 0)
                                    idxs = []
                                    while True:
                                        idx = self.expr(stops={',', ']'})
                                        idxs.append(idx)
                                        if self.accept(']'):
                                            break
                                        if not self.accept(','):
                                            break
                                    parts.append('((char *)(%s))[%s]'
                                                 % (call, ']['.join(idxs)))
                                    continue
                            if tmps:
                                parts.append('__extension__ ({ %s %s; })'
                                             % (' '.join(tmps), call))
                            else:
                                parts.append(call)
                            continue
                    parts.append(txt)
                    continue
            elif k == 'str':
                parts.append(self.pstr(v))
            elif k == 'num':
                parts.append('0x' + v[1:] if v.startswith('$') else v)
            elif k == 'sym':
                if v == '=':
                    parts.append('==')
                elif v == '<>':
                    parts.append('!=')
                elif v == '@':
                    parts.append('&')
                elif v == '^':
                    if self.tk(1)[1] == '.' and self.tk(2)[0] == 'id':
                        # call^.fld: 链在调用处断裂 (parse_expr 的 call 分支) —
                        # 指针解引用 + 按返回类型的 accessor 判定 (vkb71 s35inc_st ^ .eop_out;
                        # s35inc_st 是 ptoc.h 指针运算宏, 返回类型取宏首 cast)
                        self.pos += 2  # 越过 '^' '.' → fld (循环尾推进再越过 fld)
                        fld = self.tk()[1]
                        ret0 = getattr(self, 'proc_rets', {}).get(
                            getattr(self, '_last_call_base', None) or '', '')
                        dc = _deref_class(_strip_qual(_canonical_type(ret0))) if ret0 else ''
                        mem1 = _load_sap_members()
                        is_acc = fld in mem1[4].get(_norm_type(dc), set()) \
                            and fld not in mem1[9].get(_norm_type(dc), set())
                        parts.append('->' + fld + ('()' if is_acc else ''))
                    else:
                        parts.append('')  # 解引用并入链
                else:
                    parts.append(v)
            else:
                parts.append(v)
            self.pos += 1
        if self.pos == start_pos and not parts:
            self.pos += 1  # 防御: 停于非参 token 未消费, 强制推进防死循环
        return self._str_compare(parts)

    def _str_nonstr(self, name):
        """裸标识符确定非串类: 变量类型已知且非串, 或头文件宏/CONST."""
        if '.' in name or '[' in name:
            return False
        t = self.type_of(name)
        if t:
            return t not in _STR_TYPES
        mem = _load_sap_members()
        return name in mem[6] or name in mem[3]

    def _chain_tail_type(self, text):
        """链文本逐段求类型: 变量/WITH 宿主类型 + 逐字段/_ACC_RT. None=未知.
        段里的下标先去掉 (cr_columns [i] → cr_columns), 字段是数组时下一步查元素的字段。"""
        # 下标换成标记 '[]' 再按 '.' 切 (下标表达式里也有 '.'); 带标记的段要取元素类型
        # 剥括号要逐层 (vak681: mt_arr [jir_best_jstrat [_actual_table] . bjr_mtab_ind] —
        # 单层正则会把内层 ] 先吃掉, 留下孤儿 ']' 使尾字段查不到)
        text = text.strip()
        prev = None
        while prev != text and '[' in text:
            prev = text
            text = re.sub(r'\[[^\]\[]*\]', '\x00', text)
        text = re.sub('\x00+', '\x00', text).replace('\x00', '[]')
        segs = re.split(r'\.|->', text)
        ids = [re.sub(r'[()*&]|\[\]', '', t).strip() for t in segs]
        idxed = ['[]' in t for t in segs]
        if not any(ids) or not ids[0]:
            return None
        cur = self.type_of(ids[0])
        if not cur:
            for prefix, _ptr, typ in reversed(self.with_stack):
                if re.search(r'\b%s\b' % re.escape(ids[0]), prefix or ''):
                    cur = typ
                    break
        if not cur:
            cur = _ACC_RT.get(ids[0])
        if cur and '__DIMS__' in cur:
            cur = cur.split('__DIMS__')[0].strip()  # 数组变量: 去掉维度后缀即元素类型 (vkb78)
        mem8 = _load_sap_members()[8]

        def _elem(t, indexed):
            """数组 (字段/模块数组) 或被下标的 ^ARRAY 指针 → 元素类型."""
            tgt = mem8.get(_norm_type(t)) or ''
            m = re.match(r'tsp00_Array\s*<\s*([\w:]+)', _norm_type(tgt)) \
                or re.match(r'ARRAY\w*\(\s*([\w:]+)\s*,', _norm_type(t))
            if m and indexed:
                return m.group(1)
            if indexed and _is_ptr(t) and re.match(r'tsp00_Array\s*<\s*([\w:]+)', _norm_type(tgt)):
                return re.match(r'tsp00_Array\s*<\s*([\w:]+)', _norm_type(tgt)).group(1)
            if indexed and _is_ptr(t):
                # 指针→数组名→tsp00_Array<E>: 多跳解到元素 (vsp82 subcode_ptr^ [i],
                # 元素是 tsp8_subcode_ptr; 单跳 target 只是数组名, 提不出元素)
                cur2, hops = _norm_type(t), 0
                while hops < 4:
                    m2 = re.match(r'tsp00_Array\s*<\s*([\w:]+)',
                                  _norm_type(mem8.get(cur2) or ''))
                    if m2:
                        return m2.group(1)
                    nxt2 = _deref_class(cur2)
                    if nxt2 == cur2:
                        break
                    cur2 = nxt2
                    hops += 1
                return t
            return t
        cur = _elem(cur, idxed[0])
        for n, seg in enumerate(ids[1:]):
            if not cur or not seg:
                return None
            cur = _field_type(_norm_type(cur), seg)
            if cur is None:
                return None
            cur = _elem(cur, idxed[n + 1])
        return _strip_qual(cur) or None

    @staticmethod
    def _lit_elems(s):
        """'[a, b]' → ['a', 'b']; 非字面量返回 None。"""
        if not re.fullmatch(r'\[\s*.*\s*\]', s.strip()):
            return None
        return [e.strip() for e in s.strip()[1:-1].split(',') if e.strip()]

    def _set_inter_empty(self, A, B, op):
        """A * B (=|<>) [] → 交集判空表达式; 无法处理返回 None。
        字面量参与时用 includes 链; 集合×集合用 A∩B = ∅ ⟺ A\\B = A
        (tsp00_Set 有 intersectOf, SmallSet 没有; delSet + equal 两者都有)。"""
        ne = (op == '!=')
        ea, eb = self._lit_elems(A), self._lit_elems(B)

        def lit_in(S, es):
            if any('..' in e for e in es):
                return None
            cs = ['(%s).includes(%s)' % (S, e) for e in es]
            return '(' + ' || '.join(cs) + ')' if cs else 'false'

        # 字面量含区间元素 ([vt_red..vt_light_blue]): includes 无法枚举 →
        # 临时集 _ip0 = 字面量 (区间走 _set_range_add 循环), _ip0.delSet(B) 后
        # 与原字面量副本比等: 不等 ⟺ 交集非空 (迭代 61 delSet+equal 同构)
        ea_has_range = ea is not None and any('..' in e for e in ea)
        eb_has_range = eb is not None and any('..' in e for e in eb)
        if (ea_has_range or eb_has_range) and not (ea is not None and eb is not None):
            Lt = A if ea is not None else B
            Sx = B if ea is not None else A
            t = self._chain_tail_type(Sx) or self._chain_tail_type(Lt) \
                or 'tsp00_SmallSet<int, 8>'
            lb0 = self._set_lit_stmt('_ip0', Lt, clear=True)
            lb1 = self._set_lit_stmt('_ip1', Lt, clear=True)
            return ('__extension__ ({ %(t)s _ip0; %(t)s _ip1; %(b0)s; %(b1)s; '
                    '_ip0.delSet(%(S)s); %(res)s; })'
                    % {'t': t, 'b0': lb0, 'b1': lb1, 'S': Sx,
                       'res': '!(_ip0.equal(_ip1))' if ne else '(_ip0.equal(_ip1))'})

        if ea is not None and eb is None:
            inner = lit_in(B, ea)
        elif eb is not None and ea is None:
            inner = lit_in(A, eb)
        elif ea is not None and eb is not None:
            cs = ['(%s) == (%s)' % (x, y) for x in ea for y in eb
                  if '..' not in x and '..' not in y]
            inner = '(' + ' || '.join(cs) + ')' if cs else 'false'
        else:
            T = self._chain_tail_type(A) or self._chain_tail_type(B) \
                or (self.last_type or '')
            T = (T or '').replace('&', '').strip()
            if not _is_set_type(T):
                return None
            return ('__extension__ ({ %s _isa; %s _isb; %s _isx; _isa = (%s); _isb = (%s); '
                    '_isx = _isa; _isa.delSet (_isb); %s(_isa.equal (_isx)); })'
                    % (T, T, T, A, B, '!' if ne else ''))
        if inner is None:
            return None
        return ('(%s)' if ne else '!(%s)') % inner

    @staticmethod
    def _fuse_set_lits(parts):
        """操作数位置的集合字面量 '[', ..., ']' → 单 part '[ ... ]'."""
        fused, i = [], 0
        OPS0 = {'+', '-', '*', '/', '==', '!=', '<', '>', '<=', '>=', '(', '||', '&&', 'not', '!', ':='}
        while i < len(parts):
            p = parts[i]
            if p == '[' and (not fused or fused[-1] in OPS0 or
                             (fused and fused[-1].endswith(')'))):
                depth, run = 1, ['[']
                i += 1
                while i < len(parts) and depth:
                    if parts[i] == '[':
                        depth += 1
                    elif parts[i] == ']':
                        depth -= 1
                        if depth == 0:
                            break
                    run.append(parts[i])
                    i += 1
                run.append(']')
                fused.append(' '.join(run))
                i += 1
                continue
            fused.append(p)
            i += 1
        return fused

    def _str_compare(self, parts):
        """SAP 串与字面量比较 → rawEqual/rawCompare. 跳过裸短标识符 lhs (char 局部)."""
        CMP = {'==', '!=', '<', '>', '<=', '>='}
        for _ in range(6):
            parts = self._fuse_set_lits(parts)
            # ( X ) 单段括号组折叠: 括号独立成 part 时比较分支看到 ')' 而非链 —
            # '[' 守卫失效误发 rawCompare、char 转换看不见链尾 ']' (vpc16)
            j2 = 0
            while j2 < len(parts) - 1:
                if j2 >= 1 and parts[j2 - 1] == '(' and parts[j2 + 1] == ')':
                    parts[j2 - 1:j2 + 2] = ['(' + parts[j2] + ')']
                    continue
                if parts[j2] == '(' and j2 + 2 < len(parts) \
                        and parts[j2 + 2] == ')' \
                        and parts[j2 + 1].lstrip().startswith(('*', '&')):
                    # (* X) / (& X) 单操作数组 → 整体成 part (取地址/解引用的形状
                    # 才能被比较守卫与类型解析看见, vak06)
                    parts[j2:j2 + 3] = ['(' + parts[j2 + 1] + ')']
                    j2 = max(0, j2 - 1)  # 新 part 与前驱 '& ' 的组合可能成立 (&(* x))
                    continue
                if parts[j2] == '&' and j2 + 1 < len(parts) \
                        and re.fullmatch(r'\([^()]*\)', parts[j2 + 1]):
                    parts[j2:j2 + 2] = ['&' + parts[j2 + 1]]  # @ ( * X ) → &(...)
                    continue
                j2 += 1
            # 集合交集判空: A * B (==|!=) []  (vak663 / vak11)
            hit = False
            for i in range(1, len(parts) - 3):
                if parts[i] == '*' and parts[i + 2] in CMP \
                        and re.fullmatch(r'\[\s*\]', parts[i + 3]):
                    rep = self._set_inter_empty(parts[i - 1], parts[i + 1], parts[i + 2])
                    if rep:
                        parts[i - 1:i + 4] = [rep]
                        hit = True
                        break
            if hit:
                continue  # 本轮只替换一处; 否则下面的循环会把 A * (B != []) 先吃掉 (vak660)
            # A (=|<>) B + [x] - [y]: Pascal 的 + - 比 = 优先, 右侧是集合表达式 (vak74)
            hit = False
            for i in range(1, len(parts) - 4):
                if parts[i] not in ('==', '!='):
                    continue
                s0, j, inner = i + 1, i + 1, []
                if parts[s0] == '(':  # 右侧带括号: A = (B - [x] + [y]) (vak505)
                    depth = 1
                    j = s0 + 1
                    while j < len(parts) and depth:
                        depth += parts[j] == '('
                        depth -= parts[j] == ')'
                        j += 1
                    inner = parts[s0 + 1:j - 1]
                    j -= 1  # j = 闭括号下标, 使下方 [i-1:j+1] 恰好覆盖到它
                elif parts[i + 2] in ('+', '-'):
                    chain = [parts[i + 1]]
                    while j + 2 < len(parts) and parts[j + 1] in ('+', '-') \
                            and parts[j + 2] not in CMP and parts[j + 2] not in (')', '||', '&&'):
                        chain += [parts[j + 1], parts[j + 2]]
                        j += 2
                    inner = chain
                if len(inner) < 3 or inner[1] not in ('+', '-') \
                        or not _is_set_type(self._chain_tail_type(inner[0]) or ''):
                    continue
                chain = inner
                T = self._chain_tail_type(inner[0])
                parts[i - 1:j + 1] = ['%s(%s).equal(__extension__ ({ %s _s0; %s; _s0; }))'
                                      % ('!' if parts[i] == '!=' else '', parts[i - 1], T,
                                         self._set_assign('_s0', chain[0::2], chain[1::2]))]
                hit = True
                break
            if hit:
                continue
            # @f(args): 取函数地址 (vinit_akdump_ptr 的 void (*ak_dump_proc)() 形参, vak91)
            for i in range(len(parts) - 1):
                mf = re.fullmatch(r'(\w+)\(.*\)', parts[i + 1]) if parts[i] == '&' else None
                if mf and mf.group(1) in self.proc_sigs:
                    parts[i:i + 2] = ['(void (*)())%s' % mf.group(1)]
                    break
            # @p^ → '&', '(', '* p', ')' → p  (C++ 里 &*p ≡ p; 后面按 p 的类型处理)
            for i in range(len(parts) - 3):
                if parts[i] == '&' and parts[i + 1] == '(' and parts[i + 3] == ')' \
                        and parts[i + 2].startswith('*'):
                    parts[i:i + 4] = [parts[i + 2][1:].strip()]
                    break
            # & * X → X (无括号形态, vxt08 ADR(pChunk^); void* 的 &* 非法但恒等) (P38b)
            for i in range(len(parts) - 2):
                if parts[i] == '&' and parts[i + 1] == '*':
                    parts[i:i + 3] = [parts[i + 2]]
                    break
            if len(parts) == 3 and parts[1] in CMP and \
                    re.fullmatch(r'[a-z]', parts[0] if parts[0] not in CMP else parts[2]) \
                    and not re.fullmatch(r'\[.*\]', parts[2]):
                # 单字母 lhs 多是 char 局部; 但集合字面量比较要走下面的集合分支 (vak22 的 p)
                return ' '.join(p for p in parts if p)
            for i, op in enumerate(parts):
                if op in ('==', '!=') and 0 < i < len(parts) - 1 \
                        and re.fullmatch(r'\[\s*.*\s*\]', parts[i - 1]) \
                        and re.fullmatch(r'\[\s*.*\s*\]', parts[i + 1]):
                    # 双字面量集合相等 [a,b] == [c,d] (vak562): 集合无序, 任一匹配
                    # 按对配链 (每左元素存在某右元素相等); 免类型推断
                    ea2 = self._lit_elems(parts[i - 1])
                    eb2 = self._lit_elems(parts[i + 1])
                    if ea2 and eb2:
                        inner = ' && '.join(
                            '(' + ' || '.join('(%s) == (%s)' % (x, y) for y in eb2) + ')'
                            for x in ea2)
                        parts[i - 1:i + 2] = ['(%s)' % inner if op == '=='
                                              else '!(%s)' % inner]
                        hit = True
                        break
                if op in CMP and 0 < i < len(parts) - 1 \
                        and op in ('==', '!=') \
                        and (re.fullmatch(r'\[\s*.*\s*\]', parts[i + 1])
                             or _is_set_type(self._chain_tail_type(parts[i + 1]) or '')):
                    # 集合与字面量/另一集合比较 (含空集)。tsp00_Set/SmallSet 无用户构造函数,
                    # T() 的 data_IV 未初始化 → 用 clear() 后按字面量填充的临时量
                    st = self._chain_tail_type(parts[i - 1]) \
                        or (self.last_type or '').replace('&', '').strip()
                    st = (st or '').replace('&', '').strip() \
                        or (self.type_of(parts[i - 1].split()[0]) or '')
                    if _is_set_type(st):
                        # 左侧是集合表达式 A ± B (Pascal 的 = 比 - 低):
                        # found := required_priv - priv.priv_all_set = []
                        # 是 (A - B) = [], 不是 A - (B = []) (vak06)
                        if i >= 3 and parts[i - 2] in ('+', '-', '*') \
                                and _is_set_type(self._chain_tail_type(parts[i - 3]) or ''):
                            A, sop, B = parts[i - 3], parts[i - 2], parts[i - 1]
                            ne = (op == '!=')
                            if sop == '*':
                                # (A * B) = C: 交集无 API — 仅 C==A / C==B 形态 → 子集判定
                                # (vin59: att * attrs = att ⟺ att ⊆ attrs)
                                Cx = re.sub(r'\s+', '', parts[i + 1])
                                Ax = re.sub(r'\s+', '', A)
                                Bx = re.sub(r'\s+', '', B)
                                if Cx == Ax:
                                    parts[i - 3:i + 2] = [
                                        '%s(%s).subsetOf(%s)' % ('!' if ne else '', A, B)]
                                elif Cx == Bx:
                                    parts[i - 3:i + 2] = [
                                        '%s(%s).subsetOf(%s)' % ('!' if ne else '', B, A)]
                                break  # 其余形态无交集 API, 保持原文
                            if sop == '-' and re.fullmatch(r'\[\s*\]', parts[i + 1]):
                                # (A - B) = []  ⟺  A ⊆ B
                                parts[i - 3:i + 2] = [
                                    '%s(%s).subsetOf(%s)' % ('!' if ne else '', A, B)]
                            elif re.fullmatch(r'\[\s*.*\s*\]', parts[i + 1]):
                                lb = self._set_lit_stmt('_ese', parts[i + 1], clear=True)
                                parts[i - 3:i + 2] = [
                                    '__extension__ ({ %(t)s _s0; %(t)s _ese; '
                                    '_s0 = (%(A)s); _s0.%(m)s((%(B)s)); %(lb)s; '
                                    '%(n)s(_s0.equal(_ese)); })'
                                    % {'t': st, 'A': A, 'B': B,
                                       'm': 'delSet' if sop == '-' else 'addSet',
                                       'lb': lb, 'n': '!' if ne else ''}]
                            else:
                                # 右侧也是集合变量: A ± B == C
                                parts[i - 3:i + 2] = [
                                    '__extension__ ({ %(t)s _s0; _s0 = (%(A)s); '
                                    '_s0.%(m)s((%(B)s)); %(n)s_s0.equal(%(C)s); })'
                                    % {'t': st, 'A': A, 'B': B,
                                       'm': 'delSet' if sop == '-' else 'addSet',
                                       'n': '!' if (op == '!=') else '', 'C': parts[i + 1]}]
                            break
                        # 括号包住的 (A ± B) 与集合比较 (vak684/vak690: 右侧可为集合变量);
                        # parts 表示里括号是独立 token, 从 ')' 向回配对取组
                        if parts[i - 1] == ')':
                            depth = 0
                            j = -1
                            for k in range(i - 1, -1, -1):
                                if parts[k] == ')':
                                    depth += 1
                                elif parts[k] == '(':
                                    depth -= 1
                                    if depth == 0:
                                        j = k
                                        break
                            inner = parts[j + 1:i - 1] if j >= 0 else []
                            if len(inner) == 3 and inner[1] in ('+', '-') \
                                    and _is_set_type(self._chain_tail_type(inner[0]) or '') \
                                    and _is_set_type(self._chain_tail_type(inner[2]) or ''):
                                ne = (op == '!=')
                                tset = self._chain_tail_type(inner[0]) or st
                                if re.fullmatch(r'\[\s*.*\s*\]', parts[i + 1]):
                                    lb = self._set_lit_stmt('_ese', parts[i + 1], clear=True)
                                    parts[j:i + 2] = [
                                        '__extension__ ({ %(t)s _s0; %(t)s _ese; '
                                        '_s0 = (%(A)s); _s0.%(m)s((%(B)s)); %(lb)s; '
                                        '%(n)s(_s0.equal(_ese)); })'
                                        % {'t': tset, 'A': inner[0], 'B': inner[2],
                                           'm': 'delSet' if inner[1] == '-' else 'addSet',
                                           'lb': lb, 'n': '!' if ne else ''}]
                                else:
                                    parts[j:i + 2] = [
                                        '__extension__ ({ %(t)s _s0; _s0 = (%(A)s); '
                                        '_s0.%(m)s((%(B)s)); %(n)s_s0.equal(%(C)s); })'
                                        % {'t': tset, 'A': inner[0], 'B': inner[2],
                                           'm': 'delSet' if inner[1] == '-' else 'addSet',
                                           'n': '!' if ne else '', 'C': parts[i + 1]}]
                                break
                        if re.fullmatch(r'\[\s*.*\s*\]', parts[i + 1]):
                            body = self._set_lit_stmt('_ese', parts[i + 1], clear=True)
                            parts[i - 1:i + 2] = [
                                '__extension__ ({ __typeof__(%s) _ese; %s; '
                                '%s(%s).equal(_ese); })'
                                % (parts[i - 1], body, '' if op == '==' else '!', parts[i - 1])]
                        elif parts[i - 1] not in ('(', ')', '') \
                                and _is_set_type(self._chain_tail_type(parts[i + 1]) or ''):
                            # 平级集合变量比较: A == C → A.equal(C)
                            parts[i - 1:i + 2] = [
                                '%s(%s.equal(%s))' % ('' if op == '==' else '!',
                                                      parts[i - 1], parts[i + 1])]
                        break
                if op in ('<', '<=', '>', '>=') and 0 < i < len(parts) - 1:
                    la, lb2 = parts[i - 1], parts[i + 1]
                    la_lit = bool(re.fullmatch(r'\[\s*.*?\s*\]', la))
                    lb_lit = bool(re.fullmatch(r'\[\s*.*?\s*\]', lb2))
                    # 字面量子集: [a,b] <= S → includes AND 链;
                    # 区间元素 ([vt_pf01..vt_pf12], vin50) 无法枚举 → 临时集
                    # 填充 (_set_range_add 循环) 后 subsetOf (迭代 65 临时集同构)
                    if (la_lit or lb_lit) and op in ('<=', '>='):
                        litside = la if la_lit else lb2
                        S = lb2 if la_lit else la
                        if '..' in litside and self._is_set_chain(S):
                            t = self._chain_tail_type(S) \
                                or 'tsp00_SmallSet<int, 8>'
                            fill = self._set_lit_stmt('_ip2', litside, clear=True)
                            new = ('__extension__ ({ %(t)s _ip2; %(fill)s; '
                                   '(_ip2.subsetOf(%(S)s)); })'
                                   % {'t': t, 'fill': fill, 'S': S})
                            parts[i - 1:i + 2] = [new]
                            break
                        if self._is_set_chain(S):
                            elems = [e.strip() for e in litside[1:-1].split(',') if e.strip()]
                            if elems:
                                new = '(' + ' && '.join(
                                    '(%s).includes(%s)' % (S, e) for e in elems) + ')'
                                parts[i - 1:i + 2] = [new]
                                break
                if op in ('<', '<=', '>', '>=') and 0 < i < len(parts) - 1 \
                        and self._is_set_chain(parts[i - 1]):
                    # 集合关系: tsp00_Set 无 >=/< 运算符 — 子集语义展开
                    # (vak681: A >= B → B.subsetOf(A); 严格形式补 not equal)
                    A, B = parts[i - 1], parts[i + 1]
                    k = i + 1
                    # 嵌套下标的链会被拆段: 续段以 . / [ 开头时向前融合
                    while k + 1 < len(parts) and re.match(r'^[.[]', parts[k + 1]):
                        k += 1
                        B += ' ' + parts[k]
                    if self._is_set_chain(B):
                        if op == '>=':
                            new = '(%s).subsetOf(%s)' % (B, A)
                        elif op == '<=':
                            new = '(%s).subsetOf(%s)' % (A, B)
                        elif op == '>':
                            new = '((%s).subsetOf(%s) && !(%s).equal(%s))' % (B, A, A, B)
                        else:
                            new = '((%s).subsetOf(%s) && !(%s).equal(%s))' % (A, B, A, B)
                        parts[i - 1:k + 1] = [new]
                        break
                if op in CMP and op not in ('>', '>=') and 0 < i < len(parts) - 1 \
                        and '[' not in parts[i - 1] and '[' not in parts[i + 1]:
                    ta_ = self._chain_tail_type(parts[i - 1]) or ''
                    tb_ = self._chain_tail_type(parts[i + 1]) or ''
                    if ta_.startswith(('tgg90', 'tgg91')) and tb_.startswith(('tgg90', 'tgg91')) \
                            and ta_ == tb_:
                        # tgg90_Cint 只有 > >= (== 仅 Cint2 有): a < b → b > a; 相等用 memcmp (vkb50/vkb51)
                        A, B = parts[i - 1], parts[i + 1]
                        if op == '<':
                            new = '(%s > %s)' % (B, A)
                        elif op == '<=':
                            new = '(%s >= %s)' % (B, A)
                        else:
                            new = '(memcmp(&( %s ), &( %s ), sizeof( %s )) %s 0)' % (
                                A, B, A, '==' if op == '==' else '!=')
                        parts[i - 1:i + 2] = [new]
                        break
                if op in CMP and 0 < i < len(parts) - 1 \
                        and (re.match(r'^".*"$', parts[i + 1])
                             or self._macro_str(parts[i + 1]) is not None) \
                        and '[' not in parts[i - 1] \
                        and (self._chain_tail_type(parts[i - 1]) or '') not in _CHAR_TYPES \
                        and not re.match(r'^\(\s*(unsigned )?(char|teo00_Byte|tsp00_Byte)\s*\)', parts[i - 1]) \
                        and not self._str_nonstr(parts[i - 1]):
                    lhs = parts[i - 1]
                    tgg = self._chain_tail_type(lhs) or (
                        self.last_type or '').replace('&', '').replace(
                        'const', '').strip()
                    if tgg.startswith('tgg90') or tgg.startswith('tgg91'):
                        bl = parts[i + 1].strip()
                        if not bl.startswith('"') and re.fullmatch(r'\w+', bl):
                            bl = self._macro_str(bl) or bl  # 常量是宏名: 解析其串值
                        bn = len(re.sub(r'\\x[0-9A-Fa-f]{2}|\\[0-7]{3}|\\.', 'X',
                                        bl[1:-1])) if bl.startswith('"') else 0
                        if bn:
                            parts[i - 1:i + 2] = [
                                '(memcmp(&( %s ), %s, %d) %s 0)' % (lhs, bl, bn, op)]
                            break
                    call = ('(%s).rawEqual(%s)' % (lhs, parts[i + 1])
                            if op == '==' else
                            '(%s).rawCompare(%s) %s 0' % (lhs, parts[i + 1], op))
                    parts[i - 1:i + 2] = [call]
                    break
                if op in ('==', '!=') and 0 < i < len(parts) - 1 \
                        and not re.match(r'^".*"$', parts[i + 1]) \
                        and not parts[i - 1].lstrip().startswith(('*', '(*')) \
                        and not parts[i + 1].lstrip().startswith(('*', '(*')):
                    # *p / (*p) 是解引用后的对象值, 链类型不代表它 (vak28);
                    # &x / (&x) 是指针值 (vak06: &(*part_ptr) == a_data_ptr 要 cast)
                    ta = self._chain_tail_type(parts[i - 1])
                    tb = self._chain_tail_type(parts[i + 1])
                    if ta and tb and _is_ptr(ta) and _is_ptr(tb) \
                            and _norm_type(ta) != _norm_type(tb):
                        # 异类指针比较: tsp00_Void 是类, T* 与 tsp00_MoveObjPtr 不能直接比 (vak06)
                        parts[i - 1] = '(%s)(%s)' % (tb, parts[i - 1])
                        break
                if op in CMP and 0 < i < len(parts) - 1:
                    done = False
                    for s_side, o_side in ((i - 1, i + 1), (i + 1, i - 1)):
                        lit0 = parts[s_side]
                        if not lit0.startswith('"'):
                            lit0 = self._macro_str(lit0) or lit0
                        c1 = self._one_char(lit0)
                        oth = parts[o_side]
                        oth_t = oth.strip()
                        if oth_t.startswith('(') and oth_t.endswith(')'):
                            oth_t = oth_t[1:-1].strip()  # ( chain ) 折叠形态剥括号看链尾
                        if c1 and (oth_t.endswith(']') or '(*' in oth_t
                                   or self._str_nonstr(oth)
                                   or (self._chain_tail_type(oth) or '') in _CHAR_TYPES):
                            # Pascal 单字符串与字符比较: "D" → 'D' (vak06 tablen[1] = "D" 曾是指针比较)
                            parts[s_side] = c1
                            done = True
                            break
                    if done:
                        break
                if op in CMP and 0 < i < len(parts) - 1 \
                        and (re.match(r'^".*"$', parts[i - 1])
                             or parts[i - 1] in _load_sap_members()[3]) \
                        and '[' not in parts[i + 1] \
                        and not self._str_nonstr(parts[i + 1]):
                    rhs2 = parts[i + 1]
                    call = ('(%s).rawEqual(%s)' % (rhs2, parts[i - 1])
                            if op == '==' else
                            '(%s).rawCompare(%s) %s 0' % (rhs2, parts[i - 1],
                                                          {'<' : '>',
                                                           '>' : '<',
                                                           '<=': '>=',
                                                           '>=': '<='}.get(op, op)))
                    parts[i - 1:i + 2] = [call]
                    break
            else:
                break
        return ' '.join(p for p in parts if p)

    def _fix_idx(self, toks):
        """下标表达式内: '.' 后的成员名走 _member (accessor 补 ())."""
        out, i = [], 0
        while i < len(toks):
            v = toks[i]
            if v == '.' and i + 1 < len(toks):
                out.append('.' + _member(toks[i + 1]))
                i += 2
            else:
                out.append(v)
                i += 1
        return ' '.join(out)

    def _gdef_type(self, name):
        """P53: 跨模块全局的类型文本 (.def VAR 段注册表, genvdnc 维护).
        运行时延迟导入 (genvdnc 顶层 import vdnpas, 反向会环)."""
        if not name:
            return None
        try:
            import genvdnc
            gd = genvdnc._def_globals()
            t = gd.get(name)
            if t is None:  # Pascal 大小写不敏感
                hit = next((k for k in gd if k.lower() == name.lower()), None)
                t = gd.get(hit) if hit else None
            return t
        except Exception:
            return None

    def _field_bases(self, container_type, field_name):
        """P53: 记录字段的内联数组基 (Pascal RECORD 声明扫描)."""
        reg = _pascal_arr_bases()  # 顺带填充 field_bases
        fb = globals().get('_PASCAL_FIELD_BASES') or {}
        rec = _norm_type(container_type or '').upper()
        return fb.get(rec, {}).get(field_name.upper())

    def _chain_bases(self, cls):
        """P53: [i] 容器类型的每维 Pascal 下标基; 无信息 → None (不调整).
        串类 (OldPascalString/C*/PascalString/CString 派生) = 1 基;
        数组类查 Pascal 源注册表 (TYPE 级). tsp00_Array 默认不调整 —
        其基取决于 PASCAL 声明 ([0..MAX] 与 [1..N] 都有), 由字段级注册表补."""
        t = _norm_type(cls or '')
        if not t:
            return None
        if t in _STR_TYPES or 'OldPascalString' in t or 'PascalString' in t \
                or 'CString' in t or re.fullmatch(r'tsp00_C\d+', t):
            return [1]
        reg = _pascal_arr_bases()
        if t.upper() in reg:
            return reg[t.upper()]
        return None

    def chain(self, i, as_prefix=False):
        """Identifier + suffix chain (.field()/^[idx]) → C. Returns (text, next)."""
        self._pending_bases = None  # P53: 内联数组声明下标基 (本次链首个 [i] 消费)
        k, v = self.toks[i]
        if k == 'sym' and v == '*' and i + 1 < len(self.toks) \
                and self.toks[i + 1][0] == 'id':
            # WITH * ptr^ DO: 解引用后的记录 → 值语义 (字段用 .)
            txt2, j2 = self.chain(i + 1)
            self.last_type = _deref_class(self.last_type)
            # 数组指针: *ptr[idx] 语义错 → (*ptr)[idx]
            s2 = txt2.strip().lstrip('*').strip()
            b = s2.find('[')
            if b > 0:
                txt2 = '(*' + s2[:b].rstrip() + ')' + s2[b:]
            else:
                txt2 = '(*' + s2 + ')'
            if as_prefix:
                return txt2, j2, False
            return txt2, j2
        ptr = False
        deref_seen = False  # 显式 ^ (p^[i] 任何指针都要 (*p)[i]; p[i] 只对 ^ARRAY 指针折叠)
        is_local = False
        cur_class = ''
        self._last_chain_var = v  # P53: '[' 基回查 .def 全局类型用
        self.last_chain_ptrtype = None  # 链尾指针的原始类型 (deref 前)
        imported_only = False
        for scope in reversed(self.var_ptr):
            if v in scope:
                ptr = scope[v]
                is_local = True
                imported_only = v in self.imported_names \
                    and v not in self.own_mod and v not in self.own_fn
                break
        else:
            # Pascal 大小写不敏感: 精确拼写未声明时按声明侧拼写引用 (vkb51:
            # 参数 Tab, 使用点 tab^ — 发射 tab 才是未声明)
            vlow = v.lower()
            for scope in reversed(self.var_ptr):
                hit = next((k2 for k2 in scope if k2.lower() == vlow), None)
                if hit:
                    v = hit
                    ptr = scope[hit]
                    is_local = True
                    imported_only = hit in self.imported_names \
                        and hit not in self.own_mod and hit not in self.own_fn
                    break
        if imported_only:
            vw0 = v + '_p' if v in self._CPP_KW else v
            for _pfx, _ip, typ in reversed(self.with_stack):
                # 仅靠导入注册的名字: 先看 WITH 层有没有同名字段
                # (Pascal: WITH 字段遮蔽单元级全局, vak09 的 tree)
                _m0 = _load_sap_members()
                if vw0 in _m0[4].get(typ or '', set()) or vw0 + '_F' in _m0[4].get(typ or '', set()) \
                        or vw0 in _m0[7].get(typ or '', {}) or vw0 in _m0[9].get(typ or '', set()):
                    is_local = False  # 当作非局部, 交给 WITH 分支解析
                    ptr = False
                    break
        if is_local and imported_only:
            self.foreign_refs.add(v)  # 导入的全局被引用: 需要补 extern
        base = self._rename(v) if is_local else v
        nxt = self.toks[i + 1][1] if i + 1 < len(self.toks) else None
        if not is_local and v != 'sizeof':
            (_, _, enumc, defines_str, class_map, typedefs, defines,
             _ft, _tt, _fp) = _load_sap_members()
            all_defines = defines_str.keys() | defines.keys()
            if v.lower() in ('true', 'false', 'nil'):
                base = v  # true/false/nil: 永远裸名
            else:
                # WITH 字段优先 (Pascal: WITH 字段遮蔽外层同名常量/枚举)
                # 字段名是 C++ 关键字时声明处已改名 (_decl): 查找用改名后的名字
                vw = v + '_p' if v in self._CPP_KW else v
                chosen = None
                unknown_layer = None
                for prefix, is_ptr, typ in reversed(self.with_stack):
                    members = class_map.get(typ or '', set())
                    ftm = _ft.get(typ or '', {})
                    fpm = _fp.get(typ or '', set())
                    if vw in members or vw + '_F' in members \
                            or vw in ftm or vw in fpm:
                        chosen = (prefix, is_ptr, typ)
                        break
                    if unknown_layer is None and not members and nxt != '(' \
                            and v not in enumc \
                            and v not in self.consts and v not in all_defines \
                            and v not in typedefs \
                            and not (v in self.proc_sigs
                                     and self.proc_sigs[v] == []):
                        # 类型未知的宿主: 暂记最近层, 继续找正匹配
                        unknown_layer = (prefix, is_ptr, typ)
                if chosen is None:
                    chosen = unknown_layer  # 无正匹配才落到最近的未知层

                ren0 = getattr(self, '_anon_enum_renames', None)
                if ren0 and v in ren0:
                    base = ren0[v]  # 撞名匿名枚举局部值: 引用同步改名 (vpc10)
                elif chosen:
                    m0 = _load_sap_members()
                    nc0 = _norm_type(chosen[2] or '')
                    is_acc0 = self.tk(1)[1] != '(' and \
                        vw in m0[4].get(nc0, set()) and \
                        vw not in m0[9].get(nc0, set())
                    base = chosen[0] + ('->' if chosen[1] else '.') \
                           + _member(vw, chosen[2]) + ('()' if is_acc0 else '')
                    f0 = _field_type(chosen[2], vw)
                    ptr = _is_ptr(f0) if f0 else chosen[1]
                    # P53: 数组/串类型字段保留类型名 (基查询需要; 同局部变量规则)
                    cur_class = (f0 if (f0 and self._chain_bases(_norm_type(f0))) \
                                 else _deref_class(f0 or '')) if f0 else ''
                elif v in self.consts or v in enumc or v in all_defines \
                        or v in typedefs or v in class_map or nxt == '(':
                    base = v  # 字面量/常量/枚举值/过程调用: 不加 WITH 前缀
                elif (v in self.proc_sigs and self.proc_sigs[v] == [] \
                      and v not in _EXTERN_SRC) \
                        or (v in _EXTERN_PROC_NOARG and v not in self.own_mod \
                            and v not in self.own_fn \
                            and v != (getattr(self, 'func_result', None) or (None,))[0]):
                    # 无参函数作值用: g01maxuser * n. 本模块同名变量/当前函数返回值优先 (vgg01)
                    base = v if nxt == '(' else v + '()'
                else:
                    # 其余: 全局/外层变量 → 裸名。记下来: genvdnc 据此补 extern。
                    # 不能事后在 cpp 文本里搜名字——会撞上同名的参数/局部变量
                    self.foreign_refs.add(v)

        fr0 = (getattr(self, 'func_result', None) or (None,))[0]  # 当前函数名 (返回值赋值目标)
        if is_local and imported_only and v in _EXTERN_PROC_NOARG and nxt != '(' and v != fr0:
            base = v + '()'  # SAP 头声明为无参函数 (.use 把它登记成了导入变量):
            # 作值用必须带括号 (g01maxuser * sizeof(x)); 本模块自己的函数/变量不在此列 (vak260 返回值赋值)
            ptr = False
        j = i + 1
        out = [base]
        if is_local:
            cur_class = ''
            for scope in reversed(self.var_types):
                if v in scope:
                    sv = scope[v]
                    if '__DIMS__' in sv:
                        # 数组 VAR: 基类 = 元素类型 (后续 [i] 走 _elem_class)
                        cur_class = sv.split('__DIMS__')[0].strip()
                        # P53: 内联声明的每维基 (read_type 的 |BASES= 附注)
                        mb0 = re.search(r'\|BASES=([\d,]+)', sv)
                        if mb0:
                            self._pending_bases = [int(x) for x in mb0.group(1).split(',')]
                    else:
                        # P53: 命名数组/串类型保留类型名 — _deref_class 会解到元素类
                        # (tgg00_HashPrimeList → tsp00_Int4), 丢掉 [i] 下标基; '[' 后
                        # 的元素提取本就支持 typedef 名, 此处按基有无决定去留
                        cur_class = sv if self._chain_bases(sv) else _deref_class(sv)
                    break
        # 非局部: cur_class 已由 WITH 前缀分支设置 (链尾类型)
        while j < len(self.toks):
            k2, v2 = self.toks[j]
            if k2 == 'sym' and v2 == '.':
                fld = self.toks[j + 1][1]
                if fld in self._CPP_KW:
                    # 字段名撞 C++ 保留字: 声明侧统一改名 _p。例外 = exit/main/abs
                    # 这类 libc 名 — SAP 头里是合法字段名 (vin05 help_global.exit),
                    # 字段确在 cur_class 时保持原名; 真关键字 (int/void…) 任何头都
                    # 不可能作字段名, 注册表命中也是 Pascal 侧记录 (vut12 int 变体),
                    # 一律改名与声明侧一致
                    m0 = _load_sap_members()
                    n0 = _norm_type(cur_class)
                    registered0 = fld in m0[7].get(n0, {}) or fld in m0[9].get(n0, set())
                    if fld in ('exit', 'main', 'abs'):
                        if not registered0:
                            fld += '_p'
                    else:
                        fld += '_p'
                if fld in _CI_GG:
                    # gg90/gg91 类下 ciN_gg00 就是父对象本身 (SAP C++ 无此成员), 但类的非只读
                    # operator[] 被注释掉了 → 按 tsp00_CN 引用访问 (vak73/vak37/vkb64)
                    out = ['((tsp00_C%s &)' % fld[2], '('] + out + ['))']
                    cur_class = 'tsp00_C%s' % fld[2]
                    ptr = False
                    j += 2
                    continue
                if fld.lower() == 'aspasstr':
                    fld = 'ascharp'  # SAP Pascal 字符串指针 → C++ 方法
                mem0 = _load_sap_members()
                all_def = mem0[6].keys() | mem0[3].keys()
                if fld in all_def or fld in mem0[2] or fld.lower() in (
                        'true', 'false', 'nil'):
                    ncls0 = _norm_type(cur_class)
                    if fld not in mem0[4].get(ncls0, set()) and \
                            fld not in mem0[9].get(ncls0, set()):
                        out.append(fld)  # 全局函数/变量/枚举值/宏: 裸名
                        j += 2
                        continue
                    # 同名也是 cur_class 的字段 → 字段优先 (走三路分发)
                out.append('->' if ptr else '.')
                mem0 = _load_sap_members()
                ncls = _norm_type(cur_class)
                is_acc = fld in mem0[4].get(ncls, set()) and \
                    fld not in mem0[9].get(ncls, set())
                if j + 3 < len(self.toks) and self.toks[j + 2] == ('sym', '(') \
                        and self.toks[j + 3] == ('sym', ')'):
                    out.append(fld + '()')
                    j += 4  # 消费 '.' + fld + '()'
                elif is_acc:
                    out.append(fld + '()')  # accessor 无 token (): 加 ()
                    j += 2
                else:
                    out.append(fld)
                    j += 2  # 消费 '.' + fld (纯字段)
                self.pos = j  # 同步 pos (idx 分支的 expr 依赖)
                ftype = _field_type(cur_class, fld)
                # P53: 字段级内联数组基 (随后的 [i] 消费)
                fb0 = self._field_bases(cur_class, fld)
                self._pending_bases = fb0 if fb0 else None
                is_pure = fld in _load_sap_members()[9].get(
                    _norm_type(cur_class), set())
                if ftype and is_pure:
                    # 纯数据字段: 指针 typedef → '->', 引用/值 → '.'
                    ptr = _is_ptr(ftype)
                    # P53: 数组/串类型字段保留类型名 (基查询需要)
                    cur_class = ftype if self._chain_bases(_norm_type(ftype)) \
                        else _deref_class(ftype)
                else:
                    # accessor: _field_type 经 F 后缀给返回类型
                    ptr = _is_ptr(ftype) if ftype else False
                    cur_class = (ftype if self._chain_bases(_norm_type(ftype)) \
                                 else _deref_class(ftype)) if ftype else ''
            elif k2 == 'sym' and v2 == '^':
                nxt = self.toks[j + 1][1]
                if nxt == '.':
                    fld = self.toks[j + 2][1]
                    if fld in _CI_GG:  # p^.ciN_gg00: 所指对象按串类引用
                        out = ['(*', ' '.join(out), ')'] if '*' not in out[0] else out
                        out = ['((tsp00_C%s &)' % fld[2], '('] + out + ['))']
                        cur_class = 'tsp00_C%s' % fld[2]
                        ptr = False
                        j += 3
                        continue
                    out.append('->')
                    ptr = True
                    j += 2
                    fld = self.toks[j][1]
                    dc = _deref_class(cur_class)
                    m0 = _load_sap_members()
                    is_acc = fld in m0[4].get(_norm_type(dc), set()) and \
                        fld not in m0[9].get(_norm_type(dc), set())
                    if j + 2 < len(self.toks) and self.toks[j + 1] == ('sym', '(') \
                            and self.toks[j + 2] == ('sym', ')'):
                        out.append(fld + '()')
                        j += 2  # 消费 '()' (fld 由下方 j += 1 消费)
                    else:
                        nx2 = self.toks[j + 1][1] if j + 1 < len(self.toks) else None
                        call0 = nx2 == '('
                        out.append(_member(fld, dc)
                                   + ('()' if is_acc and not call0 else ''))
                    ftype = _field_type(dc, fld)
                    if ftype:
                        ptr = _is_ptr(ftype)
                        cur_class = _deref_class(ftype)
                        self.last_chain_ptrtype = ftype if ptr else None
                    else:
                        self.last_chain_ptrtype = None
                        ptr = False
                        cur_class = ''
                    j += 1
                elif nxt == '[':
                    # p^[i] → (*p)[i]: 解引用交给 '[' 分支的 wrap
                    ptr = True
                    deref_seen = True
                    # ^ARRAY-of-X 指针: cur_class 先解到数组类型, [i] 的元素类型才
                    # 能从 tsp00_Array<E> 提取 (vsp82 subcode_ptr^ [i] := @..., 元素
                    # 是 tsp8_subcode_ptr; 不解则 _is_ptr 短路, cast 拿到整个数组指针)
                    tgt0 = _deref_class(cur_class)
                    if tgt0 != cur_class and re.match(
                            r'tsp00_Array\s*<',
                            _load_sap_members()[8].get(_norm_type(tgt0), '') or ''):
                        cur_class = tgt0
                    j += 1
                elif as_prefix and nxt in ('DO', ';', 'END', ','):
                    ptr = True
                    cur_class = _deref_class(cur_class)  # curr^ → 所指类
                    j += 1
                else:
                    out.insert(0, '*')
                    ptr = False
                    self.last_chain_ptrtype = None  # p^ := rec 是给所指对象赋值, 不是给指针
                    j += 1
            elif k2 == 'sym' and v2 == '[':
                self.pos = j + 1
                tt0 = _load_sap_members()[8].get(
                    _norm_type(cur_class) or '', '')
                if ptr and cur_class == 'tsp00_Void':
                    # void* 参数的字节访问: ((char *)p)[i]
                    out = ['((char *)' + ' '.join(out) + ')']
                elif deref_seen or (ptr and (re.match(r'tsp00_Array\s*<', tt0) or tt0 == 'tsp00_Void'
                                            or _norm_type(cur_class) in _MOD_ARRAYS)):
                    # p^[i] → (*p)[i] (vbd37 source_ptr^[3]: 直接 p[i] 是指针算术, 偏移整个串)
                    # p[i] 对 ^ARRAY 指针: 第 i 个数组/对象, 元素须 (*p)[i]
                    # (模块级 ARRAY 类型: seq : ^tkb57_seq_cache → (*k57.seq)[i])
                    out = ['(*' + ' '.join(out) + ')']
                elif ptr and len(out) == 1 and self.type_of(out[0].strip('* ')) in _BUFFER_TYPES:
                    # VAR 缓冲区参数 (C 类型 void*): 按字节访问 (vkb43 col_buf 族)
                    out = ['((char *)' + ' '.join(out) + ')']
                deref_seen = False  # 一次 ^ 只对应一次下标 (mb_st^[i].ecol_tab[2])
                idxs = []
                while True:
                    idx = self.expr(stops={',', ']'})
                    c1 = self._one_char(idx)
                    if c1:
                        idx = c1  # Pascal 'A' 下标 → char 字面量
                    idxs.append(idx)
                    if self.accept(']'):
                        break
                    if not self.accept(','):
                        break  # 语法异常防死循环
                # P53: Pascal 下标基修正 — 串类 1 基, 数组类按声明 ([0..] 不动).
                # 先用 __DIMS__ 内联声明的基, 再查类型注册表; 非局部无类型时查 .def 全局
                cbases = self._pending_bases or self._chain_bases(cur_class)
                self._pending_bases = None
                if cbases is None and not cur_class and self._last_chain_var:
                    t0 = self._gdef_type(self._last_chain_var)
                    if t0:
                        cur_class = t0
                        cbases = self._chain_bases(t0)
                if cbases:
                    adj2 = []
                    for kx, ix2 in enumerate(idxs):
                        b2 = cbases[kx] if kx < len(cbases) else cbases[-1]
                        adj2.append('((%s) - %d)' % (ix2, b2) if b2 else ix2)
                    idxs = adj2
                out.append('[' + ']['.join(idxs) + ']')
                j = self.pos
                if _is_ptr(cur_class):
                    # 指针→数组 typedef (tpr_sqlspldptr → tpr_sqlspldarr*): [i] 的
                    # 元素是数组元素类 — cur_class 先解到数组名, 落下方元素提取
                    # (vpr10 ldsp [i].descnew 曾停在指针名上, accessor 丢 ())
                    # 普通类指针 (tak00_colinfo_ptr → columninfo*): 元素保留指针身份
                    tgt1 = _norm_type(_load_sap_members()[8].get(_norm_type(cur_class), '') or '')
                    m1 = re.match(r'([\w:]+)\s*\*$', tgt1)
                    if m1:
                        arr1 = _load_sap_members()[8].get(m1.group(1), '') or ''
                        if re.match(r'tsp00_Array\s*<', _norm_type(arr1)):
                            cur_class = m1.group(1)
                    if _is_ptr(cur_class):
                        # 元素本身是指针 (tak00_colinfo_ptr 族): 保留指针身份
                        ptr = True
                        self.last_chain_ptrtype = cur_class
                        continue
                arr_t = _load_sap_members()[8].get(_norm_type(cur_class), '')
                m_arr = re.match(r'tsp00_Array<\s*([\w:]+)', arr_t) if arr_t else None
                if m_arr or _norm_type(cur_class) in _MOD_ARRAYS:
                    elem0 = m_arr.group(1) if m_arr else _MOD_ARRAYS[_norm_type(cur_class)]
                    ptr = _is_ptr(elem0)
                    cur_class = elem0
                    self.last_chain_ptrtype = elem0 if ptr else None
                else:
                    elem_t = _elem_class(cur_class)
                    ptr = _is_ptr(elem_t)
                    cur_class = elem_t
                    self.last_chain_ptrtype = elem_t if ptr else None
            else:
                break
        self.last_type = cur_class
        if as_prefix:
            self.last_chain_ptr = ptr
            return ' '.join(out), j, ptr
        self.last_chain_ptr = ptr
        return ' '.join(out), j

    def pstr(self, s):
        """pascal 字符串 → C 字符串; \00 → '~' 占位符 (后处理还原 \\000)."""
        inner = s[1:-1]
        out, i = [], 0
        while i < len(inner):
            m = re.match(r'\\([0-9A-Fa-f]{2})', inner[i:])
            if m:
                b = int(m.group(1), 16)
                if b == 0:
                    out.append('~')
                elif 32 <= b < 127 and chr(b) not in ('"', '\\'):
                    out.append(chr(b))
                else:
                    out.append('\\%03o' % b)
                i += 3
                continue
            c = inner[i]
            if c in '"\\':
                out.append('\\' + c)
            elif c == '~':
                out.append('~')  # 已是占位符 (防御)
            else:
                out.append(c)
            i += 1
        return '"' + ''.join(out) + '"'

    # ---- statements ----
    def w(self, text):
        self.out.append('  ' * self.indent + text)

    STMT_KW = {'BEGIN', 'IF', 'FOR', 'WHILE', 'REPEAT', 'WITH', 'CONST', 'CASE'}

    def block(self, stops):
        """Parse statements until a stop keyword (not consumed)."""
        while True:
            k, v = self.tk()
            if k == 'eof':
                return
            if k == 'id' and v in stops:
                return
            if v == ';':
                self.pos += 1
                continue
            self.statement(tuple(stops) + (';',))

    def statement(self, stops):
        stops = set(stops)
        k, v = self.tk()
        if v == 'BEGIN':
            self.pos += 1
            self.block({'END'} | stops)
            self.accept('END')
            return
        if v == 'IF':
            self.st_if(stops); return
        if v == 'FOR':
            self.st_for(stops); return
        if v == 'WHILE':
            self.st_while(stops); return
        if v == 'REPEAT':
            self.st_repeat(stops); return
        if v == 'WITH':
            self.st_with(stops); return
        if v == 'CONST':
            self.skip_consts(); return
        if v == 'CASE':
            self.st_case(stops); return
        if v.lower() in ('new', 'dispose') and self.tk(1)[1] == '(':
            # new(p) → p = new <pointee>; (指针分配, vin021/vin02/vin56;
            # malloc 回退需 stdlib.h — genvdnc 检测 malloc(sizeof 后补 include)
            self.pos += 2
            arg = self.expr(stops={')'})
            self.pos += 1
            if v.lower() == 'dispose':
                self.w('delete %s;' % arg)
                return
            at = self._chain_tail_type(arg) or self.var_types.get(arg.split()[0], '')
            pt = _deref_class(_norm_type(at)) if at else ''
            if pt:
                self.w('%s = new %s;' % (arg, pt))
            elif at:
                self.w('%s = (%s) malloc ( sizeof (*%s) );'
                       % (arg, at.replace('&', '').strip(), arg.split()[0]))
            else:
                self.w('%s = 0; /* OpenMaxDB: new 无类型信息 */' % arg)
                self.log.append('new: no type for %s' % arg)
            return
        if v == 'GOTO':
            self.pos += 1
            lab = self.tk()[1]
            self.pos += 1
            self.w('goto lab%s;' % lab)
            return
        if k == 'num' and self.tk(1)[1] == ':':  # '999 : stmt' → 标号
            if self.tk(2)[1] == 'END':  # 体末空语句标号 (vin08 999: 后直接 END)
                self.w('lab%s: ;' % v)
                self.pos += 2
                return
            self.w('lab%s:' % v)
            self.pos += 2
            self.statement(stops)
            return
        # 赋值或调用
        self.assign_or_call(stops)

    def skip_consts(self):
        self.pos += 1
        while True:
            k, v = self.tk()
            if k == 'eof' or v in ('BEGIN', 'PROCEDURE', 'FUNCTION', 'TYPE', 'VAR'):
                return
            self.pos += 1

    def st_if(self, stops):
        self.pos += 1
        cond = self.expr(stops={'THEN'} | set(stops))
        self.accept('THEN')  # 消费 THEN 关键字 (expr 停在其上)
        self.w(f'if ({cond}) {{')
        self.indent += 1
        self.statement({'ELSE', 'ELSIF', 'END'} | set(stops))
        self.indent -= 1
        k, v = self.tk()
        if v in ('ELSE', 'ELSIF'):
            self.pos += 1
            self.w('} else {')
            self.indent += 1
            k2, v2 = self.tk()
            if v2 == 'IF':
                self.st_if(stops)
            elif k2 == 'id' and v2 in ({'END', ';'} | set(stops)):
                pass  # 空分支: ELSE 后直接跟 END (vak60)。只在 else 处放行——
                      # 其他位置的垃圾输出是解析失步的报警, 不在 statement() 入口通用吞掉
            else:
                self.statement({'END'} | set(stops))
            self.indent -= 1
        self.w('}')

    def st_for(self, stops):
        self.pos += 1
        var = self._rename(self.tk()[1]); self.pos += 1
        if not self.accept(':='):
            raise SyntaxError('FOR: expected :=')
        start = self.expr(stops={'TO', 'DOWNTO'} | set(stops))
        downto = False
        k, v = self.tk()
        if v == 'DOWNTO':
            downto = True
        if v in ('TO', 'DOWNTO'):
            self.pos += 1
        stop = self.expr(stops={'DO'} | set(stops))
        self.accept('DO')
        op = '>=' if downto else '<='
        vtype = ''
        for scope in reversed(self.var_types):
            if var in scope:
                vtype = scope[var]
                break
        vpt = _c_param_type(vtype, False) if vtype else ''
        if vpt and ('_Param' in vpt or 'tsp00_Enum' in str(
                _load_sap_members()[8].get(vpt, ''))
                or vpt in getattr(self, '_enum_typedef_names', ())):
            # 枚举循环变量: ++ 不可用 → 显式赋值 (P31b: 本模块局部枚举也覆盖)
            step = ' = (%s)((%s) %s 1)' % (vpt, var, '-' if downto else '+')
        else:
            step = '--' if downto else '++'
    def st_for(self, stops):
        self.pos += 1
        var = self._rename(self.tk()[1]); self.pos += 1
        if not self.accept(':='):
            raise SyntaxError('FOR: expected :=')
        start = self.expr(stops={'TO', 'DOWNTO'} | set(stops))
        downto = False
        k, v = self.tk()
        if v == 'DOWNTO':
            downto = True
        if v in ('TO', 'DOWNTO'):
            self.pos += 1
        stop = self.expr(stops={'DO'} | set(stops))
        self.accept('DO')
        op = '>=' if downto else '<='
        vtype = ''
        for scope in reversed(self.var_types):
            if var in scope:
                vtype = scope[var]
                break
        vpt = _c_param_type(vtype, False) if vtype else ''
        is_enum_loop = bool(vpt) and (
            'tsp00_Enum' in str(_load_sap_members()[8].get(vtype, ''))
            or vpt in getattr(self, '_enum_typedef_names', ())
            or '_Param' in vpt)
        if is_enum_loop:
            # P53f: 枚举 FOR 用 raw uchar 影子变量 — 枚举 operator=/becomes 带
            # 范围检查, 最后一轮自增到 maxVal+1 必触发 violation
            # (ak01_parser_init 的 SqlMode 循环 = 首个命中点)
            self.var_types.append({var: 'unsigned char'})
            self.var_ptr.append({var: False})
            self.w('{ unsigned char %s;' % var)
            self.indent += 1
            self.w('%s = (unsigned char)(%s);' % (var, start))
            self.w('while (%s %s (unsigned char)(%s)) {' % (var, op, stop))
            self.indent += 1
            self.statement({'END'} | set(stops))
            self.indent -= 1
            self.w('%s%s;' % (var, '--' if downto else '++'))
            self.w('}')
            self.indent -= 1
            self.w('}')
            self.var_types.pop()
            self.var_ptr.pop()
            return
        if vpt and '_Param' in vpt:
            # 非枚举 Param typedef (P31b: ++ 不可用 → 显式赋值)
            step = ' = (%s)((%s) %s 1)' % (vpt, var, '-' if downto else '+')
        else:
            step = '--' if downto else '++'
        self.w(f'for ({var} = {start}; {var} {op} ({stop}); {var}{step}) {{')
        self.indent += 1
        self.statement({'END'} | set(stops))
        self.indent -= 1
        self.w('}')

    def st_while(self, stops):
        self.pos += 1
        cond = self.expr(stops={'DO'} | set(stops))
        self.accept('DO')
        self.w(f'while ({cond}) {{')
        self.indent += 1
        self.statement({'END'} | set(stops))
        self.indent -= 1
        self.w('}')

    def st_repeat(self, stops):
        self.pos += 1
        self.w('do {')
        self.indent += 1
        self.block({'UNTIL'} | set(stops))
        self.indent -= 1
        self.accept('UNTIL')
        cond = self.expr(stops={';'} | set(stops))
        self.w(f'}} while (!({cond}));')

    def _expr_str(self, text):
        """独立字符串求值 (CASE 子界标签用)."""
        q = P()
        q.toks = tokenize(text)
        q.pos = 0
        return q.expr()

    @staticmethod
    def _one_char(s):
        """C 串字面量若恰为一个字符 (可带转义, 如 "\\""), 返回其 char 字面量文本; 否则 None."""
        s = s.strip()
        m = re.fullmatch(r'"(\\[xX][0-9A-Fa-f]{1,2}|\\[0-7]{1,3}|\\.|[^"\\])"', s)
        return "'%s'" % m.group(1) if m else None

    def _case_labels(self):
        """收集 CASE 标签列表. 子界已在 token 层折叠为 'lo...hi' 单 token."""
        labels = []
        while True:
            lab = self.expr(stops={',', ':'})
            c1 = self._one_char(lab)
            if c1:
                lab = c1  # 单字符标签: switch 须整型常量 (与下标同款)
            else:
                ms = self._macro_str(lab.strip()) \
                    if re.fullmatch(r'\w+', lab.strip()) else None
                if ms:
                    lab = self._one_char(ms) or lab  # 1 字符串常量作标签 → char 字面量
            labels.append('case ' + lab + ':')
            if not self.accept(','):
                break
        return labels, self.tk()[1]

    def read_type(self, p):
        """读类型名; 子界 lo..hi → Int4; 匿名变体记录 → union 文本."""
        k, v = p.tk()
        if v == 'PACKED':  # PACKED ARRAY/RECORD/SET (VAR/参数/变体记录字段): 剥离后走对应分支
            p.pos += 1
            k, v = p.tk()
        if v == 'RECORD':
            p.pos += 1
            if p.tk()[1] == 'CASE':  # RECORD CASE integer OF 1: (f : t); ... END
                p.pos += 1
                sel, sel_pairs = '', []
                if p.tk()[0] == 'id' and p.tk(1)[1] == ':':
                    # 带名选择子 (CASE sc_reason : t OF ...) 也是可访问的记录字段 (vak27)
                    sel_name = p.tk()[1]; p.pos += 2
                    sel_type = p.read_type(p)
                    sel = self._decl(sel_type, sel_name) + '; '
                    sel_pairs = [(sel_name, sel_type)]
                while p.tk()[1] != 'OF' and p.tk()[0] != 'eof':
                    p.pos += 1
                p.accept('OF')
                fields, rec_pairs = [], []
                while True:
                    k2, v2 = p.tk()
                    if v2 == 'END' or k2 == 'eof':
                        p.accept('END')
                        break
                    if v2 in (';', '(', ')', ','):
                        p.pos += 1
                        continue
                    if v2 in ('true', 'false', 'TRUE', 'FALSE') or k2 == 'num':
                        p.pos += 1  # CASE 分支标签
                        continue
                    if k2 == 'id' and p.tk(1)[1] == ':':
                        fname = v2
                        p.pos += 2
                        ftyp = self.read_type(p)
                        fields.append(self._decl(ftyp, fname) + ';')
                        rec_pairs.append((fname, ftyp))
                        if _SAP_MEMBERS is not None:
                            _SAP_MEMBERS[1].add(fname)
                        continue
                    p.pos += 1
                rec_pairs = sel_pairs + rec_pairs
                self._last_record_fields = rec_pairs
                utyp = 'union { ' + ' '.join(fields) + ' }'
                if sel:
                    utyp = 'struct { ' + sel + utyp + ' }'
                # 匿名 union 成员注册 (键=类型文本): 赋值 cast 依据
                # (只入 field_types, 不入 class_map: 成员是数据字段非 accessor)
                ut = _load_sap_members()
                ftu = {}
                for fn2, ft2n in rec_pairs:
                    ftu[fn2] = ft2n
                if ftu:
                    ut[7].setdefault(utyp, {}).update(ftu)
                return utyp
            # 普通 RECORD → struct 文本 (变量声明内联)
            fields, rec_pairs = [], []
            while True:
                k2, v2 = p.tk()
                if v2 == 'END' or k2 == 'eof':
                    p.accept('END')
                    break
                if v2 == ';':
                    p.pos += 1
                    continue
                if k2 == 'id' and p.tk(1)[1] == ':':
                    fname = v2
                    p.pos += 2
                    ftyp = self.read_type(p)
                    fields.append(self._decl(ftyp, fname) + ';')
                    rec_pairs.append((fname, ftyp))
                    continue
                p.pos += 1
            self._last_record_fields = rec_pairs
            styp = 'struct { ' + ' '.join(fields) + ' }'
            if rec_pairs:
                _load_sap_members()[7].setdefault(styp, {}).update(dict(rec_pairs))  # 链尾类型可查 (vak262)
            return styp
        if v == 'PROCEDURE':  # 过程类型参数 (vpc14b: PROCEDURE next_symbol (VAR p1: ...))
            p.pos += 1
            if p.tk()[0] == 'id' and p.tk(1)[1] == '(':
                p.pos += 1  # 过程名 (实参名在参数表侧, 类型内名字仅装饰)
            inner = []
            if p.accept('('):
                cur_names, cur_var, cur_type = [], False, ''
                while p.tk()[1] != ')' and p.tk()[0] != 'eof':
                    k2, v2 = p.tk()
                    if v2 == ';':
                        for cn in cur_names:
                            inner.append(self._decl(
                                _c_param_type(cur_type, cur_var), cn))
                        cur_names, cur_var, cur_type = [], False, ''
                        p.pos += 1
                        continue
                    if v2 == 'VAR':
                        cur_var = True
                        p.pos += 1
                        continue
                    if k2 == 'id' and p.tk(1)[1] == ':':
                        cur_names.append(v2)
                        p.pos += 2
                        cur_type = self.read_type(p)
                        continue
                    p.pos += 1
                p.accept(')')
            for cn in cur_names:
                inner.append(self._decl(_c_param_type(cur_type, cur_var), cn))
            return 'void (*__FPNAME__)(%s)' % ', '.join(inner)
        if v == '(':  # 匿名枚举局部 (vkb51 ReqKind : (tab_req, row_req, nil_req)):
            # 值提升为模块级 enum 常量 (发射期), 变量类型给 int;
            # 与头 enumc/本模块 const 撞名的值改名隔离 — 解析期即登记
            # (chain 在函数体翻译期就要查改名表; 丢弃会让 case 标签重复, vpc10)
            p.pos += 1
            while p.tk()[1] != ')' and p.tk()[0] != 'eof':
                if p.tk()[0] == 'id':
                    ev = p.tk()[1]
                    if ev not in p._anon_enum_renames \
                            and (ev in _load_sap_members()[2] or ev in p.consts):
                        p._anon_enum_renames[ev] = ev + '_l'
                    _ANON_ENUMS.append(ev)
                p.pos += 1
            p.accept(')')
            return 'int'
        if v == '^':
            p.pos += 1
            return p.tk()[1] + ' *'
        if v == 'SET':
            p.pos += 1  # SET
            p.accept('OF')
            e0 = p.tk()[1]; p.pos += 1
            if p.tk()[1] == '..':  # SET OF lo..hi → SmallSet<int, hi> (模块本地集合, 与外部 Set 无交互)
                p.pos += 1
                hi = p.tk()[1]; p.pos += 1
                return 'tsp00_SmallSet<int, %s>' % hi
            if '...' in e0:  # 子界已被 _fold_ranges 折成 'lo...hi' (vak51 kw_set)
                return 'tsp00_SmallSet<int, %s>' % e0.split('...', 1)[1].strip()
            e0 = _c_type_name(e0)
            # SET OF <Enum 包装> → 元素取裸 _Enum, max 取包装模板的 maxVal (SAP 惯例:
            # tsp00_SmallSet<tak_changetype_Enum, ...>, vak642 number_set/vak544 filter_set)
            tgt = _load_sap_members()[8].get(e0, '')
            m = re.match(r'tsp00_Enum<\s*([\w:]+)\s*,\s*([\w:]+)', tgt or '')
            if m:
                return 'tsp00_SmallSet<%s, %s>' % (m.group(1), m.group(2))
            if e0.lower() == 'char':
                # SAP ptoc00: SET OF char → SET_TYPE_MSP00(unsigned char,255,33)
                return 'tsp00_Set<unsigned char, 255, 33>'
            return 'tsp00_SmallSet<%s, %s>' % (e0, _set_max(e0))
        if v == 'ARRAY':
            p.pos += 1
            dims = []
            lbs0 = []  # P53: 每维 Pascal 下界 (数字才记; 枚举/常量界按 1)
            if p.tk()[1] == '[':
                p.pos += 1
                while True:
                    lo = p.tk()[1]; p.pos += 1
                    if p.tk()[1] == '..':
                        p.pos += 1
                        hi = p.tk()[1]; p.pos += 1
                        dims.append(self._dim_txt(lo, hi))
                        lbs0.append(int(lo) if lo.lstrip('-').isdigit() else 1)
                    elif '..' in lo or '...' in lo:  # 折叠的子界 token
                        dims.append(self._dim_txt(lo, ''))
                        fb0 = lo.split('..')[0].strip()
                        lbs0.append(int(fb0) if fb0.lstrip('-').isdigit() else 1)
                    else:  # 裸类型界 (枚举全范围): max+1
                        dims.append('((%s) + 1)' % _set_max(lo)
                                    if not lo.isdigit() else '(%s)' % lo)
                        lbs0.append(int(lo) if lo.isdigit() else 1)
                    if p.accept(','):
                        continue
                    p.accept(']')
                    break
            while p.tk()[1] != 'OF' and p.tk()[0] != 'eof':
                p.pos += 1
            p.accept('OF')
            et = self.read_type(p)
            dim = ']['.join(dims) if dims else '1'
            if '__DIMS__' in et:  # 嵌套数组: 维度合并 [d1][d2]
                inner_base, inner_dim = et.split('__DIMS__', 1)
                mb0 = re.search(r'\|BASES=([\d,]+)', inner_dim)
                ib0 = [int(x) for x in mb0.group(1).split(',')] if mb0 else []
                if mb0:
                    inner_dim = inner_dim[:mb0.start()]
                res0 = '%s__DIMS__%s][%s' % (inner_base, dim, inner_dim)
                allb0 = lbs0 + ib0
                if any(b0 for b0 in allb0):
                    res0 += '|BASES=%s' % ','.join(str(b0) for b0 in allb0)
                return res0
            # P53: 非零下界内联附注 (chain 的 [i] 按此发射 (i)-lo)
            if any(b0 for b0 in lbs0):
                return '%s__DIMS__%s|BASES=%s' % (et, dim, ','.join(str(b0) for b0 in lbs0))
            return '%s__DIMS__%s' % (et, dim)
        typ = p.tk()[1]
        p.pos += 1
        if typ in ('-', '+') and p.tk()[0] == 'num':
            # 匿名子界带符号下界 (vin40 text_sign : -1 .. +1): 消费到声明结束, 类型给 Int4
            while p.tk()[0] != 'eof' and not (p.tk()[0] == 'sym' and p.tk()[1] in (';', ')')):
                p.pos += 1
            typ = 'tsp00_Int4'
        if p.tk()[1] == '..':
            p.pos += 2  # 跳过 .. 和上界
            typ = 'tsp00_Int4'
        elif '...' in typ:  # _fold_ranges 已折叠的子界 token (vin86: f : f1..f_down)
            typ = 'tsp00_Int4'
        if typ.lower() in ('integer', 'boolean', 'char', 'real'):
            typ = typ.lower()  # Pascal 不区分大小写 (vak37 的 Integer)
        return _canonical_type(typ)

    _CPP_KW = {'int', 'float', 'double', 'char', 'bool', 'long', 'short', 'true', 'false',
               'signed', 'unsigned', 'void', 'union', 'enum', 'new', 'delete',
               'operator', 'template', 'class', 'struct', 'const', 'static',
               'this', 'virtual', 'public', 'private', 'protected', 'friend',
               'inline', 'explicit', 'mutable', 'namespace', 'using', 'try',
               'catch', 'throw', 'typeid', 'register', 'volatile', 'extern',
               'default', 'case', 'switch', 'do', 'while', 'for', 'return',
               'break', 'continue', 'sizeof', 'typedef', 'goto', 'auto',
               'compl', 'bitand', 'bitor', 'asm', 'wchar_t', 'exit', 'main', 'abs'}

    def _rename(self, v):
        """C++ 保留字变量名 → v_p (声明与引用统一)."""
        if v in self._CPP_KW:
            return v + '_p'
        if v in _load_sap_members()[6]:
            return v + '_p'  # SAP 宏名: 引用会展开, 统一改名
        if v in _load_sap_members()[2]:
            return v + '_p'  # 头文件枚举值 (C++03 枚举值在全局作用域), 同名变量改名 (vak260 p_index)
        if v == 'str':
            return 'str_p'  # libc 冲突 (vpr08)
        return v

    def mod_type(self, p, typedefs):
        """模块级 TYPE 段: name = body; → typedef 文本. 枚举值注册 consts."""
        p.pos += 1  # TYPE
        while True:
            k, v = p.tk()
            if k == 'eof' or v in ('PROCEDURE', 'FUNCTION', 'VAR', 'BEGIN', 'CONST'):
                break
            if k != 'id':
                p.pos += 1
                continue
            name = self._rename(v); p.pos += 1
            if not p.accept('='):
                continue
            if name in getattr(p, 'typedef_seen', set()):
                continue  # 条件编译变体 (&ifdef): 只取第一个
            tbody = self._type_body(p, name)
            if tbody:
                typedefs.append(tbody + ';')
                if tbody.startswith('typedef enum'):
                    # 本模块局部枚举类型名: st_for 的 INC 改写判定用 (P31b, 迭代 91)
                    self._enum_typedef_names = getattr(self, '_enum_typedef_names', set()) | {name}
                if '[' in tbody or 'tsp00_Array' in tbody:
                    # 本模块数组 typedef 名: 赋值 memcpy 判定用 (P36b, 迭代 91;
                    # vak16 tak16_mantory / tak16_keyextno 行与整组拷贝)
                    # 判定收紧: 名字后直接跟 [ 才是数组 typedef — 含数组字段的
                    # struct (tak_colsort 族) 不是 (P36b 修正, 迭代 91b)
                    if re.search(re.escape(name) + r'\s*\[', tbody) or \
                            re.search(r'tsp00_Array\s*<[^>]*>\s*' + re.escape(name) + r'\b', tbody):
                        self._array_typedef_names = getattr(self, '_array_typedef_names', set()) | {name}
                p.typedef_seen = getattr(p, 'typedef_seen', set()) | {name}
                ma = re.match(r'typedef\s+(.+?)\s+(\w+)\s*\[', tbody)
                if ma:
                    _MOD_ARRAYS[ma.group(2)] = ma.group(1).strip()  # 模块级数组类型
                ms = re.match(r'typedef\s+tsp00_(?:Small)?Set\s*<.*>\s*(\w+)\s*$', tbody)
                if ms:
                    _MOD_SETS.add(ms.group(1))  # 模块级 SET OF 类型
                if tbody.startswith('typedef struct'):
                    # 模块 RECORD: 注册成员 (WITH 成员解析/链尾类型需要)
                    body = tbody[tbody.find('{') + 1: tbody.rfind('}')]
                    mem4 = _load_sap_members()
                    members, ft2, fp2 = set(), {}, set()
                    for seg in body.split(';'):
                        seg = seg.strip()
                        if not seg:
                            continue
                        lm = re.search(
                            r'([\w:<>,\s&*]+?)\s*&?\s*(\w+)\s*(\[[^\]]*\])?\s*$',
                            seg)
                        if lm and lm.group(2) and '(' not in seg:
                            members.add(lm.group(2))
                            ty = lm.group(1).strip()
                            if lm.group(3):
                                ty = ty + ' __DIMS__' + lm.group(3)
                            ft2[lm.group(2)] = ty
                            fp2.add(lm.group(2))
                    if members:
                        # 双键注册: chain 下标经 _MOD_ARRAYS 取到的 cur_class 是
                        # 元素结构体全文 (匿名 RECORD 数组), 字段豁免/类型传播按
                        # 该键查询 — 只注册 typedef 名会让 .pos 类枚举值名字落
                        # 裸名分支丢点 (vak10 used_blocks[ix].pos, 迭代 71)
                        for rk in {name} | {_MOD_ARRAYS.get(name, '').strip()}:
                            if not rk:
                                continue
                            mem4[4].setdefault(rk, set()).update(members)
                            mem4[7].setdefault(rk, {}).update(ft2)
                            mem4[9].setdefault(rk, set()).update(fp2)
        # 前向引用: Ptr = ^T; T = RECORD ... END; → 先声明 struct T, 记录用具名 struct (vak260)
        rec_re = re.compile(r'^typedef struct \{(.*)\} (\w+);$')
        for i, td in enumerate(typedefs):
            mp = re.match(r'^typedef (\w+) \*(\w+);$', td)
            if not mp:
                continue
            for j in range(i + 1, len(typedefs)):
                mr = rec_re.match(typedefs[j])
                if mr and mr.group(2) == mp.group(1):
                    typedefs[j] = 'typedef struct %s {%s} %s;' % (mp.group(1), mr.group(1), mp.group(1))
                    typedefs[i] = 'struct %s; %s' % (mp.group(1), td)
                    break

    def _type_body(self, p, name):
        k, v = p.tk()
        if v == 'PACKED':  # PACKED ARRAY/RECORD/SET OF ...: 剥离后走对应分支
            p.pos += 1
            v = p.tk()[1]
        mem = _load_sap_members()
        if name in mem[5] or name in mem[8]:
            _h0 = _TYPEDEF_SRC.get(name) or _TYPEDEF_SRC.get(name + '_Param') \
                or _TYPEDEF_SRC.get(name + '_Enum')
            if _h0:
                _TYPE_INC_NEED[name] = _h0  # 定义头不在本 TU 的 include 链时需注入 (vsp41 zoned_type)
            return ''  # genhdr/ptoc00 头已有此 typedef: 跳过
        # (迭代 70 试错: "自身 genhdr 副本豁免"解除全部 ~250 个模块的 typedef 跳过,
        #  typedef 冲突全面爆发 290→217 — 已回滚; vak10 类改走 P10 头侧修正)
        if v == '(':
            p.pos += 1
            vals = []
            while True:
                k2, v2 = p.tk()
                if v2 == ')' or k2 == 'eof':
                    p.accept(')')
                    break
                if k2 == 'id':
                    vals.append(v2)
                    p.consts[v2] = None  # 枚举值: 裸名豁免
                p.pos += 1
            _, _, enumc0 = _load_sap_members()[0], _load_sap_members()[1], \
                _load_sap_members()[2]
            if vals and all(v2 in enumc0 for v2 in vals):
                # genhdr 已有此枚举: 跳过; SAP 惯例 C 包装名 = 't'+Pascal 名
                # (须全部值已知: hour/min/sec 里只有 hour 是别处枚举值, any 会误跳 vkb79)
                if _SAP_MEMBERS is not None:
                    _load_sap_members()[8][name] = 't' + name
                _hdr0 = _TYPEDEF_SRC.get(name + '_Param') or _TYPEDEF_SRC.get(name + '_Enum')
                if _hdr0:
                    _TYPE_INC_NEED[name] = _hdr0  # 定义头不在本 TU 的 include 链时需注入 (vsp41 zoned_type)
                return ''  # genhdr 已有此枚举: 跳过
            return 'typedef enum { %s } %s' % (', '.join(vals), name)
        if v == 'RECORD':
            st = self.read_type(p)
            for fname, ftyp in self._last_record_fields:
                if _SAP_MEMBERS is not None:
                    _SAP_MEMBERS[1].add(fname)
                    _SAP_MEMBERS[7].setdefault(name, {})[fname] = \
                        _norm_type(ftyp.split('__DIMS__')[0])
                    _SAP_MEMBERS[9].setdefault(name, set()).add(fname)
            return 'typedef %s %s' % (st, name)
        if v == 'ARRAY':
            p.pos += 1
            dims = []
            tbs0 = []  # P53: TYPE 级每维下界 → 注册表 (chain 查 cur_class)
            if p.tk()[1] == '[':
                p.pos += 1
                while True:
                    lo = p.tk()[1]; p.pos += 1
                    if p.tk()[1] == '..':
                        p.pos += 1
                        hi = p.tk()[1]; p.pos += 1
                        dims.append(self._dim_txt(lo, hi))
                        tbs0.append(int(lo) if lo.lstrip('-').isdigit() else 1)
                    elif '..' in lo or '...' in lo:
                        dims.append(self._dim_txt(lo, ''))
                        fb1 = lo.split('..')[0].strip()
                        tbs0.append(int(fb1) if fb1.lstrip('-').isdigit() else 1)
                    else:
                        dims.append('((%s) + 1)' % _set_max(lo)
                                    if not lo.isdigit() else '(%s)' % lo)
                        tbs0.append(int(lo) if lo.isdigit() else 1)
                    if p.accept(','):
                        continue
                    p.accept(']')
                    break
            _pascal_arr_bases()[name.upper()] = tbs0  # P53: 本模块 TYPE 注册
            while p.tk()[1] != 'OF' and p.tk()[0] != 'eof':
                p.pos += 1
            p.accept('OF')
            etext = self.read_type(p)
            for fname, ftyp in self._last_record_fields:
                if _SAP_MEMBERS is not None:
                    _SAP_MEMBERS[1].add(fname)
                    _SAP_MEMBERS[7].setdefault(name, {})[fname] = \
                        _norm_type(ftyp.split('__DIMS__')[0])
                    _SAP_MEMBERS[9].setdefault(name, set()).add(fname)
            dim = ']['.join(dims) if dims else '1'
            if '__DIMS__' in etext:  # 嵌套数组: 维度合并
                inner_base, inner_dim = etext.split('__DIMS__', 1)
                inner_dim = inner_dim.split('|BASES=')[0]  # P53
                return 'typedef %s %s[%s][%s]' % (inner_base, name, dim, inner_dim)
            return 'typedef %s %s[%s]' % (etext, name, dim)
        if v == '^':
            p.pos += 1
            return 'typedef %s *%s' % (p.tk()[1], name)
        if v == 'SET':
            p.pos += 1  # SET
            p.accept('OF')
            e0 = p.tk()[1]; p.pos += 1
            if p.tk()[1] == '..':  # TYPE x = SET OF lo..hi → SmallSet<int, hi>
                p.pos += 1
                hi = p.tk()[1]; p.pos += 1
                return 'typedef tsp00_SmallSet<int, %s> %s' % (hi, name)
            if '...' in e0:  # 子界已被 _fold_ranges 折成 'lo...hi'
                return 'typedef tsp00_SmallSet<int, %s> %s' % (e0.split('...', 1)[1].strip(), name)
            e0 = _c_type_name(e0)
            tgt = _load_sap_members()[8].get(e0, '')
            m = re.match(r'tsp00_Enum<\s*([\w:]+)\s*,\s*([\w:]+)', tgt or '')
            if m:
                return 'typedef tsp00_SmallSet<%s, %s> %s' % (m.group(1), m.group(2), name)
            if e0.lower() == 'char':
                # SAP ptoc00: SET OF char → SET_TYPE_MSP00(unsigned char,255,33)
                return 'typedef tsp00_Set<unsigned char, 255, 33> %s' % name
            return 'typedef tsp00_SmallSet<%s, %s> %s' % (e0, _set_max(e0), name)
        t1 = p.tk()[1]; p.pos += 1
        if t1 == '-' and p.tk()[1].isdigit():
            p.pos += 1  # 负下界子界 (-1..4)
            if p.tk()[1] == '..':
                p.pos += 2
                return 'typedef tsp00_Int4 %s' % name
            return 'typedef tsp00_Int4 %s' % name
        if p.tk()[1] == '..':
            p.pos += 2
            return 'typedef tsp00_Int4 %s' % name
        return 'typedef %s %s' % (t1, name)

    def _prescan_consts(self):
        """模块 CONST 段预扫: 常量名先注册 (前向声明的参数改名可见)."""
        toks = self.toks
        for i, (k, v) in enumerate(toks):
            if v == 'CONST':
                j = i + 1
                while j < len(toks):
                    v2 = toks[j][1]
                    if v2 in ('PROCEDURE', 'FUNCTION', 'TYPE', 'VAR', 'BEGIN'):
                        break
                    if toks[j][0] == 'id' and j + 1 < len(toks) \
                            and toks[j + 1][1] == '=' \
                            and _SAP_MEMBERS is not None \
                            and toks[j][1] not in _SAP_MEMBERS[6] \
                            and len(toks[j][1]) > 2:
                        _SAP_MEMBERS[6][toks[j][1]] = ''
                        self.consts.setdefault(toks[j][1], None)
                    j += 1

    def _prescan_sigs(self):
        """签名预扫: PROCEDURE/FUNCTION 头 → proc_sigs (调用点先于定义时可用)."""
        toks = self.toks
        i, n = 0, len(toks)
        while i < n:
            k, v = toks[i]
            if k == 'id' and v in ('PROCEDURE', 'FUNCTION'):
                j = i + 1
                if j < n and toks[j][0] == 'id':
                    fname = toks[j][1]
                    j += 1
                    sig = []
                    if j < n and toks[j] == ('sym', '('):
                        depth = 1
                        j += 1
                        names, cur_type, in_type = [], '', False
                        cur_isvar = False
                        while j < n and depth > 0:
                            k2, v2 = toks[j]
                            if v2 == '(':
                                depth += 1
                            elif v2 == ')':
                                depth -= 1
                                if depth == 0:
                                    if names and cur_type:
                                        t0 = _c_param_type(cur_type, cur_isvar)
                                        if not t0.endswith(' &') and cur_isvar:
                                            t0 = t0 + ' &'
                                        sig.extend([t0] * len(names))
                                    break
                            elif v2 == ';':
                                if names and cur_type:
                                    t0 = _c_param_type(cur_type, cur_isvar)
                                    if not t0.endswith(' &') and cur_isvar:
                                        t0 = t0 + ' &'
                                    sig.extend([t0] * len(names))
                                names, cur_type, in_type = [], '', False
                                cur_isvar = False
                            elif v2 == 'VAR':
                                cur_isvar = True
                            elif v2 == ':':
                                in_type = True
                            elif v2 == ',':
                                pass
                            elif k2 == 'id':
                                if in_type:
                                    cur_type = (cur_type + ' ' + v2).strip()
                                else:
                                    names.append(v2)
                            j += 1
                    self.proc_sigs[fname] = sig
                    i = j
            i += 1

    def _dim_txt(self, lo, hi):
        """数组维度表达式; 处理 _fold_ranges 的 'lo...hi' 折叠 token."""
        if lo and '...' in str(lo):
            a, b = str(lo).split('...', 1)
            return '((%s) - (%s) + 1)' % (b, a)
        return '(%s) - (%s) + 1' % (hi, lo)

    def _decl(self, ftyp, fname):
        """声明拼接: 含 __DIMS__ 的数组类型把维度移到名后; __FPNAME__ 是函数
        指针类型的名字占位 (vpc14b 过程类型参数, read_type 生成)."""
        if '__FPNAME__' in ftyp:
            return ftyp.replace('__FPNAME__', fname)
        if fname in self._CPP_KW:
            fname += '_p'  # 记录字段名是 C++ 关键字 (a58_strat 的 enum 字段)
        if '__DIMS__' in ftyp:
            base, n = ftyp.split('__DIMS__')
            n = n.split('|BASES=')[0]  # P53: 下标基附注不进 C 数组尺寸
            return '%s %s[%s]' % (base, fname, n)
        return '%s %s' % (ftyp, fname)

    def _fold_ranges(self):
        """X .. Y → 'X...Y' 单 token (CASE 子界; '..' 仅此用途).
        链上下文不折 (vin05: sel [i].column .. sel [i].fend 的界是 WITH 字段链 —
        折叠把 hi 界吞进单 token, 链前缀 hg. 在折叠边界丢失 → 未声明)."""
        toks, out, i = self.toks, [], 0
        while i < len(toks):
            if (i + 2 < len(toks) and toks[i][0] in ('id', 'str')
                    and toks[i + 1][1] == '..' and toks[i + 2][0] in ('id', 'str')
                    and (not out or out[-1] != ('sym', '.'))
                    and (i + 3 >= len(toks)
                         or toks[i + 3] not in (('sym', '.'), ('sym', '[')))):
                out.append(('id', toks[i][1] + '...' + toks[i + 2][1]))
                i += 3
            else:
                out.append(toks[i])
                i += 1
        self.toks = out

    def st_case(self, stops):
        """CASE x OF l1,l2: stmt; ... ELSE stmt END → switch + case + break."""
        self.pos += 1
        e = self.expr(stops={'OF'})
        self.accept('OF')
        self.w('switch (' + e + ') {')
        self.indent += 1
        while True:
            k, v = self.tk()
            if k == 'eof' or v == 'END':
                break
            if v in ('ELSE', 'OTHERS', 'OTHERWISE'):
                self.pos += 1
                self.accept(':')  # OTHERWISE: (带冒号形式)
                while True:
                    if self.tk()[1] in ('END', ';') or self.tk()[0] == 'eof':
                        self.w('break;')
                        break
                    self.statement({'END', ';'} | set(stops))
                    self.w('break;')
                    if self.tk()[1] == ';':
                        self.pos += 1
                        continue
                    break
                continue
            labels, sep = self._case_labels()
            if sep != ':':
                break  # 语法异常, 防死循环
            self.pos += 1
            for lab in labels:
                self.w(lab)
            self.statement({';', 'END'} | set(stops))
            self.w('break;')
            if self.tk()[1] == ';':
                self.pos += 1
        self.indent -= 1
        self.accept('END')
        self.w('}')

    def st_with(self, stops):
        self.pos += 1
        prefixes, typs = [], []
        while True:
            self.last_type = ''
            r = self.chain(self.pos, as_prefix=True)
            prefix, ptr = r[0], r[2]
            if isinstance(ptr, tuple):
                ptr = ptr[2] if len(ptr) > 2 else False
            prefixes.append((prefix, ptr))
            self.pos = r[1]  # chain 的 j → 同步 pos
            # 立即入栈: 多对象时后续对象的 chain 递归依赖前面的对象
            self.with_stack.append((prefix, ptr, self.last_type))
            # 推进到 ',' 或 DO
            while self.tk()[1] not in ('DO', ',') and self.tk()[0] != 'eof':
                self.pos += 1
            if self.accept(','):
                continue
            self.accept('DO')
            break

        self.w('{  /* WITH ' + ' , '.join(p for p, _ in prefixes) + ' */')
        self.indent += 1
        self.statement({'END'} | set(stops))
        self.indent -= 1
        for _ in prefixes:
            self.with_stack.pop()
        self.w('}')

    def assign_or_call(self, stops):
        start = self.pos
        txt, self.pos = self.chain(self.pos)
        lhs_type = self.last_type  # LHS 链尾类型 (rhs 解析会覆盖 last_type)
        lhs_ptr = getattr(self, 'last_chain_ptr', False)
        lhs_ptrtype = getattr(self, 'last_chain_ptrtype', None)
        k, v = self.tk()
        if v == ':=':
            self.pos += 1
            rhs = self.expr(stops={';'} | set(stops))
            fr = self.func_result
            if fr and fr[0] == txt:
                # FUNCTION 名赋值 = 返回值; 指针返回类型走 assign_text 的 cast 逻辑
                rptr = fr[2] if len(fr) > 2 and _is_ptr(fr[2]) else ''
                self.w(self.assign_text(fr[1], rhs, fr[2] if len(fr) > 2 else '',
                                        False, rptr) + ';')
                return
            self.w(self.assign_text(txt, rhs, lhs_type, lhs_ptr, lhs_ptrtype) + ';')
            return
        # 调用语句: 链 + 可选括号参数
        if self.tk()[0] == 'sym' and self.tk()[1] == '(':
            args, self.pos, vals, tys = self.call_args(self.pos, stops)
            callee = txt.split()[0].split('.')[0].split('->')[0]
            if callee in ('memcpy', 'memmove') and len(vals) == 3:
                def _gg(tn):
                    tn = _strip_qual(tn)
                    return tn.startswith('tgg90') or tn.startswith('tgg91')
                s1 = vals[1].strip()
                lit1 = s1.startswith('"') or (re.fullmatch(r'\w+', s1)
                                              and self._macro_str(s1) is not None)
                if _gg(tys[0]) and lit1:
                    self.w('%s.becomes(%s);' % (vals[0], s1))
                    return
                nv = list(vals)
                # 标量 accessor 目的/源参: map_real() 返回 tsp00_Shortreal&, 无衰减 → 取址
                # (数组 accessor map_c4() 原本能衰减, 取址后地址相同, memcpy(void*) 仍成立)
                for _ai in (0, 1):
                    if _ai < len(nv) and re.fullmatch(r'[\w .>\-]+\(\)', nv[_ai].strip()):
                        nv[_ai] = '(char *)&(%s)' % nv[_ai].strip()
                if _gg(tys[0]):
                    nv[0] = '(char *)&(%s)' % vals[0]
                if len(tys) > 1 and _gg(tys[1]):
                    nv[1] = '(char *)&(%s)' % vals[1]
                if nv != vals:
                    self.w('memcpy(%s, %s, %s);' % (nv[0], nv[1], nv[2]))
                    return
            sig = self.proc_sigs.get(callee)
            enumc_set = _load_sap_members()[2]

            def _is_strlit(a):
                if re.fullmatch(r'".*"', a):
                    return a
                if re.fullmatch(r'\w+', a):
                    return self._macro_str(a)
                return None

            has_str = any(_is_strlit(a) for a in vals)
            if sig and len(vals) == len(sig) and not has_str:
                wrap, nv = [], []
                for vi, av in enumerate(vals):
                    t = sig[vi]
                    if (re.fullmatch(r'\w+', av) and av in enumc_set
                            and t and not re.match(r'(integer|tsp00_Int\d|boolean|tsp00_Bool|char\b|tsp00_C\d)', t)
                            and not t.endswith('_Enum') and not t.endswith('_Param') and not _is_ptr(t)
                            and 'tsp00_Enum' in str(_load_sap_members()[8].get(t, ''))):
                        tn = '_enump%d' % len(wrap)
                        tdecl = t.replace('&', '').strip()
                        wrap.append('%s %s; %s.becomes(%s);' % (tdecl, tn, tn, av))
                        nv.append(tn)
                    elif re.fullmatch(r'\[\s*.*?\s*\]', av) and t:
                        # 集合字面量实参 → SmallSet 临时
                        tn = '_setp%d' % len(wrap)
                        elems = [e.strip() for e in av[1:-1].split(',') if e.strip()]
                        chain_s = '.clear()' + ''.join(
                            '.addElement(%s)' % e for e in elems)
                        tdecl = t.replace('&', '').strip()
                        wrap.append('%s %s; %s%s;' % (tdecl, tn, tn, chain_s))
                        nv.append(tn)
                    else:
                        nv.append(av)
                args_txt, tmps2 = self._ptr_casts(nv, sig)
                if wrap or tmps2:
                    self.w('{ ' + ' '.join(wrap + tmps2) + ' '
                           + txt + '(' + args_txt + ')' + '; }')
                else:
                    self.w(txt + '(' + args_txt + ')' + ';')
                return
            if sig and any(_is_strlit(a) for a in vals):
                tmps, nv = [], []
                for vi, av in enumerate(vals):
                    t0 = (sig[vi] if vi < len(sig) else '').replace('&', '').strip()
                    t = sig[vi] if vi < len(sig) else ''
                    sv = _is_strlit(av)
                    if sv is not None and (t0 in _STR_TYPES
                            or re.match(r'tsp\d*_[Cc]\d+$|OldPascalString', t0)):
                        tn = '_strtmp%d' % len(tmps)
                        tmps.append('%s %s; %s.rawAssign(%s)' % (t0, tn, tn, sv))
                        nv.append(tn)
                    elif (re.fullmatch(r'\w+', av) and av in enumc_set
                            and t and not re.match(r'(integer|tsp00_Int\d|boolean|tsp00_Bool|char\b|tsp00_C\d)', t)
                            and not t.endswith('_Enum') and not t.endswith('_Param') and not _is_ptr(t)
                            and 'tsp00_Enum' in str(_load_sap_members()[8].get(t, ''))):
                        tn = '_enump%d' % len(tmps)
                        tdecl = t.replace('&', '').strip()
                        tmps.append('%s %s; %s.becomes(%s);' % (tdecl, tn, tn, av))
                        nv.append(tn)
                    elif re.fullmatch(r'\[\s*.*?\s*\]', av) and t:
                        # 集合字面量实参 → 临时集合 (vut07; has_str 路径此前缺此分支)
                        tn = '_setp%d' % len(tmps)
                        elems = [e.strip() for e in av[1:-1].split(',') if e.strip()]
                        tdecl = t.replace('&', '').strip()
                        tmps.append('%s %s; %s%s;' % (tdecl, tn, tn,
                                    '.clear()' + ''.join('.addElement(%s)' % e for e in elems)))
                        nv.append(tn)
                    else:
                        nv.append(av)
                args_txt, tmps2 = self._ptr_casts(nv, sig)
                self.w('{ ' + '; '.join(tmps + tmps2) + '; '
                       + txt + '(' + args_txt + ')' + '; }')
                return
            txt = txt + '(' + args + ')'
        self.w(txt + ';')

    def _wrap_arg(self, av, t, tmps):
        """单实参包装: 指针 cast / 引用临时 / 枚举 becomes. t 含 '&' 为引用形参."""
        a = av.strip()
        if not t or not a:
            return a
        import os as _o
        if _o.environ.get('VDN_DBG') and a == 'Oid':
            import sys as _s
            print('DBG wrap a=%r t=%r' % (a, t), file=_s.stderr)

        if '(*' in t and re.fullmatch(r'\w+', a):
            return a  # 函数指针形参收函数名: 名字到指针隐式衰减, cast 反而坏形
        b0 = self._buf_arg(a, t)  # 先于 cast: 无类型缓冲区参数要的是地址
        if b0:
            return b0
        if (t.endswith('Ptr') or t.endswith('ptr') or '*' in t) \
                and '&' not in t and not a.startswith('(' + t) \
                and not re.fullmatch(r'\w+', a):
            return '(%s)(%s)' % (t, a)
        if re.fullmatch(r'\[\s*.*?\s*\]', a) and t:
            # 集合字面量实参 → 临时集合 (vut07: t14bufdisplay(..., [utds_minbuf, utds_display], ...);
            # 必须在 '&' 引用分支之前 — 那里的字面量路径会把原样返回)
            tn = '_setp%d' % len(tmps)
            elems = [e.strip() for e in a[1:-1].split(',') if e.strip()]
            tdecl = t.replace('&', '').strip()
            tmps.append('%s %s; %s%s;' % (tdecl, tn, tn,
                        '.clear()' + ''.join('.addElement(%s)' % e for e in elems)))
            return tn
        m_su = re.fullmatch(r'(.+?)\s*\+\s*(\[[^\[\]]*\])\s*', a) \
            or re.fullmatch(r'\s*(\[[^\[\]]*\])\s*\+\s*(.+)', a)
        if m_su and _is_set_type(_strip_qual(t)):
            # 集合并集实参 scan + [lit] (vxt07): 装配成临时集 (Set 无 operator+,
            # addSet 拷贝一侧 + 字面量 addElement); 语句表达式就地求值
            ts0 = _strip_qual(t)
            X2, L2 = (m_su.group(1).strip(), m_su.group(2)) \
                if not m_su.group(1).lstrip().startswith('[') \
                else (m_su.group(2).strip(), m_su.group(1))
            fill2 = self._set_lit_stmt('_sp0', L2, clear=True)
            return ('__extension__ ({ %s _sp0; _sp0 = (%s); %s; _sp0 })'
                    % (ts0, X2, fill2))
        m_sm = re.fullmatch(r'(.+?)\s*-\s*(\[[^\[\]]*\])\s*', a)
        if m_sm and _is_set_type(_strip_qual(t)):
            # 集合差实参 S - [lits] (vkb720 fileHandling_gg00 - [hsCollisionTest]):
            # 表达式位置无 operator- → 临时集 delSet (与上方 + 分支同构)
            ts0 = _strip_qual(t)
            X3, L3 = m_sm.group(1).strip(), m_sm.group(2)
            body3 = ''.join('.delSet(%s)' % e.strip()
                            for e in L3[1:-1].split(',') if e.strip())
            return ('__extension__ ({ %s _sp0; _sp0 = (%s); _sp0%s; _sp0 })'
                    % (ts0, X3, body3))
        if '&' in t:
            tval0 = t.replace('&', '').strip()
            if a.startswith('* '):
                # 解引用实参: 引用形参(非指针目标)保留 (*x) 绑定; 其余传指针本身
                if not _is_ptr(tval0):
                    return '(%s)' % a
                return a[1:].strip()
            if re.fullmatch(r'\w+', a) \
                    and any(scope.get(a) for scope in self.var_ptr) \
                    and not _is_ptr(tval0):
                vt = self.type_of(a) or ''
                if 'void' in vt.lower() or 'MoveObj' in vt or 'Buf' in vt:
                    tn = '_refp%d' % len(tmps)
                    tmps.append('%s %s = *(%s *)&(%s);' % (tval0, tn, tval0, a))
                    return tn
                return '(*%s)' % a  # 指针实参 → 引用形参: 解引用 (ptoc 惯例)
            if '&' in t and tval0 in _CHAR_TYPES \
                    and re.search(r'\[\s*[^\]]+\s*\]|\w+\s*\(\)|\.', a):
                # VAR char 形参收异型字节左值 (teo00_Byte 等): 引用 cast
                # (vin04/vin21 s30gad(uc_msg[1]); C++ 中 char& 不能绑 unsigned char&)
                return '((%s &)(%s))' % (tval0, a)
            mstr = self._macro_str(a) if re.fullmatch(r'\w+', a) else None
            lit = mstr if mstr is not None else a
            strlit = lit.startswith('"') and (tval0 in _STR_TYPES
                    or re.match(r'tsp\d*_[Cc]\d+$|OldPascalString', tval0))
            if lit.startswith('"') or a.startswith('&') or a.startswith('(') \
                    or re.fullmatch(r'[\d\dxXa-fA-F\$]+', a):
                tn = '_refp%d' % len(tmps)
                tval = t.replace('&', '').strip()
                if strlit:
                    tmps.append('%s %s; %s.rawAssign(%s);' % (tval, tn, tn, lit))
                else:
                    a2 = a[1:].strip() if a.startswith('&') else a
                    tmps.append('%s %s = *(%s *)&(%s);' % (tval, tn, tval, a2))
                return tn
            if re.fullmatch(r'[\w\.\(\)\-\s>\[\]]+', a):
                # 左值类型与引用形参不同 (tsp00_PageNo 实参 → tsp00_Uint4&, vkb39):
                # 与 _ptr_casts 的同款分支对称 — Pascal 不严格, 引用 cast
                rt0 = self._chain_tail_type(a)
                # P5/ptocSynonym 双类型世界: Oid 的 tgg92/tgg00 两套 C++ 名并存,
                # 翻译器类型登记 (Pascal 侧) 与 C++ 定义侧可能各执一名 — mappable
                # 类对 (SAP CHECK_MAPPABLE 认证) 直接引用 cast (vkb51)
                if rt0 and tval0:
                    _rr = _strip_qual(_canonical_type(_resolve_t(rt0)))
                    _rv = _strip_qual(_canonical_type(_resolve_t(tval0)))
                    _sp_r = _strip_qual(_canonical_type(rt0))
                    _sp_v = _strip_qual(_canonical_type(tval0))
                    # 同一底层类型但 C++ 拼写不同: 引用绑不上 → cast (vkb51 Oid)
                    if _rr == _rv and _sp_r != _sp_v:
                        return '(%s &)(%s)' % (tval0, a)
                if rt0 and (not _is_ptr(rt0) or _is_ptr(tval0)) \
                        and _resolve_t(rt0) != _resolve_t(tval0):
                    return '(%s &)(%s)' % (tval0, a)
            return a
        if re.fullmatch(r'\w+', a) and a in _load_sap_members()[2] \
                and not re.match(r'(integer|tsp00_Int\d|boolean|tsp00_Bool|char\b|tsp00_C\d)', t) \
                and not t.endswith('_Enum') and not t.endswith('_Param') and not _is_ptr(t) \
                and 'tsp00_Enum' in str(_load_sap_members()[8].get(t, '')):
            tn = '_enump%d' % len(tmps)
            tdecl = t.replace('&', '').strip()
            tmps.append('%s %s; %s.becomes(%s);' % (tdecl, tn, tn, a))
            return tn
        if re.fullmatch(r'\[\s*.*?\s*\]', a) and t:
            # 集合字面量实参 → 临时集合 (vut07: t14bufdisplay(..., [utds_minbuf, utds_display], ...);
            # 与 assign 路径的 _setp0 分支同构 — 表达式级调用此前缺此分支)
            tn = '_setp%d' % len(tmps)
            elems = [e.strip() for e in a[1:-1].split(',') if e.strip()]
            tdecl = t.replace('&', '').strip()
            tmps.append('%s %s; %s%s;' % (tdecl, tn, tn,
                        '.clear()' + ''.join('.addElement(%s)' % e for e in elems)))
            return tn
        return a

    def _buf_arg(self, a, t):
        """无类型缓冲区参数 (VAR tsp00_MoveObj/tsp00_Buf; SAP 头的 void */const void *)
        收到变量: Pascal 传的是它的地址。指针类变量/表达式直接传,
        其余 (集合/记录/串/gg 类对象) 取址。非缓冲区形参或拿不准时返回 None。"""
        t = t.strip()
        tb = _norm_type(t).replace('&', '').strip()
        untyped = t in ('void *', 'const void *', 'char *')
        if not untyped and tb not in _BUFFER_TYPES:
            return None
        a = a.strip()
        m_d = re.fullmatch(r'\(\*\s*(.+?)\s*\)\s*', a)
        if m_d:
            a = m_d.group(1).strip()  # (* ptr): Pascal 的 ptr^ 传给无类型参数 = 传指针本身
        if re.fullmatch(r'\w+', a):
            if self._macro_str(a) is not None or a in _load_sap_members()[2]:
                return None  # 宏名 (串常量) / 枚举值: 不是变量, 不能取地址
            if any(scope.get(a) for scope in self.var_ptr) or _is_ptr(self.type_of(a) or ''):
                return None  # 已是指针: 隐式转 void* 即可
            # 同类型左值直传: 'X &' 引用形参收同类型变量裸绑即可 (vsp82 sqlfreadp:
            # (tsp00_Buf *)(&buf) 是右值, 绑不上 tsp00_Buf&)
            if '&' in t and _norm_type(self.type_of(a) or '') == tb:
                return a
            # cast 类型必须是指针: 签名 'tsp00_Buf &' 是引用形式, 取址后要转成 'tsp00_Buf *'
            ct = t if untyped else tb + ' *'
            return '(%s)(&%s)' % (ct, a)
        if not untyped:
            return None
        rt = self._chain_tail_type(a)
        if rt and not _is_ptr(rt) and '..' not in a:
            return '(%s)(&(%s))' % (t, a)  # 非指针的左值 (如 gg91 会话号对象): 取地址
            # (走到这里时 untyped 必为真, t 本身就是指针类型)
        return None  # 指针类或类型未知: 原样传递

    def _ptr_casts(self, nv, sig):
        """指针形参: 显式 cast (@rec.field → MoveObjPtr 等).
        引用形参收到右值 (&x / 字面量 / cast) → 值临时变量. 返回 (args, tmps)."""
        out, tmps = [], []
        for vi, a in enumerate(nv):
            t = (sig[vi] if vi < len(sig) else '').strip()
            a = a.strip()
            if not t or not a:
                out.append(a)
                continue
            b0 = self._buf_arg(a, t)  # 先于 cast: 无类型缓冲区参数要的是地址
            if b0:
                out.append(b0)
                continue
            c1 = self._one_char(a) if t.replace('&', '').strip() in _CHAR_TYPES else None
            if c1:
                out.append(c1)  # Pascal 单字符串传给 char 形参
                continue
            if '(*' in t and re.fullmatch(r'\w+', a):
                out.append(a)  # 函数指针形参收函数名: 隐式衰减, cast 反而坏形
                continue
            # 裸名实参: 类型已知且与形参指针类型不同时也要 cast (@(p^) 折叠后的 p, vbd37)
            plain_bad = bool(re.fullmatch(r'\w+', a) and self.type_of(a)
                             and _is_ptr(self.type_of(a))
                             and _norm_type(self.type_of(a)) != _norm_type(t))
            if (_is_ptr(t) or '*' in t or t.endswith('Ptr')
                    or t.endswith('ptr')) and '&' not in t \
                    and not a.startswith('(' + t) \
                    and (plain_bad or not re.fullmatch(r'\w+', a)):
                out.append('(%s)(%s)' % (t, a))
                continue
            tval0 = t.replace('&', '').strip()
            if '&' in t and re.fullmatch(r'\w+', a) \
                    and any(scope.get(a) for scope in self.var_ptr) \
                    and not _is_ptr(tval0):
                vt = self.type_of(a) or ''
                if 'void' in vt.lower() or 'MoveObj' in vt or 'Buf' in vt:
                    tn = '_refp%d' % len(tmps)
                    tmps.append('%s %s = *(%s *)&(%s);' % (tval0, tn, tval0, a))
                    out.append(tn)
                else:
                    out.append('(*%s)' % a)  # 指针实参 → 引用形参: 解引用
                continue
            if '&' in t and tval0 in _CHAR_TYPES \
                    and re.search(r'\[\s*[^\]]+\s*\]|\w+\s*\(\)|\.', a):
                # VAR char 形参收异型字节左值 (teo00_Byte 等): 引用 cast
                # (vin04/vin21 s30gad(uc_msg[1]); C++ 中 char& 不能绑 unsigned char&)
                out.append('((%s &)(%s))' % (tval0, a))
                continue
            if re.fullmatch(r'\w+', a) and a in _load_sap_members()[2] \
                    and ('tsp00_SmallSet' in tval0 or 'tsp00_Set' in tval0):
                tn = '_refp%d' % len(tmps)  # 集合形参收枚举值 → 1 元素集合
                tmps.append('%s %s; %s.clear(); %s.addElement(%s);'
                            % (tval0, tn, tval0, tval0, a))
                out.append(tn)
                continue
            mstr0 = self._macro_str(a) if re.fullmatch(r'\w+', a) else None
            a_m = mstr0 if mstr0 is not None else a
            tval = t.replace('&', '').strip()
            m_sm = re.fullmatch(r'(.+?)\s*-\s*(\[[^\[\]]*\])\s*', a)
            if m_sm and '&' in t and _is_set_type(tval0):
                # 集合差实参 S - [lits] (vkb720 fileHandling_gg00 - [hsCollisionTest]):
                # Set 无 operator-, '()' in a 兜底分支会带着未翻译的 `- [x]` 包装
                # → 临时集 delSet (与下方 + 分支同构); 必须先于 '()' 兜底
                tn = '_refp%d' % len(tmps)
                X3, L3 = m_sm.group(1).strip(), m_sm.group(2)
                dels3 = ''.join('.delElement(%s)' % e.strip()
                                for e in L3[1:-1].split(',') if e.strip())
                tmps.append('%s %s; %s = (%s); %s%s;' % (tval0, tn, tn, X3, tn, dels3))
                out.append(tn)
                continue
            if '&' in t and (a_m.startswith('&') or a_m.startswith('"')
                             or a_m.startswith('(')
                             or '()' in a_m
                             or re.fullmatch(r'[\d\dxXa-fA-F\$]+', a)):
                tn = '_refp%d' % len(tmps)
                tval = t.replace('&', '').strip()
                if a_m.startswith('"') and (tval in _STR_TYPES
                        or re.match(r'tsp\d*_[Cc]\d+$|OldPascalString', tval)):
                    tmps.append('%s %s; %s.rawAssign(%s);' % (tval, tn, tn, a_m))
                elif a_m.startswith('('):
                    tmps.append('%s %s = %s;' % (tval, tn, a_m))
                else:
                    a2 = a_m[1:].strip() if a_m.startswith('&') else a
                    tmps.append('%s %s = *(%s *)&(%s);' % (tval, tn, tval, a2))
                out.append(tn)
                continue
            tval = t.replace('&', '').strip()
            if '&' in t and re.fullmatch(r'\w+', a) and a in self.enum_val_params \
                    and not tval.endswith(('_Param', '_Enum')):
                # 值传的枚举形参 (C++ 里是 X_Param) 再转传给 VAR 枚举形参 (X& = signed char&):
                # 无隐式转换 → 值临时量 (vak93). 调用方本来就是值参, 写回丢失无妨
                tn = '_refp%d' % len(tmps)  # tsp00_Enum 无转换构造: becomes 惯例
                tmps.append('%s %s; %s.becomes(%s);' % (tval, tn, tn, a))
                out.append(tn)
                continue
            tval = t.replace('&', '').strip()
            m_sm = re.fullmatch(r'(.+?)\s*-\s*(\[[^\[\]]*\])\s*', a)
            if m_sm and '&' in t and _is_set_type(tval0):
                # 集合差实参 S - [lits] (vkb720 fileHandling_gg00 - [hsCollisionTest]):
                # Set 无 operator-, '()' in a 兜底分支会带着未翻译的 `- [x]` 包装
                # → 临时集 delSet (与下方 + 分支同构)
                tn = '_refp%d' % len(tmps)
                X3, L3 = m_sm.group(1).strip(), m_sm.group(2)
                dels3 = ''.join('.delElement(%s)' % e.strip()
                                for e in L3[1:-1].split(',') if e.strip())
                tmps.append('%s %s; %s = (%s); %s%s;' % (tval0, tn, tn, X3, tn, dels3))
                out.append(tn)
                continue
            m_su = re.fullmatch(r'(.+?)\s*\+\s*(\[[^\[\]]*\])\s*', a) \
                or re.fullmatch(r'\s*(\[[^\[\]]*\])\s*\+\s*(.+)', a)
            if m_su and '&' in t and _is_set_type(tval0):
                # 集合并集实参 scan + [lit] (vxt07): Set 无 operator+,
                # 临时集 addSet(集合侧) + 字面量 addElement
                X2, L2 = (m_su.group(1).strip(), m_su.group(2)) \
                    if not m_su.group(1).lstrip().startswith('[') \
                    else (m_su.group(2).strip(), m_su.group(1))
                tn = '_refp%d' % len(tmps)
                fill2 = self._set_lit_stmt(tn, L2, clear=True)
                tmps.append('%s %s; %s = (%s); %s;' % (tval0, tn, tn, X2, fill2))
                out.append(tn)
                continue
            if '&' in t and re.fullmatch(r'[\w\.\(\)\-\s>\[\]]+', a_m):
                rt = self._chain_tail_type(a_m)
                # 左值 (裸名/链) 且类型与引用形参不同: Pascal 不严格的按位复用
                # (tak_parsid 传给 tsp00_C12&, tgg00_Rec 传给 tgg00_Lkey&) → 引用 cast
                # 指针也适用: Pascal 指针类型互通 (void* 字段传给 char*& VAR 形参, vak507)
                if rt and (not _is_ptr(rt) or _is_ptr(tval)) \
                        and _resolve_t(rt) != _resolve_t(tval):
                    out.append('(%s &)(%s)' % (tval, a_m))
                    continue
            out.append(a)
        return ', '.join(out), tmps

    def call_args(self, i, stops=()):
        """i at '('. Returns (args_c_text, next_pos past ')', arg_vals).
        实参列表局部化: 嵌套调用 (ord(...) 等) 不再清空外层实参."""
        self.pos = i + 1
        parts = []
        arg_vals = []
        self._last_arg_tys = []
        while True:
            k, v = self.tk()
            if k == 'eof':
                break
            if v == ')':
                self.pos += 1
                break
            if v == ';':
                self.pos += 1
                continue  # OpenMaxDB: 分号不该出现在实参里, 跳过防死循环
            if v == ',':
                parts.append(',')
                self.pos += 1
                continue
            e = self.expr(stops={',', ')'} | set(stops))
            parts.append(e)
            arg_vals.append(e)
            self._last_arg_tys.append(self.last_type)
        return ' '.join(p for p in parts if p), self.pos, arg_vals, self._last_arg_tys

    def _macro_str(self, name, depth=0):
        """宏名的字符串值 (沿宏链解析). None=非字符串宏."""
        if depth > 5 or not re.fullmatch(r'\w+', name or ''):
            return None
        mem = _load_sap_members()
        if name in mem[3]:
            return mem[3][name]
        if name in mem[6]:
            v = mem[6][name]
            if v.startswith('"'):  # 模块 CONST 字符串: 存的是裸值而非 #define 行
                return v
            m2 = re.search(r'#define\s+\w+\s+(\w+)\s*$', v)
            if m2:
                return self._macro_str(m2.group(1), depth + 1)
            m3 = re.search(r'#define\s+\w+\s+("[^"]*")\s*$', v)
            if m3:
                return m3.group(1)  # #define X "str" (cgg_special_file_version)
            if re.fullmatch(r'\w+', v.strip()):
                # 模块 CONST 的值是裸宏名 (c_pfkey_none = bsp_c8, vta14): 继续沿链
                return self._macro_str(v.strip(), depth + 1)
        return None

    def _is_set_chain(self, s):
        """链文本是集合类型的操作数 (排除括号/空 token)。"""
        if s in ('(', ')', ''):
            return False
        return _is_set_type(self._chain_tail_type(s) or '')

    def _set_split(self, s):
        """顶层 ± 切分 ([]/() 深度外). 返回 (操作数列表, 操作符列表)."""
        segs, ops = [], []
        depth_b = depth_p = 0
        start = 0
        for i, c in enumerate(s):
            if c == '[':
                depth_b += 1
            elif c == ']':
                depth_b -= 1
            elif c == '(':
                depth_p += 1
            elif c == ')':
                depth_p -= 1
            elif depth_b == 0 and depth_p == 0 and c in '+-' \
                    and not (c == '-' and i + 1 < len(s) and s[i + 1] == '>') \
                    and s[start:i].strip():
                segs.append(s[start:i].strip())
                ops.append(c)
                start = i + 1
        segs.append(s[start:].strip())
        # 开头的括号组: 左结合下 (A ± B) op C ≡ A ± B op C, 展开后统一处理
        # (vak54: ( fileHandling_gg00 + [ x ] ) - [ y ])。非开头的括号组不动:
        # A - (B - C) 展开会改变语义
        if segs and segs[0].startswith('(') and _balanced_outer(segs[0]) \
                and ops and any(re.fullmatch(r'\[\s*.*\s*\]', x) for x in segs):
            inner_segs, inner_ops = P._set_split(None, segs[0][1:-1].strip())
            if inner_ops:
                segs = inner_segs + segs[1:]
                ops = inner_ops + ops
        return segs, ops

    def _set_range_add(self, lhs, e):
        """区间元素 'a'...'i' / (char) (66)..(char) (73) → int 循环 addElement."""
        parts = e.split('...', 1) if '...' in e else e.split('..', 1)
        if len(parts) != 2:
            return lhs + '.addElement(' + e + ')'
        n = '_sr%d' % self._sr_n
        self._sr_n += 1
        lo, hi = (p.strip() for p in parts)
        return ('{ int %s = (int)(%s); for (; %s <= (int)(%s); %s++) '
                '%s.addElement((teo00_Byte)%s); }'
                % (n, lo, n, hi, n, lhs, n))

    def _set_lit_stmt(self, lhs, lit, clear, meth=None):
        """[lits] → add/delElement 语句序列; 区间元素展开为循环."""
        elems = [e.strip() for e in lit.strip()[1:-1].split(',') if e.strip()]
        out = [lhs + '.clear()'] if clear else []
        for e in elems:
            m1 = re.fullmatch(r'"(.)"', e)
            if m1:
                e = "'%s'" % m1.group(1)  # 字符集合: 单字符串 → char 字面量
            if '..' in e:
                out.append(self._set_range_add(lhs, e))
            else:
                out.append(lhs + (meth or '.addElement') + '(' + e + ')')
        return '; '.join(out)

    def _set_assign(self, lhs, segs, ops):
        """x := [lits] / [lits] ± y / y ± [lits] / y1 ± y2 (± y3...) → C."""
        stmts = []
        first = segs[0]
        if re.fullmatch(r'\[\s*.*\s*\]', first):
            stmts.append(self._set_lit_stmt(lhs, first, clear=True))
        elif re.sub(r'\s+', '', first) != re.sub(r'\s+', '', lhs):
            stmts.append('%s = %s;' % (lhs, first))
        for op, seg in zip(ops, segs[1:]):
            if re.fullmatch(r'\[\s*.*\s*\]', seg):
                stmts.append(self._set_lit_stmt(
                    lhs, seg, clear=False,
                    meth='.addElement' if op == '+' else '.delElement'))
            else:
                stmts.append('%s.%s(%s)'
                             % (lhs, 'addSet' if op == '+' else 'delSet', seg))
        return '; '.join(stmts)

    def assign_text(self, lhs, rhs, lhs_type='', lhs_ptr=False, lhs_ptrtype=''):
        """赋值: 字符数组/记录 → memcpy; 指针类型裸名 LHS → 显式 cast; 标量 → =."""
        rhs_b = rhs.strip()
        # 同基数组行拷贝 (P36b): X[i] = X[j] → memcpy (Pascal 数组行赋值;
        # 行类型在链上衰减成标量, 通用数组分支看不到 — 用文本模式兜底)
        # 整串匹配 (收紧): RHS 恰为 X[j], 防止吃掉集合差 X[i] = X[j] - [lit]
        m_row = re.fullmatch(r'([A-Za-z_]\w*)\s*\[([^]]*)\]\s*=\s*([A-Za-z_]\w*)\s*\[([^]]*)\]',
                             lhs.strip() + ' = ' + rhs_b)
        if m_row and m_row.group(1) == m_row.group(3):
            # & 对数组行 (退化) 与 struct 行 (取址) 都正确 (P36b 修正)
            return 'memcpy(&%s, &%s, sizeof(%s))' % (lhs, rhs, lhs)
        # 集合运算: 统一处理 [lits] / 字面量±变量 / 多操作数 / 区间元素
        # type_of 对链只给宿主记录类型; 数组元素的集合要逐段求 (vak06 priv_col[i])
        ltype0 = lhs_type or ''
        if not _is_set_type(ltype0):
            ltype0 = self._chain_tail_type(lhs) or self.type_of(lhs) or ''
        is_set = _is_set_type(ltype0)
        # 右侧整体带括号: (A + [x]) → A + [x] (vak54 fileHandling_gg00 族)
        while rhs_b.startswith('(') and _balanced_outer(rhs_b):
            rhs_b = rhs_b[1:-1].strip()
        # 布尔 := 集合关系 (vak681): x := A >= B → B.subsetOf(A); tsp00_Set 无关系运算符
        mr = re.match(r'^(.+?)\s(>=|<=|>|<)\s(.+)$', rhs_b)
        if mr and _is_set_type(self._chain_tail_type(mr.group(1)) or '') \
                and _is_set_type(self._chain_tail_type(mr.group(3)) or ''):
            A2, op2, B2 = mr.groups()
            if op2 == '>=':
                new = '(%s).subsetOf(%s)' % (B2, A2)
            elif op2 == '<=':
                new = '(%s).subsetOf(%s)' % (A2, B2)
            elif op2 == '>':
                new = '((%s).subsetOf(%s) && !(%s).equal(%s))' % (B2, A2, A2, B2)
            else:
                new = '((%s).subsetOf(%s) && !(%s).equal(%s))' % (A2, B2, A2, B2)
            return '%s = %s' % (lhs, new)
        segs, ops = self._set_split(rhs_b)
        any_lit = bool(segs) and any(
            re.fullmatch(r'\[\s*.*\s*\]', s) for s in segs)
        if segs and (ops or re.fullmatch(r'\[\s*.*\s*\]', rhs_b)) \
                and (is_set or any_lit) \
                and not (ops and re.search(r'(!=|==|<=|>=)\s*$', segs[0])):
            # 首段以比较结尾: bool := A <> B + [x] 是 A <> (B + [x]), 不是 (A <> B) + [x] (vak74)
            return self._set_assign(lhs, segs, ops)
        m_va = re.fullmatch(r'\(\(char \*\)(.+?)\) \[([^\]]+)\]', lhs.strip()) \
            or re.fullmatch(r'\(?\*?(\w+)\)? \[([^\]]+)\]', lhs.strip())
        if m_va and rhs_b.startswith('&'):
            # shortcut: 无类型指针 p[i] := @x 的元素类型由赋值推断为指针 (SAP Pascal 不声明),
            # 其它上下文里的 p[i] 仍按字节; 遇到非指针赋值再升级 (vkb78 operand_addr[2])
            _tt = _load_sap_members()[8].get(_norm_type(self._chain_tail_type(m_va.group(1)) or '')) or ''
            if 'tsp00_Void' in _tt or re.search(r'\bvoid\b', _tt):
                return '((void **)%s)[%s] = (void *)(%s)' % (m_va.group(1), m_va.group(2), rhs_b)
        # @x 赋给指针变量/字段/元素: Pascal 指针类型互通, C++ 要显式 cast (vak91/vkb78)
        lt_ptr = self._chain_tail_type(lhs) or ''
        if rhs_b.startswith('&') and _is_ptr(lt_ptr):
            return f'{lhs} = ({lt_ptr})({rhs_b})'
        # 单字符字面量 (含 #define 宏) 赋给串类: x[0] = '\\x00' (vak660 csp_defined_byte)
        CL = r"'(?:\\(?:x[0-9A-Fa-f]+|[0-7]{1,3}|.)|[^'\\])'"
        ch = bool(re.fullmatch(r'\w+', rhs_b)
                  and re.search(CL + r'\s*$', _load_sap_members()[6].get(rhs_b, ''))) \
            or bool(re.fullmatch(CL, rhs_b))
        # 集合交集赋值 x := A * [e1, e2] (vak262 blinkexist * [del_trigger, ...]):
        # A ∩ 字面量 = A 中落在字面量里的那些元素, Set/SmallSet 都只需 includes/addElement
        m_int = re.fullmatch(r'(.*)\*\s*(\[[^\]]*\])', rhs_b) \
            or re.fullmatch(r'(\[[^\]]*\])\s*\*(.*)', rhs_b)
        if m_int and _is_set_type(ltype0) and '..' not in rhs_b:
            X, lit = (m_int.group(1), m_int.group(2)) \
                if not m_int.group(1).lstrip().startswith('[') else (m_int.group(2), m_int.group(1))
            els = self._lit_elems(lit) or []
            if X.strip() and els:
                return '{ %s.clear(); %s }' % (
                    lhs, ' '.join('if ((%s).includes(%s)) %s.addElement(%s);' % (X, e, lhs, e)
                                  for e in els))
        # 不同 Set 实例化之间的赋值 (tak_columnset ← tgg00_ColumnSet: 同元素同上界, 字节数不同):
        # 无迭代接口, 按元素范围逐个复制 (vak262)
        rt_set = self._chain_tail_type(rhs_b) or ''
        pa = _set_params(ltype0) if _is_set_type(ltype0) and _is_set_type(rt_set) \
            and _norm_type(ltype0) != _norm_type(rt_set) else None
        if pa and not segs[1:]:
            e, mx = pa
            # rhs 里有未翻译区间字面量 ([vt_enter..vt_cmd_key] * S, vin57):
            # x ∈ 区间∩S ⟺ _si∈区间 ∧ S.includes(_si) — 合取直出免临时集
            rngs2 = re.findall(r'\[\s*[^\[\]]*\.\.[^\[\]]*\]', rhs_b)
            conds2, sub2 = [], rhs_b
            for L2 in rngs2:
                lo_hi2 = re.split(r'\s*\.{2,3}\s*', L2[1:-1].strip())
                if len(lo_hi2) == 2:
                    conds2.append('((_si) >= (int)(%s) && (_si) <= (int)(%s))'
                                  % (lo_hi2[0], lo_hi2[1]))
                sub2 = sub2.replace(L2, '', 1)
            sub2 = re.sub(r'\(\s*\*\s*', '(', sub2)
            sub2 = re.sub(r'\s*\*\s*\)', ')', sub2).strip()
            sub2 = re.sub(r'^[\s*+\-]+|[\s*+\-]+$', '', sub2)
            if sub2.startswith('(') and sub2.endswith(')'):
                sub2 = sub2[1:-1].strip()
            if conds2 and sub2 and sub2 != '*':
                return ('{ int _si; %s.clear(); for (_si = 0; _si <= %s; _si++) '
                        'if ((%s) && (%s).includes((%s)_si)) %s.addElement((%s)_si); }'
                        % (lhs, mx, ' && '.join(conds2), sub2, e, lhs, e))
            return ('{ int _si; %s.clear(); for (_si = 0; _si <= %s; _si++) '
                    'if ((%s).includes((%s)_si)) %s.addElement((%s)_si); }'
                    % (lhs, mx, rhs_b, e, lhs, e))
        # 链尾已带下标的串 (Pascal 按字符索引 number[1]) 本身就是 teo00_Byte&, 不加 [0]
        if ch and not lhs.rstrip().endswith(']') \
                and (self._chain_tail_type(lhs) or '') in _STR_TYPES:
            return f'{lhs}[0] = {rhs_b}'
        macro_val = self._macro_str(rhs_b) if re.fullmatch(r'\w+', rhs_b) else None
        # P53d: 字符宏 (#define x 'c' 单引号形) 赋给带下标串元素 → 1 字节 (vak05
        # a05unicode_blankvalue[1] := csp_unicode_def_byte 曾 memcpy(elem, '\0', 3)
        # = char 当地址 SIGSEGV)
        if lhs.rstrip().endswith(']') and re.fullmatch(r'\w+', rhs_b):
            dv = _CHAR_DEFINES.get(rhs_b) or ''
            if re.fullmatch(CL, dv.strip()):
                lt_pre = _strip_qual(lhs_type or '') or _strip_qual(self._chain_tail_type(lhs) or '')
                if lt_pre in _STR_TYPES or 'OldPascalString' in lt_pre \
                        or bool(re.search(r'OldPascalString|tsp00_C\d+\b', lt_pre)):
                    return f'{lhs} = {dv.strip()}'
        lt = _strip_qual(lhs_type) or _strip_qual(self._chain_tail_type(lhs) or '')
        lt_str = lt in _STR_TYPES or bool(re.search(r'OldPascalString|tsp00_C\d+\b', lt))
        lt_gg = lt.startswith('tgg90') or lt.startswith('tgg91')
        if macro_val is not None:
            lhx = lhs
            if lhx.startswith('*') and '(' not in lhx:
                lhx = '(%s)' % lhx  # 解引用 lhs → (* p).rawAssign (vkb38 同款)
            if lt_str and '[' not in lhx:
                return f'{lhx}.rawAssign({rhs_b})'
            if lt_gg:
                return f'{lhx}.becomes({rhs_b})'  # gg90/gg91 类: SAP becomes 惯例
            n = len(re.sub(r'\\x[0-9A-Fa-f]{2}|\\[0-7]{3}|\\.', 'X', macro_val[1:-1]))
            return f'memcpy({lhx}, {rhs_b}, {n})'
        lhx0 = lhs
        if lhx0.startswith('*') and '(' not in lhx0:
            lhx0 = '(%s)' % lhx0  # 解引用 lhs → (* p).rawAssign (vkb38)
        if re.fullmatch(r'(?:"(?:[^"\\]|\\x[0-9A-Fa-f]{2}|\\[0-7]{3}|\\.)+"\s*)+', rhs_b) \
                and '[' not in lhx0 and '.' not in lhx0 \
                and lt_str:
            # 串类 := 相邻字符串字面量 → rawAssign (SAP C++ 惯例, 支持多段拼接)
            return f'{lhx0}.rawAssign({rhs_b})'
        m_str = re.fullmatch(r'("(?:[^"\\]|\\x[0-9A-Fa-f]{2}|\\[0-7]{3}|\\.)+")', rhs.strip())
        if m_str:
            lhx = lhs
            if lhx.startswith('*') and '(' not in lhx:
                lhx = '(%s)' % lhx  # 解引用 lhs (* p) → (* p).rawAssign (vkb38)
            if lt_str and '[' not in lhx:
                return f'{lhx}.rawAssign({rhs})'
            if lt_gg:
                return f'{lhx}.becomes({rhs})'
            c1 = self._one_char(m_str.group(1))
            if c1 and (lt in _CHAR_TYPES or (self._chain_tail_type(lhs) or '') in _CHAR_TYPES
                       or lhs.rstrip().endswith(']')):
                # Pascal 单字符串赋给 char / 串元素: memcpy(c, " ", 1) 会把 char 当地址写 (vak01)
                return f'{lhs} = {c1}'
            n = len(re.sub(r'\\x[0-9A-Fa-f]{2}|\\[0-7]{3}|\\.', 'X', m_str.group(1)[1:-1]))
            return f'memcpy({lhs}, {rhs}, {n})'
        # 串类 := 裸名标识符 (宏或变量): OldPascalString 无 operator=(char*) — rawAssign
        # (vin09 default_date_mask: 宏定义在 cpp 内层, _macro_str 不可见, rawAssign 同样成立)
        # 排除: 指针形态类型 / 纯数字 / 解引用与括号 lhs (* p / (* p) — 基线的普通 = 经
        # SAP operator= 本可编译, 包 rawAssign 反而破坏 (vak061 p^ := name))
        if re.fullmatch(r'\w+', rhs_b) and lt_str and '[' not in lhs \
                and not lhs.startswith('*') and '(' not in lhs \
                and not re.fullmatch(r'[\dxXa-fA-F\$]+', rhs_b) \
                and not _is_ptr(self._chain_tail_type(rhs_b) or '') \
                and not (lt.endswith('Ptr') or lt.endswith('ptr') or '*' in lt):
            return f'{lhs}.rawAssign({rhs_b})'
        if re.fullmatch(r'\[\s*.*?\s*\]', rhs.strip()):
            elems = [e.strip() for e in rhs.strip()[1:-1].split(',') if e.strip()]
            return lhs + '.clear()' + ''.join(f'.addElement({e})' for e in elems)
        # 标量赋值: 直接 = (tsp00_Shortreal/Longreal 等被 type_size_of 误走字节拷贝,
        # memcpy(accessor(), ...) 的标量引用实参不能转 void* — vin35 map_real/map_c8)
        lt0 = _strip_qual(self._chain_tail_type(lhs) or lhs_type or '')
        if re.fullmatch(r'(tsp00_(Shortreal|Longreal|Int1|Int2|Int4|Byte)|integer|smallint|'
                        r'pasbool|boolean|char|real|double)\b', lt0 or '') \
                and '[' not in lhs:
            return f'{lhs} = {rhs}'
        # 局部枚举类型变量 := 枚举值/同名枚举 → 直接 = (P31d: vsp82 sign_type,
        # 落到 type_size_of 会发 memcpy(sign, minus_sign, 1) — enum 不能转 void*)
        if lt in getattr(self, '_enum_typedef_names', ()) and re.fullmatch(r'\w+', rhs_b):
            return f'{lhs} = {rhs}'
        # 本模块数组 typedef 变量整组拷贝 (P36b: vak16 _init_mantory = link_info.lmantory)
        # & 形式: typedef 指向 struct 数组时 lhs 不退化 (P37, 迭代 91)
        if lt in getattr(self, '_array_typedef_names', ()) and '[' not in lhs:
            return 'memcpy(&%s, &%s, sizeof(%s))' % (lhs, rhs, lhs)
        # P53: 串类带下标 LHS = 单字符元素. (char)(expr) 赋值必须 1 字节 (ak10ChunkLabel[3]
        # := chr(...) 曾落 type_size_of → memcpy(elem, (char)值, sizeof(串)) → char 当地址 SIGSEGV)
        if (lt_str or 'OldPascalString' in lt) and lhs.rstrip().endswith(']') \
                and re.match(r'^\(char\)\s*\(', rhs.strip()):
            inner = re.match(r'^\(char\)\s*\((.*)\)\s*$', rhs.strip()).group(1)
            return '{ char _c1t = (char)(%s); memcpy(&( %s ), &_c1t, 1); }' % (inner, lhs)
        tsz = self.type_size_of(lhs, lhs_type)
        if tsz:
            # P53e: 带下标串元素是 Byte& — 直接当 memcpy 实参会被 -fpermissive
            # 转成元素"值"当指针 (a05init SIGSEGV) — 两侧取址; 字面量 RHS 保持
            if lhs.rstrip().endswith(']') and (lt_str or 'OldPascalString' in lt):
                rhs2 = ('&(%s)' % rhs_b) if (rhs_b.rstrip().endswith(']')
                                             and not rhs_b.strip().startswith('"')) else rhs_b
                return 'memcpy(&(%s), %s, %s)' % (lhs, rhs2, tsz)
            return f'memcpy({lhs}, {rhs}, {tsz})'
        if re.fullmatch(r'\w+', rhs) and rhs in self.const_sizes:
            return f'memcpy({lhs}, {rhs}, {self.const_sizes[rhs]})'
        ltype = self.type_of(lhs)
        ptr_l = ''
        if lhs_ptrtype:
            ptr_l = _strip_qual(lhs_ptrtype)
            ptr_l = ptr_l[:-2].strip() if ptr_l.endswith(' &') else ptr_l
        if not ptr_l and ltype and (_is_ptr(ltype) or 'ptr' in ltype.lower()) \
                and re.fullmatch(r'\w+', lhs):
            # 指针类型赋值: 显式 cast (仅裸名 LHS, 变量自身类型)
            return f'{lhs} = ({ltype})({rhs})'
        rt_gg = (self._chain_tail_type(rhs) or '')
        if (lt_str or 'OldPascalString' in lt) and '.' in rhs and '[' not in rhs \
                and (rt_gg.startswith('tgg90') or rt_gg.startswith('tgg91')):
            # 串字段 := gg90/gg91 整数类对象: 按原始字节拷贝 (Pascal 里两者都是定长字节串)
            return '{ memcpy(&( %s ), &( %s ), sizeof( %s )); }' % (lhs, rhs, rhs)
        if (lt_str or 'OldPascalString' in lt) \
                and re.match(r'^\(char\)\s*\(', rhs.strip()) \
                and not re.match(r'^\(char\)\s*\([A-Za-z_]\w*\)', rhs.strip()):
            # 串类 := (char)(数值) chr 赋值: 单字节经临时写入 (vak35 p_id 族;
            # (char)(串变量) 形式排除——那是错误的原始转换)
            inner = re.match(r'^\(char\)\s*\((.*)\)\s*$', rhs.strip()).group(1)
            return '{ char _c1t = (char)(%s); memcpy(&( %s ), &_c1t, 1); }' % (inner, lhs)
        if not ptr_l:
            if lhs_ptr and lt and lt not in ('void', 'bool'):
                ptr_l = lt if ('*' in lt or lt.lower().endswith('ptr')) else lt + ' *'
            elif lt and re.search(r'\*', lt):
                ptr_l = lt
        if ptr_l and not re.fullmatch(r'\s*0\s*', rhs.strip()) \
                and ('()' in lhs or '.' in lhs or '->' in lhs
                     or re.fullmatch(r'\w+', lhs)):
            # 指针成员/链尾赋值: 显式 cast 到字段确切类型 (0/NULL 不加)
            return f'{lhs} = ({ptr_l})({rhs})'
        mem2 = _load_sap_members()
        et = lhs_type or ltype or ''
        if re.fullmatch(r'\w+', rhs) and rhs in mem2[2] and et \
                and et in mem2[8] \
                and 'tsp00_Enum' in str(mem2[8][et]):
            # 枚举包装赋值: region := rgnData_egg00 → region.becomes(...)
            return '%s.becomes(%s)' % (lhs, rhs)
        # 数组行/整组赋值 (Pascal 数组拷贝): C 数组不可 = → memcpy (P36b, 迭代 91;
        # vak16 a16keyextno[_i] = a16keyextno[_j], _init_mantory = link_info.lmantory)
        # & 形式: struct 行取址必须, 数组行退化等价 (P37c 修正)
        _lt_arr = lt if isinstance(lt, str) else ''
        if ('[' in _lt_arr or 'tsp00_Array' in _lt_arr
                or '[' in (self._chain_tail_type(lhs) or '')) \
                and '(' not in lhs.split('[')[0]:
            return 'memcpy(&%s, &%s, sizeof(%s))' % (lhs, rhs, lhs)
        return f'{lhs} = {rhs}'

    def type_of(self, lhs):
        base = lhs.split('.')[0].split('->')[0].split('[')[0].strip()
        for scope in reversed(self.var_types):
            if base in scope:
                return scope[base]
        return None
        """从 var_types 取 LHS 的类型 (裸名或链首)."""
        base = lhs.split('.')[0].split('->')[0].split('[')[0].strip()
        for scope in reversed(self.var_types):
            if base in scope:
                return scope[base]
        return None

    def type_size_of(self, lhs, lhs_type=''):
        """从 LHS 的类型名推导字节数 (SAP 命名: tsp00_C8→8, tsp_c2→2).
        优先用链尾类型 (字段自身的类型); 只认简单类型名——基变量若是内联
        union/struct, 整段类型文本里随便一个 _C1 都会被捡到 (vak11 stemptype)。"""
        ltype = self.type_of(lhs)
        if not (ltype and re.fullmatch(r'[\w:]+', ltype)):
            # 基变量是内联 union/struct 时 type_of 返回整段文本, 其中任意一个 _C1
            # 都会被当成尺寸 (vak11 stemptype)。只接受链尾类型本身就是 C<n> 串的情况,
            # 否则不给尺寸 (不扩大 memcpy 的适用面: 字符串 memcpy 不拷长度字节)
            lt2 = (lhs_type or '').replace('&', '').strip()
            ltype = lt2 if re.fullmatch(r'tsp00_[Cc]\d+', lt2) else ''
        if ltype:
            m = re.search(r'_C(\d+)\b', ltype) or re.search(r'_c(\d+)\b', ltype)
            if m:
                return m.group(1)
        m = re.search(r'_C(\d+)\b', lhs) or re.search(r'_c(\d+)\b', lhs)
        if m:
            return m.group(1)
        return None

def translate_module(text, name, type_sizes=None, kernel=False, extern_sigs=None, exported=None, extern_vars=None, proc_rets=None, sap_param_types=None):
    """mfspl .cod (CONST/PROCEDURE sections) → C++ text."""
    global _TYPE_INC_NEED
    _TYPE_INC_NEED = {}  # 按模块: 批处理 worker 是常驻进程, 不能带着上个模块的条目
    _ANON_ENUMS.clear()  # 同上: 匿名枚举值不能跨模块累积
    p = P(type_sizes)
    p._anon_enum_renames = {}  # 撞名局部枚举值 → 改名 (chain 引用侧同步)
    p.mod_name = name  # 自身 genhdr 头 (C-EXTRACT) 里的同名 typedef 需豁免 (_type_body)
    if extern_sigs:
        p.proc_sigs.update(extern_sigs)
    p.imported_names = set(extern_vars or ())
    p.proc_rets = dict(proc_rets or {})  # 过程返回类型 (call^.fld 的 accessor 判定, vkb71)
    p.sap_param_types = sap_param_types or {}  # 定义跟随 SAP 原型的形参 C 类型 (迭代 79)
    # 本模块声明的变量名: 模块变量 (全模块) 与 参数/局部 (仅当前函数) 分开记——
    # 别的过程里声明过同名参数, 不能让这个过程里的同名导入全局被当成本地变量
    p.own_mod = set()
    p.own_fn = set()
    p.enum_val_params = set()
    p.toks = tokenize(text)
    p._fold_ranges()
    p._prescan_consts()
    p._prescan_sigs()
    p.pos = 0
    consts, funcs, forwards = {}, [], []
    typedefs, gvars = [], []
    proc_consts_map = []  # (fname, {const: val}, locals_): 过程级 consts, 发射期分类
    emitted_gvars = set()  # VAR 段去重 (独立于 extern 导入预注册)
    module_var_types = {}  # 模块级 VAR: 独立于函数作用域
    for gname, gtype in (extern_vars or {}).items():
        # .use/全局 extern 变量: 注册为模块作用域 (proc 复制含之, 不被重置)
        if gname not in module_var_types:
            module_var_types[gname] = gtype
    while p.pos < len(p.toks):
        k, v = p.tk()
        if v == 'CONST':
            p.pos += 1
            while True:
                k, v = p.tk()
                if k == 'eof' or v in ('PROCEDURE', 'FUNCTION', 'TYPE', 'BEGIN', 'VAR'):
                    break
                if k == 'id':
                    cname = v; p.pos += 1
                    if p.accept('='):
                        val = p.expr(stops={';'})
                        val = val.replace('~', '\\000')
                        consts[cname] = val
                        p.consts[cname] = val
                        _LAST_CONSTS[cname] = val  # 本模块常量 (extern skip 判定用)
                        if _SAP_MEMBERS is not None:
                            if len(cname) > 2:
                                _SAP_MEMBERS[6][cname] = val  # 覆盖 prescan 的空占位: 参数改名/宏串可见 (P38c: 短名不入全局)
                        if val.startswith('"'):
                            p.const_sizes[cname] = len(val.replace('\\\\000', 'X'))
                    continue
                p.pos += 1
            continue
        if v == 'TYPE':
            p.mod_type(p, typedefs)
            continue
        if v == 'VAR':
            p.pos += 1
            while True:
                k, v = p.tk()
                if k == 'eof' or v in ('PROCEDURE', 'FUNCTION', 'TYPE', 'BEGIN', 'CONST'):
                    break
                if v == ';':
                    p.pos += 1
                    continue
                if k == 'id' and p.tk(1)[1] == ':':
                    vname = p._rename(v); p.pos += 2
                    typ = p.read_type(p)
                    if '{' in typ:
                        # 匿名记录 VAR: 字段注册为伪类 (vut12 utyp_map_c2 — 否则字段名
                        # 撞枚举值 (ut) 时点链走裸名分支, '.' 被吞)
                        _m = _load_sap_members()
                        _pairs = getattr(p, '_last_record_fields', []) or []
                        if _pairs:
                            _m[4].setdefault(vname, set()).update(f for f, _t in _pairs)
                            _m[7].setdefault(vname, {}).update(dict(_pairs))
                            _m[9].setdefault(vname, set()).update(f for f, _t in _pairs if _t)
                    if vname not in emitted_gvars:  # VAR 段去重 (独立于 extern 导入表: 本模块定义优先)
                        emitted_gvars.add(vname)
                        gvars.append(p._decl(typ, vname))
                        module_var_types[vname] = typ
                        p.own_mod.update((vname, v))
                    if v != vname and v not in module_var_types:
                        module_var_types[v] = typ  # 原名入作用域: 引用点经 _rename 归一
                    p.var_ptr[0][vname] = 'ptr' in typ.lower() and not typ.rstrip().endswith('}')
                    p.var_ptr[0][v] = p.var_ptr[0][vname]
                    continue
                p.pos += 1
            continue
        if v in ('PROCEDURE', 'FUNCTION'):
            p.pos += 1
            fname = p.tk()[1]; p.pos += 1
            ret_type = 'void'
            params, locals_, sig_types = [], [], []
            p.var_types = [dict(module_var_types)]  # 新作用域, 含模块级变量
            p.own_fn = set()
            p.enum_val_params = set()
            p.var_ptr = [{k: _is_ptr(t) and not t.rstrip().endswith('}')
                         for k, t in module_var_types.items()}]
            func_scope = set()  # 函数级已注册名 (参数/局部去重, 不含模块级)
            if p.accept('('):
                cur_names, cur_var = [], False
                while True:
                    k, v = p.tk()
                    if k == 'eof' or v == ')':
                        break
                    if v == 'VAR':
                        cur_var = True; p.pos += 1; continue
                    if v == ';':
                        p.pos += 1; continue
                    if v == 'PROCEDURE' and p.tk(1)[0] == 'id' \
                            and p.tk(2)[1] == '(':
                        # 过程类型形式参数 (vpc14b: PROCEDURE next_symbol (VAR p1: ...)):
                        # 形参名 = 内层过程名, 定义发函数指针 (体里 fp(args) 直接可调)
                        fpname = p.tk(1)[1]
                        ftyp = p.read_type(p)
                        fpname_r = p._rename(fpname)
                        params.append(ftyp.replace('__FPNAME__', fpname_r))
                        func_scope.add(fpname_r)
                        p.var_types[0][fpname_r] = 'void *'
                        p.own_fn.update((fpname_r, fpname))
                        p.var_ptr[0][fpname_r] = False
                        if fpname_r != fpname:
                            p.var_types[0][fpname] = 'void *'
                            p.var_ptr[0][fpname] = False
                        sig_types.append('void *')
                        cur_names, cur_var = [], False
                        continue
                    if k == 'id':
                        nxt = p.tk(1)[1]
                        if nxt == ':':
                            cur_names.append(v); p.pos += 2
                            typ = p.read_type(p)
                            for cn in cur_names:
                                cn_r = p._rename(cn)
                                typ2 = (p.sap_param_types.get(fname, {}) or {}).get(cn) or typ
                                if typ2 is not typ:
                                    typ2 = re.sub(r'&', '', typ2).strip()  # & 不入类型登记 (set/串判定)
                                ptyp0 = _c_param_type(typ2, cur_var)
                                ptyp = ptyp0
                                if ptyp.endswith(' &'):
                                    ptyp = ptyp[:-2]  # 引用标记由下方统一加 &
                                if ptyp == 'void *':
                                    params.append('void *%s' % cn_r)
                                elif cur_var:
                                    decl = p._decl(ptyp, cn_r)
                                    params.append(f'{ptyp} &{decl.split(" ", 1)[-1]}')
                                else:
                                    params.append(p._decl(ptyp0, cn_r))
                                func_scope.add(cn_r)
                                p.var_types[0][cn_r] = typ2
                                p.own_fn.update((cn_r, cn))
                                if ptyp0.endswith('_Param'):
                                    p.enum_val_params.add(cn_r)
                                p.var_ptr[0][cn_r] = ptyp == 'void *' or \
                                    (_is_ptr(typ) and not typ.rstrip().endswith('}'))
                                if cn_r != cn:
                                    p.var_types[0][cn] = typ
                                    p.var_ptr[0][cn] = p.var_ptr[0][cn_r]
                                if ptyp == 'void *':
                                    sig_types.append('void *')
                                else:
                                    # 值传串/数组参数 ptocProto 也是引用 (arrayRefType)
                                    sig_types.append(ptyp0 if ptyp0.endswith(' &')
                                                     else ptyp + (' &' if cur_var else ''))
                            cur_names, cur_var = [], False
                        elif nxt == ',':
                            cur_names.append(v); p.pos += 2
                        else:
                            p.pos += 1
                        continue
                    p.pos += 1
                p.accept(')')
            if p.accept(':'):
                ret_type = _canonical_type(p.tk()[1]); p.pos += 1  # FUNCTION 返回类型 (vsp10a sp10a24 : int4)
            p.proc_sigs[fname] = sig_types
            while p.accept(';'):
                pass
            is_forward = False
            save_pos = p.pos
            proc_consts = {}
            # P38 (迭代 91): 声明段循环 — CONST/TYPE/LABEL 任意序、VAR 前后皆可
            # (vkb78 kb78nu_to_char_number: params→LABEL→CONST→VAR→BEGIN;
            #  kb78uni_trans: params→VAR→CONST→LABEL→BEGIN)
            def _p38_const():
                p.pos += 1
                while True:
                    k, v = p.tk()
                    if k == 'eof' or v in ('BEGIN', 'PROCEDURE', 'FUNCTION',
                                           'TYPE', 'VAR', 'CONST'):
                        break
                    if v == ';':
                        p.pos += 1
                        continue
                    if k == 'id':
                        cname = v; p.pos += 1
                        if p.accept('='):
                            val = p.expr(stops={';'})
                            val = val.replace('~', '\\000')
                            proc_consts[cname] = val
                            if val.startswith('"'):
                                p.const_sizes[cname] = len(val.replace('\\000', 'X'))
                        continue
                    p.pos += 1
            def _p38_label():
                p.pos += 1
                while p.tk()[0] != 'eof' and p.tk()[1] not in (
                        'BEGIN', 'PROCEDURE', 'FUNCTION', 'TYPE', 'VAR',
                        'CONST', 'LABEL'):
                    p.pos += 1
            while True:
                if p.tk()[1] == 'CONST':
                    _p38_const()
                    continue
                if p.tk()[1] == 'TYPE':
                    # 过程级 TYPE 段 (ak13modify_default 的局部枚举 tcheck): 复用模块级
                    # mod_type (它自跳 TYPE; 枚举值入 consts/typedef 登记) — 缺此分支
                    # VAR/BEGIN 均不匹配, 整个过程被当 forward 静默丢体 (P31, 迭代 91)
                    p.mod_type(p, typedefs)
                    continue
                if p.tk()[1] == 'LABEL':
                    _p38_label()
                    continue
                break
            if p.accept('VAR'):
                cur_names = []
                while True:
                    k, v = p.tk()
                    if k == 'eof' or v in ('BEGIN', 'CONST', 'PROCEDURE', 'FUNCTION'):
                        break
                    if v == ';':
                        p.pos += 1; continue
                    if k == 'id':
                        nxt = p.tk(1)[1]
                        if nxt == ':':
                            cur_names.append(v); p.pos += 2
                            typ = p.read_type(p)
                            if '{' in typ:
                                # 匿名记录局部 VAR: 字段注册为伪类 (vut12 utyp_map_c2 —
                                # 字段名撞枚举值 (ut) 时点链走裸名分支, '.' 被吞)
                                # 双键: 变量名 + 类型文本 (链处理 cur_class 用类型文本)
                                _m = _load_sap_members()
                                _pairs = getattr(p, '_last_record_fields', []) or []
                                _keys = {_norm_type(typ)} | {p._rename(cn) for cn in cur_names}
                                # 数组-of-记录: 链处理经 _elem_class 取元素类型 (__DIMS__ 剥离后的文本)
                                for _t2 in list(_keys):
                                    if '__DIMS__' in _t2:
                                        _keys.add(_t2.split('__DIMS__')[0].strip())
                                for _k in _keys:
                                    if _pairs:
                                        _m[4].setdefault(_k, set()).update(f for f, _t in _pairs)
                                        _m[7].setdefault(_k, {}).update(dict(_pairs))
                                        _m[9].setdefault(_k, set()).update(f for f, _t in _pairs if _t)
                            for cn in cur_names:
                                cn_r = p._rename(cn)
                                if cn_r in func_scope:
                                    continue  # mfspl VAR 段重复声明: 跳过这一个
                                func_scope.add(cn_r)
                                locals_.append(p._decl(typ, cn_r))
                                p.var_types[0][cn_r] = typ
                                p.own_fn.update((cn_r, cn))
                                p.var_ptr[0][cn_r] = _is_ptr(typ) and not typ.rstrip().endswith('}')
                                if cn_r != cn:
                                    p.var_types[0][cn] = typ
                                    p.var_ptr[0][cn] = p.var_ptr[0][cn_r]
                            cur_names = []
                        elif nxt == ',':
                            cur_names.append(v); p.pos += 2
                        else:
                            p.pos += 1
                        continue
                    p.pos += 1
            # P38: VAR 之后仍可有 CONST/LABEL/TYPE 段 (kb78uni_trans)
            while True:
                if p.tk()[1] == 'CONST':
                    _p38_const()
                    continue
                if p.tk()[1] == 'TYPE':
                    p.mod_type(p, typedefs)
                    continue
                if p.tk()[1] == 'LABEL':
                    _p38_label()
                    continue
                break
            params_s = ', '.join(params) if params else 'void'
            if not p.accept('BEGIN'):
                is_forward = True  # 无体声明 (.def 前向声明)
                p.pos = save_pos  # .def 头后接 .cod 模块段 → 回退, 模块循环重新接管 CONST/VAR
            else:
                # 过程级 consts 延迟到发射期分类 (见 C 发射段): 唯一值 → 模块级;
                # 同名多值 (嵌套过程各自 CONST) → 过程内 const 局部, 不互相覆盖
                proc_consts_map.append((fname, dict(proc_consts), locals_))
                for cn2, cv2 in proc_consts.items():
                    if _SAP_MEMBERS is not None:
                        if len(cn2) > 2:
                            _SAP_MEMBERS[6][cn2] = cv2  # 名字可见 (值以发射期为准)
                            # P38c: 短名 (<=2 字符) 不入全局宏表 — 单字母过程常量 't'
                            # 会毒化后续所有模块的 _rename (vkb71 t→t_p 16 符号回归)
            if is_forward:
                forwards.append((fname, params_s, ret_type))
                p.out = []
                p.indent = 0
                continue
            p.out = []
            p.indent = 1
            result_var = None
            if ret_type != 'void':
                result_var = fname + '_result'
                locals_.insert(0, f'{ret_type} {result_var}')
                p.var_types[0][fname] = ret_type
                p.var_ptr[0][fname] = False
            p.func_result = (fname, result_var, ret_type) if result_var else None
            p.block({'END', 'PROCEDURE', 'FUNCTION'})
            body = '\n'.join(p.out)
            body = re.sub(r'&\s*\*\s*', '', body)  # P38b: ADR(p^) → p (&*p ≡ p, void* 的 &* 非法)
            # P37c: 访问器 () 补齐 — **仅 vak664**: 其 ptoc00 头 (genhdr/vak664.h)
            # 用访问器方法形态; 通用化会破坏 plain-field 头的模块 (91g 79 模块回归教训)
            if name == 'vak664':
                body = re.sub(r'\bsbase\s*\.', 'sbase().', body)
                body = re.sub(r'(->\s*)sbase\s*([,)])', r'\1sbase()\2', body)
                for _acc in ('syskey', 'priv_all_set', 'priv_sel_set'):
                    body = re.sub(r'\b%s\s*\.' % _acc, _acc + '().', body)
                    body = re.sub(r'(->\s*)%s\s*([,);])' % _acc, r'\1%s()\2' % _acc, body)
                    body = re.sub(r'(\.\s*)%s\s*\)(?!\))' % _acc, r'\1%s())' % _acc, body)
                    body = re.sub(r'(\.\s*)%s\s*=' % _acc, r'\1%s() =' % _acc, body)
                body = body.replace('(tgg00_Surrogate *)(', '(')
            p.accept('END')
            p.func_result = None
            if result_var:
                body += f'\n  return {result_var};'
            funcs.append((fname, params_s, locals_, body, ret_type, result_var))
            # 重置作用域
            p.var_types = [{}]
            p.var_ptr = [{}]
            p.with_stack = []
            p.func_result = None
            continue
        p.pos += 1
    # ---- C 发射 ----
    out = [f'/* OpenMaxDB: generated from VDN module {name} (route C translator) */',
           '#include <string.h>', '#include <math.h>', '#include <stdbool.h>', '#include "gsp00.h"']
    import glob
    for h in glob.glob('/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/*/%s.h' % name):
        out.append('#include "%s.h"' % name)
        break
    # 过程级 consts 分类: 同名唯一值 → 模块级 #define (内层过程可引用外层常量);
    # 同名多值 (各嵌套过程各自 CONST) → 过程内 const 局部, 避免互相覆盖
    _pc_vals = {}
    for _fn, _pcs, _ls in proc_consts_map:
        for _cn, _cv in _pcs.items():
            _pc_vals.setdefault(_cn, set()).add(_cv.strip())
    for _fn, _pcs, _ls in proc_consts_map:
        for _cn, _cv in _pcs.items():
            _cvs = _cv.strip()
            if len(_pc_vals[_cn]) == 1:
                consts.setdefault(_cn, _cv)
                p.consts[_cn] = _cv
                _LAST_CONSTS[_cn] = _cv
            elif re.fullmatch(r'-?\s*\$?[0-9A-Fa-f]+|true|false|".*"|'
                              r'\(?-?\s*\$?[0-9A-Fa-f]+\s*[+*/-]\s*\$?[0-9A-Fa-f]+\)?', _cvs):
                _cty = 'const char * const' if _cvs.startswith('"') else 'const int'
                # 先于其它局部: VAR 段数组界可引用本过程 CONST (vak10 stack, 迭代 71)
                _ls.insert(0, '%s %s = %s' % (_cty, _cn, _cvs))
            else:
                consts.setdefault(_cn, _cv)  # 多值非字面量: 退回模块级 (旧惯例)
    for cn, cv in consts.items():
        out.append(f'#define {cn} {cv}' if not cv.startswith('"') else f'#define {cn} {cv}')
    out += typedefs
    if _ANON_ENUMS:
        # 发射: 引用侧改名已在解析期登记 (_anon_enum_renames); 改名后仍撞则跳过
        mem0 = _load_sap_members()
        vals = []
        for ev in _ANON_ENUMS:
            ren = p._anon_enum_renames.get(ev, ev)
            if ren in vals or ren in mem0[2] or ren in consts or ren in p.consts:
                continue
            vals.append(ren)
        if vals:
            out.append('enum { %s };' % ', '.join(vals))
    for g in gvars:
        out.append(g + ';')
    global _LAST_FOREIGN_REFS
    _LAST_FOREIGN_REFS = set(p.foreign_refs)
    _LAST_GVARS.clear()
    _LAST_GVARS.update(g.rsplit(None, 1)[-1].strip('[]') for g in gvars if g.split())
    exported = exported or set()
    seen_names = set()
    for fname, params_s, locals_, body, ret_type, result_var in funcs:
        # 导出过程: C 链接 (kernel 的 SAP C 原型用未重整名)
        kw = 'extern "C" ' if fname in exported else 'static '
        out.append(f'{kw}{ret_type} {fname}({params_s});')
        seen_names.add(fname)
    for fname, params_s, ret_type in forwards:
        if fname not in seen_names:
            kw = 'extern "C" ' if fname in exported else 'static '
            out.append(f'{kw}{ret_type} {fname}({params_s});')
            seen_names.add(fname)
    for fname, params_s, locals_, body, ret_type, result_var in funcs:
        kw = 'extern "C" ' if fname in exported else 'static '
        out.append(f'{kw}{ret_type} {fname}({params_s}) {{')
        for l in locals_:
            out.append('  ' + l + ';')
        out.append(body)
        out.append('}')
    return '\n'.join(out)
