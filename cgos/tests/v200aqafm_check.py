#!/usr/bin/env python3
"""V200AQAFM: the answers tests/v200aqafmtest.py expects, worked out again without CG100+: SymPy for the pure, mpmath for the numbers.
    python3 tests/v200aqafm_check.py          (needs sympy, mpmath)
Each line is one task or method of that file, under its own name there; a name with no line here fails too.
Prints 'checked N of M'."""
import os, sys
from sympy import *
import mpmath as mp
import re                                   # (after sympy, which has an re of its own)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v200aqafmtest.py')).read()
names = re.findall(r"^    \('((?:[^'\\]|\\.)*)', '", src[src.index('TASKS = ['):src.index('ALEVEL = [')], re.M)
names = [n.replace("\\'", "'") for n in names]
x, y, z, t, a, b, c, n, k, th, u = symbols('x y z t a b c n k theta u')
g = Rational(98, 10)
near = lambda p, q, e=1e-6: abs(mp.mpf(N(p)) - mp.mpf(N(q))) < e
V = lambda *v: Matrix(v)
def poisson(m, lo): return 1 - sum(mp.e ** -m * mp.mpf(m) ** i / mp.factorial(i) for i in range(lo))
def simpson(ys, h): return h / 3 * (ys[0] + ys[-1] + 4 * sum(ys[1:-1:2]) + 2 * sum(ys[2:-1:2]))
def ode(ex, f, *at): return all(simplify(e) == 0 for e in ex) and all(simplify(f.subs(t, p) - q) == 0 for p, q in at)
OK = {}
M = Matrix([[5, 2], [2, 2]])
OK['cubic with a complex root'] = expand((z - 2 - I) * (z - 2 + I) * (z - 3)) == z**3 - 7*z**2 + 17*z - 15
OK['equation with new roots'] = expand((x - 2)**3 - 2*(x - 2)**2 + 5*(x - 2) - 7) == x**3 - 8*x**2 + 25*x - 33
OK['induction: divisible'] = all((5**i + 3) % 4 == 0 for i in range(1, 50)) and expand(5*(4*a - 3) + 3 - 4*(5*a - 3)) == 0
OK['induction: a matrix'] = all(Matrix([[3, -4], [1, -1]])**i == Matrix([[1 + 2*i, -4*i], [i, 1 - 2*i]]) for i in range(1, 12)) \
    and expand(Matrix([[1 + 2*k, -4*k], [k, 1 - 2*k]]) * Matrix([[3, -4], [1, -1]])) == Matrix([[2*k + 3, -4*k - 4], [k + 1, -2*k - 1]])
