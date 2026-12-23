#!/usr/bin/env python3
"""Calculate's FORMAT menu (SHIFT FORMAT): CG100+'s Standard Form and Ordinary Number under Casio's five, for the number on the
line, with Exam Board: GCSE (gcseboardtest: not with the others); + off, or a complex or list answer, only Casio's five. Expected: written out by hand. Prints 'passed N of M'."""
import os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from sciplay import sim, num
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1; passed += bool(ok)
    if not ok: print('FAIL', name, info)
def last(keys, **env):
    p, log = sim(keys, SIM_MATHLOG='1', SIM_BOARD='2', **env)
    raw = re.sub(r'\\x([0-9a-f]{2})', lambda g: chr(int(g.group(1), 16)), log)
    return p, [l.split(' ', 3)[3] for l in raw[raw.rfind('\nKEY '):].split('\n') if re.match('(TEXT|MATH) ', l)]
CA = ['HOME', 'OK']
def keys(e):
    out = []
    for t in re.findall(r'e-?\d+|.', e): out += ['EXP10'] + num(t[1:]) + ['RIGHT'] if t[0] == 'e' and len(t) > 1 else num(t)
    return out
SF, ORD = ['SHIFT', 'FORMAT', 'UP', 'UP', 'OK'], ['SHIFT', 'FORMAT', 'UP', 'OK']
for e, k, want in (('9.7e6+2.45e7', ORD, '34200000'), ('7.4e-5', ORD, '0.000074'), ('0.000123', ORD, '0.000123'), ('6.02e12', ORD, '6020000000000'),
                   ('-7.4e-5', ORD, '-0.000074'), ('5/4', ORD, '1.25'), ('0', ORD, '0'), ('1.5e13', ORD, '15000000000000')):
    p, t = last(CA + keys(e) + ['EXE'] + k)
    check('%s ordinary' % e, any(x.replace('\x87', '-') == want for x in t), t)
for e, m, x in (('9.7e6+2.45e7', '3.42', '07'), ('0.000074', '7.4', '-05'), ('5', '5', '00'), ('1/8', '1.25', '-01'), ('-45000', '4.5', '04'), ('9999999999.9', '1', '10')):
    p, t = last(CA + keys(e) + ['EXE'] + SF)
    raw = [l for l in t if l.startswith(m) or l.lstrip('-\x87').startswith(m)]
    if '-v' in sys.argv: print(e, [ascii(l) for l in t])
    tail = '\xe6\xfc\xe6' + ('\xfe' if x[0] == '-' else '\xfd') + ''.join('\xe5' + chr(0xC0 + int(c)) for c in x.lstrip('-'))
    check('%s in standard form' % e, any(l.lstrip('-\x87') == m + tail for l in raw), [ascii(l) for l in t])
for n, e, env, plus in (('+ on', '5', {}, True), ('+ off', '5', {'SIM_VANILLA': '1'}, False)):
    p, t = last(CA + keys(e) + ['EXE', 'SHIFT', 'FORMAT', 'UP'], **env)
    check('%s: the menu' % n, ('Ordinary Number' in t) == plus and ('Reverse ENG Notation' in t), t)
print('passed %d of %d' % (passed, total))
