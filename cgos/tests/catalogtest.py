#!/usr/bin/env python3
"""The Catalog against the real OS's frames, pixel for pixel in RGB565.
    catalogtest.py [-v] [word ...]     -v: side-by-side sheets in conform/catalog

  1. the scrape's Calculate/tab0/catalog/*: every list as it was walked, and
     the line after picking each item (whole screen; Casio's text cursor
     blinks, so it is not compared);
  2. the scrape's other apps' Catalogs (Graph&Table, Statistics, Recursion,
     Spreadsheet, Dyna Graph, Base-N): the popup only, opened over Calculate
     with SIM_CATALOG_APP, since each app's own CATALOG key is its own file;
  3. catalog_frames/: popups saved from the live emulator for what the scrape
     never reached (every All list, Symbol, the other categories, History and
     pins), listed with their keys in catalog_frames/index.json."""
import io, json, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image, ImageDraw
from conform import cursor_mask

os.chdir(os.path.dirname(os.path.abspath(__file__)))
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']
PANEL = (31, 39, 353, 198)          # inside the list popup's border (outside it the app shows)
APPS = {'Graph&Table': 4, 'Statistics': 3, 'Recursion': 6, 'Spreadsheet': 10, 'Dyna Graph': 9, 'Base-N': 13}

cases = []                          # (name, keys, frame file, app or None, panel only, extras)
for x in json.load(open('ref/scrape/index.json')):
    p, k = x['path'], x['keys']
    f = 'ref/scrape/frames/%s.png' % x['frame']
    if p.startswith('Calculate/tab0/catalog/'):
        cases.append((p, k[1:], f, None, False))
    else:
        app = p.split('/')[0]
        if app in APPS and '/catalog' in p and 'CATALOG' in k and 'no-popup' not in p:
            # the survey's calculator had a Catalog history: pick one item
            # first, so the History row has its chevron
            keys = ['AC', 'CATALOG', '3', '1', 'AC'] + k[k.index('CATALOG'):]
            cases.append((p, keys, f, APPS[app], True))
if os.path.exists('catalog_frames/index.json'):
    for x in json.load(open('catalog_frames/index.json')):
        cases.append(('emu/' + x['name'], x['keys'], 'catalog_frames/%s.png' % x['name'], x.get('app'), x['panel']))


def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)


def run(case):
    name, keys, frame, app, panel = case
    env = dict(os.environ, SIM_APP='calc', SIM_VANILLA='1')
    if app is not None:
        env['SIM_CATALOG_APP'] = str(app)
    r = subprocess.run(['sim/sim'] + keys, capture_output=True, env=env, timeout=60)
    if r.returncode or not r.stdout:
        return name, -1, None, None
    got = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    want = Image.open(frame).convert('RGB')
    if panel:
        got = got.crop(PANEL)
        if want.size != got.size:
            want = want.crop(PANEL)
    d = (q(want) != q(got)).any(axis=2)
    if not panel:
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(want)) | cursor_mask(dark(got)))
    return name, int(d.sum()), want, got


todo = [c for c in cases if not words or any(w in c[0] for w in words)]
with ThreadPoolExecutor(8) as pool:
    results = list(pool.map(run, todo))
good = sum(n == 0 for _, n, _, _ in results)
for i, (name, n, want, got) in enumerate(results):
    if n == 0:
        continue
    print('%-100s %s' % (name[:100], 'sim failed' if n < 0 else '%d px differ' % n))
    if sheet and want is not None:
        os.makedirs('conform/catalog', exist_ok=True)
        w, h = want.size
        s = Image.new('RGB', (w * 3 + 12, h + 12), (255, 0, 255))
        s.paste(want, (0, 12))
        s.paste(got, (w + 6, 12))
        diff = np.array(got)
        diff[(q(want) != q(got)).any(axis=2)] = (255, 0, 0)
        s.paste(Image.fromarray(diff), (2 * w + 12, 12))
        ImageDraw.Draw(s).text((2, 1), name[-60:] + '   real | sim | diff', fill=(0, 0, 0))
        s.save('conform/catalog/%03d.png' % i)
print('exact: %d of %d' % (good, len(results)))
