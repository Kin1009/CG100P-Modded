# A-level Physics (AQA 7408)

Branch `sci-phys`, on top of `sci-bio` (and so of `sci-chem`). Database has a new row, **Physics**, when + is on: 17 topics, 124 forms, the five options included.
HOME's search finds each of them by the words questions use, always below the maths matches. With + off nothing of it is there.

It works as Chemistry does: type what the question gives, leave empty what you want. Units and prefixes are chosen on the row, each
conversion is a line of the working, constants are the data booklet's and are shown in the working. Angles are in degrees (or in the unit
on the row) whatever the calculator's angle setting is.

![topics](../shots/sci-phys/menu.png) ![setup](../shots/sci-phys/projectile-setup.png) ![result](../shots/sci-phys/projectile-result.png)
![total reflection](../shots/sci-phys/total-reflection.png) ![working](../shots/sci-phys/shm-working.png) ![OLED](../shots/sci-phys/binding-oled.png)

## Round 5: the hunt over all three sciences (branch sci-fix3)

About 6,650 cases by a fresh reader. What was wrong, and is mended with a case each in `scitest`:

| Fault | Now |
|---|---|
| Power Lines: "Power delivered" was what is sent | What arrives: sent, less the loss in the line, times the efficiencies. 500 kW delivered with 520 kW sent works |
| Newton's Second Law, downwards: the pull was taken as holding back, said only in Notes | It asks: the way it moves, or against it |
| Moving in a Field: the potential rose along the field | It falls; the line above the answer says which way is - |
| Water Potential: -1.1+0.4 and -0.7 MPa "not equal" | Equal within 10^-12 of their size. SD bars that touch, and a difference equal to its uncertainty, too |
| Young Modulus: 1.4 wires | "The values don't agree" for wires, cells, springs, turns left empty that come out not whole; other counts say so above the answer |
| Log-Log with x=0 gave a gradient of 0 | Refused |

**The figures of an answer** (one rule, `fair_sf` and `least_sf` in `sci.c`): those of the value with the fewest; noughts at the end of a whole
number count (500: three; four digits or more: at least three); a sum goes by its last place. It never has one figure, unless one says it all (26-20=6),
and never says 100 % for 99.96 %. Biology counts a whole number as three figures at least, as before. AQA's own words for physics are the same: the
datum with the fewest, and one figure is not normally enough.

In the 337 past questions in the tests the rule changes two, both to the mark scheme's value:

| Question | The data | Before | Now | Mark scheme |
|---|---|---|---|---|
| Physics Jun 20 P1 5.4, series total | 46, 46, 33.3 | 130 ohm | 125 ohm | 125 |
| the current | 12 V | 0.096 A | 0.096 A | 0.096 |
| Physics Jun 20 P1 5.2 | 96, 12 | 0.38 A | 0.38 A | 0.38, at least 2 figures |
| Physics Jun 22 P1 24, a sum | 1100, 1300, 2.3 | 4100 N | 4100 N | 4100 |
| Physics Jun 22 P2 1.1, 125-20 | 1.2, 450, 2100 | 27 s | 27 s | 27 |
| Physics Jun 22 P2 2.3 | 6.7x10^-21 | 324 K | 324 K | 324 |
| Physics Jun 22 P2 5.4 | 72, 98, 94, 25 | 3200 A | 3200 A | 3200 |
| Physics Jun 20 P3BC 2.2, a sum | 7.2, 95, 11.5, 45 | 8.9 rad/s | 8.9 rad/s | 8.9, at least 2 figures |
| Chemistry Jun 19 P1 1.4, a difference | 337, 298 | 334 kJ/mol | 334 kJ/mol | 334 |
| Chemistry Jun 20 P1 1.1, a sum | 828, 164, 548, 1060 | -365 | -365 | -365 |
| Chemistry Jun 20 P1 10.1, zeros | 890, 394 | -180, 111 | -180, 111 | -180, 111 |
| Chemistry Jun 20 P2 9.2, two figures | 0.30, 0.25, 0.020 | 0.13 | 0.13 | 0.13 |
| Chemistry Jun 22 P1 8.4, a difference | 1.23, 0.83 | 0.40 V | 0.40 V | 0.4(0) |
| Chemistry Jun 22 P3 1.7, a difference | 26, 298, 108 | -6.2 | -6.2 | -6.184, -6.18 or -6.2 |
| Chemistry Jun 19 P3 5.6, one figure | 0.005, 0.680 | 1.5 % | 1.5 % | 1.47, or 1.5 |
| Chemistry Jun 20 P3 5.4, one figure | 0.1, 12.2 | 1.6 % | 1.6 % | 1.64, or 1.6 |
| Biology Jun 20 P2 1.3, the radius | 3000 | 2 mm | 1.5 mm | (a step) |
| the % of the whole | 3000, 1094 | 0.65 % | 0.65 % | 0.6, later figures ignored |
| Biology Jun 22 P1 3.4, 4.0-2.2 | two figures | 2.5 | 2.5 | 2.5 |
| Biology Jun 22 P1 6.2, a difference | 0.75, 0.80 | 6.7 % | 6.7 % | 6.67 to 7 |
| Biology Jun 19 P1 8.1, one figure, a difference | 1, 0.04, 20 | 0.80, 19.20 | 0.80, 19.20 | 0.8, 19.2 |
| Biology Jun 20 P2 3.2, one figure | 100, 15.7, 2 | 3.28 | 3.28 | 3.28 or 3.3 |
| Biology Jun 24 P1 9.1, zeros | 800, 97.5 | 20.0 | 20.0 | 20 |

**Growth Rate Constant**: AQA's one question of this kind (Biology Jun 21 P3 4) gives the formula with natural logs, as the form has it. The form
names it above the answer, with what a formula with log10 and 0.301 would give.

Also: Change, %, Ratio finds the first value; Gravity says whether a typed g agrees with the mass and radius; Hardy-Weinberg takes three counted genotypes.
Spearman's table still ends at 15 pairs, and says so.

**The sweep.** In every case of the tests each typed number was changed (2,332 of them): the answer changed, or the value rightly doesn't count (the
one in excess, order 0, a move of 0). Way of the motion is now on the row for constant and angular acceleration ("other way: -", "slowing down: -").
A count that comes out not whole is refused when all else was typed, or said above the answer (turns, nucleons); Millikan's drop names the nearest
whole number of e. The 25 forms with fewer than 5 cases, and "x mol of B, D or E" in Kc and Kp, have 5 or more each, worked out with scipy or by hand.

## Round 4: June 2017

