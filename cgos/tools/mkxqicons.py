#!/usr/bin/env python3
"""V110POLISH: assets/xq_icons.png, the pictures of the rows CG100+ adds to Casio's Equation and Distribution lists,
drawn the way Casio drew the ones next to them (measured on assets/eq_icons.png and dist_icons.png, OS 02.20):
 Equation: a formula in bold letters, the letters themselves Casio's (cut from its pictures; s i n g ( ) drawn to the
   same weight), black, the constants blue 006DEE; lit: white and 9CD2FF. Shapes as Distribution's.
 Distribution: black axes 2 px thick (row 38-39, columns 5-66), a blue 006DEE outline 2 px thick, blended, the inside
   9CD2FF; lit: white axes, the two blues the other way round.
Rows of 84 x 48: Trig Solve, Simultaneous (Curves), Circle, Numerical Methods, Lines and Points, Area, Differential
Equation, the same lit; then Discrete (Table), Continuous pdf (72 wide), the same lit.
    python3 tools/mkxqicons.py"""
import math, os
import numpy as np
from PIL import Image, ImageDraw
A = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'assets')
EQ = np.asarray(Image.open(os.path.join(A, 'eq_icons.png')).convert('RGB'), float)
W, H, SS = 84, 48, 8
def cut(icon, x0, x1, y0, y1): return 1 - EQ[48 * icon + y0:48 * icon + y1 + 1, x0:x1 + 1, 0] / EQ[48 * icon + 2, 2, 0]
def art(rows): return np.array([[{'#': 1., 'g': .55, '-': .25}.get(c, 0.) for c in r] for r in rows])
BIG = { 'a': cut(1, 17, 24, 14, 21), 'x': cut(1, 26, 36, 12, 21), '+': cut(1, 41, 48, 12, 19), 'b': cut(1, 53, 60, 11, 21),
        '=': cut(1, 43, 49, 30, 34), '2': cut(1, 39, 43, 6, 12),
        's': art(['-######', '###--g#', '###....', '######-', '-######', '....###', '#g--###', '######-']),
        'i': art(['###', '###', '...', '###', '###', '###', '###', '###', '###', '###', '###']),
        'n': art(['###g###-', '########', '####g###', '###..###', '###..###', '###..###', '###..###', '###..###']),
        'g': art(['-###g###', '########', '###-g###', '###..###', '###-g###', '########', '-###g###', '.....###', '#g--g###', '#######-', '-#####-.']),
        '(': art(['..##', '.g##', '.##-', 'g##.', '###.', '###.', '###.', '###.', '###.', 'g##.', '.##-', '.g##', '..##']) }
BIG[')'] = BIG['('][:, ::-1]
SM = { 'a': cut(0, 17, 22, 13, 19), 'x': cut(0, 24, 32, 11, 19), '+': cut(0, 35, 40, 12, 17), 'b': cut(0, 45, 50, 10, 19),
       'y': cut(0, 52, 61, 11, 22), '=': cut(0, 64, 69, 13, 17), 'c': cut(0, 73, 78, 13, 19), 'd': cut(0, 17, 22, 26, 35),
       'f': cut(0, 74, 78, 26, 35), '{': cut(0, 8, 14, 4, 41), '2': cut(1, 39, 43, 6, 12) }
class Icon:
    """layers of (alpha, role); role: ink (black / white), blue (the outline and the constants), fill"""
    def __init__(s): s.l = []
    def put(s, a, x, y, role):
        m = np.zeros((H, W)); h, w = a.shape; m[y:y + h, x:x + w] = a; s.l.append((np.clip(m, 0, 1), role)); return x + w
    def shape(s, role, f):
        im = Image.new('L', (W * SS, H * SS)); f(ImageDraw.Draw(im)); s.l.append((np.asarray(im.resize((W, H), Image.BOX), float) / 255, role))
    def render(s, lit):
        ink, blue, fill = ((255, 255, 255), (156, 210, 255), (0, 109, 238)) if lit else ((0, 0, 0), (0, 109, 238), (156, 210, 255))
        p = np.full((H, W, 3), 0. if lit else 255.)
        for a, r in s.l: p = p * (1 - a[..., None]) + np.array({'ink': ink, 'blue': blue, 'fill': fill}[r], float) * a[..., None]
        return p
