#!/usr/bin/env python3
"""Calculate > SETTINGS > Exam Board: GCSE (board.c), played from HOME: chosen, left, kept after a restart; the welcome tour; a saved
value that is no board; what only GCSE shows (FORMAT's two rows, Compound Interest's line, the histogram's message, GCSE Maths first in
Database, its Formulae) and that AQA and Edexcel show none of it; what GCSE has of Edexcel's fixes. SIM_BOARD=2 is GCSE.
Frames in gcseboard_frames (--update writes them, and gcseboard_pages.txt). Prints 'passed N of M'."""
import io, os, re, struct, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
sys.path.insert(0, HERE)
from sciplay import LET, load, num
from PIL import Image
SIM, UPDATE = HERE + '/../sim/build/sim', '--update' in sys.argv
AQA, EDX, GCSE = 0, 1, 2
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1; passed += bool(ok)
    if not ok or '-v' in sys.argv: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, str(info)[:400] if not ok else ''))
def run(keys, board=None, **env):
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP='os', SIM_TEXTLOG='1', SIM_MATHLOG='1', **env)
    if board is not None: e['SIM_BOARD'] = str(board)
    p = subprocess.run([SIM] + (keys.split() if isinstance(keys, str) else keys), capture_output=True, timeout=120, env=e)
    log = re.sub(r'\\x([0-9a-f]{2})', lambda g: chr(int(g.group(1), 16)), p.stderr.decode('latin-1'))
    frames = [[l.split(' ', 3)[3] for l in f.split('\n') if re.match('(TEXT|MATH) ', l) and len(l.split(' ', 3)) == 4] for f in re.split(r'(?:^|\n)KEY ', log)]
    return dict(rc=p.returncode, img=p.stdout, frames=frames, t=[x for x in frames[-1] if x], all=' '.join(x for f in frames for x in f))
def j(r): return ' | '.join(r['t'])
def word(w):                    # (the search starts with ALPHA locked: digits need it off, then each letter its own ALPHA)
    out, lock = [], True
    for c in w.upper():
        if c.isdigit():
            if lock: out.append('ALPHA'); lock = False
        elif not lock: out.append('ALPHA')
        out.append('DOT' if c == ' ' else LET.get(c, c))
    return out

#--- 1. the setting, from HOME ------------------------------------------------------------------------------------
ROW = 'HOME 1 SETTINGS UP UP UP UP UP UP UP '            # Calculate > SETTINGS, its last rows
r = run(ROW + 'EXE')
check('its list: AQA, Edexcel, GCSE', [x for x in r['t'] if x in ('AQA', 'Edexcel', 'GCSE')] == ['AQA', 'Edexcel', 'GCSE'], j(r))
_enum = re.sub(r'/\*.*?\*/', '', open('../src/settings.h').read(), flags=re.S)
SI = re.findall(r'\bSI_\w+', _enum[_enum.index('SI_ANGLE'):_enum.index('SI_COUNT')])
AT = 12 + SI.index('SI_BOARD')
def shown(r): return next((r['t'][i + 1] for i, x in enumerate(r['t'][:-1]) if x == 'Exam Board'), None)
FM = 'Formulae: GCSE'
with tempfile.TemporaryDirectory() as st:
    cfg = os.path.join(st, 'CG100P.CFG')
    r = run(ROW + 'EXE DOWN DOWN EXE BACK HOME 1 SETTINGS UP UP UP UP UP UP UP', SIM_STORE=st)
    check('GCSE chosen, left, HOME, come back: GCSE', shown(r) == 'GCSE', j(r))
    b = open(cfg, 'rb').read()[:96]         # (V200STOP: a second part since, for the 81st value on)
    check('saved as 2', b[AT] == 2, b[:12].hex())
    r = run(ROW, SIM_STORE=st)
    check('a restart: still GCSE', shown(r) == 'GCSE', j(r))
    r = run('SQRT', SIM_STORE=st)
    check('... and Database opens on GCSE Maths', r['t'][0] == 'GCSE Maths', j(r))
    r = run(ROW + 'EXE EXE BACK HOME 1 SETTINGS UP UP UP UP UP UP UP', SIM_STORE=st)
    check('back to AQA', shown(r) == 'AQA' and open(cfg, 'rb').read()[AT] == 0, j(r))
    def put(board, **more):
        v = bytearray(b)
        v[AT] = board
        for k, x in more.items(): v[12 + SI.index(k)] = x
        s = 0x5a
        for x in v[:92]: s = (s * 31 + x) & 0xffffffff
        open(cfg, 'wb').write(bytes(v[:92]) + struct.pack('<I', s))         # (as a file of before: without the values past the 80th)
    put(1)
    check('a file from before with Edexcel: Edexcel', shown(run(ROW, SIM_STORE=st)) == 'Edexcel')
    for bad in (3, 7, 255):
        put(bad, SI_LOWER=0)
        r = run(ROW, SIM_STORE=st)
        check('saved %d is no board: AQA' % bad, r['rc'] == 0 and shown(r) == 'AQA', j(r))
        r = run(ROW + 'DOWN DOWN DOWN DOWN DOWN DOWN', SIM_STORE=st)
        check('... and the other settings are kept', r['rc'] == 0 and open(cfg, 'rb').read()[12 + SI.index('SI_LOWER')] == 0, j(r))
