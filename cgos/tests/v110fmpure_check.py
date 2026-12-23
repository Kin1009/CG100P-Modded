#!/usr/bin/env python3
"""V110FMPURE: the answers v110fmpuretest.py expects, worked out again with SymPy from the questions (no simulator here).
tests/v110fmpure_check.py      (needs SymPy, or a venv with it: CG_VENV=folder)
Every line below takes a part of the paper, a string the suite looks for in that part, and the same fact from SymPy."""
import ast, glob, os, sys
sys.path += glob.glob(os.path.join(os.environ.get('CG_VENV', os.path.expanduser('~/dev/cg100/venv')), 'lib/python3*/site-packages'))
from sympy import *
src = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'v110fmpuretest.py')).read()
WANT = {n: w for n, k, w in next(ast.literal_eval(s.value) for s in ast.parse(src).body if isinstance(s, ast.Assign) and s.targets[0].id == 'Q')}
passed = total = 0
def ck(part, text, ok):
    """the suite looks for this text in this part, and SymPy agrees"""
    global passed, total
    total += 1
    good = any(text in w for w in WANT[part]) and bool(ok)
    passed += good
    if not good: print('FAIL', part, text, '' if any(text in w for w in WANT[part]) else '(not in the suite)')
x, y, z, t, k, m, n, r, a, b, th = symbols('x y z t k m n r a b theta', real=True)
p = symbols('p', positive=True)
zero = lambda e: simplify(expand(e)) == 0
near = lambda e, v, d=1e-7: abs(complex(N(e, 20)) - v) < d
deg = lambda e: N(e * 180 / pi, 15)
# series: the coefficients of a Maclaurin polynomial
mac = lambda f, d: series(f, x, 0, d).removeO()
V = lambda *v: Matrix(v)

