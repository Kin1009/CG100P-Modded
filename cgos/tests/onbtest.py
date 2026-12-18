#!/usr/bin/env python3
r"""V1ONB: CG100+'s welcome tour (REPORT-v1onb.md, src/onboard.c).

Sayer, 17 Dec 22:38: "we should prolly have an onboarding screen". Six pages, shown once, the first
time CG100+ starts after it is installed or updated (SI_WELCOME in CG100P.CFG), never with the extras
off; opened again from the Help page (OK) and from search. Every other suite starts at HOME: the
simulator counts the tour as shown unless SIM_ONBOARD=1 (then it keeps what was saved).

1. first     a first start (no CG100P.CFG) opens the tour on page 1; a CG100P.CFG from before the tour
             (fewer values, or the old 12-byte CG12) shows it too; one with the flag set does not
2. pages     the six titles in order (RIGHT, OK and EXE go on, LEFT back, LEFT on page 1 stays); the
             page dots light the page shown; every row ends inside the screen (normal and Full
             Screen); the giac rows only in a giac build (sim-giac when run.sh built it)
3. skip      BACK on every page and HOME leave for HOME, the same frame as a start without the tour;
             OK on every page ends on HOME too (the last page's Start is lit first)
4. once      the flag is saved when the tour is left any way; the next start goes straight to HOME
5. choices   the last page: Power Mode (popup, saved, System > CG100+ shows it), Start in CG100+
             (switch, saved, the loader's CUSTART.BIN written), Theme (the picker, saved), hints
6. reopen    Help (SHIFT TOOLS in Calculate): OK opens the tour, BACK comes back to Help, EXE still
             closes Help; search on HOME and in Calculate: welcome, tour, getting started... list
             "Welcome Tour" first and OK opens it; questions' words never list it
7. vanilla   the extras off: never shown (the frame is vanilla HOME's), no Help, no search row
8. exam      Exam Mode on CG100+'s HOME says it is Casio's own and OK leaves CG100+; the extras off:
             the placeholder as before
9. frames    every page, the Help page and the Exam Mode page against tests/onb_ref/ (--update writes them)
10. emulator the calculator builds in cgemu on Casio's OS: the first start's tour and page 6 pixel for pixel as the
             simulator's; Exit CG100+ and start again: HOME (the flag read back); the giac build's page 3
    python3 tests/onbtest.py [-v] [--update] [--previews]   --previews: PNGs in shots/v1onb/"""
import os, re, sys, struct, subprocess, tempfile, shutil, io
HERE = os.path.dirname(os.path.abspath(__file__))
os.chdir(HERE)
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))
SIM = '../sim/build/sim'
SIMG = '../sim/build/sim-giac'
V = '-v' in sys.argv
UPDATE = '--update' in sys.argv
PREVIEWS = '--previews' in sys.argv
passed = total = 0


def check(name, ok, why=''):
    global passed, total
    total += 1
    passed += bool(ok)
    if V or not ok:
        print('%s %s %s' % ('ok  ' if ok else 'FAIL', name, str(why)[:300]))


def sim(keys, app='os', extra=None, binary=SIM):
    env = dict(os.environ, SIM_APP=app, SIM_RAD='1', SIM_TEXTLOG='1', SIM_TEXTW='1', SIM_SLOW='1')
    for k in ('SIM_VANILLA', 'SIM_STORE', 'SIM_THEME', 'SIM_FULL', 'SIM_PANEL', 'SIM_FRAMEDIR', 'SIM_CLOCKLOG',
              'SIM_PAUSELOG', 'SIM_BATT', 'SIM_OSHOOK', 'SIM_LOWER', 'SIM_ADVANCED', 'SIM_SEARCHLOG', 'SIM_ONBOARD'):
        env.pop(k, None)
    env.update(extra or {})
    p = subprocess.run([binary] + keys.split(), env=env, capture_output=True, timeout=300)
    return p.stdout, p.stderr.decode('latin1')


def last(err):
    i = err.rfind('\nKEY ')
    return err[i:] if i >= 0 else err


def texts(err):
    return [(int(a), int(b), c) for a, b, c in (l.split(' ', 3)[1:] for l in last(err).splitlines()
            if l.startswith('TEXT ') and len(l.split(' ', 3)) == 4)]


