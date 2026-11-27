"""Add-in icons in the OS's HOME style: line art in Casio navy and orange on
white; the selected icon is the same art in white on the black rounded
highlight (x 6-85, y 5-42, corners cut 3/2/1 px). No label: MPM draws it."""
import sys
from PIL import Image, ImageDraw
NAVY, ORANGE, WHITE, BLACK = (8, 40, 128), (240, 84, 0), (255, 255, 255), (0, 0, 0)

def highlight(d):
    for y in range(5, 43):
        inset = {5: 3, 6: 2, 7: 1, 40: 1, 41: 2, 42: 3}.get(y, 0)
        d.line([(6 + inset, y), (85 - inset, y)], fill=BLACK)

def art_cg100(d, fg, acc):
    d.rounded_rectangle([27, 9, 64, 38], radius=4, outline=fg, width=3)      # calculator body
    d.rectangle([33, 14, 58, 19], fill=fg)                                   # display
    d.rectangle([43, 23, 48, 34], fill=acc); d.rectangle([40, 26, 51, 31], fill=acc)  # "+"

def art_test(d, fg, acc):
    d.rectangle([28, 10, 63, 37], outline=fg, width=3)
    d.line([(35, 24), (42, 31), (56, 16)], fill=acc, width=4)

def art_hello(d, fg, acc):
    d.rounded_rectangle([30, 10, 61, 37], radius=5, outline=fg, width=3)
    d.rectangle([40, 19, 51, 28], fill=acc)

ARTS = {"cgos": art_cg100, "demo": art_test, "hello": art_hello}

def make(kind, out_dir):
    for sel in (False, True):
        im = Image.new("RGB", (92, 64), WHITE)
        d = ImageDraw.Draw(im)
        if sel:
            highlight(d)
            ARTS[kind](d, WHITE, ORANGE)
        else:
            ARTS[kind](d, NAVY, ORANGE)
        im.save("%s/icon-%s.png" % (out_dir, "sel" if sel else "uns"))

if __name__ == "__main__":
    make(sys.argv[1], sys.argv[2])
