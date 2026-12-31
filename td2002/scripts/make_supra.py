#!/usr/bin/env python3
"""Draws the Toyota Supra's textures anew, at 4 to 16 times the game's size,
and writes them as a texture pack of recolour entries.

    python make_supra.py <tex_dump folder> <out.pack> [preview folder]

The dump (RECOMP_DEBUG=tex_dump=<folder>, a race and the Quick Race page with
the Supra) gives only the palettes and the keys: every shape below is drawn
here, in the 512x512 coordinates of the game's own body picture, whose layout
the car's model fixes. An entry stores for each texel two palette numbers and
a weight, so all the Paintshop colours come out of one drawing.

Only palette numbers the original picture uses may appear: the game marks the
others with alpha FE, which its shader reads as a full mirror.
"""
import json, math, os, struct, sys
from PIL import Image, ImageChops, ImageDraw, ImageFilter

SS = 4


# ---------------------------------------------------------------- geometry

def spline(pts, closed=False, step=6):
    """Catmull-Rom (centripetal) through pts; (x, y, 1) is a corner."""
    P = [(p[0], p[1]) for p in pts]
    corner = [len(p) > 2 for p in pts]
    n, out = len(P), []
    for i in range(n if closed else n - 1):
        b, c = P[i], P[(i + 1) % n]
        a = P[i - 1] if (closed or i) and not corner[i] else (2 * b[0] - c[0], 2 * b[1] - c[1])
        d = P[(i + 2) % n] if (closed or i + 2 < n) and not corner[(i + 1) % n] \
            else (2 * c[0] - b[0], 2 * c[1] - b[1])
        t = [0]
        for u, v in ((a, b), (b, c), (c, d)):
            t.append(t[-1] + max(math.dist(u, v), 1e-6) ** .5)
        for k in range(step):
            x = t[1] + (t[2] - t[1]) * k / step

            def mix(u, v, t0, t1):
                f = (x - t0) / (t1 - t0)
                return (u[0] + (v[0] - u[0]) * f, u[1] + (v[1] - u[1]) * f)
            a1, a2, a3 = mix(a, b, t[0], t[1]), mix(b, c, t[1], t[2]), mix(c, d, t[2], t[3])
            b1, b2 = mix(a1, a2, t[0], t[2]), mix(a2, a3, t[1], t[3])
            out.append(mix(b1, b2, t[1], t[2]))
    if not closed:
        out.append(P[-1])
    return out


def ellipse(cx, cy, rx, ry, a0=0., a1=360., n=96):
    return [(cx + rx * math.cos(math.radians(a0 + (a1 - a0) * i / n)),
             cy + ry * math.sin(math.radians(a0 + (a1 - a0) * i / n))) for i in range(n + 1)]


def rrect(x0, y0, x1, y1, r):
    o = []
    for cx, cy, a in ((x1 - r, y1 - r, 0), (x0 + r, y1 - r, 90), (x0 + r, y0 + r, 180), (x1 - r, y0 + r, 270)):
        o += ellipse(cx, cy, r, r, a, a + 90, 10)
    return o


def flip(pts):
    """The car's other side: the body picture mirrors about y = 181."""
    return [(p[0], 362 - p[1]) + tuple(p[2:]) for p in pts]


class Canvas:
    """A grey picture of w x h units drawn at s texels per unit."""

    def __init__(self, w, h, s, fill=0):
        self.s, self.im = s, Image.new('L', (round(w * s), round(h * s)), int(fill))

    def stamp(self, box, draw, v, blur=0., alpha=1.):
        s, pad = self.s, 2 + int(blur * self.s * 3)
        x0, y0 = max(0, math.floor(box[0] * s) - pad), max(0, math.floor(box[1] * s) - pad)
        x1 = min(self.im.width, math.ceil(box[2] * s) + pad)
        y1 = min(self.im.height, math.ceil(box[3] * s) + pad)
        if x1 <= x0 or y1 <= y0:
            return
        m = Image.new('L', ((x1 - x0) * SS, (y1 - y0) * SS))
        draw(ImageDraw.Draw(m), lambda p: ((p[0] * s - x0) * SS, (p[1] * s - y0) * SS), s * SS)
        m = m.reduce(SS)
        if blur:
            m = m.filter(ImageFilter.GaussianBlur(blur * s))
        if alpha < 1:
            m = m.point(lambda a: int(a * alpha + .5))
        self.im.paste(int(v), (x0, y0, x1, y1), m)

    def poly(self, pts, v, blur=0., alpha=1.):
        xs, ys = [p[0] for p in pts], [p[1] for p in pts]
        self.stamp((min(xs), min(ys), max(xs), max(ys)),
                   lambda d, f, k: d.polygon([f(p) for p in pts], fill=255), v, blur, alpha)

    def line(self, pts, width, v, blur=0., alpha=1.):
        xs, ys, r = [p[0] for p in pts], [p[1] for p in pts], width / 2

        def draw(d, f, k):
            q, w = [f(p) for p in pts], width * k
            d.line(q, fill=255, width=max(1, round(w)), joint='curve')
            for x, y in (q[0], q[-1]):
                d.ellipse((x - w / 2, y - w / 2, x + w / 2, y + w / 2), fill=255)
        self.stamp((min(xs) - r, min(ys) - r, max(xs) + r, max(ys) + r), draw, v, blur, alpha)

    def rect(self, x0, y0, x1, y1, v, blur=0., alpha=1.):
        self.poly([(x0, y0), (x1, y0), (x1, y1), (x0, y1)], v, blur, alpha)

    def rows(self, x0, y0, x1, y1, stops, across=False):
        """A gradient down the rectangle: stops (y, value)."""
        s = self.s
        a, b = (x0, x1) if across else (y0, y1)
        n = max(1, round((b - a) * s))
        g = Image.new('L', (1, n))
        for i in range(n):
            g.putpixel((0, i), int(ramp_at(stops, a + (i + .5) / s) + .5))
        if across:
            g = g.transpose(Image.Transpose.ROTATE_90).transpose(Image.Transpose.FLIP_LEFT_RIGHT)
        w, h = round((x1 - x0) * s), round((y1 - y0) * s)
        self.im.paste(g.resize((w, h), Image.NEAREST), (round(x0 * s), round(y0 * s)))

    def disc(self, cx, cy, r, stops, dx=0., dy=0.):
        """A radial gradient, stops (radius, value), its middle at (dx, dy)."""
        for i in range(24, 0, -1):
            f = i / 24
            self.poly(ellipse(cx + dx * (1 - f), cy + dy * (1 - f), r * f, r * f), ramp_at(stops, r * f))