def S(pts): return [(x * SS, y * SS) for x, y in pts]
def rect(x0, y0, x1, y1): return lambda d: d.rectangle([x0 * SS, y0 * SS, (x1 + 1) * SS - 1, (y1 + 1) * SS - 1], fill=255)
def stroke(pts, w=2.2): return lambda d: d.line(S(pts), fill=255, width=int(w * SS), joint='curve')
def poly(pts): return lambda d: d.polygon(S(pts), fill=255)
def text(ic, font, items, x, base, gap=1):
    """items: (letter, role[, gap after]); base: the row under the letters' feet"""
    for it in items:
        ch, role = it[0], it[1]
        g = font[ch]; h = g.shape[0]
        y = base - h
        if ch == '=': y = base - (9 if font is BIG else 8) + (1 if font is BIG else 1)
        if ch == '+': y = base - (9 if font is BIG else 8)
        if ch == '2': y = base - (16 if font is BIG else 12)
        if ch in '()' : y = base - 11
        if ch == 'g': y = base - 8
        if ch == 'y': y = base - 9
        x = ic.put(g, x, y, role) + (it[2] if len(it) > 2 else gap)
    return x
K, B = 'ink', 'blue'
def trig():
    i = Icon(); text(i, BIG, [('s', K), ('i', K, 2), ('n', K, 4), ('x', K, 2), ('=', K, 2), ('a', B)], 14, 29); return i
def simul():
    i = Icon(); i.put(SM['{'], 8, 4, K)
    text(i, SM, [('y', K), ('=', K, 2), ('a', B), ('x', K, 2), ('+', K, 2), ('b', B)], 18, 20)
    text(i, SM, [('x', K, 0), ('2', K, 0), ('+', K, 1), ('y', K, 0), ('2', K, 1), ('=', K, 2), ('c', B)], 17, 36)
    return i
def circle():
    i = Icon(); c = (45, 24); r = 17.
    pts = [(c[0] + r * math.cos(t * math.pi / 90), c[1] + r * math.sin(t * math.pi / 90)) for t in range(181)]
    i.shape('fill', poly(pts)); i.shape(B, stroke(pts + pts[1:3]))
    i.shape(K, rect(44, 23, 60, 24)); i.shape(K, rect(43, 22, 46, 25))
    return i
def numer():
    i = Icon(); text(i, BIG, [('x', K, 2), ('=', K, 3), ('g', B, 2), ('(', K, 0), ('x', K, 0), (')', K)], 17, 29); return i
def lines():
    i = Icon(); i.shape(K, rect(16, 38, 74, 39)); i.shape(K, rect(16, 8, 17, 39))
    f = lambda x: 35 - (x - 18) * .46
    i.shape(B, stroke([(20, f(20)), (72, f(72))]))
    for x in (32, 58): i.shape(K, lambda d, x=x: d.ellipse([(x - 3) * SS, (f(x) - 3) * SS, (x + 3) * SS, (f(x) + 3) * SS], fill=255))
    return i
def area():
    i = Icon(); f = lambda x: 11 + (x - 45) ** 2 / 26.
    top = [(x / 2, f(x / 2)) for x in range(2 * 32, 2 * 58 + 1)]
    i.shape('fill', poly(top + [(58, 38), (32, 38)]))
    i.shape(B, stroke([(x / 2, f(x / 2)) for x in range(37, 144) if f(x / 2) < 38.5]))
    i.shape(B, rect(31, int(f(31)) + 1, 32, 37)); i.shape(B, rect(58, int(f(59)) + 1, 59, 37))
    i.shape(K, rect(14, 38, 75, 39)); return i
