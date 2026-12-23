#!/usr/bin/env python3
"""V110MATHS3: the answers v110maths3test.py looks for, worked out again without the calculator (SymPy, mpmath), and set
against the mark schemes' (7357/3 June 2024, 2019, 2025).     venv/bin/python tests/v110maths3_check.py   (not in run.sh)
Prints 'passed N of M'."""
from sympy import *
import mpmath
from mpmath import mp, erfinv as einv
mp.dps = 20
x, y, h, k, t = symbols('x y h k t')
ncdf = lambda z: mpmath.ncdf(mpmath.mpf(str(N(z, 18))))
ok = n = 0
def eq(name, got, want, d=1e-4):
    global ok, n
    n += 1
    good = abs(float(got) - float(want)) <= d if not isinstance(want, (Basic, bool)) else (simplify(got - want) == 0 if isinstance(want, Basic) else got == want)
    ok += bool(good)
    if not good: print('FAIL', name, got, want)
B = lambda n, p, r: sum(binomial(n, i) * Rational(p)**i * (1 - Rational(p))**(n - i) for i in r)
inv = lambda p: float(mpmath.sqrt(2) * einv(2 * mpmath.mpf(str(p)) - 1))
# June 2024
eq('q5 segment', Rational(1, 2) * 18**2 * (pi / 6 - sin(pi / 6)), 27 * (pi - 3))
eq('q5 chord', 2 * 18 * sin(pi / 12), 9 * sqrt(6) - 9 * sqrt(2))
F = integrate(6 * x**2 - 5 / sqrt(x), x)
eq('q6 c', 90 - F.subs(x, 4), -18, 0)
eq('q7b', max(solve(x + (-2 * x**2 + 3 * x + 2) - 1, x)), (2 + sqrt(6)) / 2)
eq('q8 k', log(Rational(200, 134)), 0.400478, 1e-6)
eq('q9c angle', 2 * asin(Rational(3, 5)), 1.287, 1e-3)
eq('q9c segment', Rational(25, 2) * (2 * asin(Rational(3, 5)) - sin(2 * asin(Rational(3, 5)))), 4.08753)
eq('q9d', 2 * asin(5 / sqrt(250)) * 180 / pi, 36.8699)
eq('q10', expand((5 * (x + h)**3 + (x + h) - 5 * x**3 - x) / h), 15 * x**2 + 15 * h * x + 5 * h**2 + 1)
eq('q11', -integrate((x**2 - 8 * x) * log(x), (x, 1, 8)), 256 * log(2) - Rational(623, 9))
eq('q12 SD', sqrt(Rational(1346, 84) - Rational(312, 84)**2), 1.49261)
eq('q14 SD', sqrt(Rational(2607500000, 350) - 2700**2), 400, 0)
eq('q15c', B(48, '0.175', range(0, 10)), 0.6741566225, 1e-9)
eq('q15d', 1 - B(48, '0.175', range(0, 6)), 0.8675191509, 1e-9)
eq('q15e', B(48, '0.175', range(9, 16)), 0.4623000209, 1e-9)
eq('q17d', ncdf(2.5) - ncdf(-2.5), 0.9876)
eq('q17e', 50 + 4 * inv(0.05), 43.421, 1e-3)
eq('q17f', 1 - ncdf(1.5 / (4 / sqrt(40))), 0.008853, 1e-6)
eq('q18', Rational(21, 39), Rational(7, 13))
eq('q19a p', B(25, '0.8', range(0, 19)), 0.21996, 1e-5)
eq('q19a CR low', [B(25, '0.8', range(0, 17)) < 0.05, B(25, '0.8', range(0, 18)) < 0.05] == [True, False], True)
eq('q19a CR high', [B(25, '0.8', range(24, 26)) < 0.05, B(25, '0.8', range(23, 26)) < 0.05] == [True, False], True)
# June 2019
eq('q7', integrate(apart((4 * x + 3) / (x - 1)**2), (x, 3, 4)), Rational(7, 6) + log(Rational(81, 16)))
K = -log(Rational(48, 55)) / 2
eq('q8 k', K, 0.0680661, 1e-6)
eq('q8 at 15', 55 * exp(-15 * K) + 20, 39.81307113, 1e-7)
eq('q8 to 21', log(55) / K, 58.8742)
C = x**2 * y**2 + x * y**4 - 12
D = -diff(C, x) / diff(C, y)
eq('q9 slope at (3, 1)', D.subs({x: 3, y: 1}), Rational(-7, 30))
eq('q9 slope at (-4, 1)', D.subs({x: -4, y: 1}), Rational(7, 16))
eq('q9 stationary', expand(C.subs(x, -y**2 / 2) + 12), -y**6 / 4)
eq('q12 SD', sqrt(Rational(258388, 10) - Rational(1606, 10)**2), 6.8147)
eq('q13 a', B(30, '0.2', [10]), 0.03547089295, 1e-10)
eq('q13 b', (1 - B(30, '0.2', range(0, 5)))**5, 0.2291402503, 1e-9)
eq('q16b', 1 - ncdf(1.5 / (25 / sqrt(918))), 0.03454, 1e-5)
s = 2.5 / (inv(0.2) - inv(0.1)); m = 30 - inv(0.1) * s
eq('q17a sd', s, 5.6827); eq('q17a mean', m, 37.283, 1e-3)
p = ncdf((35 - m) / s)
eq('q17b', p, 0.344, 1e-4)
eq('q17c, with p as typed: 0.34396', B(13, '0.34396', range(0, 4)), 0.2938575678, 1e-9)
# June 2025
S = sum(series((2 - 3 * x)**5, x, 0, 4).removeO().coeff(x, i) * Rational(1, 50)**i for i in range(4))
eq('q6', S, 27.47936, 1e-9); eq('q6 exact', (2 - Rational(3, 50))**5, 27.47948882, 1e-7)
eq('q8', integrate(apart(x / ((x + 1) * (2 * x + 1))), (x, 0, 4)), log(Rational(5, 3)))
eq('q18a IQR', 2 * 1.2 * inv(0.75), 1.619, 1e-3)
eq('q18b', ncdf(-0.1 / (1.2 / sqrt(160))), 0.1459, 1e-4)
P = Rational
XY = P('0.38') + P('0.38') - (1 - P('0.35'))
eq('q19a', XY, P('0.11'))
YZ = P('0.38') * 2 + P('0.12') - XY - (1 - P('0.3'))
eq('q19b Y and Z', YZ, P('0.07')); eq('q19b X only', P('0.38') - XY, P('0.27')); eq('q19b Z only', P('0.12') - YZ, P('0.05'))
eq("q19 P(X'|Y')", P('0.35') / (1 - P('0.38')), P(35, 62))
eq('q20', ncdf(0.09 / 0.07) - ncdf(-0.11 / 0.07), 0.8427, 1e-4)
print('passed %d of %d' % (ok, n))
