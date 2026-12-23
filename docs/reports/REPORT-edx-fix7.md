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

## Checked

- `fix7mechtest`, 61 cases, most of them the hunt's own keys; main passes 6 of them, all controls.
- Random questions against separate Python working (seed 11): Connected 300, F=ma 200, Slope 200, Moments 200, all agree. Main agreed on 67 of 300, 141, 51 and 111 of 300 (seed 1).
- 13 mechanics suites replayed beside main's simulator, all screens and Working compared: only the changes in the table differ.
- `v110edexceltest`'s picture of the Ladder form was recorded again: its box now reads "(along the rod)".

To make room, common pairs of calls in the mechanics files became one (`sdiv`, `next_head`, `solved` ...): the same steps in less code.

## Left

- An angle of projection below the horizontal is still refused; Across and Up work.
- A Velocity-Time Graph with two letters; AQA Slope with a P that lifts the block; "+-" in AQA Slope's Working.
- Not run on a calculator.

![Results in Light](../shots/edx-fix7/results-light.png)