for bad in (3, 9, 255): check('board %d in memory: as AQA' % bad, run('SQRT', bad)['img'] == run('SQRT', AQA)['img'])
for w in ('gcse', '8300', 'exam board'):
    r = run(['HOME', 'CATALOG'] + word(w), AQA)
    check('HOME search %s finds the setting' % w.upper(), any('Exam Board' in x for x in r['t']), j(r))
check('HOME search HIGHEST does not list the setting', not any('Exam Board' in x for x in run(['HOME', 'CATALOG'] + word('highest'), AQA)['t']))
# (1MA1 is one of its words too, but HOME's search still reads letters with digits as a sum: catalog.c's home_query)
check('+ off: GCSE saved changes nothing', all(run(k, GCSE, SIM_VANILLA='1')['img'] == run(k, AQA, SIM_VANILLA='1')['img'] for k in ('HOME', 'SQRT', 'HOME EXE 5 EXE SHIFT FORMAT')))

#--- 2. the welcome tour ------------------------------------------------------------------------------------------
Q = 'RIGHT RIGHT RIGHT RIGHT RIGHT'
r = run(Q, SIM_ONBOARD='1')
check('tour: the three, AQA lit, and what to do if not sure', [x for x in r['t'] if x in ('AQA', 'Edexcel', 'GCSE')] == ['AQA', 'Edexcel', 'GCSE'] and 'mark schemes' in j(r) and 'Not sure? Leave it as it is' in r['t'], j(r))
r = run(Q + ' DOWN DOWN', SIM_ONBOARD='1')
check('tour, GCSE lit: says what it brings', 'GCSE Maths' in r['t'] and 'mark schemes' not in j(r), j(r))
for k, want in (('', 0), (' DOWN', 1), (' DOWN DOWN', 2), (' UP', 2), (' DOWN DOWN DOWN', 0)):
    with tempfile.TemporaryDirectory() as st:
        run(Q + k + ' OK OK', SIM_ONBOARD='1', SIM_STORE=st)
        got = open(os.path.join(st, 'CG100P.CFG'), 'rb').read()[AT]
        check('tour:%s, OK, OK: %d is kept' % (k, want), got == want, got)

#--- 3. only with GCSE -----------------------------------------------------------------------------------------------
CASIO = ['Sexagesimal', 'ENG Notation', 'Reverse ENG Notation']
FMT = 'HOME EXE 1 2 5 0 EXE SHIFT FORMAT'
def numbers(l): return ' '.join(' '.join(num(v)) + ' EXE' for v in l)
HIST = 'HOME DOWN EXE ' + numbers(['0', '1', '1.5', '2', '3']) + ' RIGHT ' + numbers(['90', '48', '22', '8', '12']) + \
       ' NEXTTAB EXE DOWN EXE DOWN EXE EXE UP DOWN DOWN DOWN DOWN DOWN EXE DOWN DOWN EXE DOWN EXE 2 EXE BACK NEXTTAB NEXTTAB'
