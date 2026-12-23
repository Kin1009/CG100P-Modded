#!/usr/bin/env python3
"""V110KEYS: Casio's keys and screens, one table (docs/reports/KEYS-STATUS.md has the rules).
1. v110keys_ref/keys.txt: a frame of the real OS 02.20 (cgemu --os), the simulator's keys from HOME, and the rule it
   checks (L and the line in KEYS.md, or the group it was measured in: mod SHIFT and ALPHA before every kind of key,
   modp the same over popups, modg on graphs, uo Recursion's first terms, o1 long lines, fkeys every key in every typed field, fline its one-line maths, flong its
   scrolling, fempty the line emptied, fvalue how a value is shown and edited ...). Every line that CG100+
   had wrong before the job is here, and one for every other rule. + off, the same pixels (the cursor and the scroll
   bar's columns are left out, as in conform.py; up to 12 pixels: a curve's dot).
2. With the + on: what CG100+ keeps of its own there, read from the text the screen draws."""
import io, os, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
from conform import cursor_mask, list_strip_mask
SIM = os.environ.get('SIM') or os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v110keys_ref')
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
    n, keys = line.split(' | ')[0].split(' ', 1)
    try:
        r = sim(keys, SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0')
        px = diff(Image.open(os.path.join(REF, n + '.png')).convert('RGB'), Image.open(io.BytesIO(r.stdout)).convert('RGB'))
    except Exception as e:
        return n, keys, str(e)[:60]
    return line.split(' | ')[-1] + ' ' + n, keys, None if px <= 12 else '%d px' % px

# name, keys, what the screens must say, what they must not
CHECKS = []
def text(name, keys, want=(), no=(), **env):
    CHECKS.append((name, keys, want, no, env))

text('+ on: SHIFT and a key without a use still does the key', '5 XTT EXE SHIFT TOOLS', ['Built-In Function'])
text('+ on: a first term stays exact', '7 DOWN 1 FRAC 3 EXE UP OK', [], ['0.333333'])
text('a first term that is no number says so', '7 DOWN 1 DIV 0 EXE', ['Math ERROR'])
text('+ on: Statistics Setup keeps its Tools', '4 1 EXE NEXTTAB TOOLS', ['Input Descriptions'])
text('+ off: it has none', '4 1 EXE NEXTTAB TOOLS', [], ['Input Descriptions'], SIM_VANILLA='1')
text('+ on: x10 on a one-line field is worked out', '3 OK DOWN DOWN 2 EXP10 3 EXE', ['2000'])
text('+ on: a comma still goes into a number box', '3 OK DOWN DOWN SHIFT POW 2 COMMA 8 RPAR EXE UP', ['3'], ['Syntax ERROR'])
text('+ on: a cell keeps its exact root', '1 PREVTAB OK 2 EXE 2 EXE OK SQRT 2 EXE LEFT TOOLS 4', [], ['1.41421356237'])
text('Matrix: Settings', '1 NEXTTAB NEXTTAB SETTINGS', ['Angle', 'Complex'])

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
        res = list(ex.map(frame, lines)) + list(ex.map(words, CHECKS))
    ok = 0
    for n, keys, why in res:
        if why: print('FAIL', n, keys, '->', why)
        else: ok += 1
    print('v110keystest: passed %d of %d' % (ok, len(res)))
    sys.exit(ok != len(res))
