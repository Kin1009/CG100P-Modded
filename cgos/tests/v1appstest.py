#!/usr/bin/env python3
"""V1APPS: the apps CG100+ still lacked for 1.0.0 (REPORT-v1apps.md).

  web   HOME > SETTINGS: OS 02.20's Get Started page (Website, the calculator's ID,
        a QR code of Casio's page for it). Frames: the real OS in cgemu with a copy
        of the flash and a made-up ID written at 0x1FFD0 (tests/v1apps_ref/web_*),
        Casio's web emulator (keys1_ref/gen-get-started.png, N-04), and the QR code
        of 179 IDs (website_ref.txt: the real OS's modules, hashed). Keys as measured:
        AC / BACK / HOME back to HOME, LEFT / RIGHT the backlight (kept), the rest
        nothing. System > User Name shows the same ID.
  csv   Matrix and Statistics Tools > CSV > Load / Save As, System > CSV Format.
        tests/v1apps_ref/csv/cases.json: each case's files (in SIM_STORE), keys, and
        the real OS's frame for its last screen (cgemu, OS 02.20, the same files and
        keys, HOME's US order mapped to the sim's UK one); a cursor caught in its
        off phase gets the sim's BLINK key. "saves": the file the real OS wrote
        (save_*.csv) must come out byte for byte.
    python3 tests/v1appstest.py [-v]"""
import json
import scratch
from conform import strip_keep          # V101FIX: the lists' right-hand strips are not compared
import shutil
import tempfile
import hashlib
import os
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '..', 'sim', 'build', 'sim')
REF = os.path.join(HERE, 'v1apps_ref')
VERB = '-v' in sys.argv
passed = total = 0


