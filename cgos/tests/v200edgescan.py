#!/usr/bin/env python3
"""V200EDGES: which pages leave a row's place white at an edge while they scroll.

Two frames one key apart are laid over each other: when the rows have moved by d, what one of them shows says what the
other must show at its edge. Rows with ink there that the other left white are a gap.

    tests/v200edgescan.py [name ...] [-f] [-l] [-d folder]    pages of v200edges_pages.txt; -f: Full Screen, -l: Large Text;
                                                              -d: a picture of each gap (blue: the rows missing)
"""
import os, subprocess, sys, tempfile
import scratch
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
SIM = os.environ.get('SIM', os.path.join(HERE, '../sim/build/sim'))
GAP = 3                 # rows with ink: fewer are a letter's own foot or head


def keys(s):
    out = []
    for k in s.split():
        n = k.split('*')
        out += [n[0]] * int(n[1] if len(n) > 1 else 1)
    return out


def pages():
    out = {}
    for l in open(os.path.join(HERE, 'v200edges_pages.txt')):
        if l.startswith('#') or not l.strip(): continue
        p = [x.strip() for x in l.split('|')] + ['', '', '']
        out[p[0]] = (p[1], keys(p[2]), keys(p[3] or 'DOWN*16 UP*16'), p[4], p[5])
    return out


def frames(app, keys, scroll, env=None, store=None, sim=SIM):
    fd, path = tempfile.mkstemp(prefix='v200edges_'); os.close(fd)
    e = {k: v for k, v in os.environ.items() if not k.startswith('SIM_')}
    e.update(SIM_APP=app, SIM_PAGELOG=path, SIM_RAD='1')
    if store: e['SIM_STORE'] = store
    if env: e.update(env)
    app, *more = app.split()
    e.update(SIM_APP=app, **dict(m.split('=') for m in more))
    r = subprocess.run([sim] + keys + scroll, env=e, capture_output=True, timeout=300)
    a = np.fromfile(path, np.uint16).reshape(-1, 224, 396)
    os.unlink(path)
    return r.returncode, a[-len(scroll) - 1:]


def ink(f, full):
    """what is not its row's own ground (a lit row's is black)"""
    x0, x1 = (0, 384) if full else (6, 378)
    a = f[:, x0 + 2:x1 - 6]
    out = np.zeros(a.shape, bool)
    for y in range(224):
        g = a[y, 0]
        if 2 * (a[y] == g).sum() < a.shape[1]: g = np.bincount(a[y]).argmax()
        out[y] = a[y] != g
    return out


def bounds(F, full, given=''):
    """the rows that scroll: from the first that ever changes to the tab bar or the frame's end"""
    top0, end = (24, 224) if full else (28, 220)
    last = F[-1]
    tab = end - 23
    bar = last[tab:end, 8:388]
    if (F[:, tab:end] == F[0, tab:end]).all() and (bar[2:20] == 0).mean() > .3: end = tab
    x1 = 376 if full else 370
    ch = np.nonzero((F[:, :, :x1] != F[0, :, :x1]).any((0, 2)))[0]
    ch = ch[(ch >= top0) & (ch < end)]
    y0 = int(ch[0]) if len(ch) else top0
    if given:
        a, b = given.split('-')
        y0 = max(y0, int(a) + top0 - 24)
        if b: end = min(end, int(b) + top0 - 23)
    return y0, end


def shift(a, b, y0, y1):
    """b is a moved up by d rows (d > 0): the d that fits, or 0"""
    best = (0, 0)
    ra, rb = a.any(1), b.any(1)
    for d in range(4, 140):
        n = y1 - y0 - d
        if n < 30: break
        A, B = a[y0 + d:y1], b[y0:y1 - d]
        use = ra[y0 + d:y1] & rb[y0:y1 - d]
        if use.sum() < 12: continue
        same = ((A != B).sum(1) <= 2) & use
        s = same.sum() / use.sum()
        if s > .6 and same.sum() > best[0]: best = (int(same.sum()), d)
    return best[1]


