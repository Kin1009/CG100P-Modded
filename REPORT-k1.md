# REPORT-k1: CAS extras for PG18, PG28, PG39, PG45 and the transf gap

Branch `k1b` in the worktree `~/dev/cg100-addins-k1`, eight commits on top of `main` (711f66a), the last two being this report and the over/under-estimate line.
The name `k1` already belongs to an older, unrelated branch checked out in `~/dev/cg100-addins-k1x`, so this work is on `k1b`.
An earlier run of this brief had left uncommitted drafts of the C+iS and root-pattern engines here; they were finished, wired in and tested.

All five items are done and committed. Nothing was pushed.

## Numbers

| | before | after |
|---|---|---|
| tests/tooltest.py | 149 of 149 | 238 of 238 |
| ineqtest, trigtest, simulttest, odetest, pftest, sertest, bintest, rformtest, inttest, castest | 24, 40, 12, 26, 12, 12, 9, 8, 66, 3000 | the same, all passing |
| tests/run.sh (17 screen suites) | ALL AT BASELINE | ALL AT BASELINE (catalogtest 655 of 657, as before) |
| CGOS.g3a | 895,264 bytes | 915,584 bytes (+20,320) |

The calculator build has no errors. A batch of 92 awkward inputs (wrong shapes, zero, too many letters) ran clean on the address and undefined-behaviour sanitizer build: each one is answered or refused.

Every new expected line was checked with SymPy (series against `series()`, C+iS sums against partial sums, roots multiplied back into the polynomial, ODE answers put back into the equation and the conditions) or by hand where noted in the session.

## The commands

Seven new Catalog rows, shown only with extras on: Calculus has C+iS Series Sum, C+iS Binomial Sum, Series From Known Results, Binomial: Term in x^k, aY''+bY'+cY=f: Conditions, x'=px+qy, y'=rx+sy; Algebra has Root Pattern (Vieta).
The two ODE rows sit after dsolve2, so the Calculus rows below them moved down two badges.

### cis(term, letter, from[, to]) and cisbin(term, letter, n)  (PG18)

`term` is w(k) cos(ak+b) or w(k) sin(ak+b) with w geometric; no `to` means to infinity. `cisbin` puts C(n,k) in front, k = 0..n.

`cis((1/3)^K cos((4K+1)θ), K, 0)` gives (9cos θ - 3cos 3θ)/(10 - 6cos 4θ), with the Working:

    C+iS, first terms: {e^(θi), e^(5θi)/3, e^(9θi)/9}
    Geometric: a= e^(θi)
    r= e^(4θi)/3
    |r|<1 as |r|= 1/3
    S∞=a/(1-r)= 3e^(θi)/(3-e^(4θi))
    Top, bottom times 3-e^(-4θi)
    Bottom: 10-6cos(4θ)
    Top: 9e^(θi)-3e^(-3θi)
    Take the real part: (9cos(θ)-3cos(3θ))/(10-6cos(4θ))

Other forms:
- Finite n: `cis((1/2)^K cos(Kθ), K, 1, N)` gives (cos Nθ - 2cos(θ+Nθ) + 2^N(2cos θ - 1))/(2^N(5 - 4cos θ)), with an extra "and by 2^N" line.
- Ratio of modulus 1: `cis(cos(Kθ), K, 1, N)` uses e^(ix)-1 = 2i e^(ix/2) sin(x/2) and gives sin(Nθ/2)cos(θ/2+Nθ/2)/sin(θ/2).
- Roots of unity: `cis(cos(2Kπ/5), K, 0, 4)` gives 0 with "r^n=1, so the sum=".
- Binomial: `cisbin(sin(Kθ), K, N)` gives sin(Nθ/2)(2cos(θ/2))^N through (1+e^(iθ))^N and 1+e^(ix) = 2cos(x/2)e^(ix/2).
- Refused: |r| not below 1 to infinity (the Working says so), a term that is not geometric, no cos or sin.

### rootpat(polynomial, A, 1/A, B[, condition])  (PG39)

