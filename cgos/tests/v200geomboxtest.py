#!/usr/bin/env python3
"""GEOMBOX: Geometry's toolbox (src/geom_box.inc), the + 's own screens; v101geomtest has the OS's, with the + off.
    v200geomboxtest.py [-v]
1. start    an empty drawing asks what to draw: 1 to 5, arrows and EXE, BACK puts it away; not with the + off
2. steps    the status bar's next step for every drawing tool; the bubble's length against the pointer's own way
3. selected what it is and its measurement, worked out here from the points
4. measure  VARIABLE: every value of a segment, a circle and a triangle against the same sums; typing, EXE's lock
5. tools    a number, the arrows and ALPHA's letters open the same card; every card opens what Casio's own list does
6. themes   every theme: readable (SIM_THEMECHECK); Full Screen
Prints 'passed N of M'."""
import math, os, re, subprocess, sys, tempfile
import scratch
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '..', 'sim', 'build', 'sim')
VERB = '-v' in sys.argv
passed = total = 0
def check(name, ok, info=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if VERB or not ok: print('%-4s %s %s' % ('ok' if ok else 'FAIL', name, info if not ok else ''))
def run(keys, plus=True, **kw):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env.update(SIM_APP='os', SIM_TEXTLOG='1', **kw)
    if not plus: env['SIM_VANILLA'] = '1'
    p = subprocess.run([SIM] + ('COMMA ' + keys).split(), capture_output=True, timeout=120, env=env, cwd=scratch.DIR)
    return p.returncode, p.stdout, p.stderr.decode('latin-1')
def texts(keys, **kw):
    err = run(keys, **kw)[2]
    i = err.rfind('\nKEY ')
    return [l.split(' ', 3)[3].replace('\\x87', '-') for l in err[max(i, 0):].splitlines() if l.startswith('TEXT ') and len(l.split(' ', 3)) == 4]
def has(name, keys, *want, no=(), **kw):
    t = texts(keys, **kw)
    check(name, all(w in t for w in want) and not any(w in t for w in no), (want, no, t))
def n(k, c): return ' '.join([k] * c)
def go(dx, dy):                 # an arrow is 3 px, 25 px a unit
    return ' '.join(x for x in (n('RIGHT' if dx > 0 else 'LEFT', abs(dx)), n('UP' if dy > 0 else 'DOWN', abs(dy))) if x)
U = 3 / 25
def num(v):
    s = '%.4f' % v
    return s.rstrip('0').rstrip('.')

#--- 1. start ----------------------------------------------------------------------------------------
ASK = 'What do you want to draw?'
has('an empty drawing asks', '', ASK, 'Triangle', 'Circle', 'Segment', 'Rectangle', 'Point')
check('not with the + off', ASK not in texts('', plus=False) and 'Press [TOOLS]' in texts('', plus=False))
FIRST = ('Triangle: put a corner', 'Circle: put the center', 'Segment: put the 1st point', 'Rectangle: put a corner', 'Point: put it')
for i, w in enumerate(FIRST):
    has('%d: %s' % (i + 1, w), str(i + 1), w, no=(ASK,))
    check('... the arrows and EXE too', run(' '.join(['RIGHT'] * i + ['EXE']))[1] == run(str(i + 1))[1])
has('BACK puts the question away', 'BACK', 'Geometry', no=(ASK,))
has('VARIABLE on nothing says what to do', 'BACK VARIABLE', 'Point at something first')

#--- 2. steps ----------------------------------------------------------------------------------------
KEYS = '1 2 3 4 5 6 7 8 9 0'.split() + ['ALPHA ' + k for k in ('XTT', 'FRAC', 'SQRT', 'POW', 'SQUARE')]
TOOL = {'Point': 0, 'Segment': 1, 'Line': 2, 'Ray': 3, 'Vector': 4, 'Circle': 5, 'Arc': 6, 'Semicircle': 7, 'Triangle': 8, 'Isosceles': 9, 'Rectangle': 10, 'Square': 11, 'Polygon': 12}
def tool(name): return 'TOOLS ' + KEYS[TOOL[name]]
for t in ('Segment', 'Line', 'Ray', 'Vector', 'Semicircle', 'Polygon'):
    has(t + ': two points', tool(t) + ' OK RIGHT RIGHT RIGHT RIGHT', t + ': put the 2nd point')
for t in ('Triangle', 'Isosceles', 'Rectangle', 'Square'):
    has(t + ': two corners', tool(t) + ' OK RIGHT RIGHT RIGHT RIGHT', t + ': now the opposite corner')
has('Circle: how wide', tool('Circle') + ' OK RIGHT RIGHT RIGHT RIGHT', 'Circle: now how wide')
has('Arc: its start, its end', tool('Arc') + ' OK ' + go(9, 0), 'Arc: put the start')
has('... its end', tool('Arc') + ' OK ' + go(9, 0) + ' OK ' + go(0, 9), 'Arc: put the end')
has('Polygon: back on the first closes it', '%s OK %s OK %s OK %s' % (tool('Polygon'), go(9, 0), go(0, 9), go(-5, 4)), 'Polygon: point 4, or back on the 1st')
def two(v):
    s = '%.2f' % v
    return s[:-3] if s.endswith('.00') else s
for dx, dy in ((10, 0), (7, 5), (-12, 9), (-4, -11), (25, 0)):
    has('the bubble: %d right, %d up' % (dx, dy), '%s OK %s' % (tool('Segment'), go(dx, dy)), 'Length ' + two(math.hypot(dx, dy) * U))
has('... a radius', '%s OK %s' % (tool('Circle'), go(8, 6)), 'Radius ' + two(10 * U))
has('... a slope', '%s OK %s' % (tool('Line'), go(8, 6)), 'Slope 0.75')

#--- 3. selected, 4. measure -------------------------------------------------------------------------
def seg(dx, dy): return '%s OK %s OK BACK %s OK' % (tool('Segment'), go(dx, dy), go(-dx // 2, -dy // 2))
SEG = seg(20, 10)
L = math.hypot(20, 10) * U
has('a segment chosen: its name and length', SEG, 'Segment AB', 'Length', num(L))
has('AC lets go of it', SEG + ' AC', no=('Segment AB',))
has('its values', SEG + ' VARIABLE', 'Length', num(L), 'Slope', '0.5', 'Equation', 'Name')
has('VARIABLE takes what is under the pointer', '%s OK %s OK BACK %s VARIABLE' % (tool('Segment'), go(20, 10), go(-10, -5)), 'Length', num(L))
has('a length typed: the figure follows, locked', SEG + ' VARIABLE 5 EXE', '5', 'Unlock')
has('... BACK leaves it as it was', SEG + ' VARIABLE 5 BACK', num(L), 'Lock', no=('5',))
has('... a sum', SEG + ' VARIABLE 1 PLUS 1 DIV 2 EXE', '1.5')
has('EXE locks', SEG + ' VARIABLE EXE', num(L), 'Unlock')
has('EXE again unlocks', SEG + ' VARIABLE EXE EXE', num(L), 'Lock')
has('RIGHT, a slope typed: the length stays', SEG + ' VARIABLE RIGHT 2 EXE', '2', num(L))
check('LEFT, RIGHT: as it was', run(SEG + ' VARIABLE LEFT RIGHT')[1] == run(SEG + ' VARIABLE')[1])
check('RIGHT goes round', run(SEG + ' VARIABLE RIGHT RIGHT RIGHT RIGHT')[1] == run(SEG + ' VARIABLE')[1])
has('BACK shuts them', SEG + ' VARIABLE BACK', 'Segment AB', no=('Equation',))
has('TOOLS there: put it on the drawing', SEG + ' VARIABLE TOOLS', 'Put it on the drawing')
has('... it is on the drawing', SEG + ' VARIABLE TOOLS 1', 'Measurement')
CIRC = '%s OK %s OK BACK %s OK VARIABLE' % (tool('Circle'), go(10, 0), go(0, 4))
R = 10 * U
has('a circle: its radius', CIRC, 'Radius', num(R), 'Area')
has('... its circumference', CIRC + ' RIGHT', num(2 * math.pi * R), '12\\xe6O/5')     # (and 12 pi / 5)
has('... its area', CIRC + ' RIGHT RIGHT', num(math.pi * R * R))
has('... an area typed: the radius with it', CIRC + ' RIGHT RIGHT 9 EXE LEFT LEFT', num(math.sqrt(9 / math.pi)))
TRI = '%s OK %s OK BACK %s ALPHA VARIABLE' % (tool('Triangle'), go(25, 16), go(-25, -16))
has('a triangle: its perimeter and area', TRI, 'Perimeter', 'Area', num(25 * 16 * U * U / 2))
has('0: Key Help, as ever', 'BACK 0', 'Key Help')

#--- 5. tools ----------------------------------------------------------------------------------------
TABS = (15, 8, 8, 15, 15)
P = SEG                         # (something is selected)
def pic(k): return run(P + ' ' + k)[1]
jobs = []
for tab, m in enumerate(TABS):
    t = 'TOOLS ' + 'NEXTTAB ' * tab
    for i in range(m): jobs.append((tab, i, t + KEYS[i], t + n('RIGHT', (i - 1) % 15 if not tab else i) + ' EXE'))      # (Draw opens on the last one used: Segment)
with ThreadPoolExecutor(8) as ex: res = list(ex.map(lambda j: (pic(j[2]), pic(j[3])), jobs))
for (tab, i, a, b), (x, y) in zip(jobs, res): check('tab %d card %d: its number and the arrows open the same' % (tab + 1, i + 1), x and x == y)
check('... and not all alike', len({x for x, y in res}) > 40, len({x for x, y in res}))
has('File > 3: a file name', P + ' TOOLS PREVTAB 3', 'Save to Main Memory')
has('Build > 3: a midpoint', P + ' TOOLS NEXTTAB 3', 'C')
has('Build with nothing chosen says what is needed', '1 OK %s OK BACK TOOLS NEXTTAB 1' % go(20, 10), 'First select a segment.')
has('Move > 8: Animate\'s list', P + ' TOOLS NEXTTAB NEXTTAB 8', 'Add Animation', 'Go (once)')
has('Draw > D: how many sides', 'TOOLS ALPHA POW', 'Number of Sides')
has('... in a strip', 'TOOLS ALPHA POW 6', '3 to 12')
has('View Window: the same strip', 'TOOLS PREVTAB PREVTAB 7 DOWN EXE', 'Leave it')
has('File > E: Settings', 'TOOLS PREVTAB ALPHA SQUARE', 'Settings', 'Grid')
check('NEXTTAB five times: the first page', run('TOOLS NEXTTAB NEXTTAB NEXTTAB NEXTTAB NEXTTAB')[1] == run('TOOLS')[1])
check('BACK shuts TOOLS', run(P + ' TOOLS BACK')[1] == run(P)[1])
check('a number past the last does nothing', run('TOOLS NEXTTAB 9')[1] == run('TOOLS NEXTTAB')[1])

#--- 6. themes ---------------------------------------------------------------------------------------
out = subprocess.run([SIM, '--palettes'], capture_output=True, text=True, env=dict(os.environ, SIM_APP='os')).stdout
NT = int(re.search(r'THEMES (\d+)', out).group(1))
names = [l[4:].split('|')[1] for l in out.splitlines() if l.startswith('PAL ')]
SCR = {'start': '', 'step': tool('Segment') + ' OK ' + go(12, 7), 'on a point': '%s OK %s OK' % (tool('Segment'), go(12, 7)), 'selected': SEG, 'measure': SEG + ' VARIABLE',
       'typing': SEG + ' VARIABLE 5', 'equation': SEG + ' VARIABLE RIGHT RIGHT', 'drag': SEG + ' XTT ' + go(3, 5), 'draw': 'TOOLS', 'build': 'TOOLS NEXTTAB 9', 'move': 'TOOLS NEXTTAB NEXTTAB',
       'view': 'TOOLS PREVTAB PREVTAB', 'file': 'TOOLS PREVTAB', 'list': SEG + ' VARIABLE TOOLS', 'message': SEG + ' AC TOOLS NEXTTAB 1', 'zoom box': SEG + ' TOOLS PREVTAB PREVTAB 4 OK ' + go(8, -6)}
def theme(a):
    t, k = a
    lg = os.path.join(tempfile.gettempdir(), 'geombox_%d_%d_%s.log' % (os.getpid(), t, k.replace(' ', '_')))
    rc = run(SCR[k], SIM_THEME=str(t), SIM_THEMECHECK='1', SIM_THEMELOG=lg)[0]
    bad = open(lg).read().strip() if os.path.exists(lg) else ''
    if os.path.exists(lg): os.remove(lg)
    return rc, bad
for k in SCR:
    with ThreadPoolExecutor(8) as ex: res = list(ex.map(theme, [(t, k) for t in range(1, NT)]))
    bad = [(names[t + 1], rc, b[:200]) for t, (rc, b) in enumerate(res) if rc or b]
    check('%s in every theme (%d)' % (k, NT - 1), not bad, bad[:3])
    rc, o, _ = run(SCR[k], SIM_FULL='1')
    check('%s in Full Screen' % k, rc == 0 and o)
print('v200geomboxtest: passed %d of %d' % (passed, total))
