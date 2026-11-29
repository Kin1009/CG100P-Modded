#!/usr/bin/env python3
"""Compare the Distribution screens from the scrape with the simulator
(SIM_APP=dist). Every pixel is compared, in RGB565.
    disttest.py [-v] [word ...]     -v: side-by-side sheets in conform/dist

The scrape did not restart the app between sections, so each entry's keys are
replayed from the state its section began in:
  wf1  from a fresh start
  wf2  from the previous distribution's Setup screen
  wf3, wf4  one running sequence from F's Setup screen: each section starts
            where the one before it ended
  survey    Select with Binomial picked, after wf3's range values."""
import json, sys, numpy as np, subprocess, io, os
from PIL import Image, ImageDraw
from conform import cursor_mask
KNOWN = ('wf1', 'wf2', 'wf3', 'wf4', 'survey', 'survey2')
os.chdir(os.path.dirname(os.path.abspath(__file__)))
entries = [x for x in json.load(open('ref/scrape/index.json'))
           if x['path'].startswith('Distribution/') and x['path'].split('/')[1] in KNOWN]
# the survey began on Select with Binomial picked, holding wf3's range values
SURVEY = 'OK OK 2 DOWN DOWN 2 EXE 5 EXE 1 0 EXE 0 DOT 3 EXE BACK'.split()
env = dict(os.environ, SIM_APP='dist')
words = sys.argv[1:]
sheet = '-v' in words
words = [w for w in words if w != '-v']
ORDER = ['Binomial', 'Normal', 'Poisson', 'Geometric', 'Hypergeometric', 'Student-t', 'x2', 'F']

section = lambda p: '/'.join(p.split('/')[:4])
longest = {}
for x in entries:
    if '/wf' not in x['path']: continue
    s = section(x['path'])
    if len(x['keys']) > len(longest.get(s, [])): longest[s] = x['keys']
before, run = {}, ['UP', 'OK']
for x in entries:
    if '/wf' not in x['path']: continue
    s = section(x['path'])
    if s.split('/')[1] in ('wf3', 'wf4') and s not in before:
        before[s] = list(run)
        run += longest[s][1:]

def sim_keys(x):
    wf = x['path'].split('/')[1]
    k = x['keys'][1:]
    if wf == 'survey2':
        return k if '/tab0/' in x['path'] else SURVEY + k
    if wf == 'survey':
        # these two followed the Settings frames of the same tab, a visit their
        # key lists leave out (it is what hid the tab bar)
        if x['path'].endswith(('tab2/variable-no-popup', 'tab2/format-no-popup')):
            return SURVEY + k[:-1] + ['SETTINGS', 'BACK', k[-1]]
        return SURVEY + k
    if wf == 'wf1': return k
    if wf == 'wf2':
        i = ORDER.index(x['path'].split('/')[2])
        return ['DOWN'] * ((i - 1) % 8) + ['OK'] + k
    return before[section(x['path'])] + k

def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

good = tot = pixels = 0
fails = []
for x in entries:
    p = x['path']
    if words and not any(w in p for w in words): continue
    r = subprocess.run(['sim/sim'] + sim_keys(x), capture_output=True, env=env, timeout=20)
    if r.returncode or not r.stdout:
        print('%-58s sim failed %s %s' % (p, r.returncode, r.stderr[:200])); tot += 1; continue
    imb = Image.open(io.BytesIO(r.stdout)).convert('RGB')
    ima = Image.open('ref/scrape/frames/' + x['frame'] + '.png').convert('RGB')
    d = (q(ima) != q(imb)).any(axis=2)
    if p.endswith('/typed'):        # Casio's text cursor blinks: not compared (as gttest.py)
        dark = lambda im: np.asarray(im, int).sum(axis=2) < 200
        d &= ~(cursor_mask(dark(ima)) | cursor_mask(dark(imb)))
    n = int(d.sum())
    tot += 1; good += n == 0; pixels += n
    box = ''
    if n:
        ys, xs = np.nonzero(d)
        box = '  x %d-%d y %d-%d' % (xs.min(), xs.max(), ys.min(), ys.max())
    print('%-58s %s%s' % (p, 'ok' if n == 0 else n, box))
    if sheet:
        s = Image.new('RGB', (1160, 216), (255, 0, 255))
        s.paste(ima, (0, 0)); s.paste(imb, (388, 0))
        dd = np.asarray(imb).copy(); dd[d] = (255, 128, 0)
        s.paste(Image.fromarray(dd), (776, 0))
        os.makedirs('conform/dist', exist_ok=True)
        s.save('conform/dist/' + p.split('/', 1)[1].replace('/', '_') + '.png')
print('exact: %d of %d; differing pixels in the rest: %d' % (good, tot, pixels))
