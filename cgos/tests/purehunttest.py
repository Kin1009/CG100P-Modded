#!/usr/bin/env python3
"""EDXFIX6, EDXFIX9: wrong and misleading answers of the A-level pure tools, on both boards: R form with 2x, x/2 or a phase, the
discriminant's positive and equal roots, a trig range in the other unit, false lines, fields typed and not used.
tests/purehunttest.py [-v] [-k WORD] [--show]
Keys from HOME; the answers were worked by hand, never the program's own.  Prints 'passed N of M'."""
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
SIM = os.environ.get('COST_SIM', '../sim/build/sim')
V, SHOW = '-v' in sys.argv, '--show' in sys.argv
ONLY = sys.argv[sys.argv.index('-k') + 1] if '-k' in sys.argv else ''
passed = total = 0
def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok: print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, '' if ok else str(why)[:600]))

LET = dict(zip('ABCDEFGHIJKLMNOPQRSTUVWXYZ', 'XTT FRAC SQRT POW SQUARE EXP COMMA SIN COS TAN LPAR RPAR 7 8 9 4 5 6 MUL DIV 1 2 3 PLUS MINUS 0'.split()))
def word(w): return [LET[c] if c != ' ' else 'DOT' for c in w.upper()]
SYM = 'CATALOG UP EXE UP EXE'.split()          # Catalog > All > Symbol: sqrt ^ { } != < > <= >=
REL = {c: SYM + ['DOWN'] * (4 + k) + ['EXE'] for k, c in enumerate('≠<>≤≥')}
ABS = 'CATALOG DOWN DOWN DOWN EXE EXE'.split() # Catalog > Numeric Calc > Absolute Value (its template)
NAMES = (('sin(', ['SIN']), ('cos(', ['COS']), ('tan(', ['TAN']), ('ln(', ['SHIFT', 'EXP']), ('pi', ['SHIFT', '7']), ('theta', ['SHIFT', '2']))
def tok(s):
    """a typed expression as keys: frac{a}{b}, sqrt{a}, e^{a}, ^{a} (templates); x the x key, capitals ALPHA's letters"""
    out, i = [], 0
    def grp(i):
        d, j = 1, i + 1
        while d: d += {'{': 1, '}': -1}.get(s[j], 0); j += 1
        return s[i + 1:j - 1], j
    s = s.replace(' ', '')
    while i < len(s):
        if s.startswith('frac{', i):
            a, i = grp(i + 4); b, i = grp(i)
            out += ['FRAC'] + tok(a) + ['DOWN'] + tok(b) + ['RIGHT']; continue
        if s.startswith('sqrt{', i): a, i = grp(i + 4); out += ['SQRT'] + tok(a) + ['RIGHT']; continue
        if s.startswith('e^{', i): a, i = grp(i + 2); out += ['EXP'] + tok(a) + ['RIGHT']; continue
        if s.startswith('abs{', i): a, i = grp(i + 3); out += ABS + tok(a) + ['RIGHT']; continue
        for n, k in NAMES:
            if s.startswith(n, i): out += k; i += len(n); break
        else:
            c = s[i]
            if c == '^': a, i = grp(i + 1); out += ['POW'] + tok(a) + ['RIGHT']; continue
            if c in REL: out += REL[c]
            elif c.isupper(): out += ['ALPHA', LET[c]]
            else: out += {'=': ['SHIFT', 'LPAR'], ',': ['COMMA']}.get(c, [{'+': 'PLUS', '-': 'MINUS', '(': 'LPAR', ')': 'RPAR', '.': 'DOT', 'x': 'XTT', '²': 'SQUARE', '*': 'MUL', '/': 'DIV'}.get(c, c)])
            i += 1
    return out

