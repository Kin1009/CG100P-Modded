#!/usr/bin/env python3
"""V101SHEET: the Spreadsheet app (HOME badge B) against OS 02.20, every pixel in RGB565.
    v101sheettest.py [-v] [word ...]      -v: side-by-side sheets in conform/v101sheet

References:
  the scrape (ref/scrape, "Spreadsheet/...", 159 frames, keys from HOME):
    survey   from an empty sheet (each entry's keys from HOME, as recorded)
    wf1      12, 15, 7 down column A, 2x in B1 (x was 3 in the scraped calculator: stored first here)
    survey2  after wf1 (the sheet as wf1 left it, then each entry's keys)
  v101sheet_ref/: the emulator's OS 02.20 (cgemu --os, 19 Dec 2026) for what the scrape has not:
    formulas, errors, number formats, ranges, headers, Copy & Paste, Edit > Cell, text cells.
    keys.json gives each one's keys from HOME (the emulator's HOME key 4 is FRAC here, the UK badge).
    Names ending -typing show Casio's blinking text cursor: not compared there.
Then the sheet's sums (SIM_TEXTLOG): formulas, references, ranges, Cell functions, recalculation,
copy and paste with relative and $ references, insert/delete rows, sort, saving."""
import json, sys, numpy as np, subprocess, io, os
from PIL import Image
from ref_index import scrape
from conform import cursor_mask, list_strip_mask
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SIM = 'sim/sim'
env = dict(os.environ, SIM_APP='os')
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']

entries = [x for x in scrape('Spreadsheet/') if x['path'].startswith('Spreadsheet/')]
X3 = '1 3 SHIFT XTT XTT EXE HOME'.split()           # x = 3 (Calculate), as on the scraped calculator
WF1 = [x for x in entries if x['path'] == 'Spreadsheet/wf1/b1-exe'][0]['keys'] if entries else []

def sim_keys(x):
    wf = x['path'].split('/')[1]
    if wf == 'wf1':
        return X3 + x['keys']
    k = x['keys']
    if wf == 'survey' and '/catalog' in x['path'] and k[0] == 'FRAC':
        # the survey's calculator had a Catalog history: pick one item into
        # a cell's line first and drop it, so the History row has its chevron
        return ['FRAC', 'CATALOG', '3', '1', 'AC', 'BACK'] + k[1:]
    if wf == 'survey2':
        # (an app in between: straight back in, the OS keeps the cell the last visit left; these frames open on A1)
        return X3 + WF1 + ['HOME', '1', 'HOME'] + x['keys']
    return x['keys']

def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

cases = [(x['path'][len('Spreadsheet/'):], sim_keys(x), 'ref/scrape/frames/%s.png' % x['frame']) for x in entries]
extra = json.load(open('v101sheet_ref/keys.json'))
cases += [('os/' + n, k.split(), 'v101sheet_ref/%s.png' % n) for n, k in extra.items()]

good = tot = pixels = 0
for name, keys, ref in cases:
    if words and not any(w in name for w in words):
        continue
    r = subprocess.run([SIM] + keys, capture_output=True, env=env, timeout=30)
    if r.returncode or not r.stdout:
        print('%-44s sim failed %s %s' % (name, r.returncode, r.stderr[-300:])); tot += 1; continue
    imb = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    ima = Image.open(ref).convert('RGB')
    d = (q(ima) != q(imb)).any(axis=2)
    d &= ~list_strip_mask(d)        # V101FIX: the lists' right-hand strips (conform.py)
    # a line being typed: the cursor blinks (the scrape's wf1 a1-typed, a2 and a3 are mid-entry)
    if name.endswith(('-typing', '-typed')) or name in ('wf1/a2', 'wf1/a3'):
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(ima)) | cursor_mask(dark(imb)))
    n = int(d.sum())
    tot += 1; good += n == 0; pixels += n
    if n:
        ys, xs = np.nonzero(d)
        print('%-44s %d  x %d-%d y %d-%d' % (name, n, xs.min(), xs.max(), ys.min(), ys.max()))
    if sheet and n:
        s = Image.new('RGB', (1160, 216), (255, 0, 255))
        s.paste(ima, (0, 0)); s.paste(imb, (388, 0))
        dd = np.asarray(imb).copy(); dd[d] = (255, 128, 0)
        s.paste(Image.fromarray(dd), (776, 0))
        os.makedirs('conform/v101sheet', exist_ok=True)
        s.save('conform/v101sheet/' + name.replace('/', '_') + '.png')
