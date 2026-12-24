#!/usr/bin/env python3
"""Read each suite's output (out/<suite>.txt), print its score and compare it
with baseline.txt ("suite passed total"). Exit 1 if any suite got worse.
    score.py --update suite...   writes the scores as the new baseline (not a suite that skipped some)."""
import os
import re
import sys
OUT = os.environ.get('SCORE_OUT', 'out')      # THEME1: themeall.sh scores out-<theme>/
args = [a for a in sys.argv[1:] if a != '--update']
base = {}
for line in open('baseline.txt'):
    p = line.split()
    if len(p) == 3:
        base[p[0]] = (int(p[1]), int(p[2]))
bad = False
for n in args:
    text = open('%s/%s.txt' % (OUT, n)).read()
    m = re.findall(r'(?:passed|exact:)\s+(\d+) of (\d+)', text)
    if not m:
        print('%-10s NO SCORE (see out/%s.txt): %s' % (n, n, text.strip().splitlines()[-1:] or ''))
        bad = True
        continue
    got, tot = map(int, m[-1] if n != 'gttest2' else m[0])
    b = base.get(n)
    # (ref_index.py: checks that need the real OS's frames, on a machine that can't have them: neither passed nor failed)
    left = sum(map(int, re.findall(r'^skipped (\d+):', text, re.M)))
    if left:
        fails = tot - got
        worse = b is not None and fails > b[1] - b[0]
        bad |= worse
        print('%-10s %d of %d, skipped %d%s' % (n, got, tot, left, '   FAIL' if worse else ''))
        continue
    worse = b is not None and (got < b[0] or tot < b[1])
    bad |= worse
    print('%-10s %d of %d%s' % (n, got, tot, '   FAIL: baseline %d of %d' % b if worse else
                                ('   (baseline %d of %d: better, run score.py --update)' % b if b and (got, tot) != b else '')))
    base[n] = (got, tot) if '--update' in sys.argv else base.get(n, (got, tot))
if '--update' in sys.argv:
    open('baseline.txt', 'w').write(''.join('%s %d %d\n' % (k, v[0], v[1]) for k, v in base.items()))
print("FAIL" if bad else "ALL AT BASELINE")
sys.exit(1 if bad else 0)
