#!/usr/bin/env python3
"""V110FMSTATS: the answers v110fmstatstest.py expects, worked out again from the questions with SymPy and mpmath (no
simulator here).    tests/v110fmstats_check.py      (needs SymPy, or a venv with it: CG_VENV=folder)
Every line below takes a part of the paper, a string the suite looks for in that part, and the same number from mpmath."""
import ast, glob, os, sys
sys.path += glob.glob(os.path.join(os.environ.get('CG_VENV', os.path.expanduser('~/dev/cg100/venv')), 'lib/python3*/site-packages'))
from mpmath import mp, mpf, sqrt, erf, erfinv, betainc, gammainc, findroot, binomial, exp, factorial, quad, log
import sympy as sp
mp.dps = 30
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v110fmstatstest.py')).read()
WANT = {n: w for n, k, w in next(ast.literal_eval(s.value) for s in ast.parse(src).body if isinstance(s, ast.Assign) and s.targets[0].id == 'Q')}
passed = total = 0
def ck(part, text, value, shown=None):
    """the suite looks for this text in this part; value is a truth, or the number the text (or shown) must be, rounded"""
    global passed, total
    total += 1
    here = any(text in w for w in WANT[part])
    if shown is None: good = bool(value)
    else:
        d = len(shown.split('.')[1]) if '.' in shown else 0
        good = shown in text and abs(mpf(value) - mpf(shown)) <= mpf(10) ** -d * mpf('0.5000001')
    passed += here and good
    if not (here and good): print('FAIL', part, text, '' if here else '(not in the suite)', value)
S = lambda L: sum(mpf(str(v)) for v in L)
Phi = lambda z: (1 + erf(z / sqrt(2))) / 2
def normal(m, v, lo=None, hi=None): return (Phi((hi - m) / sqrt(v)) if hi is not None else 1) - (Phi((lo - m) / sqrt(v)) if lo is not None else 0)
B = lambda n, p, k: binomial(n, k) * mpf(p) ** k * (1 - mpf(p)) ** (n - k)
Po = lambda m, k: exp(-mpf(m)) * mpf(m) ** k / factorial(k)
def tcdf(t, d):
    u = betainc(mpf(d) / 2, mpf(1) / 2, 0, d / (d + mpf(t) ** 2), regularized=True) / 2
    return 1 - u if t > 0 else u
tcrit = lambda tail, d: findroot(lambda t: 1 - tcdf(t, d) - mpf(tail), 2)
chi = lambda tail, d: findroot(lambda x: gammainc(mpf(d) / 2, x / 2, regularized=True) - mpf(tail), d + 3)
def rcrit(tail, n): t = tcrit(tail, n - 2); return t / sqrt(n - 2 + t * t)
def ci(m, s, n, z, lohi): return m + lohi * z * mpf(s) / sqrt(n)
z95, z90 = sqrt(2) * erfinv(mpf('0.95')), sqrt(2) * erfinv(mpf('0.9'))
f = lambda s: mpf(str(s))
def sums(n, sx, sy, sxx, syy, sxy): return f(sxy) - f(sx) * f(sy) / n, f(sxx) - f(sx) ** 2 / n, f(syy) - f(sy) ** 2 / n
def table(T):
    r, c, N = [sum(q) for q in T], [sum(q) for q in zip(*T)], sum(map(sum, T))
    E = [[mpf(a) * b / N for b in c] for a in r]
    return E, [[(o - e) ** 2 / e for o, e in zip(p, q)] for p, q in zip(T, E)]
def ranks(L): s = sorted(L); return [s.index(v) + 1 for v in L]

