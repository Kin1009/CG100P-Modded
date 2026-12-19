#!/usr/bin/env python3
r"""V101FIX item 2: every reference frame re-recorded for the one-width rule moved ONLY in the lists' right-hand
strips. Each PNG under cgos/tests that differs from git's (default HEAD, or --base REV) is compared pixel by pixel
with its old self; every changed pixel must be in conform.list_strip_mask (the frame's x 374-383 under the status
bar, rows 23-215; a popup's x 346-352 over its rows; Full Screen frames 396 wide: the same strips 12 px further right; cgemu panels 396x224: the frame at (6, 4)).
Files listed with --allow PATTERN (fnmatch) moved for another reason the report gives and are listed, not failed.
    python3 tests/v101stripcheck.py [--base REV] [--allow PAT ...] [-v]"""
import fnmatch, io, os, subprocess, sys
import numpy as np
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from conform import list_strip_mask
args = sys.argv[1:]
base = args[args.index('--base') + 1] if '--base' in args else 'HEAD'
allow = [args[i + 1] for i, a in enumerate(args) if a == '--allow']
V = '-v' in args
root = subprocess.run(['git', 'rev-parse', '--show-toplevel'], capture_output=True, text=True, cwd=HERE).stdout.strip()
names = subprocess.run(['git', 'diff', '--name-only', base, '--', 'cgos/tests'], capture_output=True, text=True, cwd=root).stdout.split()
pngs = [n for n in names if n.endswith('.png')]


def strip(w, h):
    if (w, h) == (384, 216):
        return list_strip_mask(np.zeros((216, 384), bool))
    m = np.zeros((h, w), bool)
    if (w, h) == (396, 224):        # a cgemu panel: the 384x216 frame at (6, 4) inside the panel's border
        m[4 + 23:4 + 216, 6 + 374:6 + 384] = True
        m[4 + 55:4 + 206, 6 + 346:6 + 353] = True
    elif w == 396:                    # Full Screen: the frame is the panel, at_right() is +12, popups centred (+6)
        m[23:, 386:] = True
        m[55:213, 352:359] = True
    return m


bad = moved = other = 0
for n in pngs:
    p = os.path.join(root, n)
    if not os.path.exists(p):
        print('gone      %s' % n); other += 1; continue
    old = subprocess.run(['git', 'show', '%s:%s' % (base, n)], capture_output=True, cwd=root).stdout
    if not old:
        print('new       %s' % n); other += 1; continue
    a = np.asarray(Image.open(io.BytesIO(old)).convert('RGB'), int)
    b = np.asarray(Image.open(p).convert('RGB'), int)
    if a.shape != b.shape:
        print('resized   %s %s -> %s' % (n, a.shape, b.shape)); bad += 1; continue
    d = (a != b).any(axis=2)
    out = d & ~strip(a.shape[1], a.shape[0])
    k = int(out.sum())
    if any(fnmatch.fnmatch(n, pat) for pat in allow):
        print('allowed   %-70s %5d px, %d outside the strips' % (n, int(d.sum()), k)); other += 1; continue
    moved += 1
    if k:
        ys, xs = np.nonzero(out)
        print('OUTSIDE   %-70s %5d px outside: x %d-%d y %d-%d' % (n, k, xs.min(), xs.max(), ys.min(), ys.max())); bad += 1
    elif V:
        print('strip     %-70s %5d px' % (n, int(d.sum())))
print('v101stripcheck: %d frames moved, %d only in the strips, %d outside them; %d others listed' % (moved, moved - bad, bad, other))
sys.exit(1 if bad else 0)