A cubic or quartic, letters allowed in the coefficients, then the roots as a pattern in other letters. The pattern can also be typed as one list {A,1/A,B}. A last argument such as B<0 is the sign condition.

`rootpat(4x^4+16x^3+Px^2+Qx+6=0, A, 2/A, B, 3B, B<0)` gives {{-1+i, -1-i, -1/2, -3/2}, P=27, Q=22}, with the Working:

    Sum of roots: A+4B+2/A=-4
    Sum of pairs: 2+3B²+4AB+8B/A=P/4
    Sum of triples: 8B+3AB²+6B²/A=-Q/4
    Product of roots: 6B²=3/2
    Solve: 6B²-3/2=0
    Case B=-1/2
    Solve: A²+2A+2=0
    Case A=-1+i
    So P=27
    So Q=22
    Roots: {-1+i, -1-i, -1/2, -3/2}
    The same roots from A=-1-i
    Fails the condition: B=1/2

It solves one-letter equations first, then a linear one to substitute with, then a two-letter equation for one of its letters, and the unknown coefficients last. A case that breaks one of the other sums is logged as "Rejected, sums fail:". It refuses a pattern that reuses a coefficient letter, a degree that does not match, and a set of equations it cannot pin down (three free letters, or all coefficients unknown).

### seriesx(f[, highest power[, x value or surd]]) and binterm((ax^m+bx^k)^n, power)  (PG28)

`seriesx` builds the series from the standard results: a substitution into e^u, sin, cos, ln(1+u), tan⁻¹, sinh, cosh; the binomial series for (a+bx^m)^p with the factor taken out; partial fractions first for a rational function; sin² and cos² through the double angle; sums and products of those. It returns {series, validity}, the tightest range when several apply. `binomial()` now falls back to it for anything that is not c(a+bx)^n.

`seriesx((1+2x)^(1/2), 2, √5)` gives {1+x-x²/2, |x|<1/2, x=1/8, 143/64}, with the Working:

    Binomial (1+u)^n= 1+U/2-U²/8
    with u= 2x
    Gives: 1+x-x²/2
    Valid for |u|<1: |x|<1/2
    So valid for |x|<1/2
    Choose x so that 2x+1=5/4
    At x=1/8
    Valid: it is inside |x|<1/2
    The series gives 143/128
    = the surd times 1/2
    Estimate: 143/64

Other forms:
- `seriesx((4-x^3)^(-1/2), 6)` gives {1/2+x³/16+3x⁶/256, |x|<2^(2/3)}.
- `seriesx(sin(x)^2, 6)` gives x²-x⁴/3+2x⁶/45 through "Double angle:" and the cos u series with u=2x.
- `seriesx(12x/((1+3x)(2-3x)), 2, 1/2)` gives {6x-9x², |x|<1/3} and "NOT valid: outside |x|<1/3" for x=1/2.
- A plain number as third argument is put into the series when it is inside the range. When the next terms at that x all have one sign, the Working adds "Next terms are positive: an under-estimate" (or negative, over-estimate); it says nothing when the signs are mixed. `seriesx((4-x^3)^(-1/2), 6, 1)` gives 147/256 and the under-estimate line.
- ln(1+u) gives both ends of its range (x>-1/2 and x≤1/2 for ln(1+2x)).

`binterm((2x-3/x)^8, 2)` gives -48384x², with the Working:

    Term r: nCr times (2x)^(8-r)(-3/x)^r
    Power of x: 8-2r=2
    So r= 3
    Term: 56(2x)^5(-3/x)^3

It refuses a power no term has ("No term: r not whole").

### dsolvec(a, b, c[, f][, L=..][, Y=..][, D=..]) and dsolvesys(p, q, r, s[, x0, y0])  (PG45)

`dsolvec` solves aY''+bY'+cY=f. Letters are allowed in a, b, c (f must then be a constant) and are taken as positive. Conditions: `L=0` means Y tends to 0 as x grows (a bare `L` means Y stays finite); `Y=` and `D=` are Y(0) and Y'(0). `dsolve2()` now also accepts letters.

