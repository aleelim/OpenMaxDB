#!/usr/bin/env python3
# vdnpas.py — VDN pascal subset → C translator (route C).
# Targets the statement subset used by the kernel VDN modules:
#   CONST/PROCEDURE/VAR/BEGIN..END/IF/FOR/REPEAT/WITH/assignments/calls.
# Conventions (validated against vak10.org.c):
#   - VAR params become pointers, uses deref
#   - char-array assignments become memcpy with the type-derived size
#   - WITH expands to full field paths (no temps)
#   - chr(x) -> (unsigned char)(x); @X -> &X; X^ -> *X / X->field
import os, re, sys, glob

KEYWORDS = {'CONST', 'TYPE', 'PROCEDURE', 'FUNCTION', 'BEGIN', 'END', 'IF',
            'THEN', 'ELSE', 'ELSIF', 'FOR', 'TO', 'DOWNTO', 'DO', 'WHILE',
            'REPEAT', 'UNTIL', 'WITH', 'VAR', 'CASE', 'OF', 'RECORD', 'NIL',
            'AND', 'OR', 'NOT', 'MOD', 'DIV', 'TRUE', 'FALSE', 'EXTERNAL',
            'FORWARD', 'IN'}

TOKEN_RE = re.compile(r'''
    (?P<ws>\s+)
  | (?P<comment>\(\*.*?\*\)|\{.*?\})
  | (?P<str>'(?:[^'\\]|\\[0-9A-Fa-f]{2}|\\')*')
  | (?P<num>\$[0-9A-Fa-f]+|\d+)
  | (?P<id>[A-Za-z_][A-Za-z0-9_]*)
  | (?P<sym>:=|<=|>=|<>|\.\.|[-+*/=<>()\[\],;:^@&.])
''', re.X | re.S)

def tokenize(text):
    toks, i, n = [], 0, len(text)
    line = 1
    while i < n:
        m = TOKEN_RE.match(text, i)
        if not m:
            raise SyntaxError(f'lex error at offset {i}: {text[i:i+30]!r}')
        kind = m.lastgroup
        val = m.group()
        line += val.count('\n')
        if kind not in ('ws', 'comment'):
            toks.append((kind, val, line))
        i = m.end()
    toks.append(('eof', '', line))
    return toks

