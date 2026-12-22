"""V110PYTHON: replays recorded frames of OS 02.20's Python app in the simulator (v101pythontest.py; also run alone:
    pyreplay.py KEYS.json PNGDIR [-v DIR] [name prefix ...]     -v: side-by-side pictures of what differs into DIR)
KEYS.json: name -> {files: {name: text}, keys: [...] from the open app}; PNGDIR/name.png: the OS's screen.
Masked: the text cursor (it blinks), the last column strip of a list, the busy circle."""
import io, json, os, subprocess, sys, tempfile
import numpy as np
from concurrent.futures import ThreadPoolExecutor
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.path.join(HERE, '../sim/build/sim')
clean = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}

def q(im):
    a = np.asarray(im, int)
    return np.stack([a[..., 0] >> 3, a[..., 1] >> 2, a[..., 2] >> 3], axis=2)

def simkeys(keys, app='POW'):
    """from HOME; the emulator's HOME is the American one: Python is C (SQRT) there, D (POW) here"""
    out, home = [app], False
    for k in keys:
        if k.startswith('wait='): continue
        if home and k == 'SQRT': k = app
        if k == 'HOME': home = True
        elif k not in ('BACK', 'AC', 'DOWN', '1'): home = False
        out.append(k)
    return out

def play(files, keys, **env):
    with tempfile.TemporaryDirectory() as d:
        for n, t in files.items(): open(os.path.join(d, n), 'w', newline='', encoding='latin1').write(t)
        e = dict(clean, SIM_APP='os', SIM_VANILLA='1', SIM_RAD='1', SIM_LOWER='0', SIM_STORE=d)
        e.update(env)
        e = {k: v for k, v in e.items() if v is not None}
        try: r = subprocess.run([SIM] + keys, capture_output=True, env=e, timeout=30)
        except subprocess.TimeoutExpired: r = subprocess.CompletedProcess(keys, 99, b'', b'timed out')
        left = {n: open(os.path.join(d, n), newline='', encoding='latin1').read() for n in sorted(os.listdir(d)) if n.endswith('.py')}
    im = Image.open(io.BytesIO(r.stdout)).convert('RGB') if r.returncode == 0 and r.stdout else None
    return im, left, r

def differ(a, b):
    d = (q(a) != q(b)).any(axis=2)
    if not d[23:].any() and not d[:23, :354].any(): d[:] = False       # the busy circle
    ys, xs = np.nonzero(d)
    if len(ys) and ys.max() - ys.min() <= 21 and ys.max() - ys.min() >= 11 and xs.max() - xs.min() < 3: d[:] = False   # the cursor
    elif len(ys) and ys.max() - ys.min() == 15 and xs.max() - xs.min() <= 17 and ys.min() >= 24:    # ... SHIFT DEL's block
        box = q(b)[ys.min():ys.max() + 1, xs.min():xs.max() + 1]
        if (box == 0).all() or (q(a)[ys.min():ys.max() + 1, xs.min():xs.max() + 1] == 0).all(): d[:] = False
    return d

def one(job):
    name, v, ref, sheet = job
    im, left, r = play(v['files'], simkeys(v['keys']))
    if im is None: return name, -1, 'sim: %s %s' % (r.returncode, r.stderr[-200:])
    a = Image.open(ref).convert('RGB').crop((0, 0, 384, 216))
    d = differ(a, im)
    n = int(d.sum())
    if not n: return name, 0, ''
    if sheet:
        s = Image.new('RGB', (1160, 216), (255, 0, 255))
        s.paste(a, (0, 0)); s.paste(im, (388, 0))
        dd = np.asarray(im).copy(); dd[d] = (255, 128, 0)
        s.paste(Image.fromarray(dd), (776, 0))
        os.makedirs(sheet, exist_ok=True)
        s.save(os.path.join(sheet, name + '.png'))
    ys, xs = np.nonzero(d)
    return name, n, 'x %d-%d y %d-%d' % (xs.min(), xs.max(), ys.min(), ys.max())

def replay(keysfile, pngs, words=(), sheet=None, jobs=8):
    k = json.load(open(keysfile))
    todo = [(n, v, os.path.join(pngs, v.get('png', n) + '.png'), sheet) for n, v in k.items() if not words or any(n.startswith(w) for w in words)]
    with ThreadPoolExecutor(jobs) as ex: return list(ex.map(one, todo))

if __name__ == '__main__':
    a = sys.argv[1:]
    sheet = None
    if '-v' in a: i = a.index('-v'); sheet = a[i + 1]; del a[i:i + 2]
    res = replay(a[0], a[1], a[2:], sheet)
    for n, d, w in res:
        if d: print(n, d, w)
    print('%d of %d frames the same' % (sum(d == 0 for _, d, _ in res), len(res)))