def ramp_at(stops, x):
    if x <= stops[0][0]:
        return stops[0][1]
    for (a, u), (b, v) in zip(stops, stops[1:]):
        if x <= b:
            return u + (v - u) * (x - a) / (b - a) if b > a else v
    return stops[-1][1]


# ------------------------------------------------------------------ colours

class Ink:
    """Grey value 0..255 -> (palette number, palette number, weight)."""

    def __init__(self, stops):
        a, b, w = [], [], []
        for v in range(256):
            lo = stops[0]
            hi = stops[-1]
            for p, q in zip(stops, stops[1:]):
                if p[0] <= v <= q[0]:
                    lo, hi = p, q
                    break
            else:
                lo = hi = stops[0] if v < stops[0][0] else stops[-1]
            a.append(lo[1])
            b.append(hi[1])
            w.append(round((v - lo[0]) * 255 / (hi[0] - lo[0])) if hi[0] > lo[0] else 0)
        self.a, self.b, self.w = a, b, w


class Palette:
    def __init__(self, folder, name):
        with open(os.path.join(folder, name + '.json')) as f:
            j = json.load(f)
        self.plane, self.hash = int(j['plane_hash'], 16), name
        self.guest = (j['width'], j['height'])
        t = j['palette_argb']
        self.argb = [int(t[i * 8:i * 8 + 8], 16) for i in range(256)]
        with open(os.path.join(folder, j['plane_hash'] + '.xti'), 'rb') as f:
            self.used = sorted(set(f.read()[64:]))

    def near(self, r, g, b):
        def d(i):
            c = self.argb[i]
            return (((c >> 16 & 255) - r) ** 2 + ((c >> 8 & 255) - g) ** 2 + ((c & 255) - b) ** 2)
        return min(self.used, key=d)

    def ink(self, stops):
        """stops (value, 0xRRGGBB)."""
        o = []
        for v, c in stops:
            i = self.near(c >> 16, c >> 8 & 255, c & 255)
            if not o or o[-1][1] != i:
                o.append((v, i))
        return Ink(o)

    def grey(self):
        return self.ink([(v, v * 0x10101) for v in range(8, 256, 8)])


class Picture:
    """Two palette numbers and a weight per texel, built layer by layer."""

    def __init__(self, w, h, s, index):
        size = (round(w * s), round(h * s))
        self.w, self.h, self.s = w, h, s
        self.a, self.b, self.t = (Image.new('L', size, v) for v in (index, index, 0))

    def canvas(self, fill=0):
        return Canvas(self.w, self.h, self.s, fill)

    def lay(self, mask, value, ink):
        a, b, t = value.im.point(ink.a), value.im.point(ink.b), value.im.point(ink.w)
        m = mask.im
        full, edge = m.point(lambda v: 255 * (v > 249)), m.point(lambda v: 255 * (5 < v < 250))
        half = lambda im: im.point(lambda v: 255 * (v > 127))
        low = Image.composite(self.b, self.a, half(self.t))
        new = Image.composite(b, a, half(t))
        self.a.paste(low, (0, 0), edge)
        self.b.paste(new, (0, 0), edge)
        self.t.paste(m, (0, 0), edge)
        self.a.paste(a, (0, 0), full)
        self.b.paste(b, (0, 0), full)
        self.t.paste(t, (0, 0), full)

    def words(self):
        z = Image.new('L', self.a.size)
        return Image.merge('RGBA', (self.a, self.b, self.t, z)).tobytes()

    def look(self, pal):
        def chan(im, k):
            return im.point([pal.argb[i] >> k & 255 for i in range(256)])
        return Image.merge('RGB', [Image.composite(chan(self.b, k), chan(self.a, k), self.t)
                                   for k in (16, 8, 0)])


# ------------------------------------------------------------------- lamps

def ring(mask, value, cx, cy, r):
    """The black rubber seat a lamp sits in."""
    mask.poly(ellipse(cx, cy, r, r), 255)
    value.poly(ellipse(cx, cy, r, r), 10)
    value.line(ellipse(cx, cy, r - .35, r - .35, 200, 340), .35, 74, .12)


def tail_lens(v, cx, cy, r, dark, mid, light, hot=None):
    v.disc(cx, cy, r, [(0, mid), (r * .75, mid), (r, dark)])
    n = 11
    for i in range(n):
        x = cx - r + (i + .5) * 2 * r / n
        h = math.sqrt(max(0, r * r - (x - cx) ** 2)) - .5
        if h > 0:
            v.line([(x, cy - h), (x, cy + h)], .55, dark, .12, .75)
            v.line([(x + .5, cy - h), (x + .5, cy + h)], .3, light, .12, .4)
    if hot:
        v.poly(ellipse(cx, cy, r * .62, r * .62), hot, r * .28)
        v.poly(ellipse(cx, cy, r * .25, r * .25), 255, r * .16)
    v.line([(cx - r * .8, cy - 1), (cx + r * .8, cy - 1)], .9, light, .3, .6)
    v.line(ellipse(cx, cy, r - .5, r - .5, 195, 285), .5, 255, .25, .45)
    v.line(ellipse(cx, cy, r - .15, r - .15), .3, dark, .08)


def tail_panel(pic, pal, x, y, lit):
    grey = pal.grey()
    m, v = pic.canvas(), pic.canvas()
    m.rect(x, y, x + 111, y + 38, 255)
    v.rows(x, y, x + 111, y + 38, [(y, 40), (y + 2, 34), (y + 34, 30), (y + 38, 24)])
    C = [(x + 18.5 + 24 * i, y + 18.5) for i in range(4)]
    for cx, cy in C:
        v.line(ellipse(cx, cy, 11.6, 11.6), .5, 14, .2)
        ring(m, v, cx, cy, 11.1)
    pic.lay(m, v, grey)
    amber = pal.ink([(0, 0x2F1302), (110, 0x5E2604), (190, 0x863606), (255, 0xA05010)])
    red = pal.ink([(0, 0x330000), (100, 0x570000), (190, 0x820000), (255, 0x900000)])
    glow = pal.ink([(0, 0x6B0900), (60, 0xB11900), (130, 0xEF2500), (190, 0xFF4809), (230, 0xFF8114), (255, 0xFF931F)])
    clear = pal.ink([(0, 0x383838), (100, 0x585858), (190, 0x787878), (255, 0xB0B0B0)])
    for i, ink in enumerate((amber, glow if lit else red, glow if lit else red, clear)):
        cx, cy = C[i]
        m, v = pic.canvas(), pic.canvas()
        m.poly(ellipse(cx, cy, 10.3, 10.3), 255)
        if ink is glow:
            tail_lens(v, cx, cy, 10.3, 60, 120, 165, 205)
        else:
            tail_lens(v, cx, cy, 10.3, 30, 115, 205)
        pic.lay(m, v, ink)


