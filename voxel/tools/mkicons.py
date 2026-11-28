#!/usr/bin/env python3
"""Draws BlockWorld's menu icons (92 x 64): two stacked blocks seen from
above (a turf block and a mosaic block) and the name. Run: python3 tools/mkicons.py"""
import os, random
from PIL import Image, ImageDraw
here = os.path.dirname(os.path.abspath(__file__))
random.seed(5)

def shade(c, k):
    return tuple(max(0, min(255, int(v * k))) for v in c)

def turf(u, v):
    base = (96, 164, 64)
    return shade(base, random.choice((0.75, 0.9, 1.0, 1.0, 1.15)))

def mosaic(u, v):
    if u % 4 == 3 or v % 4 == 3:
        return (40, 50, 56)
    return (44, 150, 150) if ((u // 4) ^ (v // 4)) & 1 else (236, 222, 190)

def cube(img, ox, oy, s, texfn):
    """Isometric cube: top rhombus and two sides, 8 x 8 texels, s px per texel step."""
    px = img.load()
    def put(x, y, c):
        if 0 <= x < img.width and 0 <= y < img.height:
            px[x, y] = c
    tex = [[texfn(u, v) for u in range(8)] for v in range(8)]
    W = 8 * s
    # top: texel (u, v) -> screen
    for y in range(-W, W):
        for x in range(-2 * W, 2 * W):
            # inverse of x = 2*(u - v), y = (u + v) - W   (in s units)
            a = x / 2.0
            u = (a + y + W) / 2.0
            v = (y + W - a) / 2.0
            if 0 <= u < W and 0 <= v < W:
                put(ox + x, oy + y, tex[int(v / s)][int(u / s)])
    # left side (faces -x), right side (faces +z)
    for t in range(W):
        for h in range(2 * W):
            c = tex[int(h / (2 * s))][int(t / s)]
            put(ox - 2 * W + 2 * t, oy + t + h, shade(c, 0.78))
            put(ox - 2 * W + 2 * t + 1, oy + t + h, shade(c, 0.78))
            put(ox + 2 * t, oy + W - t + h - 1, shade(c, 0.6))
            put(ox + 2 * t + 1, oy + W - t + h - 1, shade(c, 0.6))

def icon(path, sel):
    bg = (255, 150, 40) if sel else (24, 30, 40)
    fg = (18, 18, 22) if sel else (255, 170, 40)
    im = Image.new("RGB", (92, 64), bg)
    random.seed(5)
    cube(im, 34, 10, 1, turf)
    cube(im, 58, 20, 1, mosaic)
    d = ImageDraw.Draw(im)
    label = "BlockWorld"
    w = d.textlength(label)
    d.text(((92 - w) / 2, 50), label, fill=fg)
    im.save(path)

icon(os.path.join(here, "../assets/icon-uns.png"), False)
icon(os.path.join(here, "../assets/icon-sel.png"), True)
print("icons written")
