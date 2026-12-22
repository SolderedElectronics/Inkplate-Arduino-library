# -----------
# Simple python script to
# create icon header files for Inkplate 3
# Arduino sketches
#
# Takes all files from /icons and saves them to /binary_Icons
# as 64x64 px, 1 bit per pixel bitmaps for drawBitmap()
#
# -----------

from PIL import Image
import os

SIZE = 64

if not os.path.isdir("./binary_Icons"):
    os.mkdir(os.path.abspath(os.getcwd()) + "/binary_Icons")

for file in sorted(os.listdir("./icons")):
    if not file.endswith(".png"):
        continue
    im = Image.open("./icons/" + file).convert("RGBA")
    im = im.resize((SIZE, SIZE), Image.LANCZOS)
    alp = im.split()[-1]
    s = [0 for x in range(SIZE * SIZE // 8)]
    for y in range(SIZE):
        for x in range(SIZE):
            if alp.getpixel((x, y)) > 128:
                s[(x + SIZE * y) // 8] |= 1 << (7 - (x + SIZE * y) % 8)

    with open("./binary_Icons/icon_s_" + file[:-4] + ".h", "w") as f:
        print("const uint8_t icon_s_" + file[:-4] + "[] PROGMEM = {", file=f)
        print(",".join(list(map(hex, s))), file=f)
        print("};", file=f)
