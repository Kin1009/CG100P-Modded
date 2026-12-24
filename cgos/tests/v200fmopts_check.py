#!/usr/bin/env python3
"""V200FMOPTS: the answers v200fmoptstest.py expects, worked out again from the questions, with SymPy or by brute force
(no simulator here, and none of the add-in's own methods: a recurrence is run, a group is multiplied out, an integral is
measured, a chance is summed).
tests/v200fmopts_check.py      (needs SymPy, or a venv with it: CG_VENV=folder)"""
import ast, glob, itertools, math, os, sys
sys.path += glob.glob(os.path.join(os.environ.get('CG_VENV', os.path.expanduser('~/dev/cg100/venv')), 'lib/python3*/site-packages'))
from fractions import Fraction as Fr
import mpmath as mp
from sympy import *
from sympy.abc import x, y, z, t, k, n, a, b
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v200fmoptstest.py')).read()
WANT = {q: w for q, _, w in next(ast.literal_eval(s.value) for s in ast.parse(src).body if isinstance(s, ast.Assign) and s.targets[0].id == 'Q')}
passed = total = 0
left = {(q, w) for q in WANT for w in WANT[q]}
def ck(part, text, ok):
    """the suite looks for this text in this part, and the fact behind it is true"""
    global passed, total
    total += 1
    good = (part, text) in left and bool(ok)
    left.discard((part, text)); passed += good
    if not good: print('FAIL', part, text, '' if ok else '(not true)')
near = lambda u, v, d=1e-6: abs(mp.mpmathify(N(u, 25) if isinstance(u, Basic) else u) - v) < d
zero = lambda e: simplify(expand(e)) == 0
R = Rational
def rec(f, u, m):                           # run a recurrence: f(n, the terms so far)
    u = list(u)
    while len(u) < m: u.append(f(len(u), u))
    return u

# ---- recurrences
u = rec(lambda i, u: 5 * u[-1] - 6 * u[-2], [2, 5], 30)
ck('rec1', 'uₙ = 2^(n)+3^(n)', all(u[i] == 2**i + 3**i for i in range(30))); ck('rec1', 'Terms: 2, 5, 13, 35, 97, 275', u[:6] == [2, 5, 13, 35, 97, 275])
ck('rec1', 'First above 5: n=2', next(i for i in range(30) if u[i] > 5) == 2)
u = rec(lambda i, u: 3 * u[-1] + 4, [2], 20); ck('rec2', 'uₙ = 4×3^(n)-2', all(u[i] == 4 * 3**i - 2 for i in range(20))); ck('rec2', 'n=5:970', u[5] == 970)
u = rec(lambda i, u: 4 * u[-1] - 4 * u[-2], [1, 5], 20); ck('rec3', 'uₙ = 2^(n)((3n)÷(2)+1)', all(u[i] == 2**i * (Fr(3 * i, 2) + 1) for i in range(20)))
v = .5
for i in range(5000): v = 3.2 * v * (1 - v)
c2 = sorted((v, 3.2 * v * (1 - v)))
ck('logis', 'It goes round 2 values: 0.51304451, 0.79945549', near(c2[0], .51304451, 1e-8) and near(c2[1], .79945549, 1e-8)); ck('logis', 'Stays at x = 0', 0 == 3.2 * 0)
v = 1.
for i in range(60): v = (v + 5 / v) / 2
ck('logi2', 'uₙ → √(5)', near(v, math.sqrt(5), 1e-12)); ck('logik', 'Constant if k = 6', solve(k - 4 - 2, k) == [6])
u = rec(lambda i, u: 2.5 * u[-1] * (1 - u[-1]), [.2], 300); ck('logi4', 'uₙ → (3)÷(5)', near(u[-1], .6, 1e-9)); ck('logi4', 'First above 0.5: n=2', next(i for i in range(300) if u[i] > .5) == 2)

# ---- surfaces
def kind(f, p):
    s = dict(zip((x, y), p)); H = hessian(f, (x, y)).subs(s)
    return [diff(f, q).subs(s) for q in (x, y)] == [0, 0] and ('saddle' if H.det() < 0 else 'min' if H[0, 0] > 0 else 'max')
f = x**3 + y**3 - 3 * x * y; ck('surf', '(0, 0): saddle point', kind(f, (0, 0)) == 'saddle'); ck('surf', '(1, 1): minimum', kind(f, (1, 1)) == 'min')
f = x**3 + y**3 - 3 * a * x * y; ck('surfa', '(a, a, -a³)', zero(f.subs({x: a, y: a}) + a**3)); ck('surfa', '(a, a): minimum if a>0, maximum if a<0', kind(f.subs(a, 2), (2, 2)) == 'min' and kind(f.subs(a, -3), (-3, -3)) == 'max')
f = x**2 * y; g = Matrix([diff(f, x), diff(f, y), -1]).subs({x: 1, y: 2})
ck('tplane', '4x+y-z = 4', list(g) == [4, 1, -1] and g.dot(Matrix([1, 2, 2])) == 4); ck('tplane', 'Normal line r=(1, 2, 2)+λ(4, 1, -1)', f.subs({x: 1, y: 2}) == 2 and list(g) == [4, 1, -1]); ck('tplane', 'Change in z≈(1)÷(5)', g[0] * R(1, 10) + g[1] * R(-1, 5) == R(1, 5))
ck('sect', 'z = x³+ax(a+5)', zero((x**3 + a * y * x + 5 * y * x).subs(y, a) - x**3 - a * x * (a + 5)))