# ---- June 2023
w = (5 + sqrt(3) * I) / (2 - sqrt(3) * I)
ck('Jun23 q1bi', 'z = 1+√(3)i', zero(w - 1 - sqrt(3) * I)); ck('Jun23 q1bi', '|z| = √(1²+√(3)²) = 2', zero(Abs(w) - 2)); ck('Jun23 q1bi', 'arg(z) = (π)÷(3)', near(arg(w), float(pi / 3)))
ck('Jun23 q1a', 'Value=a²+b²', zero((a + b * I) * (a - b * I) - a**2 - b**2))
ck('Jun23 q2', 'Normal n = (-1, 3, 2)', V(-1, 3, 2).dot(V(3, 2, 1)) == 5); ck('Jun23 q2', 'θ = 20.92483243°', near(90 - deg(acos(Rational(5, 14))), 20.92483243) )
S = Sum(1 / (r * (r + 2)), (r, 1, n)).doit()
ck('Jun23 q3', 'Left over: (3)÷(4)-(1)÷(2(n+1))-(1)÷(2(n+2))', zero(S - (Rational(3, 4) - 1 / (2 * (n + 1)) - 1 / (2 * (n + 2))))); ck('Jun23 q3', 'Sum to infinity = (3)÷(4)', limit(S, n, oo) == Rational(3, 4))
ck('Jun23 q3', 'r = 0: A = (1)÷(2)', apart(1 / (r * (r + 2))).equals(1 / (2 * r) - 1 / (2 * (r + 2))))
ck('Jun23 q4', "f''(0) = -1", diff(sqrt(1 + 2 * x), x, 2).subs(x, 0) == -1); ck('Jun23 q4', '1+x-(x²)÷(2)', mac(sqrt(1 + 2 * x), 3).equals(1 + x - x**2 / 2))
u = Rational(1, 8)
ck('Jun23 q4', '√(5) is about (143)÷(64)', (1 + u - u**2 / 2) * 2 == Rational(143, 64) and zero(2 * sqrt(1 + 2 * u) - sqrt(5)))
ck('Jun23 q5', 'z = 2e^(i(π)÷(6)) = √(3)+i', zero(expand((sqrt(3) + I)**6) + 64) and zero(2 * exp(I * pi / 6).rewrite(cos) - sqrt(3) - I))
M, NN = Matrix([[0, 1], [1, 0]]), Matrix([[2, 0], [0, 1]])
ck('Jun23 q6', '= [[0,1][2,0]]', M * NN == Matrix([[0, 1], [2, 0]])); ck('Jun23 q6', 'NM = [[0,2][1,0]]', NN * M == Matrix([[0, 2], [1, 0]]))
ck('Jun23 q7', '(π)÷(6) < θ < (5π)÷(6)', solveset(1 - 2 * sin(th) < 0, th, Interval(0, 2 * pi)) == Interval.open(pi / 6, 5 * pi / 6)); ck('Jun23 q7', 'θ = (π)÷(2), r = -a', 1 - 2 * sin(pi / 2) == -1)
ck('Jun23 q8', '= 5(8^(k)+3m)', all((8**j - 3**j) % 5 == 0 and 8 * 8**j - 3 * 3**j == 5 * (8**j + 3 * ((8**j - 3**j) // 5)) for j in range(1, 30)))
f = a**2 * sin(p * x)**2
ms = simplify(integrate(f, (x, 0, 2 * pi / p)) / (2 * pi / p))
ck('Jun23 q9', '= (a²)÷(2)', zero(ms - a**2 / 2)); ck('Jun23 q9', 'RMS=(√(2)a)÷(2)', zero((sqrt(2) * a / 2)**2 - ms))
rt = [2, 1 + sqrt(2) * I, 1 - sqrt(2) * I]
c3 = Poly(expand((x - rt[0]) * (x - rt[1]) * (x - rt[2])), x).all_coeffs()
ck('Jun23 q10', 'c = -6', c3 == [1, -4, 7, -6]); ck('Jun23 q10', 'Root 1+√(2)i', rt[0] == rt[1] + rt[2])
Y = cosh(x)**2 * (tanh(x) + 1)
ck('Jun23 q11', 'y=cosh(x)²(tanh(x)+1)', zero((diff(Y, x) - 2 * sinh(x) / cosh(x) * Y - 1).rewrite(exp)) and Y.subs(x, 0) == 1)
ck('Jun23 q12', '(1)÷(16)sin 5θ-(5)÷(16)sin 3θ+(5)÷(8)sin θ', zero(expand_trig(sin(th)**5 - (sin(5 * th) / 16 - 5 * sin(3 * th) / 16 + 5 * sin(th) / 8))))
ck('Jun23 q12', '= z⁵-5z³+10z-(10)÷(z)+(5)÷(z³)-(1)÷(z⁵)', zero((z - 1 / z)**5 - (z**5 - 5 * z**3 + 10 * z - 10 / z + 5 / z**3 - z**-5)))
s = solve([x**2 + y**2 - 5, (x + 2)**2 + (y - 4)**2 - (x - 2)**2 - (y - 6)**2], [x, y])
ck('Jun23 q13', 'So the only value is z = 2+i', s == [(2, 1)]); ck('Jun23 q13', 'Line: y = -2x+5', zero(solve((x + 2)**2 + (y - 4)**2 - (x - 2)**2 - (y - 6)**2, y)[0] + 2 * x - 5))
# (the three planes as keyed: kx - z = 2, -x + ky + 2z = 1, 2kx + 2y + 3z = 0)
A = Matrix([[k, 0, -1], [-1, k, 2], [2 * k, 2, 3]]); s = simplify(A.LUsolve(V(2, 1, 0)))
ck('Jun23 q14', '= 5k²-4k+2', zero(A.det() - (5 * k**2 - 4 * k + 2))); ck('Jun23 q14', 'so det is never 0', discriminant(5 * k**2 - 4 * k + 2, k) == -24)
for v, e, q in ((s[0], 6 * k - 10, 'x = (6k-10)'), (s[1], 13 * k + 6, 'y = (13k+6)'), (s[2], -4 * k**2 - 2 * k - 4, 'z = (-4k²-2k-4)')): ck('Jun23 q14', q, zero(v - e / (5 * k**2 - 4 * k + 2)))
ck('Jun23 q15', 'F(b)-F(a)=(π)÷(4)', near(Integral(1 / sqrt(1 + 2 * x - x**2), (x, 1, 2)).evalf(), float(pi / 4))); ck('Jun23 q15', '-x²+2x+1 = 2-(x-1)²', zero(2 - (x - 1)**2 - (1 + 2 * x - x**2)))
c = (V(4, 1, 0) - V(3, 1, -5)).cross(V(2, b, 3))      # (the line (x-3)/2 = (y-1)/b = (z+5)/3)
ck('Jun23 q16', 'CA×d = (-5b, 7, b)', c == V(-5 * b, 7, b)); ck('Jun23 q16', '= (√(26b²+49))÷(√(b²+13))', zero(c.dot(c) - 26 * b**2 - 49)); ck('Jun23 q16', '= (|9|)÷(3) = 3', V(2, 1, 2).dot(V(4, 1, 0)) == 9)
ck('Jun23 q16', 'b = 2', set(solve((26 * b**2 + 49) - 9 * (b**2 + 13), b)) == {2, -2})
ck('Jun23 q17', "so x''-2kx'+(k²-ab)x = 0", zero((m * eye(2) - Matrix([[k, -a], [-b, k]])).det() - (m**2 - 2 * k * m + k**2 - a * b)))
X = 550 * exp(-t / 200) - 50 * exp(7 * t / 200); Y = 275 * exp(-t / 200) + 25 * exp(7 * t / 200)
ck('Jun23 q17c', 'x=550e^(-(t)÷(200))-50e^((7t)÷(200))', zero(diff(X, t) - (3 * X - 8 * Y) / 200) and X.subs(t, 0) == 500); ck('Jun23 q17c', 'y=275e^(-(t)÷(200))+25e^((7t)÷(200))', zero(diff(Y, t) - (3 * Y - 2 * X) / 200) and Y.subs(t, 0) == 300)
ck('Jun23 q17c', 'x=365.4295317', near(X.subs(t, 25), 365.4295317)); ck('Jun23 q17c', 't = 25ln((11)÷(3)) = 32.4820746', near((X - Y).subs(t, 25 * log(Rational(11, 3))), 0) and near(25 * log(Rational(11, 3)), 32.4820746)); ck('Jun23 q17c', 't = 25ln(11) = 59.94738182', near(X.subs(t, 25 * log(11)), 0) and near(25 * log(11), 59.94738182))

# ---- June 2024
ck('Jun24 q1', 'As one fraction: (n)÷(2(n+2))', zero(Sum(1 / ((r + 1) * (r + 2)), (r, 1, n)).doit() - n / (2 * (n + 2))))
ck('Jun24 q3', '= -7', near(sum(q**2 for q in Poly(2 * x**3 - 2 * x**2 + 8 * x - 15, x).nroots()), -7))
ck('Jun24 q4', 'V = (π²)÷(4k)', zero(pi * integrate(1 / (x**2 + p**2), (x, 0, p)) - pi**2 / (4 * p))); ck('Jun24 q4', 'k = (π²)÷(4)', (pi**2 / (4 * p)).subs(p, pi**2 / 4) == 1)
c = V(-2, 1, 2).cross(V(a, 0, 1)); s = solve(list(c - V(1, b, 3)), [a, b])
ck('Jun24 q5', 'so a = -3', s and s[a] == -3); ck('Jun24 q5', 'so b = -4', s and s[b] == -4)
ck('Jun24 q5', 'θ = 32.51251732°', near(deg(asin(sqrt(26) / (3 * sqrt(10)))), 32.51251732) and V(1, -4, 3).norm() == sqrt(26) and V(-3, 0, 1).norm() == sqrt(10))
ck('Jun24 q7', 'Integral=-(3)÷(2)', limit(Rational(3, 2) * (2 - a)**Rational(2, 3) - Rational(3, 2), a, 2, '-') == -Rational(3, 2) and zero(diff(Rational(3, 2) * p**Rational(2, 3), p) - p**-Rational(1, 3)))
ck('Jun24 q8c', '= [[1,m(k+1)][0,1]]', Matrix([[1, k * m], [0, 1]]) * Matrix([[1, m], [0, 1]]) == Matrix([[1, k * m + m], [0, 1]]))
ck('Jun24 q9', 'One loop=(πa²)÷(12)', zero(integrate(a**2 * sin(3 * th)**2, (th, 0, pi / 3)) / 2 - pi * a**2 / 12)); ck('Jun24 q9', 'r² = (a²)÷(2)-(a²cos(6θ))÷(2)', zero((a**2 * (1 - cos(6 * th)) / 2 - a**2 * sin(3 * th)**2).rewrite(exp)))
ck('Jun24 q10', 'x³-(x⁶)÷(2)+(x⁹)÷(3)', mac(log(1 + x**3), 10).equals(x**3 - x**6 / 2 + x**9 / 3)); ck('Jun24 q10', 'ln((9)÷(8)) is about (181)÷(1536)', (x**3 - x**6 / 2 + x**9 / 3).subs(x, Rational(1, 2)) == Rational(181, 1536))
L = V(2, 0, -3) + t * V(3, 2, 4); tt = solve(2 * L[0] - L[1] + 2 * L[2] - 4, t)[0]
ck('Jun24 q11', 'so t = (1)÷(2)', tt == Rational(1, 2)); ck('Jun24 q11', '((7)÷(2), 1, -1)', L.subs(t, tt) == V(Rational(7, 2), 1, -1)); ck('Jun24 q11', '= (|18|)÷(3) = 6', abs(2 * 8 - 4 + 2 * 5 - 4) / Integer(3) == 6)
ck('Jun24 q11', 'θ = 47.96888623°', near(deg(asin(V(2, -1, 2).dot(V(3, 2, 4)) / (3 * sqrt(29)))), 47.96888623)); ck('Jun24 q11', 'Check=6', zero((V(8, 4, 5) - L.subs(t, tt)).norm() * 12 / (3 * sqrt(29)) - 6))
X, Y = 2 * cosh(t) + sinh(t), cosh(t) - 2 * sinh(t)
ck('Jun24 q12b', 'Gradient=-2', simplify((diff(Y, t) / diff(X, t)).subs(t, 0)) == -2); ck('Jun24 q12b', 'Tangent: y=-2x+5', (X.subs(t, 0), Y.subs(t, 0)) == (2, 1))
ck('Jun24 q12a', 'x = (ln(3))÷(2)', zero(Y.subs(t, log(3) / 2).rewrite(exp)))
C = exp(I * th) / (3 - exp(I * th))
ck('Jun24 q13', 'S = (3sin(θ))÷(10-6cos(θ))', all(near(im(C.subs(th, q)) - (3 * sin(q) / (10 - 6 * cos(q))), 0) for q in (Rational(1, 3), 2))); ck('Jun24 q13b', 'z = 10-6cos(θ)', zero(((3 - exp(I * th)) * (3 - exp(-I * th))).expand().rewrite(cos) - 10 + 6 * cos(th)))
ck('Jun24 q13', '= (e^(iθ))÷(3-e^(iθ))', near(sum((exp(I * q0) / 3)**j for q0 in [Rational(1, 2)] for j in range(1, 60)), complex(N(C.subs(th, Rational(1, 2))))))
Y = a * exp(x) + b * exp(-2 * x) - 6 * exp(-x)
ck('Jun24 q14a', 'y = ae^(x)+(b)÷(e^(2x))-(6)÷(e^(x))', zero(diff(Y, x, 2) + diff(Y, x) - 2 * Y - 12 * exp(-x))); Y = Y.subs({a: 0, b: 3})
ck('Jun24 q14b', 'x = -ln(2)', zero(Y.subs(x, -log(2))) and limit(Y, x, oo) == 0)
A = Matrix([[1, k, 3], [3, 4, 2], [1, 3, -1]])
ck('Jun24 q15', 'k = -1', solve(A.det(), k) == [-1]); ck('Jun24 q15', 'consistent, so they share a line: a sheaf', Matrix.hstack(A, V(1, 3, -k)).subs(k, -1).rank() == 2 == A.subs(k, -1).rank())
ck('Jun24 q16', 'x²+x+1 = (x+(1)÷(2))²+(3)÷(4)', zero((x + Rational(1, 2))**2 + Rational(3, 4) - x**2 - x - 1)); ck('Jun24 q16', 'Integral=ln((3+2√(3))÷(3))', near(Integral(1 / sqrt(x**2 + x + 1), (x, 0, 1)).evalf(), float(log((3 + 2 * sqrt(3)) / 3))))
X = 10 * (200 - t) * log(200 / (200 - t))
ck('Jun24 q17b', 'x=10ln((200)÷(200-t))(-t+200)', zero(diff(X, t) + X / (200 - t) - 10) and X.subs(t, 0) == 0); tm = 200 - 200 / E
ck('Jun24 q17b', 't = 200-(200)÷(e)', zero(diff(X, t).subs(t, tm))); ck('Jun24 q17b', 'then x = (2000)÷(e)', near(X.subs(t, tm) - 2000 / E, 0))

# ---- June 2025
ck('Jun25 q1', 'x = 3, y = -2', solve([x + 2 * y + 1, 2 * x + y - 4], [x, y]) == {x: 3, y: -2})
ck('Jun25 q2', 'θ = 74.20683095°', near(deg(acos(V(2, -1, 2).dot(V(1, 2, 1)) / (3 * sqrt(6)))), 74.20683095))
ck('Jun25 q3', '= (n(n+1)(2n+7))÷(6)', zero(Sum(r * (r + 2), (r, 1, n)).doit() - n * (n + 1) * (2 * n + 7) / 6))
Mi, Ni = Matrix([[1, -1], [0, a]]) / a, Matrix([[b, 1], [-1, 0]])
ck('Jun25 q4', '[[b,1][-1,0]][[1,-1][0,a]] = [[b,a-b][-1,1]]', simplify(Ni * Mi * a - Matrix([[b, a - b], [-1, 1]])) == zeros(2) and Mi.inv() == Matrix([[a, 1], [0, 1]]) and Ni.inv() == Matrix([[0, -1], [1, b]]))
ro = Poly(16 * x**3 - 24 * x**2 + 6 * x + 5, x)
ck('Jun25 q5', '16w³-24w²+6w+5 = 0', ro is not None and expand(2 * ((2 * x - 1)**3) - 3 * (2 * x - 1) * 1 - (16 * x**3 - 24 * x**2 + 12 * x - 2 - 6 * x + 3)) == 0 and expand(ro.as_expr() - (2 * (2 * x - 1)**3 - 3 * (2 * x - 1) + 4)) == 0)
ck('Jun25 q6', 'One loop=(1)÷(4)', integrate(sin(2 * th) / 2, (th, 0, pi / 2)) / 2 == Rational(1, 4)); ck('Jun25 q6', 'Greatest r=(√(2))÷(2)', sqrt(Rational(1, 2)) == sqrt(2) / 2)
ck('Jun25 q7a', '(1)÷(4(x-2))-(1)÷(4(x+2))', zero(1 / (x**2 - 4) - 1 / (4 * (x - 2)) + 1 / (4 * (x + 2)))); ck('Jun25 q7b', 'Integral=(ln(5))÷(4)', near(Integral(1 / (x**2 - 4), (x, 3, oo)).evalf(), float(log(5) / 4)))
f = log(1 + x)
ck('Jun25 q8', '((-1)^(1+1)(1-1)!)÷(x+1)', all(zero(diff(f, x, j) - (-1)**(j + 1) * factorial(j - 1) / (1 + x)**j) for j in range(1, 7))); ck('Jun25 q8', 'f(x) = x-(x²)÷(2)+(x³)÷(3)-(x⁴)÷(4)+...', mac(f, 5).equals(x - x**2 / 2 + x**3 / 3 - x**4 / 4))
w = exp(2 * pi * I / 5)
ck('Jun25 q9', '= 2-2cos (2π)÷(5)', near(Abs(1 - w)**2 - (2 - 2 * cos(2 * pi / 5)), 0)); ck('Jun25 q9', 'Side = 2 sin (π)÷(5)', near(Abs(1 - w) - 2 * sin(pi / 5), 0)); ck('Jun25 q9', '1+w+...+w⁴ = (1-w⁵)÷(1-w)', near(sum(w**j for j in range(5)), 0))
ck('Jun25 q10', 'Integral=(2√(3)π)÷(9)', near(Integral(1 / (x**2 - x + 1), (x, 0, 1)).evalf(), float(2 * sqrt(3) * pi / 9)))
s = solve(list(V(3, -1, 2) + t * V(a, b, 1) - V(2, 1, 3) - z * V(-1, 0, 2)) + [V(a, b, 1).dot(V(-1, 0, 2))], [t, z, a, b], dict=True)[0]
ck('Jun25 q11a', '-a+2 = 0, so a = 2', s[a] == 2); ck('Jun25 q11a', 't = -(1)÷(5), u = -(3)÷(5)', (s[t], s[z]) == (-Rational(1, 5), -Rational(3, 5)))
ck('Jun25 q11a', '((13)÷(5), 1, (9)÷(5))', V(2, 1, 3) - Rational(3, 5) * V(-1, 0, 2) == V(Rational(13, 5), 1, Rational(9, 5)))
ck('Jun25 q11b', 'a = -(1)÷(2)', V(-Rational(1, 2), 2, 1) * 2 == V(-1, 4, 2)); ck('Jun25 q11b', '= (√(5))÷(√(21))', zero(V(-1, 2, 1).cross(V(-1, 4, 2)).norm() / V(-1, 4, 2).norm() - sqrt(5) / sqrt(21)))
q4 = expand((x**2 - x + 2) * (x**2 + 9))
ck('Jun25 q12', 'c = 11', q4 == x**4 - x**3 + 11 * x**2 - 9 * x + 18); ck('Jun25 q12', 'd = -9', all(zero(q4.subs(x, q)) for q in (3 * I, -3 * I))); ck('Jun25 q12', 'Root (1+√(7)i)÷(2)', zero((x**2 - x + 2).subs(x, (1 + sqrt(7) * I) / 2)))
Y = x**2 * log(x) + x**2 - 1
ck('Jun25 q13a', 'y=x²+x²ln(x)-1', zero(x * diff(Y, x) - 2 * Y - 2 - x**2) and Y.subs(x, 1) == 0); ck('Jun25 q13a', 'x = (1)÷(e^((3)÷(2)))', zero(diff(Y, x).subs(x, exp(-Rational(3, 2))))); ck('Jun25 q13b', '(b) min', diff(Y, x, 2).subs(x, exp(-Rational(3, 2))) > 0)
ck('Jun25 q14a', 'The same as the left side: shown', zero((cosh(x)**2 + sinh(x)**2 - cosh(2 * x)).rewrite(exp))); ck('Jun25 q14b', 'Area = 1×1 = 1', simplify(Matrix([[cosh(x), sinh(x)], [sinh(x), cosh(x)]]).det()) == 1)
q = log((sqrt(6) + sqrt(10)) / 2); ck('Jun25 q14c', 'x=ln((√(6)+√(10))÷(2))', near(cosh(q)**2 + sinh(q)**2, 4) and q > 0)
w = 3 * exp(I * th) / (3 - exp(4 * I * th)); q = Rational(2, 5)
ck('Jun25 q15a', 'z = 10-6cos(4θ)', near(((3 - exp(4 * I * q)) * (3 - exp(-4 * I * q))) - 10 + 6 * cos(4 * q), 0)); ck('Jun25 q15b', 'C = (9cos(θ)-3cos(3θ))÷(10-6cos(4θ))', near(re(N(w.subs(th, q))) - (9 * cos(q) - 3 * cos(3 * q)) / (10 - 6 * cos(4 * q)), 0) and near(sum(cos((4 * j + 1) * q) / 3**j for j in range(60)), complex(re(N(w.subs(th, q))))))
f = (x + 3) / sqrt(x**2 + 9)
ck('Jun25 q16a', 'or 2+ln(27)', near(Integral(f, (x, 0, 4)).evalf(), float(2 + log(27)))); ck('Jun25 q16b', 'Volume=π(6ln((5)÷(3))+4)', near(pi * Integral(f**2, (x, 0, 4)).evalf(), float(pi * (6 * log(Rational(5, 3)) + 4))))
H = 20 - 20 * exp(-t / 5)
ck('Jun25 q17a', 'h=20-(20)÷(e^((t)÷(5)))', zero(diff(H, t) - (20 - H) / 5) and H.subs(t, 0) == 0); ck('Jun25 q17a', '= 12.64241118', near(H.subs(t, 5), 12.64241118))
s = dsolve(Function('h')(t).diff(t, 2) + Rational(3, 10) * Function('h')(t).diff(t) + Rational(2, 100) * Function('h')(t) - Rational(2, 5), Function('h')(t)).rhs
H = a * exp(-t / 10) + b * exp(-t / 5) + 20
ck('Jun25 q17b', 'p = 20', limit(s, t, oo) == 20); H = H.subs({a: -11, b: -9}); ck('Jun25 q17b', 'a = -11, b = -9', H.subs(t, 0) == 0 and diff(H, t).subs(t, 0) == Rational(29, 10) and zero(diff(H, t, 2) + Rational(3, 10) * diff(H, t) + H / 50 - Rational(2, 5))); ck('Jun25 q17b', '= 10.01724777', near(H.subs(t, 5), 10.01724777))
print('passed %d of %d' % (passed, total))
