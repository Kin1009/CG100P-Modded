#!/usr/bin/env python3
"""Free Body (src/x_freebody.c): the engine, from the host harness.
    fbtest.py [-v] [--update]
1. Builds tests/fbtest.c with the sanitizers and runs every problem below.
2. Each answer is compared with its own SymPy value (worked by hand or by
   SymPy's solve from the equilibrium equations written out here), at random
   values of the letters. Sentences (verdicts, angles) must appear as given.
3. The whole output (every Working line) must equal fbtest_expected.txt
   (--update after reading the new lines)."""
import os, random, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = HERE + '/../src'
VERBOSE, UPDATE = '-v' in sys.argv, '--update' in sys.argv
sys.path.insert(0, os.path.expanduser('~/dev/cg100/venv/lib/python3.12/site-packages'))
try:
    import sympy as sp
except ImportError:
    py = os.path.expanduser('~/dev/cg100/venv/bin/python3')
    if os.path.exists(py) and sys.executable != py:
        os.execv(py, [py] + sys.argv)
    raise

TH = 'theta'
# name, the problem (harness lines), answers {unknown: SymPy text}, sentences that must appear
CASES = [
 ('rod hinged at a wall, string at 30 deg: hinge reaction', '''
P A xy 0 0
P B xy 4 0
P G xy 2 0
F dir G 3 0 0 5G - - -
F dir B 2 0 1 T 30 - -
F comp A - 0 0 X Y - -
E MOM A 0 -
E H - 0 -
E V - 0 -
E TOTAL 2 0 -
S''', {'T': '5*G', 'X': '5*sqrt(3)*G/2', 'Y': '5*G/2', 'Total force': '5*G'},
  ['1. M(A): T sin 30°×4=5G×2', '3. R(↑): T sin 30°+Y=5G', 'at 30° above the horizontal, to the right', 'T=5G =49']),
 ('ladder, smooth wall, rough ground: least mu', '''
P A xy 0 0
P B polar A 2A theta
P G polar A A theta
F dir G 3 0 0 W - - -
F dir A 1 0 2 R - F -
F dir B 2 0 0 N - - -
E MOM A 0 -
E V - 0 -
E H - 0 -
G 0
S''', {'R': 'W', 'F': 'W/(2*tan(theta))', 'N': 'W/(2*tan(theta))', 'F≤μR: μ≥': '1/(2*tan(theta))'},
  ['1. M(A): N×2A sin θ=W×A cos θ', '2. R(↑): R=W', '3. R(→): F=N']),
 ('y421 jun19 Q13a step-ladder: two bodies, moments on each, show T', '''
P A xy 0 4Acos(theta)
P B xy -4Asin(theta) 0
P C xy 4Asin(theta) 0
P D on A B A
P E on A C A
P M on A B 2A
P F on B A X
F dir M 3 0 0 W - - -
F dir F 3 0 0 4W - - -
F dir B 1 0 0 R - - -
F dir C 1 1 0 S - - -
F toward D E 2 0 T - - -
F comp A - 2 0 X Y - -
E MOM A 1 -
E MOM A 0 -
E V - 2 -
E SHOW - 0 T=W(1+2X/A)tan(theta)
U T R S
G 0
S''', {'T': 'W*(1+2*X/A)*tan(theta)', 'S': 'W*(A+2*X)/(4*A)', 'R': '5*W-W*(A+2*X)/(4*A)'},
  ['1. Body 2 M(A): S×4A sin θ=T×A cos θ', '2. Body 1 M(A): W×2A sin θ+4W×(4A-X) sin θ+T×A cos θ=R×4A sin θ',
   '3. R(↑): R+S=W+4W', 'As printed:']),
 ('rod hinged at a wall, string to a point on the wall', '''
P A xy 0 0
P B xy 2 0
P G xy 1 0
P C xy 0 1.5
F dir G 3 0 0 40 - - -
F toward B C 0 0 T - - -
F comp A - 0 0 X Y - -
E MOM A 0 -
E H - 0 -
E V - 0 -
E TOTAL 2 0 -
S''', {'T': 'Rational(100,3)', 'X': 'Rational(80,3)', 'Y': '20', 'Total force': 'Rational(100,3)'},
  ['1. M(A): T(3/5)×2=40', 'at 36.87° above the horizontal, to the right']),
 ('block pushed at the top: slide or topple (numbers)', '''
P A xy 0 0
P G xy -1 2
P Q xy -2 4
F dir G 3 0 0 20 - - -
F dir Q 0 0 0 P - - -
F dir A 1 0 0 R - F 0.4
E MOM A 0 -
E H - 0 -
E V - 0 -
E SLIDE 2 0 -
U P R F
S''', {'P': '5', 'R': '20', 'F': '5'},
  ['1. M(A): 20=P×4', 'About to topple: F=5, μR=8', 'F<μR: it topples first']),
 ('block pushed at height H: slide or topple (letters)', '''
P A xy 0 0
P G xy -B C
P Q xy -2B H
F dir G 3 0 0 W - - -
F dir Q 0 0 0 P - - -
F dir A 1 0 0 R - F -
E MOM A 0 -
E H - 0 -
E V - 0 -
E SLIDE 2 0 -
U P R F
S''', {'P': 'W*B/H', 'R': 'W', 'F': 'W*B/H', 'It topples first if μ>': 'B/H'},
  ['1. M(A): W×B=P×H']),
 ('beam on two supports, letters', '''
P A xy 0 0
P B xy L 0
P G xy L/2 0
P C xy X 0
F dir G 3 0 0 W - - -
F dir C 3 0 0 2W - - -
F dir A 1 0 0 R - - -
F dir B 1 0 0 S - - -
E MOM A 0 -
E V - 0 -
S''', {'S': 'W/2+2*W*X/L', 'R': '5*W/2-2*W*X/L'},
  ['1. M(A): S×L=W×L/2+2W×X', '2. R(↑): R+S=W+2W']),
 ('lamina on three supports (plan view)', '''
P A xy 0 0
P B xy 4 0
P C xy 2 2
P G xy 2 1
F out G 1 0 0 W - - -
F out A 0 0 0 P - - -
F out B 0 0 0 Q - - -
F out C 0 0 0 S - - -
E MOMX A 0 -
E MOMY A 0 -
E V - 0 -
U P Q S
S''', {'S': 'W/2', 'Q': 'W/4', 'P': 'W/4'},
  ['1. M(Ax): S×2=W', '2. M(Ay): Q×4+S×2=W×2', '3. R(↑): P+Q+S=W']),
 ('a couple balancing two forces', '''
P A xy 0 0
P B xy 3 0
F dir A 1 0 0 5 - - -
F dir B 3 0 0 5 - - -
F couple A - 0 0 C - - -
E MOM A 0 -
S''', {'C': '15'}, ['1. M(A): C=5×3', 'Couple: 15 anticlockwise']),
 ('y421 jun19 Q1: three forces form a couple: k, then its size and sense', '''
P O xy 0 0
P P xy 3 0
P Q xy 0 4
F comp O - 0 0 -4 0 - -
F comp P - 0 0 1 2 - -
F comp Q - 0 0 K -2 - -
E H - 0 -
E MSUM O 0 -
S''', {'K': '3', 'M(O)': '-6'}, ['1. R(→): 1+K=4', 'M(O)=2×3-K×4', 'Couple: 6 clockwise']),
 ('y421 jun23 Q11a prism against a wall, friction at both: show P', '''
P A xy 0 0
P B xy 3sin(theta) 3cos(theta)
P C xy -12cos(theta) 12sin(theta)
P G xy sin(theta)-4cos(theta) cos(theta)+4sin(theta)
F dir G 3 0 0 15 - - -
F dir B 2 0 0 P - - -
F dir A 1 0 2 R - F 1/2
F dir C 0 0 2 N - S 1/2
E H - 0 -
E V - 0 -
E FRIC 2 0 -
E FRIC 3 0 -
E MOM A 0 -
E SHOW - 0 P=(40cos(theta)+95sin(theta))/(16sin(theta)-13cos(theta))
U P R F N S
S''', {'P': '(40*cos(theta)+95*sin(theta))/(16*sin(theta)-13*cos(theta))'},
  ['1. R(→): F+N=P', '2. R(↑): R=15+S', '3. F=R/2', '4. S=N/2', 'As printed:']),
 ('y431 Nov20 Q5c rod held by a force at theta to the vertical, limiting: theta', '''
P A xy 0 0
P B polar A 2A 60
P D polar A A 60
P C polar A 6A/5 60
F dir D 3 0 0 3MG - - -
F dir B 3 0 0 MG - - -
F dir C 1 0 0 T theta - -
F dir A 1 0 2 R - F 3/4
E MOM A 0 -
E H - 0 -
E V - 0 -
E FRIC 3 0 -
U T R F theta
G 0
S''', {'tan θ': '(Rational(3,4))/(18*sqrt(3)-25)'},
  ['2. R(→): F=T sin θ', '3. R(↑): T cos θ+R=3GM+GM', '4. F=3R/4', 'θ=6.923°']),
 ('y431 Nov21 Q2 ladder with the contact forces given: W, mu, theta', '''
P A xy 0 0
P B polar A 2A theta
P D polar A A theta
F dir D 3 0 0 W - - -
F dir A 1 0 2 R - F -
F dir B 2 0 0 20 - - -
E H - 0 -
E TOTAL 1 0 70
E V - 0 -
E FRIC 1 0 -
E MOM A 0 -
U F R W mu theta
S''', {'F': '20', 'R': '30*sqrt(5)', 'W': '30*sqrt(5)', 'μ': '2*sqrt(5)/15', 'tan θ': '3*sqrt(5)/4'},
  ['1. R(→): F=20', '2. R²+F²=70²', '3. R(↑): R=W', '4. F=μR', '5. M(A): 20×2A sin θ=W×A cos θ', 'θ=59.193°']),
 ('block on a rough slope held by P, about to slide down', '''
P O xy 0 0
F dir O 3 0 0 5G - - -
F dir O 0 0 0 P 30 - -
F dir O 1 0 2 R 30 F 0.2
E PERP - 0 30
E ALONG - 0 30
E FRIC 2 0 -
S''', {'R': '5*G*sqrt(3)/2', 'F': 'G*sqrt(3)/2', 'P': '5*G/2-G*sqrt(3)/2'},
  ['1. R(perp): R=5G cos 30°', '2. R(along): P+F=5G sin 30°', '3. F=R/5']),
 ('rod on a smooth peg, rough ground: least mu', '''
P A xy 0 0
P B polar A 4 30
P G polar A 2 30
P C polar A 3 30
F dir G 3 0 0 W - - -
F perp C B 0 0 N - - -
F dir A 1 0 2 R - F -
E MOM A 0 -
E H - 0 -
E V - 0 -
G 0
S''', {'N': 'sqrt(3)*W/3', 'F': 'sqrt(3)*W/6', 'R': 'W/2', 'F≤μR: μ≥': 'sqrt(3)/3'},
  ['1. M(A): N×3=W×2 cos 30°', '2. R(→): F=N sin 30°', '3. R(↑): N cos 30°+R=W']),
 ('smooth ring: the same tension both sides', '''
P O xy 0 0
F dir O 3 0 0 W - - -
F dir O 1 0 0 T 30 - -
F dir O 1 0 1 T 60 - -
F dir O 2 0 0 P - - -
E V - 0 -
E H - 0 -
U T P
S''', {'T': '(sqrt(3)-1)*W', 'P': '(2-sqrt(3))*W'},
  ['1. R(↑): T cos 30°+T cos 60°=W', '2. R(→): T sin 60°=T sin 30°+P']),
 ('plank on two supports: range of x from R >= 0', '''
P A xy 0 0
P C xy 1 0
P D xy 4 0
P G xy 3 0
P Q xy X 0
F dir G 3 0 0 100 - - -
F dir Q 3 0 0 300 - - -
F dir C 1 0 0 R - - -
F dir D 1 0 0 S - - -
E MOM D 0 -
E MOM C 0 -
E COND - 0 R
E COND - 0 S
S''', {'R': '(1300-300*X)/3', 'S': '(300*X-100)/3'},
  ['R≥0: X≤13/3', 'S≥0: X≥1/3']),
 ('block pushed along a rough floor: does it slide', '''
P O xy 0 0
F dir O 3 0 0 30 - - -
F dir O 0 0 0 10 - - -
F dir O 1 0 0 R - F 0.4
E H - 0 -
E V - 0 -
S''', {'R': '30', 'F': '10'}, ['F=10, μR=12: it does not slide']),
 ('A-frame: two rods hinged at the top, string between the midpoints: hinge force', '''
P A xy 0 2Acos(theta)
P B xy -2Asin(theta) 0
P C xy 2Asin(theta) 0
P M on A B A
P N on A C A
F dir M 3 0 0 W - - -
F dir N 3 1 0 W - - -
F dir B 1 0 0 R - - -
F dir C 1 1 0 S - - -
F toward M N 2 0 T - - -
F comp A - 2 0 X Y - -
E V - 2 -
E MOM A 0 -
E MOM A 1 -
E H - 0 -
E V - 0 -
G 0
S''', {'R': 'W', 'S': 'W', 'T': 'W*tan(theta)', 'X': '-W*tan(theta)', 'Y': '0'},
  ['2. Body 1 M(A): W×A sin θ+T×A cos θ=R×2A sin θ', '4. Body 1 R(→): T+X=0']),
]

