# regex.py — py3 shim for the ancient Python "regex" module API used by ptoc (2005).
# Implements only the subset ptoc uses: compile(pattern, flags), casefold,
# obj.match(str, pos) -> end pos or -1, obj.search(str, pos), obj.group(n...), obj.regs.
import re as _re

casefold = _re.IGNORECASE

def _translate(pattern):
    # POSIX BRE -> python re:
    #   \( \)  -> group ( ) ;  bare ( ) -> literal ; keep other escapes as-is
    out = []
    i = 0
    n = len(pattern)
    while i < n:
        ch = pattern[i]
        if ch == '\\' and i + 1 < n:
            nxt = pattern[i + 1]
            if nxt == '(':
                out.append('(')
            elif nxt == ')':
                out.append(')')
            elif nxt == '{':
                out.append('{')
            elif nxt == '}':
                out.append('}')
            else:
                out.append(ch)
                out.append(nxt)
            i += 2
            continue
        if ch in '()':
            out.append('\\' + ch)
            i += 1
            continue
        out.append(ch)
        i += 1
    return ''.join(out)

class _Pattern:
    def __init__ (self, compiled):
        self._c = compiled
        self._m = None
        self.regs = []

    def _store (self, m):
        self._m = m
        if m is None:
            self.regs = []
        else:
            self.regs = [m.span (g) for g in range ((m.re.groups or 0) + 1)]
        return m

    def match (self, string, pos=0):
        m = self._store (self._c.match (string, pos))
        if m is None:
            return -1
        return m.end ()

    def search (self, string, pos=0):
        m = self._store (self._c.search (string, pos))
        if m is None:
            return -1
        return m.end ()

    def group (self, *idxs):
        if not idxs:
            return self._m.group (0)
        result = tuple (self._m.group (i) for i in idxs)
        if len (result) == 1:
            return result [0]
        return result

def compile (pattern, flags=0):
    return _Pattern (_re.compile (_translate (pattern), flags))