# ---- Y422 June 2023
p = mpf(1) / 1296
P = 'Jun23 q1b_q1c'; m = 10000 * p; ck(P, 'Mean = np = 10000×0.0007716 = 7.716', m, '7.716'); ck(P, 'P(X=10) = 0.091865', Po(m, 10), '0.091865'); ck(P, '= 0.15696', 1 - sum(Po(m, k) for k in range(11)), '0.15696')
P = 'Jun23 q1d'; q = 1 - (1 - p) ** 20; ck(P, '= 0.015319', q, '0.015319'); ck(P, 'P(Y≤2) = 0.95865', sum(B(50, q, k) for k in range(3)), '0.95865')
ck('Jun23 q2', 'x = 5: y = 961.7', f('-10.26') * 5 + 1013, '961.7'); ck('Jun23 q2', 'x = -4: y = 1054.04', f('-10.26') * -4 + 1013, '1054.04')
P = 'Jun23 q3a'; ck(P, '0.45^3 = 0.091125', f('.45') ** 3, '0.091125'); ck(P, '= 1.8182', 1 / f('.55'), '1.8182'); ck(P, '= 1.4876', f('.45') / f('.55') ** 2, '1.4876')
ck('Jun23 q3c', 'P(X=5) = 0.022553', f('.45') ** 4 * f('.55'), '0.022553'); ck('Jun23 q3d', 'P(X=10) = 0.11702', B(9, '.55', 4) * f('.55'), '0.11702'); ck('Jun23 q3d', '0.21276', B(9, '.55', 4), '0.21276')
x = sp.symbols('x', positive=True); ck('Jun23 q3e', 'p = 0.48 or p = 0.52', sorted(sp.solve(x * (1 - x) - sp.Rational(2496, 10000), x)) == [sp.Rational(48, 100), sp.Rational(52, 100)])
v = f('.03') ** 2
ck('Jun23 q4a', 'P(W<31) = 0.004204', normal(f('31.25'), 10 * v, None, 31), '0.004204'); ck('Jun23 q4b', 'P(W<31) = 0.2023', normal(f('31.25'), 100 * v, None, 31), '0.2023')
ck('Jun23 q4c', 'P(W>9.4) = 0.1728', normal(f('9.351'), 3 * v, f('9.4')), '0.1728'); ck('Jun23 q4d', 'P(D<0) = 0.2755', normal(f('.08'), 20 * v, None, 0), '0.2755')
P = 'Jun23 q5a'; s = sqrt((15065 - mpf(765) ** 2 / 40) / 39); ck(P, '3.3373', s, '3.3373'); ck(P, '18.0908', ci(mpf(765) / 40, s, 40, z95, -1), '18.0908'); ck(P, '20.1592', ci(mpf(765) / 40, s, 40, z95, 1), '20.1592')
ck('Jun23 q5d', '19.2523', f('19.68') - f('.4277'), '19.2523'); ck('Jun23 q5d', '20.1077', f('19.68') + f('.4277'), '20.1077')
P = 'Jun23 q6b'; a, b, c = sums(20, '342.1', '273.65', '5989.53', '3919.53', '4713.62'); ck(P, '= 0.2112', a / sqrt(b * c), '0.2112'); ck(P, 'Critical value 0.4438', rcrit(.025, 20), '0.4438')
P = 'Jun23 q7'; L = [f(t) for t in '1.087 1.171 1.047 .846 .909 1.052 1.042 .893 1.021 1.085 1.096 .931'.split()]; m = S(L) / 12; s = sqrt(sum((t - m) ** 2 for t in L) / 11)
ck(P, '= 0.098108', s, '0.098108'); ck(P, '= 0.5296', (m - 1) / (s / sqrt(12)), '0.5296'); ck(P, '1.796', tcrit(.05, 11), '1.796')
P = 'Jun23 q8a'; ck(P, '= 0.42', 2 * f('.3') * f('.7'), '0.42'); ck(P, 'P(x̄>26) = 0.06067', normal(25, 5 * mpf(100) / 12 / 100, 26), '0.06067'); ck(P, '0.41667', 5 * mpf(100) / 1200, '0.41667')
P = 'Jun23 q9a'; E, X2 = table([[12, 11], [157, 70]]); ck(P, '15.548', E[0][0], '15.548'); ck(P, '0.8096', X2[0][0], '0.8096'); ck(P, '1.6893', X2[0][1], '1.6893'); ck(P, '= 2.7521', sum(map(sum, X2)), '2.7521'); ck(P, 'critical value 3.841', chi(.05, 1), '3.841')
P = 'Jun23 q10'; a, t = sp.symbols('a t'); g = sp.Rational(4, 15) * (a / t**2 + 3 * t**2 - sp.Rational(7, 2)); a0 = sp.solve(sp.integrate(g, (t, 1, 2)) - 1, a)[0]; ck(P, 'a = (1)÷(2)', a0 == sp.Rational(1, 2))
F = sp.lambdify(x, sp.integrate(g.subs(a, a0), (t, 1, x)), 'mpmath'); ck(P, 'm = 1.7373', findroot(lambda u: F(u) - .5, 1.7), '1.7373'); ck(P, 'F(1.735) = 0.4965', F(f('1.735')), '0.4965'); ck(P, 'F(1.745) = 0.5119', F(f('1.745')), '0.5119')