REP = {b'\xe5\xc2': '²', b'\xe5\xc3': '³', b'\x87': '-', b'\xb9': '÷', b'\xa9': '×', b'\xe6\x47': 'θ', b'\xe6\x4f': 'π', b'\x86': '√',
       b'\x9c': '°', b'\x10': '≤', b'\x12': '≥', b'\x11': '≠', b'\xe6\xc3': '∪', b'\xe5\xd0': '₀', b'\xe5\xd1': '₁', b'\xe5\xd2': '₂', b'\xe5\xd3': '₃', b'\xe5\xd4': '₄',
       b'\x90': 'x', b'\xe6\xb1': '≈', b'\xe5\xbe': '±', b'\xe5\xde': 'ₙ', b'\x7f\x53': '∞', b'\xe6\x91': '→', b'\xe5\xca': '⁻¹', b'\xe6\xbb': '∫', b'\xe6\x40': 'α'}
def decode(t):
    b = re.sub(r'\\x([0-9a-f]{2})', lambda g: chr(int(g.group(1), 16)), t).encode('latin-1')
    out, i = [], 0
    while i < len(b):
        if b[i:i + 2] in REP: out.append(REP[b[i:i + 2]]); i += 2
        elif b[i:i + 1] in REP: out.append(REP[b[i:i + 1]]); i += 1
        else: out.append(chr(b[i])); i += 1
    return ''.join(out)
def run(ks, board=1, **env):
    e = dict(os.environ)
    for k in ('SIM_VANILLA', 'SIM_STORE', 'SIM_RAD', 'SIM_LOWER', 'SIM_THEME', 'SIM_FULL', 'SIM_SLOW', 'SIM_BOARD', 'SIM_ONBOARD'): e.pop(k, None)
    e.update(SIM_APP='os', SIM_TEXTLOG='1', SIM_MATHLOG='1', SIM_FIELDLOG='1', SIM_BOARD=str(board), **env)
    p = subprocess.run([SIM] + (ks.split() if isinstance(ks, str) else ks), capture_output=True, timeout=300, env=e)
    frames, cur, work = [], [], []
    for l in p.stderr.decode('latin-1').split('\n'):
        if l.startswith('KEY '): frames.append(cur); cur = []
        elif l.startswith('WORK '): work.append(decode(l[5:]))
        else:
            m = re.match(r'(TEXT|MATH|FIELD) (-?\d+) (-?\d+) (.*)$', l)
            if m: cur.append(decode(m[4]))
    frames.append(cur)
    return {'rc': p.returncode, 'frame': p.stdout, 'frames': frames, 'texts': frames[-1], 'work': work}
