#!/usr/bin/env python3
"""WRONGANS (23 Dec): the wrong answers of the hunt and three seen while merging, replayed from HOME on both boards.
Every form is found by its search words and filled in; the numbers wanted are worked by hand or by SymPy, never the
calculator's own.

    python3 tests/wronganstest.py [-v]          (SIM=... another build)"""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
os.chdir(os.path.dirname(os.path.abspath(__file__)))
V = '-v' in sys.argv
SIM = os.path.abspath(os.environ.get('SIM', '../sim/build/sim'))
LET = dict(zip('ABCDEFGHIJKLMNOPQRSTUVWXYZ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0'.split()))
NAMES = (('sin(', 'SIN'), ('cos(', 'COS'), ('tan(', 'TAN'), ('ln(', 'SHIFT EXP'), ('pi', 'SHIFT 7'), ('^2', 'SQUARE'))
ONE = {'x': 'XTT', '+': 'PLUS', '-': 'MINUS', '.': 'DOT', '(': 'LPAR', ')': 'RPAR', '=': 'SHIFT LPAR', ',': 'COMMA', '*': 'MUL', '/': 'DIV', '~': 'SHIFT DIV'}
TEMPL = (('frac{', 'FRAC'), ('sqrt{', 'SQRT'), ('e^{', 'EXP'), ('^{', 'POW'))


def keys(m):
    """The keys that type m: x is the x key, any other letter ALPHA; frac{a}{b}, sqrt{a}, e^{a}, ^{a}, ^2, sin( ..."""
    o, st = [], []
    while m:
        t = next((t for t in TEMPL if m.startswith(t[0])), None)
        f = next((f for f in NAMES if m.startswith(f[0])), None)
        if t: o.append(t[1]); st.append(t[1] == 'FRAC'); m = m[len(t[0]):]
        elif f: o += f[1].split(); m = m[len(f[0]):]
        elif m.startswith('}{') and st[-1]: o.append('DOWN'); st[-1] = False; m = m[2:]
        else:
            c, m = m[0], m[1:]
            if c == '}': o.append('RIGHT'); st.pop()
            else: o += ONE[c].split() if c in ONE else [c] if c.isdigit() else ['ALPHA', LET[c.upper()]]
    return o


def play(ks, board, deg, env={}):
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP='os', SIM_TEXTLOG='1', SIM_MATHLOG='1', SIM_BOARD=str(board), **env)
    if deg: e['SIM_DEG'] = '1'
    p = subprocess.run([SIM] + ks, env=e, capture_output=True, timeout=300)
    return p.stderr.decode('latin1') + ('\nTEXT 0 0 EXIT %d' % p.returncode if p.returncode else '')


def texts(log):
    log = re.sub(r'\\x([0-9a-f]{2})', lambda g: chr(int(g[1], 16)), log)
    for a, b in (('\xe5\xc2', '^2'), ('\xe5\xc3', '^3'), ('\xb9', '/'), ('\x90', 'x'), ('\xa9', '*'), ('\x87', '-'), ('\x10', '<='), ('\x12', '>='), ('\x11', '!='),
                 ('\xe6\x4b', 'mu'), ('\xe6\x4f', 'pi'), ('\x86', 'sqrt'), ('\x9c', 'deg')): log = log.replace(a, b)
    return [m[3] for m in re.finditer(r'^(?:TEXT|MATH) (-?\d+) (-?\d+) (.*)$', log, re.M)]


def form(title, search, fields, board=1, deg=False, env={}):
    """All the text of a Question form's result, from HOME: found by its search words, filled in, NEXTTAB, read to the end"""
    ks = ['HOME', 'CATALOG'] + ['DOT' if c == ' ' else LET[c] for c in search.upper()]
    log = play(ks, board, deg, env)
    rows = [t for t in texts(log[log.rfind('\nKEY '):]) if 'Search:' not in t]
    n = next((i for i, t in enumerate(rows) if t.startswith(title) and 'Question' in t), next((i for i, t in enumerate(rows) if t.startswith(title)), None))
    if n is None: return 'NOT FOUND ' + str(rows)
    ks += ['DOWN'] * n + ['EXE']
    for f in fields:
        if f == '': ks.append('DOWN')
        elif isinstance(f, int): ks += ['OK'] + ['DOWN'] * f + ['OK', 'DOWN']
        else: ks += keys(f) + ['EXE']
    log = play(ks + ['NEXTTAB'] + ['DOWN'] * 45, board, deg, env)
    i = log.rfind('KEY NEXTTAB')
    return ' | '.join(dict.fromkeys(texts(log[i if i >= 0 else 0:])))


