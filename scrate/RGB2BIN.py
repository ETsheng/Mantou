from PIL import Image
import sys

SRC, DST = sys.argv[1], sys.argv[2]
W = H = 240
BGR = True        # 你的屏是 BGR，必须交换 R/B

img = Image.open(SRC).convert('RGB').resize((W, H), Image.LANCZOS)
px = img.load()
out = bytearray()
for y in range(H):
    for x in range(W):
        r, g, b = px[x, y]
        if BGR:
            r, b = b, r
        v = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
        out += bytes([v >> 8, v & 0xFF])   # 高字节在前，和面板一致
open(DST, 'wb').write(out)
print(f'{DST}: {len(out)} bytes')
