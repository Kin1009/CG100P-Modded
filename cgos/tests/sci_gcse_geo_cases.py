"""GCSE Maths, geometry: the cases for scitest.py (sci_chem_cases.py says how they are written). Expected values are from the
mark schemes (paper=; where the corners are only drawn on a grid, others that move the same way) or worked by hand beside them, never from the forms."""
SUBJECT = 'GCSE Maths'
PI = 'pi'          # (sciplay.plain's spelling)
deg = '\xb0'
CASES = [
 # --- Triangles
 ('Right-Angled Triangle', 'Hyp=8.5; Opp=4', {'Adjacent': '7.5'}, dict(paper='edx-jun22-3H 1', work=['Pythagoras', '56.25'], zero='Opp', miss='Hyp=8.5', bad='Hyp=4; Opp=8.5')),
 ('Right-Angled Triangle', 'Opp=24; Adj=31', {'Hypotenuse': '39.2'}, dict(paper='aqa-jun24-3H 2', work=['1537', '39.2046'])),
 ('Right-Angled Triangle', 'Hyp=23.7; Angle=52', {'Adjacent': '14.6', 'Opposite': '18.7'}, dict(paper='aqa-jun24-2H 18', work=['cos x={adj}/{hyp}'])),
 ('Right-Angled Triangle', 'Hyp=10; Adj=4', {'Angle': '66.4 ' + deg}, dict(paper='aqa-jun22-3H 4', work=['cos-1({4}/{10})'])),
 ('Right-Angled Triangle', 'Opp=7; Adj=24', {'Hypotenuse': '25', 'Angle': '16.3 ' + deg, 'Other angle': '73.7 ' + deg, 'Area': '84'}, {}),
 ('Right-Angled Triangle', 'Hyp=15; Angle=28', {'Opposite': '7.04', 'Adjacent': '13.2'}, dict(bad='Hyp=15; Angle=95')),              # 15 sin 28, 15 cos 28
 ('Right-Angled Triangle', 'Hyp=20; Opp=16', {'Adjacent': '12', 'Area': '96'}, dict(paper='aqa-jun23-3H 16')),
 ('Right-Angled Triangle', 'Hyp=12.6; Opp=9.3; Sides=0.1', {'Lower bound of angle': '47.0 ' + deg}, dict(paper='edx-jun23-2H 19', work=['{9.25}/{12.65}'])),
 ('Right-Angled Triangle', 'Hyp=15.0; Adj=8.0; Sides=0.1', {'Lower bound of angle': '57.4 ' + deg, 'Upper bound of angle': '58.1 ' + deg}, dict(work=['{8.05}/{14.95}'])),   # 57.421, 58.113
 ('Two Right Triangles', 'Shared side in 1st=Hyp; 1st: Opp=8; 1st: Angle=45; Shared side in 2nd=Opp; 2nd: Angle=20', {'2nd: Hypotenuse': '33.1'}, dict(zero='1st: Opp', miss='Shared side in 1st=Hyp; 1st: Opp=8')),  # 8/sin45/sin20
 ('Two Right Triangles', 'Shared side in 1st=Opp; 1st: Adj=8; 1st: Angle=45; Shared side in 2nd=Opp; 2nd: Angle=20', {'2nd: Hypotenuse': '23.4'}, dict(paper='edx-jun22-3H 12')),
 ('Two Right Triangles', 'Shared side in 1st=Opp; 1st: Hyp=6.8; 1st: Angle=41; Shared side in 2nd=Opp; 2nd: Angle=55; ', {'2nd: Adjacent': '3.12'}, dict(paper='edx-jun23-3H 10', work=['4.46'])),
 ('Two Right Triangles', 'Shared side in 1st=Opp; 1st: Hyp=9; 1st: Angle=50; Shared side in 2nd=Opp; 2nd: Angle=33', {'Shared side': '6.89', '2nd: Adjacent': '10.6', '2nd: Hypotenuse': '12.7'}, {}),
 ('Right-Angled Triangle', 'Opp=30; Adj=16', {'Hypotenuse': '34', 'Area': '240'}, dict(paper='aqa-jun22-2H 11')),
 ('Two Right Triangles', 'Shared side in 1st=Adj; 1st: Hyp=4; 1st: Angle=37; Shared side in 2nd=Opp; 2nd: Hyp=9.3', {'2nd: Angle': '20.1 ' + deg}, dict(paper='aqa-jun23-2H 17')),
 ('Sine Rule', 'Side a=7; Angle A=35; Side b=11', {'Angle B': '64.3 ' + deg}, dict(paper='aqa-jun24-3H 18', work=['{sin B}/{11}={sin 35' + deg + '}/{7}', '115.67'], zero='Side a', miss='Side a=7; Angle A=35', bad='Side a=2; Angle A=35; Side b=11')),
 ('Sine Rule', 'Side a=6; Angle A=30; Side b=9; Angle to=Ob', {'Angle B': '131 ' + deg, 'Angle C': '18.6 ' + deg}, {}),                 # sin B=.75
 ('Sine Rule', 'Side a=12; Angle A=40; Angle B=65', {'Side b': '16.9', 'Angle C': '75 ' + deg}, {}),
 ('Area: 1/2 ab sin C', 'Side a=17; Angle b=35; Area=54', {'Side b': '11.1'}, dict(paper='edx-jun24-3H 18', work=['11.076'], zero='Side a', miss='Side a=17', bad='Side a=8; Side b=11; Area=60')),
 ('Area: 1/2 ab sin C', 'Side a=8; Side b=11; Angle b=37', {'Area': '26.5'}, {}),
 ('Area: 1/2 ab sin C', 'Side a=8; Side b=11; Area=20', {'Angle between them': '27.0 ' + deg}, dict(work=['152.96'])),                  # or 152.96
 ('3-D: Line and Base', 'Length=14; Width=6; Height=9', {'Angle with the base': '30.6 ' + deg}, dict(paper='edx-jun22-3H 18', work=['15.23'], zero='Length', miss='Length=14', bad='Length=14; Width=6; Corner to=10')),
 ('3-D: Line and Base', 'Length=3; Width=4; Height=12', {'Diagonal of base': '5', 'Corner to corner': '13', 'Angle with the base': '67.4 ' + deg}, {}),
 ('3-D: Line and Base', 'Solid=Py; Length=6; Width=6; Slop=9', {'Height': '7.94', 'Angle with the base': '61.9 ' + deg}, {}),           # root 63
 # --- Angles
 ('Angles with x', 'They are=In a q', {'x': '25', 'Shape': 'trapezium'}, dict(paper='edx-jun24-2H 7', table=[['4', '15'], ['4', '8'], ['3', '-3'], ['2', '15']], work=['add up to 360'], miss=[['', '40']], bad=[['1', '400'], ['1', '10'], ['1', '10'], ['1', '10']])),
 ('Angles with x', 'They are=In a q', {'Shape': 'trapezium'}, dict(paper='aqa-jun22-3H 11', table=[['', '70'], ['', '110'], ['', '130'], ['', '50']])),
 ('Angles with x', 'They are=On', {'x': '30', 'Angle 1': '50 ' + deg, 'Angle 3': '60 ' + deg}, dict(table=[['1', '20'], ['1', '40'], ['2', '0']])),
 ('Angles with x', 'They are=Eq', {'x': '20', 'Angle 1': '70 ' + deg}, dict(table=[['3', '10'], ['5', '-30']])),
 ('Angles with x', '', {'x': '35', 'Angle 2': '70 ' + deg}, dict(table=[['1', ''], ['2', ''], ['', '75']])),                            # 3x=105
 ('Regular Polygon', 'Number=8', {'Exterior angle': '45 ' + deg, 'Interior angle': '135 ' + deg}, dict(paper='aqa-jun23-2H 6', zero='Number', miss='', bad='Interior=161')),
 ('Regular Polygon', 'Number=12', {'Exterior angle': '30 ' + deg, 'Interior angle': '150 ' + deg}, dict(paper='aqa-jun22-2H 28')),
 ('Regular Polygon', 'Interior=162', {'Number of sides': '20'}, {}),
 ('Regular Polygon', 'Sum=1260', {'Number of sides': '9', 'Interior angle': '140 ' + deg}, {}),
 ('Circle Theorem Angle', 'Angle=130', {'At the circumference': '65 ' + deg}, dict(paper='aqa-jun23-2H 20', zero='Angle', miss='', bad='Angle=400')),
 ('Circle Theorem Angle', 'Angle=132', {'At the circumference': '66 ' + deg, 'Opposite that, on the circle': '114 ' + deg}, dict(paper='edx-jun22-2H 20', work=['twice the angle at the circumference', 'cyclic quadrilateral add up to 180'])),
 ('Circle Theorem Angle', 'You=Angle at the; Angle=41', {'At the centre': '82 ' + deg}, {}),
 ('Circle Theorem Angle', 'You=Two; Angle=48', {'Between the radii, at the centre': '132 ' + deg, 'Between tangent and chord': '66 ' + deg}, {}),
 ('Circle Theorem Angle', 'You=Tangent, c; Angle=64', {'In the alternate segment': '64 ' + deg, 'Between radius and chord': '26 ' + deg}, dict(work=['Alternate segment theorem'])),
 ('Bearings', 'Given=How; North=North; Distance=6; East=East; Its=6', {'Bearing': '045' + deg}, dict(zero='Its', miss='Given=How; Distance=6')),
 ('Bearings', 'Given=B from; B from A=South; Distance A=6; B from C=West; Distance C=6', {'Bearing of A from C': '315' + deg}, dict(paper='aqa-jun22-3H 12')),
 ('Bearings', 'Bearing=68', {'Bearing of A from B (back)': '248' + deg}, dict(bad='Bearing=400')),
 ('Bearings', 'Given=How; North=North; Distance=7; East=West; Its=4', {'Bearing': '330.3' + deg, 'Distance': '8.06'}, {}),                # 360-atan(4/7)
 ('Journey, Two Bearings', 'The 2nd=at B; A to B: d=35; A to B: b=0; Then to C: d=65; Then to C: b=80', {'Distance C to A': '79.0', 'Bearing of A from C': '234.1' + deg}, dict(paper='aqa-jun23-3H 23', work=['180-80=100', '78.99'], zero='A to B: d', miss='The 2nd=at B; A to B: d=35; A to B: b=0; Then to C: d=65', bad='The 2nd=at B; A to B: d=35; A to B: b=0; Then to C: d=65; Then to C: b=400')),
 ('Journey, Two Bearings', 'The 2nd=at B; A to B: d=12; A to B: b=70; Then to C: d=9; Then to C: b=155', {'Distance C to A': '15.6', 'Bearing of A from C': '285.0' + deg, 'Bearing of C from A': '105.0' + deg}, {}),
 ('Journey, Two Bearings', 'The 2nd=at B; A to B: d=12; A to B: b=70; Then to C: d=9; Then to C: b=300', {'Distance C to A': '9.28', 'Bearing of C from A': '022.0' + deg}, {}),
 # --- Solids
 ('Prism, Cuboid', 'Width=2; Height of=3; Total=52', {'Length of the prism': '4', 'Volume': '24'}, dict(zero='Width', miss='Width=2', bad='Width=2; Height of=3; Total=10')),    # 12+10l=52
 ('Prism, Cuboid', 'End=Trap; Width=5; Its parallel=9; Height of=4; Length=20; Then=Mass; Density=2.5', {'Area of the end': '28', 'Volume': '560', 'Mass': '1400'}, {}),
 ('Prism, Cuboid', 'End=Tri; Width=6; Height of=4; Volume=180', {'Length of the prism': '15'}, {}),
 ('Prism, Cuboid', 'End=Area; Area=35; Length=12; Then=Lit', {'Volume': '420', 'Litres (lengths in cm)': '0.42'}, {}),
 ('Cylinder', 'Radius=100; Height=30; Then=Time; Rate=250', {'Time': '3770 s'}, dict(paper='edx-jun24-3H 7', work=['62.8319'], zero='Radius', miss='', bad='Radius=-2; Height=3')),
 ('Cylinder', 'Radius=5; Height=12', {'Volume': '942', 'Volume in terms of ' + PI: '300' + PI, 'Total surface area in terms of ' + PI: '170' + PI}, {}),
 ('Cylinder', 'Height=10; Volume=500', {'Radius': '3.99'}, {}),                                                                          # root(50/pi)
 ('Cylinder', 'Radius=1; Volume=4/3*\u03c0', {'Height or length': '1.33'}, dict(paper='aqa-jun24-3H 21')),
 ('Cylinder', 'Radius=1500; Height=17', {'Volume': '120165919'}, dict(paper='aqa-jun22-3H 16')),
 ('Cone', 'Radius=24; Vert=117', {'Volume': '70600'}, dict(paper='aqa-jun22-2H 13', work=['22464' + PI], zero='Radius', miss='', bad='Radius=5; Slant=4')),
 ('Cone', 'Radius=5; Vert=12', {'Slant height': '13', 'Volume in terms of ' + PI: '100' + PI, 'Curved surface area in terms of ' + PI: '65' + PI, 'Total surface area in terms of ' + PI: '90' + PI}, {}),
 ('Cone', 'Radius=4; Curved=60', {'Slant height': '4.77', 'Vertical height': '2.61'}, {}),                                                # 15/pi
 ('Sphere, Hemisphere', 'Solid=Hemi; Radius=12; Then=Time; Rate=325; Time=8', {'Percentage full': '71.8'}, dict(paper='aqa-jun23-2H 11', work=['2600'], zero='Radius', miss='Solid=Hemi', bad='Radius=-3')),
 ('Sphere, Hemisphere', 'Volume=500', {'Radius': '4.92', 'Total surface area': '305'}, {}),
 ('Sphere, Hemisphere', 'Solid=Hemi; Radius=6', {'Volume in terms of ' + PI: '144' + PI, 'Total surface area in terms of ' + PI: '108' + PI}, {}),
 ('Pyramid', 'Side of base=8; Volume=216', {'Vertical height': '10.125'}, dict(paper='edx-jun24-3H 9', acc=0, zero='Volume', miss='', bad='Side of base=-8; Volume=216')),
 ('Pyramid', 'Side of base=10; Vert=12', {'Volume': '400', 'Height of a side face': '13', 'Total surface area': '360'}, {}),
 ('Frustum', 'Large=3; Slant, large=10; Slant, small=6', {'Total surface area': '98.8'}, dict(paper='edx-jun23-3H 18', work=['1.8'], zero='Large', miss='Large=3', bad='Large=3; Small=5; Height of=4')),
 ('Frustum', 'Large=6; Small=3; Height of=8', {'Volume of frustum': '528', 'Volume of frustum in terms of ' + PI: '168' + PI}, {}),       # pi/3*8*(36+18+9)
 ('Two Solids Joined', 'Diameter=7; Total volume=120*\u03c0', {'Total height': '25.9'}, dict(paper='edx-jun22-2H 17', zero='Diameter', miss='', bad='Diameter=7; Total volume=20')),
 ('Two Solids Joined', 'Radius=24; Height of the cone=117', {'Total volume': '99500'}, dict(paper='aqa-jun22-2H 13', work=['99525'])),
 ('Two Solids Joined', 'Solids=Cylinder, h; Radius=3; Height of the cyl=10', {'Total volume in terms of ' + PI: '108' + PI, 'Total surface area in terms of ' + PI: '87' + PI}, {}),
 ('Two Solids Joined', 'Solids=Cylinder, c; Radius=4; Height of the cyl=6; Height of the cone=3', {'Total volume in terms of ' + PI: '112' + PI, 'Total surface area in terms of ' + PI: '84' + PI}, {}),
 ('Edges in a Ratio', 'Solid=Tri; Ratio=3; Edge b=4; Edge c=5; Length=12; Volume=1125', {'All edges together': '150'}, dict(paper='aqa-jun24-2H 25', zero='Volume', miss='Solid=Tri; Ratio=3; Edge b=4; Edge c=5; Length=12')),
 ('Edges in a Ratio', 'Ratio=1; Edge b=2; Length=3; Volume=162', {'All edges together': '72', 'Surface area': '198'}, {}),                # k=3: 3, 6, 9
 ('Cylinder', 'Radius=5; Height=6; Then=Mass', {'Volume': '471', 'For the rest': 'type one more value'}, {}),
 # --- Shapes and Scale
 ('Area of a Shape', 'Shape=Tri; Base=40; Area=700', {'Height or width': '35'}, dict(paper='edx-jun24-2H 8', zero='Base', miss='Shape=Tri; Base=40', bad='Shape=Tri; Base=40; Area=-7')),
 ('Area of a Shape', 'Shape=Trap; Base=5; Its=9; Area=35', {'Height or width': '5'}, {}),
 ('Area of a Shape', 'Base=8; Perimeter=26', {'Height or width': '5', 'Area': '40'}, {}),
 ('Circle', 'Diameter=12.806', {'Circumference': '40.2'}, dict(paper='edx-jun23-2H 12', zero='Diameter', miss='', bad='Radius=-1')),
 ('Circle', 'Area=50', {'Radius': '3.99', 'Circumference': '25.1'}, {}),
 ('Arc, Sector (Degrees)', 'Radius=5.3415; Angle=80', {'Area of sector': '19.9'}, dict(paper='edx-jun23-3H 14', zero='Radius', miss='Radius=5', bad='Radius=5; Angle=400')),
 ('Arc, Sector (Degrees)', 'Radius=9; Angle=80', {'Arc length in terms of ' + PI: '4' + PI, 'Area of sector in terms of ' + PI: '18' + PI, 'Area of segment': '16.7'}, {}),
 ('Arc, Sector (Degrees)', 'Radius=6; Area of sec=50', {'Angle at the centre': '159 ' + deg}, {}),                                        # 18000/36pi
 ('Arc, Sector (Degrees)', 'Radius=5; Peri=22', {'Arc length': '12', 'Area of sector': '30'}, {}),
 ('Similar Shapes', '', {'Lengths A:B:C': '12 : 15 : 5'}, dict(paper='edx-jun24-2H 17', table=[['', '', ''], ['', '', ''], ['', '144', '16'], ['', '', ''], ['64', '125', '']], zero=[['0', '5', '']], miss=[['3', '', '']], bad=[['-3', '5', '']])),
 ('Similar Shapes', '', {'Volumes A:B': '1728 : 1'}, dict(paper='aqa-jun22-2H 13', table=[['24', '2', '']])),
 ('Similar Shapes', '', {'Areas A:B:C': '1 : 9 : 36'}, dict(paper='edx-jun23-2H 23', table=[['1', '3', '6']], work=['1 : 8 : 27'])),
 ('Scale Drawing, Map', '1 cm rep=5; Area on=28', {'Real area': '700 m2'}, dict(paper='edx-jun24-2H 8', zero='1 cm rep', miss='1 cm rep=5', bad='1 cm rep=-5; Area on=28')),
 ('Scale Drawing, Map', '1 cm rep=500; Length on=3', {'Real length': '1500 m'}, dict(paper='aqa-jun22-3H 16')),
 ('Area of a Shape', 'Shape=Trap; Base=12; Height=14; Area=147', {'Its parallel side': '9'}, dict(paper='edx-jun22-3H 18')),
 ('Area of a Shape', 'Base=34; Height=52', {'Area': '1768'}, dict(paper='aqa-jun22-2H 11')),                                              # +240 = 2008
 ('Similar Shapes', '', {'Similar': 'yes: the factors are equal'}, dict(paper='aqa-jun23-2H 12', table=[['5', '8', ''], ['12', '19.2', '']])),
 # --- Moves and Vectors
 ('Enlargement', 'Scale=-2; Centre: x=0; Centre: y=0', {'(1, 2) goes to': '(-2, -4)', '(1, 3) goes to': '(-2, -6)', '(3, 2) goes to': '(-6, -4)'}, dict(paper='edx-jun24-3H 12', table=[['1', '2'], ['1', '3'], ['3', '2']], zero='Scale', miss='Centre: x=0; Centre: y=0')),
 ('Enlargement', 'Scale=-2; Centre: x=-2; Centre: y=-2', {'(-4, -3) goes to': '(2, 0)', '(-2, -5) goes to': '(-2, 4)'}, dict(table=[['-4', '-3'], ['-2', '-5']])),
 ('Enlargement', 'Scale=1/3; Centre: x=0; Centre: y=0', {'(3, 6) goes to': '(1, 2)'}, dict(table=[['3', '6']])),
 ('Describe the Move', '', {'Transformation': 'Enlargement', 'Scale factor': '-1/2', 'Centre': '(7, 4)'}, dict(paper='aqa-jun23-3H 22', table=[['1', '2', '10', '5'], ['5', '2', '8', '5'], ['1', '6', '10', '3']], miss=[['1', '2', '', '']], bad=[['0', '0', '1', '1'], ['1', '0', '5', '9'], ['0', '1', '2', '2']])),
 ('Describe the Move', '', {'Transformation': 'Translation', 'Vector, top (x)': '-5', 'Vector, bottom (y)': '6'}, dict(paper='edx-jun22-2H 2', table=[['1', '-4', '-4', '2'], ['3', '-4', '-2', '2'], ['1', '-1', '-4', '5']])),
 ('Column Vectors', '', {'Result, top': '-7', 'Result, bottom': '10'}, dict(paper='aqa-jun22-3H 2', table=[['1', '-4', '8'], ['-1', '3', '-2'], ['1', '', '']], miss=[['1', '2', '']])),
 ('Column Vectors', '', {'Vector b, top': '-1', 'Vector b, bottom': '4'}, dict(paper='edx-jun22-3H 13', table=[['3', '2', '-3'], ['-2', '', ''], ['1', '8', '-17']])),
 ('Column Vectors', '', {'Result, top': '5', 'Result, bottom': '8'}, dict(paper='edx-jun24-3H 8', table=[['2', '3', '2'], ['1', '-1', '4'], ['1', '', '']], work=['5 right, 8 up'])),
 ('Column Vectors', 'The result=Only', {'b in terms of a': '3a'}, dict(paper='edx-jun23-3H 22', table=[['', '2', '6'], ['', '8', '2'], ['', '13', '6']])),
 ('Vectors in a and b', '', {'MT': '1/5(3a+2b)'}, dict(paper='edx-jun23-2H 20', table=[['OT', '1', '0', ''], ['RT', '0', '1', ''], ['OMR', '2', '3', ''], ['MT', '', '', '']], miss=[['OA', '1', '0', ''], ['AB', '0', '1', '']])),
 ('Vectors in a and b', '3rd=kb', {'MN': '1/18(-a+10b+8kb)'}, dict(paper='edx-jun24-2H 19', table=[['OA', '1', '0', ''], ['OB', '0', '1', ''], ['AC', '', '', '1'], ['OMA', '1', '1', ''], ['BNC', '4', '5', ''], ['MN', '', '', '']], work=['not parallel to OB'])),
 # P is 2/3 of OA, Q the middle of AB, OR=2b: PQ=-a/6+b/2, QR=-a/2+3b/2
 ('Vectors in a and b', '', {'In a straight line': 'yes, PQ=1/3QR', 'PQ : QR': '1 : 3'}, dict(table=[['OA', '1', '0', ''], ['OB', '0', '1', ''], ['OPA', '2', '1', ''], ['AQB', '1', '1', ''], ['OBR', '1', '1', ''], ['PQR', '', '', '']], work=['PQ and QR are parallel'])),
 ('Vectors in a and b', '', {'In a straight line': 'yes, DE=4EF'}, dict(paper='aqa-jun24-2H 23', table=[['DC', '6', '1', ''], ['CE', '2', '-5', ''], ['CF', '4', '-6', ''], ['DEF', '', '', '']], work=['8a-4b', '2a-b'])),
 ('Ratio on a Line', 'AB : BC=2; 2nd=3', {'C (beyond B)': '(14.5, 21)'}, dict(paper='edx-jun22-2H 5', table=[['-3', '1'], ['4', '9'], ['', '']], zero='AB : BC', miss='AB : BC=2')),
 ('Ratio on a Line', 'AB : BC=1; 2nd=3', {'B (between)': '(-3, 5)'}, dict(paper='aqa-jun24-3H 15', table=[['-5', '9'], ['', ''], ['3', '-7']])),
 ('Ratio on a Line', 'AB : BC=1; 2nd=2', {'C (beyond B)': '(23, 14)'}, dict(paper='aqa-jun22-2H 19', table=[['5', '26'], ['11', '22'], ['', '']])),
 ('Ratio on a Line', 'AB : BC=2; 2nd=1', {'C (beyond B)': '(32, 8)'}, dict(paper='aqa-jun22-2H 19', table=[['5', '26'], ['23', '14'], ['', '']])),
 ('Line at Right Angles', '', {'New line': 'y=(1/2)x-17/2'}, dict(paper='aqa-jun24-3H 15', table=[['-5', '9'], ['3', '-7'], ['3', '-7'], ['', '']], miss=[['1', '2'], ['', ''], ['', ''], ['', '']], bad=[['1', '2'], ['1', '2'], ['3', '4'], ['', '']])),
 ('Line at Right Angles', '', {'Missing x': '-14'}, dict(paper='aqa-jun22-2H 24', table=[['2', '8'], ['6', '15'], ['0', '9'], ['', '17']])),
 # --- An independent checker's hunt, December 2026: each failed before (worked by hand or with SymPy)
 ('Area: 1/2 ab sin C', 'Side a=8.3; Side b=11.7; Angle b=116', {'Area': '43.6'}, {}),                      # 48.555 sin 116
 ('Area: 1/2 ab sin C', 'Side a=8.3; Angle b=125; Area=40', {'Side b': '11.8'}, {}),                        # 80/(8.3 sin 125)
 ('Area: 1/2 ab sin C', 'Side a=8.3; Side b=11.7; Area=30', {'Angle between them': '38.2 ' + deg}, dict(work=['180-38.16=141.84' + deg])),
 ('Sine Rule', 'Side a=9.4; Angle A=47; Side b=11.8', {'Angle B': '66.6 ' + deg}, dict(work=['180-66.65=113.35' + deg], bad='Side a=9.4; Angle A=110; Side b=9.4')),  # isosceles with 110 twice over: none
 ('Column Vectors', '', {'How many of a': '3', 'How many of b': '2'}, dict(table=[['', '2', '1'], ['', '1', '3'], ['', '8', '9']], work=['6m+3n=24', '5m=15, m=3'])),
 ('Scale Drawing, Map', 'Scale=1 :; 1 :=25000; Real a=2', {'Area on drawing': '3.2x10-5 cm2'}, dict(work=['2 is counted in m2'])),   # 20000/25000^2
 # --- November 2022
 ('Journey, Two Bearings', 'The 2nd=at A too; A to B: d=34.5; A to B: b=60; Then to C: d=60; Then to C: b=137', {'Angle BAC': '77 ' + deg, 'Distance B to C': '62.1'}, dict(work=['137-60=77'], miss='A to B: d=34.5; A to B: b=60; Then to C: d=60; Then to C: b=137')),
 ('Journey, Two Bearings', 'The 2nd=at A too; A to B: d=10; A to B: b=20; Then to C: d=12; Then to C: b=310', {'Angle BAC': '70 ' + deg, 'Distance B to C': '12.7', 'Bearing of C from B': '262.4' + deg}, dict(work=['360-(310-20)=70'])),       # x=-12.61, y=-1.68
 ('Similar Shapes', '', {'Lengths A:B': '1 : 3', 'Volumes A:B': '1 : 27'}, dict(table=[['', '8.1', ''], ['', '43.74', ''], ['', '', ''], ['58.806', '1587.762', '']])),
 ('Similar Shapes', '', {'Lengths A:C': '2 : 5', 'Areas A:C': '4 : 25'}, dict(table=[['', '', '10'], ['6', '', '15']])),
 ('Prism, Cuboid', 'Width=3a; Height of the end=3a; Length=3a', {'Volume': '27a3', 'Total surface area': '54a2'}, dict(work=['=54a^{2}'], bad='Width=3a; Height of the end=3a; Length=3')),
 ('Prism, Cuboid', 'Width=x; Height of the end=2x; Length=5x', {'Volume': '10x3', 'Total surface area': '34x2'}, {}),
 ('Cone', 'Radius=3x; Vertical=4x', {'Slant height': '5x', 'Volume': '12pix3', 'Total surface area': '24pix2'}, dict(work=['(3x)^{2}+(4x)^{2}'])),
 ('Cylinder', 'Radius=80; Height=160; Then=Litres; How many=4', {'Litres in all': '12900', 'Litres (lengths in cm)': '3220'}, dict(work=['4x3216990.9=12867963.5'])),
 # --- The geometry gaps of the four November 2022 papers, sat blind: each failed before
 ('Area: 1/2 ab sin C', 'Angle b=128.571; Area=30; Sides a and=Equal', {'Side a': '8.76', 'Third side, facing C': '15.8'}, dict(paper='edx-nov22-3H 26', work=['Equal sides', '76.7424', 'Cosine rule'], bad='Side a=6; Side b=7; Angle b=108; Sides a and=Equal')),
 ('Area: 1/2 ab sin C', 'Angle b=108; Side a=6; Sides a and=Equal', {'Side b': '6', 'Area': '17.1', 'Third side, facing C': '9.71'}, {}),     # 18 sin 108; 12 sin 54
 ('3-D: Line and Base', 'Length=9; Diagonal of side=13; Angle in=49', {'Angle with upright edge': '55.6 ' + deg, 'Height': '9.38'}, dict(paper='edx-nov22-2H 20', work=['Pythagoras in the side face'])),
 ('3-D: Line and Base', 'Length=6; Diagonal of side=10; Angle in=60', {'Height': '8', 'Diagonal of base': '12', 'Angle with the base': '33.7 ' + deg, 'Angle with upright edge': '56.3 ' + deg}, {}),
 ('Congruence Proof', 'Triangles=ACE,DBE; Side: letters 1, 2=Equal l; Side: letters 1, 3=Given; Angle at letter 1=Iso', {'Triangles ACE, DBE': 'congruent', 'Condition': 'SAS'}, dict(paper='edx-nov22-3H 20',
   work=['AC=DB', 'AE=DE: given', 'Angle EAC=angle EDB: base angles of an isosceles triangle are equal'], miss='Triangles=ACE,DBE; Side: letters 1, 2=Given', bad='Triangles=ACE,DBE; Side: letters 1, 2=Given; Side: letters 1, 3=Given; Angle at letter 2=Given')),
 ('Congruence Proof', 'Triangles=OAP,OBP; Side: letters 1, 2=Both; Side: letters 1, 3=Common; Angle at letter 2=Tang', {'Condition': 'RHS'}, dict(work=['OA=OB: both are radii', 'Angle OAP=angle OBP: The angle between a tangent and a radius'])),
 ('Congruence Proof', 'Triangles=ABC,CDA; Angle at letter 1=Alt; Angle at letter 3=Alt; Side: letters 1, 3=Common', {'Condition': 'ASA'}, dict(work=['AC=CA', 'Angle CAB=angle ACD: alternate angles are equal'])),
 ('Congruence Proof', 'Triangles=AXC,DXB; Angle at letter 1=Same; Angle at letter 2=Vert', {'Triangles AXC, DXB': 'similar (no side: not congruent)'}, dict(work=['angles in the same segment are equal', 'vertically opposite angles are equal'])),
 ('Congruence Proof', 'Triangles=AXC,DXB; Angle at letter 1=Same; Angle at letter 2=Vert; Side: letters 1, 2=Given', {'Condition': 'ASA'}, {}),
 ('Congruence Proof', 'Triangles=ABC,CDA; Angle at letter 1=Alt; Angle at letter 3=Alt', {'Triangles ABC, CDA': 'similar (no side: not congruent)'}, {}),
 ('Circle Theorem Angle', 'You=Cyclic, s; Angle=60; Ratio=2; to 2nd=1; Letters=ABDEC', {'Angle ABD': '120 ' + deg, 'Angle AED': '60 ' + deg, 'Angle EAB': '80 ' + deg, 'Angle BCD': '40 ' + deg}, dict(paper='edx-nov22-3H 16', work=['180-60=120', '1 part=40'], miss='You=Cyclic, s; Angle=60', bad='You=Cyclic, s; Angle=150; Angle where=40')),
 ('Circle Theorem Angle', 'You=Cyclic, s; Angle=70; Angle where=30', {'Other far corner': '80 ' + deg, 'Opposite the other far corner': '100 ' + deg}, {}),
 ('Circle Theorem Angle', 'You=Cyclic q; Ratio=5; to 2nd=4; Letters=PQRS', {'Angle SPQ': '100 ' + deg, 'Angle QRS': '80 ' + deg}, {}),
 ('Circle Theorem Angle', 'Angle=130; Letters=PQR', {'Angle PRQ': '65 ' + deg, 'Angle OPQ': '25 ' + deg}, dict(work=['OP and OQ are radii'], bad='Angle=130; Letters=PQRS')),
 ('Cylinder', 'Diameter=80; Height=160; Then=How; Volume of them=3232000', {'Needed to hold it all': '5', 'Filled right up': '4'}, dict(paper='edx-nov22-3H 4', work=['4.01866'])),
 ('Cylinder', 'Diameter=80; Height=160; Then=How; How many=4', {'Volume of all': '3216991'}, dict(paper='edx-nov22-3H 4')),
 ('Prism, Cuboid', 'End=Square; Area=784; Then=Mass; Mass=10976', {'Width or base': '28', 'Volume': '21952', 'Density': '0.5'}, dict(paper='aqa-nov22-3H 14')),
 ('Prism, Cuboid', 'End=Square; All=60', {'Width or base': '5', 'Volume': '125', 'Total surface area': '150'}, {}),
 ('Prism, Cuboid', 'Width=5; Height of=4; All=80', {'Length of the prism': '11', 'Volume': '220'}, dict(work=['4 edges of each length'], bad='Width=15; Height of=14; All=80')),
 ('Prism, Cuboid', 'Width=2; Height of=3; Length=4; Then=How; Volume of them=100', {'Needed to hold it all': '5', 'Filled right up': '4'}, {}),
 ('Frustum', 'Large=9; Small=6; Height, l=30; Hemi=6', {'Volume left in terms of ' + PI: '426' + PI}, dict(paper='aqa-nov22-3H 23', work=['Frustum-hemisphere'])),
 ('Frustum', 'Large=6; Small=3; Height of=8; Hemi=3', {'Volume left in terms of ' + PI: '150' + PI}, {}),                                  # 168-18
 ('Edges in a Ratio', 'All=80; Volume=200', {'a+b+length': '20', 'Edges could be': '5, 7, 8', 'Their volume': '280'}, dict(paper='aqa-nov22-2H 8')),
 ('Edges in a Ratio', 'All=48', {'a+b+length': '12', 'Edges could be': '3, 4, 5', 'Their volume': '60'}, {}),
 ('Edges in a Ratio', 'Solid=Small; Large=60,40,30; Small=8,10,5', {'Boxes that fit': '180'}, dict(miss='Solid=Small; Large=60,40,30', bad='Solid=Small; Large=6,4,3; Small=7,1,1')),
 ('Edges in a Ratio', 'Solid=Small; Large=50,20,12; Small=5', {'Boxes that fit': '80'}, dict(work=['2.4, so 2 whole'])),
 ('Joined Shapes', 'Its lengths=11,7; 2nd=Rect; Its lengths =9,7; 3rd=Tri; Its lengths  =11,9; 4th=Quarter; Its lengths   =7; One bag=14; Price=10.95', {'Area': '228', 'How many to buy': '17', 'Total cost': '186.15'},
   dict(paper='edx-nov22-2H 4', work=['227.985', '16.2846, round up: 17'], miss='2nd=Rect; Its lengths =9,7', bad='Its lengths=5,4; 2nd=Circle; Its lengths =3; The last=Cut')),
 ('Joined Shapes', '1st=Trap; Its lengths=14,20,11; 2nd=Tri; Its lengths =10,7', {'Area': '222'}, dict(paper='aqa-nov22-3H 5', work=['187+35=222'])),
 ('Joined Shapes', 'Find=Per; Its lengths=6x,x; 2nd=Rect; Its lengths =6x,x; Joined=x; Total=98.8', {'x': '3.8', 'Perimeter, 1st shape': '53.2'}, dict(paper='aqa-nov22-2H 12', work=['26x=98.8'], miss='Find=Per; Its lengths=6x,x; 2nd=Rect; Its lengths =6x,x; Total=98.8', bad='Find=Per; Its lengths=8,5; 2nd=Rect; Its lengths =3,2; Joined=9')),
 ('Joined Shapes', 'Find=Per; Its lengths=8,5; 2nd=Rect; Its lengths =3,2; Joined=2', {'Perimeter': '32'}, {}),                              # 26+10-4
 ('Joined Shapes', 'Find=Per; 1st=Semi; Its lengths=45/2; 2nd=Straight; Its lengths =75', {'Perimeter': '146'}, dict(paper='aqa-nov22-3H 11', work=['145.686'])),
 ('Joined Shapes', 'Find=Per; 1st=Quarter; Its lengths=10; 2nd=Straight; Its lengths =10,10', {'Perimeter': '35.7'}, {}),                   # 5pi+20
 ('Joined Shapes', 'Its lengths=10,8; 2nd=Circle; Its lengths =3; The last=Cut', {'Area': '51.7'}, {}),
 ('Joined Shapes', '1st=Sector; Its lengths=6,80', {'Area': '25.1', 'Area exactly': '8' + PI}, {}),
 ('Joined Shapes', 'Its lengths=x+3,x; 2nd=Rect; Its lengths =x,2; Total=36', {'x': '4'}, dict(work=['x^{2}+5x=36'])),
 ('Describe the Move', '1st=x=2; 2nd=x=6', {'Transformation': 'Translation', 'Vector, top (x)': '8', 'Vector, bottom (y)': '0'}, dict(paper='edx-nov22-3H 18', miss='1st=x=2')),
 ('Describe the Move', '1st=y=3; 2nd=y=-1', {'Transformation': 'Translation', 'Vector, top (x)': '0', 'Vector, bottom (y)': '-8'}, {}),
 ('Describe the Move', '1st=x=1; 2nd=y=x', {'Transformation': 'Rotation', 'Angle': '90' + deg + ' clockwise', 'Centre': '(1, 1)'}, {}),
 ('Vectors in a and b', '', {'CF': 'a-b', 'DP': '2a-2b', 'CF and DP': 'parallel, DP=2CF'}, dict(paper='edx-nov22-3H 24', table=[['FE', '1', '', ''], ['ED', '', '1', ''], ['CD', '2', '', ''], ['CEP', '1', '1', ''], ['CF', '', '', ''], ['DP', '', '', '']], work=['DP is 2 times as long as CF'])),
 ('Vectors in a and b', '', {'AB and CD': 'parallel, CD=-3AB'}, dict(table=[['OA', '1', '', ''], ['OB', '', '1', ''], ['OC', '', '4', ''], ['OD', '3', '1', ''], ['AB', '', '', ''], ['CD', '', '', '']])),
 ('Vectors in a and b', '', {'In a straight line': 'yes, QW=2WX'}, dict(paper='aqa-nov22-2H 25', table=[['QP', '1', '', ''], ['PV', '', '1', ''], ['VT', '', '1', ''], ['PQRV', '', '', ''], ['VXT', '1', '1', ''], ['VWR', '1', '2', ''], ['QWX', '', '', '']],
   work=['opposite sides of a parallelogram'], miss=[['QP', '1', '', ''], ['PV', '', '1', ''], ['VWR', '1', '2', ''], ['QW', '', '', '']])),
 ('Vectors in a and b', '', {'AC': 'a+b', 'BD': '-a+b'}, dict(table=[['AB', '1', '', ''], ['AD', '', '1', ''], ['ABCD', '', '', ''], ['AC', '', '', ''], ['BD', '', '', '']])),
]
