# Mechanics: wrong answers a hunt found

Branch `edx-fix7`, from 7c69c13c. The hunt opened each question from HOME and compared the answers with hand working.

## Rule for every mechanics form

A typed value is used, refused, or named above the answers: "Not used: Driving force". `parse()`, `value_of()` and `pt_of()` note
which fields were read (`xs_read`); `NOT_USED(i)` is for one that was read but that no answer depends on; `not_used()` in x_eqx.c
writes the rows. Forms: Constant Acceleration, Slope, Moments, Projectile, Variable Acceleration, Forces as Vectors, Connected
Particles, both graphs, Motion with i and j, Two Strings, Ladder.

## Mended

| Fault | Now | Boards |
|---|---|---|
| R=-3i+4j was "126.87° above -i" | 53.13° above -i; on an axis "Along -i" | AQA |
| Connected Particles ignored μ, a resistance, a hill | Tow bar with μ and up a slope, resistances in every set-up; the rest named | both |
| Its trailer with m₂ empty | m₂ from a and one force | both |
| "m₁ moves: Down" said at rest when it goes up | "But m₁ goes up", with its a and T | Edexcel |
| Slope with the letter m: friction the wrong way, moving where it rests | The direction is worked out; "(if it moves)" when a letter leaves it open | AQA |
| Moments: X for a place ignored a typed reaction; M and 2M "don't balance" | Solved for X; letters work | both |
| Moments: masses below 0, places off the beam | Refused | both |
| Projectile: a place after it has landed | "Landed: t=2.04 s" above it | both |
| "Passes through" a point 0.015 m away | "just below" or "just above" | Edexcel |
| Constant Acceleration's Working: 20=X2+32²÷2 | 20=X×2+3×2²÷2 | both |
| Flat ground: "up the slope" | "It moves: friction acts against it" | AQA |
| Slope with a=0 | "constant speed" | both |
| Slope P below 0; a Ladder load below 0 | Refused | Edexcel |
| Forces at a Point: a force below 0 | "(the opposite way)" | both |
| Rod, Peg or Hinge: weight or load past the end | Refused | both |
| Velocity-Time Graph, i and j, F=ma: values that contradict | Refused, or "Another force" | both; F=ma AQA |
| Ladder: "Peg from A" is along the rod | The box says so; its description names Further: Rod, Peg or Hinge for a height | Edexcel |
| Variable Acceleration: zeros of v missed, 5sin 2t to t=3 was 0.0996 m | Every zero in the time, touches too: 9.90 m; no distance where v breaks off | AQA |
| Variable Acceleration: \|v\|=2√5(t-2), below 0 before t=2 | 2√5\|t-2\| | AQA |
| Variable Acceleration: s at a time | "(displacement)" under it | Edexcel |
| Formula Solver, Forces & Friction: a block that friction holds got a=6.02 | "If at rest, it stays at rest: a=0, F=3.404 N. If already sliding:" above the values | both |
| Free Body: μ=-0.577 when the friction is drawn the wrong way | μ=0.577 "(friction acts the other way)"; no contact when R is below 0 | both |
| Rod, Peg or Hinge: a rod that tips gave μ ≥ -4.2 | "It tips up: R at A is below 0" | both |
| Motion with Vectors: imaginary times | Left out | both |
| Ladder: a weight typed as 20g was refused | Taken, g=9.8 | Edexcel |

## Checked

- `fix7mechtest`, 78 cases, most of them the hunts' own keys; main before edx-fix5 passes 6 of them, all controls.
- Random questions against separate Python working (seed 11): Connected 300, F=ma 200, Slope 200, Moments 200, all agree. Main agreed on 67 of 300, 141, 51 and 111 of 300 (seed 1).
- Variable Acceleration's distance against a sum of |v| over 40,000 steps: 470 random v(t) in t, sin, cos, e^t and roots.
- 13 mechanics suites replayed beside main's simulator, all screens and Working compared: only the changes in the table differ.
- `v110edexceltest`'s picture of the Ladder form was recorded again: its box now reads "(along the rod)".

To make room, common pairs of calls became one (`sm_mul`, `simp_less`, `mul_add`, `linef`, `fwd`, `solved`, `zeros_of`), and `shortcall.h` has more twins (`c_0`, `c_is0`, `is_fin`): the same steps in less code. `cas_solve_between()` in cas_alg.c is `cas_solve_numeric()` over a range, in radians.

## Left

- An angle of projection below the horizontal is still refused; Across and Up work.
- A Velocity-Time Graph with two letters; AQA Slope with a P that lifts the block; "+-" in AQA Slope's Working.
- Variable Acceleration lists six times at rest, the rest are in the Working; over 24 zeros it gives no distance.
- Formula Solver's Working for a held block is still the sliding one.
- Not run on a calculator.

![Results in Light](../shots/edx-fix7/results-light.png)