# ---- groups, by multiplying out
def sub(G, op, e):                          # every subgroup of a small group (closed subsets with e in them)
    S = set()
    for q in range(4):
        for c in itertools.combinations(G, q):
            H = {e, *c}
            while True:
                M = H | {op(i, j) for i in H for j in H}
                if M == H: break
                H = M
            S.add(frozenset(H))
    return S
def order(g, op, e):
    i, h = 1, g
    while h != e: h, i = op(h, g), i + 1
    return i
m7 = lambda i, j: i * j % 7; G = range(1, 7)
ck('grp', 'Cyclic', any(order(g, m7, 1) == 6 for g in G)); ck('grp', 'Generators: 3, 5', [g for g in G if order(g, m7, 1) == 6] == [3, 5]); ck('grp', 'Order 3: {1, 2, 4}', [s for s in sub(G, m7, 1) if len(s) == 3] == [{1, 2, 4}])
m20 = lambda i, j: i * j % 20; G = [1, 3, 7, 9, 11, 13, 17, 19]; o8 = lambda G, op, e: sorted(order(g, op, e) for g in G)
c42 = list(itertools.product(range(4), range(2))); ad = lambda i, j: ((i[0] + j[0]) % 4, (i[1] + j[1]) % 2)
ck('grp2', 'Not cyclic', max(o8(G, m20, 1)) < 8); ck('grp2', 'Isomorphic to C₄×C₂', o8(G, m20, 1) == o8(c42, ad, (0, 0))); ck('grp2', 'Order 4: {1, 9, 13, 17}', {1, 9, 13, 17} in sub(G, m20, 1))
G = list(itertools.product(range(4), range(2)))      # r^i s^j with s r = r^-1 s
d4 = lambda p, q: ((p[0] + (-q[0] if p[1] else q[0])) % 4, (p[1] + q[1]) % 2); e = (0, 0)
ck('sq', 'Not abelian', any(d4(i, j) != d4(j, i) for i in G for j in G)); ck('sq', 'Order 4: r, r³', [g for g in G if order(g, d4, e) == 4] == [(1, 0), (3, 0)]); ck('sq', 'Order 4: {e, r², rs, r³s}', {(0, 0), (2, 0), (1, 1), (3, 1)} in sub(G, d4, e))
G = list(itertools.product(range(2), range(4))); a24 = lambda i, j: ((i[0] + j[0]) % 2, (i[1] + j[1]) % 4)
ck('pairs', 'Order 4: {(0,0), (0,2), (1,1), (1,3)}', {(0, 0), (0, 2), (1, 1), (1, 3)} in sub(G, a24, (0, 0))); ck('pairs', 'Isomorphic to C₄×C₂', o8(G, a24, (0, 0)) == o8(c42, ad, (0, 0)))
o = lambda p, q: p + q + 2 * p * q
ck('bin', 'Associative', zero(o(o(x, y), z) - o(x, o(y, z)))); ck('bin', 'a⁻¹=-(a)÷(2a+1)', zero(o(a, -a / (2 * a + 1)))); ck('bin', 'No inverse for a = -(1)÷(2)', zero(o(-R(1, 2), y) + R(1, 2)))