def build():
    cas = [SRC + '/' + f for f in ('cas.c', 'cas_alg.c', 'cas_int.c', 'cas_trig.c', 'cas_ineq.c', 'cas_sim.c',
                                   'cas_series.c', 'cas_ode.c', 'cas_tools.c')]
    exe = '/tmp/fbtest_%d' % os.getuid()
    subprocess.run(['gcc', '-w', '-O1', '-g', '-fsanitize=address,undefined', '-DFB_HOST', '-I' + SRC, '-o', exe,
                    HERE + '/fbtest.c', SRC + '/x_freebody.c'] + cas + ['-lm'], check=True)
    return exe

def value(text, subs):
    names = {c: sp.Symbol(c, positive=True) for c in 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'}
    names.update(theta=sp.Symbol('theta', positive=True), mu=sp.Symbol('mu', positive=True), pi=sp.pi,
                 sqrt=sp.sqrt, Rational=sp.Rational, sin=sp.sin, cos=sp.cos, tan=sp.tan, atan=sp.atan)
    e = sp.sympify(text.replace('F0', 'mu'), locals=names)
    return complex(e.subs(subs).evalf())

def main():
    exe = build()
    out_all, passed, total = [], 0, 0
    rnd = random.Random(7)
    for name, prob, want, texts in CASES:
        p = subprocess.run([exe], input='# ' + name + prob + '\n', capture_output=True, text=True)
        out = p.stdout + p.stderr
        out_all.append(out)
        rows = [l for l in out.split('\n') if l[:2] in ('W ', 'R ')]
        problems = []
        if p.returncode: problems.append('exit %d' % p.returncode)
        g98 = 'G 0' not in prob
        for key, expect in want.items():
            found = False
            for l in rows:
                body, _, cas = l[2:].partition(' | ')
                if not (body.startswith(key + '=') or (key.endswith('≥') or key.endswith('>')) and body.startswith(key)
                        or key == 'tan θ' and ': tan θ=' in body) or not cas.strip():
                    continue
                if l[0] == 'W' and key != 'tan θ': continue
                found = True
                for trial in range(3):
                    subs = {sp.Symbol(c, positive=True): rnd.uniform(1.2, 2.5) for c in 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'}
                    subs[sp.Symbol('theta', positive=True)] = rnd.uniform(0.75, 1.0)
                    if g98: subs[sp.Symbol('G', positive=True)] = 9.8
                    a, b = value(cas, subs), value(expect, subs)
                    if abs(a - b) > 1e-9 * (1 + abs(b)):
                        problems.append('%s: got %s, want %s' % (key, cas, expect))
                        break
                break
            if not found: problems.append('no answer for ' + key)
        for t in texts:
            if not any(t in l for l in rows): problems.append('missing line: ' + t)
        total += 1
        passed += not problems
        if problems or VERBOSE:
            print(('FAIL ' if problems else 'ok   ') + name)
            for pr in problems: print('     ' + pr)
            if VERBOSE or problems: print(out)
    text = ''.join(out_all)
    gold = HERE + '/fbtest_expected.txt'
    if UPDATE:
        open(gold, 'w').write(text)
    else:
        same = os.path.exists(gold) and open(gold).read() == text
        total += 1
        passed += same
        if not same: print('FAIL the Working lines differ from fbtest_expected.txt (-v to see them, --update when read)')
    print('passed %d of %d' % (passed, total))
    sys.exit(passed != total)

main()