def ask(vals): return 'HOME EXP 2 TOOLS 2 5 PGUP ' + ' '.join('DOWN' if v is None else ' '.join(num(v)) + ' EXE' for v in vals) + ' NEXTTAB TOOLS UP OK'        # (Financial's card 2, Find: End amount)
MONTHLY, YEARLY = ask(['48', '3', '-2000', '0', None, '12', '12']), ask(['4', '3', '-2000', '0', None, '1', '1'])
LINE, MSG = 'Interest once a year?', 'Unequal class widths?'
for n, b in (('AQA', AQA), ('Edexcel', EDX), ('GCSE', GCSE)):
    g = b == GCSE
    r = run(FMT, b)
    check('%s: FORMAT has Casio\'s five%s' % (n, ' and the two' if g else ''), all(x in run(FMT + ' UP' * (3 if g else 1), b)['all'] for x in CASIO), j(r))
    r = run(FMT + ' UP', b)
    check('%s: its last row' % n, ('Ordinary Number' in r['all'], 'Standard Form' in r['all']) == (g, g), j(r))
    r = run(MONTHLY, b)
    check('%s: Compound Interest, 12 a year: %s' % (n, 'asks' if g else 'no line'), any(LINE in x for x in r['t']) == g and any('12 times a year' in x for x in r['t']), j(r))
    check('%s: once a year: no line' % n, LINE not in run(YEARLY, b)['all'])
    check('%s: a histogram of unequal classes: %s' % (n, 'said' if g else 'nothing said'), (MSG in run(HIST, b)['all']) == g)
    r = run('HOME SQRT', b)
    check('%s: Database\'s first row' % n, (r['t'][0] == 'GCSE Maths') == g, j(r))
    rows = [run('HOME SQRT' + ' DOWN' * k, b) for k in range(10)]
    check('%s: Database has GCSE Maths: %s' % (n, 'yes' if g else 'no'), any('GCSE Maths' in x['t'] for x in rows) == g)
    check('%s: Database is %d rows' % (n, 9 if g else 8), [x['img'] == rows[0]['img'] for x in rows[1:]] == [k == (9 if g else 8) for k in range(1, 10)])
check('GCSE Maths opens', run('HOME SQRT EXE', GCSE)['t'][0] == 'GCSE Maths')
for b, k, w in ((GCSE, 1, 'H'), (GCSE, 3, 'My files'), (GCSE, 4, FM), (GCSE, 5, 'Chemistry'), (GCSE, 6, 'Biology'), (AQA, 2, 'My files'), (AQA, 3, 'Formulae'), (AQA, 4, 'Chemistry'), (AQA, 5, 'Biology'), (EDX, 4, 'Chemistry'), (EDX, 5, 'Biology'), (GCSE, 7, 'Physics'), (AQA, 6, 'Physics'), (EDX, 6, 'Physics')):
    r = run('HOME SQRT ' + 'DOWN ' * k + 'EXE', b)
    check('board %d: row %d opens %s' % (b, k + 1, w), w in r['all'].split('\n')[0] and (w in r['t'] or w == 'H'), j(r))
r = run('HOME SQRT DOWN DOWN DOWN DOWN EXE HOME SQRT', GCSE)
check('left with HOME, Database again: where it was', FM in r['t'], j(r))
r = run('HOME SQRT DOWN DOWN DOWN DOWN EXE ' + ROW + 'EXE EXE BACK HOME SQRT', GCSE)
check('another board chosen since: Database from its first row', FM not in r['t'] and 'GCSE Maths' not in r['t'], j(r))

#--- 3b. HOME's search: GCSE Maths' forms with GCSE only, and the board changed back and forth ----------------------------
def sciences(keys, b=None, **e):                # the science rows of each list, as the search logs them
    g = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    g.update(SIM_APP='os', SIM_SEARCHLOG='1', **e)
    if b is not None: g['SIM_BOARD'] = str(b)
    p = subprocess.run([SIM] + (keys.split() if isinstance(keys, str) else keys), capture_output=True, timeout=120, env=g)
    return [l.split('|')[1:] for l in p.stderr.decode('latin-1').split('\n') if l.startswith('SCIENCE')]