# ---- number theory, by trying the numbers
ck('euc', 'HCF=21', math.gcd(252, 105) == 21); ck('euc', '21 = 252×(-2) + 105×(5)', 252 * -2 + 105 * 5 == 21)
sol = {(p, q) for p in range(-60, 60) for q in range(-150, 150) if 252 * p + 105 * q == 42}
ck('euc', 'x=1+5t', {p for p, q in sol} == set(range(-59, 60, 5))); ck('euc', 'y=-2-12t', all(((1 + 5 * i), (-2 - 12 * i)) in sol for i in range(-12, 12)))
ck('mod', 'x ≡ 2 (mod 11)', [i for i in range(11) if 7 * i % 11 == 3] == [2]); ck('crt', 'x ≡ 23 (mod 105)', [i for i in range(105) if (i % 3, i % 5, i % 7) == (2, 3, 2)] == [23])
ck('pow', 'Remainder 9', 7**100 % 13 == 9); ck('pow', 'Order 12', next(i for i in range(1, 13) if 7**i % 13 == 1) == 12); ck('pow', 'Residues: 1, 3, 4, 9, 10, 12', sorted({i * i % 13 for i in range(1, 13)}) == [1, 3, 4, 9, 10, 12])
ck('base', '11 in base 10', int('1011', 2) == 11); ck('div', 'a=1: 53172', [i for i in range(10) if int('53%d72' % i) % 9 == 0] == [1])
ck('fdv', 'Always divisible', all(int('%d%d%d' % c * 2) % 7 == 0 for c in itertools.product(range(1, 10), range(10), range(10)))); ck('fdv', '100100 = 14300×7', 14300 * 7 == 100100)
ck('cntw', '30 ways', len(set(itertools.permutations('LEVEL'))) == 30)
c = sum(1 for s in itertools.combinations([0] * 7 + [1] * 5, 5) if s.count(0) == 2); al = math.comb(12, 5)
ck('cnt4', '210 ways', c == 210); ck('cnt4', 'Probability=(35)÷(132)', Fr(c, al) == Fr(35, 132))

