#!/usr/bin/env python3
"""V103THEME2: contact sheets of a theme over the screens everyone sees (before / after pictures).
    tests/v103theme2sheets.py OUT.png THEME [THEME ...] [--sim SIM] [--screens a,b,c] [--zoom X,Y,W,H,K] [--daily]
THEME: a palette's number. One column per theme, one row per screen (or with one theme: a grid of screens,
4 across). --zoom: also writes OUT-zoom.png, the box X,Y,W,H of each screen scaled K times (nearest).
--daily: a row per theme of the screens seen every day, the whole panel (SIM_FRAMEDIR): HOME as it goes off,
the power-off effect's frames 30, 45 and 60, the black it ends on, the first frame after ON, and HOME again."""
import io, os, sys, subprocess, tempfile, shutil
import scratch
from concurrent.futures import ThreadPoolExecutor
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
args = sys.argv[1:]
def opt(name, d=None):
    if name in args:
        i = args.index(name); v = args[i + 1]; del args[i:i + 2]; return v
    return d
SIM = os.path.abspath(opt('--sim', os.path.join(HERE, '../sim/build/sim')))
ONLY = opt('--screens')
ZOOM = opt('--zoom')
DAILY = '--daily' in args
if DAILY:
    args.remove('--daily')
OUT, THEMES = args[0], args[1:]
_pal = subprocess.run([SIM, '--palettes'], capture_output=True, text=True, env=dict(os.environ, SIM_APP='os')).stdout
NAME = {l[4:].split('|')[0]: l[4:].split('|')[1] for l in _pal.splitlines() if l.startswith('PAL ')}
lab = lambda t: NAME.get(t, t)
W = lambda ms: 'wait=%d' % ms
PT = ['SQRT', 'OK']
SCREENS = [   # (name, keys from HOME, extra env)
    ('HOME', ['wait=100'], {}),
    ('HOME page 2', ['PGDOWN'], {}),
    ('HOME search', ['CATALOG'], {}),
    ('Calculate', 'OK 1 FRAC 2 RIGHT PLUS SQRT 3 EXE SIN 3 0 EXE 2 POW'.split(), {}),
    ('Calculate Tools', ['OK', 'TOOLS'], {}),
    ('Catalog', ['OK', 'CATALOG'], {}),
    ('Settings', ['OK', 'SETTINGS'], {}),
    ('Equation', ['2'], {}),
    ('Graph functions', '5 XTT SQUARE MINUS 2 EXE SIN XTT EXE'.split(), {}),
    ('Graph', '5 XTT SQUARE MINUS 2 EXE SIN XTT EXE NEXTTAB EXE'.split(), {}),
    ('Distribution', ['3'], {}),
    ('Statistics', '4 1 EXE 2 EXE 3 EXE'.split(), {}),
    ('Periodic Table', PT, {}),
    ('Periodic Table Tools', PT + ['TOOLS'], {}),
    ('System', ['TAN'], {}),
    ('CG100+ page', ['TAN', 'UP', 'EXE'], {}),
    ('Theme picker', ['TAN', 'UP', 'EXE', 'OK'], {}),
    ('Spreadsheet', ['FRAC', '1', 'EXE', '2', 'EXE', 'DOWN', 'RIGHT'], {}),
    ('Prob Sim', ['SIN', W(800)], {}),
    ('Question', ['0', 'SIN', 'TAN'], {}),
    ('Spreadsheet Stats', ['FRAC', 'NEXTTAB', 'OK'], {}),
    ('Spreadsheet Tools', ['FRAC', 'TOOLS'], {}),
    ('Prob Sim Tools', ['SIN', W(800), 'OK', W(500), 'TOOLS'], {}),
    ('Picker', ['TAN', 'UP', 'EXE', 'OK'], {}),
    ('Picker moved', ['TAN', 'UP', 'EXE', 'OK', 'DOWN'], {}),
]
if ONLY:
    want = ONLY.split(',')
    SCREENS = [s for s in SCREENS if s[0] in want] + [s for s in SCREENS if s[0] not in want and False]
    SCREENS.sort(key=lambda s: want.index(s[0]))

def render(job):
    (name, keys, extra), theme = job
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP='os', SIM_RAD='1', SIM_LOWER='0', SIM_THEME=theme, **extra)
    tmp = tempfile.mkdtemp(); e['SIM_STORE'] = tmp
    try:
        p = subprocess.run([SIM] + keys, capture_output=True, timeout=300, env=e)
        return Image.open(io.BytesIO(p.stdout)).convert('RGB')
    except Exception:
        return Image.new('RGB', (396, 224), (255, 0, 0))
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

