"""GCSE Maths' number, ratio, proportion, percentage and bounds cases for scitest.py (sci_chem_cases.py says how they are written).
Expected values are the mark schemes' (paper: June 2022 to 2024) or worked by hand (the arithmetic is beside them), never from the forms.
A formula or calculation: {a}/{b} a fraction, #{a} a root, ^{12} a power, 5.3e-4 is x10 to a power (sciplay.expression)."""
SUBJECT = 'GCSE Maths'
def q(paper, **k): return dict(k, paper=paper)
SDT, RATE, REP, FTR = 'Speed, Distance, Time', 'Rate: Flow, Pay, Work', 'Repeated % Change', 'Fractions, then Ratio'
CASES = [
 # --- Percentages
 ('Percentage Change', 'Percentage=12.5; New amount=19.53', {'Original amount': '17.36'}, dict(work=['1.125'], miss='Percentage=12.5', bad='It is=A decrease; Percentage=120; New amount=30')),   # 17.36*1.125
 ('Percentage Change', 'It is=A decrease; Percentage=12; New amount=2200000', {'Original amount': '2500000'}, dict(work=['0.88', '2.5x10^{6}'])),        # 2.5e6*.88
 ('Percentage Change', 'It is=A decrease; Percentage=35; New amount=52', {'Original amount': '80', 'Amount taken off': '28'}, {}),           # 80*.65
 ('Percentage Change', 'Original amount=48; New amount=60', {'Percentage increase': '25 %'}, {}),                                            # 12/48
 ('Percentage Change', 'Original amount=5.60; New amount=5.88', {'Percentage increase': '5 %', 'To go back (%)': '4.76 % less'}, q('aqa-jun22-2H 20')),     # .28/5.88
 ('Percentage Change', 'Original amount=250; Percentage=6', {'New amount': '265'}, {}),
 ('Percentage of Amount', 'Whole=800; Percentage=68; Then multiply=2*10.6', {'Part': '544', 'In the end': '11532.8'}, dict(miss='Percentage=68')),        # 544*21.2
 ('Percentage of Amount', 'Whole=100; Percentage=70; Then %=80', {'Percentage of the whole': '56 %'}, {}),
 ('Percentage of Amount', 'Part=18; Percentage=45', {'Whole amount (100 %)': '40'}, {}),
 ('Percentage of Amount', 'Whole=60; Part=21', {'Percentage': '35 %'}, {}),
 (REP, 'Find=Start value; End value=2937.14', {'Start value': '5005.12'}, dict(table=[['D', '3.5', '1', '-750'], ['D', '3.5', '1', '-1000']], work=['0.965'], miss='Find=Start value')),   # (3937.14/.965+750)/.965
 (REP, 'Start=1000000', {'End value': '815372.70'}, dict(table=[['D', '4', '5', '']])),                                                    # .96^5=.8153726976
 (REP, 'Start=90000', {'End value': '100116'}, dict(table=[['R', '3', '1', ''], ['R', '8', '1', '']], bad=[['D', '130', '1', '']])),        # 92700*1.08
 (REP, 'Start=2000', {'End value': '2251.02'}, dict(table=[['R', '3', '4', '']])),                                                        # 1.03^4=1.12550881
 (REP, 'Find=Percentage rate; Start=500; End=560', {'Increase each year': '3.85 %'}, dict(table=[['R', '', '3', '']], work=['3.9 %'])),
 (REP, 'Find=Percentage rate; Start=2448; End=2496.96; And after=4', {'Increase each year': '2 %', 'After 4 years': '2649.79'}, dict(table=[['R', '', '1', '']])),
 (REP, 'Find=Percentage rate; Start=8000; End=4913', {'Decrease each year': '15 %'}, dict(table=[['R', '', '3', '']])),                    # .85^3=.614125
 (REP, 'Find=How many; Start=500; End=600', {'Years': '5'}, dict(table=[['R', '4', '', '']])),                                             # 584.93, 608.33
 (REP, 'Find=How many; Start=12000; End=6000', {'Years': '5'}, dict(table=[['D', '14', '', '']])),                                         # .86^4=.547 .86^5=.470
 ('Simple Interest', 'Amount=500; Rate=3; Years=4', {'Interest': '60', 'Total at the end': '560'}, dict(miss='Amount=500')),
 ('Income Tax', 'Tax: 0=12570; Tax: %=20; Tax paid=5186; 2nd: 0=9880; 2nd: %=13.25', {'Salary': '38500', '2nd: paid': '3792.15'}, q('aqa-jun23-3H 14', miss='Tax: 0=12570')),
 ('Income Tax', 'Salary=30000; Tax: 0=12570; Tax: %=20', {'Tax paid': '3486'}, {}),                                                        # 17430*.2
 # --- Ratio
 ('Share in a Ratio', 'Ratio: 1st=2; 2nd part=5; That amount=2450; Each share=4', {'1st share': '700', '2nd share': '1750'}, dict(work=['1 part={2450}/{7}=350'], zero='Ratio: 1st', miss='Ratio: 1st=2; 2nd part=5')),
 ('Share in a Ratio', 'Ratio: 1st=3; 2nd part=4; 3rd part=5; That amount=96', {'1st share': '24', '2nd share': '32', '3rd share': '40'}, {}),
 ('Simplify a Ratio', '1st=30; 2nd=12', {'Simplest form': '5 : 2', 'As 1 : n': '1 : 0.4', 'As n : 1': '2.5 : 1'}, dict(zero='1st', miss='1st=30')),
 ('Simplify a Ratio', '1st=45; 2nd=120', {'Simplest form': '3 : 8'}, {}),
 ('Combine Two Ratios', '', {'a : b : c': '9 : 25 : 15', 'a+b : b+c': '17 : 20'}, q('edx-jun23-2H 18', table=[['6/2', '', '25/5'], ['', '20/4', '21/7']], miss=[['3', '', '5']])),
 ('Combine Two Ratios', '', {'a : b : c': '6 : 15 : 20', 'a : c': '3 : 10'}, dict(table=[['2', '5', ''], ['', '3', '4']])),
 ('Ratio after a Change', 'Before: 1st=6; Before: 2nd=5; 1st changes=1.5; 2nd changes=1.5; After: 1st=13; After: 2nd=11', {'1st before': '18', '2nd before': '15'}, q('edx-jun22-2H 15', miss='Before: 1st=6; Before: 2nd=5')),
 ('Ratio after a Change', 'Before: 1st=3; Before: 2nd=2; 1st changes=-5; 2nd changes=10; After: 1st=5; After: 2nd=5', {'1st before': '45', '2nd before': '30'}, {}),     # 40:40
 (FTR, '1st: fr=1/4; 2nd: fr=3/10; Rest in=2; 2nd part=7; 2nd part\'s=4480', {'Total': '12800'}, q('aqa-jun24-2H 21', miss='1st: fr=1/4')),
 (FTR, "1st: fr=0.16; or its=24; Rest in=5; 2nd part=4", {'Total': '150', "Ratio's 1st part": '70'}, q('edx-jun24-2H 4', bad='1st: fr=1.2; or its=24; Rest in=5; 2nd part=4')),
 (FTR, 'or its number=105+45; Rest in=4; 2nd part=1; Total=360', {"Ratio's 2nd part": '42'}, q('aqa-jun24-3H 14')),
 ('Ratio, Price, Total', 'How many=3000; Price of=6660', {'3rd: price each': '2.19'}, dict(table=[['9', '', '2.39', ''], ['4', '', '1.89', ''], ['7', '', '', '']], miss='')),      # 150 a part: 3226.5+1134; 2299.5/1050
 ('Ratio, Price, Total', 'Price of=17.70', {'Ratio of total prices': '24 : 20 : 15'}, q('aqa-jun23-2H 5', table=[['', '360', '0.02', ''], ['', '', '0.05', ''], ['', '45', '0.1', '']], work=['1st : 2nd=6 : 5'])),
 ('Ratio, then One Gives', 'Ratio: 1st=1; 2nd part=6; 3rd part=14; Who=3rd; What part=3/7; To=1st; Then part=0.125', {'1st has (parts)': '7', 'Ratio at the end': '1 : 1 : 1'}, q('edx-jun24-2H 6', miss='Ratio: 1st=1')),
 ('Map Scale', 'Scale=20000; On the=15; Real length=? km', {'Real length': '3 km'}, dict(unit='Scale=20000; On the=150 mm; Real length=? km', zero='Scale', miss='Scale=20000')),
 ('Map Scale', 'Scale=5000; On the=4.5', {'Real length': '225 m'}, dict(work=['An area: Scale Drawing, Map'])),
 ('Map Scale', 'Scale=25000; Real length=6 km', {'On the map': '24 cm'}, {}),                                                             # 600000/25000
 # --- Proportion
 ('Direct and Inverse', 'y is=inversely; to=x2; x=3; y for=10; New x=0.125', {'k': '90', 'New y': '5760'}, q('aqa-jun24-3H 20', work=['y={90}/{x^{2}}'], zero='x', miss='to=x2; x=3')),
 ('Direct and Inverse', 'y is=inversely; to=x2; x=8; y for=3.5; or new y=14', {'k': '224', 'New x': '4'}, dict(work=['k=3.5x8^{2}=224'])),                    # 224/16
 ('Direct and Inverse', 'x=2; y for=8; or new y=0.5', {'k': '4', 'New x': '0.125'}, {}),
 ('Direct and Inverse', 'to=\x86x; x=16; y for=20; New x=81', {'k': '5', 'New y': '45'}, {}),
 ('Direct and Inverse', 'to=\x86x; x=16; y for=24; New x=100', {'New y': '60', 'New y : new x': '3 : 5'}, q('aqa-jun23-3H 20')),
 ('Share in a Ratio', 'Ratio: 1st=12; 2nd part=7; That amount=0.57*800', {'2nd share': '168'}, q('edx-jun23-2H 6')),
 ('Share in a Ratio', 'Ratio: 1st=7; 2nd part=3; The question=The 1st; That amount=294', {'2nd share': '126'}, q('aqa-jun22-3H 8')),
 ('Share in a Ratio', 'Ratio: 1st=5; 2nd part=2; The question=Difference, 1st and 2nd; That amount=36', {'1st share': '60', '2nd share': '24', 'Total': '84'}, {}),       # 3 parts 36
 ('Direct and Inverse', 'to=x3; x=2; y for=24; New x=5', {'k': '3', 'New y': '375'}, {}),
 ('Direct and Inverse', 'y is=inversely; x=2; y for=18; Constant=36', {'Right for this point': 'yes'}, {}),
 ('Direct and Inverse', 'to=x2; or x changes=20', {'y increases by': '44 %'}, {}),
 ('Workers and Time', 'People=6; Time=14; New number=13', {'New time': '6.46 days'}, dict(work=['same rate'], zero='People', miss='People=6')),
 ('Workers and Time', 'People=5; Time=14 hours; New number=4', {'New time': '17.5 hours', 'Longer by': '3.5 hours'}, {}),
 ('Best Buy', 'How many=15', {'Cheapest': 'A', 'B costs': '184.80'}, dict(table=[['36', '3', '', ''], ['70', '5', '12', '']], miss=[['36', '', '', '']])),
 ('Best Buy', '', {'Best buy (least for 1)': 'B'}, dict(table=[['27', '18', '', '0.85'], ['40.80', '8*4.5', '', '']], work=['22.95'])),
 ('Best Buy', '', {'Best buy (least for 1)': 'A'}, dict(table=[['2.40', '300', '', ''], ['4.50', '500', '', '']])),                       # .008, .009
 # --- Speed, density, rates
 (SDT, 'Distance=50 m; Time=40 s; And then=another, same speed; 2nd distance=1.5 km; 2nd time=? min', {'2nd time': '20 min'}, dict(zero='Time', miss='Distance=50 m')),
 (SDT, 'Distance=176 miles; Speed=48 mph; And then=2nd part; 2nd distance=117 miles; 2nd speed=65 mph; Leaves at=9.00', {'Total: that is': '5 h 28 min', 'Arrives at': '14:28'}, q('aqa-jun23-3H 13')),
 (SDT, 'Time=15 min; Speed=6 mph; And then=2nd part; 2nd time=40 min; 2nd speed=9 mph', {'Total distance': '7.5 miles'}, {}),
 (SDT, 'Time=5.20 h; Speed=60 km/h', {'Distance': '312 km'}, dict(paper='edx-nov23-3H 7', work=['5.2 h is 5 h 12 min', 'type 5+20/60'])),
 (SDT, 'Distance=7.5 miles; Time=45 min; Speed=? mph', {'Speed': '10 mph'}, {}),
 (SDT, 'Distance=200 m; Speed=28.8; Time=? s', {'Time': '25 s'}, dict(unit='Distance=0.2 km; Speed=8 m/s; Time=? s')),
 ('Density, Mass, Volume', 'Mass=600; Density=0.6; And then=another, same mass; 2nd volume=1000-700', {'Volume': '1000 cm3', '2nd density': '2 g/cm3'}, q('edx-jun24-3H 5', zero='Density', miss='Mass=600')),
 ('Density, Mass, Volume', 'Mass=200; Density=8; And then=mixed; 2nd mass=300; 2nd density=2.5', {'Total volume': '145 cm3', 'Density of it all': '3.45 g/cm3'}, {}),       # 500/145
 ('Density, Mass, Volume', 'Volume=72; Density=9', {'Mass': '648 g'}, dict(unit='Volume=72; Density=9000 kg/m3; Mass=? g')),
 ('Pressure, Force, Area', 'Force=180; Pressure=187.5; Face: length=1.2', {'Area': '0.96 m2', 'Face: width': '0.8 m'}, dict(zero='Pressure', miss='Force=180')),
 ('Pressure, Force, Area', 'Force=60; Area=0.4', {'Pressure': '150 N/m2'}, {}),
 ('Population Density', 'Population=158460; Population density=278; And then=the same area; 2nd population=168720', {'2nd population density': '296 per km2'}, dict(zero='Population density', miss='Population=158460')),
 ('Population Density', 'Population=12000; Area=2.6', {'Population density': '4615.38 per km2'}, q('aqa-jun24-3H 9')),
 (RATE, 'Amount=416; Time=8; And then=another, same rate; 2nd amount=1534', {'2nd time': '29.5 min'}, dict(zero='Time', miss='Amount=416')),
 (RATE, 'Amount=16512; Rate=172 per h; And then=a 2nd; 2nd time=144 h; Total amount=29760', {'2nd rate': '92 per h'}, dict(paper='aqa-nov23-3H 6')),
 (RATE, 'Amount=30394.9 cm3; Rate=0.47 per min', {'Time': '64670 min'}, dict(work=['The rate is counted in cm'])),
 (RATE, 'Amount=? kg; Time=30 min; Rate=10.9 per s', {'Amount': '19620 kg'}, {}),
 ('Two Pressures, Ratios', 'area ratio: 1st=9; area ratio: 2nd=5; pressure ratio: 1st=7; pressure ratio: 2nd=8; 1st: force=18.9; 1st: area=0.45', {'2nd: force': '12 N'}, dict(miss='area ratio: 1st=9')),        # 42/7*8*.25
 ('Two Densities, Ratios', 'mass ratio: 1st=3; mass ratio: 2nd=4; volume ratio: 1st=2; volume ratio: 2nd=5', {'Ratio of the third': '15 : 8'}, dict(miss='mass ratio: 1st=3')),      # 3/2 : 4/5
 ('Two Speeds, Ratios', 'distance ratio: 1st=5; distance ratio: 2nd=6; time ratio: 1st=2; time ratio: 2nd=3', {'Ratio of the third': '5 : 4'}, dict(miss='distance ratio: 1st=5')),             # 5/2 : 6/3
 # --- Numbers and bounds
 ('Error Interval', 'Rounded value=7.3; Rounded to=2 s.f.', {'Lower bound (least)': '7.25', 'Upper bound': '7.35'}, q('edx-jun24-2H 9', work=['7.3499'], miss='Rounded value=7.3', bad='Rounded value=7.34; Rounded to=2 s.f.', zero='Rounded value')),
 ('Error Interval', 'Rounded value=4.7; Rounded to=1 d.p. cut off', {'Lower bound (least)': '4.7', 'Upper bound': '4.8'}, {}),
 ('Error Interval', 'Rounded value=350; Rounded to=10 (nearest)', {'Lower bound (least)': '345', 'Upper bound': '355'}, {}),
 ('Error Interval', 'Rounded value=100; Rounded to=1 s.f.', {'Lower bound (least)': '95', 'Upper bound': '150'}, {}),
 ('Bounds of a Formula', 'Formula=2a^2-b^2; a=65; a rounded=1 (nearest); b=30; b rounded=1 s.f.', {'Upper bound': '7955.5'}, q('aqa-jun23-2H 24', work=['2x65.5^{2}-25^{2}=7955.5'], miss='Formula=2a^2-b^2; a=65; a rounded=1 (nearest)')),
 ('Bounds of a Formula', 'Formula={p}/{q}; p=5.88e8; p rounded=3 s.f.; q=3.6e5; q rounded=2 s.f.', {'Lower bound': '1609.59'}, q('edx-jun24-3H 19', bad='Formula={p}/{q}; p=5; p rounded=1 s.f.; q=0; q rounded=1 (nearest)')),
 ('Bounds of a Formula', 'Formula=#{{2e}/{f}}; e=6.8; e rounded=1 d.p.; f=0.05; f rounded=1 s.f.', {'Upper bound': '17.4'}, q('edx-jun22-3H 16')),
 ('Bounds of a Formula', 'Formula=ab; a=2.4; a rounded=2 s.f.; b=2.9; b rounded=2 s.f.', {'Lower bound': '6.6975'}, q('aqa-jun22-2H 27')),
 ('Bounds of a Formula', 'Formula={d}/{t}; d=148; d rounded=3 s.f.; t=12.3; t rounded=1 d.p.', {'Upper bound': '12.1', 'Lower bound': '11.9', 'Suitable accuracy': '12 (2 s.f.)'}, {}),      # 148.5/12.25=12.12, 147.5/12.35=11.94
 ('Estimate by Rounding', 'Calculation={1}/{8.34^{{2}/{3}}*10.21}', {'Estimate': '0.025', 'The estimate is': 'too big'}, q('aqa-jun23-3H 11', miss='')),
 ('Estimate by Rounding', 'Calculation={61.2*4.87}/{0.21}', {'Estimate': '1500'}, {}),                                                      # 60*5/.2
 ('Standard Form', 'Number=9.7e6+2.45e7', {'Standard form': '3.42x107', 'Ordinary number': '34200000'}, dict(miss='', bad='Number={1}/{0}')),
 ('Standard Form', 'Number=7.4e-5', {'Ordinary number': '0.000074'}, {}),
 ('Fraction, Decimal, %', 'Fraction=1.25 %', {'Fraction': '1/80', 'Decimal': '0.0125'}, dict(miss='')),
 ('Fraction, Decimal, %', 'Fraction=0.36', {'Fraction': '9/25', 'Percentage': '36 %'}, {}),
 ('Put in Order', '', {'Smallest': '4.301 (row 3)', 'Biggest': '4.333333 (row 2)'}, dict(table=[['R', '4.31'], ['R', '13/3'], ['R', '4.301'], ['R', '4.33']], miss=[['R', '4']])),
 ('Put in Order', '', {'Smallest': '0.6 (row 3)', 'Biggest': '0.65 (row 2)'}, dict(table=[['R', '5/8'], ['P', '65'], ['R', '0.6']])),
 ('Recurring Decimal', 'Digits before=0.1; Digits that=23', {'Fraction': '61/495'}, q('edx-jun23-3H 20', work=['1000x=123.2323', '990x=122'], miss='Digits before=0.1', bad='Digits before=0.1; Digits that=0')),
 ('Recurring Decimal', 'Digits before=0; Digits that=7', {'Fraction': '7/9'}, {}),
 ('Recurring Decimal', 'Digits before=0.4; Digits that=18', {'Fraction': '23/55'}, {}),                                                      # 414/990
 ('Recurring Decimal', 'Digits that=036', {'Fraction': '4/111'}, {}),                                                                       # 36/999
 ('HCF and LCM, Primes', 'HCF=4056', {'The unknown prime a': '13', 'LCM': '316368'}, q('aqa-jun22-3H 26', table=[['2', '3', '4', ''], ['3', '1', '2', ''], ['', '3', '2', '']], bad='HCF=4057', miss='')),
 ('HCF and LCM, Primes', 'or 1st=63; 2nd number=105', {'HCF': '21', 'LCM': '315'}, {}),
 ('HCF and LCM, Primes', 'or 1st=30; 2nd number=24', {'LCM': '120'}, dict(paper='edx-nov23-3H 5', work=['120¹30=4', '120¹24=5'])),
 ('HCF and LCM, Primes', 'or 1st=200', {'In primes': '23x52'}, {}),
 ('Product Rule Counting', '1st=16; 2nd=5; 3rd=3', {'Number of ways': '240'}, dict(miss='')),
 ('Product Rule Counting', 'Each=same kind, no; How many to=5; How many are=4', {'Number of ways': '120'}, dict(bad='Each=same kind, no; How many to=3; How many are=4')),
 ('Product Rule Counting', 'Each=same kind, r; How many to=5; How many are=3; Not allowed=5*4', {'Number of ways': '105'}, dict(paper='aqa-nov23-2H 29', work=['125-20=105'], bad='Each=same kind, r; How many to=5; How many are=3; Not allowed=126')),
 ('Product Rule Counting', '1st: how=3; 2nd: how=4; Not allowed=2', {'Number of ways': '10'}, {}),
 ('Product Rule Counting', 'Each=a pair; How many to=20', {'Number of ways': '190'}, {}),
 ('Powers of One Base', 'Base=10; Top: power=360; Bottom: power=150; Bottom, times=90; Then all=square', {'As one power': '1060'}, q('edx-jun22-3H 9', miss='Base=10')),
 ('Powers of One Base', 'Base=12; Top: power=50; Then all=to the; Power outside=2', {'As one power': '12100'}, {}),
 ('Powers of One Base', 'Base=2; Top: power=7; Top, times=5; Bottom: power=9', {'As one power': '23', 'Its value': '8'}, {}),
 ('Convert Units', 'Kind=Area; Area=300 cm2', {'in m2': '0.03 m2'}, dict(miss='Kind=Area')),
 ('Convert Units', 'Kind=Volume; Volume=2.5', {'in cm3': '2500000 cm3', 'in litres': '2500 litres'}, {}),
 ('Convert Units', 'Kind=Speed; Speed=54', {'in m/s': '15 m/s'}, {}),
 # --- An independent checker's hunt, December 2026: each failed before (worked by hand)
 (RATE, 'Amount=1.5 litres; Time=20 s; And then=another, same rate; 2nd amount=6000 ml', {'2nd time': '1.33 min', '2nd: that is': '1 min 20 s'}, dict(work=['6000 ml=6 litres'])),     # 4*20 s
 (RATE, 'Amount=1.5 litres; Time=20 s; And then=a 2nd; 2nd amount=500 ml; 2nd time=10 s', {'Total amount': '2 litres', 'Rate of it all': '4 litres per min'}, {}),
 (RATE, 'Amount=2 m3; Time=40 min; And then=another, same rate; 2nd amount=500 litres', {'2nd time': '10 min'}, {}),
 (RATE, 'Amount=3 kg; Time=1 h; And then=another, same time; 2nd amount=500 g', {'2nd rate': '0.00833 kg per min'}, dict(bad='Amount=3 kg; Time=1 h; And then=another, same time; 2nd amount=500 ml')),
 (RATE, 'Amount=750 g; Time=5 min; And then=another, same rate; 2nd amount=1.2 kg', {'2nd time': '8 min'}, {}),
 ('Recurring Decimal', 'Digits before=0.2; Digits that=7', {'Fraction': '5/18'}, dict(bad='Digits before=2; Digits that=7')),
 ('Recurring Decimal', 'Digits before=0; Digits that=81', {'Fraction': '9/11'}, dict(work=['For 0.081... type 0.0'])),
 ('Recurring Decimal', 'Digits before=0.0; Digits that=81', {'Fraction': '9/110'}, dict(bad='Digits before=04; Digits that=5')),
 ('Standard Form', 'Number=4783000; Rounded=2', {'Standard form': '4.8x106'}, dict(work=['To 2 s.f.: 4783000 becomes 4800000'])),
 ('Ratio, Price, Total', 'Price of=30.60', {'1st: how many': '30', '2nd: how many': '18', '3rd: how many': '12'}, dict(table=[['5', '', '0.1', ''], ['3', '', '0.2', ''], ['2', '', '2', '']], work=['{30.6}/{5.1}=6'])),
 ('Percentage Change', 'Original=1250; Percentage=0.05', {'Amount added': '0.63'}, dict(work=['Type 5 for 5 %'])),
 ('Percentage of Amount', 'Whole=0.8; Percentage=0.05', {'Part': '4x10-4'}, dict(work=['Type 5 for 5 %'])),
 ('Percentage Change', 'It is=A decrease; Original=1.15; Percentage=10', {'New amount': '1.04'}, dict(work=['they are 1.035 and 0.115'])),
 (REP, 'Find=Percentage; Start=6000; End=7049.4', {'Increase each year': '4.11 %'}, dict(table=[['R', '', '4', '']], work=['Only if it must be at least 7049.4: 4.2 %'])),
 ('Powers of One Base', 'Base=5; Top: power=7; Top, times=-3; Bottom: power=2', {'As one power': '52'}, dict(work=['7+(-3)'])),
 ('Income Tax', 'Salary=30000; Tax: 0=12570; Tax: %=0.2', {'Tax paid': '34.86'}, dict(work=['Type 20 for 20 %'])),
 ('Share in a Ratio', 'Ratio: 1st=1; 2nd part=3; Only %=0.2; That amount=1000', {'1st share': '0.50'}, dict(work=['Type 20 for 20 %'])),
 ('Best Buy', '', {'Best buy (least for 1)': 'A'}, dict(table=[['4.80', '6', '0.25', ''], ['3.90', '6', '', '']], work=['% off taken as 25 %', '4.8x0.75=3.6'])),
 # --- November 2022
 ('Bounds of a Formula', 'Formula={d}/{t}; d=10.6 km; d rounded=0.1 (nearest); t=1908 s; t rounded=1 (nearest); Answer in=km/h', {'Upper bound': '20.1 km/h', 'Lower bound': '19.9 km/h', 'Suitable accuracy': '20 km/h (2 s.f.)'},
  dict(work=['{10.65}/{0.5298611}'], miss='Formula={d}/{t}; d=10.6 km; d rounded=0.1 (nearest); t=1908 s; t rounded=1 (nearest)',
       bad='Formula={d}/{t}; d=10.6 km; d rounded=0.1 (nearest); t=1908 s; t rounded=1 (nearest); Answer in=g/cm3')),
 ('Bounds of a Formula', 'Formula={d}/{t}; d=10.6; d rounded=0.1 (nearest); t=1908; t rounded=1 (nearest)', {'Lower bound': '0.00553'}, dict(work=['The answer is in the units you typed'])),
 ('Bounds of a Formula', 'Formula={m}/{v}; m=2.4 kg; m rounded=1 d.p.; v=310 cm3; v rounded=2 s.f.; Answer in=g/cm3', {'Upper bound': '8.03 g/cm3', 'Lower bound': '7.46 g/cm3'}, {}),       # 2450/305, 2350/315
 ('Bounds of a Formula', 'Formula={1}/{2}absin(c); a=7.3; a rounded=0.1 (nearest); b=13.7; b rounded=0.1 (nearest); c=110; c rounded=1 (nearest)', {'Upper bound': '47.6', 'Lower bound': '46.3'},
  dict(work=['c upper', 'sin(110.5)'], bad='Formula={1}/{2}absin(c); a=7.3; a rounded=0.1 (nearest); b=13.7; b rounded=0.1 (nearest); c=90; c rounded=1 (nearest)')),
 ('Error Interval', 'Rounded value=1.2; Rounded to=2 first digits', {'Lower bound (least)': '1.2', 'Upper bound': '1.3'}, dict(miss='Rounded value=1.2; Rounded to=2')),
 ('Error Interval', 'Rounded value=347; Rounded to=3 first digits', {'Lower bound (least)': '347', 'Upper bound': '348'}, {}),
 ('Error Interval', 'Rounded value=3; Rounded to=1 (nearest); The value=its cube root', {'Number n': '15.625 ≤ n < 42.875', 'Whole numbers': '16 to 42'}, dict(work=['cube both ends'])),
 ('Error Interval', 'Rounded value=5; Rounded to=1 (nearest); The value=its square root', {'Whole numbers': '21 to 30'}, {}),       # 20.25, 30.25
 (REP, 'Find=How many; End=2; A rate=the multiplier', {'Years': '6'}, dict(table=[['R', '1.13', '', '']], work=['Increase of 13 %'])),
 (REP, 'Start=800; A rate=the multiplier', {'End value': '526.80'}, dict(table=[['R', '0.87', '3', '']], work=['Decrease of 13 %'])),
 (REP, 'Start=2000; A rate=a percentage', {'End value': '2060.45'}, dict(table=[['R', '1.5', '2', '']])),
 ('Percentage of Amount', 'Whole=24000; Percentage=42; Another=48', {'Part': '10080', 'The other part': '11520', 'Difference': '1440'}, {}),
 ('Combine Two Ratios', '1st total=2', {'a : b : c : d': '8 : 12 : 3 : 7'}, dict(table=[['2', '3', '', ''], ['', '', '3', '7']], work=['a+b=5 parts, c+d=10 parts'])),       # 20=2x10
 ('Combine Two Ratios', '1st total=3', {'a : b : c : d': '12 : 6 : 1 : 5'}, dict(table=[['2', '1', '', ''], ['', '', '1', '5']])),       # 18=3x6
 ('Best Buy', 'How many=8', {'Cheapest': 'B', 'B costs': '18.48', 'A costs': '19.12', 'C costs': '19.00'}, dict(paper='aqa-nov23-2H 5', table=[['2.39', '1', '', ''], ['3.08*1.5', '2', '', ''], ['11.40', '4', '1/6', '']], work=['2nd half price is price', '% off taken as 16.66667 %'])),
 ('Best Buy', 'How many=53', {'Packs needed': '4', 'Total cost': '34'}, dict(table=[['8.5', '14', '', '']], work=['=3.785714, so 4 packs', '4x8.5=34'])),
 ('Best Buy', 'How many=42', {'Packs needed': '3'}, dict(table=[['', '14', '', '']])),
 ('Product Rule Counting', '1st: how=7; 2nd: how=5', {'Number of ways': '35'}, dict(work=['Work out each case, then add them'])),
 # --- The hunt after gcse-fix2: a filled-in value is used, checked or refused; the end that is in an interval; the mile said
 (REP, 'Start value=500; A rate like=the multiplier', {'End value': '80', 'Decrease in total': '420'}, dict(table=[['P', '0.4', '2']], work=['500x0.4^{2}=80'], bad=[['P', '1.13', '2']])),
 (REP, 'Start value=500; A rate like=the multiplier', {'End value': '3125'}, dict(table=[['R', '2.5', '2']], work=['500x2.5^{2}=3125'], bad=[['R', '20', '2']])),
 (REP, 'Start value=800; A rate like=the multiplier', {'End value': '1296'}, dict(table=[['R', '3', '1'], ['P', '0.54', '1']])),
 (REP, 'Find=How many; Start=500; End=600', {'Years': '5'}, dict(table=[['R', '4', '7']], work=['Not used: the years in the last row'])),
 ('Best Buy', 'How many=20', {'B: price': '8', 'Cheapest': 'B', 'A costs': '42', 'B costs': '40', 'Difference': '2'}, dict(table=[['6', '3', '', ''], ['', '4', '', '']], work=['5x8=40'])),
 ('Best Buy', 'How many=20', {'B: for how many': '2', 'B costs': '40', 'Difference': '2'}, dict(table=[['6', '3', '', ''], ['4', '', '', '']], work=['10x4=40'])),
 ('Best Buy', 'How many=20', {'A: packs needed': '7', 'B: packs needed': '5'}, dict(table=[['', '3', '', ''], ['', '4', '', '']], bad=[['', '3', '', ''], ['5', '4', '', '']])),
 ('Error Interval', 'Rounded value=-3.4; Rounded to=1 d.p. cut off', {'Error interval': '-3.5 < x ≤ -3.4'}, dict(work=['from -3.5 up to -3.5+0.1', '-3.4 is in it, -3.5 is not'])),
 ('Error Interval', 'Rounded value=-7; Rounded to=1 (nearest)', {'Error interval': '-7.5 ≤ x < -6.5'}, {}),
 (SDT, 'Distance=258 miles; Time=12 min; Speed= m/s', {'Speed': '573.33 m/s'}, dict(work=['Used 1 mile=1.6 km'])),
 ('HCF and LCM, Primes', 'or 1st=63; 2nd number=105; HCF, if given=21', {'HCF': '21', 'LCM': '315'}, dict(bad='or 1st=63; 2nd number=105; HCF, if given=7')),
 ('Ratio, Price, Total', '', {'How many altogether': '50', 'Price of everything': '1.90'}, dict(table=[['2', '20', '0.02', ''], ['3', '30', '0.05', '']], bad=[['2', '20', '0.02', ''], ['3', '31', '0.05', '']])),
# --- the second hunt by hand (sit/hunt-gcse2): F1, F3 to F5
 ('Best Buy', 'How many=7', {'Cheapest': 'A', 'A costs': '10', 'B costs': '11.20'}, dict(table=[['2*2', '3', '', ''], ['1.6', '1', '', '']], work=['2x4+1x2=10', 'an offer, 1 alone is 2'])),
 ('Best Buy', 'How many=10', {'Cheapest': 'A', 'A costs': '14'}, dict(table=[['2*2', '3', '', ''], ['1.5', '1', '', '']])),
 ('Best Buy', 'How many=5', {'Total cost': '8'}, dict(table=[['2*1.5', '2', '', '']])),                       # 2 x 3 + 2
 ('Best Buy', 'How many=5', {'Total cost': '8'}, dict(table=[['2+1', '2', '', '']])),
 ('Best Buy', 'How many=5', {'Total cost': '6.40'}, dict(table=[['3*1.6', '4', '', '']], bad=[['3*2', '4', '', '']])),                         # 4 for 3, typed 3 times 2
 ('Best Buy', 'How many=7', {'Total cost': '12.50'}, dict(table=[['2.5*2+0', '3', '', '']], bad=[['2.5*2', '3', '', '']])),     # 2 x 5 + 2.5; without +0 the price may be 2
 ('Best Buy', 'How many=7', {'Packs needed': '3', 'Total cost': '12'}, dict(table=[['4', '3', '', '']])),
 (RATE, 'Amount=2 m3; Time=? s; Rate=5 per s; Rate is=litres', {'Time': '400 s'}, dict(work=['=2000 litres'])),
 (RATE, 'Amount=9000 cm3; Time=? min; Rate=3 per min; Rate is=litres', {'Time': '3 min'}, {}),
 (RATE, 'Amount=6 kg; Time=? min; Rate=200 per min; Rate is=g', {'Time': '30 min'}, {}),
 ('Percentage Change', 'It is=A dec; Original=60; Percentage=1/6', {'New amount': '50'}, dict(work=['taken as 16.66667 %'])),
 ('Percentage of Amount', 'Whole=60; Percentage=1/6', {'Part': '10'}, {}),
 (REP, 'Start=600', {'End value': '416.67'}, dict(table=[['D', '1/6', '2', '']], work=['taken as 16.66667 %'])),
 (REP, 'Start=600', {'End value': '150'}, dict(table=[['D', '3/4', '1', '']])),
]