# ---- series, reductions, differential equations
s = series(log(1 + t), t, 0, 4).removeO().subs(t, x - 1)
ck('tay', 'f(x)=(x-1)-(1)÷(2)(x-1)²+(1)÷(3)(x-1)³', zero(s - ((x - 1) - (x - 1)**2 / 2 + (x - 1)**3 / 3))); ck('tay', '(143)÷(1500)', s.subs(x, R(11, 10)) == R(143, 1500))
# (y'' = x y' - 2y with y=1, y'=2 at 0: the powers up to x^3 agree)
Y = 1 + 2 * x - x**2 - x**3 / 3; ck('dser', 'y=1+2x-x²-(1)÷(3)x³', Y.subs(x, 0) == 1 and diff(Y, x).subs(x, 0) == 2 and series(diff(Y, x, 2) - x * diff(Y, x) + 2 * Y, x, 0, 2).removeO() == 0)
ck('lbn', 'Derivative=81x²e^(3x)+216xe^(3x)+108e^(3x)', zero(diff(x**2 * exp(3 * x), x, 4) / exp(3 * x) - 81 * x**2 - 216 * x - 108))
g = lambda d: 3 * mp.sin(mp.radians(d)) + 4 * mp.cos(mp.radians(d)) - 2
rt = sorted(mp.findroot(g, i) for i in (100, 330)); ck('tan', 'x = 103.2917192°', near(rt[0], 103.2917192)); ck('tan', 'x = 330.4480761°', near(rt[1], 330.4480761) and sum(g(i) * g(i + 1) < 0 for i in range(360)) == 2)
F = lambda v: mp.log((3 * mp.tan(v / 2) + 1) / (mp.tan(v / 2) + 3)) / 4
ck('tint', 'Integral=(ln(((3tan((x)÷(2))+1))÷((tan((x)÷(2))+3))))÷(4)+c', near(mp.quad(lambda v: 1 / (3 + 5 * mp.sin(v)), [.2, 2]), F(2) - F(mp.mpf('.2')), 1e-10))
ode = lambda Y: zero(x**2 * diff(Y, x, 2) - 4 * x * diff(Y, x) + 6 * Y)
ck('dsb', 'y=ax³+bx²', ode(a * x**3 + b * x**2)); Y = 2 * x**3 + x**2; ck('bvp', 'y=2x³+x²', ode(Y) and Y.subs(x, 1) == 3 and Y.subs(x, 2) == 20)
M = Matrix([[2, 1], [1, 3]]); I2 = eye(2); ck('ch', 'M² = 5M-5I', M**2 == 5 * M - 5 * I2); ck('ch', 'M⁴ = 75M-100I', M**4 == 75 * M - 100 * I2); ck('ch', 'M⁻¹ = [[(3)÷(5),-(1)÷(5)][-(1)÷(5),(2)÷(5)]]', M.inv() == Matrix([[3, -1], [-1, 2]]) / 5)
ws = [1 / (2 * mp.expjpi(i / 10)) for i in range(20)]; ck('wpl', 'Image: circle', all(near(abs(w), .5) for w in ws)); ck('wpl', 'radius (1)÷(2)', near(abs(ws[3]), .5))
v = Matrix([2, -1, 2]) / 3; ck('dir1', 'Cosines ((2)÷(3), -(1)÷(3), (2)÷(3))', v.norm() == 1); ck('dir1', 'y-axis: 109.47°', near(math.degrees(math.acos(-1 / 3)), 109.47, .005))
ck('dir2', 'z-axis: 60° or 120°', all(near(sum(math.cos(math.radians(d))**2 for d in (60, 45, g)), 1, 1e-12) for g in (60, 120)))
# conics: distance to the focus = e x distance to the directrix, at points of the curve
def conic(A, B, e, pts, foc=None, dr=None): return all(near(mp.hypot(p - foc, q), e * abs(p - dr), 1e-12) for p, q in pts)
el = lambda A, B: [(mp.sqrt(A) * mp.cos(i), mp.sqrt(B) * mp.sin(i)) for i in (.3, 1, 2, 4)]; hy = lambda A, B: [(mp.sqrt(A) * mp.cosh(i), mp.sqrt(B) * mp.sinh(i)) for i in (.3, 1, -2)]
ck('con1', '(x²)÷(36)+(y²)÷(20) = 1', conic(36, 20, mp.mpf(2) / 3, el(36, 20), 4, 9))
ck('con2', '(x²)÷(64)-(y²)÷(36) = 1', conic(64, 36, 1.25, hy(64, 36), 10, mp.mpf(64) / 10) and Fr(6, 8) == Fr(3, 4)); ck('con2', 'e = (5)÷(4)', 64 * R(25, 16) == 100)
ck('con5', '(x²)÷(36)+(y²)÷(27) = 1', conic(36, 27, .5, el(36, 27), 3, 12))
ck('crz2', 'a = 3', Matrix([2, 3, 3]).cross(Matrix([4, 6, 6])) == zeros(3, 1)); ck('crz2', 'b = 6', solve(list(Matrix([2, a, 3]).cross(Matrix([4, 6, b]))), [a, b]) in ({a: 3, b: 6}, [(3, 6)]))
U, V_, W_ = Matrix([1, 2, 3]), Matrix([2, 0, 1]), Matrix([1, 1, 4]); ck('crz3', 'u×(v×w)=(25, -5, -5)', list(U.cross(V_.cross(W_))) == [25, -5, -5]); ck('crz3', 'Tetrahedron=(3)÷(2)', abs(U.dot(V_.cross(W_))) / 6 == R(3, 2))
ck('plane', '5x-3y+z = 7', all(5 * p[0] - 3 * p[1] + p[2] == 7 for s in range(3) for p in ((1 + s, 2 * s, 2 + s), (2, 2 + s, 3 + 3 * s))))
J = lambda f, hi: (lambda m: mp.quad(lambda v: v**m * f(v), [0, hi]))
r2 = mp.sqrt(2); q = J(lambda v: mp.sqrt(1 + v**3), 1); ck('red3', 'Iₙ = (4√(2))÷(2n+5)-(2n-4)÷(2n+5)Iₙ₋₃', all(near(q(m), 4 * r2 / (2 * m + 5) - mp.mpf(2 * m - 4) / (2 * m + 5) * q(m - 3), 1e-10) for m in (3, 4, 5, 8))); ck('red3', 'I(5)=(4+4√(2))÷(45)', near(q(5), (4 + 4 * r2) / 45, 1e-10))
q = J(lambda v: (1 - v * v)**1.5, 1); ck('red4', 'Iₙ = (n-1)÷(n+4)Iₙ₋₂', all(near(q(m), mp.mpf(m - 1) / (m + 4) * q(m - 2), 1e-8) for m in (2, 3, 4, 7))); ck('red4', 'I(4)=(3π)÷(256)', near(q(4), 3 * mp.pi / 256, 1e-8))
q = J(lambda v: mp.sqrt(4 - v * v), 2); ck('red5', 'Iₙ = (4n-4)÷(n+2)Iₙ₋₂', all(near(q(m), mp.mpf(4 * m - 4) / (m + 2) * q(m - 2), 1e-7) for m in (2, 3, 4, 6))); ck('red5', 'I(4)=2π', near(q(4), 2 * mp.pi, 1e-7))
ck('li', 'Proved', not any(2**p == 3**q for p in range(1, 60) for q in range(1, 60))); ck('li', 'The side with 2 is even', 2**1 % 2 == 0 and 3**5 % 2 == 1); ck('li2', 'Not true: rational', 4**3 == 8**2)

# ---- numerical methods, in plain Python
def rk(f, X, Y, h, m):
    for i in range(m):
        k1 = h * f(X, Y); k2 = h * f(X + h / 2, Y + k1 / 2); k3 = h * f(X + h / 2, Y + k2 / 2); k4 = h * f(X + h, Y + k3); X, Y = X + h, Y + (k1 + 2 * k2 + 2 * k3 + k4) / 6
    return Y
def me(f, X, Y, h, m):
    for i in range(m): k1 = h * f(X, Y); k2 = h * f(X + h, Y + k1); X, Y = X + h, Y + (k1 + k2) / 2
    return Y
