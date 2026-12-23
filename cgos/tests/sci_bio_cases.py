"""Biology's cases for scitest.py (sci_chem_cases.py says how they are written). paper= is a part of a real AQA A-level Biology
paper (7402, June 2019 to 2024) and what its mark scheme accepts; the other values are worked by hand, the sum beside them.
OPTIONS: scitest checks that every option of every choice is tried."""
SUBJECT = 'Biology'
OPTIONS = True
CASES = [
 # --- Biological Molecules
 ('Dilution, Stock', 'Conc. of stock=1; Conc. wanted=0.04; Total=20', {'Volume of stock': '0.80 cm3', 'Volume of water': '19.2 cm3', 'Dilution factor': '25'},
  dict(paper='Jun19 P1 08.1', marks=2, unit='Conc. of stock=1000 mmol dm-3; Conc. wanted=40 mmol dm-3; Total=20', zero='Total', miss='Total=20', bad='Conc. of stock=1; Conc. wanted=2; Total=20')),
 ('Dilution, Stock', 'Concentrations=g dm; Conc. of stock=1000 ppm; Conc. wanted=10 ppm; Total=40', {'Volume of stock': '0.40 cm3', 'Volume of water': '39.6 cm3'}, dict(paper='Jun19 P2 03.5', marks=1)),
 ('Dilution, Stock', 'Conc. of stock=2.0; Volume of stock=5.0; Total=50', {'Conc. wanted': '0.20 mol dm-3', 'Volume of water': '45 cm3'}, {}),       # 2*5/50
 ('Serial Dilution', 'Conc. at=1.0; Dilution each=10; Number of=3; Volume in=10', {'Conc. after them all': '0.0010 mol dm-3', 'Volume moved on': '1 cm3', 'Water in each tube': '9 cm3'},
  dict(work=['After 2: 0.01 mol'], zero='Conc. at', miss='Conc. at=1.0', bad='Conc. at=1.0; Dilution each=0.5; Number of=3')),
 *[('Serial Dilution', 'Concentrations=%s; Conc. at=8.0; Dilution each=2; Conc. after=0.50' % o, {'Number of dilutions': '4'}, dict(work=['After 4: 0.5' + u])) for o, u in     # 8, 4, 2, 1, .5
   (('mol', ' mol dm-3'), ('g dm', ' g dm-3'), ('%', ' %'), ('cells', ' per cm3'), ('units', ''))],
 ('Rate', 'Amount in=cm; or the change=6.2e-4; Time=48 h; Rate per=h; Also=g; Mass or=40', {'Rate for each': '3.2x10-7 cm3 g-1 h-1'}, dict(paper='Jun22 P2 04.5', marks=1)),
 ('Rate', 'Amount in=(units); or the change=-24.5; Time=90 years; Rate per=10 years', {'Rate': '-2.72 per 10 years'}, dict(paper='Jun20 P1 09.3', marks=2)),
 ('Rate', 'Amount at start=2.0; Amount at end=8.0; Time=3.0', {'or the change': '6.0 cm3', 'Rate': '2.0 cm3 min-1'},
  dict(unit='Amount at start=2.0; Amount at end=8.0; Time=180 s', zero='Time', miss='Amount at start=2.0; Time=3.0', bad='Amount at start=2.0; Amount at end=8.0; Time=-3')),
 *[('Rate', 'or the change=12; Time=2.0 h; Rate per=%s' % o, {'Rate': v}, {}) for o, v in     # 12 in 7200 s; 6 an hour
   (('min', '0.10 cm3 min-1'), ('s', '0.0017 cm3 s-1'), ('h', '6.0 cm3 h-1'), ('day', '140 cm3 day-1'), ('year', '53000 cm3 year-1'))],
 *[('Rate', 'Amount in=%s; or the change=12; Time=2.0 h; Rate per=h; Also=%s; Mass or=3.0' % (a, x), {'Rate for each': v}, {}) for a, x, v in     # 6/3
   (('mm3', 'kg', '2.0 mm3 kg-1 h-1'), ('g', 'cm', '2.0 g cm-2 h-1'), ('mg', 'm', '2.0 mg m-2 h-1'), ('mm', 'g', '2.0 mm g-1 h-1'), ('\xb5mol', 'm', '2.0 \xb5mol m-2 h-1'), ('%', 'kg', '2.0 % kg-1 h-1'))],
 ('Rate=1/Time', 'Time=45', {'Rate': '0.0222 s-1'}, dict(unit='Time=0.750 min', zero='Time', miss='', bad='Time=-45')),       # .02222
 ('Rate=1/Time', 'Time=45; Divide=1000', {'Rate': '22.2 s-1'}, {}),
 ('Temperature, Q10', 'Rate at the lower=2.0; Lower=20; Rate at the higher=5.0; Higher=30', {'Q10': '2.5'},
  dict(zero='Rate at the lower', miss='Rate at the lower=2.0; Lower=20', bad='Rate at the lower=2.0; Lower=30; Rate at the higher=5.0; Higher=20')),
 ('Temperature, Q10', 'Rate at the lower=2.0; Lower=20; Rate at the higher=8.0; Higher=40', {'Q10': '2.0'}, {}),            # 4^(10/20)
 ('Temperature, Q10', 'Rate at the lower=2.0; Lower=20; Higher=40; Q10=3.0', {'Rate at the higher T': '18'}, {}),           # 2*3^2
 ('pH of a Solution', 'pH=2.0; pH of another=5.0', {'Times more H+ in it': '0.0010'}, dict(miss='', bad='[H+]=-1', zero='[H+]=0')),
 ('pH of a Solution', '[H+]=0.0050', {'pH': '2.30'}, dict(unit='[H+]=5.0 mmol dm-3')),           # -log .005 = 2.301
 ('Rf Value', 'Distance of the spot=4.2 cm; Distance of solvent=7.0 cm', {'Rf': '0.60'}, dict(unit='Distance of the spot=42 mm; Distance of solvent=7.0 cm', miss='Distance of the spot=4.2', bad='Distance of the spot=9 cm; Distance of solvent=7 cm', zero='Distance of solvent')),
 ('DNA: % of Bases', 'Adenine=22', {'Thymine (T)': '22 %', 'Cytosine (C)': '28 %', 'Guanine (G)': '28 %'}, dict(miss='', bad='Adenine=60', zero='Adenine=101')),     # (100-44)/2
 ('DNA: % of Bases', 'Percentages=one; Strand 1: A=16; Strand 1: T=34; Strand 1: C=29', {'Strand 1: G': '21 %', 'Strand 2: T': '16 %', 'Strand 2: A': '34 %', 'Strand 2: G': '29 %', 'Strand 2: C': '21 %'}, {}),
 ('DNA to Amino Acids', 'DNA, base=9.531 kilobases', {'Length of the DNA': '3.241 \xb5m'}, dict(paper='Jun19 P2 05.2', marks=2)),
 ('DNA to Amino Acids', 'DNA, base=1200; Bases in introns=300; Stop=yes', {'Bases in mRNA': '900 bases', 'Amino acids': '299', 'Length of the DNA': '0.408 \xb5m'},     # 900/3-1; 120*3.4
  dict(unit='DNA, base=1.200 kilobases; Bases in introns=0.300 kilobases; Stop=yes', zero='DNA, base', miss='', bad='DNA, base=1201')),
 ('DNA to Amino Acids', 'Length of the=0.340', {'DNA, base pairs': '1000 bases', 'Amino acids': '333'}, {}),
 # --- Cells
 ('Magnification', 'Size of image=4.5; Magnification=500; Uncertainty, ruler=1', {'Actual size': '9.0 \xb5m', 'Uncertainty, size \xb1': '2.0 \xb5m'},
  dict(paper='Jun19 P1 01.3', marks=2, unit='Size of image=0.45 cm; Magnification=500; Uncertainty, ruler=1', zero='Magnification', miss='Size of image=4.5', bad='Size of image=-4.5; Magnification=500')),
 ('Magnification', 'Size of image=50; Actual size=2.5', {'Magnification': '20000'}, {}),
 ('Magnification', 'Size of image=4.5; Actual size=30 mm', {}, dict(work=['Check the value: Magnification=0.15'])),
 ('Water Potential', 'Solute=-1.1 MPa; Pressure=0.4 MPa; psi of the=-0.7 MPa', {'Water moves': 'no net movement'}, {}),
 ('Water Potential', 'Solute=-0.9 MPa; Pressure=0.6 MPa; psi of the=-0.3 MPa', {'Water moves': 'no net movement'}, {}),
 ('Water Potential', 'Solute=-1200; Pressure=500; psi of the=-0.7 MPa', {'Water moves': 'no net movement'}, {}),
 ('Do SD Bars Overlap?', 'The question=2 SD; Mean of A=3.3; SD, 2 SD or SE of A=0.6; Mean of B=4.2; SD, 2 SD or SE of B=0.3', {'The bars': 'overlap'}, dict(work=['just touch'])),
 ('Do SD Bars Overlap?', 'The question=2 SD; Mean of A=12; SD, 2 SD or SE of A=1.5; Mean of B=15; SD, 2 SD or SE of B=1.5', {'The bars': 'overlap'}, dict(work=['just touch'])),
 ('Water Potential', 'Solute=-0.42; Pressure=0.20', {}, dict(work=['Check the unit: Solute', 'Is it in MPa?'])),
 ('Scale Bar', 'Scale bar, m=20; Scale bar, its=10; Size of image=50', {'Magnification': '2000', 'Actual size': '25 \xb5m'}, dict(unit='Scale bar, m=2.0 cm; Scale bar, its=0.010 mm; Size of image=50', zero='Scale bar, its', miss='Scale bar, m=20', bad='Scale bar, m=-20; Scale bar, its=10')),
 ('Eyepiece Graticule', 'Stage divisions=10; Same=40; Object=24', {'One eyepiece division': '2.5 \xb5m', 'Actual size': '60 \xb5m'}, dict(unit='One stage=10 \xb5m; Stage divisions=10; Same=40; Object=24', zero='Same', miss='Object=24', bad='Stage divisions=-10; Same=40')),
 ('Mitotic Index', 'Cells in mitosis=12; Total=80; Length=24', {'Mitotic index': '0.15', 'Time in the stage': '3.6 h'}, dict(unit='Cells in mitosis=12; Total=80; Length=1440 min', zero='Total', miss='Total=80', bad='Cells in mitosis=90; Total=80')),
 ('Counting Cells', 'Cells or=45; Volume counted=0.10; Dilution=10000; Whole=250', {'Cells in the original': '4.5x106 per cm3', 'Cells in all of it': '1.1x109'}, dict(unit='Cells or=45; Volume counted=0.00010 dm3; Dilution=10000; Whole=0.250 dm3', zero='Volume counted', miss='Cells or=45', bad='Cells or=-45; Volume counted=0.1')),
 ('Water Potential', 'Solute=-800; Pressure=300; psi of the=-700', {'Water potential psi': '-500 kPa', 'Water moves': 'to the other side'}, dict(work=['higher (less negative)'], miss='Solute=-800', bad='Solute=800; Pressure=300', unit='Solute=-0.800 MPa; Pressure=0.300 MPa; psi of the=-0.700 MPa')),
 ('Water Potential', 'Water potential=-500; Pressure=300; psi of the=-400', {'Solute potential psis': '-800 kPa', 'Water moves': 'in from the other side'}, {}),
 ('Water Potential', 'Water potential=-500; psi of the=-500', {'Water moves': 'no net movement'}, {}),
 *[('Osmosis: Mass Change', 'Concentrations=%s' % o, {'% change at 0.2': '10 %', '% change at 0.6': '-2 %', 'No change at': '0.53' + u}, dict(table=[['0.2', '5.00', '5.50'], ['0.4', '5.00', '5.20'], ['0.6', '5.00', '4.90']], zero=[['0.2', '0', '5']], miss=[['0.2', '5.00', '']], bad=[['0.2', '-5', '5']])) for o, u in     # .4+.2*4/6
   (('mol', ' mol dm-3'), ('g dm', ' g dm-3'), ('%', ' %'), ('cells', ' per cm3'), ('units', ''))],
 *[('Convert a Unit', 'Quantity=%s; %s' % (q, a), {'in this unit': v}, m) for q, a, v, m in (
   ('Length', 'Length=0.25', '250 \xb5m', dict(miss='Quantity=Length', bad='Length=-1')),
   ('Area', 'Area=250', '2.5 cm2', {}), ('Volume', 'Volume=35 dm3', '35000 cm3', {}), ('Mass', 'Mass=0.035', '35 mg', {}), ('Time', 'Time=0.136', '136 ms', {}),
   ('Energy', 'Energy=2.5', '2500 J', {}), ('Energy per area', 'Energy per=2.5', '25000 kJ ha-1', {}), ('Concentration', 'Concentration=0.010', '10 mg dm-3', {}))],
 # --- Exchange and Transport
 ('Surface Area: Volume', 'Shape=Cube; Lengths in=mm; Length of=3.0', {'Surface area': '54 mm2', 'Volume': '27 mm3', 'Surface area:volume': '2.0 : 1'}, dict(zero='Length of', miss='Shape=Cube', bad='Length of=-3')),
 ('Surface Area: Volume', 'Shape=Cuboid; Lengths in=cm; Length of=2.0; Width=3.0; Height=4.0', {'Surface area': '52 cm2', 'Volume': '24 cm3', 'Surface area:volume': '2.2 : 1'}, {}),      # 2(6+8+12)
 ('Surface Area: Volume', 'Shape=Sphere; Lengths in=mm; Diameter=35.8; pi=3.14', {'Volume': '24000 mm3'}, dict(paper='Jun19 P3 06.5 (first step)', marks=1, work=['24011.9'])),
 *[('Surface Area: Volume', 'Shape=Cylinder; Lengths in=%s; Diameter=2.0; Height=10; Ends=%s' % (u, e), {'Surface area': a, 'Volume': v}, {}) for u, e, a, v in     # 20pi+2pi, 20pi+pi, 20pi; 10pi
   (('\xb5m', 'both', '69 \xb5m2', '31 \xb5m3'), ('m', 'one', '66 m2', '31 m3'), ('nm', 'none', '63 nm2', '31 nm3'))],
 ('Surface Area: Volume', 'Shape=Areas; Surface area=7.4e3; Volume=2.3e4', {'Surface area:volume': '0.32 : 1'}, dict(paper='Jun22 P1 08.2 (a)', marks=1)),
 ('Surface Area: Volume', 'Shape=Areas; Surface area=1.1e4; Surface area:=0.13', {'Volume': '85000 \xb5m3'}, dict(paper='Jun22 P1 08.2 (b)', marks=1)),
 ('Circle: Area', 'Diameter=3e3 \xb5m; Area of the whole=1.094e3', {'% of the whole': '0.65 %'}, dict(paper='Jun20 P2 01.3', marks=2, zero='Diameter', miss='', bad='Diameter=-3')),
 ('Circle: Area', 'Diameter=4.0-2.2 nm; pi=3.14; Area=? nm2', {'Area': '2.5 nm2'}, dict(paper='Jun22 P1 03.4', marks=2)),
 ('Circle: Area', 'or radius=5.0', {'Area': '79 mm2', 'Circumference': '31 mm', 'Diameter': '10 mm'}, dict(unit='or radius=0.50 cm')),
 ('Cardiac Output', 'Heart rate=64; Cardiac=4700', {'Stroke volume': '73.4 cm3'}, dict(paper='Jun19 P3 03.5', marks=1, work=['73.4375'])),
 ('Cardiac Output', 'Time of=0.36', {'Heart rate': '167 min-1'}, dict(paper='Jun20 P1 03.4', marks=1)),
 ('Cardiac Output', 'Heart rate=70; Stroke=75', {'Cardiac output': '5250 cm3 min-1'}, dict(work=['5250'], unit='Heart rate=70; Stroke=0.0750 dm3', zero='Stroke', miss='Stroke=75', bad='Heart rate=-70; Stroke=75')),
 ('Pulmonary Ventilation', 'Time of=4; Tidal=0.50', {'Breathing rate': '15 min-1', 'Pulmonary ventilation': '7.5 dm3 min-1'}, dict(unit='Time of=4; Tidal=500 cm3', zero='Tidal', miss='Tidal=0.5', bad='Time of=-4; Tidal=0.5')),
 *[('Potometer, Bubble', 'Diameter=0.80; Distance=35; Time=10; Rate per=%s; Also=%s%s' % (w, x, '; Mass or=2.0' if m else ''), {'Volume': '18 mm3', ('Rate for each' if m else 'Rate'): v}, {}) for w, x, m, v in     # pi*.16*35 = 17.593
   (('min', 'nothing', 0, '1.8 mm3 min-1'), ('s', 'g', 1, '0.015 mm3 g-1 s-1'), ('h', 'kg', 1, '53 mm3 kg-1 h-1'), ('day', 'cm', 1, '1300 mm3 cm-2 day-1'), ('year', 'm', 1, '460000 mm3 m-2 year-1'), ('10 years', 'nothing', 0, '9.2x106 mm3 per 10 years'))],
 ('Potometer, Bubble', 'Diameter=0.80; Distance=35', {'Volume': '18 mm3'}, dict(unit='Diameter=0.080 cm; Distance=3.5 cm', zero='Diameter', miss='Distance=35', bad='Diameter=-1; Distance=35')),
 ('Surface Area: Volume', 'Shape=Cube; Surface area:=0.50', {'Length of a side': '12 \xb5m', 'Volume': '1700 \xb5m3'}, {}),      # 6/.5
 ('Surface Area: Volume', 'Shape=Sphere; Surface area:=0.50', {'or radius': '6.0 \xb5m', 'Volume': '900 \xb5m3'}, {}),      # 3/.5; 288pi
 # --- Variation, Biodiversity
 ('Index of Diversity', 'Formula=d=1', {'Index of diversity': '0.707'}, dict(paper='Jun22 P1 01.4', marks=2, table=[['2'], ['4'], ['5'], ['7'], ['15'], ['36'], ['51']])),
 ('Index of Diversity', 'Formula=d=N', {'Index of diversity': '3.22'}, dict(table=[['10'], ['5'], ['3'], ['2']], work=['118'], zero=[['0'], ['0']], miss=[['5']], bad=[['-5'], ['3']])),     # 20*19/(90+20+6+2)
 ('Meiosis: Combinations', 'Diploid=46', {'Homologous pairs, n': '23', 'Different gametes': '8388608', 'After fertilisation': '7.04x1013'}, dict(zero='Diploid', miss='', bad='Diploid=7')),
 ('Mean and SD', '', {'Mean': '4', 'Standard deviation': '1.63', 'Standard error': '0.816', 'Median': '4', 'Mode': '4', 'Range': '4'}, dict(table=[['2'], ['4'], ['4'], ['6']], miss=[['2']])),       # sqrt(8/3)
 ('Mean and SD', 'Frequencies=in a second', {'Mean': '4', 'Standard deviation': '1.63'}, dict(table=[['2', '1'], ['4', '2'], ['6', '1']], zero=[['2', '0'], ['4', '0']], miss=[['2', '1']], bad=[['2', '1'], ['4', '']])),
 ('Do SD Bars Overlap?', 'The question=1 SD, bars; Mean of A=10; SD, 2 SD or SE of A=1; Mean of B=15; SD, 2 SD or SE of B=1', {'The bars': 'do not overlap', 'A': '8 to 12', 'B': '13 to 17'}, dict(miss='Mean of A=10; SD, 2 SD or SE of A=1; Mean of B=15; SD, 2 SD or SE of B=1', bad='The question=2 SD; Mean of A=10; SD, 2 SD or SE of A=-1; Mean of B=15; SD, 2 SD or SE of B=1')),
 ('Do SD Bars Overlap?', 'The question=2 SD; Mean of A=10; SD, 2 SD or SE of A=3; Mean of B=15; SD, 2 SD or SE of B=2', {'The bars': 'overlap', 'A': '7 to 13'}, {}),
 ('Do SD Bars Overlap?', 'The question=1 SD or SE; Mean of A=10; SD, 2 SD or SE of A=2; Mean of B=15; SD, 2 SD or SE of B=2', {'The bars': 'do not overlap'}, {}),
 # --- Energy Transfers
 *[(f, 'All in=%s; %s' % (u, v), {k: a + w for k, a in want}, m if not i else {}) for f, v, want, m in (
   ('Production: NPP=GPP-R', 'Gross=20000; Respiration=12000', (('Net production, NPP', '8000'), ), dict(miss='Gross=20000', bad='Gross=-2; Respiration=1')),
   ('Consumers: N=I-(F+R)', 'Ingested=2500; Faeces=1500; Respiration=800', (('Net production, N', '200'), ), dict(zero='Ingested', miss='Ingested=2500; Faeces=1500', bad='Ingested=-1; Faeces=1; Respiration=1')))
   for i, (u, w) in enumerate((('kJ m', ' kJ m-2 year-1'), ('kJ ha', ' kJ ha-1 year-1'), ('g m', ' g m-2 year-1'), ('kg', ' kg ha-1 year-1'), ('\xb5mol', ' \xb5mol m-2 s-1'), ('(other)', '')))],
 ('Production: NPP=GPP-R', 'Gross=20000; Respiration=12000', {'NPP as % of GPP': '40 %'}, {}),
 ('Consumers: N=I-(F+R)', 'Ingested=2500; Faeces=1500; Respiration=800', {'Efficiency, N of I': '8 %'}, {}),
 ('Production: NPP=GPP-R', 'Respiration=12000; NPP as=40', {'Gross production, GPP': '20000 kJ m-2 year-1', 'Net production, NPP': '8000 kJ m-2 year-1'}, {}),
 ('Consumers: N=I-(F+R)', 'Faeces=1500; Respiration=800; Efficiency=8.0', {'Ingested food, I': '2500 kJ m-2 year-1'}, {}),
 ('Transfer Efficiency', 'Energy available=8000; Energy transferred=900', {'Efficiency': '11.3 %', 'Energy lost': '7100 kJ'}, dict(unit='Energy available=8.000 MJ; Energy transferred=900', zero='Energy available', miss='Energy available=8000', bad='Energy available=800; Energy transferred=900')),
 ('% of a % of a %', 'First=2.1; then this % of it=12.7*58.2/100', {'Answer': '0.155 %'}, dict(paper='Jun19 P2 01.2', marks=1)),
 ('% of a % of a %', 'Starting=24525; First=12.7; then this % of it=5.7', {'Answer': '178'}, dict(paper='Jun19 P2 01.3', marks=2, work=['177.5'], zero='Starting', miss='Starting=24525', bad='Starting=24525; First=-3')),
 ('% of a % of a %', 'Starting=1292337; First=4.73; then divide=7.18; The answer=a number', {'Answer': '8514'}, dict(paper='Jun20 P3 04.3', marks=2)),
 ('% of a % of a %', 'Starting=525048; First=30.4; then this % of it=5; then divide=12; The answer=a number', {'Answer': '665'}, dict(paper='Jun20 P3 05.1', marks=2)),
 ('% of a % of a %', 'First=45; then this % of it=48; The answer=a meas', {'Answer': '21.6 %'}, dict(paper='Jun22 P2 02.2', marks=1)),
 ('Respiratory Quotient', 'CO2=18; O2=26', {'RQ': '0.692'}, dict(work=['lipid about 0.7'], zero='O2', miss='CO2=18', bad='CO2=-1; O2=2')),
 ('Calorimeter: Energy', 'Volume=100; Temperature rise=15.7; Mass burned=2', {'Energy in 1 g': '3.28 kJ g-1'}, dict(paper='Jun20 P2 03.2', marks=2, unit='Volume=0.100 dm3; Temperature rise=15.7; Mass burned=2000 mg', zero='Mass burned', miss='Volume=100', bad='Volume=100; Temperature at start=30; Temperature at end=20')),
 ('Calorimeter: Energy', 'Volume=50; Temperature at start=20.0; Temperature at end=30.0', {'Heat released': '2.09 kJ'}, {}),          # 50*4.18*10
 ('Total=RatexAreaxTime', 'Rate=8.8; Mass or=12000; Time=95 min', {'Total': '6.0x108 \xb5mol'}, dict(paper='Jun22 P3 05.1', marks=3, work=['6.0192x108'], unit='Rate=8.8; Mass or=12000; Time=5700 s', zero='Time', miss='Rate=8.8', bad='Rate=-1; Mass or=2; Time=3')),
 *[('Total=RatexAreaxTime', 'Amount in=%s; Rate for each=%s; and per=%s; Rate=2.0; Mass or=5.0; Time=6.0 h' % (a, x, w), {'Total': v}, {}) for a, x, w, v in     # 10 x 360 min, 21600 s, 6 h, 1/4 day, 1/1460 year
   (('mmol', 'g', 'min', '3600 mmol'), ('mg', 'kg', 's', '220000 mg'), ('g', 'cm', 'h', '60 g'), ('kJ', 'm', 'day', '2.5 kJ'), ('cm3', 'm', 'year', '0.0068 cm3'), ('(units)', 'm', '10 years', '0.00068'))],
 ('Light, Inverse Square', 'Intensity, first=1.0; Distance, first=10; Distance, second=20', {'Intensity, second': '0.25'}, dict(unit='Intensity, first=1.0; Distance, first=100 mm; Distance, second=0.20 m', zero='Distance, second', miss='Distance, first=10', bad='Intensity, first=-1; Distance, first=1; Distance, second=2')),
 # --- Nerves and Responses
 ('Speed (Impulse)', 'Distance=48; Time=? h; Speed=259 mm min-1', {'Time': '3 h'}, dict(paper='Jun19 P3 05.4', marks=2, acc=7)),
 ('Speed (Impulse)', 'Distance=1.75; Time=136 ms', {'Speed': '12.9 m s-1'}, dict(paper='Jun22 P3 02.4', marks=2, unit='Distance=175 cm; Time=0.136 s', zero='Time', miss='Distance=1.75', bad='Distance=-1; Time=2')),
 ('Refractory Period', 'Refractory=2.0', {'Maximum frequency': '500 impulses s-1'}, dict(unit='Refractory=0.0020 s', zero='Refractory', miss='', bad='Refractory=-2')),
 ('Dose for Body Mass', 'Dose=35; Body mass in=g; Body mass=230.45', {'Mass of drug': '8.07x10-3 g'}, dict(paper='Jun22 P2 08.1', marks=2, acc=8, unit='Dose=35; Body mass in=kg; Body mass=0.23045', zero='Body mass', miss='Dose=35', bad='Dose=-35; Body mass in=g; Body mass=2')),
 # --- Genetics, Populations
 ('Hardy-Weinberg', 'Dominant=64', {'Aa, carriers: 2pq': '48 %', 'Allele a (recessive), q': '0.60'}, dict(paper='Jun19 P2 06.5', marks=2, unit='Dominant=0.64 (0 to 1)', miss='', bad='Dominant=164', zero='Number in population=0')),
 ('Hardy-Weinberg', 'Recessive feature=9.0', {'Aa, carriers: 2pq': '42 %'}, dict(paper='Jun20 P2 06.4', marks=2)),
 ('Hardy-Weinberg', 'Number in population=400; Number with aa=36', {'Allele a (recessive), q': '0.300', 'Number with Aa': '168', 'Number with AA': '196'}, {}),    # q2 = .09; .42*400, .49*400
 ('Hardy-Weinberg', 'Aa, carriers=32', {'One allele': '0.8', 'The other allele': '0.2'}, dict(bad='Aa, carriers=60')),      # 2*.8*.2
 ('Hardy-Weinberg', 'Recessive=0.04', {'Dominant feature': '99.96 %'}, {}),
 ('Hardy-Weinberg', 'Number with aa=1; Number in=2500', {'Dominant feature': '99.96 %'}, {}),
 ('Hardy-Weinberg', 'Number with AA=20; Number with Aa=50; Number with aa=30', {'Allele A, p': '0.45', 'Expected Aa': '49.5'}, dict(bad='Number with AA=20; Number with Aa=50; Number with aa=30; Number in=110')),
 ('Growth Rate Constant', 'Number at the start=100; Number at the end=800; Time between=3', {'Growth rate constant': '0.693 h-1'}, dict(work=['k=(ln N-ln N0)/t'])),
 ('Allele Frequencies', 'Number with AA=20; Number with Aa=50; Number with aa=30', {'Allele A, p': '0.45', 'Allele a, q': '0.55', 'Expected AA': '20.25', 'Expected Aa': '49.5', 'Expected aa': '30.25'}, dict(zero='Number with AA=0; Number with Aa=0; Number with aa=0', miss='Number with AA=20', bad='Number with AA=2.5; Number with Aa=5; Number with aa=3')),
 ('Three Alleles, ABO', 'Allele I(A)=0.15; Allele I(O)=0.65', {'Allele I(B), q': '0.20', 'Group O': '42 %'}, dict(paper='Jun22 P2 06.4', marks=1, miss='Allele I(A)=0.15', bad='Allele I(A)=0.75; Allele I(O)=0.65')),
 ('Three Alleles, ABO', 'Group A=45; Group O=36', {'Allele I(O), r': '0.60', 'Allele I(A), p': '0.30', 'Allele I(B), q': '0.10'}, {}),      # sqrt .81 - .6
 ('Genetic Cross', 'Number that=160', {'Genotypes': '1 AA : 2 Aa : 1 aa', 'Phenotype ratio': '3 : 1', 'Phenotype aa': '1/4, 25 %'}, dict(work=['=120'], bad='Number that=2.5')),
 ('Genetic Cross', 'Second gene=yes; Number that=160', {'Phenotype ratio': '9 : 3 : 3 : 1', 'Phenotype aabb': '1/16, 6.25 %'}, dict(work=['=90'])),
 ('Genetic Cross', 'Alleles=codominant', {'Phenotype ratio': '1 : 2 : 1'}, {}),
 *[('Genetic Cross', 'Parent 1, gene A=%s; Parent 2, gene A=%s; Second gene=yes; Parent 1, gene B=%s; Parent 2, gene B=%s' % (a, b, a.replace('A', 'B').replace('a', 'b'), b.replace('A', 'B').replace('a', 'b')), {'Phenotype ratio': r}, {}) for a, b, r in
   (('AA', 'aa', '1'), ('Aa', 'aa', '1 : 1 : 1 : 1'), ('aa', 'AA', '1'), ('aa', 'Aa', '1 : 1 : 1 : 1'))],
 *[('Sex-Linked Cross', 'Mother=%s; Father=%s; The condition=%s' % (m, f, c), {'Sons with it': s, 'Daughters with it': d, 'Of all children': a}, {}) for m, f, c, s, d, a in
   (('X(A)X(a)', 'X(A)Y', 'recessive', '1/2, 50 %', 'none', '1/4, 25 %'), ('X(a)X(a)', 'X(A)Y', 'recessive', 'all of them', 'none', '1/2, 50 %'), ('X(A)X(a)', 'X(a)Y', 'recessive', '1/2, 50 %', '1/2, 50 %', '1/2, 50 %'),
    ('X(A)X(A)', 'X(a)Y', 'recessive', 'none', 'none', 'none'), ('X(a)X(a)', 'X(A)Y', 'dominant', 'none', 'all of them', '1/2, 50 %'), ('X(A)X(a)', 'X(A)Y', 'dominant', '1/2, 50 %', 'all of them', '3/4, 75 %'))],
 ('Blood Group Cross', 'Parent 1=I(A)I(O); Parent 2=I(A)I(B); Rhesus=yes; Parent 1, Rh=Rr; Parent 2, Rh=rr; The child=a son', {'Group A positive, son': '1/8=0.125'}, dict(paper='Jun22 P2 06.3', marks=2)),
 *[('Blood Group Cross', 'Parent 1=%s; Parent 2=%s; The child=%s' % (a, b, c), w, {}) for a, b, c, w in
   (('I(A)I(A)', 'I(B)I(B)', 'a child', {'Group AB': '1 (certain)'}), ('I(A)I(O)', 'I(B)I(O)', 'a daughter', {'Group O, daughter': '1/8=0.125'}), ('I(O)I(O)', 'I(O)I(O)', 'a child', {'Group O': '1 (certain)'}),
    ('I(B)I(B)', 'I(A)I(A)', 'a child', {'Group AB': '1 (certain)'}), ('I(B)I(O)', 'I(A)I(O)', 'a child', {'Group O': '1/4=0.25'}), ('I(A)I(B)', 'I(O)I(O)', 'a child', {'Group A': '1/2=0.5', 'Group B': '1/2=0.5'}))],
 ('Blood Group Cross', 'Rhesus=yes; Parent 1, Rh=RR; Parent 2, Rh=RR', {'Group O positive': '1/4=0.25'}, {}),
 ('Blood Group Cross', 'Rhesus=yes; Parent 1, Rh=rr; Parent 2, Rh=Rr', {'Group O negative': '1/8=0.125'}, {}),
 ('Probability: Multiply', 'Probability=1/2; and of another=1/4; Number=80', {'Probability': '0.125', 'as a percentage': '12.5 %', 'which is 1 in': '8', 'Number expected': '10'}, dict(miss='Probability=1/2', bad='Probability=2; and of another=1/2')),
 ('Mark and Recapture', 'Marked, first=30; Caught=25; Population=250', {'Marked in the second': '3'}, dict(paper='Jun22 P2 05.4', marks=1)),
 ('Mark and Recapture', 'Marked, first=40; Caught=50; Marked in=8', {'Population size': '250'}, dict(zero='Marked in', miss='Marked, first=40', bad='Marked, first=40; Caught=50; Marked in=45')),
 ('Quadrats, Density', 'Total=32; Quadrats=3; Density wanted=per mm; Side=250 \xb5m', {'Density': '171 per mm2'}, dict(paper='Jun20 P1 09.1', marks=2)),
 ('Quadrats, Density', 'Total=60; Quadrats=20; Side=0.50; Area of the habitat=200', {'Mean in each': '3', 'Density': '12 per m2', 'Number in all of it': '2400'}, dict(unit='Total=60; Quadrats=20; Side=50 cm; Area of the habitat=0.0200 ha', zero='Side', miss='', bad='Total=-3; Side=1')),
 ('Quadrats, Density', 'Mean=12; Density wanted=per cm; Each=a circle; Diameter=0.40 mm', {'Density': '9500 per cm2'}, dict(work=['=9549'])),       # 12/(pi*.02^2)
 ('Quadrats, Density', 'Mean=3.0; Density wanted=per hec; Each=of known; Area of each=0.25 m2', {'Density': '120000 per ha'}, {}),
 ('Population Growth', 'Number at the start=2000; Time for=90; Time=24', {'Number at the end': '1.31x108', 'Number of divisions': '16'}, dict(paper='Jun20 P2 03.5', marks=2, unit='Number at the start=2000; Time for=1.5 h; Time=1 days', zero='Time for', miss='Time for=90', bad='Number at the start=-2; Time for=90; Time=24')),
 ('Population Growth', 'Number at the start=100; Time for=20; Time=2', {'Number at the end': '6400'}, {}),
 ('Growth Rate Constant', 'Number at the start=100; Number at the end=800; Time between=3.00', {'Growth rate constant': '0.693 h-1'}, dict(zero='Time between', miss='Time between=3', bad='Number at the start=-1; Number at the end=8; Time between=3')),
 ('Log Scale', 'log10 of it=9; log10 of that=12', {'First, % of second': '0.1 %'}, dict(paper='Jun19 P3 06.1', marks=1, miss='', bad='Number=-3', zero='Number=0')),
 ('Log Scale', 'Number=3.98e11', {'log10 of it': '11.6'}, dict(paper='Jun19 P3 06.2 (first step)', marks=1)),
 # --- Statistical Tests
 ('Which Test?', 'The data=numbers; Compared=expected', {'Statistical test': 'Chi-squared'}, dict(paper='Jun19 P1 04.3', marks=1, bad='The data=numbers; Compared=expected; Categories=1')),
 ('Which Test?', 'The data=2 measured; The link=a straight', {'Statistical test': 'Correlation coefficient (r)'}, dict(paper='Jun20 P1 09.2', marks=2, work=['relationship between two'])),
 ('Which Test?', 'The data=numbers; Compared=expected; Categories=4', {'Statistical test': 'Chi-squared', 'Degrees of freedom': '3'}, dict(paper='Jun22 P2 06.5', marks=2)),
 ('Which Test?', 'The data=numbers; Compared=another', {'Statistical test': 'Chi-squared'}, dict(work=['no association'])),
 ('Which Test?', 'The data=measurements; The two=different; Values=20', {'Statistical test': "Student's t-test (unpaired)", 'Degrees of freedom': '18'}, {}),
 ('Which Test?', 'The data=measurements; The two=the same', {'Statistical test': "Student's t-test (paired)"}, {}),
 ('Which Test?', 'The data=2 measured; The link=only', {'Statistical test': 'Correlation coefficient (rs)'}, {}),
 ('Chi2: Ratio', 'Second=a ratio', {'Chi-squared': '0.4700', 'Degrees of freedom': '3', 'Critical value': '7.815', 'Result': 'not significant'},       # Mendel's peas
  dict(table=[['315', '9'], ['108', '3'], ['101', '3'], ['32', '1']], work=['312.75', 'more than 0.05 probability that the difference is due to chance'], zero=[['0', '3'], ['0', '1']], miss=[['315', '9'], ['108', '']], bad=[['31.5', '3'], ['10', '1']])),
 ('Chi2: Ratio', 'Second=expected', {'Chi-squared': '12.80', 'Critical value': '3.841', 'Result': 'significant'}, dict(table=[['18', '10'], ['2', '10']], work=['less than 0.05 probability'], bad=[['18', '10'], ['2', '30']])),      # 64/10 twice
 *[('Chi2: Ratio', 'Second=none; Probability=%s' % l, {'Chi-squared': '10', 'Critical value': c, 'Result': r}, dict(table=[['10', ''], ['20', ''], ['30', '']])) for l, c, r in (('0.05', '5.991', 'significant'), ('0.01', '9.210', 'significant'), ('0.001', '13.82', 'not significant'))],
 *[('Chi2: Table', 'Probability=%s' % l, {'Chi-squared': '4', 'Degrees of freedom': '1', 'Critical value': c, 'Result': r}, dict(table=[['20', '30', '', ''], ['30', '20', '', '']], zero=[['0', '0', '', ''], ['3', '4', '', '']], miss=[['20', '30', '', '']], bad=[['2.5', '3', '', ''], ['4', '5', '', '']])) for l, c, r in
   (('0.05', '3.841', 'significant'), ('0.01', '6.635', 'not significant'), ('0.001', '10.83', 'not significant'))],
 *[('t-Test, Unpaired', 'Probability=%s' % l, {'t': '4', 'Degrees of freedom': '8', 'Critical value': c, 'Result': r}, dict(table=[['12', '15'], ['14', '17'], ['13', '18'], ['15', '16'], ['11', '19']], zero=[['0', '0'], ['0', '0']], miss=[['12', '15']], bad=[['3', '4'], ['3', '5']])) for l, c, r in      # 4/sqrt(2.5/5*2)
   (('0.05', '2.306', 'significant'), ('0.01', '3.355', 'significant'), ('0.001', '5.041', 'not significant'))],
 ('t-Test, Unpaired', 'Data=means; Mean 1=20; SD 1=3; Number in 1=9; Mean 2=25; SD 2=4; Number in 2=16', {'t': '3.536', 'Degrees of freedom': '23', 'Critical value': '2.069'}, dict(miss='Data=means; Mean 1=20', bad='Data=means; Mean 1=20; SD 1=0; Number in 1=9; Mean 2=25; SD 2=4; Number in 2=16')),      # 5/sqrt(1+1)
 *[('t-Test, Paired', 'Probability=%s' % l, {'t': '3.873', 'Degrees of freedom': '3', 'Critical value': c, 'Result': r}, dict(table=[['1', '3'], ['2', '5'], ['3', '4'], ['4', '8']], zero=[['0', '0'], ['0', '0']], miss=[['1', '3'], ['2', '']], bad=[['1', '2'], ['3', '4']])) for l, c, r in      # 2.5*2/sqrt(5/3)
   (('0.05', '3.182', 'significant'), ('0.01', '5.841', 'not significant'), ('0.001', '12.92', 'not significant'))],
 *[('Correlation, r', 'Probability=%s' % l, {'r': '0.9987', 'Degrees of freedom': '3', 'Critical value': c, 'Correlation': 'positive', 'Result': r}, dict(table=[['1', '2.1'], ['2', '3.9'], ['3', '6.2'], ['4', '8.0'], ['5', '9.7']], zero=[['0', '1'], ['0', '2'], ['0', '3']], miss=[['1', '2'], ['2', '']], bad=[['1', '2'], ['2', '3']])) for l, c, r in      # 19.3/sqrt(373.48)
   (('0.05', '0.8783', 'significant'), ('0.01', '0.9587', 'significant'), ('0.001', '0.9911', 'significant'))],
 ('Correlation, r', '', {'r': '-1', 'Correlation': 'negative', 'Result': 'significant'}, dict(table=[['1', '6'], ['2', '4'], ['3', '2']])),
 *[("Spearman's Rank", 'Probability=%s' % l, {'rs': '0.8929', 'Critical value': c, 'Result': r}, dict(table=[['1', '2'], ['2', '1'], ['3', '4'], ['4', '3'], ['5', '6'], ['6', '5'], ['7', '7']], zero=[['0', '1'], ['0', '2'], ['0', '3'], ['0', '4'], ['0', '5']], miss=[['1', '2'], ['2', '3']], bad=[['1', '2'], ['2', '']])) for l, c, r in      # 1-36/336
   (('0.05', '0.7857', 'significant'), ('0.01', '0.9286', 'not significant'), ('0.001', '1', 'not significant'))],
 ("Spearman's Rank", '', {'rs': '-0.925', 'Correlation': 'negative'}, dict(table=[['1', '9'], ['2', '7'], ['2', '6'], ['4', '5'], ['5', '3']], work=['ranks 2.5 and 4', 'share the mean rank'])) ,
 *[('Critical Values', 'Test=%s; %s; Your value=%s; Probability=%s' % (t, d, s, l), {'Critical value': c, 'Result': r}, {}) for t, d, s, l, c, r in
   (('Chi', 'Degrees=3', '8.2', '0.05', '7.815', 'significant'), ('t-test', 'Degrees=10', '2.0', '0.01', '3.169', 'not significant'), ('Correlation', 'Number=12', '-0.60', '0.05', '0.5760', 'significant'), ('Spearman', 'Number=10', '0.70', '0.001', '0.9030', 'not significant'))],
 ('Critical Values', 'Degrees=1', {'Critical value': '3.841'}, dict(zero='Degrees', miss='', bad='Test=Spearman; Number=3')),
 ('What P Means', 'this=0.03', {'Result': 'significant', 'Null hypothesis': 'reject'}, dict(paper='Jun19 P1 04.4', marks=3, work=['0.03 probability (3 %) that the difference is due to chance'], miss='', bad='this=3')),
 ('What P Means', 'P is=more; this=0.5', {'Result': 'not significant', 'Null hypothesis': 'accept'}, dict(paper='Jun22 P3 05.2', marks=2, work=['more than 0.5 probability', 'due to chance'])),
 *[('What P Means', 'P is=%s; this=%s; It is=%s; Compare=%s' % (s, p, w, l), {'Result': r}, dict(work=['the %s is due to chance' % w])) for s, p, w, l, r in
   (('less', '0.01', 'correlation', '0.01', 'significant'), ('equal', '0.002', 'association', '0.001', 'not significant'), ('equal', '0.05', 'difference', '0.05', 'significant'))],
 ('What P Means', 'P is=less; this=0.05; Compare=0.05', {'Result': 'significant'}, dict(bad='P is=less; this=0.05; Compare=0.01')),
 # --- Percentages, Graphs
 ('Percentage', 'Whole=60; Percentage=15', {'Part': '9'}, dict(paper='Jun19 P1 08.3', marks=2, zero='Whole', miss='Whole=60', bad='Part=-1; Whole=2')),
 ('Percentage Change', 'Original=0.75; New=0.80', {'Percentage change': '6.7 %'}, dict(paper='Jun22 P1 06.2', marks=2, zero='Original', miss='Original=2', bad='Original=-1; New=2')),
 ('Percentage Change', 'Original=17.3; New=11.6', {'Percentage change': '-32.9 %'}, dict(paper='Jun20 P1 05.2', marks=2, work=['a decrease of 32.9'])),
 ('Percentage Change', 'New=24012; Percentage=-25.0', {'Original value': '32000'}, dict(paper='Jun19 P3 06.5 (second step)', marks=1, work=['32016'])),
 ('Percentage Change', 'Original=141; Percentage=3.546', {'New value': '146'}, dict(paper='Jun22 P3 01.3 (first step)', marks=1)),
 ('Percentage', 'Part=9; Whole=45', {'Percentage': '20 %'}, {}),
 ('Compare % of Totals', 'Total of A=3.45; % of it=55; Total of B=3.35; % of that=54; Totals=millions', {'Difference': '88500', 'More in': 'A'}, dict(paper='Jun22 P2 02.3', marks=2, zero='Total of A', miss='Total of A=3')),
 ('Compare % of Totals', 'Total of A=200; % of it=10; Total of B=400; % of that=10; Totals=ones', {'Difference': '20', 'More in': 'B'}, {}),
 ('Compare % of Totals', 'Total of A=2; % of it=10; Total of B=4; % of that=5; Totals=thousands', {'In A': '200', 'More in': 'neither: the same'}, {}),
 ('How Many Times', 'The greater=63*23^-0.27; The other=63*550000^-0.27', {'Times greater (ratio)': '15.2 : 1'}, dict(paper='Jun19 P1 09.2', marks=2)),
 ('How Many Times', 'The greater=10.8; The other=6.4', {'Times greater (ratio)': '1.69 : 1'}, dict(paper='Jun20 P3 06.2', marks=2, work=['1.6875'], zero='The other', miss='The other=2', bad='The greater=-1; The other=2')),
 ('How Many Times', 'The greater=5; The other=39', {'Times greater (ratio)': '0.128 : 1'}, dict(paper='Jun22 P3 03.4', marks=1)),
 ('How Many Times', 'The greater=4.92-0.5; The other=3.7-0.5', {'Times greater (ratio)': '1.38 : 1'}, dict(paper='Jun20 P2 07.1', marks=1)),
 ('Share in a Ratio', 'Total=100; Part 1=70; Part 2=30; Part 3=1', {'Share 1': '69.3', 'Share 2': '29.7', 'Share 3': '0.99'}, dict(paper='Jun20 P1 04.1', marks=1, zero='Total', miss='Total=100', bad='Total=-1; Part 1=1; Part 2=1')),
 ('Gradient, y=mx+c', 'x of point 1=0.04; y of point 1=-1.95; x of point 2=0.12; y of point 2=-5.84; y of another=-3.41', {'x of another point': '0.0700'}, dict(paper='Jun19 P1 08.2', marks=2)),
 ('Gradient, y=mx+c', 'Gradient=0.72; Intercept=4; y of another=16.56', {'x of another point': '17.44'}, dict(paper='Jun19 P3 01.3', marks=1, miss='Gradient=0.72', bad='Gradient=0; Intercept=4; y of another=3')),
 ('Gradient, y=mx+c', 'x of point 1=0; y of point 1=6; x of point 2=5; y of point 2=15', {'Gradient m (rate)': '1.8'}, dict(paper='Jun20 P1 06.2 (first line)', marks=1, bad='x of point 1=5; y of point 1=6; x of point 2=5; y of point 2=15')),
 ('Gradient, y=mx+c', 'x of point 1=5; y of point 1=15; x of point 2=100; y of point 2=42', {'Gradient m (rate)': '0.284'}, dict(paper='Jun20 P1 06.2 (second line)', marks=1)),
 ('% Uncertainty', 'Uncertainty=1; Number=1; Value=79', {'Percentage uncertainty': '1.27 %'}, dict(paper='Jun22 P3 02.2', marks=1, zero='Value', miss='Uncertainty=1')),
 # --- After the check on June 2021, 2023 and 2024 (each failed, or had no form, before)
 *[('Growth Rate Constant', 'Number at the start=119; Number at the end=387; Time counted=%s; Growth rate=0.097' % o, {'Time between': '12 ' + u}, dict(paper='Jun21 P3 04.4', marks=2) if o == 'days' else {}) for o, u in   # ln(387/119)/.097=12.158
   (('days', 'days'), ('minutes', 'min'), ('weeks', 'weeks'), ('years', 'years'))],
 ('Rate', 'Amount in=km; or the change=-14112; Time=26 years; Rate per=week', {'Rate': '-10.4 km2 week-1'}, dict(paper='Jun21 P2 10.2', marks=2)),       # 14112/(26*365/7)
 ('Rate', 'Amount in=\xb5m; Amount at start=19; Amount at end=4; Time=700 s; Rate per=min', {'Rate': '-1.286 \xb5m min-1'}, dict(paper='Jun21 P1 06.1', marks=2, acc=6)),
 ('Rate', 'Amount in=mm; or the change=38; Time=25 min; Rate per=s', {'Rate': '2.5x10-2 mm s-1'}, dict(paper='Jun23 P3 02.2', marks=2, acc=9)),
 ('Rate', 'Amount in=mm; or the change=5e3*2; Time=10 s; Rate per=s', {'Rate': '1000 mm s-1'}, {}),        # x leaves the x10 box: it was 5x10^32
 ('Rate', 'Amount in=mm; or the change=8e-3/2; Time=4 s; Rate per=s', {'Rate': '1x10-3 mm s-1'}, {}),
 ('Rate', 'Amount in=mm; or the change=(2e3+1e3)*2; Time=6 s; Rate per=s', {'Rate': '1000 mm s-1'}, {}),
 ('Compare % of Totals', 'Total of A=180; % of it=0.74 (0 to 1); Total of B=180; % of that=0.58 (0 to 1)', {'Difference': '28.8'}, dict(paper='Jun21 P2 06.4', marks=2)),
 ('Compare % of Totals', 'Total of A=180; % of it=0.74; Total of B=180; % of that=0.58', {'Difference': '0.288'}, dict(work=['% of it: 0.74 %. A proportion?', '% of that: 0.58 %. A proportion?'])),
 ('Hardy-Weinberg', 'Recessive feature=2/34 (0 to 1)', {'Aa, carriers: 2pq': '36.7 %'}, dict(bad='Recessive feature=2/34')),       # q=.2425, 2pq=.3674
 ('Hardy-Weinberg', 'Recessive feature=0.05', {'Allele a (recessive), q': '0.022'}, dict(work=['A proportion? Choose (0 to 1)'])),        # sqrt(.0005)
 ('% of a % of a %', 'Starting=229e6; First %=94; Of the start=the rest; then this % of it=61', {'Answer': '8.38x106'}, dict(paper='Jun23 P1 03.4', marks=1, work=['The rest: 100-94=6 %'])),
 ('% of a % of a %', 'Starting=229e6; First %=94; then this % of it=61', {'Answer': '1.31x108'}, dict(work=['of the first part, not of the rest'])),
 ('% of a % of a %', 'Starting=800; First %=97+0.5; Of the start=the rest', {'Answer': '20'}, dict(paper='Jun24 P1 09.1', marks=1, bad='Starting=800; First %=120; Of the start=the rest', miss='Starting=800; First %=20; Of that=the rest')),
 ('% of a % of a %', 'Starting=200; First %=50; then this % of it=20; Of that=the rest', {'Answer': '80'}, {}),       # 100, less 20 %
 ('How Many Times', 'The greater one=40; The other one=10; First: a %=9; Second: a %=1', {'Times greater (ratio)': '36 : 1'}, dict(paper='Jun21 P1 05.3', marks=1, miss='The greater one=40; The other one=10; First: a %=9', zero='Second: a %')),
 ('How Many Times', 'The greater one=40; The other one=10', {'Times greater (ratio)': '4 : 1'}, dict(work=['% of the same amount?'])),
 ('How Many Times', 'The greater one=12.48/0.096; The other one=0.72/0.024', {'to 2 s.f., as the data': '4.3 : 1'}, dict(paper='Jun21 P1 02.5', marks=2)),
 ('How Long ATP Lasts', 'Amount there is=5e-3; Rate it is used at=3.7', {'Time it lasts': '1.4 s'}, dict(paper='Jun23 P2 10.2', marks=1, unit='Amount there is=5 mmol kg-1; Rate it is used at=3.7', zero='Rate it is used at', miss='Rate it is used at=3.7', bad='Amount there is=-5; Rate it is used at=1')),       # 1.351
 ('Population Growth', 'Number at the start=1; Number at the end=9.144e8', {'Whole ones, at least': '30'}, dict(paper='Jun23 P3 03.3', marks=1)),        # 29.77
 ('Population Growth', 'Number at the start=1; Number at the end=6e8', {'Whole ones, at least': '30'}, dict(acc=7)),       # 29.16, not 29
 ('Generations, x Number', 'Number in the first=50; Each one produces=400; Fraction that breed=1/2; Which generation=5', {'Number in it': '8x1010'}, dict(paper='Jun21 P2 04.4', marks=3, acc=8, zero='Each one produces', miss='Number in the first=50', bad='Number in the first=50; Each one produces=400; Fraction that breed=2; Which generation=5')),
 ('Generations, x Number', 'Number in the first=50; Each one produces=3; Which generation=3', {'Number in it': '450'}, dict(work=['All the offspring were counted', 'multiplied 2 times'], bad='Number in the first=50; Each one produces=3; Which generation=2.5')),
 ('PCR: Copies of DNA', 'Number of cycles=50; Base pairs in each=12', {'Base pairs in all': '1.35x1016'}, dict(paper='Jun23 P2 09.3', marks=2, work=['Molecules at the start: 1'], zero='Number of cycles', miss='', bad='Number of cycles=-3')),
 ('PCR: Copies of DNA', 'Molecules at start=5; Copies at the end=4000', {'Number of cycles': '9.64', 'Whole ones, at least': '10'}, {}),      # ln 800/ln 2=9.644
 ('Restriction Fragments', 'The DNA=circular; Times it is cut=4', {'Fragments': '4'}, dict(paper='Jun24 P2 07.3', marks=1, zero='Times it is cut', miss='Times it is cut=4', bad='The DNA=circular; Times it is cut=1.5')),
 ('Restriction Fragments', 'The DNA=linear; Times it is cut=4', {'Fragments': '5'}, {}),
 ('Mass in a Solution', 'Concentration=2000 \xb5g dm-3; less the one=70 \xb5g dm-3; Volume=0.01; Mass in it=? \xb5g', {'Mass in it': '19.3 \xb5g'}, dict(paper='Jun23 P1 08.4', marks=2, zero='Volume', miss='Volume=0.01', bad='Concentration=-2; Volume=1')),
 ('Dose for Body Mass', 'Dose=2; Body mass in=g; Body mass=23; Conc. of solution=500', {'Volume to inject': '9.20x10-5 dm3'}, dict(paper='Jun21 P1 07.3', marks=2, acc=8, miss='Dose=2; Body mass=23')),
 ('Ejection Fraction', 'Volume when full=100; Ejection=0.45; Compared: full=120; Compared: EF=0.58', {'Stroke volume': '45 cm3', 'Compared: stroke vol.': '70 cm3', 'Change from that': '-35 %'}, dict(paper='Jun24 P1 08.3', marks=3, zero='Volume when full', miss='Ejection=0.45', bad='Volume when full=100; Ejection=45')),
 ('Ejection Fraction', 'Volume when full=100; Ejection=45 %; Compared: full=120; Compared: EF=58 %', {'Change from that': '-35.3 %'}, {}),
 ('Total of Many', 'Each has a=length; Number of them=34; Length of one=2; Each changes=-20', {'Total length': '5.44x10-2 mm'}, dict(paper='Jun24 P2 02.1', marks=2, acc=8)),
 ('Total of Many', 'Number of them=550; Number from each=20000; Mass of one=0.77; % that count=79; Total mass=? kg', {'Total mass': '6.7 kg'}, dict(paper='Jun24 P2 05.3', marks=2, zero='Mass of one', miss='Number of them=550', bad='Number of them=550; Mass of one=1; Each changes=-120')),      # 6.691
 ('In Proportion', "Control's reading=0.7; Reading that is known=2.7; Its amount=68; The other reading=1.7", {'Amount or % for it': '34'}, dict(paper='Jun23 P3 04.3', marks=2, miss='Reading that is known=2.7', bad="Control's reading=2.7; Reading that is known=2.7; Its amount=68; The other reading=1.7")),
 ('In Proportion', 'Reading that is known=4.0; Its amount=60; The other reading=2.0', {'Amount or % for it': '30'}, dict(work=['No control was taken away'])),
 ('Index of Diversity', 'The question=N and; All organisms=624; Sn(n-1)=64792', {'Index of diversity': '6'}, dict(paper='Jun23 P3 05.1', marks=1, bad='The question=N and; All organisms=10; Sn(n-1)=200', miss='The question=N and; All organisms=10')),       # 624*623/64792=6.0000
 ('Genetic Cross', 'Parent 1, gene A=Aa; Parent 2, gene A=Aa; Second gene=yes; Parent 1, gene B=BB; Parent 2, gene B=bb; Offspring=not AA', {'Genotypes': '2 AaBb : 1 aaBb', 'Phenotype ratio': '2 : 1'}, dict(paper='Jun24 P2 04.4', marks=3, work=['AA does not live'])),
 ('Genetic Cross', 'Parent 1, gene A=Aa; Parent 2, gene A=Aa; Offspring=not aa; Number that live=90', {'Genotypes': '1 AA : 2 Aa', 'Phenotype ratio': '1'}, dict(bad='Parent 1, gene A=aa; Offspring=not aa')),
 ('Sex-Linked Cross', 'Mother=X(A)X(A); Father=X(a)Y; The condition=codominant; Second gene=F-; Mother, gene F=Ff; Father, gene F=ff', {'Phenotype ratio': '1 : 1 : 1 : 1', 'Daughter, hidden': '1/4, 25 %', 'Daughter, A and a show': '1/4, 25 %', 'Son, hidden': '1/4, 25 %', 'Son, A shows': '1/4, 25 %'},
  dict(paper='Jun23 P2 04.3', marks=3, work=['X(A)X(a)Ff: 1/4', 'X(A)X(a)ff: 1/4', 'X(A)YFf: 1/4', 'X(A)Yff: 1/4'])),
 ('Sex-Linked Cross', 'Mother=X(A)X(a); Father=X(A)Y; The condition=codominant', {'Phenotype ratio': '1 : 1 : 1 : 1', 'Daughter, A shows': '1/4, 25 %', 'Son, a shows': '1/4, 25 %'}, {}),
 ('Sex-Linked Cross', 'Mother=X(A)X(a); Father=X(A)Y; Second gene=ff; Mother, gene F=FF; Father, gene F=FF', {'Phenotype ratio': '2 : 1 : 1', 'Son, with it': '1/4, 25 %'}, {}),
 ('Sex-Linked Cross', 'Mother=X(A)X(a); Father=X(A)Y; Second gene=ff; Mother, gene F=Ff; Father, gene F=Ff', {'Phenotype ratio': '6 : 2 : 3 : 2 : 3'}, {}),       # daughters 6 show nothing, 2 hidden; sons 3, 2 hidden, 3
 ('Do SD Bars Overlap?', 'The question=1 SD, bars; Mean of A=16.6; SD, 2 SD or SE of A=2.4; Mean of B=13.4; SD, 2 SD or SE of B=2.2', {'The bars': 'overlap', 'A': '11.8 to 21.4', 'B': '9 to 17.8'}, dict(paper='Jun23 P1 05.5', marks=2, work=['twice the SD'])),
 ('Water Potential', 'Solute potential=-300; Pressure=100', {'Water potential psi': '-200 kPa'}, dict(bad='Water potential=200; Pressure=100')),
 ('Production: NPP=GPP-R', 'Gross=100; Respiration=150', {'Net production, NPP': '-50 kJ m-2 year-1'}, dict(work=['more is lost than there is'])),
 ('Consumers: N=I-(F+R)', 'Ingested=100; Faeces=60; Respiration=50', {'Net production, N': '-10 kJ m-2 year-1'}, dict(work=['more is lost than there is'])),
 ('Which Test?', 'The data=numbers; Compared=expected', {'Statistical test': 'Chi-squared'}, dict(miss='', bad='The data=numbers')),
 ('Chi2: Ratio', 'Second=a ratio', {'Chi-squared': '2.000'}, dict(table=[['20', '30'], ['30', '30']], work=['taken as a ratio and scaled: 60 became 50'])),       # 25 each: 1+1
 ('Counting Cells', 'Cells or colonies=50; Volume counted=0.1', {'Cells in the original': '500 per cm3'}, dict(work=['Dilution factor counted: 1'])),
 ('% Uncertainty', 'Uncertainty=1; Value=4', {'Percentage uncertainty': '25 %'}, dict(paper='Jun24 P1 03.5', marks=2)),
 ('Potometer, Bubble', 'Diameter=2; Distance=10; Time=2 weeks; Rate per=week', {'Rate': '15.7 mm3 week-1'}, {}),       # pi*10/2
 ('Total=RatexAreaxTime', 'Amount in=mg; Rate for=g; and per=week; Rate=2.0; Mass=3.0; Time=14 days', {'Total': '12 mg'}, {}),
 ('Dose for Body Mass', 'Dose=5.0; Body mass in=kg; Body mass=82', {'Mass of drug': '0.41 g'}, {}),
 ('Sex-Linked Cross', 'Mother=X(a)X(a); Father=X(a)Y; Second gene=F-; Mother, gene F=ff; Father, gene F=ff', {'Phenotype ratio': '1 : 1', 'Son, with it': '1/2, 50 %'}, {}),
 # --- The third round: June 2017 and 2018, and two others worked by hand for each
 ('Population Growth', 'Number at the start=1; Time for=8 h; 1st division=24 h; Time=3 days; Volume of them=4.2e-3 mm3', {'Number at the end': '128', 'Mean volume of one': '3.3x10-5 mm3'}, dict(paper='Jun17 P1 02.4', marks=2)),        # 1+48/8=7
 ('Population Growth', 'Number at the start=1; Time for=8 h; Time=3 days', {'Number at the end': '512'}, dict(work=['the first too'])),
 ('Population Growth', 'Number at the start=10; Time for=20; 1st division=60; Time=3', {'Number at the end': '1280'}, dict(bad='Number at the start=10; Time for=20; 1st division=300; Time=3')),        # 1+120/20=7
 ('Population Growth', 'Number at the start=1; Time for=12 h; 1st division=30 h; Time=54 h', {'Number at the end': '8'}, {}),         # 1+24/12=3
 ('Genetic Cross', 'Parent 1, gene A=aa; Parent 2, gene A=Aa; Second gene=yes; Parent 1, gene B=bb; Parent 2, gene B=Bb; One gene=bb hides', {'Phenotype ratio': '1 : 2 : 1', 'Phenotype bb': '1/2, 50 %'}, dict(paper='Jun17 P2 07.4', marks=3)),
 ('Genetic Cross', 'Second gene=yes; One gene=bb hides', {'Phenotype ratio': '9 : 4 : 3'}, dict(work=['added together'])),
 ('Genetic Cross', 'Second gene=yes; One gene=B hides', {'Phenotype ratio': '12 : 3 : 1'}, {}),
 ('Genetic Cross', 'Second gene=yes; One gene=aa hides', {'Phenotype ratio': '9 : 3 : 4'}, {}),
 ('Genetic Cross', 'Second gene=yes; One gene=A hides', {'Phenotype ratio': '12 : 3 : 1'}, {}),
 ('Genetic Cross', 'Second gene=yes; One gene=A and B', {'Phenotype ratio': '9 : 7'}, dict(bad='Second gene=yes; One gene=A and B; Alleles=codominant')),
 ('Genetic Cross', 'Second gene=yes', {'Phenotype ratio': '9 : 3 : 3 : 1'}, dict(work=['neither gene hides the other'])),
 ('Hardy-Weinberg', 'Dominant=36', {'Aa, carriers: 2pq': '32 %'}, dict(paper='Jun17 P2 07.5', marks=2, work=['taken as: dominant feature'])),        # q=.8
 ('Hardy-Weinberg', 'Recessive feature=36', {'Aa, carriers: 2pq': '48 %'}, dict(work=['36 taken as: recessive feature'])),
 ('Hardy-Weinberg', 'Dominant=75', {'Aa, carriers: 2pq': '50 %'}, {}),
 ('Percentage Change', 'Original=5.4e6; One more every=30', {'Percentage change': '19 %'}, dict(paper='Jun17 P2 10.1', marks=2, acc=0, bad='Original=5.4e6; New=6e6; One more every=30')),       # 1051200/5.4e6
 ('Percentage Change', 'Original=200; New=260; Years=5', {'Percentage change': '30 %', 'Mean % each year': '6.0 %'}, dict(acc=0)),
 ('Percentage Change', 'Original=1000000; One more every=315.36', {'Percentage change': '10 %'}, dict(acc=0)),       # 100000 more
 ('Rate', 'Amount in=µg; or the change=12; Time=4; Also for=mm2; Mass or=3', {'Rate for each': '1.0 µg mm-2 min-1'}, dict(acc=0)),
 ('Potometer, Bubble', 'Diameter=1.0; Distance=50; Time=5; Also for=mm2; Mass or=10', {'Rate for each': '0.79 mm3 mm-2 min-1'}, dict(acc=0)),
 ('Cardiac Output', 'Time of one beat=800', {'Heart rate': '0.0750 min-1'}, dict(work=['Check the unit: Time of one beat=800 s'])),
 ('Potometer, Bubble', 'or its radius=0.50; Distance=50; Time=5', {'Volume': '39 mm3'}, {}),       # pi*.25*50
 ('PCR: Copies of DNA', 'Number of cycles=10', {'Copies at the end': '1024'}, dict(bad='Number of cycles=20.5')),
 ('Allele Frequencies', 'Number with AA=50; Number with Aa=10; Number with aa=40', {'Allele A, p': '0.55', 'Expected Aa': '49.5'}, dict(work=["don't fit Hardy-Weinberg"])),       # chi2 63.7
 ('Allele Frequencies', 'Number with AA=38; Number with Aa=44; Number with aa=18', {'Allele A, p': '0.6', 'Expected Aa': '48'}, dict(work=['fit those expected'])),       # chi2 0.69
]
# a question's words, and a form that they must find
WORDS = {'pcr': 'PCR: Copies of DNA', 'amplified': 'PCR: Copies of DNA', 'polymerase chain reaction': 'PCR: Copies of DNA', 'cycles': 'PCR: Copies of DNA', 'copies': 'PCR: Copies of DNA',
 'sarcomere': 'Total of Many', 'myofibril': 'Total of Many', 'viable': 'Total of Many', 'seeds': 'Total of Many', 'total mass': 'Total of Many', 'ejection': 'Ejection Fraction',
 'proportional': 'In Proportion', 'restriction': 'Restriction Fragments', 'fragments': 'Restriction Fragments', 'plasmid': 'Restriction Fragments', 'surviving': '% of a % of a %',
 'malaria': '% of a % of a %', 'undiluted': 'Dilution, Stock', 'depth of the well': 'Counting Cells', 'genetic diagram': 'Genetic Cross', 'lethal': 'Genetic Cross', 'offspring phenotypes': 'Sex-Linked Cross',
 'epistasis': 'Sex-Linked Cross', 'each generation': 'Generations, x Number', 'atp': 'How Long ATP Lasts', 'per week': 'Rate'}