C = []          # (name, what to run, words wanted, words not wanted)
def F(name, title, search, fields, want, no=(), boards=(1, 0), **kw):
    for b in boards:
        C.append(('%s (%s)' % (name, 'Edexcel' if b else 'AQA'), lambda b=b: form(title, search, fields, b, **kw), want, no))

#--- three seen while merging: R form with no greatest, R and F with a letter, points that are never in one line
R = 'R sin(x+', 'r sin'
for m in ('2+3sin(x)+4cos(x)', '3sin(x)+4cos(x)-1'):
    F('R form: 1/(%s) has no greatest' % m, *R, ['3sin(x)+4cos(x)', '', 'frac{1}{%s}' % m], ['no greatest or least'], ['Max='], deg=True)
F('R form: 1/(6+3sin x+4cos x) has: 1 and 1/11', *R, ['3sin(x)+4cos(x)', '', 'frac{1}{6+3sin(x)+4cos(x)}'], ['Max=1 at x=216.869', '0.0909'], ['no greatest'], deg=True)
S = 'Forces on a Slope', 'friction slope'
F('slope with a letter: R typed', *S, ['30', 'm', '', '', '20', '', '50'], ['leave them'], ['a= | ('], boards=(0,), deg=True)
F('slope with a letter: F typed', *S, ['', 'm', '', '0.5', '20', '', '', '10'], ['leave them'], [], boards=(0,), deg=True)
F('slope with a letter: as it was', *S, ['', 'm', '', '0.5', 'p'], ['(2p-gm)/(2m)'], [], boards=(0,), deg=True)
P = 'Points: Parallel', 'parallel paths'
for q in (['(0,0,0)', '(1,1,0)', '(2,p,1)'], ['(0,0,0)', '(1,2,3)', '(3,p,8)'], ['(1,p,2)', '(2,2p,4)', '(4,4p,9)']):
    F('points %s: no p' % q[2], *P, q, ['Never in one line', 'So no value of p'], ['p= |'], boards=(0,))
F('points: p=6', *P, ['(0,0,0)', '(1,2,3)', '(3,p,9)'], ['p= | 6', 'collinear'], boards=(0,))
F('points: never parallel to a direction', *P, ['(0,0,0)', '(1,p,2)', '', '', '(2,3,5)'], ['Never parallel'], ['p= |'], boards=(0,))
#--- 1. a binomial with a whole power: the estimate and the integral from the terms asked
B = 'Binomial Expansion', 'binomial exp'
F('binomial: (2-x/4)^7, 4 terms', *B, ['(2-frac{x}{4})^{7}', '4', '0.1', '0', '0.2'], ['117.21125', '23.4685', 'the first 4 terms'], ['23.46856'])
F('binomial: (1+2x)^5, 3 terms', *B, ['(1+2x)^{5}', '3', '', '0', '0.1'], ['0.1633333', 'An underestimate'], ['0.16549'])
F('binomial: (3-x)^5, 3 terms', *B, ['(3-x)^{5}', '3', '', '0', '1'], ['130.5'], ['estimate'])
F('binomial: x(1+2x)^5, 3 terms', *B, ['(1+2x)^{5}', '3', '', '0', '0.1', 'x'], ['0.0093333'], ['0.009507'], boards=(1,))
F('binomial: every term asked', *B, ['(1+2x)^{5}', '6', '', '0', '0.1'], ['0.16549866'])
#--- 2. the letter that takes x^2 away
N = 'Range of k', 'crossings'
D = 'Discriminant', 'discriminant'
for e, w in (('kx^2-3kx+5=0', '0<=k<(20)/(9)'), ('kx^2+4kx+3=0', '0<=k<(3)/(4)'), ('(k+2)x^2-2(k+2)x+7=0', '-2<=k<5')):
    F('no roots: ' + e, *N, [e, '', 2], [w, 'so it counts'], boards=(1,))
    F('no roots: ' + e, *D, [e, 2], [w, 'so it counts'], boards=(0,))
