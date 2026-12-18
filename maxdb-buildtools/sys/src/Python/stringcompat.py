# OpenMaxDB revival: py3 shims for the removed string-module functions (2005 code)
import string as _string
_string.splitfields = lambda s, sep=None: s.split(sep)
_string.joinfields = _string.join = lambda seq, sep=' ': sep.join(seq)
_string.lower = lambda s: s.lower()
_string.upper = lambda s: s.upper()
_string.strip = lambda s: s.strip()
_string.center = lambda s, w: s.center(w)
_string.atoi = lambda s, base=10: int(s, base)
_string.atol = lambda s, base=10: int(s, base)
_string.index = lambda s, sub, *a: s.index(sub, *a)
_string.find = lambda s, sub, *a: s.find(sub, *a)
_string.rfind = lambda s, sub, *a: s.rfind(sub, *a)
_string.count = lambda s, sub, *a: s.count(sub, *a)
_string.replace = lambda s, old, new, *a: s.replace(old, new, *a)
_string.split = lambda s, sep=None, *a: s.split(sep, *a)
_string.swapcase = lambda s: s.swapcase()
_string.ljust = lambda s, w: s.ljust(w)
_string.rjust = lambda s, w: s.rjust(w)
_string.zfill = lambda s, w: s.zfill(w)
_string.expandtabs = lambda s, ts=8: s.expandtabs(ts)
_string.letters = _string.ascii_letters
_string.digits = _string.digits
_string.hexdigits = _string.hexdigits
_string.whitespace = _string.whitespace
_string.octdigits = _string.octdigits
