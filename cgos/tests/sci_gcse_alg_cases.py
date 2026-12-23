"""GCSE Maths' algebra, functions, sequences, proof and graphs cases for scitest.py (sci_chem_cases.py says how they are written).
Expected values are the mark schemes' (paper: June 2022 to 2024) or worked by hand or with SymPy, never from the forms.
As sciplay.expression: {a}/{b} a fraction, #{a} a root, #4{a} a 4th root, ^{12} a power, ≤ ≥ the signs in TOOLS."""
SUBJECT = 'GCSE Maths'
def q(paper, **k): return dict(k, paper=paper)
EXP, FAC, FRA, SUB, SOL, TWO, INE, REG, IDE = 'Expand Brackets', 'Factorise', 'Algebraic Fractions', 'Change the Subject', 'Solve an Equation', 'Two Equations', 'Inequality', 'Inequalities: Region', 'Identity: Find a and b'
SHP, TOT, PRF = 'Shapes with x', 'Total with x', 'Algebraic Proof'
FUN, NTH, LET, ITE, ROO = 'Functions f, g, fg', 'nth Term of a Sequence', 'Sequence with Letters', 'Iteration, Next Term', 'Root Between, Rearrange'
LIN, CIR, QUA, MOV, CUR, PTS = 'Straight Line', 'Circle, Tangent', 'Quadratic Graph', 'Move a Graph', 'Curve: Gradient, Area', 'Letters from Points'
CASES = [
 # --- Expand, factorise, fractions
 (EXP, 'Expression=(x-2)(x+5)(2x-1)', {'Expanded': '2x3+5x2-23x+10'}, dict(work=['=x^{2}+3x-10', '2x^{3}-x^{2}+6x^{2}-3x-20x+10'], miss='', bad='Expression=x=3')),
 (EXP, 'Expression=(x+1)(x+2)(x+3); Show that=x^3+6x^2+11x+6', {'Expanded': 'x3+6x2+11x+6', 'As printed': 'yes'}, dict(work=['as required'])),
 (EXP, 'Expression=(x+1)(x+2)(x+3); Show that=x^3+6x^2+12x+6', {'As printed': 'no'}, {}),
 (EXP, 'Expression=(2x+3)(x-4)', {'Expanded': '2x2-5x-12'}, dict(work=['2x^{2}-8x+3x-12'])),
 (FAC, 'Expression=15x^3+3x^2y', {'Factorised': '3x2(5x+y)'}, q('edx-jun22-2H 1c', miss='')),
 (FAC, 'Expression=a^2-b^2', {'Factorised': '(a-b)(a+b)'}, q('edx-jun23-3H 15a')),
 (FAC, 'Expression=9x^2-16y^2', {'Factorised': '(3x-4y)(3x+4y)'}, {}),
 (FAC, 'Expression=6ab-9b^2', {'Factorised': '3b(2a-3b)'}, {}),
 (FAC, 'Expression=2x^2+5x-3', {'Factorised': '(2x-1)(x+3)'}, {}),
 (FRA, 'Expression={x^2-x-6}/{2x^2-5x-3}', {'One fraction': '(x+2)/(2x+1)'}, q('edx-jun23-2H 14', work=['{(x+2)(x-3)}/{(2x+1)(x-3)}'], miss='')),
 (FRA, 'Expression={3}/{x+1}+{2}/{x-1}', {'One fraction': '(5x-1)/(x2-1)', 'Factorised': '(5x-1)/((x-1)(x+1))'}, {}),     # 3x-3+2x+2
 (FRA, 'Expression={x^2-9}/{x^2+3x}', {'One fraction': '(x-3)/x'}, {}),
 # --- Rearranging and solving
 (SUB, 'Formula=d=3p+4; Make the subject=p', {'p': '(d-4)/3'}, q('edx-jun22-3H 2b', miss='Formula=d=3p+4', bad='Formula=y=x^2+3x; Make the subject=x')),
 (SUB, 'Formula=y={ax+b}/{cx+d}; Make the subject=x', {'x': '(dy-b)/(a-cy)'}, dict(work=['Take x out as a factor'])),
 (SUB, 'Formula=v^2=u^2+2as; Make the subject=s', {'s': '(v2-u2)/(2a)'}, {}),
 (SUB, 'Formula=a={3b}/{b-2}; Make the subject=b', {'b': '2a/(a-3)'}, {}),                         # ab-2a=3b
 (SOL, 'Equation=5(2x-1)=6x+9', {'x': '3.5'}, q('aqa-jun22-2H 5', miss='', bad='Equation=3x+2y=5')),
 (SOL, 'Equation=x^2+x-90=0; The answer=Positive', {'x': '9'}, q('aqa-jun22-3H 19b', work=['(x-9)(x+10)=0', 'must be more than 0'])),
 (SOL, 'Equation=3x^2-6x-39=0', {'x, 1st': '4.74', 'x, 2nd': '-2.74'}, dict(work=['d=1, e=14, f=1'])),            # 1+-root 14 = 4.7417
 (SOL, 'Equation=x^2+6x+4=0; Method=Completing', {'x, 1st': '-0.764', 'x, 2nd': '-5.24'}, dict(work=['(x+3)^{2}=5'])),
 (SOL, 'Equation={x}/{3}+{x-1}/{2}=7', {'x': '9'}, {}),                                             # 2x+3x-3=42
 (SOL, 'Equation=x^2+4=0', {'Solutions': 'none'}, {}),
 (SOL, 'Equation=3(x+2)=3x+6', {'Solutions': 'True for every x'}, dict(work=['Both sides are the same: true for every x'])),
 (SOL, 'Equation=2(y+1)=2y+2', {'Solutions': 'True for every y'}, {}),
 (SOL, 'Equation={1}/{x}={1}/{x}', {'Solutions': 'True for every x'}, dict(work=['But not where you would divide by 0'])),
 (SOL, 'Equation=3(x+2)=3x+7', {'Solutions': 'none'}, {}),
 (TWO, 'Equation 1=3x+2y=4; Equation 2=4x+5y=17', {'x': '-2', 'y': '5'}, dict(miss='Equation 1=3x+2y=4', bad='Equation 1=x+y=4; Equation 2=x+y=5')),
 (TWO, 'Equation 1=x^2+y^2=25; Equation 2=y=x+1', {'1st solution': 'x=3, y=4', '2nd solution': 'x=-4, y=-3'}, {}),
 (TWO, 'Equation 1=y=x^2-3x+1; Equation 2=y=2x-5', {'1st solution': 'x=3, y=1', '2nd solution': 'x=2, y=-1'}, {}),
 (IDE, 'Left side=(a-3)x^2+2b; Right side=5x^2+12', {'a': '8', 'b': '6'}, q('aqa-jun23-2H 8', miss='Left side=x+1', bad='Left side=x=1; Right side=x')),
 (IDE, 'Left side=(x+a)^2+b; Right side=x^2+6x+1', {'a': '3', 'b': '-8'}, {}),
 (IDE, 'Left side=a(x+4)+3x; Right side=5x+b', {'a': '2', 'b': '8'}, {}),
 (INE, 'Inequality=x^2-49>0; And a 2nd=5x^2-31x-72>0', {'Solution': 'x<-7 or x>8'}, q('edx-jun22-2H 22', miss='', bad='Inequality=x=3')),
 (INE, 'Inequality=3x-5<7', {'Solution': 'x<4'}, {}),
 (INE, 'Inequality=7-2x≤1', {'Solution': 'x≥3'}, {}),
 (REG, '1st=y>1; 2nd=x+y≤6; 3rd=y≤2x', {'Corner 1 of R': '(5, 1)', 'Corner 2 of R': '(0.5, 1)', 'Corner 3 of R': '(2, 4)'}, dict(miss='', bad='1st=y=3')),
 (REG, '1st=x≥0; 2nd=y≥0; 3rd=2x+y≤8', {'Corner 1 of R': '(0, 0)', 'Corner 2 of R': '(0, 8)', 'Corner 3 of R': '(4, 0)'}, dict(work=['through (0, 8) and (4, 0)'])),
 # --- Equations from words
 (SHP, '1st shape=Area: triangle; Its lengths=6x,8; 2nd shape=Area: rectangle; Its lengths =4x-1,5; They=1st is more by; Value=10', {'x': '1.25'}, q('edx-jun23-2H 5', work=['24x-(20x-5)=10'], miss='1st shape=Area: triangle', bad='1st shape=Area: rectangle; Its lengths=x,2; Value=-4')),
 (SHP, '1st shape=Area: rectangle; Its lengths=x+3,x-2; Value=36', {'x': '6', 'Area': '36'}, dict(work=["x=-7 can't be"])),
 (SHP, '1st shape=Right angle; Its lengths=x,x+7,13', {'x': '5'}, dict(work=['2x^{2}+14x-120=0'])),          # 5, 12, 13
 (SHP, '1st shape=Perimeter: rectangle; Its lengths=2x+1,x; 2nd shape=Perimeter: all sides; Its lengths =x+4,x+4,x+4', {'x': '3.33'}, {}),   # 6x+2=3x+12
 (SHP, '1st shape=Area: trapezium; Its lengths=x,x+4,6; Value=30', {'x': '3', 'Area': '30'}, {}),          # 3(2x+4)=30
 (TOT, 'Each one=x,2x,2x-6; Value=54', {'x': '12', 'Each one': '12, 24, 18', 'Ratio 1 : n': '1 : 2 : 1.5'}, q('edx-jun22-3H 3', work=['5x-6=54'], miss='', bad='Each one=x; Value=3')),
 (TOT, 'Each one=x,{5x}/{3},{4x}/{3}; Show the equation=4x', {'Total': '4x', 'As printed': 'yes'}, q('edx-jun24-3H 10')),
 (TOT, 'Each one=x,x+3; They=Multiply; Value=40; x is=Positive', {'x': '5', 'Each one': '5, 8'}, {}),
 (TOT, 'Each one=x,x+2,x+7; They=Have the mean; Value=9', {'x': '6', 'Each one': '6, 8, 13'}, {}),
 (PRF, 'The numbers are=Consecutive triangular; Expression=a+b; Prove it is=A square', {'Proved': 'a square number'}, q('edx-jun23-3H 13', work=['{(n+1)(n+2)}/{2}', '=(n+1)^{2}'], miss='The numbers are=Consecutive', bad='The numbers are=Consecutive; Expression=a+x; Prove it is=Odd')),
 (PRF, 'The numbers are=A gap apart; Gap=6; Expression=ab+9; Prove it is=A square', {'Proved': 'a square number'}, q('aqa-jun23-3H 19', work=['=(n+3)^{2}'])),
 (PRF, 'The numbers are=Consecutive odd; Expression=b^2-a^2; Multiple of=8', {'Proved': 'a multiple of 8'}, dict(work=['=8(n+1)'])),
 (PRF, 'The numbers are=In n already; Expression=(2n+3)^2-(2n-3)^2; Multiple of=8', {'Proved': 'a multiple of 8'}, dict(work=['=24n', '=8(3n)'])),
 (PRF, 'The numbers are=Consecutive; Expression=a+b+c; Multiple of=6', {'Always true': 'no', 'One that breaks it': 'n=2'}, dict(work=['n=2 gives 9'])),      # 3n+3: n=1 gives 6
 (PRF, 'The numbers are=Any two odd; Expression=a+b; Prove it is=Even', {'Proved': 'even'}, {}),
 (PRF, 'The numbers are=In n already; Expression=n^2-6n+10; Prove it is=Always positive', {'Proved': 'positive'}, dict(work=['(n-3)^{2}+1'])),
 (PRF, 'The numbers are=Consecutive; Expression=a^2; Prove it is=Always positive', {'Always true': 'no', 'One that breaks it': 'n=0'}, {}),
 # --- Functions and sequences
 (FUN, 'f(x)=x-3; g(x)=4x-7; Work out=fg(6)', {'fg(6)': '14'}, q('aqa-jun24-3H 19a', miss='f(x)=x-3; Work out=gf(2)')),
 (FUN, 'f(x)=x-3; g(x)=4x-7; Work out=(f(x))^2=g(x)', {'x, 1st': '8', 'x, 2nd': '2'}, q('aqa-jun24-3H 19b')),       # x^2-10x+16
 (FUN, 'f(x)=3x; g(x)=x^2; Work out=fg(x)', {'fg(x)': '3x2'}, q('aqa-jun22-3H 22')),
 (FUN, 'f(x)={12}/{x+1}; g(x)=5-3x; Work out=fg(1)', {'fg(1)': '4'}, q('edx-jun24-3H 16b')),
 (FUN, 'f(x)={12}/{x+1}; g(x)=5-3x; Work out=g^{-1}(4)', {'g-1(4)': '0.333', 'g-1(4) exactly': '1/3'}, q('edx-jun24-3H 16c')),
 (FUN, 'f(x)=x^2+6x; g(x)=2x+4; Work out=fg(x); Show that=4x^2+28x+40', {'fg(x)': '4x2+28x+40', 'As printed': 'yes'}, q('aqa-jun23-3H 18a', work=['(2x+4)^{2}+6(2x+4)'])),
 (FUN, 'f(x)=2x+5; Work out=3f(x)-12f^{-1}(x)', {'3f(x)-12f-1(x)': '45'}, q('aqa-jun22-2H 25')),
 (FUN, 'f(x)=3x-1; g(x)=x^2; Work out=gf(2)', {'gf(2)': '25'}, {}),
 (FUN, 'f(x)={x+1}/{x-2}; Work out=f^{-1}(x)', {'f-1(x)': '(2x+1)/(x-1)'}, {}),
 (NTH, 'First terms=3,20,47,84', {'Sequence': 'quadratic', 'nth term': '5n2+2n-4'}, q('aqa-jun23-2H 19', work=['Second differences: 10, 10'], miss='First terms=3,20', bad='First terms=1,2,4,9')),
 (NTH, 'First terms=3,9,17,27; Find=10', {'nth term': 'n2+3n-1', 'Term 10': '129'}, q('edx-jun23-2H 15')),
 (NTH, 'First terms=5,8,11,14; Is this=98', {'nth term': '3n+2', 'Is 98 a term?': 'yes, term 32'}, {}),
 (NTH, 'First terms=2,6,18; Find=6', {'Sequence': 'geometric', 'Term 6': '486'}, {}),
 (NTH, 'First terms=2,5,7,12,19; Find=8', {'Sequence': 'Fibonacci type', 'Term 8': '81'}, {}),
 (LET, 'Sequence=Geometric; Terms=y-4,y+2,3y+1', {'y, 1st': '8', 'y, 2nd': '-0.5'}, q('edx-jun24-3H 20b', work=['(y+2)^{2}=(y-4)(3y+1)'], miss='Sequence=Geometric')),
 (LET, 'Sequence=Arith; Terms=x-4,x+2,3x+1', {'x': '3.5'}, q('edx-jun24-3H 20a')),
 (LET, 'Sequence=Fib; Terms=a,b; Term number=3; Its value=7; Another=6; Its value =29', {'a': '3', 'b': '4'}, {}),
 (LET, 'Sequence=Geometric; Terms=x,x+4,x+12', {'x': '4', 'Common ratio': '2'}, {}),                      # x^2+8x+16=x^2+12x
 (ITE, 'First=8; Next=0.55x; How many=4', {'x4': '1.331'}, q('edx-jun24-3H 17', miss='First=8')),
 (ITE, 'First=30000; Next=ax+800; 2nd=30200; How many=3', {'a': '0.98', 'x3': '30396'}, q('edx-jun22-3H 20')),
 (ITE, 'First=1; Next=#{5x+1}', {'Answer to 3 d.p.': '5.193'}, {}),                                    # (5+root 29)/2 = 5.19258
 (ITE, 'First=4; Next=ax+b; 2nd=11; 3rd=25; How many=4', {'a': '2', 'b': '3', 'x4': '53'}, {}),
 (ROO, 'Equation=x^4-x^2-5=0; Rearranged=#4{x^2+5}', {'Rearranged': 'yes, line by line'}, q('edx-jun23-2H 17a', work=['x^{4}=x^{2}+5'], miss='Equation=x^4-x^2-5=0', bad='Equation=x^4-x^2-5=0; Rearranged=#{x+1}')),
 (ROO, 'Equation=x^3-5x+1=0; Between=0; and=1; Rearranged={x^3+1}/{5}', {'A root in between': 'yes', 'Rearranged': 'yes, line by line'}, dict(work=['a change of sign'])),
 (ROO, 'Equation=x^2=5x+1; Between=5; and=6', {'A root in between': 'yes'}, {}),
 (ROO, 'Equation=x^2=5x+1; Between=1; and=2', {'A root in between': 'not shown: no change of sign'}, {}),
 # --- Graphs
 (LIN, 'Its equation=y=ax-1; Points on it=(7,13); 2nd line=Another; Its equation =5y-3x=4', {'a': '2', 'Gradient, 2nd line': '0.6', 'Greater gradient': '1st line'}, q('aqa-jun23-2H 16', miss='', bad='Its equation=y=x^2')),
 (LIN, 'Its equation=y=2x+3; 2nd line=Another; Its equation =5y-10x+4=0', {'The two lines are': 'parallel'}, q('edx-jun22-2H 12')),
 (LIN, 'Points on it=(2,8),(6,15); 2nd line=At right; It goes through=(7,1)', {'Gradient': '1.75', '2nd line, no fractions': '4x+7y=35'}, {}),
 (LIN, 'Points on it=(1,3),(4,9)', {'Equation': 'y=2x+1', 'Midpoint': '(5/2, 6)', 'Length between them': '6.71'}, {}),
 (LIN, 'Its equation=3x+2y=12; 2nd line=Parallel; It goes through=(4,5)', {'2nd line, no fractions': '3x+2y=22'}, {}),
 (LIN, 'Its equation=y=2x+3; 2nd line=At right; It goes through=(4,1); On the line=y=0', {'2nd line': 'y=-x/2+3', 'x when y=0': '6'}, {}),
 (CIR, "Circle's=x^2+y^2=25; Point on=(-3,4); Tangent goes=(-8,0)", {'Gradient of tangent': '0.75', 'Tangent, no fractions': '3x-4y=-25', 'Through (-8, 0)': 'no'}, dict(miss='', bad="Circle's=x^2+y^2=20; Point on=(5,1); Tangent goes=(1,1)")),
 (CIR, 'Point on=(2,6)', {'Equation': 'x2+y2=40', 'Tangent, no fractions': 'x+3y=20'}, {}),
 (CIR, "Circle's=x^2+y^2=20; Point on=(5,1)", {'The point is': 'outside the circle'}, {}),
 (QUA, 'Its equation=y=x^2-2x-2', {'Turning point': '(1, -3)', '1st root': '2.73', '2nd root': '-0.732'}, q('edx-jun23-3H 8a', miss='', bad='Its equation=2x+1')),
 (QUA, 'It crosses the x=-2,8', {'Turning point, x': '3'}, q('aqa-jun24-2H 5b')),
 (QUA, 'Its equation=2x^2-12x+5', {'Turning point': '(3, -13)', 'Completed square': '2(x-3)2-13'}, {}),
 (QUA, 'It crosses the x=-1,5; It crosses the y=-5', {'Equation': 'y=x2-4x-5', 'Turning point': '(2, -9)'}, {}),
 (QUA, 'Its equation=x^2-3x+1; Solve with=x^2-5x+2=0', {'Line to draw': 'y=2x-1', 'x, 1st': '4.56', 'x, 2nd': '0.438'}, {}),
 (QUA, 'Its equation=x^3-3x+1; Solve with=x^3-5x=0', {'Line to draw': 'y=2x+1'}, {}),
 (MOV, 'New graph=y=f(-x)+2; Point on=(2,5)', {'Reflection in the': 'y-axis', 'Translation': '2 up', '(2, 5) goes to': '(-2, 7)'}, q('edx-jun24-2H 21', miss='', bad='New graph=2f(x)')),
 (MOV, 'New graph=f(x)-4', {'Translation': '4 down', 'Vector, bottom (y)': '-4'}, q('edx-jun23-2H 21a')),
 (MOV, 'Equation before=x^2; Equation after=(x+3)^2', {'Translation': '3 left', 'Vector, top (x)': '-3', 'Vector, bottom (y)': '0'}, q('aqa-jun23-2H 26c')),
 (MOV, 'New graph=-f(x); Equation before=y=x^2', {'Reflection in the': 'x-axis', 'New equation, y': '-x2'}, q('aqa-jun23-2H 26b')),
 (MOV, 'Point on=(180,0); It moves to=(90,-5)', {'Translation': '90 left, 5 down', 'New graph, y': 'f(x+90)-5'}, {}),
 (MOV, 'Point on=(0.6,3); It moves to=(0.6,-3)', {'Reflection in the x-axis, y': '-f(x)', 'Translation': '6 down', 'New graph, y': 'f(x)-6'}, q('edx-nov22-3H 23b')),      # one point: a reflection fits as well
 (MOV, 'Point on=(-4,1); It moves to=(4,1)', {'Reflection in the y-axis, y': 'f(-x)', 'Translation': '8 right'}, {}),
 (MOV, 'Point on=(2,5); It moves to=(-2,-5)', {'Half turn about O, y': '-f(-x)', 'Translation': '4 left, 10 down'}, {}),
 (MOV, 'New graph=f(x-1)+4; Point on=(3,-2); Equation before=x^2-2x', {'(3, -2) goes to': '(4, 2)', 'New equation, y': 'x2-4x+7'}, {}),     # (x-1)^2-2(x-1)+4
 (CUR, '1st point=(1,4); 2nd point=(5,12)', {'Gradient, estimate': '2.00', 'It represents': 'speed at that time'}, dict(miss='1st point=(1,4)', bad='1st point=(1,4); 2nd point=(1,9)')),
 (CUR, 'The graph is=Speed; 1st point=(1,10); 2nd point=(4,4)', {'Gradient, estimate': '-2.00', 'It represents': 'acceleration at that time'}, {}),
 (CUR, 'The graph is=Speed; Work out=Area; Width=2; Heights=0,5,8,9; The curve=Over', {'Area, estimate': '35', 'It represents': 'distance travelled', 'It is an': 'underestimate'}, {}),
 (CUR, 'The graph is=Speed; Work out=Area; Width=5; Heights=12,10,6; The curve=Up', {'Area, estimate': '95', 'It is an': 'overestimate'}, {}),     # 55+40
 (PTS, 'Equation=y=k^{x}; Points on it=(3,27),(2,p); 2nd equation=y=x^2+c; Points on it =(2,p),(1.1,r)', {'k': '3', 'p': '9', 'c': '5', 'R': '6.21'}, dict(miss='Equation=y=k^{x}', bad='Equation=y=ax+b; Points on it=(1,2)')),
 (PTS, 'Equation=y=x^2+c; Points on it=(3,15),(7,w)', {'c': '6', 'w': '55'}, q('aqa-jun24-2H 14a')),
 (PTS, 'Equation=E={36}/{D}; Points on it=(2,18)', {'Is (2, 18) on it': 'yes'}, q('aqa-jun23-3H 20a', work=['18={36}/{2}'])),
 (PTS, 'Equation=y=ab^{x}; Points on it=(1,6),(3,54); The letters=Positive', {'a': '2', 'b': '3'}, {}),
 (PTS, 'Equation=y=x^2+bx+c; Points on it=(1,2),(3,8)', {'b': '-1', 'c': '2'}, {}),
 # --- The rest of the papers' lost parts
 (FRA, 'Expression=4x(3x+2)-2x^2(6-{5}/{x})-6x(3+{7}/{x})', {'One fraction': '-42'}, q('aqa-jun24-2H 19a', work=['12x^{2}+8x', '-12x^{2}+10x', '-18x-42'])),
 (FRA, 'Expression={x-5}/{x-2}+{x+5}/{x+2}', {'One fraction': '(2x2-20)/(x2-4)'}, q('aqa-jun23-2H 25', work=['=x^{2}-3x-10', '=x^{2}+3x-10'])),
 (FRA, 'Expression={3x}/{x+2}-{2x+1}/{x-2}-1', {'One fraction': '(2-11x)/(x2-4)'}, q('edx-jun22-3H 19', work=['3x(x-2)=3x^{2}-6x'])),
 (EXP, 'Expression=(m+4)(2m-5)(3m+1); Show that=6m^3+11m^2-57m-20', {'As printed': 'yes'}, q('edx-jun22-3H 14b', work=['=2m^{2}+3m-20'])),
 (EXP, 'Expression=(x-1)(x+3)(x-5); Show that=x^3-3x^2-13x+15', {'As printed': 'yes'}, q('edx-jun23-3H 12', work=['=x^{2}+2x-3'])),
 (TWO, 'Equation 1=2x+6y=5; Equation 2=3x-4y=-12', {'x': '-2', 'y': '1.5'}, q('edx-jun23-2H 11', work=['26y=39'])),
 (TWO, 'Equation 1=y=x^2+7x-c; Equation 2=y=3x+d; Both=5', {'c+d': '45'}, q('aqa-jun22-3H 23')),
 (REG, '1st=x≥2; 2nd=y≥-3; 3rd=y≤2x+1; 4th=3x+2y≤6', {'Corner 1 of R': '(2, -3)', 'Corner 2 of R': '(2, 0)', 'Corner 3 of R': '(4, -3)'}, q('edx-jun24-2H 13')),
 (LIN, 'Points on it=(-5,9),(3,-7); 2nd line=At right; It goes through=(3,-7)', {'2nd line, no fractions': 'x-2y=17'}, q('aqa-jun24-3H 15b')),
 (FUN, 'f(x)={12}/{x+1}; g(x)=5-3x; Work out=f(-3)', {'f(-3)': '-6'}, q('edx-jun24-3H 16a')),
 (FAC, 'Expression=2^{40}-1', {'Factorised': '(2^20-1)(2^20+1)'}, q('edx-jun23-3H 15b', work=['consecutive odd numbers'])),
 # --- Our own hunt of 489, December 2026: each failed before (SymPy)
 (EXP, 'Expression=4*4x', {'Expanded': '16x'}, {}),
 (EXP, 'Expression=x+2*3x', {'Expanded': '7x'}, {}),
 (EXP, 'Expression=4*4x-3(x-2)', {'Expanded': '13x+6'}, dict(work=['16x+6-3x'])),
 (FRA, 'Expression={4x}/{3}-{x-2}/{4}', {'One fraction': '(13x+6)/12'}, {}),
 (FRA, 'Expression={x-2}/{4}+{4x}/{3}', {'One fraction': '(19x-6)/12'}, {}),
 (FRA, 'Expression={x+1}/{3}', {'One fraction': '(x+1)/3'}, dict(work=['={x+1}/{3}'])),
 (SOL, 'Equation=2^{x}={1}/{8}', {'x': '-3'}, dict(work=['8x2^{x}=1'])),
 (SOL, 'Equation=x^2-2#{2}x+2=0', {'x': '1.41', 'x exactly': '\x86(2)'}, dict(work=['Formula'])),              # the working said 1=0
 # the algebra hunt of 23 December: each failed before
 (EXP, 'Expression=(x+y)^5', {'Expanded': 'the last line below'}, dict(work=['Expanded=x^{5}+5x^{4}y+10x^{3}y^{2}+10x^{2}y^{3}+5xy^{4}+y^{5}'], bad='Expression=(a+b+c)^4')),
 (EXP, 'Expression=(2x+3)^5', {'Expanded': 'the last line below'}, dict(work=['Expanded=32x^{5}+240x^{4}+720x^{3}+1080x^{2}+810x+243'])),
 (EXP, 'Expression=(a+b+c)^3', {'Expanded': 'the last line below'}, dict(work=['Expanded=a^{3}+3a^{2}b+3a^{2}c+3ab^{2}+6abc+3ac^{2}+b^{3}+3b^{2}c+3bc^{2}+c^{3}'])),
 (EXP, 'Expression=(x-1)^9', {'Expanded': 'the last line below'}, dict(work=['Expanded=x^{9}-9x^{8}+36x^{7}-84x^{6}+126x^{5}-126x^{4}+84x^{3}-36x^{2}+9x-1'])),
 # the wrong answers, the working and the refusals of that hunt
 (LET, 'Sequence=Geometric; Terms=x,2x,x+6', {'x': '2', 'Common ratio': '2'}, dict(work=['x=0 makes a term 0'])),
 (LET, 'Sequence=Geometric; Terms=x,2x,5x', {'Solutions': 'none'}, {}),
 (LET, 'Sequence=Geometric; Terms=x-1,2x-2,x+5', {'x': '3', 'Common ratio': '2'}, {}),
 (LET, 'Sequence=Arithmetic (linear); Terms=x,2x+3,5x,20', {'Solutions': 'none'}, dict(work=['x=3 does not fit 20-5x=3x-3'])),
 (LET, 'Sequence=Arithmetic (linear); Terms=x,x+4,x+8,20', {'x': '8', 'Common difference': '4'}, {}),
 (LET, 'Sequence=Geometric; Terms=x,x+4,x+12,32', {'x': '4', 'Common ratio': '2'}, {}),
 (NTH, 'First terms=81,54,36,24; Find term=6', {'nth term': '81x(2/3)^(n-1)', 'Term 6 exactly': '32/3'}, dict(work=['({2}/{3})^{5}={32}/{3}'])),
 (TWO, 'Equation 1=y=x^2+ax-4; Equation 2=y=3x+1; Both true=2', {'a': '3.5', 'a exactly': '7/2'}, dict(work=['a={7}/{2}'])),
 (INE, 'Inequality=-1<2n<7; The letter is=A whole number', {'Whole numbers': '0, 1, 2, 3', 'Smallest': '0', 'Greatest': '3'}, {}),
 (FAC, 'Expression=3x^2-12', {'Factorised': '3(x-2)(x+2)'}, dict(work=['3(x^{2}-2^{2})'])),
 (FAC, 'Expression=6x^2+9x-6', {'Factorised': '3(2x-1)(x+2)'}, dict(work=['3(2x^{2}+4x-x-2)'])),
 (FAC, 'Expression=49-4x^2', {'Factorised': '(7-2x)(2x+7)'}, dict(work=['7^{2}-(2x)^{2}'])),
 (FAC, 'Expression=x^6-9', {'Factorised': '(x3-3)(x3+3)'}, {}),
 (FAC, 'Expression=2πr^2+2πrh', {'Factorised': '2piR(h+R)'}, {}),
 (SOL, 'Equation={2x+1}/{x-3}={x}/{2}', {'x, 1st exactly': '(7+\x86(57))/2', 'x, 2nd exactly': '(7-\x86(57))/2'}, dict(work=['2(2x+1)=x(x-3)', 'x^{2}-7x-2=0'])),
 (SOL, 'Equation={x}/{2}+{3}/{x-1}=4', {'x, 1st': '7', 'x, 2nd': '2'}, dict(work=['x^{2}-9x+14=0'])),
 (SOL, 'Equation=x^2-5x+3=0; Method=Completing the square', {'x, 1st exactly': '(5+\x86(13))/2'}, dict(work=['-({5}/{2})^{2}+3=0'])),
 (ROO, 'Equation={4}/{x}=x+1; Rearranged={4}/{x+1}', {'Rearranged': 'yes, line by line'}, dict(bad='Equation={4}/{x}=x+1; Rearranged={4}/{x-1}')),
 (ROO, 'Equation={5}/{x^2}=x+2; Rearranged=#{{5}/{x+2}}', {'Rearranged': 'yes, line by line'}, {}),
 (FRA, 'Expression={3}/{4x}+{5}/{6x^2}', {'One fraction': '(9x+10)/(12x2)'}, dict(work=['{3x3x+2x5}/{12x^{2}}'])),
 (FRA, 'Expression={x}/{2x+6}+{3}/{x+3}', {'One fraction': '(x+6)/(2x+6)'}, dict(work=['Common denominator: 2(x+3)'])),
 (FRA, 'Expression={2}/{x-1}+{1}/{3x+6}', {'Factorised': '(7x+11)/(3(x-1)(x+2))'}, dict(work=['2x3(x+2)+(x-1)'])),
 (FRA, 'Expression={4}/{x-3}-{2}/{3-x}', {'One fraction': '6/(x-3)'}, dict(work=['{4+2}/{x-3}'])),
 (IDE, 'Left side=(x+a)(x+b); Right side=x^2+7x+12', {'a, 1st': '3', 'b, 1st': '4', 'a, 2nd': '4', 'b, 2nd': '3'}, dict(work=['a+b=7', 'b^{2}-7b+12=0'])),
 (IDE, 'Left side=4x^2+ax+9; Right side=(2x+b)^2', {'a, 1st': '12', 'b, 1st': '3', 'a, 2nd': '-12', 'b, 2nd': '-3'}, {}),
 (QUA, 'It crosses the x=-3,1; Turning point=(-1,8)', {'Equation': 'y=-2x2-4x+6', 'It is a': 'maximum'}, dict(bad='It crosses the x=-3,1; Turning point=(2,8)')),
 (TWO, 'Equation 1=y={6}/{x}; Equation 2=y=x+1', {'1st solution': 'x=2, y=3', '2nd solution': 'x=-3, y=-2'}, dict(work=['xy=6', 'x^{2}+x-6=0'])),
 (SOL, 'Equation=x^3-#{2}x=0', {'x, 1st': '0', 'x, 2nd': '1.19', 'x, 3rd': '-1.19'}, dict(bad='Equation=x^3-#{2}x+1=0')),     # was: no solutions
 (IDE, 'Left side=a(x-3)+b(2x+1); Right side=x-10', {'a': '3', 'b': '-1'}, dict(work=['(1) a+2b=1'])),
 (FUN, 'f(x)=x^3+1; Work out=f^{-1}(-26)', {'f-1(-26)': '-3'}, {}),
 (FUN, 'f(x)=5-x^3; Work out=f^{-1}(13)', {'f-1(13)': '-2'}, {}),
 (ROO, 'Equation=x^3-2x^2=5; Rearranged=#{{5}/{x-2}}', {'Rearranged': 'yes, line by line'}, dict(bad='Equation=x^3-2x^2=5; Rearranged=#{{5}/{x+2}}')),
 (PTS, 'Equation=y=(x-a)^2+b; Points on it=(1,5),(3,5)', {'a': '2', 'b': '4'}, {}),
 (REG, '1st=x+y>6; 2nd=x<1; 3rd=y<2', {'Region R': 'none: no point fits them all'}, {}),
 (REG, '1st=x>3; 2nd=x<1', {'Region R': 'none: no point fits them all'}, {}),
 (REG, '1st=x<3; 2nd=x>1', {'Region R': 'no corners'}, {}),
 (QUA, 'Turning point=(2,-3); It crosses the x=5', {'Turning point': '(2, -3)', 'Completed square': '1/3(x-2)2-3', 'Crosses the y-axis at': '-1.67'}, {}),      # 9a=3
 (ITE, 'First=0; Next={3}/{x}', {'They settle': 'no'}, dict(work=['x2 has no value'])),
 # --- November 2022: composites, powers in an answer, a point that fits two moves, changes in x and y, added sequences
 (FUN, 'f(x)=#3{x}; g(x)=2x+3; h(x)=fg(x); Work out=h^{-1}(x)', {'h-1(x)': '(x3-3)/2'}, dict(bad='f(x)=x+1; g(x)=2x+3; Work out=fg=7')),       # y^3=2x+3
 (FUN, 'f(x)=x^2+1; g(x)=3x; h(x)=fg(x); Work out=h(2)', {'h(2)': '37'}, {}),            # g(2)=6
 (FUN, 'f(x)=#3{x}; g(x)=2x+3; Work out=(gf)^{-1}(4)', {'(gf)-1(4)': '0.125'}, {}),       # 2 cube root x=1
 (FUN, 'f(x)=x+1; g(x)=2x+3; h(x)=f(x)g(x); Work out=h(2)', {'h(2)': '21'}, {}),          # 3x7, written as a product
 (EXP, 'Expression=(3x^5y^6)^4', {'Expanded': '81x^20y^24'}, dict(work=['(3x^{5}y^{6})^{4}=81x^{20}y^{24}'])),
 (EXP, 'Expression=(2a^3b)^5', {'Expanded': '32a^15b^5'}, dict(work=['32a^{15}b^{5}'])),
 (MOV, 'Point on=(0.6,3); It moves=(0.6,-3)', {'New graph, y': 'f(x)-6', 'Reflection in the x-axis, y': '-f(x)'}, dict(work=['turned over'])),
 (MOV, 'Point on=(2,3); It moves=(-2,3)', {'New graph, y': 'f(x+4)', 'Reflection in the y-axis, y': 'f(-x)'}, {}),
 (LIN, 'Or x=4,-5', {'Gradient': '-1.25', 'Gradient exactly': '-5/4'}, dict(bad='Or x=0,3')),
 (LIN, 'Points on=(1,3); Or x=2,6', {'Equation': 'y=3x', 'Gradient': '3'}, {}),
 (NTH, 'First terms=8,13,18,23; Added=n+1', {'nth term': '5n+3', 'Other sequence: nth term': '4n+2'}, dict(work=['5n+3-(n+1)=4n+2'])),
 (NTH, 'First terms=5,11,19,29; Added=2n+3', {'Other sequence: nth term': 'n2+n-2', 'Its first terms': '0, 4, 10, 18, 28'}, {}),
]