S_ = ['HOME', 'CATALOG']
gc = lambda l: [x for x in l if 'GCSE Maths' in x]
WORDS = ('volume', 'sector', 'profit', 'midpoint', 'arc', 'histogram', 'box plot', 'compound interest', 'ratio', 'density', 'percentage', 'volum', 'histogrm', 'gcse maths', 'mean')
VOL = {}
for w in WORDS:
    l = {b: sciences(S_ + word(w), b) for b in (AQA, EDX, GCSE)}
    check('search %s: no GCSE form with AQA or Edexcel, GCSE Maths with GCSE' % w.upper(), not any(gc(x) for b in (AQA, EDX) for x in l[b]) and l[GCSE] and gc(l[GCSE][-1]), l[GCSE][-1:])
    check('search %s: GCSE Maths first' % w.upper(), l[GCSE] and gc(l[GCSE][-1])[:1] == l[GCSE][-1][:1], l[GCSE][-1:])
    if w == 'volume': VOL = {b: x[-1] for b, x in l.items()}
check('VOLUME has the same science rows with AQA and Edexcel, 15 or more', VOL[AQA] == VOL[EDX] and len(VOL[AQA]) > 14, VOL)
PIN = 'gcseboard_alevel.txt'                      # 'words: their science rows' with a build that has no GCSE Maths (what a word finds changed with Computer Science: recorded again, the same as main's then)
pin = dict(l.split(':', 1) for l in open(PIN, encoding='latin-1').read().split('\n') if l)
with ThreadPoolExecutor(4) as ex: now = {b: list(ex.map(lambda w: '|'.join((sciences(S_ + word(w), b) or [[]])[-1]), pin)) for b in (AQA, EDX)}
if UPDATE: open(PIN, 'w', encoding='latin-1').write(''.join('%s:%s\n' % x for x in zip(pin, now[AQA])))
for b in (AQA, EDX): check('board %d: %d searches list the science rows they did' % (b, len(pin)), len(pin) > 250 and now[b] == list(pin.values()), [w for w, x, y in zip(pin, pin.values(), now[b]) if x != y])
for b in (AQA, EDX, GCSE):
    q = run(S_ + word('question') + ['EXE'] + word('histogram'), b)
    check('board %d: Solve a Question lists no form of Database' % b, not any('GCSE Maths' in x for x in q['t']), j(q))
def board(b): return (ROW[5:] + 'EXE ' + ('DOWN ' * b) + 'EXE BACK HOME ').split()        # from HOME, back to HOME (the list opens on its first row; HOME there opens Recent Apps)
r = sciences(board(GCSE) + ['CATALOG'] + word('volume') + ['HOME'] + board(AQA) + ['CATALOG'] + word('volume') + ['HOME'] + board(GCSE) + ['CATALOG'] + word('volume'))
full = [x for x in r if x in (VOL[AQA], VOL[GCSE])]
check('VOLUME, the board changed to GCSE, AQA, GCSE: each its own list', full[-1:] == [VOL[GCSE]] and VOL[AQA] in full and full.index(VOL[GCSE]) < full.index(VOL[AQA]), [len(x) for x in r])
CHEM, MATHS = 'DOWN DOWN DOWN DOWN EXE EXE EXE', 'EXE EXE EXE DOWN'
for n, at, b, other in (('a Chemistry form, by way of GCSE', CHEM, AQA, GCSE), ('a GCSE form, by way of AQA', MATHS, GCSE, AQA), ('a GCSE form, by way of Edexcel', MATHS, GCSE, EDX)):
    typed = run(board(b) + ['SQRT'] + at.split() + ['7', 'EXE', 'UP'])
    empty = run(board(b) + ['SQRT'] + at.split())
    again = run(board(b) + ['SQRT'] + at.split() + ['7', 'EXE', 'HOME'] + board(other) + ['SQRT', 'EXE', 'HOME'] + board(b) + ['SQRT'] + at.split())
    check('%s: the form and its value are still there' % n, again['img'] == typed['img'] != empty['img'], (j(again), j(typed)))