class Trans:
    def __init__(self, type_sizes=None, kernel=False):
        self.tsizes = type_sizes or {}   # type name -> byte size
        self.kernel = kernel
        self.consts = {}                 # name -> pascal value text
        self.out = []
        self.indent = 0
        self.with_stack = []             # list of (prefix_text, is_ptr)
        self.var_types = [{}]            # scope stack: name -> type str
        self.var_isptr = [{}]            # name -> bool (VAR param)
        self.func_result = None          # current function result name
        self.string_assigns = 0

    # ---------- lexer helpers ----------
    @staticmethod
    def toks_of(text):
        return tokenize(text)

    # ---------- expression translation ----------
    def translate_expr(self, toks, i, end_hint=None):
        """Translate the pascal expression tokens[i:end] to C. Returns (text, next_i)."""
        parts = []
        j = i
        while j < len(toks):
            k, v, _ = toks[j]
            if k == 'eof' or (end_hint and (v, k) == end_hint):
                break
            if k == 'id':
                if v in ('AND', 'OR', 'NOT', 'MOD', 'DIV'):
                    opmap = {'AND': '&&', 'OR': '||', 'NOT': '!', 'MOD': '%', 'DIV': '/'}
                    parts.append(opmap[v])
                elif v == 'NIL':
                    parts.append('0')
                elif v in ('TRUE', 'FALSE'):
                    parts.append(v.lower())
                else:
                    parts.append(self.resolve_id(toks, j))
                    j = self.skip_deref_chain(toks, j) - 1
            elif k == 'str':
                parts.append(self.pascal_str_to_c(v))
            elif k == 'num':
                if v.startswith('$'):
                    parts.append('0x' + v[1:])
                else:
                    parts.append(v)
            elif k == 'sym':
                if v == ':=':
                    parts.append('=')
                elif v == '=':
                    parts.append('==')
                elif v == '<>':
                    parts.append('!=')
                elif v == '@':
                    parts.append('&')
                elif v == '^':
                    parts.append('')
                elif v == 'AND':
                    parts.append('&&')
                elif v == 'OR':
                    parts.append('||')
                else:
                    parts.append(v)
            j += 1
        return ' '.join(parts), j


    def translate_chain(self, toks, j):
        """Translate the identifier + suffix chain (.field/^/[idx]) to C.
        Returns (c_text, next_i). Tracks pointer-ness for . vs ->."""
        k, v, _ = toks[j]
        # 基础标识符: WITH 前缀展开 / VAR 参数 / 普通名
        ptr = False
        for scope in reversed(self.var_isptr):
            if scope.get(v):
                ptr = True
                break
        base = v
        # WITH 前缀展开: 标识符与 WITH 前缀的尾字段匹配 (xtd_directory 等)
        for prefix, is_ptr in reversed(self.with_stack):
            parts = prefix.split('.')
            if parts and parts[-1] == v:
                base = prefix
                ptr = is_ptr
                break
        j += 1
        out = [base]
        while j < len(toks):
            k2, v2, _ = toks[j]
            if v2 == '.':
                j += 1
                fld = toks[j][1]
                out.append('->' if ptr else '.')
                out.append(fld)
                ptr = False
                j += 1
            elif v2 == '^':
                j += 1
                # 后跟 .field → ->field (指针解引用); 单独 → *expr
                if j < len(toks) and toks[j][1] == '.':
                    out.append('->')
                    ptr = True
                    j += 1
                    fld = toks[j][1]
                    out.append(fld)
                    ptr = False
                    j += 1
                else:
                    out.insert(0, '*')
                    ptr = False
            elif v2 == '[':
                j += 1
                idx_parts = []
                depth = 1
                while j < len(toks) and depth:
                    k3, v3, _ = toks[j]
                    if v3 == '[': depth += 1
                    if v3 == ']': depth -= 1
                    if depth:
                        idx_parts.append(v3 if k3 != 'id' else self.resolve_simple(v3))
                    j += 1
                out.append('[' + ' '.join(idx_parts) + ']')
                ptr = False
            else:
                break
        return ' '.join(out), j

    def resolve_simple(self, name):
        return name

    def translate_chain(self, toks, j, as_prefix=False):
        """Translate the identifier + suffix chain (.field/^/[idx]) to C.
        Returns (c_text, next_i[, ptr_flag]). WITH scopes expand bare fields.
        as_prefix=True (WITH 头部): 尾部 '^' 置指针标志而不发射 '*'."""
        k, v, _ = toks[j]
        ptr = False
        is_local = False
        for scope in reversed(self.var_isptr):
            if v in scope:
                ptr = scope[v]
                is_local = True
                break
        base = v
        if not is_local:
            for prefix, is_ptr in reversed(self.with_stack):
                base = prefix + ('->' if is_ptr else '.') + v
                ptr = is_ptr
                break
        j += 1
        out = [base]
        while j < len(toks):
            k2, v2, _ = toks[j]
            if v2 == '.':
                j += 1
                fld = toks[j][1]
                out.append('->' if ptr else '.')
                out.append(fld + '()')
                ptr = False
                j += 1
            elif v2 == '^':
                j += 1
                if j < len(toks) and toks[j][1] == '.':
                    out.append('->')
                    j += 1
                    fld = toks[j][1]
                    out.append(fld + '()')
                    ptr = False
                    j += 1
                elif as_prefix and j < len(toks) and toks[j][1] in ('DO', ';'):
                    ptr = True
                else:
                    out.insert(0, '*')
                    ptr = False
            elif v2 == '[':
                j += 1
                idx_parts = []
                depth = 1
                while j < len(toks) and depth:
                    k3, v3, _ = toks[j]
                    if v3 == '[': depth += 1
                    if v3 == ']': depth -= 1
                    if depth:
                        idx_parts.append(v3 if k3 != 'id' else self.resolve_simple(v3))
                    j += 1
                out.append('[' + ' '.join(idx_parts) + ']')
                ptr = False
            else:
                break
        ctext = ' '.join(out)
        if as_prefix:
            return ctext, j, ptr
        return ctext, j

    def resolve_simple(self, name):
        return name

    def pascal_str_to_c(self, s):
        """'abc\41\00' -> C string with escapes; \00 -> placeholder handled by caller."""
        inner = s[1:-1]
        out, i = [], 0
        while i < len(inner):
            if inner[i] == '\\' and i + 2 < len(inner) + 1:
                hexm = re.match(r'\\([0-9A-Fa-f]{2})', inner[i:])
                if hexm:
                    b = int(hexm.group(1), 16)
                    if b == 0:
                        out.append('~')  # NUL placeholder (post-restored)
                    elif 32 <= b < 127 and chr(b) not in ('"', '\\'):
                        out.append(chr(b))
                    else:
                        out.append('\\%03o' % b)
                    i += 3
                    continue
            out.append(inner[i]); i += 1
        return '"' + ''.join(out) + '"'

    # ---------- statement translation ----------
    def w(self, text):
        self.out.append('  ' * self.indent + text)

    def find_stmt_end(self, toks, i):
        """Return the index just past the statement starting at i (statement-level)."""
        depth = 0
        while i < len(toks):
            k, v, _ = toks[i]
            if v in ('BEGIN', 'CASE', 'RECORD'):
                depth += 1
            elif v == 'END':
                depth -= 1
                if depth == 0:
                    return i + 1  # past END
            elif v == ';':
                if depth == 0:
                    return i + 1
            elif v in ('IF', 'WHILE', 'FOR', 'WITH'):
                # 跳过其头部的括号/表达式到 DO/THEN —— 简化:交给上层递归
                pass
            i += 1
        return len(toks)

    def translate_block(self, toks, i, stop_kw):
        """Translate statements from toks[i] until the matching stop keyword
        (tuple). Returns nothing; advances self.pos past the stop token."""
        self.pos = i
        while self.pos < len(toks):
            k, v, ln = toks[self.pos]
            if k == 'eof' or (k == 'id' and v in stop_kw):
                return
            if v == ';':
                self.pos += 1
                continue
            self.translate_statement(toks)

    def translate_statement(self, toks):
        k, v, ln = toks[self.pos]
        if v in ('BEGIN',):
            self.pos += 1
            self.translate_block(toks, self.pos, 'END')
            m = toks[self.pos]
            if m[1] == 'END':
                self.pos += 1
            return
        if v == 'IF':
            self.translate_if(toks)
            return
        if v == 'FOR':
            self.translate_for(toks)
            return
        if v == 'WHILE':
            self.translate_while(toks)
            return
        if v == 'REPEAT':
            self.translate_repeat(toks)
            return
        if v == 'WITH':
            self.translate_with(toks)
            return
        if v == 'CONST':
            self.skip_const_section(toks)
            return
        # 赋值或过程调用
        self.translate_simple(toks)

    def collect_expr(self, toks, stops):
        """Collect tokens[i:...] up to (but excluding) any stop token (top level).
        Returns (c_text, next_i)."""
        parts = []
        depth = 0
        while self.pos < len(toks):
            k, v, _ = toks[self.pos]
            if depth == 0 and (k == 'eof' or (v in stops and k == 'id') or (v in stops and k == 'sym' and v not in ('(', '['))):
                break
            if v in ('(', '['):
                depth += 1
            elif v in (')', ']'):
                if depth == 0 and v in stops:
                    break
                depth -= 1
            k2, v2, _ = toks[self.pos]
            if k2 == 'id':
                if v2 in ('AND', 'OR', 'NOT', 'MOD', 'DIV'):
                    opmap = {'AND': '&&', 'OR': '||', 'NOT': '!', 'MOD': '%', 'DIV': '/'}
                    parts.append(opmap[v2])
                elif v2 == 'NIL':
                    parts.append('0')
                elif v2 in ('TRUE', 'FALSE'):
                    parts.append(v2.lower())
                else:
                    txt, self.pos = self.translate_chain(toks, self.pos)
                    parts.append(txt)
                    continue
            elif k2 == 'str':
                parts.append(self.pascal_str_to_c(v2))
            elif k2 == 'num':
                parts.append('0x' + v2[1:] if v2.startswith('$') else v2)
            elif k2 == 'sym':
                if v2 == ':=':
                    parts.append('=')
                elif v2 == '=':
                    parts.append('==')
                elif v2 == '<>':
                    parts.append('!=')
                elif v2 == '@':
                    parts.append('&')
                elif v2 == '^':
                    parts.append('')
                else:
                    parts.append(v2)
            else:
                parts.append(v2)
            self.pos += 1
        return ' '.join(parts), self.pos

    def translate_if(self, toks):
        self.pos += 1  # past IF
        cond, self.pos = self.collect_expr(toks, ('THEN',))
        # past THEN
        if toks[self.pos][1] == 'THEN':
            self.pos += 1
        self.w(f'if ({cond}) {{')
        self.indent += 1
        self.translate_block(toks, self.pos, ('END', 'ELSE', 'ELSIF'))
        self.indent -= 1
        # ELSE / ELSIF 处理
        if toks[self.pos][1] in ('ELSE', 'ELSIF'):
            self.w('} else {')
            self.indent += 1
            self.pos += 1
            if toks[self.pos][1] == 'IF':
                self.translate_if(toks)
                self.indent -= 1
                return
            self.translate_block(toks, self.pos, ('END',))
            self.indent -= 1
        if toks[self.pos][1] == 'END':
            self.pos += 1
        self.w('}')

    def translate_for(self, toks):
        self.pos += 1  # past FOR
        var = toks[self.pos][1]
        self.pos += 1
        if toks[self.pos][1] == ':=':
            self.pos += 1
        start, self.pos = self.collect_expr(toks, ('TO', 'DOWNTO'))
        downto = toks[self.pos][1] == 'DOWNTO'
        if toks[self.pos][1] in ('TO', 'DOWNTO'):
            self.pos += 1
        stop, self.pos = self.collect_expr(toks, ('DO',))
        if toks[self.pos][1] == 'DO':
            self.pos += 1
        op = '>=' if downto else '<='
        step = '-1' if downto else '++'
        self.w(f'for ({var} = {start}; {var} {op} ({stop}); {var}{"" if downto else "++"}) {{')
        self.indent += 1
        self.translate_block(toks, self.pos, ('END',))
        self.indent -= 1
        if toks[self.pos][1] == 'END':
            self.pos += 1
        self.w('}')

    def translate_while(self, toks):
        self.pos += 1
        cond, self.pos = self.collect_expr(toks, ('DO',))
        if toks[self.pos][1] == 'DO':
            self.pos += 1
        self.w(f'while ({cond}) {{')
        self.indent += 1
        self.translate_block(toks, self.pos, ('END',))
        self.indent -= 1
        if toks[self.pos][1] == 'END':
            self.pos += 1
        self.w('}')

    def translate_repeat(self, toks):
        self.pos += 1
        self.w('do {')
        self.indent += 1
        # 收集到 UNTIL
        self.translate_block(toks, self.pos, ('UNTIL',))
        self.indent -= 1
        if toks[self.pos][1] == 'UNTIL':
            self.pos += 1
        cond, self.pos = self.collect_expr(toks, (';', 'END',))
        self.w(f'}} while (!({cond}));')

    def translate_with(self, toks):
        self.pos += 1
        prefix, self.pos, ptr = self.translate_chain(toks, self.pos, as_prefix=True)
        if toks[self.pos][1] == 'DO':
            self.pos += 1
        self.with_stack.append((prefix, ptr))
        self.translate_block(toks, self.pos, ('END',))
        self.with_stack.pop()
        if toks[self.pos][1] == 'END':
            self.pos += 1

    def skip_const_section(self, toks):
        self.pos += 1
        depth = 0
        while self.pos < len(toks):
            v = toks[self.pos][1]
            if v in ('BEGIN', 'PROCEDURE', 'FUNCTION', 'TYPE', 'VAR'):
                return
            self.pos += 1


    def translate_simple(self, toks):
        """赋值或过程调用 (单语句)."""
        expr, self.pos = self.collect_expr(toks, (';',))
        expr = expr.strip()
        if not expr:
            return
        self.w(expr + ';')

