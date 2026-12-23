# GCSE Higher: geometry, trigonometry, mensuration, circle theorems, vectors

Branch gcse-geometry, from gcse-base (a470f236). Forms: cgos/src/sci_gcse_geo.inc (Database > GCSE Maths, five groups), the
Triangle tool (x_solve.c, t_tri), a letters column for a table (sci.c, kind 'v'). Tests: tests/sci_gcse_geo_cases.py (scitest),
tests/v200triangletest.py. Papers used: June 2022 to 2024 only.

## The lost parts, before and after

81 parts, 223 marks lost before, 37 after. Marked by reading the scheme against the screens; nobody else has marked it.
Where a scheme mark is for a step no screen gives, it is counted as lost. Reasons and proofs count as found when the page has
the scheme's words; the student still has to choose them. Drawings are done by hand from the corners or the steps shown.
The two enlargements and the translation were checked with the scheme's image or vector; corners that are only drawn on a grid were
replaced by others that move the same way (Describe the Move).

| Part | Before | After | How |
|---|---|---|---|
| aqa-jun22-2H 11 | -5 | 0 | Right-Angled Triangle 30, 16: 34 and 240; Area of a Shape 34, 52: 1768 |
| aqa-jun22-2H 13(a) | -2 | 0 | Two Solids Joined 24, 117: 99525 |
| aqa-jun22-2H 13(b) | -3 | 0 | Similar Shapes 24, 2: 1728 : 1 |
| aqa-jun22-2H 17 | -1 | 0 | Plans, Elevations |
| aqa-jun22-2H 19 | -3 | 0 | Ratio on a Line twice: D (23, 14), E (32, 8) |
| aqa-jun22-2H 24 | -2 | 0 | Line at Right Angles (2,8) (6,15), new (0,9) (,17): -14 |
| aqa-jun22-2H 28 | -4 | -2 | Regular Polygon 12: 150; Angles with x for the rest; the last step of the proof is the student's |
| aqa-jun22-3H 11 | -1 | 0 | Angles with x: trapezium |
| aqa-jun22-3H 12(a) | -2 | 0 | Bearings, B from both: 315 |
| aqa-jun22-3H 12(b) | -1 | -1 | nothing for it |
| aqa-jun22-3H 16(a) | -3 | 0 | Scale Drawing 500, 3; Cylinder 1500, 17 |
| aqa-jun22-3H 16(b) | -2 | -2 | nothing for it |
| aqa-jun22-3H 18 | -5 | -5 | (the reasons are on Circle Theorems; the proof with letters is not) |
| aqa-jun22-3H 2 | -1 | 0 | Column Vectors: (-7, 10) |
| aqa-jun22-3H 4 | -3 | 0 | Right-Angled Triangle hyp 10, adj 4: 66.4 |
| aqa-jun23-2H 10 | -2 | 0 | Describe the Move |
| aqa-jun23-2H 11 | -4 | 0 | Sphere, Hemisphere 12, fill 325, 8: 71.8 % |
| aqa-jun23-2H 12 | -2 | 0 | Similar Shapes: yes |
| aqa-jun23-2H 17 | -4 | 0 | Two Right Triangles: hyp 4, 37, shared adjacent; then opposite, hyp 9.3: 20.1 |
| aqa-jun23-2H 20(a) | -1 | 0 | Circle Theorem Angle 130: 65 |
| aqa-jun23-2H 20(b) | -1 | -1 | nothing for it |
| aqa-jun23-2H 20(c) | -1 | -1 | nothing for it |
| aqa-jun23-2H 6(a) | -2 | 0 | Regular Polygon 8: 45 |
| aqa-jun23-2H 6(b) | -1 | 0 | Regular Polygon: its last line |
| aqa-jun23-2H 9 | -4 | -2 | Ratio on a Line A, C, 1 : 1; C is the student's |
| aqa-jun23-3H 16 | -4 | -1 | Right-Angled Triangle 20, 16: 12 and 96; the 20 from the ratio is the student's |
| aqa-jun23-3H 21 | -3 | -1 | Plans, Elevations: fewest 165 by its rule; the most only in words |
| aqa-jun23-3H 22 | -3 | 0 | Describe the Move: -1/2, (7, 4) |
| aqa-jun23-3H 23(a) | -2 | 0 | Journey, Two Bearings: 78.99 |
| aqa-jun23-3H 23(b) | -1 | 0 | Journey, Two Bearings: 234 |
| aqa-jun23-3H 6 | -2 | -1 | Prism, Cuboid twice with 1 cm edges: 6 and 10; the reason is the student's |
| aqa-jun24-2H 1 | -2 | 0 | Circle Theorems: parts of a circle |
| aqa-jun24-2H 12 | -1 | 0 | Congruent, Similar: SSS |
| aqa-jun24-2H 18 | -3 | 0 | Right-Angled Triangle hyp 23.7, 52: 14.6 |
| aqa-jun24-2H 23 | -4 | 0 | Vectors in a and b: DC, CE, CF, DEF: DE=4EF |
| aqa-jun24-2H 25 | -5 | 0 | Edges in a Ratio, triangular prism 3, 4, 5, 12, 1125: 150 |
| aqa-jun24-3H 15(b) | -2 | 0 | Line at Right Angles: y=(1/2)x-17/2 |
| aqa-jun24-3H 18(a) | -3 | 0 | Sine Rule 7, 35, 11: 64.3 |
| aqa-jun24-3H 18(b) | -1 | -1 | (the page says two triangles can fit, not which side moved) |
| aqa-jun24-3H 2 | -3 | 0 | Right-Angled Triangle 24, 31: 39.2 |
| aqa-jun24-3H 21(a) | -3 | -1 | Cylinder r 1, V 4/3pi: 4/3; with 1 for r, not letters |
| aqa-jun24-3H 21(b) | -2 | 0 | Cylinder 1, 1 and 3, 2: 18 |
| aqa-jun24-3H 23 | -1 | 0 | Describe the Move, its note |
| aqa-jun24-3H 5 | -2 | 0 | Prism, Cuboid; Plans, Elevations |
| edx-jun22-2H 17(a) | -4 | 0 | Two Solids Joined d 7, 120pi: 25.9 |
| edx-jun22-2H 17(b) | -1 | -1 | nothing for it |
| edx-jun22-2H 2 | -2 | 0 | Describe the Move: (-5, 6) |
| edx-jun22-2H 20 | -4 | 0 | Circle Theorem Angle 132: 66, 114; Angles with x 66, 16: 98 |
| edx-jun22-2H 5 | -3 | 0 | Ratio on a Line 2 : 3: (14.5, 21) |
| edx-jun22-3H 1 | -2 | 0 | Right-Angled Triangle 8.5, 4: 7.5 |
| edx-jun22-3H 12 | -3 | 0 | Two Right Triangles 8, 45; 20: 23.4 |
| edx-jun22-3H 13 | -3 | 0 | Column Vectors: (-1, 4) |
| edx-jun22-3H 15 | -3 | 0 | Congruent, Similar: the proof |
| edx-jun22-3H 18 | -5 | 0 | Area of a Shape, trapezium 12, 14, 147: 9; 3-D 14, 6, 9: 30.6 |
| edx-jun22-3H 7 | -3 | -3 | nothing for it |
| edx-jun23-2H 12 | -4 | 0 | Right-Angled Triangle 8, 10; Circle: 40.2 |
| edx-jun23-2H 19 | -3 | 0 | Right-Angled Triangle 12.6, 9.3, nearest 0.1: 46.989 |
| edx-jun23-2H 20 | -4 | 0 | Vectors in a and b OT, RT, OMR 2:3, MT: 1/5(3a+2b) |
| edx-jun23-2H 23 | -3 | 0 | Similar Shapes 1, 3, 6: 1 : 8 : 27 |
| edx-jun23-2H 24 | -5 | -5 | nothing for it |
| edx-jun23-3H 10 | -2 | 0 | Two Right Triangles 6.8, 41; 55: 3.12 |
| edx-jun23-3H 14 | -2 | 0 | Triangle for OB; Arc, Sector (Degrees) 80: 19.9 |
| edx-jun23-3H 16 | -2 | 0 | Enlargement -2, (-2,-2): the corners, then drawn by hand |
| edx-jun23-3H 18 | -5 | 0 | Frustum 3, slants 10, 6: 98.8 |
| edx-jun23-3H 22 | -3 | 0 | Column Vectors, only parallel: b=3a |
| edx-jun23-3H 3 | -5 | -1 | Angle Reasons (isosceles: the steps and the words); the sums by hand |
| edx-jun24-2H 10 | -3 | -3 | nothing for it |
| edx-jun24-2H 17 | -4 | 0 | Similar Shapes: 12 : 15 : 5 |
| edx-jun24-2H 19(a) | -4 | 0 | Vectors in a and b, 3rd kb: 1/18(-a+10b+8kb) |
| edx-jun24-2H 19(b) | -1 | 0 | the same: not parallel to OB |
| edx-jun24-2H 22 | -4 | 0 | Congruent, Similar: the proof |
| edx-jun24-2H 7 | -4 | 0 | Angles with x, quadrilateral: 25, trapezium |
| edx-jun24-2H 8 | -3 | 0 | Scale Drawing 5, 28: 700; Area of a Shape: 35 |
| edx-jun24-3H 12 | -2 | 0 | Enlargement -2, (0,0): (-2,-4) (-2,-6) (-6,-4) |
| edx-jun24-3H 18 | -5 | 0 | Area: 1/2 ab sin C (17, 35, area 54) 11.076; Triangle b=11.076, A=48, B=57: 52.5. Or Triangle c=17, A=35, Area=54 |
| edx-jun24-3H 21 | -4 | -4 | nothing for it |
| edx-jun24-3H 3(a) | -1 | 0 | Plans, Elevations |
| edx-jun24-3H 3(b) | -2 | -1 | Plans, Elevations in words |
| edx-jun24-3H 7 | -4 | 0 | Cylinder 100, 30, rate 250: 62.8 minutes |
| edx-jun24-3H 8 | -1 | 0 | Column Vectors: 5 right, 8 up |
| edx-jun24-3H 9 | -3 | 0 | Pyramid 8, 216: 10.125 |

