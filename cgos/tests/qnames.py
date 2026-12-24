"""V200KINBIG: Question's list has a picture in each row, and a name too long to stand next to one is shown shorter
(catalog.c search_text): a Further type's without "Further: ", another's as its form's title. full(row): the type's
whole name again, from the source, so that the search tests check the type itself."""
import os, re
_s = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../src/x_eqx.c'), encoding='utf-8').read()
TYPES = re.findall(r'\[XS_(\w+)\]\s*=\s*\{\s*"((?:[^"\\]|\\.)*)"[^,{]*,\s*"((?:[^"\\]|\\.)*)"', _s)
_all = {m for _, m, _ in TYPES}
_short = {}
for _, m, t in TYPES:
    s = m[9:] if m.startswith('Further: ') else t
    if s not in _all: _short[s] = m
def full(row): return _short.get(row, row)
