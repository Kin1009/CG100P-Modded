#!/usr/bin/env python3
"""V1APPS2: the Memory app, Statistics' OK key, CSV files of any size and the
ask panel's corner, each against the real OS 02.20 (REPORT-v1apps2.md).

  tests/v1apps2_ref/cases.json: each case's files (put in SIM_STORE), the
  sim's keys (HOME in UK order), the keys the real OS got in cgemu (os_keys:
  US order, Reset Main&Storage first, so only the case's own files exist) and
  the real OS's frame for its last screen. "saves": a file the run writes must
  come out byte for byte as the real OS (or CG100+ in cgemu) wrote it.
    python3 tests/v1apps2test.py [-v] [name-prefix]"""
import base64
import scratch
from conform import strip_keep          # V101FIX: the lists' right-hand strips are not compared
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v1apps2_ref')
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


def put_files(d, c):
    for n, t in c.get('files', {}).items():
        p = os.path.join(d, *n.split('\\'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        if n.endswith('/'):
            continue
        with open(p, 'w', newline='') as f:
            f.write(t)
    for n, b in c.get('files_b64', {}).items():
        p = os.path.join(d, *n.split('\\'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'wb') as f:
            f.write(base64.b64decode(b))
    for n, f in c.get('files_ref', {}).items():
        p = os.path.join(d, *n.split('\\'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        shutil.copy(os.path.join(REF, f), p)
    for n in c.get('folders', []):
        os.makedirs(os.path.join(d, *n.split('\\')), exist_ok=True)
    for n, size in c.get('files_zero', {}).items():     # Memory's sizes: so many zero bytes
        with open(os.path.join(d, *n.split('\\')), 'wb') as f:
            f.write(bytes(size))


def run(c):
    d = tempfile.mkdtemp(prefix='v1a2')
    put_files(d, c)
    env = dict(os.environ, SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0', SIM_STORE=d)
    for k in ('SIM_THEME', 'SIM_FULL', 'SIM_SLOW', 'SIM_CALC_ID', 'SIM_CALC_N', 'SIM_CALC_MODEL'):
        env.pop(k, None)
    env.update(c.get('env', {}))
    p = subprocess.run([SIM] + c['keys'], env=env, capture_output=True, timeout=300)
    return p.stdout, d


cases = json.load(open(os.path.join(REF, 'cases.json')))


def frame_case(c):
    out, d = run(c)
    shutil.rmtree(d, ignore_errors=True)
    return c, far(out, c['frame'])


sel = lambda l: [c for c in l if not ONLY or any(c['name'].startswith(o) for o in ONLY)]
with ThreadPoolExecutor(8) as ex:
    for c, n in ex.map(frame_case, sel(cases['frames'])):
        case('%s: the real OS\'s frame (%d px apart)' % (c['name'], n), n == 0, n)


def save_case(c):
    _, d = run(c)
    try:
        got = open(os.path.join(d, *c['get'].split('\\')), 'rb').read()
    except OSError:
        got = None
    shutil.rmtree(d, ignore_errors=True)
    return c, got


with ThreadPoolExecutor(8) as ex:
    for c, got in ex.map(save_case, sel(cases['saves'])):
        want = open(os.path.join(REF, c['want']), 'rb').read()
        case('%s: %s byte for byte as %s wrote it (%d bytes)' % (c['name'], c['get'], c.get('by', 'the real OS'), len(want)),
             got == want, '%r vs %r' % (got[:60] if got else got, want[:60]))

def heap_case(c):
    d = tempfile.mkdtemp(prefix='v1a2')
    put_files(d, c)
    env = dict(os.environ, SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_STORE=d, SIM_HEAPLOG='1')
    p = subprocess.run([SIM] + c['keys'], env=env, capture_output=True, timeout=300)
    size = sum(os.path.getsize(os.path.join(r, f)) for r, _, fs in os.walk(d) for f in fs)
    shutil.rmtree(d, ignore_errors=True)
    got = dict(l.split()[1:] for l in p.stderr.decode('latin-1').split('\n') if l.startswith('CSVBUF '))
    return c, got, size


# CSV files of any size: never held whole in RAM (the largest buffer a load or a save asks for)
with ThreadPoolExecutor(8) as ex:
    for c, got, size in ex.map(heap_case, sel(cases.get('heaps', []))):
        for what in ('load', 'save'):
            n = int(got.get(what, -1))
            case('%s: the CSV %s\'s largest buffer is %d bytes, at most %d (the files: %d bytes)' % (c['name'], what, n, c['max'], size),
                 0 < n <= c['max'], got)

print('passed %d of %d' % (passed, total))
sys.exit(0 if passed == total else 1)