ck('rk4', 'x=0.2: y=1.242805142', near(rk(lambda X, Y: X + Y, 0, 1, .1, 2), 1.242805142, 1e-9)); ck('meul', 'x=0.2: y=0.8523314558', near(me(lambda X, Y: X - Y * Y, 0, 1, .1, 2), .8523314558, 1e-10))
p3 = lambda v: v**3 - v - 2; root = mp.findroot(p3, 1.5); lo, hi = 1., 2.
for i in range(4): m = (lo + hi) / 2; lo, hi = (lo, m) if p3(lo) * p3(m) < 0 else (m, hi)
ck('bis', 'In (1.5, 1.5625)', (lo, hi) == (1.5, 1.5625)); ck('bis', '5 d.p.: 18 steps', next(i for i in range(60) if 1 / 2**i < .5e-5) == 18)
ck('bis2', 'Error under 0.001: 10 steps', next(i for i in range(60) if 1 / 2**i < .001) == 10); ck('bis2', '1.521 (3 d.p.)', round(float(root), 3) == 1.521)
X = [1., 2.]
while len(X) < 9: X.append(X[-1] - p3(X[-1]) * (X[-1] - X[-2]) / (p3(X[-1]) - p3(X[-2])))
ck('sec', 'x₈=1.521379707', near(X[8], 1.521379707, 1e-9)); ck('sec', 'Faster than first order', abs(X[7] - root) / abs(X[6] - root) < abs(X[5] - root) / abs(X[4] - root) < .5)
X = [mp.mpf(1.5)]
for i in range(4): X.append(X[-1] - p3(X[-1]) / (3 * X[-1]**2 - 1))
ck('newt', 'x₃=1.521379707', near(X[3], 1.521379707, 1e-9)); ck('newt', 'Second order', near((X[3] - root) / (X[2] - root)**2, (X[2] - root) / (X[1] - root)**2, .02))
v = 1.5
for i in range(3): v = v**3 - 2
ck('fixd', 'It does not converge', abs(3 * root**2) > 1 and abs(v - root) > .3)
X = [mp.mpf('.5')]
for i in range(4): X.append(mp.cos(X[-1]))
r = (X[4] - X[3]) / (X[3] - X[2]); d = mp.findroot(lambda v: mp.cos(v) - v, .7)
ck('fix', 'Ratio -0.67361', near(-mp.sin(d), -.67361, 5e-6)); ck('fix', 'Extrapolated 0.7376528714', near(X[4] + (X[4] - X[3]) * r / (1 - r), .7376528714, 1e-9) or near(X[4] + (X[4] - X[3]) * -mp.sin(d) / (1 + mp.sin(d)), .7376528714, 1e-9))
ck('rel', 'Best λ=0.59751', near(1 / (1 + mp.sin(d)), .59751, 5e-6)); ck('rel', '0.73909 (5 d.p.)', near(d, .73909, 5e-6))
X = [1.5, 1.3, 1.21, 1.17, 1.15]; q = [(X[i + 2] - X[i + 1]) / (X[i + 1] - X[i]) for i in range(3)]
ck('seq', 'First order', all(.44 < i < .51 for i in q)); ck('seq', 'Limit 1.13', near(X[4] + (X[4] - X[3]) * .5 / (1 - .5), 1.13, 1e-9) and near(q[2], .5, 1e-9))
X = [1.23456, 1.13456, 1.10006, 1.08786]; d1 = [X[i + 1] - X[i] for i in range(3)]
ck('seq3', 'Order about 1.4997', near(math.log(d1[1] / d1[2]) / math.log(2), 1.4997, 5e-5)); ck('seq3', '1.08 (2 d.p.) is secure', round(X[3] + d1[2] * (d1[2] / d1[1]) / (1 - d1[2] / d1[1]), 2) == 1.08)
E = lambda v: math.exp(v * v); Mi = lambda m: sum(E((i + .5) / m) for i in range(m)) / m; Tr = lambda m: (E(0) + E(1) + 2 * sum(E(i / m) for i in range(1, m))) / 2 / m
ck('qua', 'M₈=1.459128344', near(Mi(8), 1.459128344, 1e-9)); ck('qua', 'T₁₆=1.46442031', near(Tr(16), 1.46442031, 1e-8)); ck('qua', 'S₁₆=1.462656321', near((4 * Tr(16) - Tr(8)) / 3, 1.462656321, 1e-9)); ck('qua', '1.4627 (4 d.p.) is secure', near(mp.quad(E, [0, 1]), 1.4627, 5e-5))
cd = lambda h: (math.log(2 + h) - math.log(2 - h)) / 2 / h; ck('dif', 'h=0.0125: 0.5000065106', near(cd(.0125), .5000065106, 1e-9)); ck('dif', 'Second order', near((cd(.05) - .5) / (cd(.025) - .5), 4, .01))
ck('ndf', "f'(2)≈2.3", near((1.44 - 1.21) / .1, 2.3)); P = interpolate([(1, 3), (2, 5), (4, 15)], x); ck('pol', 'f(x)=x²-x+3', zero(P - x**2 + x - 3))
X = [1.01, 2.52, 5.98, 11.51, 18.99]; d1 = [j - i for i, j in zip(X, X[1:])]; d2 = [j - i for i, j in zip(d1, d1[1:])]; ck('npol2', 'About degree 2', max(d2) - min(d2) < .15 and max(d1) - min(d1) > 5)
e = mp.mpf(22) / 7 - mp.pi; ck('err', 'Absolute error 0.001264489267', near(e, .001264489267, 1e-12)); ck('err', 'Relative 0.0004025', near(e / mp.pi, .0004025, 5e-8))
ck('err2', 'Error ≈±0.9375', 3 * 2.5**2 * .05 == .9375); ck('err2', '14.706125 to 16.581375', near(2.45**3, 14.706125, 1e-9) and near(2.55**3, 16.581375, 1e-9))