def words(err):
    return [s for _, _, s in texts(err)]


def rights(err):
    return [int(l.split()[3]) for l in last(err).splitlines() if l.startswith('TEXTW ')]


def ppm(out):
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', out)
    return (int(m.group(1)), int(m.group(2)), out[m.end():]) if m else (0, 0, b'')


def pixel(out, x, y):
    w, h, d = ppm(out)
    i = 3 * (w * y + x)
    return tuple(d[i:i + 3]) if 0 <= x < w and 0 <= y < h else None


def same_frame(path, out):
    """a reference PNG and a simulator frame: every pixel"""
    from PIL import Image
    w, h, d = ppm(out)
    im = Image.open(path).convert('RGB')
    return im.size == (w, h) and im.tobytes() == d


def png(out, path):
    from PIL import Image
    w, h, d = ppm(out)
    Image.frombytes('RGB', (w, h), d).save(path)


AK = ['XTT', 'FRAC', 'SQRT', 'POW', 'SQUARE', 'EXP', 'COMMA', 'SIN', 'COS', 'TAN', 'LPAR', 'RPAR', '7', '8', '9', '4', '5',
      '6', 'MUL', 'DIV', '1', '2', '3', 'PLUS', 'MINUS', '0']


def word(s):
    ws = re.findall(r'[a-z]+', s.lower())
    return ' DOT '.join(' '.join(AK[ord(c) - 97] for c in w) for w in ws)


_enum = re.sub(r'/\*.*?\*/', '', open('../src/settings.h').read(), flags=re.S)
SI = re.findall(r'\bSI_\w+', _enum[_enum.index('SI_ANGLE'):_enum.index('SI_COUNT')])
WEL, PM, BS, TH = SI.index('SI_WELCOME'), SI.index('SI_POWERMODE'), SI.index('SI_BOOTSTART'), SI.index('SI_THEME')
VERSION = int(re.search(r'#define ONB_VERSION (\d+)', open('../src/onboard.h').read()).group(1))


def file_of(st, name):
    f = os.path.join(st, name)
    return open(f, 'rb').read() if os.path.exists(f) else None


def make_cfg(base, values, count=None):
    """a CG100P.CFG as settings.c writes it (set2test's make_cfg)"""
    b = bytearray(base)
    for k, v in values.items():
        b[12 + k] = v
    if count is not None:
        b[5] = count
    s = 0x5a
    for x in b[:92]:
        s = (s * 31 + x) & 0xffffffff
    b[92:96] = struct.pack('<I', s)
    return bytes(b)


def fresh(keys, cfg=None, extra=None, app='os', binary=SIM):
    """a start with the tour not yet shown (SIM_ONBOARD=1) in a store of its own; (frame, log, CFG after)"""
    with tempfile.TemporaryDirectory() as st:
        if cfg is not None:
            open(os.path.join(st, 'CG100P.CFG'), 'wb').write(cfg)
        out, err = sim(keys, app, dict(extra or {}, SIM_STORE=st, SIM_ONBOARD='1'), binary)
        return out, err, file_of(st, 'CG100P.CFG'), file_of(st, 'CUSTART.BIN')


TITLES = ['Welcome to CG100+', 'Keys that matter', 'Solve a Question', 'Also new in 1.0.0', 'Casio and exams',
          'Your first choices']
TO = [' '.join(['RIGHT'] * i) for i in range(6)]
HOME_FRAME = sim('')[0]                  # HOME at start, the tour counted as shown (as every suite)
VHOME = sim('', extra={'SIM_VANILLA': '1'})[0]
W_SCREEN = 384


def title_of(err):
    """the tour's page shown last (its blue title; y 24, or 20 in Full Screen), None when none"""
    t = [s for x, y, s in texts(err) if s in TITLES and y in (20, 24)]
    return t[-1] if t else None


# 1. first ------------------------------------------------------------------------------------
out, err, cfg, _ = fresh('')
check('first: a first start opens the tour, page 1', title_of(err) == TITLES[0], title_of(err))
check('first: the tour is over HOME (nothing of HOME drawn first)', out != HOME_FRAME)
out, err, cfg_after, _ = fresh('BACK')
check('first: the flag is saved (BACK)', cfg_after is not None and cfg_after[12 + WEL] == VERSION,
      cfg_after and cfg_after[12 + WEL])
