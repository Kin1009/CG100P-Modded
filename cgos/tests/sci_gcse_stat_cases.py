"""GCSE Maths, probability and statistics: cases for scitest.py (sci_chem_cases.py says how they are written).
Expected values: the mark schemes (aqa, edx: June 2022 to 2024, the numbers only) or worked by hand (beside each)."""
SUBJECT = 'GCSE Maths'
T = lambda s: [[c.strip() for c in r.split(',')] for r in s.split(';')]
def c(form, vals, want, table=None, paper='', **more):
    if table is not None: more['table'] = T(table)
    for k in ('zero', 'miss', 'bad'):
        if isinstance(more.get(k), str) and more[k].startswith('['): more[k] = T(more[k][1:-1])
    if paper: more['paper'] = paper
    return (form, vals, want, more)
CASES = [
 # --- Probability
 c('Picking Counters', 'How many are=3; Find=Fewer', {'Probability': '0.179 or 5/28'}, '4;3;1', 'edx24-2H-18', work=['{4}/{8}x{3}/{7}x{1}/{6}={12}/{336}', '{24}/{336}+{36}/{336}={60}/{336}'], miss='[;]'),
 c('Picking Counters', '+ x lots in=3', {'Probability': '(5x2-23x+50)/(9x2-3x)'}, ',1;5', 'edx23-3H-24', work=['{x}/{3x}x{x-1}/{3x-1}', '{2x-5}/{3x}x{2x-6}/{3x-1}']),
 c('Picking Counters', 'How many are=3; Find=Even', {'Probability': '0.524 or 11/21'}, '4;5', 'edx22-3H-21', work=['{4}/{9}x{3}/{8}x{2}/{7}', '{4}/{9}x{5}/{8}x{4}/{7}']),
 c('Picking Counters', 'The table=A ratio; How many are=n; Find=At least one of', {'Probability': '1-(4/5)^n-(1/5)^n'}, '4;1', 'edx23-2H-22', bad='The table=A ratio; How many are=n; Find=All diff'),
 c('Picking Counters', 'The table=A ratio; How many are=n; Find=At least one A', {'Probability': '1-(3/5)^n'}, '2;3'),
 c('Picking Counters', '', {'Probability': '0.470 or 31/66'}, '7;5', work=['{42}/{132}', '{20}/{132}'], bad='Total in=5', zero='[0;0]'),             # (42+20)/132
 c('Picking Counters', 'Put=Yes; Find=At least one A', {'Probability': '0.51 or 51/100'}, '3;7', work=['1-{49}/{100}']),
 c('Picking Counters', '+ x lots in=1; Find=All of; Probability=2/15', {'x': '10', 'Total in the bag': '10'}, '4', work=['x2-x-90=0', 'x=10 or x=-9'], bad='+ x lots in=1; Find=All of; Probability=2/17'),       # 12/(n(n-1))=2/15
 c('Picking Counters', '+ x lots in=1; Find=All of; Probability=1/3', {'x': '10'}, '6', work=['x2-x-90=0']),
 c('Picking Counters', 'How many are=3; Find=The Wanted', {'Probability': '0.333 or 1/3'}, '5,,2;4,,1;1', work=['3 orders'], bad='How many are=2; Find=The Wanted'),           # 3x5x4x4/720
 c('Picking Counters', 'The table=A ratio; Total in=40; Find=All diff', {'Probability': '0.481 or 25/52'}, '3;5', work=['3x5=15'], bad='The table=A ratio; Total in=41'),      # 2x15x25/1560
 c('Picking Counters', 'The table=A ratio; Probability=27/52', {'x': '5', 'Total in the bag': '40'}, '3;5'),           # (15x14+25x24)/1560=810/1560
 c('Picking Counters', 'Total in=12; Find=All diff', {'Probability': '0.530 or 35/66'}, '7'),                           # 7 and 5: 2x35/132
 c('Tree Diagram', 'P(first=0.05; P(second) if it=0.05', {'At least one': '0.0975 or 39/400', 'Both': '0.0025 or 1/400'}, None, 'aqa24-3H-12', work=['0.95x0.95=0.9025'], miss='P(first=0.05', bad='P(first=5; P(second) if it=0.05'),
 c('Tree Diagram', 'P(first=0.4; P(second) if it=0.7; P(second) if not=0.2', {'Second altogether': '0.4 or 2/5', 'First, given second': '0.7 or 7/10', 'Exactly one': '0.24 or 6/25'}, work=['0.28+0.12=0.4']),
 c('Tree Diagram', 'P(first=0.3; P(both=0.12', {'P(second) if it did': '0.4 or 2/5'}, bad='P(first=0.3; P(both=0.5'),
 c('Tree Diagram', 'P(first=0.6; P(second) if it=0.5; P(second) alt=0.38', {'P(second) if not': '0.2 or 1/5'}),         # (0.38-0.3)/0.4
 c('Tree Diagram', 'The tree=Three; P(first=0.2', {'At least one': '0.488 or 61/125', 'Exactly two': '0.096 or 12/125'}, miss='The tree=Three'),     # 1-0.512; 3x.04x.8
 c('Probability Table', 'How many in=24', {'Total': '150', 'Number, row 2': '70', 'Number, row 3': '56'}, '0.16;,5;,4', 'edx24-2H-4'),
 c('Probability Table', '', {'They add up to': '1.1'}, '0.1;0.5;0.2;0.3', 'aqa24-2H-4b', work=['There is a mistake'], miss='[;]', bad='[0.4;1.7]'),
 c('Probability Table', 'Number of=200', {'x': '0.15 or 3/20', 'Number, row 3': '30', 'Number, row 4': '60'}, '0.2;0.35;,1;,2', work=['3x+0.55=1']),
 c('Probability Table', '', {'x': '0.25 or 1/4', 'P(row 2)': '0.4 or 2/5'}, '0.35;-0.1,2;,1', bad='[0.9;-0.5,1;0.8]'),     # 3x+0.25=1
 c('Probability Table', '', {'P(the one left)': '0.35 or 7/20'}, '0.2;0.35;0.1'),
 c('Relative Frequency', 'Times it=33; Out=120', {'Relative frequency': '0.275 or 11/40'}, None, 'aqa22-2H-9a', miss='Times it=33', zero='Out', bad='Times it=130; Out=120'),
 c('Relative Frequency', 'Times it=6; Out=120; Next=500', {'Expected next time': '25'}, None, 'aqa22-2H-9b', work=['0.05x500=25']),
 c('Relative Frequency', 'Or its=8/18; Next=711', {'Expected next time': '316'}, None, 'aqa23-2H-7c', bad='Or its=8; Next=711'),
 c('Relative Frequency', 'Out=125; Or its=0.32', {'Times it happens': '40', 'Times it does not': '85'}, None, 'aqa23-3H-12c', work=['125-40=85']),
 c('Relative Frequency', 'Out=80; Or its=0.185', {'Times it happens': '14.8'}, None, 'aqa23-3H-12b', work=['14.8 is not a whole number']),
 c('Relative Frequency', 'Out=150; Or its=0.38', {'Times it does not': '93'}, None, 'aqa24-3H-10'),
 c('Relative Frequency', 'Times it=14; Out=72; If fair=6', {'Relative frequency': '0.194 or 7/36', 'Theoretical, if fair': '0.167 or 1/6'}, None, 'aqa24-3H-16', work=['is greater than', '=12, it was 14']),
 c('Relative Frequency', 'Times it=52; Out=200', {'Relative frequency': '0.26 or 13/50'}, None, 'aqa24-2H-7', work=['More trials']),
 c('Relative Frequency', 'Times it=15; Out=60; Times in=2', {'P(every time)': '0.0625 or 1/16'}, None, 'edx23-2H-10a'),
 c('Venn Diagram', 'Circles=Three; Everyone=100; In no=16; In A (=62; In C (=20; In all=4; A and B, not=8; B and C (=14; Only C=0; Probability=B; given=In A',
   {'P(B, given A)': '0.194 or 6/31', 'Only A': '44', 'Only B': '12', 'B and C, not A': '10', 'A and C, not B': '6'}, None, 'edx22-2H-16', work=['62-8-6-4=44', '{12}/{62}'], bad='Circles=Three; Everyone=100; In all=30; In C (=20; In no=0; Only A=1; Only B=1; A and B, not=1'),
 c('Venn Diagram', 'Everyone=30; In no=4; In A=18; In B=15; Probability=A and; given=In B', {'Both A and B': '7', 'P(A and B, given B)': '0.467 or 7/15'}, work=['30-18-4=8', 'not independent'], miss='Everyone=30; In A=18', zero='Everyone'),
 c('Venn Diagram', 'Everyone=40; In A=20; In B=10; In both=5', {'Neither': '15'}, work=['are independent']),           # 20x10=5x40
 c('Venn Diagram', 'Circles=Three; Everyone=50; In no=5; In A (=20; In B (=25; In C (=22; A and B (=9; A and C (=8; B and C (=10', {'All three': '5', 'Only A': '8', 'Only B': '11', 'Only C': '9'}, work=['45-40=5']),
 c('Two-Way Table', 'Probability=Column 1; given=Row 1', {'P(column 1, given row 1)': '0.6 or 3/5', 'Row 2, column 1': '21', 'Row 2 total': '30'}, '12,,,20;,9;;,,,50', bad='[12,,,20;,40;;,,,50]', miss='[;]'),
 c('Two-Way Table', 'Rows=3; Columns=3', {'Row 3, column 3': '9', 'Row 2 total': '15'}, '1,2,3,;4,5,6,;7,8,,24;,,,45'),
 c('Pairs of Numbers', 'Pick=Two from; Number=10', {'Probability': '0.107 or 3/28', 'Ways in all': '28'}, '1;2;3;4;5;6;7;9', bad='Pick=One; Number=10', miss='Pick=Two from'),
 c('Pairs of Numbers', 'Pick=Any; Number=10', {'Probability': '0.357 or 5/14'}, '5;5;5;5;3;3;2;1', 'aqa23-3H-26', bad='Pick=Any; Result=More; Number=10'),
 c('Pairs of Numbers', 'Pick=Two from; Number=10', {'Probability': '0.214 or 3/14'}, '5;5;5;5;3;3;2;1', work=['If more may be, choose Any number']),
 c('Pairs of Numbers', 'Number=10', {'Probability': '0.0714 or 1/14'}, '1,3;2,4;4,5;6,6;8,;8,;9,', 'aqa23-2H-23', work=['(4, 6) (6, 4)']),
 c('Pairs of Numbers', 'Number=7; Games=90', {'Probability': '0.167 or 1/6', 'Expected number': '15'}, '1,1;2,2;3,3;4,4;5,5;6,6'),
 c('Pairs of Numbers', 'Then=Mult; Result=Odd', {'Probability': '0.25 or 1/4'}, '1,1;2,2;3,3;4,4;5,5;6,6'),
 # --- Averages and Charts
 c('Averages and Range', 'Mean=90', {'Missing value': '110'}, '72;83;88;97', 'aqa22-2H-8', work=['90x5=450', '450-340=110']),
 c('Averages and Range', '', {'Mean': '8.67', 'Median': '8', 'Mode': '7', 'Range': '11'}, '4;15;7;9;10;7', miss='[;]', bad='[1,2;3,-1]', zero='[1,0;2,0]'),
 c('Averages and Range', 'Mean=1.55', {'Missing frequency': '6'}, '0,3;1,7;2,;3,4', bad='Mean=1.6', miss=''),            # (19+2x)/(14+x)
 c('Averages and Range', '', {'Mean': '1.55', 'Median': '1.5', 'Mode': '1'}, '0,3;1,7;2,6;3,4'),
 c('Combined Mean', '', {'Group 2: mean': '65'}, '12,60;18;;30,63', work=['12x60=720', '1890-720=1170'], miss='[12,60]', bad='[12,60;18,;;10,63]'),
 c('Combined Mean', '', {'Group 2: total': '18'}, '5,12;1;;6,13'),                    # 78-60
 c('Combined Mean', '', {'Together: mean': '7'}, '10,5;20,8'),                        # 210/30
 c('Mean of Grouped Data', '', {'Estimate of the mean': '7.52', 'Modal class': '7.4 to 7.8'}, '7.0,7.4,15;,7.8,18;,8.2,7', 'aqa24-2H-13', work=['7.2x15=108', '7.6x18=136.8', '{300.8}/{40}'], miss='[7.0,7.4,15;,7.8,]', zero='[0,1,0;,2,0]', bad='[5,3,2]'),
 c('Mean of Grouped Data', 'How many=17', {'Estimate of the mean': '20.2', 'More than 17': '41'}, '10,14,66;,20,32;,40,15;,100,10', 'aqa23-2H-14', work=['{41}/{123}x100=33.333 %', 'all 32 in 14 to 20 could be', 'the median is the better']),
 c('Mean of Grouped Data', '', {'Estimate of the mean': '20.5', 'Median is between': 'two classes'}, '0,10,4;,20,6;,40,10'),     # 410/20; 10th and 11th
 c('Cumulative Frequency', 'How many=7.4', {'Up to 8': '54', 'Interquartile range, about': '3.60', 'More than 7.4': '9.3'}, '0,2,7;,4,21;,6,15;,8,11;,10,6', 'edx24-2H-11', work=['(2, 7), (4, 28), (6, 43), (8, 54), (10, 60)'], miss='[0,2,7;,4,]', bad='[0,2,,7;,4,,5]', zero='[0,2,0]'),
 c('Cumulative Frequency', '', {'Median, about': '37.1'}, '20,30,,20;20,40,,48;20,50,,64;20,60,,75;20,70,,80', 'edx23-2H-9', work=['(30, 20), (40, 48)']),
 c('Cumulative Frequency', '', {'Median, about': '20', 'Lower quartile, about': '10', 'Upper quartile, about': '30'}, '0,10,10;,20,10;,30,10;,40,10', bad='[0,9,10;10,19,10]'),
 c('Histogram', '', {'0 to 1: density': '90', '1 to 1.5: density': '96', '1.5 to 2: density': '44', '2 to 3: density': '8', '3 to 5: density': '6'}, '0,1,90;,1.5,48;,2,22;,3,8;,5,12', 'edx22-3H-17a', miss='[0,1,90;,1.5]', bad='[0,1,-90]', zero='[0,1,0]'),
 c('Histogram', '', {'40 to 60: height': '2.4', 'Total in the histogram': '120'}, '0,20,,3.2;,30,,7.2;,40,28,5.6;,60,24', 'edx23-2H-16', bad='[0,20,10,5;,30,10,5]'),
 c('Histogram', 'How many=1; to=2; If that is n: from=3; If that is n: to=5', {'From 3 to 5': '0.4n'}, '0,1,,4;,2,,5;,3,,3;,5,,1', 'edx22-3H-17b'),
 c('Histogram', 'to=122; Scale=28000', {'Scaled up': '4900'}, '110,120,,0.6;,125,,4;,130,,7.6;,134,,4', 'aqa22-3H-25', work=['10x0.6+2x4=14', '{14}/{80}x28000']),
 c('Histogram', 'All, with=180', {'Not in the histogram': '20', 'Median (an estimate)': '12.5'}, '0,10,,6;,20,,8;,40,,1', bad='All, with=100'),      # 60+80+20; 10+20/8
 c('Box Plot', 'They=speeds', {'First: Upper quartile': '47', 'First: Highest': '62', 'More consistent': 'First'}, '25,30;35,36;40,42;,51;,74;12;37', 'edx24-3H-11', work=['speeds in the first are slower', '35+12=47', '25+37=62'], miss='[;]', bad='[25;50;40]', zero='[;;;;;-1]'),
 c('Box Plot', '', {'Upper quartile': '20', 'Range': '18'}, '5;11;18;;23;9', 'aqa23-3H-15b', work=['11, 18 and 20 for the box, whiskers to 5 and 23']),
 c('Box Plot', '', {'Lower quartile': '4'}, '2.4;;6;7;9;3', 'aqa24-2H-16'),
 c('Box Plot', '', {'Upper quartile': '23'}, '3;11;12+2;;26;8*1.5', 'aqa22-3H-14', work=['11, 14 and 23']),
 c('Box Plot', '', {'Interquartile range': '180'}, '30;80;170;260;350', 'edx22-2H-10', work=['half (50 %) is in the box']),
 c('Pie Chart', 'Row 1=132', {'The rest': '612 (255 \xb0, 70.8 %)'}, ',80;,25', 'aqa23-3H-9', work=['255x2.4=612'], bad='[,200;,190]', miss='[,80]'),
 c('Pie Chart', 'Total=29250', {'Row 1': '19175 (236 \xb0, 65.6 %)'}, ',236', 'aqa22-2H-14a', work=['81.25']),
 c('Pie Chart', '', {'Row 1': '12 (72 \xb0, 20.0 %)', 'Row 3': '30 (180 \xb0, 50.0 %)'}, '12;18;30', work=['{12}/{60}x360=72'], zero='[0;0]'),
 # --- Samples, Estimates
 c('Capture, Recapture', 'Marked the=40; Caught=50; Marked among=8', {'Total number there': '250'}, work=['{40x50}/{8}=250', 'none born, died'], miss='Marked the=40; Caught=50', zero='Marked among', bad='Marked the=40; Caught=50; Marked among=60'),
 c('Capture, Recapture', 'Caught=30; Marked among=6; Total number=200', {'Marked the first time': '40'}),
 c('Stratified Sample', 'Sample=40', {'Group 1 in the sample': '16', 'Group 2 in the sample': '11', 'Group 3 in the sample': '13'}, '120;85;95', work=['{85}/{300}x40=11.333'], miss='', zero='Sample', bad='Sample=500'),
 c('Stratified Sample', '', {'Group 2 in the sample': '15', 'Sample size': '35'}, '100,20;75'),
 c('Index Numbers', 'Value in=250; Value now=265', {'Index number now': '106'}, work=['increase of 6 %'], miss='Value now=265', zero='Value in'),
 c('Index Numbers', 'Value now=190; Index=95', {'Value in base year': '200'}),
 # --- An independent checker's hunt, December 2026: each failed before (worked by hand)
 c('Probability Table', '', {'x': '0.3 or 3/10'}, '0.2,;0,1;-0.1,2', work=['0.2+x+2x-0.1=1']),
 c('Probability Table', '', {'x': '0.25 or 1/4'}, '0.3;0.05,1;-0.1,2', work=['0.3+x+0.05+2x-0.1=1']),
 c('Averages and Range', '', {'Range': '5', 'Mean': '-1.5'}, '-4,;1,;-2,;-1,', work=['Range=1-(-4)=5', '-4+1+(-2)+(-1)=-6']),
 c('Capture, Recapture', 'Marked the=43; Caught=37; Marked among=6', {'Total number there': '265'}, work=['To the nearest whole one']),
 c('Box Plot', '', {'Interquartile range': '7'}, '-9;-3;1;4;8', work=['4-(-3)=7']),
 # --- November 2022
 c('Averages and Range', '', {'Median': '99', 'Lower quartile': '96', 'Upper quartile': '109', 'Interquartile range': '13', 'How many values': '19'}, '85,;89,;93,;95,;96,;96,;98,;98,;98,;99,;100,;103,;105,;107,;109,;110,;114,;119,;126,', work=['=1940']),
 c('Averages and Range', '', {'Mean': '13.5', 'Median': '13.5', 'How many values': '26'}, ';'.join('%d,' % i for i in range(1, 27)), work=['=351']),
 c('Relative Frequency', 'Out=300; Or its=0.49; Of these=128; Before=250', {'Times it happens': '147', 'After that, ratio': '19 : 31'}, work=['300-250=50 trials']),
 c('Relative Frequency', 'Times it=36; Out=60', {'Happened : did not': '3 : 2'}),
 c('Box Plot', '', {'Interquartile range': '22', 'Range': '72'}, '24,;42,;54,;64,;96,'),
 # --- The hunt after gcse-fix2: values that contradict each other
 c('Combined Mean', '', {'Together: mean': '56'}, '12,60,720;8,50,;,,;,,', bad='[12,60,700;8,50,;,,;,,]'),
 c('Pie Chart', 'Total=36', {'Row 1': '12 (120 °, 33.3 %)'}, '12,;,150;9,', bad='[12,;,150;15,]'),
 c('Pie Chart', 'Total=60', {'The rest': '10 (60 °, 16.7 %)'}, '40,;10,', bad='[70,;10,]'),
 c('Stratified Sample', 'Sample=50', {'Group 1 in the sample': '20', 'Group 2 in the sample': '17', 'Group 3 in the sample': '14'}, '120;100;83', work=['They add up to 51: 1 must go down']),
]
