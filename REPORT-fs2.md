# FS2: reverse solving in the Formula Solver (PG09), branch `fs2`

Tested in the simulator and the host engine harness only, not on the calculator.

## What is new

**1. Any row can be the unknown.** Every row of a form is typed or left as `?`.
Where the number search has no equation with just one unknown left, the exact
search now carries one unknown as a letter, writes the others in terms of it,
and solves the equation that is left (`xf_solve_any`, `rev_solve` in
`x_formula.c`). All roots are found; a root that sends any row out of its range
is rejected with the reason: `Rejected: e < 0`, `Rejected: e > 1`,
`Rejected: speed < 0`, `Rejected: not an acute angle`. Letters work the same way
(a loss typed as `5/24 MU²` gives `e=2/3`).

**2. Working for results in numbers.** On any result (not the two Normal forms)
`FORMAT`, or `TOOLS > Show Working`, shows the lines: `Use:` the equation in
the rows' names, `Substitute:` it with the values in, then the value. It is made
when asked for, from the same values. Short exact values stay exact (`2/5`,
`√13`); longer ones are carried as decimals and shown to 5 figures. Momentum and
Newton's law are shown as the two equations a student writes, then solved
together.

**3. Collisions has two more rows:** `Loss %` (of the kinetic energy before) and
`v₂-v₁` (the separation speed).