# the specification's calculation terms: each is among the first three science rows of HOME's search
TERMS = '''Dilution, Stock: dilution, stock solution, dilute, distilled water, make up solution
Serial Dilution: serial dilution, dilution series, tenfold dilution, tenfold
Mass in a Solution: mass of solute, mass dissolved
Rate: rate of reaction, enzyme rate, initial rate of enzyme, mean rate, rate of uptake, per hour, transpiration rate, rate of photosynthesis, rate of respiration, per kg of body mass, enzyme activity, growth rate, metabolic rate, rate of oxygen uptake
Rate=1/Time: time taken for starch, reciprocal, decolourise
Temperature, Q: temperature coefficient
Rf Value: pigment, amino acid chromatography, rf
DNA: % of Bases: adenine, guanine, cytosine, thymine, percentage of bases, complementary bases
DNA to Amino Acids: codon, amino acids, mrna, number of amino acids, polypeptide, triplet, intron, gene length, number of bases
Magnification: magnification, actual size, image size, real size, electron micrograph, drawing magnification
Scale Bar: scale bar, scale
Eyepiece Graticule: eyepiece graticule, stage micrometer, calibrate eyepiece, eyepiece
Mitotic Index: mitotic index, mitosis, cells in mitosis, root tip, length of cell cycle, cell cycle
Counting Cells: haemocytometer, colonies, agar plate, number of bacteria
Water Potential: water potential, solute potential, pressure potential, osmosis direction, turgid
Osmosis: Mass Change: osmosis, potato, sucrose solution, change in mass, isotonic
Surface Area: surface area, surface area to volume ratio, sphere, spherical, cube, cylinder, cuboid, spherical cell
Circle: Area: area of circle, zone of inhibition, clear zone, circular, field of view, cross sectional area, circumference
Cardiac Output: cardiac output, heart rate, stroke volume, beats per minute, cardiac cycle
Ejection Fraction: ejection fraction
Pulmonary Ventilation: pulmonary ventilation, tidal volume, breathing rate, spirometer, ventilation rate
Potometer, Bubble: potometer, transpiration, capillary tube, bubble, respirometer, water uptake
Index of Diversity: index of diversity, diversity, species richness, biodiversity, simpson
Meiosis: Combinations: meiosis, chromosome combinations, independent segregation, homologous chromosomes, random fertilisation, haploid
Mean and SD: standard deviation, mean, mean and standard deviation, normal distribution, variation
Do SD Bars Overlap?: error bars, overlap, sd bars
Production: net primary production, gross primary production, npp, gpp, respiratory loss
Consumers: net production of consumers, faeces, urine, secondary productivity, ingested food
Transfer Efficiency: efficiency of energy transfer, trophic level, energy transfer, food chain, efficiency
% of a %: percentage of a percentage, percentage of light
Respiratory Quotient: respiratory quotient, rq
Calorimeter: Energy: energy in biomass, calorimetry of biomass, chemical energy in biomass, dry mass energy
Total=Rate: forest area, total uptake
Light, Inverse Square: light intensity, inverse square, lamp distance
Speed (Impulse): speed of impulse, conduction velocity, nerve impulse, speed of conductance, saltatory conduction
Refractory Period: refractory period, frequency of impulses, action potential
Dose for Body Mass: dose, body mass, drug, injected, mg per kg
How Long ATP Lasts: atp, atp used, phosphocreatine
Hardy-Weinberg: hardy weinberg, heterozygous frequency, recessive allele, carriers, allele frequency, recessive phenotype
Allele Frequencies: gene pool, allele frequencies, genotype numbers
Three Alleles, ABO: multiple alleles, three alleles
Genetic Cross: genetic cross, monohybrid, dihybrid, dihybrid cross, punnett square, epistasis, phenotype ratio, expected ratio, codominant
Sex-Linked Cross: sex linkage, sex linked, haemophilia, colour blind, x chromosome
Blood Group Cross: blood group, abo
Probability: Multiply: probability, probability of a son
Mark and Recapture: mark release recapture, population size, recapture, marked
Quadrats, Density: quadrat, population density, stomatal density, stomata, percentage cover, transect, random sampling
Population Growth: population growth, cell divides, binary fission, doubling time, number of divisions, generation time, bacterial growth, how many times cell divides
Generations, x Number: generations, number of offspring
Growth Rate Constant: exponential growth, growth rate constant, exponential growth rate, log growth
Log Scale: log scale, logarithmic scale
PCR: pcr, polymerase chain reaction, copies of dna, dna amplification
Restriction Fragments: restriction, restriction enzyme, restriction endonuclease, recognition site, plasmid, gel electrophoresis, vntr
Which Test?: statistical test, null hypothesis, degrees of freedom
Chi: chi squared, chi, expected, observed, goodness of fit
t-Test: t test, student t test, two means, paired t test
Correlation: correlation, correlation coefficient
Spearman: spearman, spearman rank
Critical Values: critical value, critical values
What P Means: p value, probability due to chance, significant
Percentage: percentage, percent
Percentage Change: percentage change, percentage increase, percentage decrease, percentage difference, increase each year, mean increase per year
How Many Times: how many times, how many times greater, times faster, times larger
Total of Many: sarcomere, myofibril, seeds
In Proportion: directly proportional, proportional
Share in a Ratio: ratio
Gradient: gradient, straight line, intercept, slope, calibration line
Convert a Unit: convert units, nanometres, micrometres, unit conversion, standard form'''
