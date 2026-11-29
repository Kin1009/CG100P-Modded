#!/usr/bin/env python3
"""Every Calculate screen in the scrape (1907 entries), replayed from a fresh
start with the entry's own keys; every pixel compared in RGB565 except the
blinking text cursor.   calctest.py [-v] [word ...]   -v: sheets in conform/calc
Prints a score per group (the path's first two parts after Calculate/) and
"exact: N of M". simtest.py is the older, ink-only test of type/ and keys/."""
import json, sys, numpy as np, subprocess, io, os, collections
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
os.chdir(os.path.dirname(os.path.abspath(__file__)))
from conform import cursor_mask
entries = [x for x in json.load(open('ref/scrape/index.json')) if x['path'].startswith('Calculate/')]
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']
if words: entries = [x for x in entries if any(w in x['path'] for w in words)]

def q(im):
    a = np.asarray(im.convert('RGB'), int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

def one(x):
    try:
        r = subprocess.run(['sim/sim'] + x['keys'], capture_output=True, timeout=20)
    except subprocess.TimeoutExpired:
        return None
    if r.returncode or not r.stdout: return None
    imb = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    ima = Image.open('ref/scrape/frames/' + x['frame'] + '.png').convert('RGB')
    a, b = q(ima), q(imb)
    ink = lambda im: np.asarray(im, dtype=np.int32).sum(axis=2) < 200
    ign = cursor_mask(ink(ima)) | cursor_mask(ink(imb))
    d = (a != b).any(axis=2) & ~ign
    n = int(d.sum())
    if sheet and n:
        s = Image.new('RGB', (384 * 3 + 8, 216), (90, 90, 90))
        s.paste(ima, (0, 0)); s.paste(imb, (388, 0))
        m = np.zeros((216, 384, 3), np.uint8); m[d] = (255, 0, 0)
        s.paste(Image.fromarray(m), (776, 0))
        os.makedirs('conform/calc', exist_ok=True)
        s.save('conform/calc/' + x['path'].split('/', 1)[1].replace('/', '_').replace(' ', '')[:150] + '.png')
    return n

with ThreadPoolExecutor(16) as ex:
    res = list(ex.map(one, entries))
groups = collections.OrderedDict()
good = 0
for x, n in zip(entries, res):
    p = x['path'].split('/')
    g = '/'.join(p[1:3]) if p[1] == 'tab0' and len(p) > 2 else p[1]
    g = g.split(':')[0]
    t = groups.setdefault(g, [0, 0]); t[1] += 1
    if n == 0: t[0] += 1; good += 1
    elif words: print('%-80s %s' % (x['path'][:80], 'CRASH' if n is None else n))
for g, (a, b) in groups.items(): print('  %-28s %4d / %4d' % (g, a, b))
print('exact: %d of %d' % (good, len(entries)))