def head_lamp(v, cx, cy, r, core, flat):
    """A faceted mirror bowl round a lens (core > 0) or a bulb."""
    v.disc(cx, cy, r, [(0, 120), (r * .5, 165), (r * .85, 215), (r, 120)])
    n = 20
    for i in range(n):
        a = i * 360 / n + 9
        g = (232, 118, 190, 88)[i % 4]
        inner = max(core, r * .3)
        v.poly([(cx + inner * math.cos(math.radians(a)), cy + inner * math.sin(math.radians(a)))]
               + ellipse(cx, cy, r * .93, r * .93, a, a + 360 / n, 4), g, .15, .62)
    v.poly(ellipse(cx, cy + r * .55, r * .6, r * .28), 240, r * .14, .7)      # light from the road
    v.poly(ellipse(cx - r * .1, cy - r * .62, r * .55, r * .2), 70, r * .14, .5)
    if core:
        v.poly(ellipse(cx, cy, core + .8, core + .8), 200)
        v.disc(cx, cy, core, [(0, flat + 26), (core * .7, flat), (core, max(8, flat - 16))])
        v.poly(ellipse(cx - core * .35, cy - core * .4, core * .28, core * .2), 210, .2, .8)
    else:
        v.poly(ellipse(cx, cy, r * .27, r * .27), 90, .2)
        v.poly(ellipse(cx, cy, r * .2, r * .2), 235, .2)
        v.line([(cx, cy + r * .25), (cx, cy + r * .9)], .5, 96, .1, .7)
    v.line(ellipse(cx, cy, r - .5, r - .5, 190, 300), .5, 250, .2, .7)
    v.line(ellipse(cx, cy, r - .1, r - .1), .35, 40, .1)


def head_panel(pic, pal, x, y, lit):
    grey = pal.grey()
    m, v = pic.canvas(), pic.canvas()
    m.rect(x, y, x + 107, y + 38, 255)
    v.rows(x, y, x + 107, y + 38, [(y, 104), (y + 14, 92), (y + 18, 66), (y + 28, 60), (y + 30, 40), (y + 37, 28), (y + 38, 10)])
    L = [(25.5, 16.5, 9.9, 0., 0), (55.5, 16.5, 9.9, 3.8, 20), (86., 16.5, 8.7, 3.4, 44)]
    for cx, cy, r, _, _ in L:
        v.line(ellipse(x + cx, y + cy, r + 2.3, r + 2.3), .4, 120, .15, .6)
        ring(m, v, x + cx, y + cy, r + 2)
    pic.lay(m, v, grey)
    warm = pal.ink([(8, 0x2C2715), (70, 0xB89030), (110, 0xF1D851), (165, 0xFFFD59), (215, 0xFFFE9A), (250, 0xFFFFFF)])
    for i, (cx, cy, r, core, flat) in enumerate(L):
        m, v = pic.canvas(), pic.canvas()
        m.poly(ellipse(x + cx, y + cy, r, r), 255)
        on = lit and i < 2
        head_lamp(v, x + cx, y + cy, r, core, 90 if on else flat)
        if on:
            v.poly(ellipse(x + cx, y + cy, r * .8, r * .8), 235, r * .25, .55)
        pic.lay(m, v, warm if on else grey)


def brake_bar(pic, pal, x, y, lit):
    m, v = pic.canvas(), pic.canvas()
    m.poly([(x + 1, y), (x + 37, y), (x + 38, y + 1), (x + 38, y + 3), (x, y + 3), (x, y + 1)], 255)
    v.rows(x, y, x + 38, y + 3, [(y, 210), (y + 1, 150), (y + 3, 60)])
    for i in range(1, 19):
        v.line([(x + i * 2, y + .4), (x + i * 2, y + 2.6)], .3, 30, .08, .6)
    pic.lay(m, v, pal.ink([(0, 0xB11900), (120, 0xFD2900), (255, 0xFF6813)]) if lit else
            pal.ink([(0, 0x330000), (120, 0x650000), (255, 0x900000)]))


# -------------------------------------------------------------------- body

ARCHES = ([(70, -4), (70.3, 0), (71, 7), (73, 19), (76.3, 31), (81.5, 40), (89, 47.3), (97, 52), (104.5, 54.6),
           (112.5, 55.2), (121, 54.3), (129, 51.6), (137.5, 47.5), (144.5, 41.5), (150, 35), (153.2, 27.5),
           (154.7, 20), (155, 13), (154, 5.5), (153, 0), (152.6, -4)],
          [(351, -4), (353.5, 0), (357.3, 5.5), (359.5, 12), (361.5, 20), (365, 30), (370.5, 39.5), (377.5, 47),
           (385, 52.7), (393, 56), (402.5, 57.2), (412, 56.3), (420, 53.8), (427.5, 50), (434, 44), (438.7, 37),
           (441.8, 28), (443.7, 20), (444.6, 11), (445, 0), (445, -4)])
# Where the car's model puts the picture round the side window: picture x, y,
# then along and up the car as the garage camera sees it (from 18 degrees
# above). Each triangle stretches the picture its own way, so a curve drawn
# straight into it gets corners: the black frame is drawn as seen and carried
# back through these triangles. The panes are pieces of the model of their
# own, with corners the frame has to cover. (The detailed model; the coarse
# one of far cars shows SIDE_REAR and SIDE_MAIN as glass.)
SIDE_AT = [(197.25, 114.75, -2.494, 2.222), (228.75, 114.75, -1.084, 2.277), (196.75, 117.5, -2.482, 2.34), (228.75, 117.75, -1.088, 2.402),
           (196.75, 124.0, -2.522, 2.589), (228.75, 124.0, -1.107, 2.635), (293.5, 83.75, 1.888, 0.51), (232.25, 83.75, -0.984, 0.592),
           (323.25, 67.75, 2.917, -0.015), (228.5, 70.0, -1.125, 0.084), (177.25, 74.75, -3.323, 0.282), (182.5, 84.0, -3.105, 0.71),
           (182.75, 114.25, -3.078, 2.122), (146.0, 126.0, -4.686, 2.272), (154.5, 110.25, -4.202, 1.86), (157.75, 104.75, -4.125, 1.685),
           (182.5, 98.5, -3.091, 1.398), (176.0, 98.0, -3.375, 1.372), (175.5, 87.25, -3.388, 0.895), (156.0, 85.75, -4.255, 0.771),
           (156.75, 88.75, -4.204, 0.947), (316.5, 79.5, 2.641, 0.493), (311.0, 86.25, 2.533, 0.581), (272.25, 99.0, 0.743, 1.444),
           (280.5, 105.75, 1.028, 1.662), (252.25, 112.5, -0.083, 2.068), (265.25, 116.5, 0.524, 2.045), (257.5, 119.5, 0.169, 2.267),
           (149.25, 92.5, -4.511, 1.136), (116.5, 108.25, -5.818, 1.251), (149.0, 96.0, -4.528, 1.303), (151.75, 100.75, -4.408, 1.527),
           (131.0, 122.75, -5.193, 1.982)]