## What was wrong

- Triangle: 10 of the 35 sets of three facts said "Not enough given to find it", 9 of them wrongly (the area with a side and an
  angle, or with two sides). Now every set solves, or says "Angles give only the shape". Two sides and the area: both triangles, C
  acute and C obtuse; a, b and the area gave only the acute one before. An area that is too large says so.
- The sine rule asked for: the Sine Rule form writes it. The Triangle tool still works by the cosine rule.
- Found while checking the cases against the schemes: two of my own cases had wrong numbers (a height read as 12 for 9, a minus sign
  lost in the PDF's text), and the page's rule for the fewest cubes was wrong. All three are put right.

## What an AQA A-level user sees differently

- Database has a row more, GCSE Maths, under the others (its scroll bar is shorter), and HOME's search has GCSE rows, always last.
- Triangle (Solve a Question), both boards: the sets above. All other sets are as they were (lettertest, v1solvetest, v1solve2test).
- With + off: nothing.

Left as they are because a change would show at A-level: the Triangle tool with 90 typed still works by the cosine rule, not by
Pythagoras (the GCSE form does); Geometry still says Dilation (the GCSE form is called Enlargement); Arc and Sector is untouched.

## Search words wanted

The GCSE form is found by these words, but under other hits, so it is far down or on a second screen:

- triangle, area, volume, surface area, angle, tangent, trapezium, parallel lines, vector, ratio, translation, transformation,
  sector, arc, similar, enlarge, scale factor, perpendicular, polygon, circle theorem, column vector, exterior angle, density,
  plan (Planck constants first), fill (Fill Matrix first), alternate segment, circumference, cone, sphere, pyramid.
- "right angled" gives vtri() and Vectors: Points A, B, C first; Right-Angled Triangle should come before them.

## What is left (37 marks)

Proofs and "show that" with letters (aqa-jun22-3H 18, edx-jun22-3H 7, edx-jun24-3H 21, the last step of aqa-jun22-2H 28), the area
between octagons (edx-jun23-2H 24), sin a = tan b with sides in x (edx-jun24-2H 10), and reasons about a changed drawing
(aqa-jun22-3H 12(b) and 16(b), aqa-jun23-2H 20(b) and (c), aqa-jun24-3H 18(b), edx-jun22-2H 17(b)).

## Size and tests

CGOS.g3a: 2,566,660 bytes before (gcse-base), 2,643,920 after: 77 KB more, under 3 MiB. No new warnings in the changed files. Compute
cost was not measured. Nothing was tried on a real calculator.

Suites: scitest 925, lettertest 2070, v200triangletest 74 (50 with the old Triangle), v1solvetest, v1solve2test, v110maths1test, v1dbtest,
v110polishtest, v103themetest, v103theme2test, edxmechtest: all at their baseline. v200langtest 27 of 27 (its baseline of 9797 needs files
this PC lacks, as on main). The full set of suites was not run.

Re-recorded, each looked at: Database's frames (v1dbtest my_back, my_menu_plus, my_menu_plus_lit; v110polishtest database and database2 in
four themes: only the scroll bar), lettertest's "XS_TRIANGLE q3" on both boards (two sides and the area: it now shows both
triangles), tools/langlist.txt (new texts, moved line numbers). scitest's check that a page opens now counts its lines (it looked for a
number like 4-5, which only chemistry's pages have).

Pictures: docs/shots/gcse-geometry/.
