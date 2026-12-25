#!/usr/bin/env python3
"""V110AUDITGRAPH: the graph apps (Graph&Table, Geometry, Conic Graphs, Dyna Graph, 3D Graph) before 2.0.0.
1. v110auditgraph_ref/: frames of the real OS 02.20 (cgemu --os) at key sequences from HOME; every one differed from
   CG100+ before the job (keys.txt: the frame, the simulator's keys). + off, from HOME, the same pixels (the cursor
   and the scroll bar's columns are left out, as in conform.py; up to 12 pixels: a curve's dot).
2. With the + on: what only CG100+ has, read from the text the screen draws."""
import io, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
from conform import cursor_mask, list_strip_mask
SIM = os.environ.get('SIM') or os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v110auditgraph_ref')
BASE = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}

def sim(keys, **env):
    r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(BASE, SIM_APP='os', **env), timeout=120)
    return r
def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)
def diff(a, b):
    d = (q(a) != q(b)).any(axis=2)
    d &= ~list_strip_mask(d)
    if d.any():
        ka, kb = ((np.asarray(i) < 8).all(axis=2) for i in (a, b))
        d &= ~(cursor_mask(ka) | cursor_mask(kb))
        d[:23, 340:] = False                # the busy mark and the tabs' arrow
    return int(d.sum())

def frame(line):
    n, keys = line.split(' ', 1)
    try:
        r = sim(keys, SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0')
        px = diff(Image.open(os.path.join(REF, n + '.png')).convert('RGB'), Image.open(io.BytesIO(r.stdout)).convert('RGB'))
    except Exception as e:
        return n, keys, str(e)[:60]
    return n, keys, None if px <= 12 else '%d px' % px

G = '5 XTT SQUARE EXE NEXTTAB EXE '
TB = '5 XTT EXE DOWN DOWN EXE '
AB = '5 ALPHA XTT XTT SQUARE PLUS ALPHA FRAC EXE NEXTTAB EXE '
RR = '5 UP OK 1 2 DOWN COS XTT RPAR EXE NEXTTAB EXE '
# name, keys, what the screens must say, what they must not
CHECKS = []
def text(name, keys, want=(), no=(), **env):
    CHECKS.append((name, keys, want, no, env))

text('no y= graph: Key Points says so', RR + 'TOOLS 2 0', ['No Graph', 'Type a y= function first'])
text('no y= graph: the area says so', RR + 'TOOLS 2 5 1', ['No Graph'])
text('table: pi, not 7', TB + 'SHIFT 7 EXE', ['3.141592654'])
text('table: sin of 1 (degrees)', TB + 'SIN 1 EXE', ['0.0174'])
text('table: a value that is an error says so', TB + '1 FRAC 0 EXE', ['Math ERROR'])
text('table: a value from 10^9 on is a value', '5 EXP XTT EXE DOWN DOWN EXE 2 5 EXE RIGHT', ['7.2\\x0f10'], ['ERROR'])
text('Trace: a value from 10^9 on is a value', '5 1 2 3 4 5 6 7 8 9 0 1 2 3 XTT EXE NEXTTAB EXE TOOLS 3 5 EXE', ['6.17283945'], ['ERROR'])
text('table: DEL deletes the row', TB + 'DEL DEL DEL', ['4'], [])
text('table: AC asks', TB + 'AC', ['Delete Table?'])
text('table: OK is the View Window', TB + 'OK', ['View Window', 'Pre-set Windows'])
text('Graph Points: no Graph Solve', TB + 'TOOLS 2 EXE TOOLS', ['Trace', 'Sketch', 'Pan'], ['Graph Solve', 'Modify'])
text('Trace: SHIFT 7 is pi', G + 'TOOLS 3 SHIFT 7 EXE', ['X=3.14159'])
text('area: SHIFT 7 is pi', G + 'TOOLS 2 5 1 0 EXE SHIFT 7 EXE', ['UPPER=3.14159'])
text('Tangent: SHIFT 7 is pi', G + 'TOOLS 6 2 SHIFT 7 EXE', ['X=3.14159'])
text('Modify: EXE opens the value', AB + 'TOOLS 4 EXE', ['a:'])
text('Modify: Copy over a row that is off, not one that is on', AB + 'TOOLS 4 TOOLS 1 1', ['Expression in use'])
text('View Window: a digit after SHIFT picks no row', '5 XTT EXE NEXTTAB EXE TOOLS SHIFT 3', ['Graph Solve'], ['coordinates'])
text('conic: sin in a value', '8 OK NEXTTAB SIN 1 EXE', ['0.0174524'])

# (FIXPEEK) Casio's edge of the hidden tab bar at the bottom right of a moved graph: there with the + off, not with it on
CORNER = [(keys, plus) for keys in ('RIGHT', 'DOWN DOWN', 'PLUS') for plus in (False, True)]
def corner(c):
    keys, plus = c
    im = Image.open(io.BytesIO(sim('HOME 5 XTT SQUARE EXE NEXTTAB OK ' + keys, **({} if plus else dict(SIM_VANILLA='1'))).stdout)).convert('RGB')
    dark = sum(sum(im.getpixel((x, 213))) < 60 for x in range(340, 376))
    want = 'no edge' if plus else 'the edge'
    return 'tab edge, + ' + ('on' if plus else 'off'), keys, None if (dark < 6 if plus else dark == 36) else '%s wanted, %d of 36 black' % (want, dark)
def words(c):
    name, keys, want, no, env = c
    try:
        r = sim(keys, SIM_TEXTLOG='1', **env)
        t = r.stderr.decode('latin-1')
    except Exception as e:
        return name, keys, str(e)[:60]
    miss = [w for w in want if w not in t]
    bad = [w for w in no if w in t]
    return name, keys, None if r.returncode == 0 and not miss and not bad else 'rc %d, missing %s, not wanted %s' % (r.returncode, miss, bad)

if __name__ == '__main__':
    lines = [l.rstrip('\n') for l in open(os.path.join(REF, 'keys.txt')) if l.strip()]
    with ThreadPoolExecutor(int(os.environ.get('JOBS', '8'))) as ex:
        res = list(ex.map(frame, lines)) + list(ex.map(words, CHECKS)) + list(ex.map(corner, CORNER))
    ok = 0
    for n, keys, why in res:
        if why: print('FAIL', n, keys, '->', why)
        else: ok += 1
    print('v110auditgraphtest: passed %d of %d' % (ok, len(res)))
    sys.exit(ok != len(res))