A third independent check, on June 2017, gave **112 of 166** (148 with plain own steps). June 2018 gave **121 of 191**. Both are blind: played
before the faults they found were mended. The papers have not been scored again since, so there is no newer number.

| Fault | Now |
|---|---|
| Specific Charge refused a negative ion, and 3 for a 3- ion gave the wrong sign without a word | The charge takes its sign (-3); typed as 3, "Taken as a positive ion. For a negative one type -3" stands above the answer. Uniform Field, Deflected by Plates, Charge in a Field, de Broglie and Millikan take a negative charge too, and say that its size is used |
| Moments said "in equilibrium" when only the moments balance | "They balance", and that the forces must too. With the forces up and down filled in, it compares them. Resultant of Forces says the same the other way round |
| Resistor for an LED left out the cell's resistance | A row for the resistance there already; empty, the result says above the answer that none was taken |
| 370 days for 365.5 | The value before rounding is shown in fewer figures, or on a second row, when it did not fit (all three sciences); Relativity also gives by how much the clocks, or the lengths, differ |
| Op-Amp took every supply as a double one | It asks: +V and -V, or +V and 0 V; the comparator and "It saturates at" follow it |
| SHM at displacement 0 refused: -6.94x10^-18 | What is left of terms that cancel is 0 (`sci_z` in `sci.c`), for every form's equations and for Projectile Motion, Energy Conservation, Op-Amp |
| Potential Divider's Working "I=R1" | A value counts as a copy only when it is the same kind of quantity |
| Ultrasound Reflection could not go back from a percentage | Both impedances, the larger and the smaller |
| Taken without a word: refractive index 58, a photon of 1.46 J, a planet of radius 1190 m | "Check the unit: Its radius=1190 m. Is it in km?" The units that would make a typed value usual are named, wherever a row has a usual range; about 50 rows of Physics have a new one, and volumes, solute potential and magnification in Chemistry and Biology |

Also new: peak power (AC), change of temperature (Gas Before and After), the next dark speed (Speed of Light), y^2=kx (Test a Relationship), the number of
different photons from so many levels, a coil's diameter (Induced EMF), cm s^-1 and microwatts.

Still not done: a third cell in a row of mixed cells, water heated by its own fall, a spring three times as stiff, the sign of a recoil, and graphs
to draw or read. A range can't catch every wrong unit: a value that is also possible in the unit chosen gets no question.

CGOS.g3a: 3,365,412 bytes, 3,361,328 before this round (+4,084). Fixed memory: 577,872 bytes, 578,112 before.

## Round 3: June 2018

A second independent check, on June 2018 (all five options, 90 parts), gave 121 of 191 (129 with plain own steps). The parts below were then
played again: 140 of 191 (148). **That is not blind.** Of the 90 parts, the 19 whose form changed were played; the others use forms whose
calculation did not change. P1 01.1 is not counted as won: the form now sends the student to the tangent, which has to be drawn.

| Part | Typed | Shown now |
|---|---|---|
| P1 01.1 | Constant Acceleration 17.5, 9.75, 2.0 s, 1.8e4 kg | "Average acceleration", "Average force", right at every moment only if the speed changes steadily; for a curve, a tangent |
| P1 02.2 | de Broglie 1.5e7, 4.9e-11 m, h cleared | 6.7x10^-34 J s |
| P1 03.4 | Young Modulus, peg 7.02 mm, 75 degrees | extension 4.6 mm (the graph still has to be read) |
| P1 04.1 | Resistivity 0.25 kohm, 4.2e-7, 50 turns, coil 8.0 mm | area 2.1x10^-9 m2 |
| P1 25 | Current 0.64 A, 1.0 min, charge of each 2 | 1.2x10^20 |
| P2 02.2 | Zero Field Point 46, 120 mm, 66 mm from 2 | 69 |
| P2 31 | E=mc2, one event of many, 0.23 u, 900 MW, 25 % | 1.0x10^20 each second |
| 3BC 01.2 | Moment of Inertia 2, 5.0, 4.1, the rest 71 | 240 kg m2 (239.1) |
| 3BC 01.4 | Rotational Energy 240, 1.3, I changes to 76.5 | 4.1 rad s-1 |
| 3BE 02.4 | Op-Amp gain 40, gain x bandwidth 1.0 MHz | 25 kHz |
| 3BE 03.5 | AM 20 kHz, band 1.06 MHz | 26 stations, once |

Also said or asked now: 0.04 typed as a % ("A proportion?"); a sine wave (AC); background counts without their time; a wire over 4 mm thick. A digit
typed on a row of choices picks only an option that is that number (order 2, "Two"); on any other choice it is refused, for all three subjects.

**Search.** The forms were found all along, but listed under every maths row that had any one of the words: DE BROGLIE had 46
rows above its form, INVERSE SQUARE 24, CRITICAL ANGLE 13, WORK FUNCTION 7. Now a form with every word goes above the maths rows that miss one (`home_sci` in `catalog.c`); maths rows that have every
word stay above it, and the maths rows' order is the same as before for all 641 terms tried. Among forms, words side by side come first, then the form
that has them earlier in its key words; before, it was the order of the menus. The other misses were words no form had (ramp, violin, rocket).
641 of the specification's terms that have a form: 531 were in the first three science rows, all 641 are now. They were also used to choose the key words,
so this is no blind measure. 629 are in the first eight rows of the whole list. `TERMS` in `sci_phys_cases.py` keeps them tested.

CGOS.g3a: 2,936,148 bytes, 2,931,592 before this round (+4,556).

## The check on June 2021, 2023 and 2024

- **First score, blind: 235 of 450 marks** over 205 parts, 90 in full, 65 with nothing. A fresh checker played the build before this round.
- **Second score, NOT blind: 413 of 450**, 177 in full, 4 with nothing. I wrote the changes with those questions and mark schemes open, and I marked it myself, so it
  shows that the faults found are mended. It is no forecast for a new paper; only a new blind check gives one.
- The 115 parts that had lost marks were typed again or, where no form fits, left at nothing. For the 90 in full, the first check's keys were replayed; where a row had moved, the values were typed again by name. All 90 hold.
- **50 of the new marks (in 23 parts) rest on a graph or drawing reading that I took from the mark scheme, worked back from its answer, or filled in with an example value**, not one read from the
  figure: 21p2 04.3, 21p3a 01.5, 21p3a 02.3, 21p3a 03.7, 23p2 04.4, 23p2 05.3, 23p3a 01.4, 23p3a 01.5, 23p3a 01.6, 23p3a 02.1, 23p3a 02.6, 23p3a 03.4, 23p3bb 04.2, 24p1 05.1, 24p1 06.2, 24p2 06.2, 24p2 07.2, 24p3a 03.4, 24p3bc 02.1, 24p3bc 03.1, 21p3bc 04.1, 21p3be 04.2, 24p3be 03.2. Without them it is 363.