def de():
    i = Icon()
    text(i, SM, [('d', K, 1), ('y', K)], 20, 19); i.shape(K, rect(17, 23, 39, 24)); text(i, SM, [('d', K, 1), ('x', K)], 20, 37)
    text(i, SM, [('=', K, 3)], 45, 29); i.put(SM['f'], 55, 19, B)
    return i
def discrete():
    """uneven bars: any discrete distribution, not a named one"""
    i = Icon()
    for x, h in zip((9, 19, 29, 39, 49, 59), (8, 20, 13, 28, 17, 5)): i.shape(B, rect(x, 38 - h, x + 3, 37))
    i.shape(K, rect(5, 38, 66, 39)); return i
def cpdf():
    i = Icon(); f = lambda x: 38 - 27 * ((x - 8) / 46.) ** 1.6 
    top = [(x / 2, f(x / 2)) for x in range(16, 109)]
    i.shape('fill', poly(top + [(54, 38), (8, 38)])); i.shape(B, stroke(top + [(54, 38)]))
    i.shape(K, rect(5, 38, 66, 39)); i.shape(K, rect(5, 8, 6, 39)); return i
ICONS = [trig(), simul(), circle(), numer(), lines(), area(), de()]
DIST = [discrete(), cpdf()]
if __name__ == '__main__':
    both = []
    for l in (0, 1):
        p = np.concatenate([i.render(l) for i in ICONS + DIST]).round().astype(np.uint8)
        p = np.stack([p[..., 0] >> 3 << 3, p[..., 1] >> 2 << 2, p[..., 2] >> 3 << 3], -1)
        p[(p == (248, 252, 248)).all(-1)] = 255
        both.append(p)
    # One picture of 16 colours (4 bits a pixel) and, for a lit row, what each of them becomes (src/xq_lit.h): the
    # shapes are the same, so 16 pairs (page, lit): Casio's own colours, and the blended edges' nearest
    flat = np.concatenate([b.reshape(-1, 3) for b in both], 1).astype(float)
    kinds, cnt = np.unique(flat, axis=0, return_counts=True)
    keep = kinds[np.argsort(-cnt)[:4]]                      # page, axes and letters, blue, fill
    rest = np.array([k for k in kinds if not (keep == k).all(1).any()])
    w = np.array([c for k, c in zip(kinds, cnt) if not (keep == k).all(1).any()], float)
    cen = [rest[w.argmax()]]                                # (k-means, seeded by the farthest)
    while len(cen) < 12:
        d = np.min([((rest - c) ** 2).sum(1) for c in cen], axis=0) * np.sqrt(w)
        cen.append(rest[d.argmax()])
    cen = np.array(cen)
    for _ in range(50):
        a = ((rest[:, None] - cen[None]) ** 2).sum(-1).argmin(1)
        cen = np.array([np.average(rest[a == k], axis=0, weights=w[a == k]) if (a == k).any() else cen[k] for k in range(12)])
    pal = np.concatenate([keep, cen]).round().astype(int)
    pal565 = [[(c[o] >> 3) << 11 | (c[o + 1] >> 2) << 5 | c[o + 2] >> 3 for o in (0, 3)] for c in pal]
    assert len({a for a, _ in pal565}) == 16
    idx = ((flat[:, None] - pal[None]) ** 2).sum(-1).argmin(1)
    out = pal[idx][:, :3].reshape(both[0].shape).astype(np.uint8)
    out[(both[0] == 255).all(-1)] = 255
    Image.fromarray(out).save(os.path.join(A, 'xq_icons.png'), optimize=True)
    with open(os.path.join(A, '..', 'src', 'xq_lit.h'), 'w') as f:
        f.write('/* Generated by tools/mkxqicons.py: do not edit. img_xq_icons\' colours, and each on a lit row */\n'
                'static uint16_t const xq_lit[16][2] = {\n    %s\n};\n'
                % ',\n    '.join(', '.join('{ 0x%04x, 0x%04x }' % tuple(c) for c in pal565[i:i + 4]) for i in (0, 4, 8, 12)))