# ---- Y422 June 2024
P = 'Jun24 q1'; pr = [f(t) for t in '.05 .1 .25 .3 .15 .1 .05'.split()]; m = sum(k * q for k, q in enumerate(pr)); v = sum(k * k * q for k, q in enumerate(pr)) - m * m
ck(P, '= 2450', 500 * m + 1000, '2450'); ck(P, '= 522500', 250000 * v, '522500')
ck('Jun24 q2', 'P(X=1) = 0.25116', Po('.36', 1), '0.25116'); ck('Jun24 q2', '= 0.05116', 1 - Po('.36', 0) - Po('.36', 1), '0.05116'); ck('Jun24 q2c', '= 0.15552', sum(Po('7.2', k) for k in range(5)), '0.15552')
v = f('3.1') ** 2 + f('2.4') ** 2 + f('2.2') ** 2; ck('Jun24 q3c', '20.21', v, '20.21'); ck('Jun24 q3c', 'P(D<0) = 0.588', normal(-1, v, None, 0), '0.588'); ck('Jun24 q3d', 'P(W<90) = 0.06783', normal(93, v / 5, None, 90), '0.06783')
ck('Jun24 q4', '1250a = 1', sp.integrate(a * t, (t, 0, 50)) == 1250 * a); ck('Jun24 q4', '(= 35.355)', 25 * sqrt(2), '35.355')
P = 'Jun24 q5d'; ck(P, '-0.0771807', ci(f('.586'), '2.14', 40, z95, -1), '-0.0771807'); ck(P, '1.24918', ci(f('.586'), '2.14', 40, z95, 1), '1.24918')
P = 'Jun24 q6'; d2 = sum((i - j) ** 2 for i, j in zip(ranks([22, 29, 36, 39, 53, 57, 60, 71, 76, 82]), ranks([38, 46, 42, 49, 37, 47, 36, 33, 34, 24]))); ck(P, 'Σd² = 284', d2 == 284); ck(P, '= -0.7212', 1 - mpf(6 * d2) / 990, '-0.7212')
L = [f(t) for t in '6.20 10.72 11.42 16.32 15.33 10.56 8.83 9.21 7.78 14.32'.split()]; m = S(L) / 10; s = sqrt(sum((t - m) ** 2 for t in L) / 9)
ck('Jun24 q7', '= 1.585', (m - f('9.4')) / (s / sqrt(10)), '1.585'); ck('Jun24 q7', '2.262', tcrit(.025, 9), '2.262')
D = [t - f('9.4') for t in L]; R = ranks([abs(t) for t in D]); ck('Jun24 q7e', '= 40', sum(r for r, t in zip(R, D) if t > 0) == 40); ck('Jun24 q7e', 'T = 15', sum(r for r, t in zip(R, D) if t < 0) == 15)
W = [1]                                     # (Wilcoxon, n = 10: how many of the 1024 sign choices give each total)
for r in range(1, 11): W = [(W[k] if k < len(W) else 0) + (W[k - r] if 0 <= k - r < len(W) else 0) for k in range(len(W) + r)]
ck('Jun24 q7e', 'Critical value 8', sum(W[:9]) / 1024 <= .025 < sum(W[:10]) / 1024)
a1, b1, c1 = sums(11, '652.5', 5067, '41987.35', 2456813, '315928.2'); ck('Jun24 q8b', '4.6806x', a1 / b1, '4.6806'); ck('Jun24 q8b', '182.99', mpf(5067) / 11 - a1 / b1 * f('652.5') / 11, '182.99')
ck('Jun24 q8d', 'y = 370.214', f('4.6806') * 40 + f('182.99'), '370.214'); ck('Jun24 q8d', 'y = 697.856', f('4.6806') * 110 + f('182.99'), '697.856')
P = 'Jun24 q9'; E, X2 = table([[2, 21, 19], [13, 47, 18]]); ck(P, '23.8', E[0][1], '23.8'); ck(P, '= 7.9504', sum(map(sum, X2)), '7.9504'); ck(P, 'critical value 5.991', chi(.05, 2), '5.991')
ck('Jun24 q10a', '= 4.333333333', mpf(36) / 12 + mpf(16) / 12, '4.333333333'); ck('Jun24 q10d', 'P(W>210) = 0.2238', normal(200, 40 * mpf(13) / 3, 210), '0.2238')
odd = lambda n: sp.Rational(sum(2 * k > n + 25 for k in range(25, n + 1)), n - 24)
ck('Jun24 q11b', 'Odd: P=(n-25)÷(2(n-24))', all(odd(n) == sp.Rational(n - 25, 2 * (n - 24)) for n in range(27, 99, 2))); ck('Jun24 q11b', 'Even: P=(1)÷(2)', all(odd(n) == sp.Rational(1, 2) for n in range(26, 99, 2)))
v = (mpf(51) ** 2 - 1) / 12 / 100; ck('Jun24 q11c', '2.1667', v, '2.1667'); ck('Jun24 q11c', '= 0.08712', normal(50, v, None, 48), '0.08712'); ck('Jun24 q11c', '0.08658', normal(50, v, None, f('47.995')), '0.08658')
P = 'Jun24 q12'; b, c = sp.symbols('b c'); G = a * (t**2 + b * t + c); s = sp.solve([G.subs(t, 20), G.subs(t, 30) - 1, G.subs(t, 25) - sp.Rational(11, 24)], [a, b, c], dict=True)[0]
ck(P, 'a=(1)÷(600)', s[a] == sp.Rational(1, 600)); ck(P, 'b=10', s[b] == 10); ck(P, 'c=-600', s[c] == -600); ck(P, '(67)÷(200)', 1 - G.subs(s).subs(t, 27) == sp.Rational(67, 200))