- A part counts when its number stands on a form's screen, in some parts after two or three forms with an answer typed on.

| Paper | Marks | First, blind | Second, not blind |
|---|---|---|---|
| 21p1 | 41 | 23 | 39 |
| 21p2 | 39 | 23 | 37 |
| 23p1 | 42 | 20 | 41 |
| 23p2 | 45 | 25 | 45 |
| 24p1 | 33 | 20 | 32 |
| 24p2 | 45 | 24 | 42 |
| 21p3a | 24 | 12 | 23 |
| 23p3a | 28 | 8 | 22 |
| 24p3a | 19 | 11 | 14 |
| 21p3ba | 12 | 6 | 12 |
| 24p3ba | 17 | 13 | 16 |
| 23p3bb | 9 | 1 | 9 |
| 24p3bb | 12 | 11 | 12 |
| 21p3bc | 22 | 9 | 19 |
| 24p3bc | 10 | 4 | 9 |
| 21p3bd | 14 | 4 | 12 |
| 23p3bd | 15 | 13 | 13 |
| 21p3be | 14 | 4 | 9 |
| 24p3be | 9 | 4 | 7 |

Parts still short: 21p1 04.4 (4 of 5), 21p1 27 (0 of 1), 21p2 04.3 (3 of 4), 21p2 31 (0 of 1), 23p1 06.4 (2 of 3), 24p1 05.1 (3 of 4), 24p2 07.2 (3 of 5), 24p2 13 (0 of 1), 21p3a 01.5 (1 of 2), 23p3a 01.6 (2 of 3), 23p3a 02.3 (2 of 4), 23p3a 03.3 (2 of 3), 23p3a 03.5 (0 of 2), 24p3a 01.5 (1 of 2), 24p3a 01.7 (1 of 2), 24p3a 02.8 (1 of 2), 24p3a 03.4 (1 of 3), 24p3ba 02.2 (3 of 4), 21p3bc 03.1 (4 of 6), 21p3bc 04.1 (4 of 5), 24p3bc 03.1 (4 of 5), 21p3bd 02.3 (2 of 4), 23p3bd 01.3 (1 of 3), 21p3be 01.3 (1 of 2), 21p3be 01.4 (2 of 3), 21p3be 03.3 (2 of 3), 21p3be 03.4 (1 of 3), 24p3be 04.3 (1 of 3).

### What was wrong without a word, and is now asked or said

| Was | Now |
|---|---|
| Potential Divider had no internal resistance | A row for it; left empty, the result says so. R2 can change, with the change of output |
| Young Modulus and springs: one wire or spring | Wires that share the load; "One wire takes the whole load" when empty |
| Projectile: "time" | Rows for the landing, the top and any point; how it is launched must be chosen |
| Newton's Second Law, Binding Energy | Which way it moves, and nucleus or atom, must be chosen |
| Uniform Field averaged a curved graph | Says it takes one field all the way, and to use the steepest straight part |
| Moving in a Field took only the two ends | Says so; has uniform fields (only the distance along them counts) and the speeds at both ends |
| Sound level 110 for 106 | A level has at least 3 figures |
| A friction torque sped the wheel up | Rows for driving and friction (or braking), typed without a sign |
| One constant acceleration for a three-part graph | Says so; Area Under a Graph finds the height |
| Q factor from the width at half height | Says where to read the width (0.71 of the peak) and works that height out. It does not convert a half-height width: a real curve need not have the ideal shape |
| Percentages typed as 0.33 | Asked about; "(0 to 1)" is a unit |
| Engine Power: one cylinder | Cylinders, and turns in a cycle, must be filled in |
| Order, harmonic, air, turns, 90°, g, no friction, no losses, one battery, H=65, an alpha, a level landing | Said by the answer whenever they were taken |
| Wrong units and prefixes | "Check the unit" outside the usual range, on the rows where it is likely |

12 new forms: Area Under a Graph; Change, %, Ratio; Proportional, Powers; Test a Relationship; Exponential, Log-Log; Beam on Two Supports; Two Wires, One Bar; Thermistor: B, R, T;
Count Rate, Dead Time; Parallax; Falling and Spinning; Pulses: Rate, Duty. Fizeau's Wheel is now Speed of Light, with Maxwell's equation.
106 of the first 109 new cases fail on the build before this round; the other three guard what was already right.

## The earlier score, on papers used while writing

126 parts of real papers (June 2019, 2020 and 2022; papers 1, 2, 3A and all five options), played key by key from HOME. Every number agrees
with the mark scheme.

- **98 parts, 188 marks:** the form gives the whole answer.
- **28 parts, 86 marks:** the form gives the number, but the student still has to write a conclusion, draw, use a second form or do
  a last step. Not all of these 86 marks are won by the form; how many was not counted.

**How far to trust that:** the forms were written and corrected with these same papers and mark schemes open, and I marked it myself. It is not a
blind score. Only parts that fit a form were picked, so it says nothing about the share of a whole paper. The suite checks the numbers; that the
working earns the method marks is my reading. The papers were found
online as jun20, but that series was sat in November 2020.

### The form gives the whole answer