r = run(board(GCSE) + ['SQRT'] + MATHS.split() + ['HOME'] + board(AQA) + ['SQRT'])
check('a GCSE form left with HOME, then AQA: Database from the top, no GCSE Maths', r['img'] == run('HOME SQRT', AQA)['img'], j(r))
r = run(board(GCSE) + ['SQRT'] + MATHS.split() + ['HOME'] + board(AQA) + ['HOME', 'EXE'])
check('... and by Recent Apps: no GCSE form', r['rc'] == 0 and not any('GCSE Maths' in x for x in r['t']), j(r))
r = run('HOME SQRT ' + CHEM + ' HOME ' + ROW[5:] + 'EXE DOWN EXE BACK HOME SQRT')
check('AQA to Edexcel: Database still where it was left, as before GCSE', r['img'] == run('HOME SQRT ' + CHEM)['img'], j(r))
for w, n in (('kc', 'Kc'), ('histogram', 'Histogram')):  # a row picked in the search opens the form it names, with every board that lists it
    for b in (AQA, EDX, GCSE):
        l = sciences(S_ + word(w), b)
        if not l or not any(x.startswith(n + '  ') for x in l[-1]): check('board %d: no %s listed' % (b, n), n == 'Histogram' and b != GCSE, l[-1:]); continue
        i = next(i for i, x in enumerate(l[-1]) if x.startswith(n + '  '))
        r = run(S_ + word(w) + (['DOWN'] * i if n == 'Histogram' else ['UP'] * (len(l[-1]) - i)) + ['EXE'], b)      # (GCSE's own are on top)
        check('board %d: search %s, its row opens %s' % (b, w.upper(), n), r['t'][0] == n, j(r))

#--- 3b2. HOME's search with GCSE: the forms over the other rows, and the board's word table (homesearch.c GCSE) -----------
def listed(w, b=GCSE): return [t.replace('  GCSE Maths', '') for t in run(['HOME', 'CATALOG'] + word(w), b)['t'] if 'Search' not in t]
src = open(HERE + '/../src/homesearch.c', encoding='latin-1').read()
named = dict(re.findall(r'\[(G_\w+)\] = "([^"]*)"', src))
forms = {f['name'] for (s, n), f in load().items() if s == 'GCSE Maths'}
check('every form that the word table names is there', named and set(named.values()) <= forms, set(named.values()) - forms)
lines = [(w.split(';')[0], [x.strip() for x in to.split(',')]) for w, to in re.findall(r'^    E\("([^"]*)", ([^)]*)\)', src[src.index('#define GCSE(E)'):src.index('/* one string')], re.M)]
check('the word table has its lines', len(lines) > 45, len(lines))
for w, to in lines:
    w = w.split('|')[0].lstrip('=')
    l, want = listed(w), [named.get(x, 'Speed-Time Graph' if x == 'G_STAGES' else 'Show That') for x in to if x != 'NONE']
    check('table: %s: its rows first' % w, all(any(t.startswith(x) for t in l[:len(want) + 1]) for x in want), (want, l))
for w, first in (('exam board', 'Exam Board'), ('statistics', 'Statistics'), ('equation', 'Equation'), ('iron', 'Iron (Fe'), ('speed of light', 'Speed of light'), ('power mode', 'Power Mode'),
                 ('graph table', 'Graph&Table'), ('standard deviation', 'Mean, SD'), ('sine cosine rule', 'Triangle: Sine'), ('osmosis', 'Osmosis'), ('histogram', 'Histogram'), ('percantage', 'Percentage of Amount')):
    check('GCSE: %s first for %s' % (first, w), any(t.startswith(first) for t in listed(w)[:1]), listed(w)[:4])
for w in ('packs', 'boxes', 'exactly', 'same number of each'): check('%s lists HCF and LCM' % w, any('HCF and LCM' in t for t in listed(w)), listed(w))
for w in ('polygon', 'circle', 'bowl', 'line and plane', 'edges', 'vectors'):       # Further rows under all the others
    l = [t.startswith('Further') for t in listed(w)]
    check('GCSE: %s: no Further row above another' % w, l == sorted(l), listed(w))
for w, first in (('heptagon', 'Regular Polygon'), ('nonagon', 'Regular Polygon'), ('two reflections', 'Describe the Move'), ('compound area', 'Joined Shapes'), ('prove congruent', 'Congruence Proof'), ('how many boxes', 'Prism, Cuboid'), ('shaded area', 'Joined Shapes'), ('trapezium and triangle', 'Joined Shapes'), ('perimeter of l shape', 'Joined Shapes'), ('lshape', 'Joined Shapes'),
                 ('area of each face', 'Prism, Cuboid'), ('tanks', 'Cylinder'), ('how many tanks', 'Cylinder'), ('litres', 'Cylinder'), ('diagonal of a face', '3-D: Line and Base'), ('shape a to shape c', 'Describe the Move'), ('area of plan', 'Plans, Elevations'), ('speed time', 'Speed-Time Graph')):
    check('GCSE: %s first for %s' % (first, w), any(t.startswith(first) for t in listed(w)[:1]), listed(w)[:4])
