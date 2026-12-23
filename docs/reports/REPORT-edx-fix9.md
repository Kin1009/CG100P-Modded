# Smaller A-level tools: wrong answers a hunt found, and halves that rounded down

Branch `edx-fix9`, from 926859ae, with edx-fix8 (c6e8dc3e, R Form) and edx-fix7 (51999aed) merged in.

## Mended

| Fault | Now | Boards |
|---|---|---|
| Connected Rates in R, H, V, or with "y=" typed: 0, or Math ERROR | 4/3πR³, rate 2, R=5: 200π; the question's letters in every line (Edexcel's worker, `e_linked`, for both) | AQA |
| f⁻¹ of x²-4x with no domain; fg⁻¹ of √(x²-3) | "No inverse", and why; f⁻¹(5) asks for the domain | both |
| Sine Model with k=π/6 and Angle on Degree: 8.18 | 10, "Worked in radians" | Edexcel |
| solve(\|1/x\|>2) kept x=0; some with two surds gave "No Solution" | 0 left out; solved | both |
| Range of k in set notation lost k≠0 | Written inside the set | Edexcel |
| Working lost brackets: 1+ln(2)(x-2), 3x²-12×4 | (1+ln(2))(x-2), (3x²-12)×4 | both |
| Fixed-Point: "stops" and "converges" together | One of them; x=g(x) is taken as printed | both |
| Factor Theorem, u(n+1): "No value" when every value works | "Every value works" | both |
| Show That x=√(2x+5) to x²-2x-5=0: "Cannot Reach Form" | Squared, rearranged | both |
| A half went down: 11.25 to 3 s.f. was 11.2, 2.675 was 2.67 | Up, away from 0, in answers and Working. The calculator's own display and 10-figure answers stay | all, GCSE too |

## Tests

- `purehunttest.py`: keys from HOME for each fault above; the new cases fail on 926859ae.
- `roundhalftest.py`: halves to 2-5 s.f. and 1-5 d.p., both signs, against decimal arithmetic, and three sets of keys from HOME.
- Expected texts changed, each a half: P(X=3)=0.108375 is 0.10838 (v110fmstatstest); T=11.25 is 11.3, a=3.175 is 3.18, a=3.675 is 3.68 (fix7mechtest).
- Random questions against brute force: inequalities, range of k, rates, inverses. No wrong answer left in those.

## Left

- Logs in a and b with numbers (log₂3=a, log₂5=b, find log₂45): written and working, taken out for its 520 bytes.
- f⁻¹ of a cubic such as 2(x+1)³+1: "No inverse found", a refusal and not a wrong answer.
- `fbtest.py` (not in the baseline) did not compile before this branch either: `fb_model_t` has no `g98`.
- `latetest.py`: 2 checks fail on edx-fix7 (51999aed) as well: its `linef` and `headf` in shortcall.c call into the solve pack.
