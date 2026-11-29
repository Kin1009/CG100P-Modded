#!/usr/bin/env python3
"""The shared Settings popup (src/settings.c) and the modes it sets, against the
real OS.   settingstest.py [-v] [word ...]   -v: sheets in conform/settings

  calc    Calculate/tab0/settings/* (50): the whole screen
  lists   every other app's main Settings list (its first tab's frames), shown
          from Calculate through the simulator's SIM_SETTINGS hook: the popup's
          inside only (the screen behind is the app's own)
  modes   screens from the real OS (tests/settingsref/, saved with emu.sh) for
          Sci, Norm2, engineering symbols, Fraction Result a b/c, pi/root
          Result off and Show Option Numbers off: the whole screen
  cfg     CG100P.CFG: today's 12-byte file is read, a damaged one is ignored,
          settings survive a restart
Prints "exact: N of M"."""
import json, sys, numpy as np, subprocess, io, os, collections, struct, tempfile
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
from conform import cursor_mask
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']
index = json.load(open('ref/scrape/index.json'))

# settings.h SA_*: app -> number
APPS = {'Equation': 1, 'Distribution': 2, 'Statistics': 3, 'Graph&Table': 4, 'Num Ineq': 5,
        'Recursion': 6, 'Conic Graphs': 7, '3D Graph': 8, 'Dyna Graph': 9, 'Spreadsheet': 10,
        'Financial': 11, 'Geometry': 12, 'Prob Sim': 13}
BASE = '1 AC TOOLS 3 OK '
DOWN8 = 'DOWN DOWN DOWN DOWN DOWN DOWN DOWN '
SCI3 = BASE + 'SETTINGS 3 2 DOWN DOWN OK '
MIXED = BASE + 'SETTINGS 4 DOWN OK '
NOROOT = MIXED + 'BACK SETTINGS 6 '
# (name, keys, rows compared from). The status bar alone (rows 0-22) where the
# history under it is laid out by calc.c a few pixels off the OS's
MODES = [
    ('sub_sci', BASE + 'SETTINGS 3 2 DOWN DOWN OK', 23),
    ('disp_sci3', SCI3 + 'BACK', 0),
    ('after_mixed', MIXED, 0),
    ('pirt_off', NOROOT, 0),
    ('mixed73', NOROOT + 'BACK FRAC 7 DOWN 3 RIGHT EXE', 0),
    ('mixed73_fmt', NOROOT + 'BACK FRAC 7 DOWN 3 RIGHT EXE FORMAT', 0),
    ('pirt_sqrt8', NOROOT + 'BACK FRAC 7 DOWN 3 RIGHT EXE FORMAT SQRT 8 EXE', 0),
    ('eng', BASE + 'SETTINGS 3 4 BACK BACK 1 5 0 0 0 EXE DOT 0 0 0 0 1 2 EXE', 23),
    ('optoff', BASE + 'SETTINGS ' + DOWN8 + 'OK', 0),
    ('optoff_tools', BASE + 'SETTINGS ' + DOWN8 + 'OK BACK TOOLS', 0),
    ('norm2', BASE + 'SETTINGS 3 3 2 BACK BACK 1 DIV 2 0 0 EXE 2 PLUS 3 EXE', 0),
]
# status bar only: (name, keys)
STATUS = [('sci3', SCI3 + 'BACK BACK')] + \
    [('st_fix%d' % n, BASE + 'SETTINGS 3 1 ' + 'DOWN ' * n + 'OK') for n in range(4, 10)]

