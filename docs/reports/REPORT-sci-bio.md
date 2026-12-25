# A-level Biology (AQA 7402)

Branch `sci-bio`, on `sci-chem`. Database has a new row, **Biology**, when + is on: 10 topics, 73 forms (two of them, Rf and percentage uncertainty,
are Chemistry's own). They work as Chemistry's do (`cgos/src/sci.h`): leave empty what is asked for, choose units on the row, read the answer, then the
working. With + off nothing of it is there.

![topics](../shots/sci-bio/topics.png) ![setup](../shots/sci-bio/quadrat-setup.png) ![result](../shots/sci-bio/quadrat-result.png)
![working](../shots/sci-bio/quadrat-working.png) ![test](../shots/sci-bio/chi2-result.png) ![conclusion](../shots/sci-bio/chi2-conclusion.png)

## Score

A blind check by somebody else on June 2021, 2023 and 2024 got **66 of 102 marks** (54 parts). That is the figure to trust: see "The blind check" below.
On the papers the forms were built with: 51 parts of real papers (June 2019, 2020 and 2022, papers 1 to 3), 87 marks, in 54 plays key by key from HOME (three parts
take two forms). Every answer shown agrees with the mark scheme. **How far to trust that:**

- I marked it myself, and I built the forms with these papers and mark schemes open. It is not a blind score.
- Only parts with a calculation, a test to choose or a P value to explain are in it: a small share of a Biology paper. The rest is written answers.
- Two rows are only a first step: P3 June 2019 6.2 then needs a point read from the graph, and P3 June 2022 1.3 a sum done by hand (2 x (141+146)=574).
- Values read from a figure (image length, beat, times, graph points) were typed as the mark scheme reads them. Reading them is still the student's.
- For "Which Test?" and "What P Means" the words are general. The mark scheme also wants the question's own subject ("the difference in mean mass ...").
- Two need the Accuracy row to give the form the question asks for: P2 June 2022 8.1 (Standard form) and P3 June 2019 5.4 (Whole number: "to the nearest
  hour"; 3.09 would get 1 of the 2 marks).
- Checking the mark schemes for figures found a lost mark: 73 for 73.4 (P3 June 2019 3.5: "any correct rounding except 73"). Whole numbers typed in
  Biology now count as at least 3 figures. Two answers are still rounder than the full value (6.0x10⁸, which the scheme accepts, and 32000 for 32016 in the
  two-step part, where it accepts 3.20x10⁴); the unrounded value is beside each.

| Paper, question | Marks | Form and what is typed | Keys | Got |
|---|---|---|---|---|
| Jun19 P1 01.3 | 2 | Magnification: Size of image=4.5, Magnification=500, Uncertainty, ruler=1 | 22 | Actual size 9.0 µm, Uncertainty, size ± 2.00 µm |
| Jun19 P1 04.3 | 1 | Which Test?: The data=numbers, Compared=expected | 21 | Statistical test Chi-squared |
| Jun19 P1 04.4 | 3 | What P Means: this=0.03 | 32 | Result significant, Null hypothesis reject |
| Jun19 P1 08.1 | 2 | Dilution, Stock: Conc. of stock=1, Conc. wanted=0.04, Total=20 | 21 | Volume of stock 0.80 cm3, Volume of water 19.20 cm3, Dilution factor 25 |
| Jun19 P1 08.2 | 2 | Gradient, y=mx+c: x of point 1=0.04, y of point 1=-1.95, x of point 2=0.12, y of point 2=-5.84, y of another=-3.41 | 57 | x of another point 0.0700 |
| Jun19 P1 08.3 | 2 | Percentage: Whole=60, Percentage=15 | 26 | Part 9.000 |
| Jun19 P1 09.2 | 2 | How Many Times: The greater=63*23^-0.27, The other=63*550000^-0.27 | 50 | Times greater (ratio) 15.2 : 1 |
| Jun19 P2 01.2 | 1 | % of a % of a %: First=2.1, then this % of it=12.7*58.2/100 | 37 | Answer 0.155 % |
| Jun19 P2 01.3 | 2 | % of a % of a %: Starting=24525, First=12.7, then this % of it=5.7 | 33 | Answer 178 |
| Jun19 P2 03.5 | 1 | Dilution, Stock: Concentrations=g dm, Conc. of stock=1000 ppm, Conc. wanted=10 ppm, Total=40 | 27 | Volume of stock 0.400 cm3, Volume of water 39.600 cm3 |
| Jun19 P2 05.2 | 2 | DNA to Amino Acids: DNA, base=9.531 kilobases | 26 | Length of the DNA 3.241 µm |
| Jun19 P2 06.5 | 2 | Hardy-Weinberg: Dominant=64 | 20 | Aa, carriers: 2pq 48.0 %, Allele a (recessive), q 0.600 |
| Jun19 P3 01.3 | 1 | Gradient, y=mx+c: Gradient=0.72, Intercept=4, y of another=16.56 | 44 | x of another point 17.44 |
| Jun19 P3 03.5 | 1 | Cardiac Output: Heart rate=64, Cardiac=4700 | 24 | Stroke volume 73.4 cm3 |
| Jun19 P3 05.4 | 2 | Speed (Impulse): Distance=48, Time=? h, Speed=259 mm min-1, Accuracy=Whole number | 35 | Time 3 h |
| Jun19 P3 06.1 | 1 | Log Scale: log10 of it=9, log10 of that=12 | 35 | First, % of second 0.100 % |
| Jun19 P3 06.2 (first step) | 1 | Log Scale: Number=3.98e11 | 36 | log10 of it 11.6 |
| Jun19 P3 06.5 (first step) | 1 | Surface Area: Volume: Shape=Sphere, Lengths in=mm, Diameter=35.8, pi=3.14 | 28 | Volume 24000 mm3 |
| Jun19 P3 06.5 (second step) | 1 | Percentage Change: New=24012, Percentage=-25.0 | 34 | Original value 32000 |
| Jun20 P1 03.4 | 1 | Cardiac Output: Time of=0.36 | 19 | Heart rate 167 min-1 |
| Jun20 P1 04.1 | 1 | Share in a Ratio: Total=100, Part 1=70, Part 2=30, Part 3=1 | 37 | Share 1 69.3, Share 2 29.7, Share 3 0.990 |
| Jun20 P1 05.2 | 2 | Percentage Change: Original=17.3, New=11.6 | 30 | Percentage change -32.9 % |
| Jun20 P1 06.2 (first line) | 1 | Gradient, y=mx+c: x of point 1=0, y of point 1=6, x of point 2=5, y of point 2=15 | 35 | Gradient m (rate) 1.80 |
| Jun20 P1 06.2 (second line) | 1 | Gradient, y=mx+c: x of point 1=5, y of point 1=15, x of point 2=100, y of point 2=42 | 38 | Gradient m (rate) 0.284 |
| Jun20 P1 09.1 | 2 | Quadrats, Density: Total=32, Quadrats=3, Density wanted=per mm, Side=250 µm | 40 | Density 171 per mm2 |
| Jun20 P1 09.2 | 2 | Which Test?: The data=2 measured, The link=a straight | 23 | Statistical test Correlation coefficient (r) |
| Jun20 P1 09.3 | 2 | Rate: Amount in=(units), or the change=-24.5, Time=90 years, Rate per=10 years | 44 | Rate -2.72 per 10 years |
| Jun20 P2 01.3 | 2 | Circle: Area: Diameter=3e3 µm, Area of the whole=1.094e3 | 31 | % of the whole 0.65 % |
| Jun20 P2 03.2 | 2 | Calorimeter: Energy: Volume=100, Temperature rise=15.7, Mass burned=2 | 34 | Energy in 1 g 3.28 kJ g-1 |
| Jun20 P2 03.5 | 2 | Population Growth: Number at the start=2000, Time for=90, Time=24 | 36 | Number at the end 1.31x108, Number of divisions 16 |
| Jun20 P2 06.4 | 2 | Hardy-Weinberg: aa, recessive=9.0 | 20 | Aa, carriers: 2pq 42 % |
| Jun20 P2 07.1 | 1 | How Many Times: The greater=4.92-0.5, The other=3.7-0.5 | 39 | Times greater (ratio) 1.38 : 1 |
| Jun20 P3 04.3 | 2 | % of a % of a %: Starting=1292337, First=4.73, then divide=7.18, The answer=a number | 40 | Answer 8514 |
| Jun20 P3 05.1 | 2 | % of a % of a %: Starting=525048, First=30.4, then this % of it=5, then divide=12, The answer=a number | 38 | Answer 665 |
| Jun20 P3 06.2 | 2 | How Many Times: The greater=10.8, The other=6.4 | 31 | Times greater (ratio) 1.69 : 1 |
| Jun22 P1 01.4 | 2 | Index of Diversity: Formula=d=1, table 2 / 4 / 5 / 7 / 15 / 36 / 51 | 32 | Index of diversity 0.707 |
| Jun22 P1 03.4 | 2 | Circle: Area: Diameter=4.0-2.2 nm, pi=3.14, Area=? nm2 | 33 | Area 2.5 nm2 |
| Jun22 P1 06.2 | 2 | Percentage Change: Original=0.75, New=0.80 | 30 | Percentage change 6.7 % |
| Jun22 P1 08.2 (a) | 1 | Surface Area: Volume: Shape=Areas, Surface area=7.4e3, Volume=2.3e4 | 30 | Surface area:volume 0.32 : 1 |
| Jun22 P1 08.2 (b) | 1 | Surface Area: Volume: Shape=Areas, Surface area=1.1e4, Surface area:=0.13 | 30 | Volume 85000 µm3 |
| Jun22 P2 02.2 | 1 | % of a % of a %: First=45, then this % of it=48, The answer=a meas | 28 | Answer 21.6 % |
| Jun22 P2 02.3 | 2 | Compare % of Totals: Total of A=3.45, % of it=55, Total of B=3.35, % of that=54, Totals=millions | 39 | Difference 88500, More in A |
| Jun22 P2 04.5 | 1 | Rate: Amount in=cm, or the change=6.2e-4, Time=48 h, Rate per=h, Also=g, Mass or=40 | 36 | Rate for each 3.2x10-7 cm3 g-1 h-1 |
| Jun22 P2 05.4 | 1 | Mark and Recapture: Marked, first=30, Caught=25, Population=250 | 34 | Marked in the second 3 |
| Jun22 P2 06.3 | 2 | Blood Group Cross: Parent 1=I(A)I(O), Parent 2=I(A)I(B), Rhesus=yes, Parent 1, Rh=Rr, Parent 2, Rh=rr, The child=a son | 32 | Group A positive, son 1/8=0.125 |
| Jun22 P2 06.4 | 1 | Three Alleles, ABO: Allele I(A)=0.15, Allele I(O)=0.65 | 29 | Allele I(B), q 0.20, Group O 42 % |
| Jun22 P2 06.5 | 2 | Which Test?: The data=numbers, Compared=expected, Categories=4 | 24 | Statistical test Chi-squared, Degrees of freedom 3 |
| Jun22 P2 08.1 | 2 | Dose for Body Mass: Dose=35, Body mass in=g, Body mass=230.45, Accuracy=Standard form | 41 | Mass of drug 8.07x10-3 g |
| Jun22 P3 01.3 (first step) | 1 | Percentage Change: Original=141, Percentage=3.546 | 32 | New value 146 |
| Jun22 P3 02.2 | 1 | % Uncertainty: Uncertainty=1, Number=1, Value=79 | 35 | Percentage uncertainty 1.27 % |
| Jun22 P3 02.4 | 2 | Speed (Impulse): Distance=1.75, Time=136 ms | 25 | Speed 12.9 m s-1 |
| Jun22 P3 03.4 | 1 | How Many Times: The greater=5, The other=39 | 27 | Times greater (ratio) 0.128 : 1 |
| Jun22 P3 05.1 | 3 | Total=RatexAreaxTime: Rate=8.8, Mass or=12000, Time=95 min | 36 | Total 6.0x108 µmol |
| Jun22 P3 05.2 | 2 | What P Means: P is=more, this=0.5 | 33 | Result not significant, Null hypothesis accept |

"Keys" counts every key from HOME.

## The blind check (June 2021, 2023, 2024), and after it

First score, blind: 66 of 102. Then every lost mark was worked on, and the same 54 parts were played again: **102 of 102. This second score is not blind.** The
forms were changed, and eight were added, for exactly these questions, and I marked it myself. It shows that the faults are gone, not what a new paper would
give; only papers nobody has opened can show that.

Marks that lean on the student: P2 June 2023 4.3 (the colours are called A and a, white is "hidden"), P3 June 2023 5.1 (the form gives the index 6.00, the years
are read from the graph), P2 June 2024 7.3 (the number of cuts is read from the figure), and the words of the P value questions.

| Paper, question | Marks | Blind | Form and what is typed now | Got |
|---|---|---|---|---|
| Jun21 P1 2.5 | 2 | 1 | How Many Times: The greater one=12.48/0.096, The other one=0.72/0.024 |  |
| Jun21 P1 5.3 | 1 | 0 | How Many Times: The greater one=40, The other one=10, First: a %=9, Second: a %=1 |  |
| Jun21 P1 6.1 | 2 | 1 | Rate: Amount in=µm, Amount at start=19, Amount at end=4, Time=700 s, Rate per=min, Accuracy=3 d.p. |  |
| Jun21 P1 7.3 | 2 | 1 | Dose for Body Mass: Dose=2, Body mass in=g, Body mass=23, Conc. of solution=500, Accuracy=Standard form |  |
| Jun21 P1 9.2 | 2 | 2 | Population Growth: Number at the start=4e6, Time=8, Number at the end=3e9 |  |
| Jun21 P2 4.4 | 3 | 0 | Generations, x Number: Number in the first=50, Each one produces=400, Fraction that breed=1/2, Which generation=5, Accuracy=Standard form |  |
| Jun21 P2 6.4 | 2 | 1 | Compare % of Totals: Total of A=180, % of it=0.74 (0 to 1), Total of B=180, % of that=0.58 (0 to 1), Accuracy=Whole number |  |
| Jun21 P2 7.1 | 2 | 2 | Scale Bar: Scale bar, measured=15, Scale bar, its label=10 nm, Size of image=60; then How Many Times: The greater one=25, The other one=0.04 |  |
| Jun21 P2 9.3 | 3 | 3 | What P Means: P is=less, this value=0.001; then What P Means: P is=more, this value=0.06 |  |
| Jun21 P2 10.2 | 2 | 1 | Compare % of Totals: Total of A=94080, % of it=41.4, Total of B=94080, % of that=26.4; then Rate: Amount in=km, or the change=14112, Time=26 years, Rate per=week |  |
| Jun21 P3 1.1 | 2 | 2 | Hardy-Weinberg: Number in population=34, Number with aa=2 |  |
| Jun21 P3 1.2 | 1 | 1 | Allele Frequencies: Number with AA=16, Number with Aa=16, Number with aa=2, Accuracy=2 d.p. |  |
| Jun21 P3 1.4 | 2 | 2 | Percentage Change: New value=306, Change=-8 |  |
| Jun21 P3 4.4 | 2 | 1 | Growth Rate Constant: Number at the start=119, Number at the end=387, Time counted=days, Growth rate=0.097 |  |
| Jun21 P3 6.3 | 1 | 1 | How Many Times: The greater one=38, The other one=88 |  |
| Jun23 P1 3.4 | 1 | 0 | % of a % of a %: Starting=229e6, First %=94, Of the start=the rest, then this % of it=61 |  |
| Jun23 P1 5.2 | 2 | 2 | Surface Area: Volume: Shape=Cylinder, Lengths in=mm, Diameter=6, pi=3.14, Volume=50 |  |
| Jun23 P1 5.4 | 1 | 1 | Mean and SD: table 15 / 20 / 18 / 16 / 14 |  |
| Jun23 P1 5.5 | 2 | 2 | Do SD Bars Overlap?: The question=1 SD, bars, Mean of A=16.6, SD, 2 SD or SE of A=2.4, Mean of B=13.4, SD, 2 SD or SE of B=2.2 |  |
| Jun23 P1 6.4 | 2 | 2 | Magnification: Size of image=47, Actual=2.3 |  |
| Jun23 P1 8.4 | 2 | 1 | Mass in a Solution: Concentration=2000 µg dm-3, less the one=70 µg dm-3, Volume=0.01, Mass in it=? µg |  |
| Jun23 P2 2.3 | 2 | 2 | Total=RatexAreaxTime: Amount in=g, Rate for=m, and per=h, Rate=3e-9, Mass=82, Time=8 days |  |
| Jun23 P2 3.1 | 2 | 2 | Compare % of Totals: Total of A=2.1e3, % of it=0.05, Total of B=1e13, % of that=1.3e-10 |  |
| Jun23 P2 4.3 | 3 | 0 | Sex-Linked Cross: Mother=X(A)X(A), Father=X(a)Y, The condition=codominant, Second gene=F-, Mother, gene F=Ff, Father, gene F=ff |  |
| Jun23 P2 4.4 | 2 | 2 | Hardy-Weinberg: Dominant=36 |  |
| Jun23 P2 8.2 | 2 | 2 | What P Means: P is=equal, this value=0.007; then What P Means: P is=equal, this value=0.022 |  |
| Jun23 P2 9.3 | 2 | 0 | PCR: Copies of DNA: Number of cycles=50, Base pairs in each=12, Accuracy=Standard form |  |
| Jun23 P2 10.2 | 1 | 0 | How Long ATP Lasts: Amount there is=5e-3, Rate it is used at=3.7 |  |
| Jun23 P3 2.2 | 2 | 1 | Rate: Amount in=mm, or the change=38, Time=25 min, Rate per=s, Accuracy=Std form, 2 s.f. |  |
| Jun23 P3 3.2 | 2 | 2 | Counting Cells: Cells or=254, Volume counted=0.25, Dilution=1e5, Whole=9 |  |
| Jun23 P3 3.3 | 1 | 0 | Population Growth: Number at the start=1, Number at the end=9.144e8 |  |
| Jun23 P3 4.3 | 2 | 0 | In Proportion: Control's reading=0.7, Reading that is known=2.7, Its amount=68, The other reading=1.7 |  |
| Jun23 P3 5.1 | 1 | 0 | Index of Diversity: The question=N and, All organisms=624, Sn(n-1)=64792 |  |
| Jun24 P1 3.4 | 2 | 2 | Magnification: Size of image=3, Magnification=40 |  |
| Jun24 P1 3.5 | 2 | 1 | % Uncertainty: Uncertainty=1, Value=4 |  |
| Jun24 P1 4.3 | 1 | 1 | % of a % of a %: Starting=8100, First %=5, then divide by=250 |  |
| Jun24 P1 4.5 | 1 | 1 | Percentage Change: Original=800, New=160 |  |
| Jun24 P1 5.2 | 1 | 1 | Mitotic Index: Cells in mitosis=10, Total cells=100 |  |
| Jun24 P1 5.3 | 2 | 2 | What P Means: P is=less, this value=0.05, It is=correlation |  |
| Jun24 P1 7.1 | 1 | 1 | Mean and SD: table 15+50/60 / 18 / 14.5, Accuracy=1 d.p. |  |
| Jun24 P1 8.3 | 3 | 0 | Ejection Fraction: Volume when full=100, Ejection=0.45, Compared: full=120, Compared: EF=0.58 |  |
| Jun24 P1 9.1 | 1 | 0 | % of a % of a %: Starting=800, First %=97+0.5, Of the start=the rest |  |
| Jun24 P2 2.1 | 2 | 0 | Total of Many: Each has a=length, Number of them=34, Length of one=2, Each changes=-20, Accuracy=Standard form |  |
| Jun24 P2 4.3 | 2 | 2 | Hardy-Weinberg: Dominant=19 |  |
| Jun24 P2 4.4 | 3 | 0 | Genetic Cross: Parent 1, gene A=Aa, Parent 2, gene A=Aa, Second gene=yes, Parent 1, gene B=BB, Parent 2, gene B=bb, Offspring=not AA |  |
| Jun24 P2 5.3 | 2 | 0 | Total of Many: Number of them=550, Number from each=20000, Mass of one=0.77, % that count=79, Total mass=? kg |  |
| Jun24 P2 6.2 | 3 | 3 | What P Means: P is=equal, this value=0.004, It is=association |  |
| Jun24 P2 7.3 | 1 | 0 | Restriction Fragments: The DNA=circular, Times it is cut=4 |  |
| Jun24 P2 8.2 | 2 | 2 | Percentage Change: Original=0.6, New=4 |  |
| Jun24 P2 8.3 | 1 | 1 | Dilution, Stock: Conc. of stock=0.1, Conc. wanted=0.001, Total=100 |  |
| Jun24 P2 9.3 | 2 | 2 | Compare % of Totals: Total of A=190, % of it=42.1, Total of B=190, % of that=4.7 |  |
| Jun24 P3 2.4 | 3 | 3 | Potometer, Bubble: Diameter=2.5, Distance=25, pi=3.14, Time=5, Rate per=s, Also=g, Mass=3.78 |  |
| Jun24 P3 3.2 | 3 | 3 | Surface Area: Volume: Shape=Areas, Surface area=2.1378143, Volume=90.9/1010 |  |
| Jun24 P3 5.2 | 3 | 3 | % of a % of a %: Starting=49053, First %=80, then this % of it=15, then divide by=1700, The answer=a number |  |

What was wrong with no warning, and what happens now:

- A per-day growth constant was read as per hour: one choice names the unit of the constant and the time. Weeks are in every time and rate.
- 0.74 or 2/34 on a % row: a fraction is refused with "Choose (0 to 1)", a value under 1 gets "A proportion?" by the answer, and every % row has the unit (0 to 1).
- 1 SD or 2 SD, body mass in kg or g, and the choices of Which Test? are asked for; nothing is taken as chosen. Counts that start at 1 are said by the answer.
- Mean and SD has one column, so value, EXE, value, EXE is right. The frequencies are a choice.
- Chi-squared Ratio says when it scaled the second column. A water potential over 0 is refused, and a net production under 0 is pointed out.
- Genetic Cross can leave out AA or aa. % of a % can go on with the rest. How Many Times takes percentages of different amounts, and asks if both are in the same unit.
- Divisions and cycles worked out from numbers also give the whole number that is enough.
- 5x10^3x2 became 5x10^32, in every science form: the box of the x10 key dropped the x.

## The specification's calculations

AQA 7402, version 1.6 (July 2026), from aqa.org.uk; GCSE 8461 v1.0 where the calculation is the same.

| Section | Calculation | Form |
|---|---|---|
| 3.1.4.2, MS 0.5, 2.5 | pH from [H+], and back | pH of a Solution |
| 3.1.4.2, MS 3.5, 3.6 | rate, initial rate from a tangent, uncertainty of a rate | Rate, Rate=1/Time, Gradient, % Uncertainty |
| 3.1.4, 3.5.1, RP 7 | Rf | Rf Value |
| 3.1.5.1, MS 0.3 | base frequencies from incomplete information | DNA: % of Bases |
| 3.4.1, 3.4.2 | bases, codons, amino acids, length of DNA | DNA to Amino Acids |
| 3.2.1.3, MS 1.8 | magnification, scale bar, graticule | Magnification, Scale Bar, Eyepiece Graticule |
| 3.2.2, RP 2 | mitotic index, time in a stage | Mitotic Index |
| 3.2.3, RP 3, MS 3.2, 3.4 | dilutions, dilution series, calibration, water potential from the intercept | Dilution, Stock; Serial Dilution; Gradient; Osmosis: Mass Change; Water Potential |
| 3.3.1, MS 4.1 | surface area to volume; areas and volumes of cubes, prisms, cylinders, spheres | Surface Area: Volume, Circle: Area |
| 3.3.2 | pulmonary ventilation | Pulmonary Ventilation |
| 3.3.4.1, 3.6.1.3 | cardiac output, heart rate from a trace | Cardiac Output |
| 3.3.4.2 | transpiration, potometer | Potometer, Bubble; Rate |
| 3.4.3 | 2^n and (2^n)^2 combinations | Meiosis: Combinations |
| 3.4.4, 3.7.4, MS 0.5, 2.5 | bacteria: growth, log scales, cells from a count | Population Growth, Growth Rate Constant, Log Scale, Counting Cells |
| 3.4.6, MS 1.5, 2.3 | index of diversity (both formulae) | Index of Diversity |
| 3.4.7, MS 1.2, 1.6, 1.10 | mean, median, mode, range, SD, error bars | Mean and SD, Do SD Bars Overlap? |
| 3.5.2, 3.5.3, MS 0.1, 0.3, 2.4 | GPP and NPP, N=I-(F+R), efficiency, calorimetry | Production, Consumers, Transfer Efficiency, % of a % of a %, Calorimeter, Total=RatexAreaxTime |
| 3.6.2.1 | maximum frequency from the refractory period, speed | Refractory Period, Speed (Impulse) |
| 3.7.1, MS 1.4 | ratios and probabilities of crosses | Genetic Cross, Sex-Linked Cross, Blood Group Cross, Probability: Multiply |
| 3.7.2, MS 2.4 | Hardy-Weinberg | Hardy-Weinberg, Allele Frequencies, Three Alleles, ABO |
| 3.7.4, MS 1.5 | mark-release-recapture, quadrats, density | Mark and Recapture; Quadrats, Density |
| MS 1.9 | choosing and doing chi-squared, t-test, correlation | Which Test?, Chi²: Ratio, Chi²: Table, t-Test (2), Correlation, r, Spearman's Rank, Critical Values, What P Means |
| MS 0.1 to 0.4, 1.1, 1.11, 2.2 to 2.4, 3.3 to 3.5 | units, standard form, ratios, percentages, percentage error, y=mx+c | Convert a Unit, Accuracy row, Percentage, Percentage Change, Compare % of Totals, How Many Times, Share in a Ratio, Gradient, % Uncertainty |
| GCSE 8461 4.4.1.2 | light and distance | Light, Inverse Square |

Respiratory quotient, Q10 and the haemocytometer are **not named in the 7402 text**. They were in the task and questions give them with a formula, so they have
forms (Counting Cells is the haemocytometer's). Dose for Body Mass comes from a paper, not from the specification.

## Tests of significance

Probabilities and critical values are Statistics' own functions (`st_gof`, `st_twoway`, `st_t1`, `st_t2`, `st_linreg`, `st_quantile`), mean and SD are
`statmath.h`'s. New is only Spearman's rank, which CG100+ did not have: the ranks (ties share the mean rank) and a table of exact two-tailed critical values
for 5 to 15 pairs, counted by program from every order of the ranks. More pairs are refused in words. The unpaired t-test keeps the variances apart in t and uses n1+n2-2
degrees of freedom, as biology's tables do; Statistics' Welch test has other degrees of freedom, so its P differs a little.

The end is always: the statistic against the critical value; "There is less than 0.05 probability that the difference is due to chance" (or more than); reject or accept
the null hypothesis.

## What still loses marks

- Reading a graph, a photograph or a figure; drawing a graph or a tangent (its rise and run can be typed into Rate or Gradient).
- Answers in words about the question's own organisms.
- Linked genes and crossing over, and epistasis between two genes that are not sex-linked: not worked out, and Genetic Cross says so in its notes. (A second gene
  that hides a sex-linked one is in Sex-Linked Cross.) A pedigree has to be read by the student.
- Surface Area: Volume does not find a height or a diameter from the ratio alone (cube and sphere it does).
- Spearman beyond 15 pairs; tables of chi-squared beyond 6 by 4; more than 15 rows of data in a form (Statistics has no such limit).
- Parts of the three papers with no form: table totals that are only in a figure (2022 P1 4.4), tablets for a dose (2020 P3 4.1), evaporation per area with two
  sizes (2022 P3 5.4: two forms, not counted), Rf that has to be measured (2019 P2 7.5).

## Search words wanted

None: every form is found by its name and by the words tried by hand (water potential, stomata, carrier, bacteria, NPP ...), below the maths matches.

## Shared files changed

- `sci.h`, `sci.c`: tables up to 15 rows (were 9); `SF_CNT` (a number of things: whole, up to 7 figures); `.sync` (a choice names the form's units, "per hour");
  an Accuracy option **Standard form**; a count that was typed can start a chain of equations (before, exact values alone did nothing); a whole result from counts
  only has no ".0"; a fraction that is raised to a power has brackets; `whole3` of a subject (a whole number typed has 3 figures at least; Biology only);
  an Accuracy option **Whole number**. Chemistry's 512 checks pass unchanged.
- After the blind check, `sci.c`: a sign typed after the power of the x10 key leaves its box (a point or a second x10 is refused in words); Accuracy has **3 d.p.** and
  **Std form, 2 s.f.**; `SF_ASK` on a choice; a % under 1 is questioned where the row also has (0 to 1); "Not used" sees exact values too in a subject with `whole3`.
  `sci.h`: `.more` of a table (its last column shows only when a choice asks for it), `sci_sf()`. `calc.c` is not touched: Calculate still drops the key as Casio's does.
- `sci_chem.c`: the parts of Rf and % Uncertainty are no longer `static`, so Biology uses the same ones.
- `sciplay.py`: the power key, more Greek letters, an option's exact name goes first. `scitest.py`: a subject with `WORDS` has them searched for; a subject with `OPTIONS = True` must try every option of
  every choice; a form with choices only needs no refusal.
- `catalog.c`, `database.c`, `homesearch.c`: not touched.

## Tests

- `scitest`: 1568 of 1568 (Chemistry's and Biology's): each form with a mark scheme's or a hand-worked value, the same in other units, a zero, a missing
  and an impossible value, every option of every choice, and the search. Beside that, once and not kept as a test, each answer was typed back in to find each value given:
  this showed four unknowns that were refused and are now found.
- Database's menu has a row more: 11 of our own pictures recorded again (`v110polish_ref/database*`, `v1db_ref/own/my_*`); only the scrollbar differs (columns 381 to
  383). None is Casio's. `tools/langlist.txt` has the new texts; on a calculator in another language Biology is in English until they are translated.
- Looked at in Light (every form's setup) and OLED (six forms' results and working). Speed was not measured, and nothing ran on a real calculator.
- `CGOS.g3a`: 2,458,544 bytes on `sci-chem`, 2,514,760 with the first Biology, 2,643,412 now, on letters, statistics and mechanics too (the limit is 3,145,728).
- After the blind check: 54 of the 57 new cases fail on the build before it (the other 3 are there for their refusals, which are new). Run then: scitest, v1dbtest, v110polishtest, v110audituitest, v200langtest, searchtest, homesearchtest, v110searchtest, eqtest, titletest and v103themetest:
  none worse than main. After them only the empty and half-typed power box in `sci.c` changed, and scitest was run again. Not the full run.
- All suites, before the blind check: `NO SUITE WORSE THAN MAIN` (165 suites, on `sci-chem` 51685d7d). 31 of them are short of the baseline on this PC with main too: they need files or counters it does not have.

## Third round

With Chemistry's: REPORT-sci-chem.md, "Third round".