base = cfg_after
old = make_cfg(base, {WEL: 0}, count=WEL)            # a file from before the tour: its values stop before SI_WELCOME
_, err, c2, _ = fresh('', old)
check('first: a CG100P.CFG from an older CG100+ shows it', title_of(err) == TITLES[0], title_of(err))
_, err, c3, _ = fresh('', make_cfg(base, {WEL: 1, PM: 2}, count=WEL))
check('first: ... whatever its last byte held (not read past its count)', title_of(err) == TITLES[0])
_, err, c4, _ = fresh('BACK', old)
check('first: an update keeps the older file\'s settings', c4 is not None and c4[12 + PM] == old[12 + PM] and c4[12 + WEL] == VERSION)
cg12 = struct.pack('<I', 0x43473132) + bytes([0, 0, 0, 0, 0, 0, 0, 0])
_, err, _, _ = fresh('', cg12)
check('first: an old CG12 file shows it', title_of(err) == TITLES[0], title_of(err))
o5, err, _, _ = fresh('', make_cfg(base, {WEL: VERSION}))
check('first: a file with the flag set does not', o5 == HOME_FRAME and title_of(err) is None, title_of(err))
o6, err = sim('')
check('first: the other suites\' start (no SIM_ONBOARD): HOME', title_of(err) is None and o6 == HOME_FRAME)

# 2. pages -----------------------------------------------------------------------------------
frames = {}
for i in range(6):
    for how, keys in (('RIGHT', TO[i]), ('OK', TO[i].replace('RIGHT', 'OK')), ('EXE', TO[i].replace('RIGHT', 'EXE'))):
        if how != 'RIGHT' and i == 0:
            continue
        out, err, _, _ = fresh(keys)
        check('pages: %s x%d shows page %d, %s' % (how, i, i + 1, TITLES[i]), title_of(err) == TITLES[i], title_of(err))
        if how == 'RIGHT':
            frames[i] = (out, err)
            r = rights(err)
            check('pages: page %d: every row ends inside the screen' % (i + 1), r and max(r) <= W_SCREEN - 4, max(r or [0]))
            # the dots: 6 of them, 12 px a step, centred, the page shown a blue pill 14 wide (onboard.c)
            x0 = (W_SCREEN - (6 * 12 + 8)) // 2
            xs = [x0 + 12 * k + (8 if k > i else 0) for k in range(6)]
            px = [pixel(out, xs[k] + (6 if k == i else 2), 194 + 6 + 2) for k in range(6)]
            blue = [p is not None and p[2] > 200 and p[0] < 60 for p in px]
            check('pages: page %d: its dot lit, the others grey' % (i + 1), blue == [k == i for k in range(6)], px)
for i in range(1, 6):
    _, err, _, _ = fresh(TO[i] + ' LEFT')
    check('pages: LEFT on page %d goes to page %d' % (i + 1, i), title_of(err) == TITLES[i - 1], title_of(err))
_, err, _, _ = fresh('LEFT')
check('pages: LEFT on page 1 stays', title_of(err) == TITLES[0])
_, err, _, _ = fresh(TO[5] + ' RIGHT')
check('pages: RIGHT on the last page stays', title_of(err) == TITLES[5])
for i in range(6):
    out, err, _, _ = fresh(TO[i], extra={'SIM_FULL': '1'})
    w = ppm(out)[0]
    r = rights(err)
    check('pages: Full Screen page %d: its title, rows inside' % (i + 1), title_of(err) == TITLES[i] and r and max(r) <= w - 4, (title_of(err), max(r or [0]), w))
check('pages: no giac rows without giac', not any('giac' in s for s in words(frames[2][1])))
check('pages: page 2 names the keys that matter', all(any(k == s for s in words(frames[1][1]))
      for k in ('HOME', 'CATALOG', 'SHIFT', 'ALPHA', 'TOOLS', 'FORMAT')))
check('pages: page 5 says how to leave CG100+ and Exam Mode', any('Exam Mode' in s for s in words(frames[4][1]))
      and any('Plain Casio' in s for s in words(frames[4][1])))