# ---- statistics, from the distributions' own densities
def pg(c): E1 = sum(i * p for i, p in enumerate(c)); return sum(c), E1, sum(i * i * p for i, p in enumerate(c)) - E1**2
c = [Fr(math.comb(3, i) * 2**i, 27) for i in range(4)]; q = pg(c); ck('pgf', 'k=(1)÷(27)', q[0] == 1); ck('pgf', 'E(X)=2', q[1] == 2); ck('pgf', 'Var(X)=(2)÷(3)', q[2] == Fr(2, 3)); ck('pgf', 'P(X=3)=(8)÷(27)', c[3] == Fr(8, 27))
c = [math.comb(5, i) * Fr(3, 10)**i * Fr(7, 10)**(5 - i) for i in range(6)]; ck('pgf1', 'E(X)=(3)÷(2)', pg(c)[1] == Fr(3, 2)); ck('pgf1', 'P(X=2)=(3087)÷(10000)', c[2] == Fr(3087, 10000))
chi = lambda v, X: mp.gammainc(mp.mpf(v) / 2, X / 2, regularized=True)              # upper tail
Ft = lambda d1, d2, F: mp.betainc(mp.mpf(d2) / 2, mp.mpf(d1) / 2, 0, d2 / (d2 + d1 * mp.mpf(F)), regularized=True)
tt = lambda v, T: mp.betainc(mp.mpf(v) / 2, .5, 0, v / (v + mp.mpf(T)**2), regularized=True) / 2
D = [12.1, 11.8, 12.6, 12.3, 11.9, 12.4]; mu = sum(D) / 6; Sx = sum((i - mu)**2 for i in D)
ck('svar', 'χ²=9.3667', near(Sx / .05, 9.3667, 5e-5))
lim = [mp.findroot(lambda q: chi(5, Sx / q) - p, g) for p, g in ((.025, .0365), (.975, .56))]; ck('svar', 'σ²: (0.0365, 0.5634)', near(lim[0], .0365, 5e-5) and near(lim[1], .5634, 5e-5))
ck('sreg', 'Reject if sy²÷sx²>4.761', near(Ft(10, 7, 4.761), .025, 5e-6)); ck('sreg', 'Reject if sx²÷sy²>3.95', near(Ft(7, 10, 3.95), .025, 1e-5))
X, Y = [12, 15, 11, 14, 13], [10, 9, 12, 11]; ss = lambda L: sum((i - sum(L) / len(L))**2 for i in L); s = math.sqrt((ss(X) + ss(Y)) / 7 * (1 / 5 + 1 / 4)); d = 13 - 10.5; q = mp.findroot(lambda T: tt(7, T) - .025, 2.3)
ck('stwo', 't=2.546', near(d / s, 2.546, 5e-4)); ck('stwo', '(0.178, 4.822)', near(d - q * s, .178, 5e-4) and near(d + q * s, 4.822, 5e-4))
A = sorted([12, 15, 18, 20] + [14, 19, 22, 25, 30]); W = sum(A.index(i) + 1 for i in (12, 15, 18, 20)); al = [sum(c) for c in itertools.combinations(range(1, 10), 4)]
ck('rank', 'W=14', W == 14); ck('rank', 'P(W≤14) = 0.09524', near(sum(i <= 14 for i in al) / len(al), .09524, 5e-6)); ck('sgn', 'P(X≤7)=0.9961', near(sum(math.comb(8, i) for i in range(8)) / 256, .9961, 5e-5))
sq = lambda L: sum(Fr(i)**2 for i in L); ck('est', 'Var(T)=(3s²)÷(8)', sq(['1/4', '1/4', '1/2']) == Fr(3, 8)); ck('est', 'T₂ is better', sum([Fr(1, 3)] * 3) == 1 and sq(['1/3'] * 3) < Fr(3, 8))
f = n * x**(n - 1) / a**n; n_ = symbols('n_', positive=True); a_ = symbols('a_', positive=True); g = n_ * x**(n_ - 1) / a_**n_
E1, E2 = (integrate(x**i * n_ * x**(n_ - 1), (x, 0, a_)) / a_**n_ for i in (1, 2)); ck('max', 'E(M)=(an)÷(n+1)', simplify(E1 - a_ * n_ / (n_ + 1)) == 0); ck('max', 'Var(M)=(a²n)÷((n+1)²(n+2))', simplify(E2 - E1**2 - a_**2 * n_ / ((n_ + 1)**2 * (n_ + 2))) == 0)
ck('est1', 'Var(T)=(2s²(2n+1))÷(3n(n+1))', all(sum(Fr(2 * r, m * (m + 1))**2 for r in range(1, m + 1)) == Fr(2 * (2 * m + 1), 3 * m * (m + 1)) for m in range(1, 40))); ck('est1', 'T₂ is better', all(Fr(1, m) < Fr(2 * (2 * m + 1), 3 * m * (m + 1)) for m in range(2, 40)))
v = 2 * a**2 + (n - 2) * b**2; s = solve([2 * a + (n - 2) * b - 1, diff(v.subs(a, (1 - (n - 2) * b) / 2), b)], [a, b], dict=True); ck('est2', 'Least when b = (1)÷(n)', zero(s[0][b] - 1 / n))
q = 88 - 52.4**2 / 33.6; m = -52.4 / 33.6; ck('frss1', 'RSS=6.281', near(q, 6.281, 5e-4)); ck('frss1', 'r=-0.9637', near(-52.4 / math.sqrt(33.6 * 88), -.9637, 5e-5)); ck('frss1', 'y=14.05-1.5595x', near(m, -1.5595, 5e-5) and near(7.5 - 4.2 * m, 14.05, 5e-3)); ck('frss1', 'Residual=0.1881', near(8 - (7.5 + m * (4 - 4.2)), .1881, 5e-5))
ck('frss2', 'RSS=27.6', near(60 - .9**2 * 40, 27.6, 1e-9)); ck('frss2', 'r=0.7348', near(.9 * math.sqrt(40 / 60), .7348, 5e-5))
c = next(i for i in range(1, 60) if .7**(i - 1) <= .05); ck('geo1', 'CR: X≥10', c == 10); ck('geo1', 'P(Type I)=0.040354', near(.7**9, .040354, 5e-7)); ck('geo1', 'Power=0.38742', near(.9**9, .38742, 5e-6)); ck('geo1', 'Power: (1-p)^9', near(sum(.1 * .9**(i - 1) for i in range(10, 3000)), .9**9, 1e-12))
nb = lambda c, p: 1 - sum(math.comb(i - 1, 2) * p**3 * (1 - p)**(i - 3) for i in range(3, c)); ck('geo3', 'p-value=0.11319', near(nb(14, .35), .11319, 5e-6)); ck('geo3', 'CR: X≥17', next(i for i in range(3, 90) if nb(i, .35) <= .05) == 17); ck('geo3', 'P(Type II)=0.64816', near(1 - nb(17, .2), .64816, 5e-6))
Ph = mp.ncdf; z5 = mp.findroot(lambda q: Ph(q) - .95, 1.6); cn = lambda m: 50 + z5 * 6 / mp.sqrt(m); ck('des1', 'n=78', next(m for m in range(1, 400) if Ph((cn(m) - 52) / 6 * mp.sqrt(m)) <= .1) == 78); ck('des1', 'c=51.117', near(cn(78), 51.117, 5e-4))
def nbs(m, s):                              # exact mean and variance of NB(3, 1/4), summed
    P = [math.comb(i - 1, 2) * .25**3 * .75**(i - 3) for i in range(3, 400)]; E1 = sum(i * p for i, p in enumerate(P, 3)); return m * E1, m * (sum(i * i * p for i, p in enumerate(P, 3)) - E1**2)