**4. A fourth list, Further Mechanics** (`TOOLS` on Equation's type screen, then `4`):

| Key | Form | Rows |
|---|---|---|
| 4 1 | Oblique Impact (two spheres) | m₁ m₂ e, u₁ α₁, u₂ α₂, w₁ w₂ (velocities along the line of centres after), v₁ β₁, v₂ β₂, I, Loss |
| 4 2 | Impact with a Wall | m, ux (along the wall), uy (into it), u, α, e, v, β, Turn, I, Loss, Loss % |
| 4 3 | Energy on a Slope | m g u v θ d μ R P h F: one d sets h = d sin θ and the work against friction and R |
| 4 4 | Energy on a Slope (down) | the same, moving down |
| 4 5 | Vertical Circle | m r g, u (lowest point), θ (from the downward vertical), h, v, T, u min (= √(5gr)) |
| 4 6 | Vertical Circle (outside) | m r g, u (top), θ (from the upward vertical), h, v, R (R=0: it leaves) |
| 4 7 | Centre of Mass | m₁ x₁ y₁, m₂ x₂ y₂, m₃ x₃ y₃, x̄, ȳ (a part cut out: negative mass) |

Each has `TOOLS > Assumptions`. With extras off (`SIM_VANILLA=1`) nothing changes
(formtest's vanilla check passes).

## Worked examples (keys from Equation's type screen)

**y431 Jun24 Q4b [3], KE falls by 21%.** `TOOLS 1 6`, `3 EXE 1 EXE 1 EXE 0 EXE`,
down to `Loss %`, `21 EXE`, `→|`. Result: v₁=0.65, v₂=1.05, **e=0.4**, I=1.05,
Loss=0.315. `FORMAT`:

    Use: m₁u₁+m₂u₂-m₁v₁-m₂v₂=0      Substitute: 3-3v₁-v₂=0
    Use: v₂+u₂e-v₁-u₁e=0            Substitute: -v₁+v₂-e=0
    v₁=(3-e)/4                      (the mark scheme's given answer)
    v₂=3(1+e)/4
    Use: 2Loss+m₁v₁²+m₂v₂²-m₁u₁²-m₂u₂²=0     Loss=3/8-3e²/8
    Use: 200Loss-m₁u₁²Loss %-m₂u₂²Loss %=0   Substitute: 12-75e²=0
    e=-2/5   Rejected: e < 0
    e=2/5    v₁=13/20   v₂=21/20

**y421 jun19 Q11a [7], find the velocities before.** Along the line of centres, in
Collisions: m₁=0.2, m₂=0.6, v₁=-4, v₂=2, e=0.5, u₁ and u₂ blank. Result
**u₁=9.5, u₂=-2.5** (mark scheme 9.5i+2j, -2.5i+3j; the j parts are unchanged and
are not typed). Working: momentum `-2+u₁+3u₂=0`, Newton's law `19-2u₁=0`.

**y421 nov21 Q5 [6], e from a 45° direction after.** `TOOLS 4 1`: m₁=2, m₂=4, e blank,
u₁=6, α₁=0, u₂=2.5, α₂=90, β₂=45. Result **e=0.25**, w₁=1, w₂=2.5. Working is the
mark scheme's order: `w₂=5/2`; momentum `2-2w₁=0`, `w₁=1`; Newton's law
`3-12e=0`, `e=1/4`; then the speeds (`v₁=-1  Rejected: speed < 0`, `v₁=1`).

**y421 jun24 Q12b [7], A at rest after.** `TOOLS 4 1`: 3, 5, e=0.8, u₁ blank, α₁=0,
u₂=2, α₂=60, and v₁=0 (or w₁=0). Result **u₁=9, w₂=6.4, v₂=6.630**, β₂=15.14
(part c: 60-15.14=44.9), β₁=? (a sphere at rest has no direction). With α₂=120
the screen says No Solution: B would have to be moving away from A.
**Q12d [4]:** `TOOLS 4 2`: m=5, ux=6.4, uy=√3, Loss %=5 gives e=0.517.

**y421 jun19 Q11b [3] and c [4], wall.** `TOOLS 4 2`: m=0.6, ux=3, uy=2, Loss=1.152.
Result **e=0.2**, Turn=41.28. Working: `u=-√13  Rejected: speed < 0`, `u=√13`,
`-687+75v²=0`, `4-100e²=0`, `e=-1/5  Rejected: e < 0`, `e=1/5`.

**y431 Nov20 Q4 [8], energy method, range of x.** `TOOLS 4 3`: m=20, u=9, v=4,
θ=30, d blank, μ=√3/49, P=0. Result **d=6.25**, h=3.125, F=6. Working:
`F-mgμcos(θ)=0`, `F=6`; `h-d sin(θ)=0`, `2h-d=0`; the work-energy line,
`-1300+208d=0`, `d=6.25`. The student still has to say "the pull is positive,
so x > 6.25".

**Vertical circle, y421 jun24 Q11b.** `TOOLS 4 5`: m=1, r=0.5, θ=90, v=3.2 gives
u=4.477; then with that u and T=32, θ=66.93 from the downward vertical, which is
23.1° below the horizontal (the printed answer).

**Centre of mass, y421 jun25 Q1.** `TOOLS 4 7`: 7, -2, 3, 2, 4, 2, m₃ blank, 1, -2,
x̄=0. Result **m₃=6, ȳ=0.8667** (Working: `6-m₃=0`, `-13+15ȳ=0`, `ȳ=13/15`).

## Past-paper parts

| Part | Now |
|---|---|
| y421 jun19 Q11a [7] | Answered (along-line part in Collisions; the student keeps the j parts) |
| y421 jun19 Q11b [3], c [4] | Answered (wall: e=0.2, Turn=41.3) |
| y421 jun24 Q12b [7], c [3], d [4] | Answered (9, 6.63; 15.1 then 60-15.1 by hand; e=0.517) |
| y421 nov21 Q5 [6] | Answered, Working in the mark scheme's order |
| y431 Jun24 Q4a [4], b [3] | Answered (a in letters: e typed as E) |
| y431 Nov20 Q4 [8] | The boundary x=6.25 and every Working line; the inequality itself is the student's |
| y431 Nov20 Q6d [4] | Answered in letters (e=2/3) |
| y421 jun25 Q7a, Q1; y421 jun24 Q11b; y421 jun23 Q12a(ii) | Answered (also in formtest) |
| y421 jun23 Q12b [6] (range of the mass ratio) | Not answered: needs e in terms of k, then an inequality; the exact search cannot simplify it and stops |

Givens from the brief: KE lost (value, %, letters), impulse, direction after,
velocity after, A at rest after, separation speed, tension at breaking, a
reaction, required centre of mass, one slope distance d: all done. "KE kept" is
typed as Loss % = 100 - kept. Not done: a KE ratio between the two spheres, and a
"maximum range" row (in Projectile, R with θ=45 gives U; a test covers it).

## Tests and size

- formtest: 237 → **402** (engine 167 → 255: 88 new cases, each against a closed
  form or the mark scheme; 4 new random suites and 5 exact-against-number suites,
  0 wrong; screens 70 → 147).
- `tests/run.sh`: ALL AT BASELINE. tooltest 149, ineqtest 24, trigtest 40,
  simulttest 12, odetest 26, pftest 12, sertest 12, bintest 9, rformtest 8,
  fbtest 130: all unchanged.
- CGOS.g3a: 895,264 → **907,444** bytes (+12,180). The build has no errors.
- Existing screens that changed (each viewed): `popup`, `mech_list_back` (the
  fourth list); `collisions`, `collisions_result`, `collisions_letters`,
  `collisions_letters_down`, `tools_form` (the two new Collisions rows).

## Things to know

- Outside my files I changed `cas.h`/`cas.c`: field slots 10 → 15 (Oblique Impact
  has 15 rows) and `CAS_WORK_MAX` 24 → 48 (Working lines).
- New forms are in a list of their own because fbtest reaches Free Body as the
  last Mechanics item; putting them after it broke 98 of its screens.
- Result rows still show decimals (e=0.6666666667); the exact value (2/3) is in
  the Working. Showing exact values on the result screen would change existing
  screens, so I left it.
- A typed decimal longer than 4 places is now carried as a decimal by the exact
  search (it used to become a fraction of up to 10⁹).
- Rejected roots are listed in the Working only; the result screen just shows
  the roots that stand.

## Left

- Exact values on the result screen (a switch, or exact when short).
- Inequality answers (Nov20 Q4's "x >", jun23 Q12b's range).
- A KE ratio row and a maximum-range row.
- Oblique Impact needs the student to pick the angle's sense (0 to 180 from A to
  B); a wrong sense gives No Solution with no hint why.
- Not run on the calculator: speed of the exact search there is unknown (a few
  ms on the host).