SIDE_TRI = [(0, 1, 2), (1, 2, 3), (2, 3, 4), (3, 4, 5), (6, 7, 8), (7, 8, 9), (10, 9, 11), (9, 11, 7),
            (12, 2, 13), (2, 13, 4), (14, 15, 12), (16, 17, 11), (17, 11, 18), (11, 18, 19), (18, 19, 20), (8, 21, 6),
            (21, 6, 22), (6, 22, 23), (22, 23, 24), (23, 24, 25), (24, 25, 26), (25, 26, 27), (5, 27, 3), (27, 3, 25),
            (3, 25, 1), (20, 28, 19), (28, 19, 29), (28, 30, 29), (30, 29, 31), (29, 31, 14), (31, 14, 15), (29, 32, 14),
            (32, 14, 13), (14, 13, 12), (10, 19, 11), (2, 12, 0)]
SIDE_WIN = [(-4.67, 1.3), (-4.6, 1.55), (-4.42, 1.725), (-4.12, 1.87), (-3.62, 2.065), (-3.09, 2.23), (-2.49, 2.345),
            (-1.8, 2.4), (-1.12, 2.39), (-.55, 2.3), (-.06, 2.145), (.36, 1.875), (.78, 1.56), (1.37, 1.08),
            (2.02, .535, 1), (1.3, .52), (.2, .535), (-.98, .565), (-2.1, .615), (-3.1, .685), (-3.6, .745),
            (-4.02, .83), (-4.33, .945), (-4.56, 1.105)]
SIDE_REAR = [(152.3, 95), (153.8, 92.6), (158, 90.6), (165, 89), (174, 88, 1), (174, 104.6, 1), (166, 103.6),
             (159, 102), (154.3, 99)]
SIDE_MAIN = [(186, 86.5, 1), (285, 86.5, 1), (254, 108.4), (250, 110.6), (245, 111.4, 1), (186, 111.4, 1)]


def side_map(p):
    """A point of the side view -> the picture."""
    best = None
    for t in SIDE_TRI:
        (ua, va, ax, ay), (ub, vb, bx, by), (uc, vc, cx, cy) = (SIDE_AT[i] for i in t)
        d = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy)
        if abs(d) < 1e-6:
            continue
        i = ((by - cy) * (p[0] - cx) + (cx - bx) * (p[1] - cy)) / d
        j = ((cy - ay) * (p[0] - cx) + (ax - cx) * (p[1] - cy)) / d
        k = 1 - i - j
        q = (min(i, j, k), (i * ua + j * ub + k * uc, i * va + j * vb + k * vc))
        if best is None or q[0] > best[0]:
            best = q
        if q[0] >= 0:
            break
    return best[1]


def side_window():
    """The black frame of the side windows, in the picture."""
    q, o = spline(SIDE_WIN, True, 12), []
    for a, b in zip(q, q[1:] + q[:1]):
        n = max(1, math.ceil(math.dist(a, b) / .01))
        o += [side_map((a[0] + (b[0] - a[0]) * i / n, a[1] + (b[1] - a[1]) * i / n)) for i in range(n)]
    return o


REAR = [(57, 181), (57.2, 170), (58.2, 157), (60.3, 146.5), (64.5, 136.5), (70, 128.8), (76.5, 123.6), (84, 120.6),
        (92, 119.1), (108, 118.7), (127, 119.1), (138, 120.6), (145, 122.3), (148.6, 125), (150, 130), (150.7, 140), (151, 160)]
REAR_IN = [(61, 181), (61.2, 172), (62.2, 160), (64, 150), (68, 139.5), (73, 131.8), (79, 126.8), (86, 124.4),
           (96, 123.8), (120, 123.8), (134, 124.4), (141.5, 125.8), (145, 128.5), (146.4, 135), (147.6, 146), (148, 162)]
FRONT = [(258, 181), (258, 150), (258.2, 129), (260, 121.3), (263.3, 116), (268, 112.4), (306, 86.8), (310, 85.8),
         (313.5, 87), (319, 94.5), (326, 103.5), (331.5, 112), (335.8, 122), (339, 133), (341.7, 145), (343.3, 158), (344, 170)]
FRONT_IN = [(261, 181), (261, 150), (261.2, 130), (263, 122.5), (266, 118), (270, 115), (306.5, 91.2), (311, 90, 1),
            (315, 94.5), (319.5, 103), (323.3, 114), (326.5, 127), (328.6, 141), (329.7, 155), (330, 170)]
DOOR = [(196, 13.6, 1), (184.3, 29, 1), (181, 33.5), (177.6, 40.5), (175.4, 48), (174.5, 57), (174.7, 66), (176.6, 74), (180.3, 81.3), (182.4, 85)]
DOOR_F = [(305, 13.6, 1), (311, 22), (314.6, 33), (316, 45), (315.9, 58), (314, 66.5), (309.5, 72.5), (302, 78), (296, 82), (289.5, 86.2)]
SKIRT = [(171.5, 25.5), (173.5, 20.5), (180, 15.8), (188, 12.8), (197, 11.7), (260, 11.6), (329, 11.6), (336, 12.8),
         (338, 15), (332, 17.8), (318, 19.8), (300, 21.4), (270, 23.4), (245, 28), (222, 30.6), (196, 32), (178, 32.2), (173, 30)]