def gaps(F, full, given=''):
    """(frame, 'top' or 'bottom', rows missing, first, last)"""
    y0, y1 = bounds(F, full, given)
    I = [ink(f, full) for f in F]
    out = []
    for i in range(len(F) - 1):
        for p, q in ((i, i + 1), (i + 1, i)):
            a, b = I[p], I[q]                   # b: further down the page
            if (F[p][y0:y1] == F[q][y0:y1]).all(): continue
            d = shift(a, b, y0, y1)
            if not d: continue
            ra, rb = a.any(1), b.any(1)
            miss = [y for y in range(max(y0 + d, y1 - 40), y1) if rb[y - d] and not ra[y]]
            if len(miss) >= GAP and not ra[miss[0]:y1].any(): out.append((p, 'bottom', len(miss), miss[0], miss[-1], d))
            miss = [y for y in range(y0, min(y0 + 40, y1 - d)) if ra[y + d] and not rb[y]]
            if len(miss) >= GAP and not rb[y0:miss[-1] + 1].any(): out.append((q, 'top', len(miss), miss[0], miss[-1], d))
    return out, (y0, y1)


def picture(f, g, path):
    from PIL import Image
    a = np.stack([(f >> 11) << 3, ((f >> 5) & 63) << 2, (f & 31) << 3], -1).astype(np.uint8)
    if g: a[g[3]:g[4] + 1, 2:12] = (0, 90, 255)
    Image.fromarray(a).resize((792, 448), 0).save(path)


def files_store():
    d = tempfile.mkdtemp(prefix='v200edges_')
    m = os.path.join(d, 'My files')
    os.makedirs(m)
    for i in range(12): open(os.path.join(m, 'notes%02d.txt' % i), 'w').write(''.join('Line %d of the notes\n' % k for k in range(30)))
    for i in range(14): open(os.path.join(d, 'prog%02d.py' % i), 'w').write(''.join('print(%d)\n' % k for k in range(30)))
    open(os.path.join(m, 'data.csv'), 'w').write('x,y\n' + ''.join('%d,%d\n' % (k, k * k) for k in range(40)))
    return d


def scan(name, page, env, full, store=None, sim=SIM):
    app, keys, scroll, st, given = page
    rc, F = frames(app, keys, scroll, env, store if st else None, sim)
    if rc or len(F) < 2: return rc or 1, [], F, 0
    g, _ = gaps(F, full, given)
    moved = sum((F[i] != F[i + 1]).any() for i in range(len(F) - 1))
    return 0, g, F, moved


if __name__ == '__main__':
    from concurrent.futures import ProcessPoolExecutor
    args = sys.argv[1:]
    out = None
    if '-d' in args: k = args.index('-d'); out = args[k + 1]; del args[k:k + 2]; os.makedirs(out, exist_ok=True)
    full, large = '-f' in args, '-l' in args
    names = [a for a in args if a[0] != '-']
    P = pages()
    env = {}
    if full: env['SIM_FULL'] = '1'
    if large: env['SIM_LARGE'] = '1'
    st = files_store()
    todo = [n for n in P if not names or n in names]
    with ProcessPoolExecutor(8) as ex: R = list(ex.map(scan, todo, [P[n] for n in todo], [env] * len(todo), [full] * len(todo), [st] * len(todo)))
    for n, (rc, g, F, moved) in zip(todo, R):
        w = max(g, key=lambda x: x[2]) if g else None
        print('%-18s rc %d, %2d frames changed: %s' % (n, rc, moved, 'top %d, bottom %d, worst %s' % (sum(x[1] == 'top' for x in g), sum(x[1] == 'bottom' for x in g), w) if g else 'whole'))
        if out and len(F): picture(F[w[0]] if w else F[min(8, len(F) - 1)], w, os.path.join(out, n + '.png'))
