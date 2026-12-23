# GCSE Maths: faults found by two hunts, December 2026 (branch gcse-fix)

An independent checker played 879 cases on the number, geometry and statistics forms and the Triangle tool. Our own hunt played 489 on the
22 algebra forms: about a third checked by SymPy in the script, the rest read by eye against worked values. Nobody independent has checked the algebra forms.
Cases: `sci_gcse_*_cases.py` (last block of each), `gcsealgtest.py`, `v200triangletest.py`. They fail on 462f3d6b, except three that guard what was right.

## The checker's faults

| Form | Was | Now |
|---|---|---|
| Area: 1/2 ab sin C | refused every obtuse angle | takes it; says the other angle, 180-x |
| Rate | ml added to litres, g to kg | turned into the 1st amount's unit, with the line; a volume with a mass is refused |
| Recurring Decimal | "2" then 7 gave 25/9 | needs its point (0.2 or 2.); 0 says "Read as 0.8181..." |
| Probability Table | "x2x-0.1": the plus was lost | "x+2x-0.1" |
| Standard Form | "4783000=4800000" | "To 2 s.f.: 4783000 becomes 4800000" |
| Triangle | showed c = 3.5331 beside 12.1 | "Rejected: does not fit the other values" |
| Ratio, Price, Total | refused ratio, prices and the total | finds how many of each |
| Sine Rule | a triangle with an angle of 0 | "No triangle has these values" |
| % rows | 0.05 taken as 0.05 % in silence | says so beside the answer (change, amount, Best Buy, tax, share). Not on interest rates: 0.5 % is usual there |
| Scale Drawing | metres not said | "2 is counted in m2" |
| Capture, Recapture | 265.2 animals | 265, to the nearest whole one |
| Percentage Change | 1.04 and 0.12 | "Each rounded on its own: they are 1.035 and 0.115" |
| Repeated % Change | "round up: 4.2 %" came first | "Only if it must be at least E", in the working |
| Column Vectors | no steps | elimination, line by line |
| Cone; Plans page; Range | misleading text; 1--4 | true text; 1-(-4) |

Not faults: Fraction 5/0 does show Math ERROR (the replay closes the box); "How many in row 1" is used (a last ";" in the replay moved the keys).

## The same kinds elsewhere, and the algebra hunt

- Expand, Algebraic Fractions: 4x4x gave 44x, x+2x3x gave 24x; {4x}/{3}-{x-2}/{4} was refused. The most serious one.
- Solve: x^3-#2 x=0 said "none"; surd quadratics had the line 1=0; 8x2^x was printed 82^x.
- Refused though right: Identity with a and b in both lines; inverse of a cubic; Letters from Points with (x-a)^2+b; Rearranged with a fraction under a root; Quadratic Graph from its turning point and a root.
- Region: "no corners" where no point fits: now "none: no point fits them all".
- Wrong reasons on refusals: f(1) of a negative root, three points on a line, a letter in a denominator, an iteration that divides by 0.
- Brackets round negatives in averages, IQR, box plot, powers and differences.

Still refused, with a plain message: y=6/x in Two Equations (type xy=6), two curves together, cubes as a sequence from four terms.

## Seen on every board

`sym_search()` in x_formula.c: a value that breaks another equation is followed by "Rejected: does not fit the other values". Working only;
answers unchanged. Triangle from two angles and a side shows it, and any other formula form that finds a letter this way can. Nothing else in the shared code changed.

## Order of arguments

`fac_how()` set `z` and used it in the same call (Factorise, the line that splits the middle term). Now it is set first. Both compilers had read
the new value (seen in the SH code), so no screen was wrong. It was the only one -Wsequence-point finds in the sci_gcse files; `gcsealgtest.py` keeps it so.
That warning can't see order inside called functions, so the simulator was also built with clang, which takes arguments left to right as the
calculator does: 6449 questions on the GCSE forms, no difference in answers, working or messages.
Outside the GCSE files: `gt_graph.c` `et_e()`, `(g -= a) == g`. Not changed. In the SH code it does what it means to (is g a number).