# Toyota's script lettering, one stroke per letter, on a 0..64 by 0..16 field
SCRIPT = [([(21, 3.4), (18.5, 1.2), (13, .9), (8.5, 2.3), (8.3, 3.8), (14, 4.6), (17.5, 6), (15.5, 8.2), (8, 8.8), (0, 8.4)], 1.7),
          ([(17.6, 5.9), (18, 8.3), (20.5, 8.9), (23.5, 7), (24.6, 4.6)], 1.25),
          ([(24.6, 4.6), (24.6, 8), (26.6, 8.6), (29, 6.2)], 1.2),
          ([(31, 4.4), (29.6, 9), (28.8, 14.6)], 1.35),
          ([(30, 6.2), (33, 4.2), (35.6, 5), (34.8, 7.6), (31.2, 8.6)], 1.2),
          ([(38.6, 4.4), (37.6, 8.8)], 1.3), ([(37.9, 7), (40.2, 4.9), (43, 4.4)], 1.2),
          ([(51.5, 4.4), (48, 3.8), (44.6, 5.6), (44.4, 7.8), (47, 8.4), (50.2, 6.6), (52, 3.6)], 1.3),
          ([(52, 3.6), (51.2, 7.4), (53.6, 8.6), (58, 8.8), (64, 8.8)], 1.45)]


def both(f, pts, *a, **k):
    f(pts, *a, **k)
    f(flip(pts), *a, **k)