if os.path.exists(SIMG):
    _, eg, _, _ = fresh(TO[2], binary=SIMG)
    check('pages: a giac build says what giac does', any('giac' in s for s in words(eg)), words(eg))
    r = rights(eg)
    check('pages: a giac build: its rows inside', r and max(r) <= W_SCREEN - 4, max(r or [0]))

# 3. skip ------------------------------------------------------------------------------------
for i in range(6):
    out, err, cfg, _ = fresh((TO[i] + ' BACK').strip())
    check('skip: BACK on page %d: HOME' % (i + 1), out == HOME_FRAME and cfg and cfg[12 + WEL] == VERSION)
    out, err, cfg, _ = fresh((TO[i] + ' HOME').strip())
    check('skip: HOME on page %d: HOME' % (i + 1), out == HOME_FRAME and cfg and cfg[12 + WEL] == VERSION)
out, err, cfg, _ = fresh('OK OK OK OK OK OK')
check('skip: OK on every page ends on HOME (Start lit first)', out == HOME_FRAME and cfg and cfg[12 + WEL] == VERSION)
out, err, cfg, _ = fresh('EXE EXE EXE EXE EXE EXE')
check('skip: EXE the same', out == HOME_FRAME)
out, err, _, _ = fresh('BACK 1')
check('skip: HOME works after it (1 opens Calculate)', out != HOME_FRAME and title_of(err) is None)

# 4. once ------------------------------------------------------------------------------------
for how in ('BACK', 'HOME', 'OK OK OK OK OK OK', TO[3] + ' BACK'):
    with tempfile.TemporaryDirectory() as st:
        e = {'SIM_STORE': st, 'SIM_ONBOARD': '1'}
        _, e1 = sim(how, extra=e)
        o2, e2 = sim('', extra=e)
        o3, e3 = sim('', extra=e)
        check('once: left with %s, the next two starts go straight to HOME' % how,
              'Welcome to CG100+' in e1 and o2 == HOME_FRAME and o3 == HOME_FRAME and title_of(e2) is None)

# 5. choices ---------------------------------------------------------------------------------
_, err, _, _ = fresh(TO[5])
t = words(err)
check('choices: Theme, Power Mode, Start in CG100+ and Start', all(k in t for k in ('Theme', 'Power Mode', 'Start in CG100+', 'Start')), t)
check('choices: the values shown (Light, Normal)', 'Light' in t and 'Normal' in t, t)
check('choices: Start lit first, its hint', any('System > CG100+' in s for s in t), t)
for k, hint in ((3, 'Light is Casio'), (2, 'quicker answers'), (1, 'switches on in CG100+'), (0, 'System > CG100+')):
    for full in ('', '1'):
        _, err, _, _ = fresh((TO[5] + ' UP' * k).strip(), extra={'SIM_FULL': full} if full else None)
        r = rights(err)
        check('choices: UP x%d%s: the hint "%s", inside the screen' % (k, ' (Full Screen)' if full else '', hint),
              any(hint in s for s in words(err)) and r and max(r) <= W_SCREEN - 4, (words(err), max(r or [0])))
_, err, _, _ = fresh(TO[5] + ' DOWN')
check('choices: DOWN from Start goes round to Theme', any('Light is Casio' in s for s in words(err)))
out, err, cfg, _ = fresh(TO[5] + ' UP UP OK')
check('choices: OK on Power Mode opens its choices', 'Power Mode:' in words(err) and 'Fast' in words(err), words(err))
out, err, cfg, _ = fresh(TO[5] + ' UP UP OK DOWN DOWN OK')
check('choices: Fast picked: saved', cfg and cfg[12 + PM] == 2, cfg and cfg[12 + PM])
check('choices: ... shown on the page', 'Fast' in words(err), words(err))
with tempfile.TemporaryDirectory() as st:
    e = {'SIM_STORE': st, 'SIM_ONBOARD': '1'}
    sim(TO[5] + ' UP UP OK DOWN DOWN OK DOWN DOWN OK', extra=e)   # Fast, then Start
    _, e2 = sim('TAN UP OK DOWN DOWN DOWN', extra=e)            # System > CG100+, Power Mode lit
    check('choices: System > CG100+ shows the Power Mode picked', 'Fast' in words(e2), words(e2))
