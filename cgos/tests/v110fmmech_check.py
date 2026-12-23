#!/usr/bin/env python3
"""V110FMMECH: the answers v110fmmechtest.py expects, worked out again with SymPy from the questions (no simulator here).
tests/v110fmmech_check.py      (needs SymPy, or a venv with it: CG_VENV=folder)
Every line below takes a part of the paper, a string the suite looks for in that part, and the same fact from SymPy."""
import ast, glob, math, os, sys
sys.path += glob.glob(os.path.join(os.environ.get('CG_VENV', os.path.expanduser('~/dev/cg100/venv')), 'lib/python3*/site-packages'))
from sympy import *
import re                                   # (after SymPy, which has its own re)
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v110fmmechtest.py')).read()
WANT = {n: w for n, k, w in next(ast.literal_eval(s.value) for s in ast.parse(src).body if isinstance(s, ast.Assign) and s.targets[0].id == 'Q')}
passed = total = 0
used = set()
def ck(part, text, ok):
    """the suite looks for this text in this part, and SymPy agrees"""
    global passed, total
    total += 1
    used.add((part, text))
    good = text in WANT[part] and bool(ok)
    passed += good
    if not good: print('FAIL', part, text, '' if text in WANT[part] else '(not in the suite)')
def num(part, text, v, d=1e-6):
    """the last number in the text is v"""
    ck(part, text, abs(float(re.findall(r'-?\d+(?:\.\d+)?', text)[-1]) - float(N(v, 20))) < d * max(1, abs(float(N(v)))))
zero = lambda e: simplify(expand(simplify(e))) == 0
g, m, u, v, a, k, e, r, l, t, x, y, h, n, c, H = symbols('g m u v a k e r l t x y h n c H', positive=True)
th = symbols('theta', real=True)
G = Rational(49, 5)
dg = lambda q: float(N(q, 30)) * 180 / math.pi
rad = lambda q: q * pi / 180
def hit(m1, m2, u1, u2, e):
    """the speeds after a direct collision"""
    p, q = symbols('p q')
    s = solve([m1 * u1 + m2 * u2 - m1 * p - m2 * q, q - p - e * (u1 - u2)], [p, q])
    return simplify(s[p]), simplify(s[q])
KE = lambda m, *v: Rational(1, 2) * m * sum(w * w for w in v)
R_ = Rational

# ---- June 2023
num('Jun23 q1', 'Greatest speed=45 m/s', R_(27000, 600)); ck('Jun23 q1', 'Acceleration=1.5 m/s²', R_(27000, 15) - 600 == 800 * R_(3, 2))
E = lambda va, vb: (vb - va) / (6 - 2)
ck('Jun23 q2', 'e=0.8125', E(R_(1, 5), (3 + 4 - R_(1, 10)) / 2) == R_(13, 16)); ck('Jun23 q2', 'e=0.9375', E(-R_(1, 5), (3 + 4 + R_(1, 10)) / 2) == R_(15, 16)); ck('Jun23 q2', 'vB = 3.55', (3 + 4 + R_(1, 10)) / 2 == R_(355, 100))
q = acos(G / 5 / 15); num('Jun23 q3', 'θ=82.49188188', dg(q), 1e-9); ck('Jun23 q3', 'ω=10 rad/s', zero(15 * sin(q) - R_(1, 5) * R_(3, 4) * sin(q) * 100)); num('Jun23 q3', 'KE=5.52896 J', KE(R_(1, 5), R_(3, 4) * sin(q) * 10))
P = {'A': (0, -3), 'B': (4, 0), 'C': (0, 3), 'D': (-4, 0)}      # (AC = 6 up the page, BD = 8)
fx = fy = mo = 0
for (p, q_), F in zip(('AB', 'BC', 'CD', 'DA'), (2, 4, 3, 5)):
    d = (P[q_][0] - P[p][0], P[q_][1] - P[p][1]); X, Y = R_(F * d[0], 5), R_(F * d[1], 5)
    fx += X; fy += Y; mo += (P[p][0] - P['A'][0]) * Y - (P[p][1] - P['A'][1]) * X
