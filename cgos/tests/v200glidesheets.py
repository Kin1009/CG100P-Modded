#!/usr/bin/env python3
"""V200GLIDE: the pictures in docs/shots/v200glide/ (REPORT-v200glide.md): what the panel shows while an arrow is held, step by step."""
import sys
import v200animsheets as S
from v200animlib import run, HERE, os
S.OUT = HERE + '/../../docs/shots/v200glide'
os.makedirs(S.OUT, exist_ok=True)
QUEST = 'CATALOG 5 1 SQUARE MUL DIV COS 9 8 EXE '
CELLS = '4 ' + ' '.join('%d EXE' % i for i in range(1, 10)) + ' '


def hold(keys, theme, a, b, draw='5', style=1):
    """the panels from the repeat after a ms to the one after b ms of the hold (the last key), with their times"""
    r = run(keys, style, theme, shots=True, SIM_DRAWMS=draw, SIM_PUTPX='9000')
    out = []
    for k, p, s in zip(r.keys, r.pics, r.steps):
        if not k.startswith('(repeat') or not a <= int(k.split()[1]) <= b: continue
        out += [(r.shots[i], x[3]) for i, x in zip(p, s)] or [(r.shots[p[-1]], int(k.split()[1]))]
    return out


def main():
    J = [('HOME, held RIGHT (Amber)', 'RIGHT:700', 'Amber', 650, 700, '5'), ('HOME, held DOWN: the tile, then the page (Femboy Dark)', 'DOWN:700', 'Femboy Dark', 500, 600, '5'),
         ('the Question list, a repeat every 50 ms: five steps a row (Amber)', QUEST + 'DOWN:900', 'Amber', 800, 850, '5'),
         ('... every 30 ms: three steps, or two (Amber)', QUEST + 'DOWN:2700', 'Amber', 2560, 2650, '5'),
         ('a list (Light)', '1 CATALOG UP OK DOWN:700', 'Light', 500, 550, '5'), ("Statistics' lists: the cell, then the rows (Light)", CELLS + 'UP:650', 'Light', 550, 600, '5'),
         ('a form (OLED)', '2 DOWN OK DOWN:640', 'OLED', 500, 600, '5'),
         ('let go halfway: it slows down on its way to the row (Amber)', QUEST + 'DOWN:865', 'Amber', 850, 865, '5')]
    S.sheet('held.png', [(w, [f for f, _ in hold(*j)]) for w, *j in J], 10, 264)
    for name, keys, th in (('question', QUEST + 'DOWN:1500', 'Amber'), ('home', 'RIGHT:1500', 'Femboy Dark')):
        for style, tag in ((0, 'before'), (1, 'now')):
            f = hold(keys, th, 500, 1500, style=style) if style else None
            if f is None:       # (the rows as they jump: a picture each 50 ms)
                g = hold(keys, th, 500, 1500)
                f = [x for x, y in zip(g, g[1:] + [(None, 1 << 30)]) if y[1] - x[1] > 12 or y[0] is None]
            t = [x[1] for x in f] + [f[-1][1] + 500]
            # (a GIF's steps are 20 ms at the least: four times slower)
            S.gif('held-%s-%s.gif' % (name, tag), [(x, 4 * (t[i + 1] - t[i])) for i, (x, _) in enumerate(f)])


if __name__ == '__main__': main()