F('no roots: a line and a curve', *N, ['y=kx^2+1', 'y=2kx-3', 2], ['0<=k<4'], boards=(1,))
F('no roots: k^2x^2+kx+1=0 never has any', *D, ['k^2x^2+kx+1=0', 2], ['Always'], boards=(0,))
F('real roots: 5=0 at k=0', *N, ['kx^2-3kx+5=0', '', 3], ['k<0', 'k>=(20)/(9)', '5 = 0, never true'], ['k<=0'], boards=(1,))
F('real roots: 5=0 at k=0', *D, ['kx^2-3kx+5=0', 3], ['k<0', 'k>=(20)/(9)'], ['k<=0'], boards=(0,))
F('real roots: 4x+3=0 at k=0 has one', *N, ['kx^2+4x+3=0', '', 3], ['k<=(4)/(3)', 'one root, so it counts'], ['but'], boards=(1,))
F('two roots: not at k=0', *D, ['kx^2+4x+3=0', 0], ['k<(4)/(3)', 'but  | k!=0'], boards=(0,))
F('equal roots: 20/9 only', *D, ['kx^2-3kx+5=0', 1], ['k= | (20)/(9)', 'k = '], ['k= | 0'], boards=(0,))
F('equal roots: 20/9 only', *N, ['kx^2-3kx+5=0', '', 1], ['k=(20)/(9)'], ['k=0 |'], boards=(1,))
#--- 3. R form: the model's own greatest and least with x standing for something
F('R form: 10-(3sin+4cos), x is 20t', *R, ['3sin(x)+4cos(x)', '', '10-(3sin(x)+4cos(x))', '', '20t'], ['Max=15', 'Min=5', '1.8434', '10.8434'], ['Max=5'], boards=(1,), deg=True)
F('R form: 12+2sin+5cos, x is 15t', *R, ['2sin(x)+5cos(x)', '', '12+2sin(x)+5cos(x)', '', '15t'], ['Max=17.385', 'Min=6.614'], ['Max=5'], boards=(1,), deg=True)
#--- 11. A, B, C, D typed in the wrong order
X = 'Vectors: Points A', 'vectors points'
for p, w in ((('0,0', '4,4', '4,0', '0,4'), 'ACBD: a parallelogram'), (('0,0', '6,0', '1,2', '3,2'), 'ABDC: a trapezium')):
    F('ABCD crosses itself', *X, sum([q.split(',') + [''] for q in p], []), [w[:4], 'crosses itself', w[6:]], ['ABCD: '], boards=(1,))
    F('ABCD crosses itself', *P, ['(%s)' % q for q in p], [w, 'crosses itself'], [], boards=(0,))
F('ABCD in order', *P, ['(0,0)', '(4,0)', '(4,3)', '(1,3)'], ['A trapezium'], ['crosses'], boards=(0,))
F('ABCD in order', *X, '0,0,,4,0,,4,3,,1,3,'.split(','), ['ABCD: a trapezium'], ['crosses'], boards=(1,))
F('ABCD on one line', *P, ['(0,0)', '(1,1)', '(2,2)', '(5,5)'], ['one line'], ['trapezium'], boards=(0,))
#--- CASES

if __name__ == '__main__':
    passed = 0
    with ThreadPoolExecutor(int(os.environ.get('SIM_JOBS', '4'))) as ex: got = list(ex.map(lambda c: c[1](), C))
    for (name, _, want, no), g in zip(C, got):
        miss = [w for w in want if w not in g] + ['NOT ' + w for w in no if w in g] + ['EXIT'] * ('EXIT' in g)
        passed += not miss
        if V or miss: print('ok  ' if not miss else 'FAIL', name, miss, g[:1500] if miss else '')
    print('passed %d of %d' % (passed, len(C)))
