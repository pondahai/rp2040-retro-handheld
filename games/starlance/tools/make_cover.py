"""STAR LANCE 封面：戰機在洞窟星空中朝飛碟開火（96x96）。

    python tools/make_cover.py   （需要 Pillow）

輸出 assets/cover.png（檢視用）與 assets/STARLANCE.RAW（96x96 RGB565 big-endian）。
"""
import os
import random
import struct
from PIL import Image, ImageDraw

W = H = 96
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "assets")

img = Image.new("RGB", (W, H), (6, 6, 22))
d = ImageDraw.Draw(img)
rnd = random.Random(7)
for _ in range(40):                                     # 星空
    x, y = rnd.randrange(W), rnd.randrange(8, 80)
    c = rnd.choice([(80, 80, 120), (150, 150, 200), (255, 255, 255)])
    d.point((x, y), fill=c)

# 地面岩層（遊戲的 8px 階梯地形，放大）
ROCK, ROCKL = (110, 80, 60), (180, 140, 100)
for i, h in enumerate([14, 16, 20, 18, 14, 12, 10, 12, 16, 22, 24, 20]):
    x = i * 8
    d.rectangle([x, H - h, x + 7, H - 1], fill=ROCK)
    d.rectangle([x, H - h, x + 7, H - h + 1], fill=ROCKL)
# 天花板
for i, h in enumerate([10, 8, 6, 6, 8, 10, 12, 10, 8, 6, 6, 8]):
    x = i * 8
    d.rectangle([x, 0, x + 7, h], fill=(60, 44, 84))
    d.rectangle([x, h - 1, x + 7, h], fill=(170, 130, 220))

def sprite(art, col, ox, oy, s):
    for yy, row in enumerate(art):
        for xx, ch in enumerate(row):
            if ch in col:
                d.rectangle([ox + xx * s, oy + yy * s, ox + xx * s + s - 1, oy + yy * s + s - 1], fill=col[ch])

SHIP = [
    "....dd..............",
    "....dGd.............",
    "....dGGd............",
    "..ddGGGGddd.........",
    "yoddGGGGGGGGGGd.....",
    "yoGGGGGcccGGGGGGGGw.",
    "yoddGGGGGGGGGGd.....",
    "..ddGGGGddd.........",
    "....dGGd............",
    "....dGd.............",
    "....dd..............",
]
SC = {"G": (200, 210, 224), "d": (110, 118, 140), "w": (255, 255, 255),
      "c": (80, 200, 255), "o": (255, 150, 30), "y": (255, 230, 80)}
SAUC = [
    ".....cccc.....",
    "....cwccc.....",
    "..rrRRRRRRrr..",
    ".rRRwwRRwwRRr.",
    "rRRRRRRRRRRRRr",
    ".kkkkkkkkkkkk.",
    "..y..y..y..y..",
]
UC = {"c": (80, 200, 255), "w": (255, 255, 255), "r": (150, 30, 40), "R": (230, 60, 60),
      "k": (60, 60, 80), "y": (255, 230, 80)}

# 雷射兩道
for y in (44, 56):
    d.rectangle([46, y, 92, y + 1], fill=(90, 230, 255))
    d.rectangle([60, y, 66, y + 1], fill=(255, 255, 255))
    d.rectangle([84, y, 90, y + 1], fill=(255, 255, 255))
# 噴射火焰
d.rectangle([0, 48, 4, 52], fill=(255, 140, 20))
sprite(SHIP, SC, 4, 34, 2)                              # 主角佔約 1/3 以上
sprite(SAUC, UC, 66, 18, 2)
# 被擊中的飛碟爆炸
d.rectangle([66, 62, 90, 74], fill=(255, 140, 20))
d.rectangle([72, 56, 84, 80], fill=(255, 140, 20))
d.rectangle([72, 64, 84, 72], fill=(255, 230, 80))
d.rectangle([76, 66, 80, 70], fill=(255, 255, 255))

os.makedirs(OUT, exist_ok=True)
img.save(os.path.join(OUT, "cover.png"))
px = img.tobytes()
with open(os.path.join(OUT, "STARLANCE.RAW"), "wb") as f:
    for i in range(0, len(px), 3):
        r, g, b = px[i], px[i + 1], px[i + 2]
        f.write(struct.pack(">H", ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)))
print(os.path.join(OUT, "STARLANCE.RAW"))