from sciplay import play
for f, v, want, no in (('Congruence Proof', [('Triangles', 'ACE,DBE')], 'ACE,DBE', 'acE'), ('Circle Theorem Angle', [('You', 'Cyclic, s'), ('Letters', 'ABDEC')], 'ABDEC', 'abdEc'), ('Move a Graph', [], 'y=x\xe5\xc2', '\x04')):
    k = list(play(f, v, None, subject='GCSE Maths', run=False))
    r = run((k if k[0] == 'HOME' else ['HOME'] + k) + ['UP'], GCSE, SIM_LOWER='1')
    check('%s: as printed, with Lowercase Letters on' % f, want in j(r).replace(' ', '') and no not in j(r), j(r))
p = subprocess.run([sys.executable, HERE + '/gcsesearch.py'], capture_output=True, text=True).stdout
three = [int(x) for x in re.findall(r'in three (\d+)', p)]
check('the words of gcsesearch_words.txt: no fewer in the first three than when the table was made', len(three) == 3 and all(a >= b for a, b in zip(three, (516, 89, 74))), p)
#--- 3c. words and rows only GCSE wants in tools for everybody (gcse_on.h) ------------------------------------------------
LESS = ['SHIFT', 'CATALOG'] + word('less') + ['DOWN', 'EXE']
def search(w, *k): return ['HOME', 'CATALOG'] + word(w) + [x for y in k for x in (y.split() if isinstance(y, str) else y)]
# UP or DOWN out of a number, then EXE in an expression field: the cursor goes on by one, not where the last key went
at_n = search('iteration', 'EXE DOWN DOWN DOWN DOWN DOWN 2')
check('UP out of a number, an expression and EXE: on by one', '| 5 | Values after it | (until' in j(run(at_n + 'UP 5 EXE DEL'.split(), GCSE)))       # (on the number again: DEL empties it)
check('the same with DOWN and round to the top', run(at_n + 'DOWN DOWN 5 EXE'.split(), GCSE)['img'] == run(at_n + 'EXE DOWN 5 EXE'.split(), GCSE)['img'])
r = run(search('compare two groups', 'EXE'), GCSE)
check('Compare two groups: no SD with GCSE', 'IQR or range' in j(r) and 'SD' not in j(r), j(r))
TWO = lambda b: search(*(('solve exact', 'DOWN DOWN DOWN DOWN') if b == GCSE else ('inequality', '')), 'EXE XTT SQUARE', LESS, '4 9 COMMA XTT', LESS, '2 EXE')
VEC = lambda b: search('transf', 'DOWN DOWN DOWN' if b == GCSE else '', 'EXE XTT SQUARE COMMA XTT SQUARE PLUS 3 EXE TOOLS EXE')
COMP = search('graph', 'EXE XTT SQUARE PLUS 5 EXE SQRT XTT RIGHT EXE UP UP TOOLS UP EXE NEXTTAB')
REC = search('recursion', 'EXE')
SUB0, SUB1 = 'u\xe5\xcd', 'u\xe5\xce'
for n, b in (('AQA', AQA), ('Edexcel', EDX), ('GCSE', GCSE)):
    g = b == GCSE
    r = run(TWO(b), b)
    check('%s: solve( with two inequalities names %s' % (n, 'the form' if g else 'no form'), ('Both: GCSE Maths > Inequality' in j(r), 'keep where both are true' in j(r)) == (g, not g), j(r))
    r = run(VEC(b), b)
    check('%s: a translation as a column: %s' % (n, 'said' if g else 'not said'), 'by the vector' in j(r) and ('Write it as a column' in j(r)) == g, j(r))
    r = run(COMP, b)
    check('%s: Composite says what to do for fg(x): %s' % (n, g), 'gf(x) = g(f(x))' in j(r) and ('swap the two' in j(r)) == g, j(r))
    r = run(REC, b)
    check('%s: Recursion starts at %s' % (n, 'u1' if g else 'u0'), (SUB1 in r['t'], SUB0 in r['t']) == (g, not g), [ascii(x) for x in r['t']])
