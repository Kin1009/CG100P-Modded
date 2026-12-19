#!/usr/bin/env python3
"""V1APPS3: Graph&Table's Table with Graph tools, the Function tab's r= / Param / X=
rows, and Prob Sim, each against the real OS 02.20 (REPORT-v1apps3.md).

  tests/v1apps3_ref/cases.json "frames": each case's keys for the sim (SIM_APP=os,
  HOME in UK order), the keys the real OS got in cgemu (os_keys: US order, from a
  reset calculator) and the real OS's frame for its last screen; "allow" is the
  pixels known to differ (named in its "what" and in the report).
  "probsim": Prob Sim's counts with a fixed seed (SIM_SEED) in the sim.
    python3 tests/v1apps3test.py [-v] [name-prefix]"""
import json
from conform import strip_keep          # V101FIX: the lists' right-hand strips are not compared
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v1apps3_ref')
VERB = '-v' in sys.argv
ONLY = [a for a in sys.argv[1:] if not a.startswith('-')]
passed = total = 0


def case(name, ok, detail=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB:
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok else ': ' + str(detail)[:400]))


def ppm(b):
    m = re.match(rb'P6\n(\d+) (\d+)\n255\n', b)
    return (int(m.group(1)), int(m.group(2)), b[m.end():]) if m else (0, 0, b'')


def far(out, png):
    from PIL import Image
    w, h, data = ppm(out)
    im = Image.open(os.path.join(REF, png)).convert('RGB')
    if im.size != (w, h):
        return 10 ** 6
    ref = im.tobytes()
    return sum(1 for i in strip_keep(len(data))
               if abs(data[i] - ref[i]) + abs(data[i + 1] - ref[i + 1]) + abs(data[i + 2] - ref[i + 2]) > 48)


def env_for(c):
    env = dict(os.environ, SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0')
    for k in ('SIM_STORE', 'SIM_THEME', 'SIM_FULL', 'SIM_SLOW', 'SIM_SEED'):
        env.pop(k, None)
    env.update(c.get('env', {}))
    return env


def run(c):
    return subprocess.run([SIM] + c['keys'], env=env_for(c), capture_output=True, timeout=300)


cases = json.load(open(os.path.join(REF, 'cases.json')))
sel = lambda l: [c for c in l if not ONLY or any(c['name'].startswith(o) for o in ONLY)]


def frame_case(c):
    return c, far(run(c).stdout, c['frame'])


with ThreadPoolExecutor(8) as ex:
    for c, n in ex.map(frame_case, sel(cases['frames'])):
        case('%s: %s: the real OS\'s frame (%d px apart, %d allowed)' % (c['name'], c['what'], n, c.get('allow', 0)),
             n <= c.get('allow', 0), n)


def text_case(c):
    p = run(c)
    return c, p.stderr.decode('latin-1')


# Prob Sim's counts with a fixed seed: the words drawn (SIM_TEXTLOG) must hold each line
with ThreadPoolExecutor(8) as ex:
    for c, log in ex.map(text_case, sel(cases.get('probsim', []))):
        last = log.rsplit('\nKEY ', 1)[-1]
        for want in c['want']:
            case('%s: %s: "%s" on the screen' % (c['name'], c['what'], want), want in last, last[-300:])

print('passed %d of %d' % (passed, total))