(Keys and rows as they were in the first round. Projectile Motion, Newton's Second Law and Binding Energy now need one choice more.)

| Paper, question | Marks | Form and what is typed | Keys | Got |
|---|---|---|---|---|
| Jun19 3A 2.3 | 2 | Combine Uncertainties: table - - 2.9 4 / - - 6.4 -1 / - - 1.8 -1 | 38 | Percentage uncertainty 19.8 % |
| Jun19 3BA 2.5 | 3 | Magnitude, Distance: Apparent=0.34, Absolute=2.65 | 34 | Distance 3.45 pc |
| Jun19 3BB 2.1 | 2 | Inverse Square Law: Intensity (or count) 1=3.4e-8, Distance 1=11, Distance 2=7.0 | 39 | Intensity (or count) 2 8.4x10^-8 |
| Jun19 3BB 2.2 | 2 | Sound Level in dB: Intensity level=65, Its level=42 | 33 | Intensity / other one 200, Difference of levels 23 dB |
| Jun19 3BC 1.1 | 2 | Rotational Energy: Kinetic=10.3, Angular speed=2.9 rev s-1 | 39 | Moment of inertia 0.062 kg m2 |
| Jun19 3BC 1.3 | 3 | Angular Acceleration: Angular speed at start=2.9 rev s-1, Angular speed at end=0, Time=89 ms | 37 | Angular acceleration -200 rad s-2, Angle turned 0.81 rad |
| Jun19 3BD 1.2 | 3 | Millikan's Oil Drop: Speed falling=1.0e-4, Viscosity=1.8e-5, Density=880 | 44 | Radius of the drop 9.7x10^-7 m |
| Jun19 3BD 4.3 | 3 | Relativity: Speed=0.95, Particle=electron, Kinetic= J | 43 | Kinetic energy 1.8x10^-13 J |
| Jun19 P1 10 | 1 | Photoelectric Effect: Frequency=2.0e15, Work=4.6e-19 J | 34 | Maximum KE 8.7x10^-19 J |
| Jun19 P1 11 | 1 | Photons: Frequency=1.5e15 | 21 | Photon momentum 3.3x10^-27 kg m s-1 |
| Jun19 P1 24 | 1 | Potential Divider: Supply=20, Output voltage=2.0, Output across=4.0 kohm, Other= kohm | 38 | Other resistor R1 36 kohm |
| Jun19 P1 3.3 | 2 | Diffraction Grating: Lines=500, Wavelength=650 | 26 | Angle from the middle 19.0 ° |
| Jun19 P1 4.3 | 2 | Projectile Motion: Launch speed=18, Height=7.5 | 25 | Range (horizontal) 22 m, Time till it lands 1.2 s |
| Jun19 P1 5.1 | 2 | Kinetic Energy: Mass=1500, Speed=110 km h-1, Angle=20 | 36 | Kinetic energy 7.00x10^5 J, Momentum along it 43000 kg m s-1 |
| Jun19 P2 15 | 1 | Moving in a Field: The field=electric, V, Work=1.5 mJ, Charge moved=30 uC | 39 | Change of potential 50 V |
| Jun19 P2 2.3 | 3 | Speed of Molecules: Temperature=310, Molar=0.040 | 32 | rms speed 440 m s-1 |
| Jun19 P2 20 | 1 | Capacitor: Q, V, E: Capacitance=1.0, Constant=10 uA, charges=20 | 34 | Energy stored 0.020 J |
| Jun19 P2 21 | 1 | Capacitor Discharge: Resistance=25, Capacitance=1.0, Charge at start=15 uC | 39 | Current at start 0.60 A |
| Jun19 P2 24 | 1 | Force on a Wire: Length=0.50, Force=1.0, Flux=1.5 | 43 | Current 1.3 A |
| Jun19 P2 29 | 1 | AC: rms, Oscilloscope: Peak, in=1, Volts per=10, One cycle=2, Time base=5 | 42 | rms voltage 7.1 V, Frequency 100 Hz |
| Jun19 P2 4.1 | 3 | Point Charges: Charge 1=52, Distance=0.020 | 33 | Potential of charge 1 23000 V |
| Jun19 P2 4.4 | 3 | Point Charges: Charge 1=52, Charge 2=52, Distance=0.080 | 35 | Force 0.0038 N |
| Jun19 P2 5.1 | 2 | Flux and Linkage: Flux density=2.5e-2, Area=5.0e-4, Flux linkage=1.5e-3 | 49 | Number of turns 120 |
| Jun19 P2 5.2 | 1 | Flux and Linkage: Flux density=2.5e-2, Area=5.0e-4, Number=120, Angle=30 | 46 | Flux linkage 0.0013 Wb turns |
| Jun19 P2 6.4 | 3 | Energy of a Reaction: table R 1 235.044 / R 1 1.0087 / P 1 141.930 / P 1 89.908 / P 4 1.0087 | 76 | Energy released 168 MeV |
| Jun19 P2 9 | 1 | Circular Motion: Time for=24 h | 28 | Angular speed 7.3x10^-5 rad s-1 |
| Jun20 3A 1.4 | 3 | Mean of Readings: Use=All but, table 0.217 / 0.247 / 0.225 / 0.223 / 0.218 / 0.224 | 49 | Mean 0.221, Percentage uncertainty 1.8 % |
| Jun20 3BA 2.4 | 3 | Magnitude, Distance: Apparent=2.2, Distance=228 ly | 34 | Absolute magnitude M -2.03 |
| Jun20 3BA 2.5 | 2 | Black Hole: Mass=15 | 34 | Event horizon radius 44000 m |
| Jun20 3BA 4.1 | 2 | Two Stars Compared: Radius of star 1=1.4e10, Temperature of star 1=53000, Radius of star 2=7.0e8, Temperature of star 2=5700 | 51 | Power 1 / power 2 3.0x10^6 |
| Jun20 3BC 2.2 | 3 | Joined Flywheels: Moment of inertia 1=7.2, Angular speed 1=95, Moment of inertia 2=11.5, Angular speed 2=-45 | 44 | Speed when joined 8.9 rad s-1 |
| Jun20 3BD 4.1 | 2 | Relativity: Speed=0.95, Proper length=2500 | 40 | Length (contracted) 780 m |
| Jun20 3BE 2.1 | 1 | LC Filter, Q Factor: Inductance=3.3, Resonant=1053 | 37 | Capacitance C 6.9 pF |
| Jun20 3BE 3.2 | 1 | Digital Sampling: Bits=16 | 33 | Levels 65536 |
| Jun20 3BE 3.3 | 2 | Digital Sampling: Sampling=44.1, Bits=16, Channels=2, Time=3.5 min | 49 | Size of the data 37 MB |
| Jun20 P1 10 | 1 | Nuclide After Decays: Nucleons=232, Protons=90, Alphas=1, Beta minus=2 | 23 | Nucleons A 228, Protons Z 90 |
| Jun20 P1 19 | 1 | Diffraction Grating: Lines=450, Order=2, Between=44 | 29 | Wavelength 420 nm |
| Jun20 P1 21 | 1 | Constant Acceleration: Initial=0, Time=0.20, Acceleration=9.81 | 33 | Displacement s 0.20 m |
| Jun20 P1 25 | 1 | Pendulum and Spring: It is=a mass, Mass=0.90, Stiffness=80 | 29 | Frequency 1.5 Hz |
| Jun20 P1 3.3 | 3 | Two Sources: Path: Between=0.30, Straight=2.25, Along=0.95, Wavelengths=1, Frequency=2960 | 39 | Path difference 0.12 m, Wave speed 340 m s-1 |
| Jun20 P1 4.3 | 4 | Constant Acceleration: Initial=31, Final=0, Mass=1200, Resultant=-6800 | 35 | Displacement s 85 m, Acceleration a -5.67 m s-2 |
| Jun20 P1 4.5 | 4 | Banked, Vertical: Radius=200, Angle=5.0 | 27 | Speed 13 m s-1 |
| Jun20 P1 5.1 | 1 | Current, V, R, Power: Voltage=12, Power=1.5 | 24 | Resistance 96 ohm |
| Jun20 P1 5.2 | 2 | Resistors Together: They are=parallel, Voltage=12, table 96 / 96 / 96 | 33 | Total resistance 32 ohm, Total current 0.38 A |
| Jun20 P1 5.3 | 3 | Resistivity: Diameter=0.19, Length=2.8, Resistivity=4.9e-7 | 37 | Resistance 48 ohm |
| Jun20 P2 1.5 | 3 | Heating, Melting: Mass=0.25, or change=82, Power=35, Time=3.6 min | 43 | Specific heat capacity 370 J kg-1 K-1 |
| Jun20 P2 17 | 1 | Moving in a Field: The field=electric, V, Potential at start=0, Potential at end=500, Charge moved=2.0e-4 C | 37 | Work done on it 0.10 J |
| Jun20 P2 19 | 1 | Capacitor: Q, V, E: Constant=10 uA, charges=100 ms, Voltage=5.0 kV, Capacitance= F | 50 | Capacitance 2.0x10^-10 F |
| Jun20 P2 2.2 | 2 | Two Orbits Compared: Period of 1=1.41, Orbit radius of 1=1.29e8, Period of 2=4.14 | 38 | Orbit radius of 2 2.65x10^8 m |
| Jun20 P2 2.3 | 3 | Orbits, Satellites: Radius=1.29e8, Period=1.41 days | 37 | Its mass 8.56x10^25 kg |
| Jun20 P2 22 | 1 | Capacitor: Q, V, E: Capacitance=10, Energy=4.5 mJ | 29 | Voltage 30 V |
| Jun20 P2 3.2 | 2 | Velocity Selector: Speed=1.5e5, Magnetic=0.12 | 39 | Electric field 18000 V m-1 |
| Jun20 P2 3.4 | 2 | Charge in a Field: Particle=Another, Mass=1.0e-26, Charge=1 e, Speed=1.5e5, Flux=0.12 | 47 | Radius of its circle 0.078 m, Diameter of it 0.16 m |
| Jun20 P2 30 | 1 | Binding Energy: Protons=3, Nucleons=7, Mass=7.01436 | 38 | Mass defect 0.04216 u, Binding energy 39.272 MeV |
| Jun20 P2 31 | 1 | E=mc2: Mass that=6.0e-6, in time=1 h, Power= MW | 47 | Power 150 MW |
| Jun20 P2 5.4 | 3 | Closest Approach: Protons in nucleus=79, Closest=5.5e-14, Its mass=6.8e-27 kg | 52 | Its speed, far away 1.4x10^7 m s-1 |
| Jun20 P2 5.5 | 2 | Nuclear Radius: Nucleons A=197, Its radius=6.98, Nucleons, another=107 | 38 | Radius of that one 5.70 fm |
| Jun20 P2 6.2 | 2 | Half-Life and Decay: Amount left=0.993, Decay=1.54e-10 year-1, Time=2.00e9 years | 61 | Amount at start 1.35 |
| Jun20 P2 7 | 1 | Gas Before and After: Pressure before=1.0, Volume before=4.0, Temperature before=300, Pressure after=7.0, Volume after=1.0 | 41 | Temperature after 530 K |
| Jun22 3A 3.2 | 2 | Mean of Readings: table 34.5 / 34.2 / 32.9 / 33.4 / 34.0 | 36 | Mean 33.8, Percentage uncertainty 2.4 % |
| Jun22 3A 3.3 | 4 | Combine Uncertainties: Number=0.785398, table 33.8 0.8 - 2 / 71 2 - - | 42 | Percentage uncertainty 7.55 % |
| Jun22 3BA 1.3 | 2 | Telescope: Magnification=750, Between=17.4 | 33 | Eyepiece focal length 0.0232 m |
| Jun22 3BA 2.3 | 3 | Binary Star's Orbit: Wavelength in=486.136, Longest=486.498, Shortest=485.672, Period=2.5 | 60 | Speed in the orbit 255 km s-1, Radius of the orbit 8.8x10^9 m |
| Jun22 3BA 3.2 | 2 | Magnitude, Distance: Apparent=12.8, Distance=760 Mpc | 37 | Absolute magnitude M -26.60 |
| Jun22 3BA 3.4 | 3 | Black Hole: Mass=7.1e11 | 38 | Average density in it 3.7x10^-5 kg m-3 |
| Jun22 3BB 1.2 | 3 | Lens Equation: Power=4.0, Lens to object=0.75 | 33 | Lens to image 0.38 m, Magnification 0.50 |
| Jun22 3BB 3.3 | 2 | Sound Level in dB: Intensity level=30 | 29 | Intensity 1.0x10^-9 W m-2 |
| Jun22 3BC 3.2 | 2 | Adiabatic, Isothermal: Pressure before=1.0e5 Pa, Pressure after=67e5 Pa | 45 | Compression V1/V2 20 |
| Jun22 3BD 2.2 | 3 | Millikan's Oil Drop: Speed falling=3.8e-5, Viscosity=1.8e-5, Density=910 | 44 | Mass of the drop 7.7x10^-16 kg |
| Jun22 P1 1.4 | 3 | Photons: Wavelength=580, Photon energy= eV | 20 | Photon energy 2.14 eV |
| Jun22 P1 10 | 1 | Specific Charge: Protons=6, Nucleons=13 | 17 | Specific charge 4.42x10^7 C kg-1 |
| Jun22 P1 17 | 1 | de Broglie Wavelength: Particle=Proton, Speed=8.00e5 | 27 | de Broglie wavelength 4.95x10^-13 m |
| Jun22 P1 18 | 1 | Wave Speed and Phase: Wave speed=330, Frequency=660, Points=0.25, Period= ms | 31 | Phase difference 180 °, Period 1.52 ms |
| Jun22 P1 20 | 1 | Double Slit: Wavelength=520 nm, Slits=1.5, Width=3.5 cm, How many=10, Slit= m | 46 | Slit separation 2.2x10^-4 m |
| Jun22 P1 21 | 3 | Diffraction Grating: Find=how, Slit spacing=2.5e-6, Wavelength=580 | 30 | Highest order 4, Maxima in all 9 |
| Jun22 P1 22 | 1 | Components: Size=150, Angle=60 | 21 | Along direction 1 75 |
| Jun22 P1 23 | 1 | Constant Acceleration: Initial=0, Time=1.2, Acceleration=9.81 | 32 | Displacement s 7.1 m |
| Jun22 P1 24 | 1 | Newton's Second Law: Friction=1100, Mass=1300, Acceleration=2.3 | 34 | Pull, thrust or lift 4100 N |
| Jun22 P1 26 | 1 | Impulse and Force: Speeds=from, Mass=0.058, Dropped=1.8, Bounces=1.1 | 36 | Change of momentum 0.61 N s |
| Jun22 P1 29 | 1 | Current, V, R, Power: Current=1.5 mA, Time=120 | 27 | Number of electrons 1.1x10^18 |
| Jun22 P1 3.4 | 2 | Moments: table R 41 0.95 12 | 26 | Moment 8.1 N m |
| Jun22 P1 30 | 1 | Resistors Together: They are=parallel, table 20 / 10 | 25 | Total resistance 6.7 ohm |
| Jun22 P1 31 | 1 | SHM: Amplitude=12 mm, Period=1.4, Maximum speed= mm s-1 | 33 | Maximum speed 54 mm s-1 |
| Jun22 P1 4.1 | 1 | Current, V, R, Power: Voltage=6.2, Power=4.5 | 25 | Resistance 8.5 ohm |
| Jun22 P1 4.2 | 3 | EMF, Internal R: Terminal=6.2, Current=1.24, Internal=2.5 | 40 | Emf 9.3 V |
| Jun22 P1 4.3 | 3 | Resistivity: Diameter=0.19, Length=5.0, Resistance=9.0 | 32 | Resistivity 5.1x10^-8 ohm m |
| Jun22 P1 5.3 | 2 | Circular Motion: Radius=0.25, Angular=1.8, Mass=0.12 | 34 | Centripetal force 0.097 N, Time for one circle 3.5 s |
| Jun22 P1 5.5 | 2 | Pendulum and Spring: Period=2.50 | 26 | Length of pendulum 1.55 m |
| Jun22 P2 1.1 | 2 | Heating, Melting: Mass=1.2, Specific=450, Temperature at start=20, Temperature at end=125, Power=2100 | 42 | Time 27 s |
| Jun22 P2 10 | 1 | Circular Motion: Time for=27 days | 29 | Angular speed 2.7x10^-6 rad s-1 |
| Jun22 P2 17 | 1 | Capacitor: Q, V, E: Capacitance=0.40, Voltage=4.0, charges=1.25e-4 | 39 | Constant current 0.013 A |
| Jun22 P2 2.3 | 3 | Speed of Molecules: Pressure=220 kPa, Volume=0.35, Mean=6.7e-21 | 52 | Moles 29 mol, Temperature 324 K |
| Jun22 P2 22 | 1 | Force on a Wire: Length=0.25, Current=3.0, Mass=3.0e-3 | 44 | Flux density 0.039 T |
| Jun22 P2 27 | 1 | Half-Life and Decay: Amount at start=100, Half-life=4 days, Time=12 days | 47 | Amount left 13 |
| Jun22 P2 28 | 1 | Half-Life and Decay: Half-life=10 ms | 29 | Decay constant 69 s-1 |
| Jun22 P2 4.3 | 1 | Gravity: Force, g, V: Its mass=2.0e20, Field=0.40 | 34 | Distance from centre 1.8x10^5 m |
| Jun22 P2 5.4 | 3 | Power Lines: Power delivered=72 MW, Efficiency 1=98, Efficiency 2=94, Efficiency 3=98, Voltage=25 | 47 | Current in the line 3200 A |
| Jun22 P2 6.2 | 3 | Binding Energy: Protons=26, Nucleons=56, Mass=9.288e-26 kg | 43 | Binding energy 494.9 MeV |

### The number is right, the student finishes it

| Paper, question | Marks | Form and what is typed | Keys | Got |
|---|---|---|---|---|
| Jun19 3BB 1.3 | 5 | Glasses for an Eye: Its far point=0.55, Object=20.5 | 35 | Power of the lens -1.8 D |
| Jun19 3BC 4.2 | 3 | Heat Engine, COP: It is=a heat pump, Hot=160 °C, Cold=20 °C | 48 | Greatest COP 3.09 |
| Jun19 3BD 3.2 | 2 | de Broglie Wavelength: Accelerated=3500, de Broglie= nm | 30 | de Broglie wavelength 0.0208 nm |
| Jun19 3BE 1.4 | 3 | Resistor for an LED: Supply=9, LED=2.1, Series=684, Current= mA | 37 | Current 10 mA |
| Jun19 P1 2.3 | 2 | Refraction, Critical: Find=Critical, n of where=1.52 | 24 | Critical angle 41.1 ° |
| Jun19 P1 5.4 | 3 | Constant Acceleration: Initial=10.6, Final=0, Displacement=1.5 | 31 | Acceleration a -37 m s-2 |
| Jun20 3BA 1.2 | 3 | Telescope Resolution: Wavelength=450, Telescope's=0.21, Distance=1.25e7 | 40 | Smallest angle 2.1x10^-6 rad, Smallest size seen 27 m |
| Jun20 3BA 1.3 | 2 | Telescope Resolution: Telescope's=2.4, Another's=0.21 | 36 | Collects, to that one 130 |
| Jun20 3BB 3.1 | 4 | X-ray Absorption: Attenuation=0.15 cm-1, Thickness=11 cm | 45 | Percentage through 19 %, Half-value thickness 0.046 m |
| Jun20 3BB 4.3 | 4 | Ultrasound Reflection: Impedance Z1=1.70e6, Impedance Z2=429 | 41 | Percentage reflected 99.9 %, Percentage transmitted 0.101 % |
| Jun20 3BC 2.3 | 3 | Joined Flywheels: Moment of inertia 1=7.2, Angular speed 1=95, Speed when=8.9, Torque=600 | 47 | Angular impulse on 1 620 kg m2 s-1, Time slipping 1.0 s |
| Jun20 3BC 4.2 | 3 | Adiabatic, Isothermal: The change=isothermal, Pressure before=1.01e5 Pa, Volume before=3.80e-4, Pressure after=1.83e5 Pa | 55 | Volume after 2.10x10^-4 m3 |
| Jun20 3BC 5.2 | 4 | Heat Engine, COP: Hot=175 °C, Cold=30 °C, Work=2.9 MJ or MW, QC=6.4 MJ or MW | 64 | Greatest efficiency 32.4 %, Efficiency 31 % |
| Jun20 3BD 3.3 | 3 | de Broglie Wavelength: Kinetic=1.5 eV, de Broglie= nm | 30 | de Broglie wavelength 1.0 nm |
| Jun20 P1 22 | 1 | Momentum, Collisions: After=move, Mass 1=0.0050, Velocity 1 before=200, Mass 2=0.0950, Velocity 2 before=0 | 41 | Velocity after 10 m s-1 |
| Jun20 P1 22 | 1 | Energy Conservation: Speed at start=10, Speed at end=0 | 29 | Height it goes down -5.1 m |
| Jun20 P1 5.4 | 4 | Resistors Together: Voltage=12, table 46 / 46 / 100/3 | 35 | Total current 0.096 A |
| Jun22 3BA 3.3 | 3 | Brightness of Stars: Dimmer=-22.8, Brighter=-26.6 | 37 | Times brighter 33.0 |
| Jun22 3BB 2.2 | 5 | X-ray Absorption: Intensity going=0.013, Attenuation=58.3, Thickness=0.04 | 50 | Intensity coming out 0.0013 |
| Jun22 3BC 4.1 | 4 | Heat Engine, COP: It is=a refrigerator, QH=65, Work=28, Hot=308, Cold=278 | 50 | QC, cold side 37 J or W, COP 1.3, Greatest COP 9.27 |
| Jun22 3BD 2.4 | 3 | Millikan's Oil Drop: Speed falling=3.8e-5, Viscosity=1.8e-5, Density=910, Voltage=715, Plates=11.6, Speed rising=1.1e-4 | 62 | Charge on it 4.8x10^-19 C |
| Jun22 3BD 3.2 | 2 | Fizeau's Wheel: Wheel=8500, Teeth=720, Turns=620 rev min-1 | 45 | Speed of light 2.53x10^8 m s-1 |
| Jun22 3BD 4.2 | 3 | Relativity: Factor=2.0 | 32 | Speed 0.87 c |
| Jun22 3BE 1.3 | 2 | Op-Amp: Feedback=20, Input Rin=1, Input voltage=0.50, Supply=6.0 | 43 | It saturates at -6.0 V |
| Jun22 3BE 1.4 | 3 | Op-Amp: Amplifier=summing, Feedback=27, Input Rin=18, Input V1=1.0, Resistor R2=36, Input V2=1.0 | 46 | Output voltage -2.3 V |
| Jun22 3BE 3.5 | 2 | AM and FM Bandwidth: Modulation=FM, Highest=15, Frequency=75 | 37 | Bandwidth 180 kHz |
| Jun22 P1 3.1 | 3 | Density: Shape=cylinder, Diameter=4.8 cm, Length=0.23, Weight=35 | 31 | Density 8600 kg m-3 |
| Jun22 P2 1.2 | 3 | Heating, Melting: It=does both, Specific heat=4200, Temperature at start=20, Temperature at end=100, Specific latent=2.3e6, Power=2100, Mass each= g min-1 | 52 | Mass each second 48 g min-1 |
| Jun22 P2 4.6 | 4 | Components: Find=The resultant, Along=1.8e13, At 90=6.4e12 | 31 | Size (force, velocity) 1.9x10^13 |
| Jun22 P2 4.6 | 4 | Gravity: Force, g, V: Its mass=3.0e30, Distance=1.5e11, Mass there=2.0e20 | 44 | Force on it 1.8x10^18 N |

"Keys" counts every key from HOME, the menus included. A unit with no number picks the answer's unit only.

## Every calculation in the specification, and its form

Section numbers are those of 7408. GCSE 8463 has the same calculations for: density, pressure, Hooke's law, work and power, kinetic energy, F=ma,
v^2-u^2=2as, momentum, V=IR, power, charge, series resistors, heating and melting, wave speed, half-life, transformers.

| Section | Calculation | Form |
|---|---|---|
| 3.1.1, 3.1.2 | Prefixes; absolute and percentage uncertainty, combining them, repeats, gradients | Units on every row; % Uncertainty, Mean of Readings, Combine Uncertainties, Gradient of a Graph |
| 3.2.1.1, 3.2.1.2 | Specific charge; nuclides after decays | Specific Charge, Nuclide After Decays |
| 3.2.1.3 | Annihilation and pair production | Annihilation, Pairs |
| 3.2.2.1 | Photoelectric effect, stopping potential | Photoelectric Effect, Photons |
| 3.2.2.2, 3.2.2.3 | eV, energy levels | Energy Levels, Photons |
| 3.2.2.4 | de Broglie wavelength | de Broglie Wavelength |
| 3.3.1.1, 3.3.1.3 | c=f x wavelength, phase; strings and harmonics | Wave Speed and Phase, Stationary Waves |
| 3.3.2.1, 3.3.2.2 | Two sources, double slit, grating | Two Sources: Path, Double Slit, Diffraction Grating |
| 3.3.2.3 | Refractive index, Snell, critical angle | Refraction, Critical; Speed in a Material |
| 3.4.1.1, 3.4.1.2 | Components, resultants, moments | Components, Resultant of Forces, Moments |
| 3.4.1.3, 3.4.1.4 | Uniform acceleration, projectiles | Constant Acceleration, Projectile Motion |
| 3.4.1.5, 3.4.1.6 | F=ma, momentum, collisions, impulse | Newton's Second Law; Momentum, Collisions; Impulse and Force |
| 3.4.1.7, 3.4.1.8 | Work, power, efficiency, energy | Work and Efficiency, Kinetic Energy, Energy Conservation |
| 3.4.2.1, 3.4.2.2 | Density, springs, strain energy, Young modulus | Density, Springs: Hooke's Law, Young Modulus (Pressure is GCSE and gases) |
| 3.5.1.1 to 3.5.1.4 | Charge, V=IR, power, resistivity, series and parallel | Current, V, R, Power; Resistivity; Resistors Together; Resistor for an LED |
| 3.5.1.5, 3.5.1.6 | Potential divider; emf and internal resistance | Potential Divider; EMF, Internal R; EMF: Two Readings |
| 3.6.1.1 | Circular motion | Circular Motion; Banked, Vertical |
| 3.6.1.2, 3.6.1.3 | SHM, pendulum, mass on a spring | SHM, Pendulum and Spring |
| 3.6.2.1 | Q=mc x change, Q=ml, continuous flow, mixing | Heating, Melting; Mixing Hot and Cold |
| 3.6.2.2, 3.6.2.3 | Gas laws, pV=nRT, rms speed, mean KE | Ideal Gas, Gas Before and After, Speed of Molecules |
| 3.7.2.1 to 3.7.2.3 | Gravity: force, field, potential, work | Gravity: Force, g, V; Moving in a Field; Zero Field Point |
| 3.7.2.4 | Orbits, energy of a satellite, T^2 and r^3 | Orbits, Satellites; Two Orbits Compared |
| 3.7.3.1 to 3.7.3.3 | Coulomb, field, potential, parallel plates | Point Charges, Uniform Field, Deflected by Plates, Moving in a Field |
| 3.7.4.1 to 3.7.4.4 | Capacitance, plates, energy, charge and discharge | Capacitor: Q, V, E; Plate Capacitor; Capacitor Discharge |
| 3.7.5.1, 3.7.5.2 | F=BIl, F=BQv, circles, selector | Force on a Wire, Charge in a Field, Velocity Selector |
| 3.7.5.3, 3.7.5.4 | Flux, linkage, induced emf, rotating coil | Flux and Linkage, Induced EMF, Rotating Coil |
| 3.7.5.5, 3.7.5.6 | rms and peak, oscilloscope, transformers, transmission | AC: rms, Oscilloscope; Transformer; Power Lines |
| 3.8.1.1 to 3.8.1.3 | Closest approach, inverse square, decay, half-life | Closest Approach, Inverse Square Law, Half-Life and Decay, Activity |
| 3.8.1.5 to 3.8.1.7 | Nuclear radius and density, mass defect, fission and fusion | Nuclear Radius, Binding Energy, Energy of a Reaction, E=mc2 |
| 3.9.1 | Telescopes: magnification, resolution, collecting power | Telescope, Telescope Resolution |
| 3.9.2 | Magnitudes, Wien, Stefan, black holes | Magnitude, Distance; Brightness of Stars; Star: Wien and Stefan; Two Stars Compared; Black Hole |
| 3.9.3 | Doppler, Hubble, binaries | Doppler, Red Shift; Hubble's Law; Binary Star's Orbit |
| 3.10.1, 3.10.2 | Lenses, eye defects, sound level | Lens Equation, Glasses for an Eye, Sound Level in dB |
| 3.10.4 to 3.10.6 | Ultrasound, X-rays, effective half-life | Ultrasound Reflection, Ultrasound Scan, X-ray Tube, X-ray Absorption, Effective Half-Life |
| 3.11.1 | Rotation: inertia, energy, acceleration, momentum | Moment of Inertia, Rotational Energy, Angular Acceleration, Angular Impulse, Joined Flywheels |
| 3.11.2 | First law, non-flow processes, engines, heat pumps | First Law; Adiabatic, Isothermal; Engine Power; Heat Engine, COP |
| 3.12.1, 3.12.2 | e/m, Millikan, Fizeau's wheel, Maxwell | Electron's e/m, Millikan's Oil Drop, Speed of Light |
| 3.12.3 | Time dilation, length contraction, energy | Relativity |
| 3.13 | Op-amps, LC filters, sampling, AM and FM | Op-Amp; LC Filter, Q Factor; Digital Sampling; AM and FM Bandwidth |

## It says so when it can't

Total internal reflection; no order that fits; two times or two launch angles (both are given); a displacement that can be + or -; an op-amp that would pass its
supply; Doppler at speeds near light's; a displacement over the amplitude; a refractive index under 1; two ways to a value that disagree. It refuses
two impedances from a percentage reflected, because two pairs fit, and a flux density from a change alone when the direction isn't known.

Each filled field was also taken in turn as the unknown, with an answer put back in (about 2,000 plays). That found two sign faults, both put right. What
still differs is rounding of the answer put back, or a default the row states (order 1, one turn, 100 %). About 670 of the plays found nothing, usually for want of one more value;
those I went through only by eye.

## How it is made

- `src/sci_phys.c`: the forms. `tests/sci_phys_cases.py`: 411 cases, each option of each choice at least once. `scitest.py`: 3121 checks for the three subjects.
- Constants: c 3.00x10^8, h 6.63x10^-34, e 1.60x10^-19, G 6.67x10^-11, permittivity 8.85x10^-12, g 9.81 and the masses in the booklet. Answers that use a
  3-figure one never show more than 3 figures.
- The Formula Solver (`x_formula.c`) was looked at for SUVAT and projectiles. It has no units, figures or chains, so only its screens are followed. Chemistry's
  engine does the solving; there is no second one.
- Shared files changed: `sci.c` (pi, sine, cosine, tangent and their inverses; a cap of 3 figures; |x| in the working; nothing is solved
  from inside |x|; two helpers), `sci.h` (how-to lines, the helpers, `SF_3`, pi for the add-in), `sciplay.py` (Greek letters), `scitest.py` (rounding between units), `baseline.txt` (one line), `langlist.txt` (written again). `database.c` and `homesearch.c` are as they were.
- This round, small: `sci.c` (`.say` on a row left empty at its usual value; `SF_LOG`), `sci.h` (both described), `catalog.c` (HOME's search looks at up to 400 forms, not 256: with these 12 there are 253, so a few more would have been left out without a word).
- `v110audituitest`: Database's last row is now three presses of PGDOWN down, not two.
- 11 of our own pictures recorded again (`v110polish_ref/database*`, `v1db_ref/own/my_*`): only the scrollbar differs (columns 381 to 383).

CGOS.g3a: 2,778,296 bytes now, 2,746,844 before this round (+31,452; the limit is 3 MiB, 3,145,728). Before Biology was taken in again it was:
CGOS.g3a: 2,735,964 bytes on `sci-bio` edd0bb32 (the limit is 3 MiB, 3,145,728). Physics is about 97,600 of it: measured on the earlier `sci-bio` 00ef0aa0, 2,514,760 without
it and 2,612,348 with it. The rest came from main and the other two subjects. **Speed was not measured**, and nothing was tried on a real calculator.

## What still loses marks

1. Reading a graph or a diagram: the student reads it, then types it.
2. "Explain", "deduce", "discuss" and drawings: only the number comes from the form.
3. Questions that join two topics need two forms, with the first answer typed again.
4. An elastic collision with both final speeds unknown: one of them has to be given.
5. A half-life typed with one figure can round 12.5 % to 13 %. A small difference between two long numbers can show more figures than it deserves.
6. The magnification of a virtual image has to be typed as negative. Closed pipes have no form.

7. Circuits read from a diagram, adding two readings, antilogs of a graph's readings, and products such as "8.5 billion x 10 nA" are left to the calculator itself.

## Suites

Round 3: 39 suites (every one that uses the catalogue or a science form), none worse than main on this PC; scitest 4102 of 4102. Before that:

Run on this round: scitest 3121 of 3121, v110audituitest 59 of 59, v1dbtest 269 of 269, v110polishtest 1334 of 1334, homesearchtest 48 of 48, v200langtest 27 of 27
(it is short of its baseline on this PC, as on main). **The full run has not been done**: it is for the coordinator, before the merge.