OK['factorise a determinant'] = expand(Matrix([[1, 1, 1], [a, b, c], [a**2, b**2, c**2]]).det() - (a - b)*(b - c)*(c - a)) == 0
OK['eigenvalues and eigenvectors'] = M * V(1, -2) == V(1, -2) and M * V(2, 1) == 6 * V(2, 1)
OK['invariant lines'] = Matrix([[4, 1], [2, 3]]) * V(1, -2) == 2 * V(1, -2) and Matrix([[4, 1], [2, 3]]) * V(1, 1) == 5 * V(1, 1)
nn, A = V(2, -1, 2), V(3, 1, -2)
OK['a point and a plane'] = Abs(nn.dot(A) - 10) / nn.norm() == 3 and A + nn == V(5, 0, 0) and nn.dot(V(5, 0, 0)) == 10
d = V(1, 0, 1).cross(V(2, 1, 0))
OK['shortest distance, two lines'] = simplify(Abs((V(0, 1, 3) - V(1, 2, 0)).dot(d)) / d.norm() - sqrt(6)/3) == 0
OK['area in a polar curve'] = integrate((3 + 2*cos(th))**2 / 2, (th, 0, 2*pi)) == 11*pi
OK['mean value'] = integrate(sin(x), (x, 0, pi)) / pi == 2/pi
OK['improper integral'] = integrate(1/sqrt(x), (x, 0, 9)) == 6
OK['arc length'] = integrate(sqrt(1 + diff(Rational(2, 3)*x**Rational(3, 2), x)**2), (x, 0, 3)) == Rational(14, 3)
OK['reduction formula'] = simplify(integrate(x**3*exp(x), (x, 0, 1)) - (6 - 2*E)) == 0
OK['a limit'] = limit((1 - cos(3*x))/x**2, x, 0) == Rational(9, 2)
OK['an inequality with a fraction'] = solveset((x + 1)/(x - 2) < 3, x, S.Reals) == Union(Interval.open(-oo, 2), Interval.open(Rational(7, 2), oo))
f = (x**2 + 3)/(x + 1)
OK['a rational function'] = simplify(f - (x - 1) - 4/(x + 1)) == 0 and [f.subs(x, r) for r in solve(diff(f, x), x)] in ([-6, 2], [2, -6])
f = 2*x + a*exp(-x) + b*exp(-3*x) - Rational(8, 3)
OK['second-order equation'] = simplify(diff(f, x, 2) + 4*diff(f, x) + 3*f - 6*x) == 0
f = (x**6 + 11)/(6*x**2)
OK['integrating factor'] = simplify(diff(f, x) + 2*f/x - x**3) == 0 and f.subs(x, 1) == 2
f = exp(-2*t)*(2*sin(3*t) + 3*cos(3*t))
OK['damped motion'] = ode([diff(f, t, 2) + 4*diff(f, t) + 13*f, diff(f, t).subs(t, 0)], f, (0, 3)) and 4**2 < 4*13
OK['de Moivre'] = expand(expand_trig(cos(4*th)).subs(sin(th)**2, 1 - cos(th)**2) - (8*cos(th)**4 - 8*cos(th)**2 + 1)).equals(0)
OK['method of differences'] = simplify(summation(1/(k*(k + 1)), (k, 1, n)) - n/(n + 1)) == 0
s = solve([2*a + 3*b - 7, b - a - Rational(1, 2)*6], [a, b])
OK['a collision'] = s == {a: Rational(-2, 5), b: Rational(13, 5)} and Rational(1, 2)*(2*25 + 3) - (s[a]**2 + Rational(3, 2)*s[b]**2) == Rational(162, 10)
e_ = 3*g*2/40
OK['an elastic string'] = e_ == Rational(147, 100) and near(40*e_**2/4, 21.609)
OK['conical pendulum'] = near(2*g/cos(pi/6), 22.632130) and near(sqrt(g/(Rational(3, 2)*cos(pi/6))), 2.746642226)
v2 = 81 - 2*g*2*(1 - cos(pi/3))
OK['vertical circle'] = near(sqrt(v2), 7.83581521) and near(Rational(1, 2)*v2/2 + g/2*cos(pi/3), 17.8)
OK['Type I and II errors'] = near(poisson(5, 10), 0.031828, 1e-6) and poisson(5, 9) > 0.05 and near(1 - poisson(8, 10), 0.71662, 1e-5)
OK['exponential distribution'] = near(exp(Rational(-6, 4)), 0.22313, 1e-5)
T = lambda v: mp.quad(lambda w: mp.gamma(5)/(mp.sqrt(9*mp.pi)*mp.gamma(4.5))*(1 + w*w/9)**-5, [-mp.inf, v])
q = mp.findroot(lambda v: T(v) - 0.975, 2.2)
OK['confidence interval, t'] = near(52 - q*4/mp.sqrt(10), 49.139, 1e-3) and near(52 + q*4/mp.sqrt(10), 54.861, 1e-3)
O_, E_ = (20, 30, 40, 10), (30, 20, 30, 20)
OK['chi-squared, Yates'] = near(sum((p - r)**2/mp.mpf(r) for p, r in zip(O_, E_)), 16.6667, 1e-3) and near(sum((abs(p - r) - .5)**2/r for p, r in zip(O_, E_)), 15.0417, 1e-3)
# the methods
OK['the least n for a sum'] = min(i for i in range(1, 300) if Rational(i, i + 1) > Rational(99, 100)) == 100
OK['volume about the y-axis from y=x²'] = pi*integrate(y, (y, 0, 4)) == 8*pi
v2 = (15 - Rational(45)*Rational(1, 4)/3 - Rational(2, 10)*Rational(1, 2)*g*Rational(1, 2))*4
OK['a stretched string let go on a rough table'] = near(sqrt(v2), 6.560487787)
F = 40 - Rational(2, 10)*3*g
xe = F*2/30
OK['pulled along a rough table by a string'] = near(3*g/5, 5.88) and near(sqrt((F*xe - 30*xe**2/4)*2/3), 5.086309293) and near(sqrt((F/2 - 30*Rational(1, 4)/4)*2/3), 3.181718613)
OK['two spheres that join'] = (2*V(4, 1) + 3*V(-1, 6))/5 == V(1, 4) and Rational(1, 2)*(2*17 + 3*37) - Rational(1, 2)*5*17 == 30
Z, W = 3 - 2*I, 2 + 3*I
OK['two equations in z and w'] = expand(Z + 2*W) == 7 + 4*I and expand(2*Z - W) == 4 - 7*I
Z = (9 - 20*I)/5
OK['an equation in z and z*'] = expand(2*Z + 3*conjugate(Z)) == 9 + 4*I
OK['cot 3θ from the Catalog'] = near(cot(Rational(21, 10)), (cot(.7)**3 - 3*cot(.7))/(3*cot(.7)**2 - 1))
OK['cos 3θ = 1/2 solved with de Moivre'] = all(near(8*cos(r)**3 - 6*cos(r) - 1, 0) for r in (pi/9, 7*pi/9, 13*pi/9)) and near(cos(pi/9), .93969, 1e-5) and near(cos(7*pi/9), -.76604, 1e-5) and near(cos(13*pi/9), -.17365, 1e-5)
p = Matrix([[2, 1], [1, 3]]) * V(t, 3*t + 1)
OK['the image of a line'] = expand(p[1] - 2*p[0] - 1) == 0
OK['given X > 2'] = Rational(4, 10)/Rational(7, 10) == Rational(4, 7)
A, B, C = V(1, 0, 2), V(2, 1, 0), V(0, 3, 1)
w = (B - A).cross(C - A)
OK['a plane through three points'] = w == V(5, 3, 4) and w.dot(A) == 13 and w.norm()/2 == 5*sqrt(2)/2 and near(acos((B - A).dot(C - A)/((B - A).norm()*(C - A).norm()))*180/pi, 60.5037915)
OK['a point reflected in a plane'] = V(3, 1, -2) + 2*nn == V(7, -1, 2)
OK['a letter from the angle of a line and a plane'] = solve(1/(a**2 + 2) - Rational(1, 4), a) == [-sqrt(2), sqrt(2)]
OK['parallel planes: the distance between them'] = Rational(12, 3) == 4
P, Q = Matrix([[a, 2], [1, 3]]), Matrix([[3, b], [2, 5]])
OK['matrices with letters that commute'] = solve(list(P*Q - Q*P), [a, b], dict=True) == [{a: 2, b: 4}]
OK['Mx = N solved with the inverse'] = Matrix([[2, 1], [5, 3]]).inv() == Matrix([[3, -1], [-5, 2]]) and Matrix([[2, 1], [5, 3]]) * V(1, 2) == V(4, 11)
OK['|z| and arg z on a circle'] = asin(Rational(2, 4)) == pi/6
OK['a region: least and greatest |z|'] = Abs(2 + 2*I - 4) == Abs(2 + 2*I - 4*I) and Abs(2 + 2*I - 2) == 2 and max(abs(2 + 2*mp.expj(mp.mpf(i)/1000)) for i in range(-1570, 1571)) <= 4
r_ = 6/(1 + cos(th))
OK['a polar curve in x and y'] = simplify(12*r_*cos(th) + (r_*sin(th))**2 - 36) == 0
X, Y = 4*exp(t) - 3*exp(-t) + 1, 2*exp(t) - 3*exp(-t) + 2
OK['two equations in dx/dt and dy/dt with constants'] = ode([diff(X, t) - 3*X + 4*Y - 5, diff(Y, t) - 2*X + 3*Y - 4], X, (0, 2)) and Y.subs(t, 0) == 1
OK['the general term of a Maclaurin series'] = all(diff(exp(x/2), x, i).subs(x, 0)/factorial(i) == Rational(1, 2**i)/factorial(i) for i in range(8))
OK['sech: its facts and a value'] = simplify(diff(1/cosh(x), x) + tanh(x)/cosh(x)) == 0 and near(1/cosh(log(3)), .6)
OK['sech typed in an equation'] = near(1/cosh(log(3)), .6)
OK['a tangent to an ellipse'] = all(discriminant(expand(9*x**2 + 25*(x + r)**2 - 225), x) == 0 for r in (sqrt(34), -sqrt(34)))
OK['asymptotes of a hyperbola'] = limit(2*sqrt(x**2/9 - 1) - 2*x/3, x, oo) == 0
ys = [mp.sqrt(1 + mp.mpf(i)**3/8) for i in range(5)]
OK["Simpson's rule"] = near(simpson(ys, mp.mpf(1)/2), 3.239611346, 1e-8)
OK["Simpson's rule from a table"] = near(simpson([1, 2.5, 4, 3, 1], .5), 16/3)
f = lambda v: mp.sqrt(1 + v**3)
OK['the mid-ordinate rule: too small'] = near(sum(f(mp.mpf(i)/2 + .25) for i in range(4))/2, 3.220226116, 1e-8) and mp.quad(f, [0, 2]) > 3.2203
y1 = Rational(1, 2) + Rational(1, 10)*(1 + Rational(1, 4))
f = Rational(11, 10) + y1**2
OK["Euler's method"] = near(y1 + f/10, 0.7740625, 1e-9)
OK['Euler, then the mid-point formula'] = near(Rational(1, 2) + f/5, 0.798125, 1e-9)
OK['area of a surface of revolution'] = near(2*mp.pi*mp.quad(lambda v: v**3*mp.sqrt(1 + 9*v**4), [0, 1]), pi*(10*sqrt(10) - 1)/27)
OK['a reduction formula for a power of cos'] = integrate(cos(x)**4, (x, 0, pi/2)) == 3*pi/16 and all(simplify(integrate(cos(x)**i, (x, 0, pi/2)) - Rational(i - 1, i)*integrate(cos(x)**(i - 2), (x, 0, pi/2))) == 0 for i in (2, 3, 4, 5))
OK['a power of a matrix from its eigenvalues'] = all((M**i)[0, 0] == Rational(4*6**i + 1, 5) for i in range(1, 8))
OK['the matrix of a rotation about the z-axis'] = Matrix([[0, -1, 0], [1, 0, 0], [0, 0, 1]]) == Matrix([[cos(pi/2), -sin(pi/2), 0], [sin(pi/2), cos(pi/2), 0], [0, 0, 1]])
s = solve([20*a - 30*b - g/2, a + b - Rational(9, 10)], [a, b])
OK['a mass between two strings'] = near(s[a], .638) and near(s[b], .262) and 2*pi/sqrt(Rational(50)/Rational(1, 2)) == pi/5
OK['simple harmonic motion: greatest speed'] = sqrt(Rational(50, 2)) * Rational(2, 5) == 2
E1, E2 = summation(k, (k, 1, n))/n, summation(k**2, (k, 1, n))/n
OK['uniform on 1 to n: mean and variance proved'] = simplify(E2 - (n + 1)*(2*n + 1)/6) == 0 and simplify(E2 - E1**2 - (n**2 - 1)/12) == 0
E1, E2 = integrate(x/(b - a), (x, a, b)), integrate(x**2/(b - a), (x, a, b))
OK['rectangular on a to b: proved'] = simplify(E1 - (a + b)/2) == 0 and simplify(E2 - E1**2 - (b - a)**2/12) == 0
L = symbols('L', positive=True)
OK['exponential with a letter: proved'] = simplify(integrate(x*L*exp(-L*x), (x, 0, oo)) - 1/L) == 0 and simplify(integrate(x**2*L*exp(-L*x), (x, 0, oo)) - 2/L**2) == 0
OK['a cumulative distribution function'] = diff(x**2/16, x) == x/8 and (2*sqrt(2))**2/16 == Rational(1, 2) and integrate(x*x/8, (x, 0, 4)) == Rational(8, 3)
OK['roots of unity, both ranges of θ'] = all(near(Abs((2*exp(2*I*pi*i/5))**5 - 32), 0) for i in range(5))
g = x/25
E1, E2 = 5*Rational(1, 5) + integrate(x*g, (x, 0, 5)), 25*Rational(1, 5) + integrate(x**2*g, (x, 0, 5))
OK['part discrete, part continuous'] = Rational(1, 2) + integrate(g, (x, 0, 5)) == 1 and E1 == Rational(8, 3) and E2 - E1**2 == Rational(149, 36) and E2 == Rational(45, 4) and near(Rational(3, 10) + Rational(1, 50)*10, .5) and near(sqrt(10), 3.1623, 1e-4) and near(integrate(g, (x, 2, 5)), .42) and near(integrate(g, (x, 2, 5)) + Rational(1, 5), .62)
kk = solve(Rational(1, 4) + a + integrate(a*x, (x, 0, 2)) - 1, a)[0]
E1, E2 = 2*kk + integrate(kk*x**2, (x, 0, 2)), 4*kk + integrate(kk*x**3, (x, 0, 2))
OK['part discrete: the letter from a total of 1'] = kk == Rational(1, 4) and E1 == Rational(7, 6) and E2 - E1**2 == Rational(23, 36) and near(Rational(1, 4) + integrate(kk*x, (x, 0, sqrt(2))), .5)
OK['the derivative of sin⁻¹ proved'] = simplify(diff(asin(x), x) - 1/sqrt(1 - x**2)) == 0 and simplify(cos(asin(x)) - sqrt(1 - x**2)) == 0
OK['cos⁻¹ at an exact value'] = acos(Rational(1, 2)) == pi/3 and simplify(diff(acos(x), x) + 1/sqrt(1 - x**2)) == 0
OK['sinh⁻¹ as a logarithm, proved'] = simplify(sinh(log(x + sqrt(x**2 + 1))).rewrite(exp) - x) == 0
OK['E of 18 over x cubed, for a table'] = 18*(Rational(2, 10) + Rational(3, 10)/8 + Rational(5, 10)/27) == Rational(553, 120)
OK['E of 18 over x cubed, for a pdf'] = integrate(18/x**3*x/12, (x, 1, 5)) == Rational(6, 5) and integrate(x*x/12, (x, 1, 5)) == Rational(31, 9)
OK['work done by a force in x'] = integrate(6*x + 2, (x, 0, 2)) == 16 == Rational(1, 2)*2*4**2
OK['a force in t, until a time'] = 1 + integrate(3*x, (x, 0, 2)) == 7 and integrate(1 + 3*x**2/2, (x, 0, 2)) == 6
c0 = 50 + 2*mp.sqrt(2)*mp.erfinv(mp.mpf('.9'))
OK['Type II error, a Normal mean'] = near(mp.ncdf((c0 - 54)/2), .361, 6e-4)
bi = lambda q, lo, hi: sum(mp.binomial(20, i)*mp.mpf(q)**i*(1 - mp.mpf(q))**(20 - i) for i in range(lo, hi + 1))
OK['Type II error, a proportion'] = near(bi(.3, 10, 20), .04796, 1e-5) and bi(.3, 9, 20) > .05 and near(bi(.5, 0, 9), .41190, 1e-5)
good = 0
for nm in names:
    r = bool(OK.get(nm, False))
    good += r
    if not r: print('FAIL', nm, '' if nm in OK else '(not worked out here)')
for nm in OK:
    if nm not in names: print('no such task:', nm)
print('checked %d of %d' % (good, len(names)))
sys.exit(good != len(names))