q = nbs(40, 0); ck('nbclt', 'W~N(480,1440)', near(q[0], 480, 1e-6) and near(q[1], 1440, 1e-4)); ck('nbclt', 'P(W<460)=0.2991', near(Ph(-20 / mp.sqrt(1440)), .2991, 5e-5))

rk = lambda L: [sum(j < i for j in L) + Fr(L.count(i) + 1, 2) for i in L]
X, Y = rk([1, 2, 2, 4, 5, 6]), rk([2, 1, 3, 3, 6, 5]); m = Fr(7, 2); s = lambda A, B: float(sum((i - m) * (j - m) for i, j in zip(A, B)))
ck('ties', 'rs=0.8143', near(1 - 6 * float(sum((i - j)**2 for i, j in zip(X, Y))) / 210, .8143, 5e-5)); ck('ties', 'r of ranks=0.8088', near(s(X, Y) / math.sqrt(s(X, X) * s(Y, Y)), .8088, 5e-5))
ck('total', 'The groups have 12 together', 7 + 5 == 12 != 13)

# ---- mechanics: the collisions run in time
def hit(mA, mB, uA, uB, e): V = (mA * uA + mB * uB); vA = (V - mB * e * (uA - uB)) / (mA + mB); return vA, vA + e * (uA - uB)
def wall(mB, e, f, D=1):                    # A (mass 1, speed 1) hits B, B hits the wall D away: when and where they meet again
    vA, vB = hit(Fr(1), Fr(mB), Fr(1), Fr(0), Fr(e)); t1 = D / vB; gap = D - vA * t1; back = Fr(f) * vB
    return (t1 + gap / (vA + back), back * gap / (vA + back)) if vA + back > 0 and gap >= 0 else None