A0, G0 = run(REC, AQA), run(REC, GCSE)
OPEN = REC[1:]
r = run(board(GCSE) + OPEN + ['HOME'] + board(AQA) + OPEN)
check('Recursion opened with GCSE, then AQA: u0 again', r['img'] == A0['img'], [ascii(x) for x in r['t']])
r = run(OPEN + ['HOME'] + board(GCSE) + OPEN)
check('opened with AQA, then GCSE: u1', r['img'] == G0['img'], [ascii(x) for x in r['t']])
r = run(OPEN + ['EXE', '5', 'EXE', 'HOME'] + board(GCSE) + OPEN)
check('a sequence typed with AQA keeps its u0', SUB0 in r['t'], [ascii(x) for x in r['t']])
with tempfile.TemporaryDirectory() as st:
    run(board(GCSE) + OPEN + ['HOME'], SIM_STORE=st)
    r = run(board(AQA) + OPEN, SIM_STORE=st)
    check('... and after a restart with AQA: u0', SUB0 in r['t'] and SUB1 not in r['t'], [ascii(x) for x in r['t']])

#--- 4. its Formulae -----------------------------------------------------------------------------------------------------
F = 'HOME SQRT DOWN DOWN DOWN DOWN EXE'
r = run(F, GCSE)
check('Formulae: the sheet, Must Know, Exact Values', r['t'] == [FM, '1', 'Formulae Sheet', '2', 'Must Know', '3', 'Exact Values'], j(r))
def pieces(k, b=GCSE):
    out = []
    for f in run(k + ' DOWN' * 70, b)['frames'][len(k.split()):]:
        for x in f:
            if x and x not in out: out.append(x)
    return out
sheet, know = pieces(F + ' EXE'), pieces(F + ' DOWN EXE')
check('the sheet is the one AQA and Edexcel list as GCSE: Formulae', sheet[1:] == pieces('HOME SQRT DOWN DOWN DOWN EXE DOWN DOWN EXE', AQA)[1:])
PAGE = 'gcseboard_pages.txt'
text = '\n'.join(ascii(x) for x in sheet + know) + '\n'
if UPDATE: open(PAGE, 'w').write(text)
check('both pages as pinned (%s)' % PAGE, os.path.exists(PAGE) and open(PAGE).read() == text)
S, K = ' '.join(sheet), ' '.join(know)
for n, w in (('the sheet (AQA insert 2027, Pearson Exam Aid 2026)', ['Area of a trapezium', 'Volume of a prism', 'Circumference of a circle', 'Area of a circle', 'Quadratic formula', 'sin A', 'sine rule', 'cosine rule', 'Area of triangle',
                         'Total accrued', 'P(A or B)=P(A)+P(B)-P(A and B)', 'P(A and B)=P(A given B)P(B)']),): check(n, all(x in S for x in w), [x for x in w if x not in S])
w = ['Arc length', 'Area of a sector', 'Exterior angles', 'Speed', 'Density', 'Pressure', 'Percentage change', 'Inverse proportion', 'Perpendicular lines', 'Circle, centre (0, 0)', 'nth term', 'frequency density',
     'Interquartile range', 'Given in the question', 'Sphere', 'v=u+at']
check('Must Know', all(x in K for x in w), [x for x in w if x not in K])
bad = [x for x in ('dy/dx', 'radian', '\xe5\x51', 'A-level', 'AQA', 'Edexcel') if x in S + K + run(F + ' UP EXE TOOLS', GCSE)['all']]
check('no A-level words there', not bad, bad)
check('Exact Values in degrees with Calculate in radians', '30\x9c' in run(F + ' UP EXE', GCSE, SIM_RAD='1')['t'], run(F + ' UP EXE', GCSE, SIM_RAD='1')['t'])
for w, want in (('must know', 'Must Know'), ('gcse formulae', 'Formulae Sheet')):
    r = run(['HOME', 'CATALOG'] + word(w) + ['EXE'], GCSE)
    check('HOME search %s opens %s' % (w.upper(), want), want in r['t'], j(r))