`dsolvec(1, 1, -2, 12e^(-x), L=0, D=0)` gives Y=3e^(-2x)-6e^(-x), with the Working:

    Discriminant: 9
    Roots m={-2, 1}
    CF: Y= Ae^(-2x)+Be^x
    PI: Y= -6e^(-x)
    General solution: Y= Ae^(-2x)+Be^x-6e^(-x)
    Grows with x: Be^x
    Y stays finite, so B=0
    Then Y tends to 0
    Y'(0)=0
    So A=3
    Y=0 when x={-ln(2)}

With letters: `dsolve2(1, 2K, K²+9)` gives Y=e^(-Kx)(Acos 3x+Bsin 3x) from "Auxiliary equation:", "Discriminant: -36", "Roots m=p±qi". A root that is a surd in letters is named: "Let N=√(AB)" (W if N is taken). It refuses when the sign of the discriminant depends on the letters ("Sign is not fixed").

`dsolvesys(K, -A, -B, K)` (x'=Kx-Ay, y'=Ky-Bx, in T) gives {x=Pe^(T(K+N))+Qe^(T(K-N)), y=..., N=√(AB)}, with the Working:

    x''=px'+qy'
    y'=rx+sy, qy=x'-px:
    x''+bx'+cx=0, b= -2K
    c= K²-AB
    Auxiliary equation: M²-2KM+K²-AB=0
    Discriminant: 4AB
    Let N=√(AB)
    Roots m={K+N, K-N}
    General solution: x= Pe^(T(K+N))+Qe^(T(K-N))
    y=(x'-px)/q= -NPe^(T(K+N))/A+NQe^(T(K-N))/A

The constants are the first two of A, B, P, Q, G, H that the coefficients do not use. With x0, y0 it finds them from x(0), y(0).

### transf(f, g)  (PG33 gap)

Trig shifts are now read off the arguments of the function instead of solving a trig equation.
- `transf(sin(x), sin(x+π/3))`: Translation, vector {-π/3, 0}.
- `transf(cos(2x), cos(2x-π/2))`: Translation, vector {π/4, 0}.
- `transf(sin(x), √3sin(x)-3cos(x)+4)`: the R-form lines (R=2√3, α=π/3), then "Stretch parallel to the y-axis, scale factor 2√3", "then translation by the vector {π/3, 4}".

The seven existing transf cases give the same codes as before.

## Past-paper parts

| Part | Now | How |
|---|---|---|
| y420 jun19 Q16b [9] | yes | cis((1/2)^K cos(Kθ), K, 1, N): the printed form up to the order of terms, cos((n+1)θ) written cos(θ+Nθ) |
| y420 jun22 Q14b [6] | yes | cis((1/3)^K sin((2K+1)θ), K, 0) = 6sin θ/(5-3cos 2θ) |
| y420 jun24 Q13bii [6] | yes | cis((1/3)^K sin(Kθ), K, 1) = 3sin θ/(10-6cos θ) |
| y420 jun25 Q15b, c [4+3] | yes | C+iS = 3e^(iθ)/(3-e^(4iθ)) is the S∞ line; C as printed |
| y420 jun19 Q8a, b [6+2] | yes | roots (-1±√3 i)/2 and 2, k=-1 (typed as x³-x²+Kx-2, as the question paper reads) |
| y420 nov21 Q8a, b [5+4] | yes | ±3/2, (1±√3 i)/2, p=-5, q=9 |
| y420 jun22 Q10a, b [6+4] | yes | -1±i, -1/2, -3/2, a=27, b=22 |
| y420 jun23 Q10a, b [6+1] | yes | 1±√2 i, 2, c=-6 |
| y420 jun25 Q12 [8] | yes | (1±√7 i)/2, ±3i, c=11, d=-9 |
| a1 J18 Q6b [2] | yes | seriesx((4-x³)^(-1/2), 6) |
| a2 J19 Q9a, b [2+2] | yes | seriesx(√(4-2x²), 4): 2-x²/2-x⁴/16, |x|<√2 |
| a2 N20 Q3 [3] | yes | binterm |
| a2 J24 Q9ci [2] | yes | 6x-9x², |x|<1/3 |
| a1 J22 Q6b [4] | yes | seriesx(sin(4x)+√cos(x), 2) = 1+4x-x²/4 |
| y420 jun19 Q5 [5] | yes | seriesx(sin(x)^2, 6) |
| y420 jun23 Q4b [2] | yes | x=1/8, √5≈143/64 |
| a1 J18 Q6di [2] | partly | the "next terms are positive: an under-estimate" line for a value put into the series; the question applies it to an integral, which the tool does not do |
| y420 jun25 Q8b, nov20 Q13c, d | no | proofs from the nth derivative |
| y420 jun23 Q17ai, aii [6+2] | yes | dsolvesys(K, -A, -B, K) |
| y420 jun23 Q17bi, bii [3+1] | yes | dsolvesys(0.015, -0.04, -0.01, 0.015, U, V): exponents print as 7T/200 and -T/200 |
| y420 spec Q16iiA [3], iv [4] | yes | dsolve2(1, 2K, K²+9); dsolvec(..., Y=0, D=12) gives 4e^(-Kx)sin 3x |
| y420 jun24 Q14b [5] | yes | example above, including x=-ln 2 |
| y420 nov20 Q16d [5] | already | the existing dsolve() does it; nothing new was needed |
| transf trig shifts, a2 J18 Q8a [7] | yes | above |

## Lines changed outside the owned files

- `cgos/src/math2d.c`, glyph1, the small-font branch (6 lines replacing 2). Exponents drew nothing for two-byte codes, so e^(iθ) showed as a bare "e" in the Working. The small maths font in the OS image does hold the E5 and E6 pages, at cells 217+ and 471+; those are now drawn (θ, π, λ in an exponent). It has no 7F page, so i (7F 50) is drawn as the plain small "i". That choice is mine: I did not check what the real OS draws there.
- `cgos/src/cas_show.c`, neg_exponent (1 line added): a power whose exponent contains i is not moved under a fraction bar, so 3-e^(-θi) is no longer written 3-1/e^(θi).

Both leave every screen suite at baseline.

## Lines changed in existing code inside the owned files

- `cas_cmd.c`: the op enum and the name table; the new cases; one fallback line each in the binomial and dsolve2 cases; `work_ascending` (set where the answer is shown, used around cas_render_work) so the Working of any series command is in rising powers like its answer.
- `cas_tools.c`: one line in cas_transf calling the new transf_fn before its "a f(x) + d" step. Everything else is appended.
- `castest.c`: the tool harness takes 8 arguments instead of 6, plus the new tool names.

## Things to know

- cas_rform with a forced form that does not fit returns the wrong sign of α: `rform(√3sin(x)-3cos(x), x, 1)` prints 2√3 sin(x+π/3). transf tries both signs and checks each at a point, so it is not affected. cas_trig.c was left alone.
- The calculator writes iθ as θi in a product, and e^(-2x) in an ODE answer as a fraction (3/e^(2x)). The second is the existing display rule; only powers with i were exempted.
- { and } have no key, which is why rootpat takes the pattern as plain arguments.
- The Working screens were checked through the real key path (Catalog, type, EXE, Tools > Show Working) for cis, rootpat, seriesx and dsolvec; the others were checked as text and as result screens.

## Left

- PG18: matching the answer to a typed target form; cos((n+1)θ) is written cos(θ+Nθ).
- PG28: the over or under-estimate line looks at the terms up to x^12 only, and is not tested by tooltest (the harness prints results, not Working lines); the Maclaurin proof from f^(n)(0); (ax+b/x)^n is covered by binterm only for one term at a time.
- PG45: f must be a constant when a, b, c hold letters; one condition for two constants is refused rather than left with one constant.
- transf: a shift of a mixed function such as x+sin(x) is still "Not Found".
