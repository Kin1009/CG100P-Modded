"""V200CARET: runs the simulator with the typing cursor's steps collected (v200carettest.py, v200caretsheets.py)."""
import glob, os, re, shutil, subprocess, tempfile
import scratch
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.environ.get('THEME_SIM', HERE + '/../sim/build/sim')
W, H = 396, 224


class R:
    pass


def run(keys, caret=0, blink=0, shape=0, theme='Light', app='os', full=True, shots=True, store=None, **env):
    """keys from HOME (or an app). r.ev: what reached the panel, in order: (key number, 'CARET', x, y, w, h, level, ms, pixels sent) or
    (key number, 'ANIM' / 'FRAME'); r.shots: the panel after each (its pixels, RGB); r.raw: the last screen as drawn"""
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    st = store or tempfile.mkdtemp()
    e.update(SIM_APP=app, SIM_RAD='1', SIM_HOMEQ='0', SIM_STORE=st, SIM_ANIMLOG='1', SIM_TEXTLOG='1', SIM_THEME=theme,
             SIM_CARET=str(caret), SIM_BLINK=str(blink), SIM_SHAPE=str(shape))
    if full:
        e['SIM_FULL'] = '1'
    d = tempfile.mkdtemp() if shots else None
    if d:
        e['SIM_ANIMDIR'] = d
    for k, v in env.items():
        if v is None: e.pop(k, None)
        else: e[k] = str(v)
    p = subprocess.run([SIM] + keys.split(), capture_output=True, timeout=600, env=e)
    r = R()
    r.rc, r.err, r.raw = p.returncode, p.stderr.decode('latin-1'), px(p.stdout)
    r.ev, k = [], -1
    for l in r.err.split('\n'):
        if l.startswith('KEY ') and '|' not in l:
            k += 1
        elif l.startswith('CARET '):
            r.ev.append((k, 'CARET') + tuple(map(int, l.split()[1:])))
        elif l.startswith('ANIM '):
            r.ev.append((k, 'ANIM'))
        elif re.match(r'FRAME \d+( done)?$', l):
            r.ev.append((k, 'FRAME'))
    r.shots = [px(open(f, 'rb').read()) for f in sorted(glob.glob(d + '/*.ppm'))] if d else []
    if d:
        shutil.rmtree(d, True)
    if not store:
        shutil.rmtree(st, True)
    return r


def px(ppm):
    return ppm[ppm.index(b'255\n') + 4:] if ppm else b''


def carets(r):
    return [e for e in r.ev if e[1] == 'CARET']


def par(f, jobs, n=12):
    with ThreadPoolExecutor(n) as ex:
        return list(ex.map(f, jobs))