h = run('HOME EXE SHIFT TOOLS' + ' PGDOWN' * 40, GCSE)['all']
check('Help says what GCSE has', 'the sheet you get in the GCSE exam' in h and 'formulae booklet' not in h)

#--- 5. right with Edexcel and GCSE ----------------------------------------------------------------------------------
IT = '2 DOWN DOWN DOWN DOWN DOWN DOWN EXE 3 3 MINUS 3 FRAC 2 RIGHT SHIFT EXP XTT RPAR EXE EXE DOWN EXE 4 EXE EXE EXE' + ' DOWN' * 14
a, e, g = (run(IT, b)['all'] for b in (AQA, EDX, GCSE))
check('iteration: GCSE is told it has not settled, as Edexcel', 'Not settled yet' in e and 'Not settled yet' in g and 'Not settled yet' not in a)
check('iteration: no g\'(x) with GCSE', "g'" in a and "g'" in e and "g'" not in g)
CD = ['HOME', '1', 'SHIFT', 'CATALOG'] + word('binomialcd') + ['EXE'] + '3 COMMA 8 COMMA 2 0 COMMA 0 DOT 4'.split()
OPT = ['HOME', 'CATALOG'] + word('question') + ['EXE'] + word('optimisation') + 'EXE DOWN 5 EXE DOWN DOWN EXE TOOLS EXE'.split()
IND = ['HOME', 'CATALOG'] + word('question') + ['EXE'] + word('conditional') + 'EXE EXE 0 DOT 5 EXE DOWN DOWN DOWN DOWN OK DOWN EXE'.split()
for n, b in (('AQA', AQA), ('Edexcel', EDX), ('GCSE', GCSE)):
    f = b != AQA
    r = run(CD, b)
    check('%s: BinomialCD(3,8,20,0.4: %s' % (n, 'one more is right, the comma stepped over' if f else 'as it was'), ('One more is right' in j(r), any(x.endswith('0.4)') for x in r['t'])) == (f, f), j(r))
    r = run(OPT, b)
    check('%s: the Working starts with %s' % (n, 'Radius=' if f else 'Given='), ('Radius=5' in j(r), 'Given=5' in j(r)) == (f, not f), j(r))
    r = run(IND + ['DOWN'] * (7 if b == EDX else 3) + ['EXE'], b)      # (two rows under Independent, and Edexcel's four more)
    check('%s: Independent and one probability: the message' % n, 'Missing Value' in r['t'] and ('Independent: give one more' in j(r)) == f, j(r))
    p = subprocess.run([SIM, '--cas', 'factor(sin(X/2)^2)'], capture_output=True, env=dict({k: v for k, v in os.environ.items() if not k.startswith('SIM_')}, SIM_CASTEXT='1', SIM_BOARD=str(b)))
    check('%s: the square of sin(x/2) %s' % (n, 'in brackets' if f else 'as it was'), (p.stderr.split(b'\n')[0][:1] == b'(') == f, ascii(p.stderr[:60]))
#--- 6. the frames -------------------------------------------------------------------------------------------------------
FR = 'gcseboard_frames'
SHOTS = [('list', ROW + 'EXE', {}), ('tour', Q, dict(SIM_ONBOARD='1')), ('database', 'HOME SQRT', {}), ('formulae', F, {}), ('must_know', F + ' DOWN EXE', {}), ('format', FMT + ' UP', {})]
SHOTS = [(n + s, k, dict(e, **x)) for n, k, e in SHOTS for s, x in (('', {}), ('_oled', dict(SIM_THEME='oled')))]
if UPDATE: os.makedirs(FR, exist_ok=True)
with ThreadPoolExecutor(4) as ex: got = list(ex.map(lambda s: run(s[1], GCSE, **s[2])['img'], SHOTS))
for (n, k, e), p in zip(SHOTS, got):
    im, path = Image.open(io.BytesIO(p)).convert('RGB'), '%s/%s.png' % (FR, n)
    if UPDATE: im.save(path)
    check('frame ' + n, os.path.exists(path) and Image.open(path).convert('RGB').tobytes() == im.tobytes())
print('passed %d of %d' % (passed, total))