frames_good, frames_tot = good, tot

# ---- the sums: what the cells hold (SIM_TEXTLOG's drawn text of the last screen) ----
def shown(keys):
    r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(env, SIM_TEXTLOG='1'), timeout=30)
    lines = r.stderr.decode('latin-1').splitlines()
    starts = [i for i, l in enumerate(lines) if l.startswith('KEY ')]
    last = lines[starts[-1] + 1:] if starts else lines      # what the last key left on screen
    return ' | '.join(l for l in last if l.strip())

fails = 0
def check(name, keys, want):
    global fails
    if words and not any(w in name for w in words):
        return
    t = shown('FRAC ' + keys)
    # "!x": x is not on that screen
    ok = all((w[1:] not in t) if w.startswith('!') else (w in t) for w in want)
    if not ok:
        fails += 1
        print('%-44s want %r got %s' % ('sum/' + name, want, t[:400]))
    sums.append(ok)
sums = []
EQ = 'SHIFT LPAR'
A = 'ALPHA XTT'; B = 'ALPHA FRAC'; C = 'ALPHA SQRT'
for name, keys, want in json.load(open('v101sheet_sums.json')):
    check(name, keys, want)
# saved in CG100P.VAR: a constant and a formula, the calculator turned off, then opened again
if not words:
    import tempfile
    with tempfile.TemporaryDirectory() as store:
        e2 = dict(env, SIM_STORE=store)
        subprocess.run([SIM] + 'FRAC 4 2 EXE SHIFT LPAR ALPHA XTT 1 MUL 2 EXE HOME SHIFT AC'.split(),
                       capture_output=True, env=e2, timeout=30)
        cfg = os.path.join(store, 'CG100P.CFG')
        if os.path.exists(cfg):
            os.remove(cfg)      # (the CFG would reopen the last app)
        r = subprocess.run([SIM, 'FRAC'], capture_output=True, env=dict(e2, SIM_TEXTLOG='1'), timeout=30)
        t = r.stderr.decode('latin-1')
        ok = 'CELL A1 42' in t and 'CELL A2 84' in t
        if not ok:
            print('%-44s want CELL A1 42, CELL A2 84 after an off' % 'sum/saved')
        sums.append(ok)
    # V101SHEET2: several sheet files (TOOLS > File): 5 saved as B, then New D holding 7, the
    # calculator off; then D opens, and Load lists B, D, SHEET with their own cells
    with tempfile.TemporaryDirectory() as store:
        e2 = dict(env, SIM_STORE=store)
        F = 'TOOLS' + ' DOWN' * 8 + ' OK'
        subprocess.run([SIM] + ('FRAC 5 EXE %s DOWN DOWN OK FRAC EXE %s OK POW EXE 7 EXE HOME SHIFT AC' % (F, F)).split(),
                       capture_output=True, env=e2, timeout=30)
        cfg = os.path.join(store, 'CG100P.CFG')
        if os.path.exists(cfg):
            os.remove(cfg)
        def last(keys):
            r = subprocess.run([SIM] + keys.split(), capture_output=True, env=dict(e2, SIM_TEXTLOG='1'), timeout=30)
            lines = r.stderr.decode('latin-1').splitlines()
            starts = [i for i, l in enumerate(lines) if l.startswith('KEY ')]
            return lines[starts[-1] + 1:] if starts else lines
        got = [last('FRAC'), last('FRAC %s DOWN OK OK' % F), last('FRAC %s DOWN OK DOWN OK' % F),
               last('FRAC %s DOWN OK DOWN DOWN OK' % F)]
        want = ['CELL A1 7', 'CELL A1 5', 'CELL A1 7', 'CELL A1 5']
        ok = all(w in g for w, g in zip(want, got))
        if not ok:
            print('%-44s want D 7, B 5, D 7, SHEET 5 after an off, got %s' % ('sum/files saved',
                  [[l for l in g if l.startswith('CELL')] for g in got]))
        sums.append(ok)
print('exact: %d of %d; differing pixels in the rest: %d' % (frames_good + sum(sums), frames_tot + len(sums), pixels))