out, err, cfg, cs = fresh(TO[5] + ' UP OK')
check('choices: Start in CG100+ OK: On, saved, the loader\'s file written',
      cfg and cfg[12 + BS] == 1 and cs is not None and cs.startswith(b'CUSTART1'), (cfg and cfg[12 + BS], cs))
out, err, cfg, cs = fresh(TO[5] + ' UP OK OK')
check('choices: ... OK again: Off, no file', cfg and cfg[12 + BS] == 0 and cs is None)
out, err, cfg, _ = fresh(TO[5] + ' UP UP UP OK')
check('choices: OK on Theme opens the picker', title_of(err) != TITLES[5] and 'Theme' in words(err), words(err))
out, err, cfg, _ = fresh(TO[5] + ' UP UP UP OK RIGHT OK')
check('choices: a theme picked: saved, back on the page', cfg and cfg[12 + TH] != 0 and title_of(err) == TITLES[5], (cfg and cfg[12 + TH], title_of(err)))
out, err, cfg, _ = fresh(TO[5] + ' UP UP UP OK BACK')
check('choices: BACK in the picker: back on the page, Light kept', (cfg is None or cfg[12 + TH] == 0) and title_of(err) == TITLES[5])
out, err, cfg, _ = fresh(TO[5] + ' UP UP UP OK HOME')
check('choices: HOME in the picker: HOME, the flag saved', out == HOME_FRAME and cfg and cfg[12 + WEL] == VERSION)
_, err, cfg, _ = fresh(TO[5] + ' UP UP OK BACK')
check('choices: BACK in the Power Mode popup: the page, Normal kept', title_of(err) == TITLES[5] and (cfg is None or cfg[12 + PM] == 1))

# 6. reopen ----------------------------------------------------------------------------------
_, err = sim('SHIFT TOOLS', 'calc')
check('reopen: Help says OK opens the tour', 'OK opens the welcome tour' in words(err), words(err))
_, err = sim('SHIFT TOOLS OK', 'calc')
check('reopen: Help, OK: the tour', title_of(err) == TITLES[0], title_of(err))
_, err = sim('SHIFT TOOLS OK RIGHT RIGHT', 'calc')
check('reopen: ... its pages', title_of(err) == TITLES[2])
_, err = sim('SHIFT TOOLS OK RIGHT BACK', 'calc')
check('reopen: BACK: Help again', 'CG100+ Help' in words(err), words(err))
_, err = sim('SHIFT TOOLS OK OK OK OK OK OK OK', 'calc')
check('reopen: Start: Help again', 'CG100+ Help' in words(err), words(err))
o1, _ = sim('SHIFT TOOLS EXE', 'calc')
o2, _ = sim('', 'calc')
check('reopen: EXE still closes Help', o1 == o2)
_, err = sim('TOOLS UP OK OK', 'calc')
check('reopen: Help from TOOLS, OK: the tour', title_of(err) == TITLES[0], title_of(err))
for q in ('welcome', 'tour', 'getting started', 'getting', 'introduction', 'tutorial', 'guide'):
    _, err = sim('CATALOG ' + word(q))
    rows = [s for x, y, s in texts(err) if y > 40 and not s.startswith('Search:')]
    check('reopen: search "%s" lists Welcome Tour first' % q, rows[:1] == ['Welcome Tour'], rows[:4])
    _, err = sim('CATALOG ' + word(q) + ' OK')
    check('reopen: ... OK opens the tour', title_of(err) == TITLES[0], title_of(err))
o, err = sim('CATALOG ' + word('welcome') + ' OK BACK')
check('reopen: BACK from the tour opened in search: HOME', o == HOME_FRAME)
_, err = sim('SHIFT CATALOG ' + word('welcome'), 'calc')
check('reopen: Calculate\'s search lists it', any(s == 'Welcome Tour' for s in words(err)), words(err))
for q in ('tangent', 'solve', 'area', 'stationary points', 'normal distribution', 'differentiate', 'exam', 'theme', 'power',
          'new', 'newton', 'help', 'start', 'starting value'):
    _, err = sim('CATALOG ' + word(q))
    check('reopen: search "%s" does not list it' % q, 'Welcome Tour' not in words(err))