def par(f, xs):
    with ThreadPoolExecutor(max(2, (os.cpu_count() or 4) // 2)) as ex: return list(ex.map(f, xs))
def joined(r): return ' | '.join(r['texts'])

PICK = ['HOME', 'CATALOG'] + word('question') + ['EXE']
def every(ks, board=1, **env):
    """the answers (all of them: the Result tab scrolled) and the Working"""
    r = run(ks + ['DOWN'] * 16, board, **env)
    return ' | '.join(t for f in r['frames'][len(ks):] for t in f), '\n'.join(run(ks + ['TOOLS', 'EXE'], board, **env)['work'])
def form(t, *f):
    """a type by its words, its fields: None left as it is, a number: that many DOWN in a choice, else typed; then the Result tab"""
    ks = PICK + word(t) + ['EXE']
    for v in f: ks += ['DOWN'] if v is None else ['EXE'] + ['DOWN'] * v + ['EXE'] if isinstance(v, int) else tok(v) + ['EXE']
    return ks + ['NEXTTAB']
def cmd(w, *args): return ['HOME', 'CATALOG'] + word(w) + ['EXE'] + sum((tok(v) + ['EXE'] for v in args), []) + (['EXE'] if len(args) > 1 else [])
R, DISC, TRIG, TAN, CIR, SEQ, RATES, FG = 'r sin', 'discriminant', 'trig eq', 'tangent and', 'circle c', 'sequence p', 'connected rates', 'functions f and g'
def solve(t): return 'HOME CATALOG MUL 9 RPAR 2 SQUARE DOT SQUARE PLUS XTT SQRT DIV EXE EXE RIGHT'.split() + tok(t) + ['EXE']      # (the first key after the pop-up is lost)
Qs = [  # (question, board 0 AQA, 1 Edexcel, 2 both; keys, answers, lines of the Working, what must not be there[, Radian])
    ('3sin 2x+4cos 2x', 2, form(R, '3sin(2x)+4cos(2x)', 0, *[None] * 7), ['5sin(2x+53.13', 'Max=5 at x=18.43', 'Min=-5 at x=108.43'], ['2x=36.86989765°, so x=18.43494882°'], ['at x=36.8', 'at x=216.8', 'where x=2x']),
    ('3sin 2x+4cos 2x, radians', 2, form(R, '3sin(2x)+4cos(2x)', 0, *[None] * 7), ['Max=5 at x=0.3217505544', 'Min=-5 at x=1.892546881'], [], ['at x=0.6435'], 1),
    ('x/2', 2, form(R, '3sin(frac{x}{2})+4cos(frac{x}{2})', 0, *[None] * 7), ['Max=5 at x=73.739', 'Min=-5 at x=433.739'], [], ['x=36.8']),
    ('2x+30', 2, form(R, '3sin(2x+30)+4cos(2x+30)', 0, *[None] * 7), ['Max=5 at x=3.4349', 'Min=-5 at x=93.4349'], [], []),
    ('a cos form in T', 2, form(R, '3sin(2T)-4cos(2T)', 3, *[None] * 7), ['Max=5 at t=71.56', 'Min=-5 at t=161.56'], [], ['at x=']),
    ('the square: least at two places', 2, form(R, '-2sin(4x)-8cos(4x)', 0, '(-2sin(4x)-8cos(4x))²', *[None] * 6), ['Max=68', 'Min=0 at x=26.00906087'], [], ['x=71.0090']),
    ('x²-(k+1)x+4: two positive roots', 0, form(DISC, 'x²-(K+1)x+4=0', 4, None), ['k>3'], ['They add to -b÷a = k+1 > 0: {k>-1}'], ['(b)|k<-5']),
    ('x²+kx+9: two positive roots', 0, form(DISC, 'x²+Kx+9=0', 4, None), ['k<-6'], [], ['(b)|k<-6,k>6']),
    ('x²+kx+k+3: two positive roots', 0, form(DISC, 'x²+Kx+K+3=0', 4, None), ['-3<k<-2'], [], ['(b)|k<-2,k>6']),
    ('never two positive roots', 0, form(DISC, 'x²+(3-3K)x+(-4K-3)=0', 4, None), ['Never'], ['No value makes all three so'], ['Always']),
    ('x²-6x+k: two positive roots', 0, form(DISC, 'x²-6x+K=0', 4, None), ['0<k<9'], [], []),
    ('no k gives equal roots', 0, form(DISC, 'x²-(2K+2)x+(K-2)=0', 1, None), ['Never'], ['No real value makes it 0'], ['√(11)']),
    ('equal roots', 0, form(DISC, 'x²+Kx+9=0', 1, None), ['k=|-6', 'k=|6'], [], ['Never']),
    ('0 to 360 on Radian', 2, form(TRIG, 'sin(x)=0.5', '0', '360', None, None), ['Worked in radians'], ['Worked in radians, not degrees', 'Settings > Angle > Degree'], [], 1),
    ('0 to 6.28 on Degree', 2, form(TRIG, 'sin(x)=0.5', '0', '6.28', None, None), ['Worked in degrees'], ['Worked in degrees, not radians'], []),
    ('0 to 2pi on Radian', 2, form(TRIG, 'sin(x)=0.5', '0', '2pi', None, None), [], [], ['Worked in', 'For degrees'], 1),
    ('0 to 360 on Degree', 2, form(TRIG, 'sin(x)=0.5', '0', '360', None, None), ['30°, 150°'], [], ['Worked in', 'For radians']),
    ('a model in radians', 2, form(TRIG, 'sin(frac{pix}{180})=0.5', '0', '360', None, None), [], [], ['Worked in', 'For degrees'], 1),
    ('the tangent of root x at 0', 1, form(TAN, 'sqrt{x}', '0', None, None, None), ['Point | (0, 0)', 'Tangent: | x=0', 'Normal: | y=0'], ['dy/dx has no value: the curve is upright there'], ['no point']),
    ('the tangent of root x at 0', 0, form(TAN, 'sqrt{x}', '0', None, None), ['Point | (0, 0)', 'Tangent: | x=0', 'Normal: | y=0'], [], ['no point']),
    ('1/x at 0', 1, form(TAN, 'frac{1}{x}', '0', None, None, None), ['The curve has no point at this x'], [], ['Tangent:']),
    ('1/x at 0', 0, form(TAN, 'frac{1}{x}', '0', None, None), ['The curve has no point at this x'], [], ['Tangent:']),
    ('|x| at 0', 0, form(TAN, 'abs{x}', '0', None, None), ['dy/dx is undefined at this x'], [], ['Tangent:']),
    ('a tangent in T', 0, form(TAN, 'T²+1', '2', None, None), ['Gradient= | 4', 'y=4T-3'], [], ['no point']),
    ('At y not on the curve', 1, form(TAN, 'x^{3}', '2', '7', None, None), ['At y is not used', 'y=12x-16'], ['At y = 7 is not used: the curve has y = 8'], []),
    ('At y on the curve', 1, form(TAN, 'x^{3}', '2', '8', None, None), ['y=12x-16'], [], ['not used']),
    ('A off the circle', 2, form(CIR, None, '(2,3)', '5', '(1,1)', *[None] * 6), ['A is off the circle', '(x-2)²+(y-3)²=25'], ['distance² to the centre = 5, r² = 25'], []),
    ('A off the equation, B on it', 2, form(CIR, 'x²+Y²=25', None, None, '(1,1)', '(3,4)', *[None] * 5), ['A is off the circle'], [], ['B is off']),
    ('A on the circle', 2, form(CIR, None, '(2,3)', '5', '(5,7)', *[None] * 6), [], [], ['is not on']),
    ('p=-1', 2, form(SEQ, 0, '-1', '8', '3', *[None] * 5), ['Periodic order 2'], ['3, 5, 3, 5'], []),
    ('p=-1, every term the same', 2, form(SEQ, 0, '-1', '8', '4', *[None] * 5), ['Limit L= | 4'], ['Every term is the same: 4'], ['Periodic', 'no limit']),
    ('p=2 from its limit', 2, form(SEQ, 0, '2', '-3', '3', *[None] * 5), ['Limit L= | 3'], ['Every term is the same: 3'], ['no limit']),
    ('p=2', 2, form(SEQ, 0, '2', '-3', '4', *[None] * 5), [], ['p=2: no limit'], ['Limit L=']),
    ('three points in a line', 0, form('vectors', '1', '2', '3', '3', '4', '4', '5', '6', '5', None), ['A, B, C are in a straight line'], ['AC = 2 AB: parallel, and both from A'], ['isosceles', 'Area=']),
    ('an isosceles triangle', 0, form('vectors', '0', '0', '0', '3', '4', '0', '5', '0', '0', None), ['ABC is isosceles', 'Area='], [], ['straight line']),
    ('fg is not one-to-one', 0, form('function f', 'frac{2x+3}{x-1}', '1', None, 'x²', 2, None, None), ['fg(x)>2', 'No inverse'], ['it is not one-to-one'], ['fg⁻¹']),
    ('1/x has an inverse', 0, form('function f', 'frac{1}{x}', *[None] * 6), ['f⁻¹(x)='], [], ['No inverse']),
    ('dy/dx=2x is no delay', 1, form('differential eq', 0, None, '2x', '3', '5', *[None] * 7), ['x²-4'], [], ['until', 'y=0 at']),
    ('the sine model, y at t=5', 1, form('sine or', 0, None, None, None, None, '10', '2', '6', None, '12', '5', None, None), [], ['round again and again, every 12'], ['again, every 5']),
    ('the end is a root', 2, cmd('signchange', 'x²-4', '2', '5'), ['it is itself a root'], [], ['Same sign']),
    ('the end is a root, Locate a Root', 2, form('sign change ite', 'x²-4', '2', '5', *[None] * 9), ['Root at 2'], ['x=2 is itself a root'], ['No Sign Change']),
    ('f(x) and y values', 2, ['HOME', 'CATALOG'] + word('trapezium') + ['EXE'] + tok('x²') + ['EXE'] + tok('1,2,3') + ['EXE'] + tok('0') + ['EXE'] + tok('2') + ['EXE'] * 4, ['From the y values: f(x) is not used', 'Estimate= | 4'], [], []),
    ('a sign change', 2, cmd('signchange', 'x²-4', '1', '5'), ['Sign Change'], [], ['itself']),
    ('half an ellipse', 2, cmd('parea', '3cos(T),2sin(T),0,pi'), ['3π'], ['x goes right to left'], [], 1),
    ('under the axis', 2, cmd('parea', 'T,-T²,0,3'), ['9'], ['below the x-axis'], []),
    ('vtri of a line', 2, cmd('vtri', '(1,2,3),(3,4,4),(5,6,5)'), ['0'], ['in a straight line'], ['isosceles']),
    # EDXFIX9: wrong answers of the smaller tools (sit/hunt-small)
    ('a sphere: 4/3 pi R^3', 2, form(RATES, 'frac{4}{3}piR^{3}', 1, '2', '5'), ['dy/dr=', '200π'], ['r = 5: 200π'], []),
    ('V=4 pi R^2, dV/dt', 2, form(RATES, 'V=4piR²', 0, '6', '2'), ['dV/dr=', '8πr', 'dr/dt='], ['dr/dt=(dV/dt)÷(dV/dr)'], ['ERROR']),
    ('y= typed', 2, form(RATES, 'Y=e^{2x}', 1, '3', '0'), ['dy/dt= | 6'], [], []),
    ('a sum keeps its brackets', 2, form(RATES, 'x^{3}-12x', 1, '4', '3'), ['60'], ['dy/dt = (3x²-12)×4 = 12x²-48'], []),
    ('x²-4x has no inverse', 1, form(FG, 6, 'x²-4x', *[None] * 4), ['No inverse'], ['f is not one-to-one: f(1) = f(3) = -3'], ['Domain:']),
    ('x²-4x, x>1', 1, form(FG, 6, 'x²-4x', 'x>1', *[None] * 3), ['No inverse'], ['Two x give the same f(x)'], []),
    ('x²-4x, x>2', 1, form(FG, 6, 'x²-4x', 'x>2', *[None] * 3), ['√(x+4)+2'], [], ['No inverse']),
    ('sin x has no inverse', 1, form(FG, 6, 'sin(x)', *[None] * 4), ['No inverse'], [], []),
    ('f⁻¹(5), f not one-to-one', 1, form(FG, 7, 'x²-4x', 'x>1', None, None, '5'), ['f is not one-to-one'], [], []),
    ('fg⁻¹, g not one-to-one', 1, form(FG, 10, 'sqrt{x-3}', None, 'x²', 'x>-1', None), ['g is not one-to-one'], [], []),
    ('2x+3 over x-1', 1, form(FG, 6, 'frac{2x+3}{x-1}', *[None] * 4), ['x≠2'], [], ['No inverse']),
    ('fg = root(x²-3)', 0, form('function f', 'sqrt{x-3}', None, None, 'x²', 2, None, None), ['Range: fg(x)≥0', 'No inverse'], ['it is not one-to-one'], ['fg⁻¹']),
    ('the sine model, k in pi', 1, form('sine or', 0, '8', '4', 'pi/6', *[None] * 6, '5', None, None), ['Greatest 12 at t=3', 'y=10', 'Worked in radians'], ['There is a π in k'], ['172', '8.18']),
    ('the sine model, k in degrees', 1, form('sine or', 0, '8', '4', '30', *[None] * 6, '1', None, None), ['y=10'], [], ['radians']),
    ('|1/x|>2', 2, solve('abs{frac{1}{x}}>2'), ['{-(1)÷(2)<x<0,0<x<(1)÷(2)}'], [], []),
    ('|(x+1)/(x-2)|>1', 2, solve('abs{frac{x+1}{x-2}}>1'), ['{(1)÷(2)<x<2,x>2}'], [], []),
    ('six roots', 2, solve('abs{frac{3x-1}{x²-2}}>1'), ['<x<-√(2)', '√(2)<x<'], [], ['No Solution']),
    ('a minus either way', 2, solve('abs{frac{-3x+2}{2x+2}}<2'), ['{x<-6,x>-(2)÷(7)}'], [], ['too large']),
    ('k is not 0', 1, form('range of k', 'Y=Kx²', 'Y=2x-3', 0, None, None), ['but | k≠0'], ['{k : k<(1)÷(3), k≠0}'], []),
    ('k is not 0, a piece', 1, form('range of k', 'Kx²+4x+K-3=0', None, 0, None, None), [], ['{k : -1<k<4, k≠0}'], []),
    ('x-A of x³-A²x', 2, form('factor th', 'x^{3}-A²x', 'x-A', None), ['Every value works'], ['True whatever the letter is'], ['No value']),
    ('u3 = 2 for every K', 1, PICK + word('sequence u') + ['DOWN', 'DOWN', 'EXE'] + tok('2') + ['EXE'] + tok('K-U') + 'EXE EXE DOWN EXE 2 EXE NEXTTAB'.split(), ['Every value works'], [], ['No real']),
    ('x=root(2x+5) as printed', 2, cmd('fixed', 'x=sqrt{2x+5}') + 'EXE EXE 2 EXE EXE NEXTTAB'.split(), ['3.43824228'], ['it converges'], ['stops']),
    ('root(x-3) stops', 2, cmd('fixed', 'sqrt{x-3}') + 'EXE EXE 1 EXE EXE NEXTTAB'.split(), [], ['the iteration stops'], ['converges', 'diverges']),
    ('x=root(2x+5) to its quadratic', 2, cmd('showt', 'x=sqrt{2x+5}', 'x²-2x-5=0') + ['NEXTTAB'], ['Shown'], ['Square both sides'], ['Cannot']),
    ('x=root(2x+5), a wrong quadratic', 2, cmd('showt', 'x=sqrt{2x+5}', 'x²-2x+5=0') + ['NEXTTAB'], ['Cannot Reach Form'], [], ['Shown']),
]
got = {}
def go(q): got[q[0], q[1]] = every(q[2], q[1], **({'SIM_RAD': '1'} if len(q) > 6 else {}))
qs = [(q[0], b) + tuple(q[2:]) for q in Qs if ONLY in q[0] for b in ((0, 1) if q[1] == 2 else (q[1],))]
with ThreadPoolExecutor(4) as ex: list(ex.map(go, qs))
for q in qs:
    n, b, ks, ans, lines, never = q[:6]
    a, w = got[n, b]
    n += ' (Edexcel)' if b else ' (AQA)'
    if SHOW: print('=====', n, '\n', a[:900], '\n--\n', w[:1500])
    norm = lambda t: t.lower().replace(' ', '').replace('\n', '')
    a, w = norm(a), norm(w)
    for t in ans: check('%s: %s' % (n, t), norm(t) in a, a)
    for t in lines: check('%s: Working %s' % (n, t), norm(t) in w, w)
    for t in never: check('%s: no %s' % (n, t), norm(t) not in a and norm(t) not in w, 'found')
print('passed %d of %d' % (passed, total))
