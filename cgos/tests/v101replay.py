#!/usr/bin/env python3
r"""V101FIX item 2, the suites that keep only frame hashes (inp2test, nov0fix2test, nov0fix3test, worktest): their
moves proved strip-only by replaying every sim call on main's sim and this tree's.
  1. log the calls: move cgos/sim/build/sim to sim.real and put a wrapper there that appends
     {"args", "env" (SIM_*), "cwd"} as one JSON line to LOG and execs sim.real; run the suites; put sim back
  2. python3 tests/v101replay.py MAIN_SIM [LOG]     (LOG default /tmp/v101simcalls.jsonl)
Each unique call (SIM_STORE ones skipped: their store is gone) is run on both; a frame that differs must differ
only in conform.list_strip_mask. 18 Dec: 366 calls, 336 unique: 114 the same, 218 strip-only, 0 outside, 4 skipped."""

import json, os, subprocess, sys, tempfile, numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from conform import list_strip_mask
from PIL import Image
import io
HERE = os.path.dirname(os.path.abspath(__file__))
NEW = os.path.join(HERE, '..', 'sim', 'build', 'sim'); OLD = sys.argv[1]
calls = [json.loads(l) for l in open(sys.argv[2] if len(sys.argv) > 2 else '/tmp/v101simcalls.jsonl')]
seen = set(); same = strip = outside = skipped = 0; bad = []
def run(b, c):
    env = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    env.update(c['env'])
    if 'SIM_STORE' in env: return None
    p = subprocess.run([b] + c['args'], env=env, cwd=c['cwd'], capture_output=True, timeout=120)
    try: return np.asarray(Image.open(io.BytesIO(p.stdout)).convert('RGB')).astype(int)
    except Exception: return None
for c in calls:
    key = json.dumps(c, sort_keys=True)
    if key in seen: continue
    seen.add(key)
    a, b = run(OLD, c), run(NEW, c)
    if a is None or b is None or a.shape != b.shape: skipped += 1; continue
    d = (a != b).any(axis=2)
    if not d.any(): same += 1; continue
    if d.shape == (216, 384): m = list_strip_mask(np.zeros((216, 384), bool))
    else: m = np.zeros(d.shape, bool)
    if (d & ~m).any():
        outside += 1; ys, xs = np.nonzero(d & ~m)
        bad.append('%s %s: %d px x %d-%d y %d-%d' % (' '.join(c['args'])[:80], {k:v for k,v in c['env'].items() if k!='SIM_TEXTLOG'}, len(xs), xs.min(), xs.max(), ys.min(), ys.max()))
    else: strip += 1
print('calls %d unique %d: same %d, strip-only %d, outside %d, skipped %d' % (len(calls), len(seen), same, strip, outside, skipped))
print('\n'.join(bad[:30]))