def body(pal, s):
    """The whole 512x512 body picture at s texels per texel."""
    paint, grey = Ink([(round((i - 5) * 255 / 11), i) for i in range(5, 17)]), pal.grey()
    P = lambda i: (i - 5) * 255 / 11            # a palette step of the paint ramp
    pic = Picture(512, 512, s, 41)
    v, m = pic.canvas(P(16)), pic.canvas()

    # paint: the light from above, then the panel shapes
    m.rect(0, 0, 512, 362, 255)
    side = [(0, P(5)), (4, P(5.4)), (10, P(8)), (16, P(9.6)), (22, P(10)), (58, P(10)), (62, P(11.6)), (66, P(15)), (69, P(16))]
    v.rows(0, 0, 512, 70, side)
    v.rows(0, 292, 512, 362, [(362 - y, c) for y, c in reversed(side)])
    sk = spline(SKIRT, True)
    dark, lite = P(6.4), P(13.4)
    both(v.poly, sk, P(9.3), .5)
    both(v.line, sk[9 * 6:18 * 6 - 6], 2.2, P(7.2), .7, .8)
    both(v.line, spline(SKIRT[:9]), 1.3, P(14), .3)
    both(v.line, [(196, 14.8), (304, 14.8)], 1, P(12.6), .3)
    gaps = [([(0, 74.5), (25, 74.5), (29.6, 72.3), (31.5, 67.5), (31.5, 0)], 1, 0),
            ([(149, 36.5), (178.5, 36.5)], 0, -1), (spline(DOOR), 1, 0), (spline(DOOR_F), 1, 0),
            ([(196, 13.6), (305, 13.6)], 0, 1)]
    gaps[0] = (spline([(0, 74.5, 1), (24, 74.5, 1), (29.4, 72.4), (31.5, 67, 1), (31.5, -2)]), 1, 0)
    seal = lambda q: q + flip(q[::-1])
    hood = [(311, 86.5), (512, 86.5)]
    lines = [seal(spline([(0, 115.5, 1), (136, 115.5, 1), (146, 116.8), (152, 120), (154.3, 126), (154.5, 134, 1), (154.5, 181)])),
             hood, flip(hood), [(502.5, 117), (502.5, 245)]]
    for g, dx, dy in gaps:
        both(v.line, [(x + dx * .75, y + dy * .75) for x, y in g], .7, lite, .2, .8)
    for g in lines:
        v.line(g, 1.6, P(12.5), .5, .6)
    flap = rrect(47.3, 292.3, 66.7, 305.7, 3.2)
    v.line([(x + .5, y + .6) for x, y in flap + flap[:1]], .6, lite, .2, .8)
    for sgn in (0, 1):                            # door handles: a hollow and its lever
        f = flip if sgn else (lambda q: q)
        v.poly(f(rrect(187.5, 66.8, 206, 71.2, 2)), P(11.5), .4)
        v.poly(f(rrect(190.5, 67.5, 204.5, 69.7, 1)), P(16), .1)
        v.line(f([(191, 70), (204, 70)]), .5, P(8), .15)
    both(v.line, [(438, 38.4), (497, 38.4), (508, 38.8)], .8, lite, .2)
    both(v.poly, rrect(449.8, 29.8, 465.2, 35.2, 1), P(7.5), .3)
    both(v.poly, rrect(35.8, 46.8, 50.2, 52.2, 1), P(7.5), .3)
    both(v.line, [(211.4, 0), (211.4, 13)], .5, lite, .15)

    # rear bumper
    m.rect(0, 363, 168, 460, 255)
    v.rows(0, 363, 168, 460, [(363, P(16)), (369, P(16)), (372, P(14.2)), (386, P(14)), (390, P(16)), (405, P(16)),
                              (412, P(10.4)), (416, P(10)), (442, P(10)), (452, P(6)), (460, P(5))])
    for x in (18.5, 149.5):
        v.line([(x + .6, 363), (x + .6, 387)], .6, P(16), .15)
    v.poly(rrect(43.5, 412.5, 124.5, 435, 5), P(8.6), .8)
    v.poly(rrect(57, 414, 111, 433.5, 2.5), P(9.6), .5)
    v.poly(rrect(66.6, 413.4, 101.4, 433, 1.2), P(5.2), .25)
    v.line([(46, 413.2), (122, 413.2)], .9, P(5.4), .3, .8)
    v.line([(48, 434.6), (120, 434.6)], 1.2, P(14), .35)
    v.poly([(160, 412), (168, 400), (168, 412)], P(10), 1.5, .8)
    # badge fields
    m.rect(169, 402, 288, 459, 255)
    v.rect(169, 402, 288, 459, P(14))
    m.rect(289, 363, 343, 404, 255)
    v.rect(289, 363, 343, 404, P(14))
    m.rect(374, 424, 436, 472, 255)
    v.rect(374, 424, 436, 472, P(16))
    m.rect(493, 464, 511, 489, 255)
    v.rows(493, 464, 511, 489, [(464, P(8)), (478, P(9)), (489, P(11))])
    # front bumper
    m.rect(344, 363, 512, 415, 255)
    v.rows(344, 363, 512, 415, [(363, P(16)), (374, P(16)), (382, P(10.2)), (386, P(10)), (406, P(10)), (411, P(11)), (415, P(8))])
    v.poly(rrect(407.5, 386, 448.5, 397, 1.8), P(8.4), .5)
    v.poly(spline([(380, 393.2, 1), (476, 393.2, 1), (472, 401), (468.5, 409.5, 1), (387.5, 409.5, 1), (384, 401)], True), P(7.6), .5)
    v.line([(387, 408.6), (469, 408.6)], 1.6, P(15), .4)
    v.line([(380, 393.4), (476, 393.4)], .7, P(5.4), .25)
    for k in (1, -1):
        X = lambda q: q if k > 0 else [(856 - p[0],) + tuple(p[1:]) for p in q]
        v.poly(X([(355.6, 390), (368.6, 390), (374.5, 408.6), (362.5, 408.6)]), P(7.6), .6)
        v.line(X([(362.6, 408), (374, 408)]), 1.4, P(15), .35)
        v.line(X([(369.6, 391), (374.4, 406)]), .8, P(13), .3)
    # badge shadows, soft, under the metal laid on below
    emblem = [(313, 385.5, 14.3, 11), (406, 446.7, 14.3, 11)]
    for cx, cy, rx, ry in emblem:
        for e in rings(cx + .5, cy + .8, rx, ry):
            v.line(e, 2.6, P(7), .45, .8)
    word = letters(183.5, 435, 1.)
    script = [([(207.6 + x, 407 + y) for x, y in spline(q)], w) for q, w in SCRIPT]
    for q, w in word + script:
        v.line([(x + .45, y + .8) for x, y in q], w + .4, P(8), .35, .85)
    pic.lay(m, v, paint)

    # everything black, grey and chrome
    m, v = pic.canvas(), pic.canvas()
    for q in ([(153, 0), (353.6, 0), (353.6, 4), (153, 4)], [(444.8, 0), (512, 0), (512, 11), (444.8, 11)]):
        both(m.poly, q, 255)
        both(v.poly, q, 32)
    both(v.line, [(153, 3.4), (354, 3.4)], .8, 62, .2)
    both(v.line, [(445, 10.4), (512, 10.4)], .8, 62, .2)
    for a in ARCHES:
        q = spline(a)
        both(m.poly, q, 255)
        both(v.poly, q, 8)
        both(v.line, [(x, y - .9) for x, y in q], .8, 34, .3)          # the rolled lip
    for g, _, _ in gaps:
        both(m.line, g, .55, 255, 0, .85)
        both(v.line, g, 1.5, 10)
    for g in lines:
        m.line(g, .5, 255, 0, .6)
        v.line(g, 1.5, 12)
    m.line(flap + flap[:1], .5, 255, 0, .8)
    v.line(flap + flap[:1], 1.5, 10)
    both(m.line, [(210.5, -1), (210.5, 13.8)], .9, 255)
    both(v.line, [(210.5, -1), (210.5, 13.8)], 2, 8)
    slit = [(438, 38.95), (497, 38.95), (505, 39.5), (497, 40.05), (438, 40.05)]
    both(m.poly, slit, 255)
    both(v.poly, slit, 8)
    for f in (flip, lambda q: q):
        m.poly(f(ellipse(189.4, 69.8, .9, .9)), 255)                   # lock
        v.poly(f(ellipse(189.4, 69.8, 1.2, 1.2)), 104)
        v.line(f([(189.4, 69.3), (189.4, 70.3)]), .3, 16)
    rear, front = seal(spline(REAR + [(151, 181)])), seal(spline(FRONT + [(344, 181)]))
    sides = side_window()
    for q in (rear, front, sides, flip(sides)):
        m.poly(q, 255)
        v.poly(q, 30)
        v.line(q + q[:1], .7, 14, .15)
        v.line([(x, y - .1) for x, y in q + q[:1]], .3, 58, .1, .5)
    m.rect(0, 362, 512, 512, 0)                   # what the mirrored half spilled
    # rear bumper
    for x in (18.5, 149.5):
        m.line([(x, 363.3), (x, 387)], .5, 255, 0, .7)
        v.line([(x, 363.3), (x, 387)], 1.5, 10)
    lid = spline([(0, 393.5, 1), (30, 393.5, 1), (34, 391.5, 1), (134, 391.5, 1), (138, 393.5, 1), (168, 393.5)])
    m.line(lid, .6, 255, 0, .85)
    v.line(lid, 1.6, 10)
    tip = rrect(26.8, 451, 40.2, 456.4, 2)
    m.poly(tip, 255)
    v.poly(tip, 8)
    v.line(tip, .7, 88, .15)
    for q in ([(65, 369.4), (103, 369.4), (104, 373.4), (64, 373.4)],):
        m.poly(q, 255, .15, .9)
        v.poly(q, 24)
    # front bumper: lip, opening with its mesh, brake ducts
    m.rect(344, 415, 512, 423, 255)
    v.rows(344, 415, 512, 423, [(415, 60), (416, 44), (417, 32), (423, 24)])
    m.poly(rrect(387, 398, 469, 405, .8), 255)
    v.poly(rrect(386, 397, 470, 406, .8), 8)
    mesh = pic.canvas()
    for i in range(-8, 90, 2):
        v.line([(386 + i, 397.6), (386 + i + 8, 405.6)], .35, 44, .05)
        v.line([(386 + i + 8, 397.6), (386 + i, 405.6)], .35, 44, .05)
    v.line([(387, 398.4), (469, 398.4)], 1.4, 8, .4)
    for k in (1, -1):
        X = lambda q: q if k > 0 else [(856 - p[0],) + tuple(p[1:]) for p in q]
        q = X([(357.6, 395.6), (367.6, 395.6), (370, 402.5), (370, 404), (363.4, 404), (360.4, 400)])
        m.poly(q, 255)
        v.poly(q, 8)
        for i in range(3):
            v.line(X([(360 + i, 397.8 + 2 * i), (369 + i * .4, 397.8 + 2 * i)]), .4, 40, .08)
    # number plate with the script
    m.rect(438, 424, 512, 463, 255)
    v.rect(438, 424, 512, 463, 8)
    v.line(rrect(439.6, 425.6, 511, 461.4, 3) + [(511, 458.4)], .8, 70, .1)
    v.poly(rrect(442, 428, 508.6, 459.4, 2.4), 32)
    v.line(rrect(442.6, 428.6, 508, 458.8, 2.2) + [(508, 456.6)], .4, 56, .1)
    for q, w in SCRIPT:
        v.line([(443 + x, 436.4 + y) for x, y in spline(q)], w, 200)
    # rubber and metal strips
    for x0, y0, x1, y1, g in ((438, 464, 492, 485, [(464, 14), (470, 34), (478, 58), (480, 66), (482, 92), (485, 100)]),
                              (175, 481, 222, 512, [(481, 66), (488, 50), (496, 36), (506, 24), (512, 14)]),
                              (241, 477, 286, 505, [(477, 36), (505, 28)])):
        m.rect(x0, y0, x1, y1, 255)
        v.rows(x0, y0, x1, y1, g)
    m.rect(223, 492, 231, 512, 255)
    v.rect(223, 492, 231, 512, 8)
    v.rows(223, 492, 231, 506.6, [(223, 120), (224.3, 200), (226, 150), (228.5, 100), (231, 60)], True)
    dashboard(m, v)
    # badges
    for i, (cx, cy, rx, ry) in enumerate(emblem):
        for e in rings(cx, cy, rx, ry):
            m.line(e, 2.5, 255)
            v.line(e, 3, 150 if i == 0 else 112)
            v.line([(x, y - .55) for x, y in e], .7, 216 if i == 0 else 168, .2)
            v.line([(x, y + .8) for x, y in e], .5, 84 if i == 0 else 64, .2, .8)
    for q, w in word + script:
        m.line(q, w, 255)
        v.line(q, w + .6, 142)
        v.line([(x, y - w * .25) for x, y in q], w * .4, 212, .12)
    pic.lay(m, v, grey)

    # glass: dark at the edges, a breath lighter across the middle
    m, v = pic.canvas(), pic.canvas(60)
    glass = pal.ink([(0, 0x181818), (110, 0x222828), (255, 0x303838)])
    fi, ri = seal(spline(FRONT_IN + [(330, 181)])), seal(spline(REAR_IN + [(148, 181)]))
    small, main = spline(SIDE_REAR, True), spline(SIDE_MAIN, True)
    for q in (fi, ri, small, flip(small), main, flip(main)):
        m.poly(q, 255)
        v.poly(q, 235)
        v.line(q + q[:1], 1.6, 90, .7)
    for i in range(13):                           # heated rear window
        y = 133 + i * 8
        v.line([(66 + 3 * math.cos((y - 181) / 60 * 1.5 + 3.14) + 3, y), (145, y)], .3, 130, .08, .55)
    pic.lay(m, v, glass)

    # lamps, markers and the red corners the original leaves unused
    red = pal.ink([(0, 0x330000), (120, 0x730000), (255, 0x970000)])
    amber = pal.ink([(0, 0x2F1302), (110, 0x763005), (190, 0x963D07), (255, 0xCD5309)])
    for x0, y0, x1, y1, ink in ((37, 48, 49, 51, red), (451, 31, 464, 34, amber)):
        m, v = pic.canvas(), pic.canvas(110)
        q = rrect(x0, y0, x1, y1, .7)
        both(m.poly, q, 255)
        both(v.line, [(x0 + 1, y0 + .7), (x1 - 1, y0 + .7)], .6, 235, .2)
        for i in range(int(x1 - x0)):
            both(v.line, [(x0 + i + .5, y0 + .3), (x0 + i + .5, y1 - .3)], .3, 40, .08, .6)
        pic.lay(m, v, ink)
    m, v = pic.canvas(), pic.canvas(120)
    for x0 in (357, 489):
        m.poly(rrect(x0, 391, x0 + 10, 395.8, .6), 255)
        v.rows(x0, 391, x0 + 10, 396, [(391, 120), (392, 230), (393.4, 150), (396, 50)])
        for i in range(1, 10):
            v.line([(x0 + i, 391.4), (x0 + i, 395.4)], .3, 40, .08, .6)
    pic.lay(m, v, amber)
    brake_bar(pic, pal, 65, 370, 0)
    tail_panel(pic, pal, 169, 363, 0)
    head_panel(pic, pal, 289, 474, 0)
    return pic