# ---- Y422 June 2025
ck('Jun25 q3', '24.721', ci(f('24.878'), '.5664', 50, z95, -1), '24.721'); ck('Jun25 q3', '25.035', ci(f('24.878'), '.5664', 50, z95, 1), '25.035'); ck('Jun25 q3d', '24.7462', ci(f('24.878'), '.5664', 50, z90, -1), '24.7462'); ck('Jun25 q3d', '25.0098', ci(f('24.878'), '.5664', 50, z90, 1), '25.0098')
ck('Jun25 q1', '= 0.28125', 3 * f('.375') * f('.5') ** 2, '0.28125'); ck('Jun25 q5', '= 0.44444', 2 * mpf(2) / 9, '0.44444')
ck('Jun25 q2b', '= 0.9058', normal(500, f('14.45'), 495), '0.9058'); ck('Jun25 q2c', '= 0.2975', normal(0, f('3.54'), 1), '0.2975')
ck('Jun25 q4a', 'P(X=5) = 0.05184', f('.6') ** 4 * f('.4'), '0.05184'); ck('Jun25 q4a', '= 0.07776', f('.6') ** 5, '0.07776'); ck('Jun25 q4d', 'P(X=20) = 0.018662', B(19, '.4', 4) * f('.4'), '0.018662')
ck('Jun25 q6c', 'y = 101.259', f('.0242') * 50 + f('100.0486'), '101.259'); ck('Jun25 q6c', 'y = 104.889', f('.0242') * 200 + f('100.0486'), '104.889')
xs, ys = [0, 20, 40, 60, 80, 100], [f(t) for t in '100.03 100.49 101.15 101.41 102.04 102.44'.split()]; mx, my = mpf(50), S(ys) / 6; g = sum((i - mx) * (j - my) for i, j in zip(xs, ys)) / 7000
ck('Jun25 q6e', '0.024229x', g, '0.024229'); ck('Jun25 q6e', '-0.092286', f('101.41') - (my + g * 10), '-0.092286')
a1, b1, c1 = sums(30, '2.219', '357.7', '.2368', 4648, '25.01'); ck('Jun25 q7', '-0.2744', a1 / sqrt(b1 * c1), '-0.2744'); ck('Jun25 q7', '0.361', rcrit(.025, 30), '0.361')
P = 'Jun25 q8'; s = sqrt((1510 - f('72.2') ** 2 / 40) / 39); ck(P, '= 1.919', f('1.805') / (s / sqrt(40)), '1.919'); ck(P, '1.685', tcrit(.05, 39), '1.685')
P = 'Jun25 q9'; O = [23, 42, 46, 45, 20, 15, 9]; E = [200 * Po('2.4', k) for k in range(6)]; E.append(200 - sum(E)); ck(P, '52.254', E[2], '52.254'); ck(P, '= 4.5931', sum((o - e) ** 2 / e for o, e in zip(O, E)), '4.5931'); ck(P, '11.07', chi(.05, 5), '11.07')
P = 'Jun25 q10a'; ck(P, 'use 0.255: 0.06647', normal(0, f('.0288'), f('.255')), '0.06647')
two = lambda k: sum(B(3, '.4', i) * B(3, '.4', k - i) for i in range(max(0, k - 3), min(3, k) + 1)); ck(P, '= 0.0024843', sum(B(6, '.4', 5 + k) * two(k) for k in range(2)), '0.0024843'); ck(P, '0.0017199', B(6, '.4', 5) * two(0), '0.0017199')
P = 'Jun25 q11'; G = (a * t + b) / (9 * t + 15) - sp.Rational(4, 3); s = sp.solve([G.subs(t, 1) - sp.Rational(1, 2), G.subs(t, sp.Rational(5, 2)) - sp.Rational(4, 5)], [a, b])
ck(P, 'a = 24', s[a] == 24); ck(P, 'b = 20', s[b] == 20); G = G.subs(s); ck(P, 'f(x)=(20)÷(9x²+30x+25)', sp.simplify(sp.diff(G, t) - 20 / (9 * t**2 + 30 * t + 25)) == 0 and G.subs(t, 0) == 0 and G.subs(t, 5) == 1); ck(P, 'm = 1', G.subs(t, 1) == sp.Rational(1, 2))
ck('Jun25 q12', '= 2.4', sqrt(64 * f('.09')), '2.4')