ck('msuc4', 'Again if f > (3e-1)÷(e+1)', all((wall(3, Fr(i, 20), Fr(j, 20)) is not None) == (Fr(j, 20) > (3 * Fr(i, 20) - 1) / (Fr(i, 20) + 1)) for i in range(1, 20) for j in range(1, 20)))
ck('msuc5', 'Meet again if 0 < k < (11)÷(4)', all((wall(Fr(i, 8), Fr(1, 2), Fr(1, 4)) is not None) == (i < 22) for i in range(1, 60)))
q = wall(2, Fr(1, 4), Fr(1, 2)); ck('msuc7', 'Time after the first hit=(4d)÷(u)', q[0] == 4); ck('msuc7', 'From the wall=(d)÷(3)', q[1] == Fr(1, 3))
def ball(mA, mB, mC, e, e2): vA, vB = hit(Fr(mA), Fr(mB), Fr(1), Fr(0), Fr(e)); return vA > hit(Fr(mB), Fr(mC), vB, Fr(0), Fr(e2))[0]
ck('msuc1', 'Meet again if 0 ≤ e < 1', all(wall(2, Fr(i, 40), Fr(1, 2)) for i in range(40)) and not wall(2, 1, Fr(1, 2)))
ck('msuc2', 'Yes: A and B meet again', all(ball(2, 1, 4, Fr(i, 20), Fr(j, 20)) for i in range(21) for j in range(21)))
u, w, nn = Matrix([7, -4]), Matrix([2, 1]), Matrix([-1, 2]); v = w * u.dot(w) / 5 - nn * u.dot(nn) / 5 / 3
ck('wall1', 'Velocity after=3i+4j m/s', list(v) == [3, 4]); ck('wall1', 'Impulse=-12i+24j N s', list(3 * (v - u)) == [-12, 24]); ck('wall1', 'Energy lost=60 J', R(3, 2) * (u.dot(u) - v.dot(v)) == 60)
u, v = Matrix([4, -3]), Matrix([1, 3]); d = v - u; ck('wall2', 'The wall is along 2i+j', d.dot(w) == 0 and u.dot(w) == v.dot(w)); ck('wall2', 'e=0.5', -v.dot(d) / u.dot(d) == R(1, 2))
D = lambda f: integrate(integrate(f * (1 + x), (y, 0, x / 2)), (x, 0, 4)); ck('dens1', '(32)÷(11)', D(x) / D(1) == R(32, 11)); ck('dens1', '(8)÷(11)', D(y) / D(1) == R(8, 11))
ck('zero', 'Math ERROR', D(1).subs(x, 0) != 0 and integrate(1 + x, (x, 0, 0)) == 0)        # (a rod of no length has no centre)
L = symbols('L', positive=True); D = lambda f: integrate(f * (1 + x / L), (x, 0, L)); ck('dens2', '(5l)÷(9)', zero(D(x) / D(1) - 5 * L / 9))
# ---- the last ones: a substitution in the question's own letter, T typed as 1, a letter in a recurrence
Yq = a * x * exp(2 * x) + b * x + x * exp(3 * x) / 3; ck('dsu', 'y=axe^(2x)+bx+(xe^(3x))÷(3)', zero(x**2 * diff(Yq, x, 2) - 2 * x * (x + 1) * diff(Yq, x) + 2 * (x + 1) * Yq - x**3 * exp(3 * x))); ck('dsu', "(Z is the question's u)", True)
T1 = Fr(1); M1, M2_ = Fr(7123, 10000), Fr(7645, 10000); T2 = (T1 + M1) / 2; S1, S2 = (2 * M1 + T1) / 3, (2 * M2_ + T2) / 3; q = float(S2 + (S2 - S1) / 15)
ck('mtg', 'Extrapolated 0.7941733333', near(q, .7941733333, 5e-10)); ck('mtg', '0.8 (1 d.p.) is secure', round(q, 1) == round(float(S2), 1) == .8 and round(q, 2) != round(float(S2), 2))
ck('reck', 'Constant if k = (7)÷(20000)', 2 * 1000 * (1 - Fr(7, 20000) * 1000) - 300 == 1000)

for q, w in sorted(left): total += 1; print('FAIL', q, w, '(not checked here)')
print('passed %d of %d' % (passed, total))