if DAILY:
    COLS = ['HOME (off: frame 0)', 'frame 30', 'frame 45', 'frame 60', 'off', 'ON: first frame', 'HOME again']

    def daily(t):
        e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
        d = tempfile.mkdtemp()
        e.update(SIM_APP='os', SIM_RAD='1', SIM_LOWER='0', SIM_THEME=t, SIM_FRAMEDIR=d, SIM_STORE=d)
        try:
            p = subprocess.run([SIM, 'wait=100', 'SHIFT', 'AC', 'wait=3000', 'ON', 'wait=1500'], capture_output=True,
                               timeout=300, env=e)
            fr = {}
            for f in os.listdir(d):
                if f.endswith('.ppm'):
                    n, what = f[:-4].split('-', 1)
                    fr[int(n)] = (what, Image.open(os.path.join(d, f)).convert('RGB'))
            pick = lambda n: fr[n][1] if n in fr else Image.new('RGB', (396, 224), (255, 0, 0))
            first = lambda what: next((fr[n][1] for n in sorted(fr) if fr[n][0] == what), None)
            last_off = max((n for n in fr if fr[n][0].startswith('off')), default=0)
            end = Image.open(io.BytesIO(p.stdout)).convert('RGB').resize((396, 224)) if p.stdout else pick(-1)
            return [pick(0), pick(30), pick(45), pick(60), pick(last_off), first('cg-wake') or pick(-1), end]
        finally:
            shutil.rmtree(d, ignore_errors=True)

    with ThreadPoolExecutor(8) as ex:
        rows = list(ex.map(daily, THEMES))
    w, h = 396, 224
    sheet = Image.new('RGB', (len(COLS) * (w + 6) + 110, len(THEMES) * (h + 6) + 14), (60, 60, 60))
    d = ImageDraw.Draw(sheet)
    for j, c in enumerate(COLS):
        d.text((110 + j * (w + 6) + 3, 1), c, fill=(255, 255, 255))
    for i, (t, r) in enumerate(zip(THEMES, rows)):
        d.text((3, 14 + i * (h + 6) + h // 2), lab(t), fill=(255, 255, 255))
        for j, im in enumerate(r):
            sheet.paste(im, (110 + j * (w + 6) + 3, 14 + i * (h + 6)))
    sheet.save(OUT)
    print(OUT)
    sys.exit(0)

jobs = [(s, t) for s in SCREENS for t in THEMES]
with ThreadPoolExecutor(os.cpu_count() or 8) as ex:
    ims = dict(zip([(s[0], t) for s, t in jobs], ex.map(render, jobs)))
w, h = next(iter(ims.values())).size
LAB = 14
if len(THEMES) == 1:
    cols = 4; rows = (len(SCREENS) + cols - 1) // cols
    sheet = Image.new('RGB', (cols * (w + 6), rows * (h + LAB + 6)), (60, 60, 60))
    d = ImageDraw.Draw(sheet)
    for i, s in enumerate(SCREENS):
        x, y = (i % cols) * (w + 6), (i // cols) * (h + LAB + 6)
        d.text((x + 3, y + 1), '%s: %s' % (lab(THEMES[0]), s[0]), fill=(255, 255, 255))
        sheet.paste(ims[(s[0], THEMES[0])], (x + 3, y + LAB))
else:
    sheet = Image.new('RGB', (len(THEMES) * (w + 6) + 110, len(SCREENS) * (h + 6) + LAB), (60, 60, 60))
    d = ImageDraw.Draw(sheet)
    for j, t in enumerate(THEMES):
        d.text((110 + j * (w + 6) + 3, 1), lab(t), fill=(255, 255, 255))
    for i, s in enumerate(SCREENS):
        d.text((3, LAB + i * (h + 6) + h // 2), s[0], fill=(255, 255, 255))
        for j, t in enumerate(THEMES):
            sheet.paste(ims[(s[0], t)], (110 + j * (w + 6) + 3, LAB + i * (h + 6)))
sheet.save(OUT)
if ZOOM:
    X, Y, ZW, ZH, K = map(int, ZOOM.split(','))
    z = Image.new('RGB', (len(THEMES) * (ZW * K + 6), len(SCREENS) * (ZH * K + 6)), (60, 60, 60))
    for i, s in enumerate(SCREENS):
        for j, t in enumerate(THEMES):
            c = ims[(s[0], t)].crop((X, Y, X + ZW, Y + ZH)).resize((ZW * K, ZH * K), Image.NEAREST)
            z.paste(c, (j * (ZW * K + 6), i * (ZH * K + 6)))
    z.save(OUT.replace('.png', '-zoom.png'))
print(OUT)