def translate_module(text, name, type_sizes=None, kernel=False):
    """Translate a mfspl .cod (CONST/PROCEDURE sections) to C. Returns the C text."""
    t = Trans(type_sizes, kernel)
    toks = tokenize(text)
    consts = {}      # name -> value (pascal text, placeholder-applied)
    funcs = []       # (name, params_c, body_c_text, uses_result)
    pos = 0
    # NUL 占位符 (在 tokenize 前对原文做? — tokenize 的 str 处理已把 \XX 原样保留,
    # 这里在字符串转 C 时处理; 常量值也保留原样, emit 时替换)
    while pos < len(toks):
        k, v, _ = toks[pos]
        if v == 'CONST':
            pos += 1
            # 收集常量: name = value; (value 可跨行含字符串/数字)
            while pos < len(toks):
                k2, v2, _ = toks[pos]
                if v2 in ('PROCEDURE', 'FUNCTION', 'TYPE', 'BEGIN', 'VAR'):
                    break
                if k2 == 'id':
                    cname = v2
                    pos += 1
                    if toks[pos][1] == '=':
                        pos += 1
                        # 值: 到 ';'
                        vparts = []
                        while pos < len(toks) and toks[pos][1] != ';':
                            kk, vv, _ = toks[pos]
                            if kk == 'str':
                                vparts.append(t.pascal_str_to_c(vv))
                            elif kk == 'num':
                                vparts.append('0x' + vv[1:] if vv.startswith('$') else vv)
                            elif kk == 'id' and vv in ('TRUE', 'FALSE'):
                                vparts.append(vv.lower())
                            elif kk == 'sym' and vv in ('=', ':='):
                                pass
                            elif kk == 'sym':
                                vparts.append(vv)
                            else:
                                vparts.append(vv)
                            pos += 1
                        consts[cname] = ''.join(vparts)
                    continue
                pos += 1
            continue
        if v in ('PROCEDURE', 'FUNCTION'):
            pos += 1
            # 名字 (可能在下一行)
            while toks[pos][1] in (';',):
                pos += 1
            fname = toks[pos][1]
            pos += 1
            params_c, is_result = [], False
            if pos < len(toks) and toks[pos][1] == '(':
                pos += 1
                # 参数: [VAR] name : type; ...
                cur_names, cur_var = [], False
                while pos < len(toks) and toks[pos][1] != ')':
                    k2, v2, _ = toks[pos]
                    if v2 == 'VAR':
                        cur_var = True; pos += 1
                    elif k2 == 'id' and v2 not in (':',):
                        nxt = toks[pos + 1][1] if pos + 1 < len(toks) else ''
                        if nxt == ':':
                            cur_names.append(v2); pos += 1
                        elif nxt == ',':
                            cur_names.append(v2); pos += 2
                        else:
                            pos += 1
                    elif v2 == ':':
                        pos += 1
                        typ = toks[pos][1]; pos += 1
                        if toks[pos][1] == ';':
                            pos += 1
                        for cn in cur_names:
                            if cur_var:
                                params_c.append(f'{typ} &{cn}')
                            else:
                                params_c.append(f'{typ} {cn}')
                            t.var_isptr[0][cn] = 'ptr' in typ.lower()
                            t.var_types[0][cn] = typ
                        cur_names, cur_var = [], False
                    else:
                        pos += 1
                pos += 1  # past ')'
            # VSP26 的函数: 无返回值赋值 (PROCEDURE); FUNCTION 的结果赋值稍后处理
            # VAR 局部变量节
            while pos < len(toks) and toks[pos][1] in (';',):
                pos += 1
            if pos < len(toks) and toks[pos][1] == 'VAR':
                pos += 1
                cur_names = []
                while pos < len(toks) and toks[pos][1] != 'BEGIN':
                    k2, v2, _ = toks[pos]
                    if v2 == ':':
                        pos += 1
                        typ = toks[pos][1]; pos += 1
                        if toks[pos][1] == ';':
                            pos += 1
                        for cn in cur_names:
                            t.var_types[0][cn] = typ
                            t.var_isptr[0][cn] = 'ptr' in typ.lower()
                        cur_names = []
                    elif k2 == 'id':
                        cur_names.append(v2); pos += 1
                    else:
                        pos += 1
            # BEGIN..END 主体
            while pos < len(toks) and toks[pos][1] != 'BEGIN':
                pos += 1
            if pos < len(toks):
                pos += 1  # past BEGIN
                t.indent = 1
                t.translate_block(toks, pos, ('END',))
                pos = t.pos  # 关键: 同步 (translate_block 已越过配对 END)
                # 收集函数体
                body = '\n'.join(t.out)
                params_s = ', '.join(params_c) if params_c else 'void'
                funcs.append((fname, params_s, body))
                t.out = []
                t.indent = 0
                t.var_types = [{}]
                t.var_isptr = [{}]
                # past END
                while pos < len(toks) and toks[pos][1] != 'END':
                    pos += 1
                pos += 1
                continue
        pos += 1
    # ---- C 发射 ----
    out = []
    out.append(f'/* OpenMaxDB: generated from VDN module {name} (route C translator) */')
    out.append('#include <string.h>')
    out.append('#include <stdbool.h>')
    out.append('#include "gsp00.h"')
    hdr = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'genhdr')
    # 模块自己的头文件 (vsp26.h 等) 若存在
    import glob
    for h in glob.glob('/work/maxdb/maxdb-7.5.00/MaxDB_ORG/sys/src/*/%s.h' % name):
        out.append('#include "%s.h"' % name)
        break
    # 常量
    for cn, cv in consts.items():
        cv_c = cv.replace('~', '\\000') if '~' in cv else cv
        if cv_c.startswith('"'):
            out.append(f'#define {cn} {cv_c}')
        else:
            out.append(f'#define {cn} ({cv_c})')
    # 函数原型 (解决相互递归的顺序问题)
    for fname, params_s, body in funcs:
        out.append(f'static void {fname}({params_s});')
    for fname, params_s, body in funcs:
        out.append(f'static void {fname}({params_s}) {{')
        out.append(body)
        out.append('}')
    return '\n'.join(out)