# ---- Y432 June 2024
P = 'Minor Jun24 q1'; ck(P, '= 6.6667', 1 / f('.15'), '6.6667'); ck(P, '= 0.10837', f('.85') ** 2 * f('.15'), '0.10837'); ck(P, '= 0.52201', f('.85') ** 4, '0.52201')
P = 'Minor Jun24 q2'; s = sqrt(mpf(143) / 12); ck(P, '= 4.774', f('6.5') - s / 2, '4.774'); ck(P, '8.226', f('6.5') + s / 2, '8.226'); ck(P, '(2)÷(3)', sum(abs(2 * (k - 6.5) / s) > 1 for k in range(1, 13)) == 8)
P = 'Minor Jun24 q3d'; a1, b1, c1 = sums(44, 751120, '2397.1', 14363849200, '133014.63', 42465962); ck(P, '= 0.7998', a1 / sqrt(b1 * c1), '0.7998'); ck(P, '0.3496', rcrit(.01, 44), '0.3496')
P = 'Minor Jun24 q4'; E, X2 = table([[47, 153, 196, 36], [61, 78, 115, 26], [19, 22, 31, 16]]); ck(P, '44.45', E[1][0], '44.45'); ck(P, '1.8111', X2[2][0], '1.8111'); ck(P, 'critical value 10.64', chi(.1, 6), '10.64')
ck('Minor Jun24 q5b', 'P(X=3) = 0.14037', Po(5, 3), '0.14037'); ck('Minor Jun24 q5b', '= 0.12465', sum(Po(5, k) for k in range(3)), '0.12465'); ck('Minor Jun24 q5b3', '= 0.067086', sum(Po(10, k) for k in range(6)), '0.067086')
b2 = sp.Rational(1, 5); V = sp.expand(a + 4 * b2 - (a + 2 * b2) ** 2); at = sp.solve(sp.diff(V, a), a)[0]; ck('Minor Jun24 q6b', 'Greatest Var=(13)÷(20)', V.subs(a, at) == sp.Rational(13, 20)); ck('Minor Jun24 q6b', 'at a=(1)÷(10)', at == sp.Rational(1, 10)); ck('Minor Jun24 q6b', 'b=(1)÷(5)', sp.solve(a + 2 * b - a - sp.Rational(2, 5), b) == [b2])
print('passed %d of %d' % (passed, total))