def case(name, ok, detail=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if not ok or VERB:
        print('%s %s%s' % ('ok  ' if ok else 'FAIL', name, '' if ok else ': ' + str(detail)[:400]))


def sim(keys, app='os', vanilla=True, store=None, extra=None):
    env = dict(os.environ, SIM_APP=app, SIM_RAD='1', SIM_LOWER='0', SIM_TEXTLOG='1', SIM_MATHLOG='1')
    for k in ('SIM_VANILLA', 'SIM_STORE', 'SIM_THEME', 'SIM_FULL', 'SIM_CALC_ID', 'SIM_CALC_N', 'SIM_CALC_MODEL'):
        env.pop(k, None)
    if vanilla:
        env['SIM_VANILLA'] = '1'
    if store:
        env['SIM_STORE'] = store
    env.update(extra or {})
    p = subprocess.run([SIM] + keys.split(), env=env, capture_output=True, timeout=120)
    return p.stdout, p.stderr.decode('latin-1')


def ppm(b):
    m = re.match(rb'P6\n(\d+) (\d+)\n255\n', b)
    return (int(m.group(1)), int(m.group(2)), b[m.end():]) if m else (0, 0, b'')


def far(out, png, d=REF):
    from PIL import Image
    w, h, data = ppm(out)
    im = Image.open(os.path.join(d, png)).convert('RGB')
    if im.size != (w, h):
        return 10 ** 6
    ref = im.tobytes()
    return sum(1 for i in strip_keep(len(data))
               if abs(data[i] - ref[i]) + abs(data[i + 1] - ref[i + 1]) + abs(data[i + 2] - ref[i + 2]) > 48)


def last_text(err):
    lines = err.split('\n')
    k = max([i for i, l in enumerate(lines) if l.startswith('KEY ')] or [-1])
    return [l.split(' ', 3)[3] for l in lines[k + 1:] if l.startswith('TEXT ') and len(l.split(' ', 3)) > 3]


def grid(out):
    """the QR code's modules in a frame (4 px each from (178, 10))"""
    w, h, d = ppm(out)
    def dark(x, y):
        i = 3 * (y * w + x)
        return d[i] + d[i + 1] + d[i + 2] < 100
    return ''.join('1' if dark(178 + 4 * c + 1, 10 + 4 * r + 1) else '0' for r in range(49) for c in range(49))


# --- web: HOME > SETTINGS ------------------------------------------------------
for name in sorted(f for f in os.listdir(REF) if f.startswith('web_')):
    cid = name[4:-4]
    out, err = sim('SETTINGS', extra={'SIM_CALC_ID': cid})
    n = far(out, name)
    case('Website page with ID %s: the real OS frame (%d px apart)' % (cid, n), n == 0, n)

out, _ = sim('SETTINGS', extra={'SIM_CALC_N': '4'})
n = far(out, 'gen-get-started.png', os.path.join(HERE, 'keys1_ref'))
case('no ID (zeros) and N 04: Casio\'s web emulator frame (%d px apart)' % n, n == 0, n)

refs = [l.split() for l in open(os.path.join(REF, 'website_ref.txt')) if l.strip() and not l.startswith('#')]


def one(r):
    out, _ = sim('SETTINGS', extra={'SIM_CALC_ID': r[0]})
    return r, hashlib.sha256(grid(out).encode()).hexdigest()[:32]


with ThreadPoolExecutor(8) as ex:
    got = list(ex.map(one, refs))
bad = [r[0] for r, h in got if h != r[2]]
case('QR code of %d IDs: module for module the real OS\'s (%d differ: %s)' % (len(refs), len(bad), ' '.join(bad[:5])), not bad)
for m in ('2', '4'):
    ids = [r[0] for r in refs if r[1] == m]
    case('the OS\'s mask %s cases all match (%d IDs)' % (m, len(ids)), ids and not [i for i in ids if i in bad])

home, _ = sim('')
page, _ = sim('SETTINGS', extra={'SIM_CALC_ID': 'A1b2C3d4'})
for k in ('AC', 'BACK', 'HOME'):
    out, _ = sim('SETTINGS ' + k, extra={'SIM_CALC_ID': 'A1b2C3d4'})
    case('%s on the Website page: back to HOME (the same frame)' % k, out == home)
for k in ('LEFT', 'RIGHT', 'DOWN', 'UP', 'OK', 'EXE', '1', 'TOOLS', 'SETTINGS', 'CATALOG', 'DEL'):
    out, _ = sim('SETTINGS ' + k, extra={'SIM_CALC_ID': 'A1b2C3d4'})
    case('%s on the Website page: nothing changes on screen (as the OS)' % k, out == page)
out, _ = sim('SETTINGS BACK OK', extra={'SIM_CALC_ID': 'A1b2C3d4'})
calc, _ = sim('OK')
case('HOME works as before after the page (OK opens Calculate)', out == calc)

_, err = sim('SETTINGS', extra={'SIM_CALC_ID': 'Zq7Wm2Xp', 'SIM_SLOW': '1'})
t = last_text(err)
case('the page\'s words: "Website" and "ID: <the calculator\'s ID>"', 'Website' in t and 'ID: Zq7Wm2Xp' in t, t)
case('no status bar on the page (as the OS): no other words', len(t) == 2, t)

# the brightness: RIGHT on the page = the next OS level (29 -> 31), kept for Display Settings
SYSBL = 'DOWN DOWN DOWN DOWN OK'      # (V110KEYS, measured: + off, the row opens the slider itself, a level a key)
a, _ = sim('SETTINGS RIGHT BACK TAN ' + SYSBL)
b, _ = sim('TAN ' + SYSBL + ' RIGHT')
c, _ = sim('TAN ' + SYSBL)
case('RIGHT on the page: the backlight one OS level up, kept (Display Settings shows it)', a == b and a != c)
a, _ = sim('SETTINGS LEFT BACK TAN ' + SYSBL)
b, _ = sim('TAN ' + SYSBL + ' LEFT')
case('LEFT on the page: one OS level down (29 -> 24)', a == b)
a, _ = sim('SETTINGS RIGHT RIGHT RIGHT RIGHT BACK TAN ' + SYSBL)
b, _ = sim('TAN ' + SYSBL + ' RIGHT RIGHT RIGHT RIGHT')
case('RIGHT stops at the top level (34)', a == b)

_, err = sim('TAN 9 DOWN DOWN DOWN DOWN DOWN DOWN DOWN DOWN DOWN OK', app='os', extra={'SIM_CALC_ID': 'Lm0Np1Qr', 'SIM_SLOW': '1'})
t = last_text(err)
case('System > User Name: "ID: <the calculator\'s ID>" (was always zeros)', 'ID: Lm0Np1Qr' in t, t)

# --- csv: Tools > CSV > Load / Save As ---------------------------------------------
CSV = os.path.join(REF, 'csv')
cases = json.load(open(os.path.join(CSV, 'cases.json')))


def csv_run(files, keys):
    d = tempfile.mkdtemp(prefix='v1csv')
    for n, c in files.items():
        p = os.path.join(d, *n.split('\\'))
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, 'w', newline='') as f:
            f.write(c)
    env = dict(os.environ, SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_STORE=d)
    for k in ('SIM_THEME', 'SIM_FULL', 'SIM_LOWER', 'SIM_SLOW', 'SIM_CALC_ID', 'SIM_CALC_N', 'SIM_CALC_MODEL'):
        env.pop(k, None)
    p = subprocess.run([SIM] + keys, env=env, capture_output=True, timeout=120)
    return p.stdout, d


def frame_case(c):
    out, d = csv_run(c['files'], c['keys'])
    shutil.rmtree(d, ignore_errors=True)
    return c, far(out, c['frame'], CSV)


with ThreadPoolExecutor(8) as ex:
    for c, n in ex.map(frame_case, cases['frames']):
        case('csv %s: the real OS\'s frame (%d px apart)' % (c['name'], n), n == 0, n)


def save_case(c):
    _, d = csv_run({c['file']: c['input']}, c['keys'])
    try:
        got = open(os.path.join(d, c['get']), 'rb').read()
    except OSError:
        got = None
    shutil.rmtree(d, ignore_errors=True)
    return c, got


with ThreadPoolExecutor(8) as ex:
    for c, got in ex.map(save_case, cases['saves']):
        want = open(os.path.join(CSV, c['want']), 'rb').read()
        case('csv Save As %s: %s byte for byte as the real OS wrote it' % (c['name'], c['get']), got == want,
             '%r vs %r' % (got[:80] if got else got, want[:80]))

print('passed %d of %d' % (passed, total))
sys.exit(0 if passed == total else 1)