def q(im):
    a = np.asarray(im.convert('RGB'), int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

def screen(keys, env=None):
    e = dict(os.environ, SIM_VANILLA='1', **(env or {}))
    r = subprocess.run(['sim/sim'] + keys, capture_output=True, timeout=20, env=e)
    if r.returncode or not r.stdout: return None
    return Image.open(io.BytesIO(r.stdout)).convert('RGB')

def diff(name, ref, got, box):
    if got is None: return -1
    ima = Image.open(ref).convert('RGB')
    ink = lambda im: np.asarray(im, dtype=np.int32).sum(axis=2) < 200
    d = (q(ima) != q(got)).any(axis=2) & ~(cursor_mask(ink(ima)) | cursor_mask(ink(got)))
    m = np.zeros(d.shape, bool)
    x0, y0, x1, y1 = box
    m[y0:y1, x0:x1] = True
    d &= m
    n = int(d.sum())
    if sheet and n:
        s = Image.new('RGB', (384 * 3 + 8, 216), (90, 90, 90))
        s.paste(ima, (0, 0)); s.paste(got, (388, 0))
        p = np.zeros((216, 384, 3), np.uint8); p[d] = (255, 0, 0)
        s.paste(Image.fromarray(p), (776, 0))
        os.makedirs('conform/settings', exist_ok=True)
        s.save('conform/settings/' + name.replace('/', '_').replace(' ', '')[:150] + '.png')
    return n

FULL, STATUSBAR, PANEL = (0, 0, 384, 216), (0, 0, 384, 23), (31, 40, 355, 196)
tests = []      # (group, name, keys, env, ref, box)
for x in index:
    p = x['path'].split('/')
    if p[0] == 'Calculate' and p[1:3] == ['tab0', 'settings']:
        tests.append(('calc', x['path'], x['keys'], None, 'ref/scrape/frames/%s.png' % x['frame'], FULL))
    elif p[0] in APPS and p[-2:-1] == ['settings'] and p[-3] == 'tab0' and p[-1].split(':')[0].isdigit():
        k = x['keys']
        after = k[len(k) - k[::-1].index('SETTINGS'):]
        if all(a == 'DOWN' for a in after):
            tests.append(('lists', x['path'], ['1', 'AC', 'SETTINGS'] + after,
                          {'SIM_SETTINGS': str(APPS[p[0]])}, 'ref/scrape/frames/%s.png' % x['frame'], PANEL))
for name, keys, top in MODES:
    tests.append(('modes', name, keys.split(), None, 'settingsref/%s.png' % name,
                  (0, 0, 384, 216) if not top else (0, top, 384, 216)))
for name, keys in STATUS:
    tests.append(('modes', name + ' status', keys.split(), None, 'settingsref/%s.png' % name, STATUSBAR))
tests.append(('modes', 'eng status', MODES[7][1].split(), None, 'settingsref/eng.png', (76, 0, 384, 23)))
if words: tests = [t for t in tests if any(w in t[0] + '/' + t[1] for w in words)]

with ThreadPoolExecutor(16) as ex:
    res = list(ex.map(lambda t: diff(t[1], t[4], screen(t[2], t[3]), t[5]), tests))
groups = collections.OrderedDict()
good = total = 0
for t, n in zip(tests, res):
    g = groups.setdefault(t[0] if t[0] != 'lists' else 'lists ' + t[1].split('/')[0], [0, 0])
    g[1] += 1; total += 1
    if n == 0: g[0] += 1; good += 1
    elif words: print('%-90s %s' % (t[1][:90], 'CRASH' if n < 0 else n))

def cfg_tests():
    """CG100P.CFG through the simulator's file store"""
    out = []
    with tempfile.TemporaryDirectory() as d:
        env = {'SIM_STORE': d}
        f = os.path.join(d, 'CG100P.CFG')
        popup = '1 AC SETTINGS'.split()
        factory = screen(popup)
        def same(a, b): return a is not None and b is not None and (q(a) == q(b)).all()
        # today's file: magic "CG12", angle=Degree
        old = struct.pack('<I8B', 0x43473132, 1, 0, 0, 0, 0, 0, 0, 0)   # the host's byte order
        open(f, 'wb').write(old)
        deg = screen(popup, env)
        want = screen('1 AC SETTINGS 1 1'.split())
        out.append(('old file read', same(deg, want)))
        # change a setting, restart: it is still there, in the new format
        os.remove(f)
        screen('1 AC SETTINGS 3 1 DOWN DOWN DOWN OK BACK BACK'.split(), env)
        saved = os.path.exists(f) and open(f, 'rb').read(4) == struct.pack('<I', 0x43473133)
        out.append(('new file written', saved))
        out.append(('kept over a restart', same(screen(popup, env),
                    screen('1 AC SETTINGS 3 1 DOWN DOWN DOWN OK BACK BACK SETTINGS'.split()))))
        data = bytearray(open(f, 'rb').read()) if os.path.exists(f) else bytearray(100)
        for what, bad in (('flipped byte ignored', data[:20] + bytes([data[20] ^ 1]) + data[21:]),
                          ('short file ignored', data[:30]), ('empty file ignored', b''),
                          ('noise ignored', bytes(range(100)))):
            open(f, 'wb').write(bytes(bad))
            out.append((what, same(screen(popup, env), factory)))
    return out

if not words or any('cfg' in w for w in words):
    for name, ok in cfg_tests():
        g = groups.setdefault('cfg', [0, 0]); g[1] += 1; total += 1
        if ok: g[0] += 1; good += 1
        elif words: print('cfg', name, 'FAIL')
for g, (a, b) in groups.items(): print('  %-28s %4d / %4d' % (g, a, b))
print('exact: %d of %d' % (good, total))