def rings(cx, cy, rx, ry):
    """Toyota's three ellipses."""
    return (ellipse(cx, cy, rx, ry), ellipse(cx, cy - ry * .47, rx * .63, ry * .47),
            ellipse(cx, cy + ry * .02, rx * .27, ry * .93))


def letters(x, y, k):
    """TOYOTA in plain wide capitals, 11 high."""
    o = []
    for i, c in enumerate('TOYOTA'):
        q = {'T': [[(.6, .5), (9, .5)], [(4.8, .5), (4.8, 10.5)]],
             'O': [ellipse(5, 5.5, 4.4, 5)],
             'Y': [[(.8, .5), (4.8, 6)], [(8.8, .5), (4.8, 6), (4.8, 10.5)]],
             'A': [[(.6, 10.5), (4.8, .5), (9, 10.5)], [(2.1, 7.4), (7.5, 7.4)]]}[c]
        o += [([(x + (i * 11.2 + a) * k, y + b * k) for a, b in s], 1.75 * k) for s in q]
    return o


def dashboard(m, v):
    m.rect(0, 461, 172, 512, 255)
    v.rows(0, 461, 172, 512, [(461, 64), (465, 54), (470, 40), (478, 28), (484, 16), (486, 8), (512, 8)])
    v.poly(spline([(22, 485), (25, 478), (32, 469), (41, 464), (50, 464), (59, 469), (70, 471.5), (103, 472), (106, 476), (106, 512, 1), (22, 512, 1)], True), 8, .4)
    v.poly(spline([(24.5, 485.5, 1), (27, 479), (32, 473), (38, 471), (50, 471), (56, 473), (60.5, 479), (63, 485.5, 1), (52, 484), (36, 484)], True), 128)
    for cx in (36.8, 50.3):
        v.poly(ellipse(cx, 477.6, 5.6, 5.4), 18)
        for a in range(150, 391, 24):
            c, d = math.cos(math.radians(a)), math.sin(math.radians(a))
            v.line([(cx + 3.9 * c, 477.6 + 3.8 * d), (cx + 4.8 * c, 477.6 + 4.7 * d)], .35, 215)
        v.line([(cx, 477.6), (cx + 3, 475)], .4, 200)
        v.poly(ellipse(cx, 477.6, .9, .9), 88)
    for cx in (74, 82, 90, 98):
        v.poly(ellipse(cx, 477.5, 2.9, 2.9), 48)
        v.poly(ellipse(cx, 477.5, 2.2, 2.2), 140)
        v.line([(cx, 477.5), (cx + 1.2, 476.2)], .35, 24)
    v.poly(rrect(73, 485, 102, 496, 1.4), 36)
    v.rect(85, 486.6, 97, 488.6, 132)
    for i in range(5):
        v.rect(85 + i * 3, 490.8, 86.2 + i * 3, 491.6, 160)
    for cx in (79, 87.5, 96):
        v.poly(ellipse(cx, 496, 3, 3), 68)
        v.poly(ellipse(cx, 496, 2.2, 2.2), 12)
    for cx in (82, 91):
        v.poly(ellipse(cx, 504, 3, 3), 60)
        v.line([(cx, 502), (cx, 503.4)], .5, 130)
    v.poly(rrect(128, 473, 150, 478, 1), 24)
    v.line(rrect(128, 473, 150, 478, 1), .4, 58)