ck('Jun23 q4', 'F=1.2 N', fx == 0 and abs(fy) == R_(6, 5)); ck('Jun23 q4', 'up the page, A to C', fy < 0); ck('Jun23 q4', 'G=33.6 N m, clockwise', mo == R_(168, 5))
A, B, C = symbols('A B C')                 # (K M U^2/F^2 is a time, and so is K^2 M^A U^B F^C)
ck('Jun23 q5b', '[k] = MT', Matrix([0, 0, 1]) + 2 * Matrix([1, 1, -2]) - Matrix([1, 0, 0]) - 2 * Matrix([0, 1, -1]) == Matrix([1, 0, -1]))
s = solve([A + C + 2, B + C, -B - 2 * C - 2 - 1], [A, B, C]); ck('Jun23 q5b', 'a = 1', s[A] == 1); ck('Jun23 q5b', 'b = 3', s[B] == 3); ck('Jun23 q5b', 'c = -3', s[C] == -3)
rr = Matrix([2 * t**2 - 12 * t + 6, t**3 + 3 * t**2 - 8 * t]); vv = rr.diff(t); aa = vv.diff(t)
ck('Jun23 q6', 'v=4(t-3)i+(3t²+6t-8)j', vv == Matrix([4 * t - 12, 3 * t**2 + 6 * t - 8])); ck('Jun23 q6', 'a=4i+6(t+1)j', zero(aa[1] - 6 * (t + 1)) and aa[0] == 4)
ck('Jun23 q6', 't=2 s', solve(-4 * vv[0] - vv[1], t) == [2]); num('Jun23 q6', 'Speed then=16.4924225', vv.subs(t, 2).norm()); ck('Jun23 q6', 't=2.3 s', solve(aa.dot(aa) - R_(101, 5)**2, t) == [R_(23, 10)])
d = symbols('d', positive=True); mu = 1 / (2 * sqrt(3))
num('Jun23 q7', 'd=0.375 m', solve(KE(6, R_(7, 4)) - 4 * G * d + 2 * G * d / 2 + mu * 2 * G * cos(pi / 6) * d, d)[0])
f = sqrt(3 * x + 4); Ar = integrate(f, (x, 0, 4)) - (8 - 2 * k); cen = (R_(8 + 0, 3) + k / 3, R_(4, 3))
xb = (integrate(expand(x * f), (x, 0, 4)) - (8 - 2 * k) * cen[0]) / Ar; yb = (integrate(f**2 / 2, (x, 0, 4)) - (8 - 2 * k) * cen[1]) / Ar
ck('Jun23 q8', '(45k²+180k+416)÷(135k+300)', zero(xb - (45 * k**2 + 180 * k + 416) / (135 * k + 300))); ck('Jun23 q8', '(12k+42)÷(9k+20)', zero(yb - (12 * k + 42) / (9 * k + 20))); ck('Jun23 q8', 'No: k=8 is not from 0 to 4', solve(yb - R_(3, 2), k) == [8])
sa, ca = R_(5, 13), R_(12, 13); ua, ub = 16, 12; T = 2 * ub / (10 * ca)
num('Jun23 q9', 't = 2.6', T); num('Jun23 q9', 'Along the slope=6 m/s', ua - 10 * sa * T); num('Jun23 q9', 'At right angles=-12 m/s', ub - 10 * ca * T); num('Jun23 q9', 'Distance=28.6 m', ua * T - 5 * sa * T**2); num('Jun23 q9', 'up to 86.05481377', dg(atan(2) + asin(sa)), 1e-9)
ck('Jun23 q10a', 'u² > 2gr', zero(solve(u * sin(pi / 6) * 2 * u * cos(pi / 6) / g - 2 * r * cos(pi / 6), u)[0]**2 - 2 * g * r))
w = symbols('w', real=True); v2 = u**2 + 2 * g * (r * R_(3, 2) - r * (1 - w)); Rf = m * g * w + m * v2 / r
w0 = solve(Rf - Rf.subs(w, -R_(1, 2)) - 4 * m * g, w)[0]; ck('Jun23 q10b', '(5)÷(6)', w0 == R_(5, 6)); num('Jun23 q10b', 'to the horizontal=56.44269024', 90 - dg(acos(w0)), 1e-9)
S, Pp = symbols('S P'); s_, c_ = sin(th), cos(th)      # (P = F+S, R = 15+S/2, F = R/2; moments about A)
so = solve([Pp - S - (15 + S / 2) / 2, S * 12 * s_ - 15 * (4 * c_ - s_) - S / 2 * 12 * c_ - Pp * 3 * c_], [Pp, S], dict=True)[0]
ck('Jun23 q11', 'p=(95sin θ+40cos θ)÷(16sin θ-13cos θ)', zero(so[Pp] - (95 * s_ + 40 * c_) / (16 * s_ - 13 * c_)))
ck('Jun23 q11', '39.09385889° < θ < 75.96375653°', abs(dg(atan(R_(13, 16))) - 39.09385889) < 1e-7 and abs(dg(atan(4)) - 75.96375653) < 1e-7)
va, vb = hit(m, k * m, u, 0, e); L = KE(m, u) - KE(m, va) - KE(k * m, vb)
ck('Jun23 q12', 'vA=(u(1-ek))÷(k+1)i+vj m/s', zero(va - u * (1 - e * k) / (k + 1))); ck('Jun23 q12', '(v(k+1))÷(u(1-ek))', zero(v / va - v * (k + 1) / (u * (1 - e * k)))); ck('Jun23 q12', '(kmu²(1-e²))÷(2(k+1))', zero(L - k * m * u**2 * (1 - e**2) / (2 * (k + 1))))
E2 = symbols('E2'); ck('Jun23 q12b', '(3k-1)÷(4k)', zero(solve(L.subs(e, sqrt(E2)) - m * u**2 / 8, E2)[0] - (3 * k - 1) / (4 * k))); ck('Jun23 q12b', 'k ≥ (1)÷(3)', solve(3 * k - 1, k) == [R_(1, 3)])
X = (k * n * t - k * sin(n * t) + g * n) / n**3
ck('Jun23 q13', 'n²x=kt+g', zero(X.diff(t, 2) + n**2 * X - k * t - g) and X.subs(t, 0) == g / n**2); ck('Jun23 q13', '(k(1-cos(nt)))÷(n²)', zero(X.diff(t) - k * (1 - cos(n * t)) / n**2)); ck('Jun23 q13', 'y-x+(g)÷(n²)', zero((y + a + g / n**2) - (a + x) - (y - x + g / n**2)))
# ---- June 2024
num('Jun24 q2', 'k=392 N/m', 2 * G / R_(1, 20)); num('Jun24 q2', 'Energy=0.49 J', KE(392, R_(1, 20)))
s = solve([A + C, B - 1, -1 + 2 * C], [A, B, C]); ck('Jun24 q2d', 'y = 1', s[B] == 1 and s[C] == R_(1, 2))
num('Jun24 q3', 'r=0.3090169944', [z for z in Poly(pi / 4 * R_(1, 2) * 1 - pi * x**3 - 2 * x * (pi / 4 - pi * x**2), x).nroots() if 0 < z < 0.49][0], 1e-9)
al = rad(25); AP = R_(3, 2) / sin(al); NN = 3 * G * 2 * cos(al) / AP; F = NN * sin(al); Rn = 3 * G - NN * cos(al)
num('Jun24 q4', 'Force at the peg=15.01447109', NN); num('Jun24 q4', 'Friction F=6.345389671', F); num('Jun24 q4', 'μ ≥ 0.4018', F / Rn, 1e-4)
num('Jun24 q5b', 'Distance=167.7070828 m', (180000 - 103000 - KE(850, 18) + KE(850, 15)) / (850 * G / 40))
rr = Matrix([t**2, t**3 / 6 - 8 * t + 32]); ck('Jun24 q6', 'v=2ti+(t²-16)÷(2)j', zero(rr.diff(t)[1] - (t**2 - 16) / 2) and rr.subs(t, 4) == Matrix([16, R_(32, 3)])); ck('Jun24 q6', '(x^((3)÷(2))-48√(x)+192)÷(6)', zero(rr[1].subs(t, sqrt(x)) - (x**R_(3, 2) - 48 * sqrt(x) + 192) / 6))
f = x**3 - 3 * x**2 + 4; Ar = integrate(f, (x, 0, 2)); xb = integrate(x * f, (x, 0, 2)) / Ar; yb = integrate(f**2 / 2, (x, 0, 2)) / Ar
ck('Jun24 q7a', '(3)÷(5)', xb == R_(3, 5)); ck('Jun24 q7a', '(52)÷(35)', yb == R_(52, 35)); ck('Jun24 q7a', 'Meets it at x=2', f.subs(x, 2) == 0); num('Jun24 q7b', 'Topples at α=21.99112992', dg(atan(xb / yb)), 1e-9)
w2 = R_(4) * G / (3 * R_(2, 5)); e0 = G / w2; A_ = R_(5, 2) / sqrt(w2); vs2 = w2 * (A_**2 - e0**2)
num('Jun24 q8', 'Extension=0.3 m', e0); ck('Jun24 q8', '+(98)÷(3)x=0', w2 == R_(98, 3)); num('Jun24 q8', 'Amplitude=0.4374088826', A_); num('Jun24 q8', 'First slack at t=0.6818983152', (pi + asin(e0 / A_)) / sqrt(w2)); num('Jun24 q8', 'Shortest distance=0.231122449', R_(2, 5) - vs2 / (2 * G))
V2 = 980 * (1 - exp(-x / 50)); ck('Jun24 q9', '(980e^((x)÷(50))-980)÷(e^((x)÷(50)))', zero(V2.diff(x) / 2 - (49 - V2 / 20) / 5)); vv = sqrt(20 * (49 - 5 * R_(209, 25))); num('Jun24 q9', 'v then=12 m/s', vv); xx = solve(V2 - 144, x)[0]; num('Jun24 q9', 'Work against resistance=29.36369852 J', 5 * G * xx - KE(5, 12))
T = R_(5, 14); pb, qb = 14 - G * T, -G * T; pa, qa = hit(2, 8, pb, qb, R_(11, 14)); hh = 14 * T - G * T**2 / 2; tg = lambda v0: (v0 + sqrt(v0**2 + 2 * G * hh)) / G
num('Jun24 q10', 'They meet at t=0.3571428571 s', T); num('Jun24 q10', 'P after=-9.5 m/s', pa); num('Jun24 q10', 'Q after=1.5 m/s', qa); num('Jun24 q10', 'time to the ground=0.3843366491', tg(pa)); num('Jun24 q10', 'time to the ground=1.110288931', tg(qa))
v2 = R_(16, 5)**2 + 2 * g * w / 2; ck('Jun24 q11', 'v²=gcos θ+(256)÷(25)', zero(v2 - g * w - R_(256, 25))); num('Jun24 q11', 'Acceleration along it=9.208987684', G * sin(rad(70)))
w0 = solve(g * w + 2 * v2 - 32, w)[0].subs(g, G); q = acos(w0); vb2 = v2.subs(g, G).subs(w, w0); fall = R_(7, 4) - w0 / 2; T = (-sqrt(vb2) * sin(q) + sqrt(vb2 * sin(q)**2 + 2 * G * fall)) / G
num('Jun24 q11b', 'θ=66.93116523', dg(q), 1e-9); num('Jun24 q11b', 'Speed at the floor=6.673829485', sqrt(vb2 + 2 * G * fall)); num('Jun24 q11b', 'Distance across=0.4587309358', sqrt(vb2) * w0 * T)
ua, p = symbols('ua p'); s = solve([3 * ua + 5 - 5 * p, p - R_(4, 5) * (ua - 1)], [ua, p]); num('Jun24 q12', 'uA=9i m/s', s[ua]); num('Jun24 q12', 'Speed of B=6.630233782', sqrt(s[p]**2 + 3)); num('Jun24 q12', 'B turns through=44.85662962', 60 - dg(atan(sqrt(3) / s[p])), 1e-8)
T, D = 4 * G, symbols('D'); s = solve([T * cos(th) + D * sin(th) - 2 * G, T * sin(th) - D * cos(th) - 2 * h * tan(th) * R_(14, 5)**2], [D, h], dict=True)[0]
ck('Jun24 q13', '4hsin²θ+5cos²θ=10cos θ', zero((4 * s[h] * sin(th)**2 + 5 * cos(th)**2 - 10 * cos(th)))); ck('Jun24 q13', 'Greatest depth in contact=1.25 m', (4 * h * R_(3, 4) + R_(5, 4) - 5).subs(h, R_(5, 4)) == 0)
# ---- June 2025
num('Jun25 q1', "Pull's angle=42.40530898", dg(acos((KE(3, R_(3, 2)) + 100) / 140)), 1e-9)
s = solve([-14 + 8 + k, d * (9 + k) - 21 - 4 + 2 * k], [k, d], dict=True)[0]; ck('Jun25 q2', 'k=6', s[k] == 6); num('Jun25 q2', 'd=0.8666666667', s[d])
vv = Matrix([4 * sin(2 * t), 2 * cos(t) + 3, 6]); ck('Jun25 q3', 'v=4sin(2t)i+(2cos(t)+3)j+6k', vv.diff(t) == Matrix([8 * cos(2 * t), -2 * sin(t), 0]) and vv.subs(t, 0) == Matrix([0, 5, 6])); ck('Jun25 q3', 'Speed=8 m/s', vv.subs(t, pi / 3).norm() == 8); ck('Jun25 q3', 'a=8cos(2t)i-2sin(t)j', 4 * vv.diff(t) == Matrix([32 * cos(2 * t), -8 * sin(t), 0]))
T = 3 * G * 2 * cos(rad(50)) / 4; num('Jun25 q4', 'Tension=9.448977862', T); num('Jun25 q4', 'Total force at A=24.42356346', sqrt((T * sin(rad(50)))**2 + (3 * G - T * cos(rad(50)))**2))
s = solve([A - C, B - 2 * C, -B - 1 + 3 * C], [A, B, C]); ck('Jun25 q5d', 'b = 2', s == {A: 1, B: 2, C: 1})
ck('Jun25 q5e', 'Dimensionally consistent', Matrix([1, 0, 0]) + 2 * Matrix([0, 1, -1]) - Matrix([1, 2, -3]) == Matrix([0, 0, 1]))
num('Jun25 q6', 'F2=2.3297g', 4 * sin(rad(35)) / sin(rad(100)), 1e-5); num('Jun25 q6', 'F3=3.68116g', 4 * sin(rad(65)) / sin(rad(100)), 1e-5)
va = R_(24 + 18 - 30, 4); ck('Jun25 q7a', 'vA=3 m/s', va == 3); num('Jun25 q7a', 'e=0.6666666667', R_(2, 3)); ck('Jun25 q7a', 'Energy lost=6 J', KE(4, 6) + KE(6, 3) - KE(4, 3) - KE(6, 5) == 6)
va, vb = hit(6, 2, 5, 0, R_(3, 5)); ck('Jun25 q7b', 'vB=6 m/s', vb == 6 and va == 3); ck('Jun25 q7b', 'Impulse=12 N s', 2 * vb == 12); ck('Jun25 q7b', 'Energy lost=12 J', KE(6, 5) - KE(6, va) - KE(2, vb) == 12)
T = symbols('T', positive=True); ck('Jun25 q8', '=-(4π²)÷(T²)x', zero(diff(a * sin(2 * pi * t / T), t, 2) + 4 * pi**2 / T**2 * a * sin(2 * pi * t / T))); ck('Jun25 q8', 'T ≥ 2π√((a)÷(g))', zero(solve(g - a * 4 * pi**2 / T**2, T)[0] - 2 * pi * sqrt(a / g)))
w2 = simplify(4 * pi**2 / (4 * pi * sqrt(a / g))**2); lo, hi = m * (g - a * w2), m * (g + a * w2); ck('Jun25 q8c', '(3gm)÷(4)', zero(lo - 3 * g * m / 4)); ck('Jun25 q8c', '(5gm)÷(4)', zero(hi - 5 * g * m / 4)); ck('Jun25 q8c', '5:3', simplify(hi / lo) == R_(5, 3))
xb = integrate(x * cos(x), (x, 0, pi / 2)) / integrate(cos(x), (x, 0, pi / 2)); ck('Jun25 q9', '(π-2)÷(2)', zero(xb - pi / 2 + 1)); num('Jun25 q9b', 'Topples at α=60.28243418', dg(atan(1 / xb)), 1e-9); num('Jun25 q9b', 'Slides at α=21.80140949', dg(atan(R_(2, 5))), 1e-9)
w2 = g * (1 + sin(th)) / (R_(3, 2) * sin(th)); ck('Jun25 q10', 'ω² > (4g)÷(3)', zero(w2.subs(th, pi / 2) - 4 * g / 3)); ck('Jun25 q10', 'θ=30', zero(w2.subs(th, pi / 6) - 2 * g)); ck('Jun25 q10', 'Tension=(4√(3)g)÷(3) N', zero(2 * g / cos(pi / 6) - 4 * sqrt(3) * g / 3))
va, vb = hit(1, 1, 8, 0, R_(3, 5)); ck('Jun25 q11', 'vA=6i+1.6j m/s', va == R_(8, 5)); num('Jun25 q11', 'A turns through=38.19868518', dg(atan2(8, 6) - atan2(va, 6)), 1e-9)
z = symbols('z', positive=True); el = 4 * m * g * z**2 / (2 * a); V2 = 2 / m * (KE(m, 2 * sqrt(g * a)) + m * g * (a + z) - el)
ck('Jun25 q12', 'v²=(10agh-4gh²)÷(a)', zero(V2.subs(z, h - a) - (10 * a * g * h - 4 * g * h**2) / a)); ck('Jun25 q12', '(5a)÷(2)', a + solve(V2, z)[0] == 5 * a / 2); ck('Jun25 q12', '(5√(ag))÷(2)', zero(V2.subs(z, solve(V2.diff(z), z)[0]) - 25 * a * g / 4)); ck('Jun25 q12', '(3a)÷(2)', a + solve(KE(m, 2 * sqrt(g * a)) - m * g * (a + z) - el, z)[0] == 3 * a / 2)
vv = 2 * g * r + 2 * g * r * (1 - w); dn = expand(vv / r * w + g * (1 - w**2)); ck('Jun25 q14', 'a=g+4gcos θ-3gcos θ²', zero(dn - g * (1 + 4 * w - 3 * w**2))); w0 = solve(dn.diff(w), w)[0]; ck('Jun25 q14', 'cos θ=(2)÷(3) there', w0 == R_(2, 3)); ck('Jun25 q14', 'Force there=2gm N', zero((m * vv / r - m * g * w).subs(w, w0) - 2 * m * g))
# ---- Y431, June 2025
num('Minor Jun25 q1a', 'vB=5.8 m/s', 11 - R_(26, 5)); va, vb = hit(m, n, 3, -8, 1); ck('Minor Jun25 q1a', 'Energy lost=0 J', zero(KE(m, 3) + KE(n, 8) - KE(m, va) - KE(n, vb)))
vd = R_(4, 5) * R_(9, 2) - R_(1, 5); num('Minor Jun25 q1c', 'vB = 3.4', vd); num('Minor Jun25 q1c', 'mB=15.4 kg', R_(7, 2) * (R_(32, 5) + R_(1, 5)) / (vd - R_(19, 10)))
ck('Minor Jun25 q2b', 'Dimensionally consistent', Matrix([1, 1, -2]) - Matrix([0, 1, 0]) == Matrix([1, 2, -2]) - Matrix([0, 2, 0]))
s = solve([A + C, B - 3 * C - 1, -2 * A - 2 * B], [A, B, C]); ck('Minor Jun25 q2c', 'L:  1 = b-3c', s == {A: R_(1, 2), B: -R_(1, 2), C: -R_(1, 2)})
num('Minor Jun25 q3a', 'Work done by it=1029 J', 30 * G * R_(7, 2)); num('Minor Jun25 q3b', 'Power=161.1987246 W', 206 * R_(4, 5) * cos(rad(12))); num('Minor Jun25 q3c', 'v=3 m/s', sqrt((1029 - 894) / R_(15)))
num('Minor Jun25 q4b', 'Slides first: w > 13.2', 22 * R_(3, 5)); d_ = (9 * Matrix([0, 30, 20]) + 5 * Matrix([50, 30, 20]) + 6 * Matrix([50, 0, 0])) / 20
ck('Minor Jun25 q5', '(55)÷(2)', d_ == Matrix([R_(55, 2), 21, 14])); num('Minor Jun25 q5', 'x-direction with vertical=42.54498773', dg(acos(d_[0] / d_.norm())), 1e-9)
b_ = Matrix([4 + R_(35, 50), R_(70, 50)]); a_ = Matrix([4 - R_(35, 70), -1]); num('Minor Jun25 q6', 'Speed=4.904079934', b_.norm()); num('Minor Jun25 q6', 'Change in energy=201.25 J', KE(50, *b_) - KE(50, 4)); num('Minor Jun25 q6b', 'Change in energy=-96.25 J', KE(70, *a_) - KE(70, 4))
# ---- the older papers
ck('Jun19 couple', 'A couple: the total force is 0, so k = 3', -4 + 1 + 3 == 0 and 2 - 2 == 0); ck('Jun19 couple', 'Total = -6', 3 * 2 - 4 * 3 == -6)
xb = (20 * R_(5, 2) + 2 * (5 + R_(1, 3))) / 22; ck('Jun19 hung', '(91a)÷(33)', xb == R_(91, 33)); num('Jun19 hung', '54.048°', dg(atan(xb / 2)), 1e-4)
s = solve([R_(1, 5) * ua + R_(3, 5) * p - R_(1, 5) * -4 - R_(3, 5) * 2, 6 - (ua - p) / 2], [ua, p]); ck('Jun19 oblique', 'uA=9.5i+2j', s[ua] == R_(19, 2)); ck('Jun19 oblique', 'uB=-2.5i+3j', s[p] == -R_(5, 2)); num('Jun19 oblique', 'Impulse=2.7 N s', R_(3, 5) * (2 - s[p]))
T, S = symbols('T S'); om = symbols('omega', positive=True); s = solve([T * cos(th) - S * sin(th) - m * g, T * sin(th) + S * cos(th) - m * r * om**2], [T, S]); ck('Jun19 two strings', '(gsin(θ))÷(rcos(θ))', zero(simplify(s[S].subs(om, sqrt(g * sin(th) / (r * cos(th)))))))
W_ = 800 * G * sin(rad(5)); num('Jun19 power', 'Greatest speed=17.44225365', 25000 / (750 + W_)); num('Jun19 power', 'Speed at the end=15.15235674', sqrt(49 + 2 * (25000 * R_(52, 5) - (750 + W_) * 131) / 800))
V2 = 2 * G * (3 + z) - 75 * z**2 / 3 / R_(1, 2); num('Nov20 dropped', 'Greatest extension=1.298005445 m', solve(V2, z)[0]); num('Nov20 dropped', 'Greatest speed=7.792355228 m/s', sqrt(V2.subs(z, solve(V2.diff(z), z)[0])))
u0 = sqrt(2 * G * R_(392, 5)); s = solve(u0 / G + 2 * u0 / G * e / (1 - e) - 6, e)[0]; num('Nov20 bounces', 'e=0.2', s); num('Nov20 bounces', 'Speed after=7.84 m/s', s * u0)
w2 = 3 * m * g / (m * 6 * a); e0 = (g / 2) / w2; ck('Nov20 slope spring', '√(2)a√((g)÷(a))', zero((2 * a)**2 * w2 - 2 * a**2 * g / a)); ck('Nov20 slope spring', '(9a)÷(2)', zero(6 * a - w2 * (4 * a**2 - e0**2) / g - 9 * a / 2))
ck('Nov20 wire', 'Right round: u² ≥ 4ag', zero(KE(m, u) - m * g * 2 * a - KE(m, sqrt(u**2 - 4 * a * g)))); num('Nov21 floor', 'Force=115 N', R_(1, 4) * (5 + R_(21, 5)) / R_(1, 50)); num('Nov21 floor', 'Contact force with weight=117.45 N', 115 + G / 4); num('Nov21 floor', 'Energy lost=0.92 J', KE(R_(1, 4), 5) - KE(R_(1, 4), R_(21, 5)))
sa = 25 / (G * R_(9, 5)) - 1; num('Nov21 greatest range', 'α=24.66005336', dg(asin(sa)), 1e-9); num('Nov21 greatest range', 'θ=32.66997332', 45 - dg(asin(sa)) / 2, 1e-9)
fx, fy = 4 * cos(rad(320)), 7 + 4 * sin(rad(320)); num('Jun22 three forces', 'F3=5.385526331 N', sqrt(fx**2 + fy**2)); num('Jun22 three forces', 'to the horizontal=55.32189337', dg(atan(fy / fx)), 1e-9)
num('Jun22 pendulum', 'Tension=1.25 N', R_(1, 10) * R_(1, 2) * 25); num('Jun22 pendulum', 'θ=38.37171515', dg(acos(G / (R_(1, 2) * 25))), 1e-9)
va, vb = hit(2, 3, 2, -1, e); ck('Jun22 e a letter', '(1-9e)÷(5)', zero(va - (1 - 9 * e) / 5)); ck('Jun22 e a letter', '(27(1-e²))÷(5)', zero(KE(2, 2) + KE(3, 1) - KE(2, va) - KE(3, vb) - 27 * (1 - e**2) / 5)); ck('Jun22 e a letter', 'A goes back when (1)÷(9) < e ≤ 1', solve(va, e) == [R_(1, 9)]); num('Jun22 e a letter', 'Joined: v=0.2 m/s', va.subs(e, 0))
ck('Jun22 loop', 'Right round: h ≥ (5r)÷(2)', solve(2 * g * (h - 2 * r) / r - g, h) == [5 * r / 2])
X = 5 * exp(-2 * t) * sin(14 * t) / 56; ck('Jun22 damped', '(5e^(-2t)sin(14t))÷(56)', zero(X.diff(t, 2) + 4 * X.diff(t) + 200 * X) and X.diff(t).subs(t, 0) == R_(5, 4) and R_(27, 2) / R_(9, 20) / R_(3, 20) == 200); num('Jun22 damped', 'Greatest x=0.07206811256 m', X.subs(t, atan(7) / 14))
v2 = 25 - 2 * G * R_(1, 2) * (1 + R_(1, 2)); num('angle from the upward vertical', 'v=3.209361307', sqrt(v2)); num('angle from the upward vertical', 'R=4.71 N', R_(3, 10) * v2 * 2 - R_(3, 10) * G / 2)
T = G / 2 / (cos(pi / 6) - cos(pi / 3)); rr = R_(6, 5) / (cot(pi / 6) + cot(pi / 3)); num('ring, two slopes', 'r=0.5196152423', rr); num('ring, two slopes', 'Tension=13.38704896', T); num('ring, two slopes', 'ω=8.389689163', sqrt(T * (R_(1, 2) + sqrt(3) / 2) / (rr / 2)))
E0 = KE(R_(1, 2), 8); num('thrown up again', 'Greatest extension=0.996 m', [z_ for z_ in solve(E0 + G / 2 * (R_(4, 5) + x) - 25 * x**2, x) if z_ > 0][0]); num('thrown up again', 'Greatest height above=1.404 m', R_(4, 5) + [z_ for z_ in solve(E0 - G / 2 * (R_(4, 5) + x) - 25 * x**2, x) if z_ > 0][0])
q = rad(67.58964366); num("pull's angle, rough slope", "Pull's angle=67.58964366", 67.58964366 + 1e3 * (600 * cos(q) - 98 * 5 * sin(rad(20)) - R_(1, 5) * (98 * cos(rad(20)) - 120 * sin(q)) * 5 - 80) * 1e-6)
vv = Matrix([3 * t**2 + 2, -4 * t - 1, 2 * t + 1]); ck('3D motion', 'v=(3t²+2)i-(4t+1)j+(2t+1)k', vv.diff(t) == Matrix([6 * t, -4, 2]) and vv.subs(t, 0) == Matrix([2, -1, 1]))
# ---- the Y421 specimen paper
I_ = 15 * Matrix([1, 2, -2]) / 3; ck('Spec q2', 'v=3i+7j-2k m/s', Matrix([2, 5, 0]) + I_ / 5 == Matrix([3, 7, -2]))
T = R_(294, 10) * R_(3, 10) / R_(7, 10); num('Spec q3ii', 'm=1.542857143 kg', 2 * T * R_(6, 10) / G)
ck('Spec q4iii', 'u=(√(ag))÷(2)', zero(m * g * R_(3, 4) - m * (a * g / 4 + 2 * g * a * R_(1, 4)) / a))
T = R_(27, 100) * G / (R_(4, 5) - R_(5, 13)); num('Spec q5', 'Tension=6.37 N', T); num('Spec q5', 'v=6.566582064 m/s', sqrt(T * (R_(3, 5) + R_(12, 13)) * R_(12, 10) / R_(27, 100)))
F_ = 90 * (1 + x) * tan(rad(20)); num('Spec q7', 'The worst is x = 8: F = 294.82', F_.subs(x, 8), 1e-4); num('Spec q7', 'μ ≥ 0.32757', F_.subs(x, 8) / 900, 1e-4)
W_ = 80000 - KE(6000, 3) + KE(6000, R_(5, 2)); num('Spec q8ii', 'W = 71750', W_); num('Spec q8ii', 'R = 71750÷27.5 = 2609.1', W_ / R_(55, 2), 1e-4)
a_ = (R_(13, 4)**2 - 9) / 200; num('Spec q8iii', 'a = 0.0078125', a_); num('Spec q8iii', '4986.9×3.25 = 16207', (2000 + 6000 * G / 20 + 6000 * a_) * R_(13, 4), 1e-4)
va, vb = hit(m, m, v, -v / 2, R_(1, 2)); num('Spec q9', '% of KE lost=42.1875 %', 100 * simplify((KE(m, v) + KE(m, v / 2) - KE(m, va) - KE(m, vb)) / (2 * KE(m, v))))
num('Spec q10', 'T1=7.8 s', 2 * 65 * R_(3, 5) / 10); num('Spec q10', 'Distance along = 52×13 = 676', 65 * R_(4, 5) * R_(78, 10) / (1 - R_(2, 5)))
K_ = 2 * 28**2 / G; ck('Spec q12', 'Greatest range=80 m', K_ / 2 == 80 and zero(discriminant(t**2 - K_ / x * t + K_ * y / x**2 + 1, t) - 4 * K_ / x**2 * (40 - x**2 / 160 - y)))
s = sorted(solve(10 - 60 * t + R_(3600, 160) * (1 + t**2), t)); num('point to hit', 'α=37.08866308 °', dg(atan(s[0])), 1e-9); num('point to hit', 'or α=62.37365913 °', dg(atan(s[1])), 1e-9)
X_ = symbols('X'); q_ = x**2 * t**2 - 180 * x * t + x**2 - 180 * h; ck('Jun25 q13', 'x²tan²α-180xtan α+(x²-180h) = 0', zero((-h - (x * t - 10 * x**2 * (1 + t**2) / 1800)) * 180 - q_))
ck('Jun25 q13', 'Greatest: x²=180h+8100', zero(discriminant(q_, t) - 4 * x**2 * (180 * h + 8100 - x**2))); num('landing below', 'Greatest x=97.97958971 m', sqrt(6400 + 3200))
num('least speed', 'Least U=26.34598125 m/s', sqrt(G * (10 + sqrt(3700)))); yy = x * tan(pi / 6) - G * x**2 / (2 * 625 * cos(pi / 6)**2)
num('path at a given angle', 'Range=55.23121198 m', max(solve(yy, x))); num('path at a given angle', 'Height there=7.36567205 m', yy.subs(x, 20))
t0 = sqrt(4 / G); num('dropped, bouncing until it stops', 'First fall: t=0.638876565 s', t0); num('dropped, bouncing until it stops', 'Stops bouncing after=1.916629695 s', t0 * (1 + 2 * R_(1, 2) / (1 - R_(1, 2))))
print('passed %d of %d' % (passed, total))
