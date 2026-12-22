"""Chemistry's cases for scitest.py. One tuple a case:
    (form, values, what must be in the result {answer: 'as shown'}, more)
values: 'Field=value unit; ...' with a field's first letters; more: table=, work=[lines the working must have], zero=/miss=/bad=
(a field, or a whole other list of values) that must give a message and no number, unit=(values in other units: same answer).
Expected values are from mark schemes or worked by hand (the arithmetic is beside them), never from the forms."""
SUBJECT = 'Chemistry'
R, P = 'R', 'P'
CASES = [
 # --- Amount of Substance
 ('Moles', 'Mass=5.30; Mr=Na2CO3; Volume of solution=250', {'Moles': '0.0500 mol', 'Concentration': '0.200 mol dm-3', 'Conc. in g dm-3': '21.2 g dm-3'},     # 5.30/106.0
  dict(unit='Mass=5300 mg; Mr=106.0; Volume of solution=0.250 dm3', zero='Mass', miss='Mass=5.30', bad='Mass=-5.30; Mr=106')),
 ('Moles', 'Number of particles=3.01e23; Mr=O2', {'Moles': '0.500 mol', 'Mass': '16.0 g'}, {}),
 ('Reacting Masses, Yield', 'Mass of reactant=10.0; Mr of reactant=CaCO3; Mr of product=CaO; Mass of product=4.20',
  {'Percentage yield': '74.9 %'}, dict(work=['Theoretical mass'], unit='Mass of reactant=0.0100 kg; Mr of reactant=CaCO3; Mr of product=CaO; Mass of product=4200 mg',
   zero='Mass of reactant', miss='Mass of reactant=10.0', bad='Mass of reactant=10.0; Mr of reactant=CaCO3; Mr of product=CaO; Mass of product=9.00')),      # 10/100.1*56.1=5.604; 4.20/5.604
 ('Limiting Reactant', 'Mass of A=28.0; Mr of A=N2; Mass of B=3.00; Mr of B=H2; B in=3; Product in=2; Mr of product=NH3',
  {'In excess': 'A', 'Mass of product': '17.0 g'}, dict(unit='Mass of A=0.0280 kg; Mr of A=N2; Moles of B=1.50; B in=3; Product in=2; Mr of product=17.0', zero='Mass of A', miss='Mass of A=28.0; Mr of A=N2')),
 ('Titration', 'Conc. in burette=0.100; Titre=24.50; Volume of sample=25.0', {'Conc. of sample': '0.0980 mol dm-3'},
  dict(unit='Conc. in burette=100 mmol dm-3; Titre=0.02450 dm3; Volume of sample=0.0250 dm3', zero='Titre', miss='Titre=24.50')),
 ('Titration', 'Conc. in burette=0.100; Titre=20.0; Equations=Two; Burette in equation=2; Volume of sample=25.0; Made up to=250; Volume diluted=10.0',
  {'Conc. before dilution': '1.00 mol dm-3'}, dict(work=['Moles of link'])),        # 2.00e-3/2*10/0.0100
 ('Mean Titre', '', {'Mean titre': '25.15 cm3'}, dict(table=[['25.80', '0.20', ''], ['25.20', '0.10', ''], ['', '', '25.20']], zero=[['0', '0', ''], ['25.1', '0', '']], miss=[['25.80', '0.20', '']], bad=[['', '', '25.00'], ['', '', '26.00']])),
 ('Dilution', 'Conc. before=2.00; Volume before=10.0; Total volume=250', {'Conc. after': '0.0800 mol dm-3', 'Water added': '240 cm3'},
  dict(unit='Conc. before=2000 mmol dm-3; Volume before=0.0100 dm3; Total volume=250', zero='Volume before', miss='Conc. before=2.00', bad='Conc. before=2.00; Volume before=300; Total volume=250')),
 ('Ideal Gas pV=nRT', 'Pressure=100; Temperature=25 \xb0C; Moles of gas=0.0500', {'Volume of gas': '1.24 dm3'},         # 0.05*8.31*298/1e5 = 1.238e-3
  dict(unit='Pressure=100000 Pa; Temperature=298 K; Moles of gas=0.0500', zero='Pressure', miss='Pressure=100; Temperature=298', bad='Pressure=100; Temperature=-300; Moles of gas=0.0500')),
 ('Ideal Gas pV=nRT', 'Pressure=101; Volume of gas=85.0 cm3; Temperature=373 K; Mass of gas=0.200', {'Mr of gas': '72.2'}, {}),   # n=101000*85e-6/(8.31*373)=2.7697e-3
 ('Gas Volume (24 dm3)', 'Volume of gas=6.00; Mr of gas=CO2', {'Moles of gas': '0.250 mol', 'Mass of gas': '11.0 g'},
  dict(unit='Volume of gas=6000 cm3; Mr of gas=44.0', zero='Volume of gas', miss='Mr of gas=CO2')),
 ('Empirical Formula', 'Mr=180', {'Empirical formula': 'CH2O', 'Molecular formula': 'C6H12O6'},
  dict(table=[['C', '40.0'], ['H', '6.7'], ['O', '']], zero=[['C', '0'], ['H', '6.7']], miss=[['C', '40.0']], bad=[['C', '80'], ['H', '30'], ['O', '']])),
 ('Empirical Formula', '', {'Empirical formula': 'Fe2O3'}, dict(table=[['Fe', '11.16'], ['O', '4.80']])),             # .2 : .3
 ('Empirical Formula', '', {'x in salt.xH2O': '5.0', 'Formula': 'CuSO4.5H2O'}, dict(table=[['CuSO4', '1.60'], ['H2O', '0.90']])),      # .0500/.01003
 ('Molecular Formula', 'Empirical=CH2O; Mr, or=61; The value=m/z of MH', {'Molecular formula': 'C2H4O2'}, dict(zero='Mr, or', miss='Mr, or=61', bad='Empirical=CH2O; Mr, or=100')),
 ('Mr from a Formula', 'Formula=CuSO4.5H2O', {'Mr': '249.6', '% of Cu by mass': '25.4 %'}, dict(miss='', bad='Formula=0')),           # 63.5+32.1+64.0+90.0
 ('Atom Economy', 'Mr of the product=Fe; Product in=2; Mr of reactant 1=Fe2O3; Mr of reactant 2=CO; 2 in=3', {'Atom economy': '45.8 %'},      # 111.6/243.6
  dict(zero='Mr of the product', miss='Mr of the product=Fe', bad='Mr of the product=300; Mr of reactant 1=Fe2O3')),
 ('Balance an Equation', '', {'MnO4-': '1', 'H+': '8', 'Fe2+': '5', 'Mn2+': '1', 'H2O': '4', 'Fe3+': '5'},
  dict(table=[[R, 'MnO4^-'], [R, 'H^+'], [R, 'Fe^2+'], [P, 'Mn^2+'], [P, 'H2O'], [P, 'Fe^3+']], miss=[[R, 'H2'], [R, 'O2']], bad=[[R, 'H2'], [P, 'O2']])),
 ('Balance an Equation', '', {'C3H8': '1', 'O2': '5', 'CO2': '3', 'H2O': '4'}, dict(table=[[R, 'C3H8'], [R, 'O2'], [P, 'CO2'], [P, 'H2O']])),
 ('Balance an Equation', '', {'Cr2O72-': '1', 'H+': '14', 'e-': '6', 'Cr3+': '2', 'H2O': '7'}, dict(table=[[R, 'Cr2O7^2-'], [R, 'H^+'], [R, 'e'], [P, 'Cr^3+'], [P, 'H2O']])),
 ('Percentage Uncertainty', 'Uncertainty each time=0.05; Value measured=25.0', {'Percentage uncertainty': '0.40 %'}, dict(zero='Value measured', miss='Value measured=25.0')),
 # --- Atomic Structure
 ('Relative Atomic Mass', '', {'Relative atomic mass': '24.3'}, dict(table=[['24', '78.6'], ['25', '10.1'], ['26', '11.3']], zero=[['24', '0'], ['25', '0']], miss=[['24', '78.6']], bad=[['24', '-3'], ['25', '10']])),     # 24.327
 ('Relative Atomic Mass', 'Relative atomic mass=35.5; Abundances=Percent', {'Abundance of 35': '75 %', 'Abundance of 37': '25 %'}, dict(table=[['35', ''], ['37', '']])),
 ('Relative Atomic Mass', 'Relative atomic mass=10.8', {'Relative isotopic mass': '11'}, dict(table=[['10', '20'], ['', '80']])),       # (1080-200)/80
 ('Time of Flight', 'Mr=24.0; Kinetic energy=1.00e-16; Length=1.50', {'Time of flight': '2.12x10-5 s'},      # m=24/6.022e26=3.9854e-26; v=sqrt(2E/m)=70840
  dict(unit='Mr=24.0; Kinetic energy=1.00e-16; Length=150 cm', zero='Kinetic energy', miss='Length=1.50')),
 ('Protons and Electrons', 'Atomic=20; Mass number=40; Charge=2', {'Protons': '20', 'Neutrons': '20', 'Electrons': '18'}, dict(zero='Atomic', miss='Mass number=40', bad='Atomic=20; Mass number=10')),
 ('Precise Mr', 'Precise Mr=60.0216', {'Molecular formula': 'C2H4O2'}, dict(zero='Precise Mr', miss='', bad='Precise Mr=60.02')),           # 24+4*1.00794+31.9898
 # --- Energetics
 ('Calorimetry q=mcDT', 'Mass heated=50.0; Change=13.0; Mass that=0.460; Mr=C2H5OH', {'Heat gained': '2.72 kJ', 'Enthalpy change': '-272 kJ mol-1'},       # 50*4.18*13=2717 J; /0.0100
  dict(unit='Mass heated=0.0500 kg; Temperature at start=20.0; Temperature at end=33.0; Mass that=0.460; Mr=46.0', zero='Mass heated', miss='Mass heated=50.0')),
 ('Calorimetry q=mcDT', 'What=A cal; Heat capacity=5.40; Change=3.00; Moles=0.00500', {'Heat gained': '16.2 kJ', 'Enthalpy change': '-3240 kJ mol-1'}, {}),
 ('Hess: Formation Data', '', {'DH of the reaction': '-891 kJ mol-1'}, dict(table=[[R, '1', '-75'], [R, '2', '0'], [P, '1', '-394'], [P, '2', '-286']], miss=[[R, '1', ''], [P, '1', '-394']], bad=[[R, '-1', '-75'], [P, '1', '-394']], zero=[[R, '0', '-75'], [P, '1', '-394']])),
 ('Hess: Combustion Data', '', {'DH of the reaction': '-76 kJ mol-1'}, dict(table=[[R, '1', '-394'], [R, '2', '-286'], [P, '1', '-890']], miss=[[R, '1', ''], [P, '1', '-394']])),
 ('Hess: Formation Data', 'DH=-891', {'DfH': '-75 kJ mol-1'}, dict(table=[[R, '1', ''], [P, '1', '-394'], [P, '2', '-286']])),
 ('Bond Enthalpies', '', {'DH of the reaction': '-184 kJ mol-1'}, dict(table=[[R, '1', '436'], [R, '1', '242'], [P, '2', '431']], miss=[[R, '1', ''], [P, '2', '431']], bad=[[R, '1', '-436'], [P, '2', '431']])),
 ('Bond Enthalpies', 'DH=-184', {'Bond enthalpy': '431 kJ mol-1'}, dict(table=[[R, '1', '436'], [R, '1', '242'], [P, '2', '']])),
 ('Born-Haber Cycle', 'DH of formation=-411; Atomisation of metal=107; 1st ion=496; Atomisation non=121; 1st elec=-349', {'Lattice enthalpy': '-786 kJ mol-1'}, dict(miss='DH of formation=-411')),
 ('Born-Haber Cycle', 'DH of formation=-641; Atomisation of metal=150; 1st ion=736; 2nd ion=1450; Atomisation non=121; 1st elec=-364; Non-metal ions=2; Lattice enthalpy of=diss', {'Lattice enthalpy': '2491 kJ mol-1'}, {}),
 ('Enthalpy of Solution', 'Lattice enthalpy of=diss; Lattice enthalpy=790; Hydration, + ion=-406; Hydration, - ion=-364', {'DH of solution': '20 kJ mol-1'}, dict(miss='Lattice enthalpy=790')),
 ('Entropy Change', '', {'DS of the reaction': '-199 J K-1 mol-1'}, dict(table=[[R, '1', '192'], [R, '3', '131'], [P, '2', '193']], miss=[[R, '1', '192'], [P, '2', '']], bad=[[R, '1', '-192'], [P, '2', '193']])),
 ('Gibbs Free Energy', 'Enthalpy change=178; Entropy change=161; Temperature=298', {'Gibbs change DG': '130 kJ mol-1'}, dict(unit='Enthalpy change=178000 J mol-1; Entropy change=0.161 kJ K-1 mol-1; Temperature=25 \xb0C', miss='Enthalpy change=178', zero='Temperature')),      # 178-47.98
 ('Gibbs Free Energy', 'Find=T where; Enthalpy change=178; Entropy change=161', {'Temperature': '1110 K'}, dict(bad='Find=T where; Enthalpy change=178; Entropy change=-161')),       # 1105.6
 ('Gibbs from a Table', 'Temperature=298', {'DG': '130 kJ mol-1', 'DH': '178 kJ mol-1', 'DS': '161 J K-1 mol-1'}, dict(table=[[R, '1', '-1207', '93'], [P, '1', '-635', '40'], [P, '1', '-394', '214']], miss=[[R, '1', '-1207', '93'], [P, '1', '-635', '']])),
 ('DG Against T Graph', 'T at point 1=300; DG at point 1=130; T at point 2=700; DG at point 2=66', {'DH (the intercept)': '178 kJ mol-1', 'DS (minus gradient)': '160 J K-1 mol-1'}, dict(miss='T at point 1=300; DG at point 1=130', bad='T at point 1=300; DG at point 1=130; T at point 2=300; DG at point 2=66')),
 # --- Kinetics
 ('Rate Equation', 'Rate=3.60e-3; Concentration of A=0.200; Concentration of B=0.300 mol dm-3', {}, dict(skip=1)),
 ('Rate Equation', 'Rate=3.60e-3; Concentration of A=0.200; Order for B=2; Concentration of B=0.300', {'Rate constant k': '0.200 mol-2 dm6 s-1'}, dict(unit='Rate=3.60e-3; Concentration of A=200 mmol dm-3; Order for B=2; Concentration of B=0.300', zero='Rate', miss='Rate=3.60e-3')),
 ('Rate Equation', 'Rate=3.60e-3; Rate constant=0.200; Concentration of A=0.200; Order for B=2', {'Concentration of B': '0.300 mol dm-3'}, {}),
 ('Orders from Rates', '', {'Order for A': '1', 'Order for B': '2', 'Rate constant k': '0.20 mol-2 dm6 s-1', 'Rate in experiment 4': '1.6x10-3 mol dm-3 s-1'},
  dict(table=[['0.10', '0.10', '', '2.0e-4'], ['0.20', '0.10', '', '4.0e-4'], ['0.10', '0.20', '', '8.0e-4'], ['0.20', '0.20', '', '']], zero=[['0', '0.1', '', '2e-4'], ['0.2', '0.1', '', '4e-4']], miss=[['0.10', '0.10', '', '2.0e-4'], ['0.20', '0.10', '', '4.0e-4']], bad=[['0.10', '', '', '2.0e-4'], ['0.20', '', '', '1.0e-4']])),
 ('Rate from a Graph', 'Time at point 1=0; Value at point 1=0.80; Time at point 2=40; Value at point 2=0.20', {'Gradient of tangent': '-0.015', 'Rate': '0.015 s-1'}, dict(miss='Time at point 1=0; Value at point 1=0.80', bad='Time at point 1=40; Value at point 1=0.80; Time at point 2=40; Value at point 2=0.20')),
 ('Arrhenius Equation', 'Arrhenius=1.00e13; Activation=90.0; Temperature=300', {'Rate constant k': '2.10x10-3 s-1'}, dict(unit='Arrhenius=1.00e13; Activation=90000 J mol-1; Temperature=27 \xb0C', zero='Arrhenius', miss='Arrhenius=1.00e13')),      # e^-36.101=2.0966e-16
 ('Arrhenius: Two k', 'k at temperature 1=1.00e-3; Temperature 1=300; k at temperature 2=4.00e-3; Temperature 2=320', {'Activation energy Ea': '55.3 kJ mol-1'}, dict(zero='k at temperature 1', miss='k at temperature 1=1.00e-3', bad='k at temperature 1=1.00e-3; Temperature 1=300; k at temperature 2=4.00e-3; Temperature 2=300')),   # 8.31*ln4/(1/300-1/320)
 ('ln k Graph: Gradient', 'Gradient=-12000; Intercept=30.0', {'Activation energy Ea': '99.7 kJ mol-1', 'Arrhenius constant A': '1.07x1013 s-1'}, dict(miss='', bad='Gradient=12000')),       # 12000*8.31=99720; e^30=1.0686e13
 ('ln k Graph: Data', '', {'Activation energy Ea': '55.3 kJ mol-1'}, dict(table=[['300', '1.00e-3'], ['320', '4.00e-3']], miss=[['300', '1.00e-3']], zero=[['300', '0'], ['320', '4e-3']], bad=[['300', '4e-3'], ['320', '1e-3']])),
 # --- Equilibria
 ('Kc', 'Volume=2.00', {'Kc': '0.429'}, dict(table=[['1', '2.00', ''], ['1', '3.00', ''], ['2', '', '1.20']], unit='Volume=2000 cm3', miss=[['1', '2.00', ''], ['1', '3.00', '']], bad=[['1', '0.50', ''], ['1', '3.00', ''], ['2', '', '1.20']])),    # .6^2/(.7*1.2)
 ('Kc', 'Volume=10.0; Kc=0.0400', {}, dict(skip=1)),
 ('Kc', 'Volume=2.00; Kc=4.00', {'Moles of D': '3.00 mol'}, dict(table=[['1', '', '1.00'], ['1', '', '1.50'], ['1', '', '2.00'], ['1', '', '']])),       # 4*1*1.5/2
 ('Kc', 'Volume=1.00; Kc=4.00', {'Concentration of C': '0.667 mol dm-3'}, dict(table=[['1', '1.00', ''], ['1', '1.00', ''], ['1', '', ''], ['1', '', '']])),       # x/(1-x)=2
 ('Kp', 'Total pressure=150', {'Partial pressure of A': '50.0 kPa', 'Kp': '200 kPa'}, dict(table=[['1', '', '0.500'], ['', '', ''], ['2', '', '1.00']], miss=[['1', '', '0.500']])),        # 100^2/50
 ('Kp', 'Total pressure=150', {'Kp': '200 kPa'}, dict(table=[['1', '1.00', '0.500'], ['', '', ''], ['2', '', '']])),
 ('K of Another Equation', 'K given=4.00e4; Its unit=Pa; The new=rev; with its numbers=0.5', {'New K': '5.00x10-3 Pa-1/2'}, dict(zero='K given', miss='')),
 # --- Acids and Bases
 ('pH and [H+]', 'pH=2.00', {'[H+]': '0.0100 mol dm-3', '[OH-]': '1.00x10-12 mol dm-3'}, dict(miss='')),
 ('pH and [H+]', '[H+]=0', {}, dict(skip=1)),
 ('pH of a Strong Acid', 'Concentration of acid=0.0500; H+ per acid=2', {'pH': '1.00'}, dict(unit='Concentration of acid=50.0 mmol dm-3; H+ per acid=2', zero='Concentration of acid', miss='')),
 ('pH of a Strong Acid', 'Conc. before=2.00; Volume before=10.0; Total=250', {'Concentration of acid': '0.0800 mol dm-3', 'pH': '1.10'}, {}),
 ('pH of a Strong Base', 'Concentration of base=0.0500', {'pH': '12.70'}, dict(zero='Concentration of base', miss='')),       # 1e-14/0.05=2e-13
 ('Kw of Pure Water', 'Kw=2.92e-14', {'pH': '6.77'}, dict(zero='Kw', miss='')),
 ('Weak Acid: Ka, pH', 'Ka=1.74e-5; Concentration [HA]=0.100', {'pH': '2.88'}, dict(zero='Ka', miss='Concentration [HA]=0.100', unit='pKa=4.75945; Concentration [HA]=100 mmol dm-3')),      # sqrt(1.74e-6)=1.319e-3
 ('Weak Acid: Ka, pH', 'Concentration [HA]=0.150; pH=2.80', {'Ka': '1.67x10-5 mol dm-3'}, {}),         # (1.585e-3)^2/.150
 ('Weak Acid: Ka, pH', 'Ka=1.0e-2; Concentration [HA]=0.0500', {'pH': '1.75'}, {}),         # H2+0.01H-0.0005=0: 0.01791, -log 1.747
 ('Buffer', 'Ka=1.74e-5; Conc. of weak acid=0.200; Volume of acid=50.0; Conc. of salt=0.100; Volume of salt=50.0', {'pH': '4.46'}, dict(zero='Ka', miss='Conc. of weak acid=0.200')),
 ('Buffer', 'Ka=1.74e-5; Moles of weak acid=0.0500; Conc. of alkali=0.500; Its volume=40.0', {'pH': '4.58'}, dict(bad='Ka=1.74e-5; Moles of weak acid=0.0100; Conc. of alkali=0.500; Its volume=40.0')),       # .03/.02
 ('Buffer', 'Ka=1.74e-5; Moles of weak acid=0.100; Mr of salt=82.0; pH=5.00', {'Mass of salt': '14.3 g'}, {}),       # .1*1.74*82
 ('Strong Acid + Base', 'Conc. of strong acid=0.100; Volume of acid=25.0; Conc. of strong base=0.100; Volume of base=20.0', {'pH': '1.95'}, dict(zero='Conc. of strong acid', miss='Conc. of strong acid=0.100')),      # 5e-4/.045
 ('Strong Acid + Base', 'Conc. of strong acid=0.100; Volume of acid=20.0; Conc. of strong base=0.100; Volume of base=25.0', {'pH': '12.05'}, {}),
 ('Titration Curve', 'Acid=Weak; Conc. of acid=0.100; Volume of acid=25.0; Ka=1.74e-5; Conc. of base=0.125', {'Volume at equivalence': '20.0 cm3', 'pH at half-equivalence': '4.76', 'pH at the start': '2.88'}, dict(zero='Conc. of acid', miss='Acid=Weak; Conc. of acid=0.100')),
 # --- Redox and Cells
 ('Cell EMF', 'E of right=0.34; E of left=-0.76', {'EMF of the cell': '1.10 V'}, dict(miss='E of right=0.34')),
 ('Oxidation State', 'Formula=KMnO4', {'Oxidation state of Mn': '+7', 'Oxidation state of K': '+1', 'Oxidation state of O': '-2'}, dict(miss='')),
 ('Oxidation State', 'Formula=Cr2O7^2-', {'Oxidation state of Cr': '+6'}, {}),
 ('Oxidation State', 'Formula=H2O2', {'Oxidation state of O': '-1'}, {}),
 # --- Analysis
 ('Colour: DE=hf', 'Wavelength=500', {'Energy change DE': '3.98x10-19 J', 'Frequency': '6.00x1014 s-1'}, dict(unit='Wavelength=5.00e-7 m', zero='Wavelength', miss='')),
 ('Rf Value', 'Distance of the spot=3.2; Distance of solvent=8.0', {'Rf': '0.40'}, dict(unit='Distance of the spot=32 mm; Distance of solvent=8.0', zero='Distance of solvent', miss='Distance of the spot=3.2', bad='Distance of the spot=9.0; Distance of solvent=8.0')),
]