def lamps(pal, s, lit):
    pic = Picture(128, 128, s, pal.near(128, 128, 128))
    tail_panel(pic, pal, 3, 2, lit)
    head_panel(pic, pal, 3, 44, lit)
    brake_bar(pic, pal, 3, 86, lit)
    return pic


def wheel(pal, s):
    """Tyre wall and five-spoke rim; the model cuts the spokes out itself."""
    pic = Picture(128, 128, s, pal.near(0, 0, 0))
    m, v = pic.canvas(), pic.canvas()
    m.rect(0, 0, 128, 128, 255)
    cx, cy = 64, 64
    wall = [(38.8, 8), (41, 4), (43, 24), (46, 62), (50, 100), (55, 128), (59.5, 136), (61.3, 160), (62.2, 150), (62.6, 0)]
    for i in range(120):
        r = 62.6 - i * (62.6 - 38) / 120
        v.poly(ellipse(cx, cy, r, r, n=160), ramp_at(wall, r))
    for r, g in ((57.6, 104), (52.4, 92), (52.9, 128)):
        v.line(ellipse(cx, cy, r, r, n=160), .35, g, .1)
    rim = [(0, 118), (4, 150), (11, 172), (13, 178), (20, 226), (27, 214), (33, 206), (37, 216), (38.4, 168), (39, 70)]
    for i in range(90):
        r = 39 * (1 - i / 90)
        v.poly(ellipse(cx, cy, r, r, n=120), ramp_at(rim, r))
    v.line(ellipse(cx, cy, 38, 38, n=120), .5, 244, .12)
    for i in range(5):                            # the windows between the spokes
        c, d = math.cos(math.radians(i * 72)), math.sin(math.radians(i * 72))
        turn = lambda q: [(cx + x * c - y * d, cy + x * d + y * c) for x, y in q]
        win = spline([(14.5, 34.5), (11, 28), (6.5, 20.5), (0, 17.3), (-6.5, 20.5), (-11, 28), (-14.5, 34.5)])
        v.line(turn(win), 2.6, 236, .8, .6)
        v.line(turn(win), .7, 118, .15)
        v.line(turn([(x * .95, y + .5) for x, y in win]), .4, 246, .12, .8)
    v.line(ellipse(cx, cy, 13.4, 13.4), .7, 118, .15)
    v.line(ellipse(cx, cy, 12.7, 12.7), .4, 220, .12)
    for i in range(5):                            # wheel nuts round the cap
        a = math.radians(i * 72 - 90)
        x, y = cx + 8.6 * math.cos(a), cy + 8.6 * math.sin(a)
        v.poly(ellipse(x, y, 1.7, 1.7), 84, .15)
        v.poly([(x + 1.15 * math.cos(math.radians(k * 60)), y + 1.15 * math.sin(math.radians(k * 60))) for k in range(6)], 176)
    v.poly(ellipse(cx, cy, 4.6, 4.6), 104, .15)
    v.disc(cx, cy, 4.2, [(0, 200), (3, 164), (4.2, 120)], -1, -1)
    # the brake behind the wheel
    v.rect(110, 110, 128, 128, 34)
    v.poly(ellipse(119, 119, 4.8, 8.4), 52)
    v.poly(ellipse(119.8, 119, 3.9, 7.6), 24)
    v.line(ellipse(119, 119, 4.8, 8.4), .4, 74, .1)
    pic.lay(m, v, pal.grey())
    return pic


# -------------------------------------------------------------------- pack

BODY = ('FB24FA7D143B0078', '3A1599BDD7905DCF')          # race and garage, menu
LAMPS = (('B59AF78AAB77ABD2', 0), ('064B6039BF04C7CE', 1), ('F24B9A5199A9A6B2', 0), ('05C26DB31D76F368', 1))
WHEELS = ('3774AFB550AD1D18', '90ED79AAB7AAC923')
FLAGS = 3 | 0x80 | 0x100                                 # world, recolour, blended levels


def chain(draw, top, guest):
    """Levels from top texels wide down to the game's own size, each drawn anew."""
    o, w = [], top
    while w >= guest:
        o.append(draw(w))
        w //= 2
    return o


def main():
    dump, out = sys.argv[1], sys.argv[2]
    look = sys.argv[3] if len(sys.argv) > 3 else None
    items = []
    p = Palette(dump, BODY[0])
    pics = chain(lambda w: body(p, w / 512), 2048, 256)
    items.append((p, pics[:3]))
    q = Palette(dump, BODY[1])
    assert q.argb == p.argb and set(p.used) & set(q.used)
    q.shares = 0
    items.append((q, pics))
    for n, lit in LAMPS:
        p = Palette(dump, n)
        items.append((p, chain(lambda w: lamps(p, w / 128, lit), 512, p.guest[0])))
    for n in WHEELS:
        p = Palette(dump, n)
        items.append((p, chain(lambda w: wheel(p, w / 128), 512, p.guest[0])))
    data, index, at = [], [], 32
    for k, (p, pics) in enumerate(items):
        if look:
            pics[0].look(p).save(os.path.join(look, p.hash + '.png'))
        raw = b''.join(x.words() for x in pics)
        w, h = pics[0].a.size
        if k == 1:                                       # the race's chain is the start of this one
            index[0] = index[0][:5] + (at - len(data.pop()),)
            at = 32
        index.append((p.plane, w, h, len(pics), FLAGS, at))
        data.append(raw)
        at += len(raw)
        if k == 1:
            index[0] = index[0][:5] + (index[1][5],)
    index.sort()
    with open(out, 'wb') as f:
        f.write(struct.pack('<4sIIIQII', b'XRTP', 6, len(index), 4, at, 0, 8))
        f.write(b''.join(data))
        for e in index:
            f.write(struct.pack('<QIIIIQ', *e))
    print(out, os.path.getsize(out), 'bytes,', len(index), 'entries')


if __name__ == '__main__':
    main()
