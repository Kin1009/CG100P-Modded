# K2: integration working to the printed form (PG14) and forming a differential equation (PG10)

Branch `k2`. Nine new commands in Calculate, each a row at the end of Catalog > Calculus. They exist only when extras are on; with SIM_VANILLA=1 the rows are hidden and every screen suite is at baseline. All code is appended to `cgos/src/cas_tools.c` (one dispatcher, `cas_k2`), wired in `cas_cmd.c` and `mkcatalog.py`.

## How to reach them

Calculate > CATALOG > Calculus (the EXP key in the Catalog menu), then UP (the list wraps to its end) and OK:

| Row | Command | UP presses |
|---|---|---|
| Integral: Substitution | `intsub(` | 9 |
| Integral: By Parts | `intparts(` | 8 |
| Integral: Match Form | `intform(` | 7 |
| Mean Value of f | `meanval(` | 6 |
| RMS Value of f | `rmsval(` | 5 |
| Form DE: Proportional | `deprop(` | 4 |
| Form DE: Tank | `detank(` | 3 |
| Form DE: Forces (F=ma) | `deforce(` | 2 |
| Form DE: Linked Rates | `derates(` | 1 |

Type the arguments, EXE, then TOOLS > 5 Show Working. In the Working viewer UP/DOWN scroll and LEFT/RIGHT move across a wide line. Letters are ALPHA + key, "=" is SHIFT (, the minus sign of a number is SHIFT -. A refusal is Casio's Math ERROR (the reason line is the argument list).

Example key run (y420 jun19 Q15): CATALOG EXP UP×9 OK, FRAC 1 DOWN SQRT 4 x SQUARE - 4 x + 2 RIGHT RIGHT , ALPHA 1 SHIFT ( 2 x - 1 , FRAC 3 DOWN 4 RIGHT , FRAC 3 DOWN 2 RIGHT EXE, TOOLS 5.

## 1. PG14: integration working

### intsub(f, U=g(x) or x=g(U)[, from, to][, printed integrand])

Substitution with the substitution the question gives, either way round. Working: the substitution, its derivative, x and dx/dU (or "dx = dU ÷ (dU/dx)" when f/(dU/dx) is already a function of U; for U = ax^n + b the line "x^n = (U-b)/a"), the whole integrand in U, the identity used under a root (1+sinh²u=cosh²u, cosh²u-1=sinh²u, 1-sin²u=cos²u, 1+tan²u=sec²u), the new limits, the double-angle step when sinh² or cosh² has to be integrated, the antiderivative, its value at the upper and at the lower limit, upper minus lower, then the printed shape (below). Without limits it puts U back and moves a bare number into C. A last argument with an unknown letter (K sin(U)) is compared with the integrand in U and the letter is found.

`intsub(x²/√(4+x²), x=2sinh(U), 0, 2)` gives **2√2 - 2ln(1+√2)** (y420 nov21 Q16b), Working:

    Let x= 2sinh(U)
    dx/dU= 2cosh(U)
    Put in x and dx: 8sinh²(U)cosh(U)/√(4sinh²(U)+4)
    1+sinh²u=cosh²u: 4sinh²(U)
    Integral in U, of: 4sinh²(U)
    Lower limit: U= 0
    Upper limit: U= sinh⁻¹(1)
    cosh 2u=1+2sinh²u=2cosh²u-1: 2cosh(2U)-2
    Integrate: sinh(2U)-2U
    At the upper limit: sinh(2sinh⁻¹(1))-2sinh⁻¹(1)
    At the lower limit: 0
    Upper - lower: sinh(2sinh⁻¹(1))-2sinh⁻¹(1)
    arsinh x=ln(x+√(x²+1)): sinh(2ln(1+√2))-2ln(1+√2)
    sinh, cosh as powers of e: (1+√2)²/2-1/(2(1+√2)²)-2ln(1+√2)
    Multiply top and bottom by 3-2√2
    Value: 2√2-2ln(1+√2)
    As a decimal: 1.065679951

Others:
- `intsub(1/√(4x²-4x+2), U=2x-1, 3/4, 3/2)` gives ln((3+√5)/2)/2 (y420 jun19 Q15): "arsinh x=ln(x+√(x²+1)):", "One logarithm: ln((2+√5)/((1+√5)/2))/2", "Multiply top and bottom by 1/2-√5/2", "Rationalise: ln((3+√5)/2)/2".
- `intsub(1/(x²√(x²-4)), x=2/sin(U), K sin(U))` gives K=-1/4 (a1 J22 Q15bi): dx/dU=-2cos(U)/sin²(U), "1-sin²u=cos²u: -sin(U)/4", "Compare with the printed form: K sin(U)", "So K=-1/4".
- `intsub(e^(2x)/(e^x+1), U=e^x+1)` gives e^x-ln(e^x+1)+C (a1 J25 Q17a): x=ln(U-1), dx/dU=1/(U-1), "Integral in U, of: (U-1)/U", "Integrate: U-ln|U|", "Back in x: e^x+1-ln(e^x+1)", "The number goes into C:".
- `intsub(x√(4x+1), U=4x+1, -1/4, 6)` gives 875/12 (a2 N20 Q5): x=(U-1)/4, dx/dU=1/4, integrand U^(3/2)/16-√U/16, limits 0 and 25, 875/12 - 0.
- `intsub(x⁹/(x⁵+2)³, U=x⁵+2, 0, 1)` gives 1/180 (a3 Jun23 Q8, not in the brief): "x^5= U-2".

It refuses a substitution that does not contain the variable, an integrand that is undefined or jumps to infinity between the limits (grid, sign-change search and a midpoint-rule check of the exact value), and an integral in U it cannot do.

### intparts(f[, u][, from, to])

By parts with every line. u is chosen (ln or an inverse function first, else the polynomial part) or given. `intparts(x²ln(x), 1, e)` gives **(1+2e³)/9**, Working:

    u= ln(x)
    dv/dx= x²
    du/dx= 1/x
    v= x³/3
    uv= x³ln(x)/3
    v(du/dx)= x²/3
    ∫v(du/dx)dx= x³/9
    Integral: x³ln(x)/3-x³/9
    At the upper limit: 2e³/9
    At the lower limit: -1/9
    Upper - lower: 2e³/9+1/9
    As a decimal: 4.574563761

When the integral left needs parts again (x²sin x) the second round's u, dv/dx, v lines follow.

### intform(f, from, to[, printed shape]) and intform(value, printed shape)

The definite integral in the mark scheme's shape: "Complete the square:" when a quadratic with an x term is under a root or in a bottom, the antiderivative (two or more logs made one before the limits go in), upper and lower values, arsinh / arcosh / artanh written as ln, the logs made one, a surd bottom rationalised, a decimal. With a printed shape that has unknown letters it then finds them by comparing parts: a rational part, each surd, pi, ln of a fixed number, and one K ln(A) with the unknown inside.

`intform(1/√(4x²-4x+2), 3/4, 3/2, K ln(A))` gives **{K=1/2, A=(3+√5)/2}**, Working:

    Complete the square: 4(x-1/2)²+1
    Integrate: sinh⁻¹(2x-1)/2
    At the upper limit: sinh⁻¹(2)/2
    At the lower limit: sinh⁻¹(1/2)/2
    Upper - lower: (sinh⁻¹(2)-sinh⁻¹(1/2))/2
    arsinh x=ln(x+√(x²+1)): (ln(2+√5)-ln((1+√5)/2))/2
    One logarithm: ln((2+√5)/((1+√5)/2))/2
    Multiply top and bottom by 1/2-√5/2
    Rationalise: ln((3+√5)/2)/2
    As a decimal: 0.4812118251
    Exact value: ln((3+√5)/2)/2
    Printed form: K ln(A)
    Compare parts: K=1/2
    So K= 1/2
    Compare parts: A=(3+√5)/2
    So A= (3+√5)/2

Also: `intform(√x, 1, 2, A+B√2)` gives {A=-2/3, B=4/3}; `intform(2√2-2ln(1+√2), A√2+B ln(1+√2))` gives {B=-2, A=2}; `intform(1/(1+x²), 0, 1, Kπ)` gives K=1/4. It refuses a value with a part the shape lacks ("The value has a part the form lacks:"), and two unknowns inside one root or log (ln(A+√B)).

### meanval(f, from, to[, printed]) and rmsval(f, from, to[, printed])

Mean value and root mean square, letters allowed. `rmsval(A sin(NT), 0, 2π/N, A/√2)` gives **√2A/2** (y420 jun23 Q9), Working:

    RMS=√(mean of f²), mean=(∫f²dx)/(b-a)
    f²= A²sin²(NT)
    Integrate: A²(T/2-sin(2NT)/(4N))
    Upper - lower: πA²/N
    b-a= 2π/N
    Mean of f²= A²/2
    Equal to the printed form: √2A/2

`meanval(1/(1+4x²), -1, 1)` gives tan⁻¹(2)/2 and "As a decimal: 0.5535743589" (y420 nov21 Q4). They refuse an interval of no width and a function with no value somewhere inside it (1/x from -1 to 1, tan x from 0 to π).

## 2. PG10: forming the differential equation

In a printed equation typed as the last argument, D stands for the derivative being formed. The Working ends "Rearrange to the printed form: … / As required" when it is the same equation, "NOT the printed form:" when it is not. After any of the four, **`dsolve(Ans)`** or `dsolve(Ans, start, value)` solves the equation just formed and gives the answer in the question's letters (first line of its Working: "Solve with Y for H, x for T"). That hand-off is offered ("To solve it: dsolve(Ans)") only when the equation has just its two letters.

### deprop(Q, expression, kind[, data …, rate][, printed])

"The rate of change of Q is proportional to [expression]": kind 1 proportional, 2 inversely proportional, negative when Q decreases. Data are equations (H=130; several are allowed, T=2, x=336), then the size of the rate there. K=0.2 as data gives the constant directly. Time is T.

`deprop(H, H-5, -1, H=130, 1.5, -0.012(H-5))` gives **dH/dT=-3(H-5)/250** (a1 J24 Q20a), Working:

    Proportional, decreasing (K>0): dH/dT=-K(H-5)
    Put in the values: -3/2=-125K
    So K= 3/250
    So K=0.012
    In decimals: dH/dT=-0.012(H-5)
    The printed form, as required
    To solve it: dsolve(Ans)

Then `dsolve(Ans, 0, 130)` gives H=125/e^(3T/250)+5 (a1 J24 Q20b).

Also: `deprop(V, 28x², -1, x=4, 7, -0.4375x²)` gives dV/dT=-7x²/16 with "-7=-448K", "So K=1/64", "In decimals: dV/dT=-0.4375x²" (a3 Jun25 Q11a; the surface area 28x² is typed, as 28x² or as 2(8x²+2x²+4x²)); `deprop(x, (8-T)/x, 1, T=2, x=336, 72, xD=4032(8-T))` (a2 Jun18 Q9a); `deprop(M, M^(1/3), -2)` gives dM/dT=-K/M^(1/3) (a1 SQP Q6a).

### detank(volume, flow in, flow out, solute in[, printed])

A stirred tank: x is the amount of solute at time T. `detank(1000, 0, 5, 10, D+x/(200-T)=10)` gives **dx/dT=10-x/(200-T)** (y420 jun24 Q17a), Working:

    Volume at time T: 1000-5T
    Concentration = x/volume: x/(1000-5T)
    Rate out = outflow × concentration: x/(200-T)
    Rate in: 10
    Rate of change = rate in - rate out
    Rearrange to the printed form: dx/dT+x/(200-T)=10
    As required
    To solve it: dsolve(Ans)

Letters work: `detank(1, A, B, A)` gives dx/dT=A-Bx/(1+AT-BT) (y420 nov21 Q17a).

### deforce(mass, forces, form[, printed])

Newton's second law along the line of motion. The forces are typed with their signs, added up or as a list. Form 1: dV/dT, 2: V dV/dx, 3: d²x/dT², 4: d(V²)/dx. In a printed equation D is dV/dT, dV/dx, d²x/dT² or d(V²)/dx; in form 3 a V in a force is written dx/dT.

`deforce(M, -KMG/x²-UMG, 4, D+2KG/x²+2UG=0)` gives **d(V²)/dx=-2GK/x²-2GU** (y421 jun19 Q10a, U for μ), Working:

    Resultant force: -GKM/x²-GMU
    F=ma: M V dV/dx=-GKM/x²-GMU
    Divide by the mass: V dV/dx=-GK/x²-GU
    d(V²)/dx=2V dV/dx: d(V²)/dx=-2GK/x²-2GU
    Rearrange to the printed form: 2GK/x²+d(V²)/dx+2GU=0
    As required

Also: `deforce(M, {P/V, -KV²}, 1)` gives dV/dT=P/(MV)-KV²/M; `deforce(0.15, -0.6V-30x, 3, D+4V+200x=0)` gives d²x/dT²=-200x-4dx/dT, as required; `deforce(1, -0.1V², 1)` then `dsolve(Ans, 0, 4)` gives V=10/(T+5/2) (a2 N20 Q19a).

### derates(V=g(H), V or H, rate[, H=value or printed])

Connected rates through a typed relation (cone, sphere, cylinder, cuboid). The second argument is the letter whose rate is known.

`derates(V=2H, V, 0.16-0.36H², (16-9V²)/100)` gives **dV/dT=4/25-9V²/100** (a1 J23 Q16bi), Working:

    Given: dV/dT=0.16-0.36H²
    and V=2H
    so H=V/2
    Put in H: dV/dT=4/25-9V²/100
    In decimals: dV/dT=0.16-0.09V²
    The printed form, as required
    To solve it: dsolve(Ans)

`derates(V=πH³/12, V, 2, H=3)` gives dH/dT=8/(9π) with "dV/dH=πH²/4", "Chain rule: dV/dT=dV/dH × dH/dT", "dH/dT=dV/dT ÷ dV/dH", "In general: dH/dT=8/(πH²)", "Put in H=3". `derates(V=4πR³/3, V, C)` gives dR/dT=C/(4πR²) (a1 Jun19 Q10).

## Past-paper parts

Answered, with the mark scheme's lines in the Working (each is a tooltest case):

| Part | Command | Result |
|---|---|---|
| y420 jun19 Q15 [8] | intsub(…, U=2x-1, 3/4, 3/2) or intform(…, K ln(A)) | ln((3+√5)/2)/2 |
| y420 nov21 Q16b [10] | intsub(…, x=2sinh(U), 0, 2) | 2√2-2ln(1+√2) |
| a1 J22 Q15bi [6] | intsub(…, x=2/sin(U), K sin(U)) | K=-1/4 |
| a1 J25 Q17a [5] | intsub(…, U=e^x+1) | e^x-ln(e^x+1)+C |
| a2 N20 Q5 [6] | intsub(…, U=4x+1, -1/4, 6) | 875/12 |
| y421 jun19 Q10a [3] | deforce(M, …, 4, printed) | as required |
| y420 jun24 Q17ai, aii [1+3] | detank(1000, 0, 5, 10, printed) | as required |
| a1 J23 Q16bi [4] | derates(V=2H, V, 0.16-0.36H², printed) | as required |
| a1 J24 Q20a [3] | deprop(H, H-5, -1, H=130, 1.5, printed) | as required |
| a3 Jun25 Q11a [4] | deprop(V, 28x², -1, x=4, 7, printed) | as required |

Also checked, beyond the brief: a3 Jun23 Q8, a1 J24 Q18a (1322/15 with U=2x+1), y420 nov21 Q4, y420 jun23 Q9, a2 Jun18 Q9a, a1 SQP Q6a, a1 Jun19 Q10, y420 nov20 Q16ai, y420 jun25 Q17ai, y420 nov21 Q17a, y420 jun19 Q10b, y420 jun22 (d²x/dT²+2x=0), a2 N20 Q19a through dsolve(Ans).

Not answered:
- a1 J22 Q15bi: the mark scheme's own identity is 1+cot²u=cosec²u; the tool uses 1-sin²u=cos²u, which the scheme also accepts. cosec has no key, so x=2cosec u is typed x=2/sin(U).
- y420 jun19 Q15: the "complete the square" line appears in intform, not in intsub (there the student has already chosen U=2x-1).
- A merged log of a plain fraction is shown as "One logarithm, k ln(a): a=4/3" and the result as 2ln(2)-ln(3): the CAS always splits ln of a number into primes, so ln(4/3) cannot be drawn as one node.
- PG14's ODE half (separable lines with +c, the full integrating-factor expansion) was not in this brief; dsolve's own Working is unchanged.
- PG10: no units, no moving-support forces, no "driving force proportional to t with a new constant" (y420 jun19 Q10d: type the force as LT), and second-order equations (form 3) are not handed to dsolve2. dsolve cannot solve the handed-off equation when letters remain (it solves the numeric ones).
- The other entry points in PAPER-COVERAGE (Integral > Tools, Solve ODE > Tools > [Build From Words], Formula Solver > Forces & Friction > [As DE]) are not built: the tools are Catalog rows only.

## Tests and size

- `tests/run.sh`: ALL AT BASELINE. toktest rose from 409 to 463 (it picks every Calculus row; baseline.txt raised). No other number moved.
- tooltest: 238 → **340** (102 new cases as `tool k2;number;args`: 7 to 20 per command, each with at least one refusal: intsub 20, intparts 9, intform 16, meanval 10, rmsval 7, deprop 11, detank 8, deforce 12, derates 9). Every new line was checked against SymPy (numeric integration, differentiating antiderivatives, the right-hand sides by hand) before `--update`; no existing line changed.
- Unchanged: formtest 255 and 402, ineqtest 24, trigtest 40, simulttest 12, odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8, inttest 66.
- 1500 random argument mixes (lists, equations, wrong counts) through the sanitizer build: no crash, and an equation or list where a number belongs is refused.
- Calculator build: 0 errors. CGOS.g3a **927,932 → 951,520 bytes (+23,588)**.
- Screens looked at: the nine Catalog rows, entry lines, results and the Working of intsub, intparts, deprop, detank, deforce, derates through the real key path; results of the others through `sim --cas`.

## What is left

- The Tools-menu and Formula Solver entry points named in PAPER-COVERAGE (above).
- Size: about 23 KB for nine tools. The identity tables and the dispatcher are already shared; the next saving would be folding intparts into the integrator's own by-parts log.
- A Greek mu and lowercase letters cannot be typed in a command, so μ is U and t is T in the Working.
- cas_show writes a decimal after the letters in a product (x²·0.4375). The "In decimals" lines get round it by naming the decimal as a symbol (slots 9 to 11); a one-line change in cas_show's rank() would be cleaner and would fix linmodel's display too. Not done: cas_show.c is outside this package.