# 7. vanilla ---------------------------------------------------------------------------------
out, err, cfg, _ = fresh('', extra={'SIM_VANILLA': '1'})
check('vanilla: a first start is vanilla HOME, no tour', out == VHOME and title_of(err) is None)
check('vanilla: nothing saved for it', cfg is None or cfg[12 + WEL] == 0)
o1, _ = sim('1 SHIFT TOOLS OK', extra={'SIM_VANILLA': '1'})
o2, _ = sim('1 OK', extra={'SIM_VANILLA': '1'})
check('vanilla: no Help, so no tour (SHIFT TOOLS does nothing)', o1 == o2)
o1, err = sim('CATALOG ' + word('welcome'), extra={'SIM_VANILLA': '1'})
check('vanilla: no search on HOME, no row', 'Welcome Tour' not in words(err))

# 8. exam ------------------------------------------------------------------------------------
out, err = sim('LPAR')
t = words(err)
check('exam: Exam Mode says it is Casio\'s own', any("Exam Mode is Casio's own" in s for s in t), t)
check('exam: ... how to start it', any('open Exam Mode on Casio' in s for s in t) and any('OK leaves CG100+' in s for s in t), t)
r = rights(err)
check('exam: its rows inside the screen', r and max(r) <= W_SCREEN - 4, max(r or [0]))
o, err = sim('LPAR BACK')
check('exam: BACK: HOME (the frame the placeholder\'s BACK leaves, extras off)', o == sim('LPAR BACK', extra={'SIM_VANILLA': '1'})[0])
_, err = sim('LPAR OK 1')
check('exam: OK leaves CG100+ (the simulator\'s loop: HOME again, then 1 opens Calculate)', title_of(err) is None)
_, err = sim('LPAR', extra={'SIM_VANILLA': '1'})
check('exam: extras off: the placeholder as before', any('Not built yet' in s for s in words(err)), words(err))
src = open('../src/apps.c').read()
check('exam: weak, so a build with its own Exam Mode keeps it', '__attribute__((weak)) os_next_t exam_run' in src)
check('src: main.c shows the tour at start', 'onb_first_start();' in open('../src/main.c').read())

# 9. frames ----------------------------------------------------------------------------------
REF = 'onb_ref'
os.makedirs(REF, exist_ok=True)
shots = [('page%d' % (i + 1), TO[i], 'os', {'SIM_ONBOARD': '1'}) for i in range(6)]
shots += [('page6-power-mode', TO[5] + ' UP UP', 'os', {'SIM_ONBOARD': '1'}),
          ('page1-fullscreen', '', 'os', {'SIM_ONBOARD': '1', 'SIM_FULL': '1'}),
          ('page2-dark', TO[1], 'os', {'SIM_ONBOARD': '1', 'SIM_THEME': 'dark'}),
          ('help-first', 'SHIFT TOOLS', 'calc', {}),
          ('search-welcome', 'CATALOG ' + word('welcome'), 'os', {}),
          ('exam-mode', 'LPAR', 'os', {})]
for name, keys, app, extra in shots:
    with tempfile.TemporaryDirectory() as st:
        out, _ = sim(keys, app, dict(extra, SIM_STORE=st))
    f = os.path.join(REF, name + '.png')
    if UPDATE:
        png(out, f)
    check('frames: %s' % name, os.path.exists(f) and same_frame(f, out))
    if PREVIEWS:
        d = os.path.join(ROOT, 'shots', 'v1onb')
        os.makedirs(d, exist_ok=True)
        png(out, os.path.join(d, name + '.png'))
if PREVIEWS and os.path.exists(SIMG):
    with tempfile.TemporaryDirectory() as st:
        out, _ = sim(TO[2], 'os', {'SIM_ONBOARD': '1', 'SIM_STORE': st}, SIMG)
    png(out, os.path.join(ROOT, 'shots', 'v1onb', 'page3-giac-build.png'))


