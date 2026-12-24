#!/usr/bin/env python3
"""V200ANIM: the letters of the power-off picture "Name" (src/offstyle.c): Inter SemiBold (SIL Open Font License 1.1,
https://rsms.me/inter), 48 px, 16 greys, ASCII 32 to 126, deflated: src/namefont.c.
    python3 tools/mknamefont.py Inter-SemiBold.ttf"""
import os, sys
from PIL import Image, ImageDraw, ImageFont
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from deflate import pack
H, BASE = 60, 46                        # offstyle.c's NF_H, NF_BASE
f = ImageFont.truetype(sys.argv[1], 48)
data, at = bytearray(), []
for c in range(32, 127):
    ch = chr(c)
    adv = round(f.getlength(ch))
    x0, y0, x1, y1 = f.getbbox(ch, anchor='ls')
    w = max(1, x1 + 1)
    im = Image.new('L', (w, H), 0)
    ImageDraw.Draw(im).text((0, BASE), ch, fill=255, font=f, anchor='ls')
    px = [min(15, (v + 8) // 17) for v in im.getdata()]
    if len(px) & 1: px.append(0)
    at.append(len(data))
    data += bytes([w, adv]) + bytes(px[i] << 4 | px[i + 1] for i in range(0, len(px), 2))
at.append(len(data))
z = pack(data)
o = ['/* V200ANIM: made by tools/mknamefont.py: do not edit. Inter SemiBold, Copyright 2016-2024 Rasmus Andersson',
     '   (https://rsms.me/inter), SIL Open Font License 1.1 (docs/licences/Inter-OFL.txt). */', '#include <stdint.h>', '',
     'int const namefont_len = %d, namefont_zlen = %d;' % (len(data), len(z)), 'uint32_t const namefont_at[96] = {']
for i in range(0, 96, 12): o.append('    ' + ' '.join('%d,' % v for v in at[i:i + 12]))
o += ['};', 'uint8_t const namefont_z[%d] = {' % len(z)]
for i in range(0, len(z), 24): o.append('    ' + ' '.join('%d,' % v for v in z[i:i + 24]))
o.append('};')
open(HERE + '/../src/namefont.c', 'w').write('\n'.join(o) + '\n')
print(len(data), len(z))
