"""V110FIXES: Casio's tab bar ends one row early (its last row is the page's white from the active tab on); a theme
takes that row for the bar (theme.c frame_bars), so a themed frame in Casio's colours is Light's with that row filled.
norm(ppm bytes): the frame with it filled (white with black right above it, on Casio's last row), for Light and themes alike."""
import re


def norm(out):
    m = re.match(rb'P6\s+(\d+)\s+(\d+)\s+255\s', out)
    if not m: return out
    w, h = int(m.group(1)), int(m.group(2))
    y = h - 1 if h == 216 else 219            # (the whole panel: Casio's frame ends at row 219)
    b, o = bytearray(out), m.end()
    dark = lambda x: 0 <= x < w and max(b[o + 3 * (w * (y - 1) + x):o + 3 * (w * (y - 1) + x) + 3]) <= 8
    for x in range(w):
        i = o + 3 * (w * y + x)        # (the bar's own thin line before its arrow, or its corner, is light: 1-3 px)
        if min(b[i:i + 3]) >= 240 and (dark(x) or any(dark(x - j) and dark(x - j + 4) for j in (1, 2, 3))): b[i:i + 3] = bytes(3)
    return bytes(b)


def norm_array(a):
    """the same for a numpy frame, rows x columns x 3"""
    import numpy as np
    if a is None: return a
    h, w = a.shape[:2]
    b = norm(b'P6 %d %d 255 ' % (w, h) + a.astype(np.uint8).tobytes())
    return np.frombuffer(b, np.uint8)[-3 * w * h:].reshape(h, w, 3)