# 10. emulator -------------------------------------------------------------------------------
# the calculator builds themselves (SH-4) in cgemu on Casio's OS 02.20 (Sayer's dump, PRIVATE: nothing of it is
# committed), from an empty storage as a new user's: the first start shows the tour pixel for pixel as the simulator
# does; BACK, Exit CG100+ (HOME's TOOLS, 1), EXE on CG100+ in the Add-ins list starts it again: it reads the flag back
# from storage (big-endian, its own checksum) and goes straight to HOME. Needs what v1hwtest needs (else FAIL).
from concurrent.futures import ThreadPoolExecutor
VG = os.path.expanduser('~/dev/cg100/v1giac')
CGEMU, FLASH = os.path.join(VG, 'cgemu'), os.path.join(VG, 'flash-storage.bin')
MPM = os.path.expanduser('~/dev/cu-loader-v1hw/build/mpm.bin')
NORMAL, GIACB = os.path.join(ROOT, 'cgos', 'CGOS.g3a'), os.path.join(ROOT, 'cgos', 'CGOS-giac.g3a')
ESTATES = os.path.expanduser('~/dev/cg100/v1onb/states')
EOUT = os.path.join(HERE, 'out', 'onb')


def emu(name, keys, g3a):
    os.makedirs(EOUT, exist_ok=True)
    os.makedirs(ESTATES, exist_ok=True)
    shot = os.path.join(EOUT, name + '.png')
    if os.path.exists(shot):
        os.remove(shot)
    subprocess.run([CGEMU, '-flash', FLASH, '-states', ESTATES, '--file', MPM + ':mpm.bin', '--g3a', g3a] + keys.split()
                   + ['panel=' + shot], capture_output=True, timeout=900)
    return shot


def same_as_sim(shot, out):
    """the emulator's panel (396 x 224, the screen at 6, 4) against a simulator frame, every pixel (RGB565)"""
    from PIL import Image
    if not os.path.exists(shot) or not out:
        return False, 'no frame'
    w, h, d = ppm(out)
    e = Image.open(shot).convert('RGB').crop((6, 4, 6 + w, 4 + h))
    q = lambda b: bytes(x >> 3 if i % 3 != 1 else x >> 2 for i, x in enumerate(b))
    a, b = q(e.tobytes()), q(Image.frombytes('RGB', (w, h), d).tobytes())
    n = sum(1 for i in range(0, len(a), 3) if a[i:i + 3] != b[i:i + 3])
    return n == 0, '%d pixels differ' % n


ready = all(os.path.exists(p) for p in (CGEMU, FLASH, MPM, NORMAL))
EMU = [('first', 'wait=1500', NORMAL), ('last', 'wait=1500 ' + TO[5], NORMAL),
       ('again', 'wait=1500 BACK wait=1500 TOOLS wait=1500 1 wait=3000 EXE wait=4000', NORMAL),
       ('giac-page3', 'wait=1500 ' + TO[2], GIACB)]
if ready:
    with ThreadPoolExecutor(4) as ex:
        got = dict(zip([n for n, _, _ in EMU], ex.map(lambda c: emu(*c), EMU)))
    sim1 = sim('', extra={'SIM_ONBOARD': '1'})[0]
    ok, why = same_as_sim(got['first'], sim1)
    check('emulator: the calculator build\'s first start: the tour, as the simulator\'s page 1', ok, why)
    ok, why = same_as_sim(got['last'], sim(TO[5], extra={'SIM_ONBOARD': '1'})[0])
    check('emulator: page 6, as the simulator\'s', ok, why)
    ok, why = same_as_sim(got['again'], HOME_FRAME)
    check('emulator: BACK, Exit CG100+, started again: HOME (the flag read back from storage)', ok, why)
    if os.path.exists(GIACB) and os.path.exists(SIMG):
        ok, why = same_as_sim(got['giac-page3'], sim(TO[2], extra={'SIM_ONBOARD': '1'}, binary=SIMG)[0])
        check('emulator: the giac build\'s page 3 (its giac rows), as sim-giac\'s', ok, why)
    else:
        check('emulator: the giac build\'s page 3', False, 'needs cgos/CGOS-giac.g3a (tools/build-giac.sh) and sim-giac')
else:
    for n, _, _ in EMU:
        check('emulator: %s' % n, False, 'needs %s' % ', '.join(p for p in (CGEMU, FLASH, MPM, NORMAL) if not os.path.exists(p)))

print('onbtest: passed %d of %d' % (passed, total))
