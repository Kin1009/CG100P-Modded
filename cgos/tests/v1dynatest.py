#!/usr/bin/env python3
"""V110DYNA: Dyna Graph (HOME badge A) against OS 02.20, every pixel in RGB565.
    v1dynatest.py [-v] [word ...]      -v: side-by-side sheets in conform/v1dyna"""
import json, sys, numpy as np, subprocess, io, os
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
from conform import cursor_mask, list_strip_mask
os.chdir(os.path.dirname(os.path.abspath(__file__)))
SIM = 'sim/sim'
env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
env.update(SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0')
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']
PRE = '5 XTT SQUARE MINUS 2 XTT MINUS 3 EXE SIN XTT EXE 2 XTT PLUS 1 EXE CATALOG 2 1 BACK HOME'.split()

def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

cases = []
for x in json.load(open('ref/scrape/index.json')):
    if x['path'].startswith('Dyna Graph/'):
        cases.append((x['path'][len('Dyna Graph/'):], PRE + x['keys'], 'ref/scrape/frames/%s.png' % x['frame']))
cases = [c for c in cases if not words or any(w in c[0] for w in words)]

def one(c):
    name, keys, ref = c
    r = subprocess.run([SIM] + keys, capture_output=True, env=env, timeout=120)
    if r.returncode or not r.stdout:
        return name, -1, 'sim failed %s %s' % (r.returncode, r.stderr[-300:])
    imb = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    ima = Image.open(ref).convert('RGB').crop((0, 0, 384, 216))
    d = (q(ima) != q(imb)).any(axis=2)
    d &= ~list_strip_mask(d)
    if d.any():
        ka, kb = ((np.asarray(i) < 8).all(axis=2) for i in (ima, imb))
        d &= ~(cursor_mask(ka) | cursor_mask(kb))
    n = int(d.sum())
    if sheet and n:
        s = Image.new('RGB', (1160, 216), (255, 0, 255))
        s.paste(ima, (0, 0)); s.paste(imb, (388, 0))
        dd = np.asarray(imb).copy(); dd[d] = (255, 128, 0)
        s.paste(Image.fromarray(dd), (776, 0))
        os.makedirs('conform/v1dyna', exist_ok=True)
        s.save('conform/v1dyna/' + name.replace('/', '_').replace('>', '') + '.png')
    if not n: return name, 0, ''
    ys, xs = np.nonzero(d)
    return name, n, 'x %d-%d y %d-%d  %s' % (xs.min(), xs.max(), ys.min(), ys.max(), ' '.join(keys[len(PRE):]))

with ThreadPoolExecutor(8) as ex:
    res = list(ex.map(one, cases))
for name, n, info in res:
    if n: print('%-44s %d  %s' % (name, n, info))
print('v1dynatest: passed %d of %d frames identical (%d pixels differ)' % (sum(n == 0 for _, n, _ in res), len(res), sum(max(n, 0) for _, n, _ in res)))
