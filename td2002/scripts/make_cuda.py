#!/usr/bin/env python3
"""Draws the two Plymouth Hemi Cudas' textures anew, at 4 times the game's size.

    python make_cuda.py <game files> [preview folder]

writes the previews; make_cars.py puts the pictures into the texture pack. As
with the Supra (make_supra.py) every shape is drawn here and only the layout,
palettes and keys come from the game's files, cars/Cars_A.xdt. Coordinates are
texels of the game's own 512x512 body picture, whose layout the model fixes:
its two sides mirror about y = 175.5.

The trim lines follow the model's edges (the roof's rim, the window openings):
the original's one texel wide steps there are what looked like a saw.
"""
import math, os, random, struct, sys
from pathlib import Path
from PIL import Image, ImageChops, ImageFilter

import car_planes
from make_supra import Ink, Palette, Picture, chain, ellipse, head_lamp, ramp_at, rrect, spline

CARS = {'cuda': 'cuda', 'cuda_h': 'cuda_h'}


def flip(q):
    return [(p[0], 351 - p[1]) + tuple(p[2:]) for p in q]


def both(f, q, *a, **k):
    f(q, *a, **k)
    f(flip(q), *a, **k)


class GamePalette(Palette):
    """A texture of the archive: its key, colours and the palette numbers it uses."""

    def __init__(self, t):
        w, h, pal, px = t
        self.guest, self.plane = (w, h), car_planes.plane_hash(px)
        self.hash = '%016X' % self.plane
        self.argb = list(struct.unpack('<256I', pal))
        self.used = sorted(set(px))
        self.clear = min(self.used, key=lambda i: self.argb[i] >> 24)

    def solid(self):
        self.used = [i for i in self.used if self.argb[i] >> 24 > 250]
        return self


def game_textures(folder):
    data = (Path(folder) / 'cars' / 'Cars_A.xdt').read_bytes()
    o = {}
    for n in range(struct.unpack_from('<I', data, 8)[0]):
        rec = data[64 + 64 * n:128 + 64 * n]
        name = rec[:48].split(b'\0')[0].decode('latin1').lower().split('\\')
        if name[0] in CARS and name[-1].endswith('_t.xdt'):
            o[name[0], name[1]] = car_planes.textures(car_planes.unpack(data, struct.unpack_from('<I', rec, 56)[0]))
    return o


# ---------------------------------------------------------------- lettering

def cuda_word(x, y, k):
    """'cuda in the car's wide square lettering, letters k high; strokes."""
    o = [[(x - 1.0 * k, y - .42 * k), (x - .72 * k, y - .1 * k)]]
    w, r = 1.45 * k, .3 * k
    for i, c in enumerate('cuda'):
        a, b, t, d = x + i * 1.95 * k, x + i * 1.95 * k + w, y, y + k
        if c == 'c':
            o.append([(b, t), (a + r, t), (a + r * .3, t + r * .3), (a, t + r), (a, d - r), (a + r * .3, d - r * .3), (a + r, d), (b, d)])
        elif c == 'u':
            o.append([(a, t), (a, d - r), (a + r * .3, d - r * .3), (a + r, d), (b, d), (b, t)])
        elif c == 'd':
            o.append([(b, t - .62 * k), (b, d), (a + r, d), (a + r * .3, d - r * .3), (a, d - r), (a, t + r), (a + r * .3, t + r * .3), (a + r, t), (b, t)])
        else:
            o.append([(a + .1 * k, t), (b - r, t), (b - r * .3, t + r * .3), (b, t + r), (b, d), (a + r, d), (a, d - .2 * k), (a, t + .72 * k), (a + r, t + .5 * k), (b, t + .5 * k)])
    return o


def digits(s, x, y, w, h, gap):
    o = []
    for c in s:
        X = lambda *q: [(x + u * w, y + v * h) for u, v in q]
        o += {'4': [X((.72, 1), (.72, 0), (0, .62), (0, .72), (1, .72))],
              '0': [X((.22, 0), (.78, 0), (1, .18), (1, .82), (.78, 1), (.22, 1), (0, .82), (0, .18), (.22, 0))],
              '6': [X((1, .06), (.9, 0), (.22, 0), (0, .18), (0, .82), (.22, 1), (.78, 1), (1, .85), (1, .6), (.8, .46), (0, .46))],
              '-': [X((.15, .5), (.85, .5))],
              '1': [X((.2, .2), (.55, 0), (.55, 1))],
              '9': [X((0, .94), (.1, 1), (.78, 1), (1, .82), (1, .18), (.78, 0), (.22, 0), (0, .15), (0, .4), (.2, .54), (1, .54))],
              '7': [X((0, 0), (1, 0), (.35, 1))],
              'M': [X((0, 1), (0, 0), (.5, .6), (1, 0), (1, 1))],
              'A': [X((0, 1), (.5, 0), (1, 1)), X((.2, .68), (.8, .68))],
              'D': [X((0, 0), (.65, 0), (1, .3), (1, .7), (.65, 1), (0, 1), (0, 0))],
              'T': [X((0, 0), (1, 0)), X((.5, 0), (.5, 1))]}[c]
        x += w + gap
    return o


FOUR = [(.72, 0), (.8, 0), (.8, .6), (1, .6), (1, .76), (.8, .76), (.8, 1), (.57, 1), (.57, .76), (0, .76), (0, .64)]
FOUR_IN = [(.57, .3), (.57, .6), (.27, .6)]


def numbers(side):
    """The outlined 440 at the front end of the side stripe, closed lines."""
    def box(q, x0, y0, x1, y1):
        return [(x0 + (x1 - x0) * u, y0 + (y1 - y0) * v) for u, v in q]
    if side:                                      # the picture's lower half reads as drawn
        A, B = (207, 285, 226.6, 329.8), (227.6, 287.4, 240.8, 326)
        O = ellipse(247, 306, 5, 17.8), ellipse(247, 306, 2.5, 12.6)
    else:                                         # the upper one is upside down
        A, B = (252, 63.4, 241.2, 24), (239.8, 65, 225.6, 20.4)
        O = ellipse(217.2, 42.3, 7.2, 24.4), ellipse(217.2, 42.3, 4.1, 17.8)
    return [box(FOUR, *A), box(FOUR_IN, *A), box(FOUR, *B), box(FOUR_IN, *B), O[0], O[1]]


# --------------------------------------------------------------------- body

ARCH_R = [(65.6, -4), (65.9, 5), (67.2, 16), (69.7, 27), (74, 37), (82.4, 44.6), (92.5, 48.6), (107.5, 50.3), (123, 49.4),
          (134, 46.6), (142.4, 42), (149.4, 33.6), (152.8, 24), (154.6, 12), (155, -4)]
ARCH_F = [(367, -4), (367.3, 5), (368.6, 13), (372.6, 27), (378.8, 38.6), (387, 45), (398.5, 48.9), (414, 50.2), (430, 49.2),
          (440.6, 45), (447.4, 38), (451.6, 28), (453.4, 17), (454, 5), (454, -4)]
ROOF = [(76, 175.5), (76, 150), (76.1, 127), (78.2, 115.4), (82.7, 104.4), (91, 99.4), (101.6, 95.6), (115, 92.5), (128.8, 89.5),
        (138, 88), (146.6, 87.3, 1)]
SIDE_TOP = [(146.6, 87.3), (180.5, 110.2), (267, 110.2), (313.4, 78.4)]
SCREEN = [(274.3, 175.5), (274.3, 129), (274.2, 116), (319.2, 86.3)]
REAR = [(91.2, 175.5), (91.3, 131.9), (96, 123.4), (101, 122.8), (123, 122.8), (137, 126.4), (139.6, 131.4), (140.3, 136.5), (140.3, 175.5)]
DOOR_R = [(187.6, 10), (183.4, 19.5), (179.6, 30), (178.2, 41), (178, 53), (179, 64), (180.8, 73), (182.6, 80)]
DOOR_F = [(329.3, 10), (333, 19), (336.6, 30), (338.6, 42), (339, 52), (337.8, 62), (335.6, 70), (333.6, 75, 1), (329, 78.2), (320, 78.6)]
STRIPE = [(8, -4), (8, 57), (4.2, 57), (4.2, 81), (138, 81), (160, 79.6), (181, 76.6), (209, 73), (254, 66.6), (254, 22.8), (193, 9.8), (155, 9.8), (155, -4)]


def offset(q, d):
    """The line q moved d to its left (as the picture is seen)."""
    o = []
    for i, p in enumerate(q):
        a, b = q[max(0, i - 1)], q[min(len(q) - 1, i + 1)]
        n = []
        for u, v in ((a, p), (p, b)):
            l = math.dist(u[:2], v[:2])
            if l > 1e-6:
                n.append(((v[1] - u[1]) / l, -(v[0] - u[0]) / l))
        nx, ny = sum(k[0] for k in n) / len(n), sum(k[1] for k in n) / len(n)
        l = nx * nx + ny * ny
        o.append((p[0] + nx / l * d, p[1] + ny / l * d))
    return o


def body(pal, s, hemi):
    """The 512x512 body picture at s texels per texel. hemi: the second car,
    without the stripe and the shaker, in its own dark paint."""
    if hemi:                                      # a deeper ramp with a sheen above
        paint = Ink([(round((i - 3) * 255 / 14), j) for i, j in ((3, 3), (4, 4), (5, 5), (6, 6), (7, 7), (8, 8), (9, 9), (10, 10), (11, 12), (12, 14), (13, 16), (14, 18), (15, 21), (16, 24), (17, 30))])
        stripe = None
    else:
        paint = Ink([(round((i - 3) * 255 / 14), i) for i in range(3, 17)])
        stripe = Ink([(round((max(i, 4) - 3) * 255 / 14), i + 192) for i in range(4, 17)])
    grey = pal.grey()
    P = lambda i: (i - 3) * 255 / 14              # a step of the paint ramp
    pic = Picture(512, 512, s, 41)
    v, m = pic.canvas(P(16)), pic.canvas()

    # ---- paint
    m.rect(0, 0, 512, 351, 255)
    side = [(0, P(5.6)), (8, P(6)), (13, P(7)), (18, P(8.6)), (24, P(9.8)), (30, P(10)), (51, P(10.2)), (55, P(11.4)), (61, P(15.2)), (66, P(16))]
    v.rows(0, 0, 512, 72, side + [(72, P(16))])
    v.rows(0, 279, 512, 351, [(279, P(16))] + [(351 - y, c) for y, c in reversed(side)])
    both(v.poly, [(454, -2), (512, -2), (512, 22), (456, 22)], P(6.4), .8)
    both(v.line, [(456, 22.4), (502, 22.4)], .8, P(14), .25)
    if hemi:
        both(v.line, [(0, 81.5), (160, 80), (209, 73), (288, 73), (512, 78)], 9, P(17), 4, .8)

    dark = lambda q, w=.8, a=.85: both(m2.line, q, w, 255, 0, a)
    seal = lambda q: q + flip(q[::-1])
    trunk = seal([(0, 98.5), (62, 98.5), (66, 101), (67.5, 104.5), (67.5, 176)])
    hood = [[(329, 104.5), (512, 104.5)], flip([(329, 104.5), (512, 104.5)]), [(502.5, 104.5), (502.5, 246.5)],
            [(67.5, 112.5), (77, 112.5)], flip([(67.5, 112.5), (77, 112.5)])]
    doors = [spline(DOOR_R), spline(DOOR_F)]
    corner = [(512, 23.6), (502.6, 23.6), (502.6, 51)]
    tailc = [(-2, 34.2), (5.6, 34.2), (5.6, 56), (-2, 56)]
    for q in doors:                               # the light catching the far edge of a gap
        both(v.line, [(x - .8, y) for x, y in q], .55, P(14.5), .2, .75)
    for q in [trunk] + hood:
        v.line([(x + .5, y + .8) for x, y in q], 1.5, P(14), .4, .6)
    for a in (ARCH_R, ARCH_F):                    # the rolled lip round the wheels
        q = spline(a)
        both(v.line, offset(q, -2.6), .9, P(7.4), .5, .8)
        both(v.line, offset(q, -1.3), 1, P(13.6), .35, .9)
    both(v.line, [(157, 10.6), (367, 10.6)], 1.2, P(6), .5, .8)
    # creases: along the shoulder and down the hood's middle
    both(v.line, [(8, 60.5), (150, 60), (340, 59), (500, 58)], 1.6, P(15.6), .9, .5)
    if hemi:
        v.line([(345, 175.5), (502, 175.5)], 2.2, P(17), .9, .6)
    else:                                         # the opening round the shaker
        ring = [(371.4, 160), (371.4, 155), (373.6, 149), (377, 145.4), (384, 143, 1), (431, 143, 1), (436, 146, 1), (453.6, 175.5)]
        ring = seal(spline(ring) + [(453.6, 175.5)])
        v.line(ring + ring[:1], 2.4, P(12.6), .9, .8)
        v.line([(x + .7, y) for x, y in ring + ring[:1]], .7, P(14.4), .25)

    if stripe:                                    # the 440's outline, brighter than the wing
        for q in numbers(0) + numbers(1):
            v.line(q + q[:1], 1.7, P(16))

    # rear panel and bumper
    m.rect(0, 353, 184, 437, 255)
    v.rows(0, 353, 184, 437, [(353, P(16)), (355.5, P(15.6)), (357, P(12)), (359, P(9)), (391, P(9)), (393, P(16)), (395.4, P(15.4)), (397, P(9.6)),
                              (399, P(7.6)), (401.4, P(5.4)), (403, P(9.4)), (406, P(7.2)), (411, P(5)), (416, P(3.6)), (437, P(3))])
    for x0, x1 in ((0, 7), (184, 177)):
        k = 1 if x1 > x0 else -1
        for i in range(8):
            v.rect(min(x0 + k * i, x0 + k * i + k), 358, max(x0 + k * i, x0 + k * i + k), 384, P(13.4 - .8 * i))
    for x in (30, 154):
        v.poly([(x - 2.6, 404), (x + 2.6, 404), (x + 12, 434), (x - 12, 434)], P(5), 1.6, .7)
    for q in ([(0, 384.6), (7, 384.6)], [(177, 384.6), (184, 384.6)]):
        v.line([(x, y + 1) for x, y in q], .7, P(16), .2)
    m.rect(228, 383, 280, 399, 0)

    # front panel, bumper, lamp surrounds
    m.rect(316, 353, 512, 428, 255)
    v.rows(316, 353, 512, 428, [(353, P(16)), (356.6, P(16)), (358, P(8)), (362, P(6.4)), (371, P(7.4)), (379, P(8.8)), (382, P(10)), (383.6, P(15)),
                                (386, P(16)), (391, P(15)), (393, P(16)), (396, P(15.4)), (398, P(11)), (401, P(8.4)), (405, P(5.4)), (406.6, P(5)),
                                (408, P(14)), (409.4, P(9)), (414, P(7)), (421, P(4.6)), (428, P(3.6))])
    m.rect(316, 432, 380, 471, 255)
    m.rect(477, 432, 512, 471, 255)
    for x0, x1 in ((316, 380), (477, 512)):
        v.rows(x0, 432, x1, 471, [(432, P(16)), (435.6, P(15)), (437.4, P(6)), (442, P(7)), (460, P(9)), (468, P(10)), (471, P(9))])
    pic.lay(m, v, paint)

    # ---- the stripe behind the doors, on the same light
    if stripe:
        b = pic.canvas()
        for f in (lambda q: q, flip):
            b.poly(f(STRIPE), 255)
        for a in (ARCH_R,):
            both(b.poly, [(60, -4)] + offset(spline(a), -2.6)[4:-4] + [(159, -4)], 0)
        both(b.poly, rrect(14.6, 45.4, 36.4, 52.6, 1.4), 0)
        for k in (0, 1):
            for q in numbers(k):
                b.line(q + q[:1], 1.3, 0)
        b.rect(0, 351, 512, 512, 0)
        b.rect(228, 383, 280, 399, 255)
        v.rows(228, 383, 280, 399, [(383, P(13)), (386, P(10.6)), (396, P(10.6)), (399, P(13))])
        pic.lay(b, v, stripe)

    # ---- gaps, rubber, chrome
    m, v = pic.canvas(), pic.canvas()
    m2 = m
    for q in doors + [corner, tailc]:
        dark(q, .75)
        both(v.line, q, 2, 10)
    for q in [trunk] + hood:
        m.line(q, .75, 255, 0, .85)
        v.line(q, 2, 12)
    for a in (ARCH_R, ARCH_F):
        q = spline(a)
        both(m.poly, q, 255)
        both(v.poly, q, 8)
        both(v.line, offset(q, .7), .7, 30, .3)
    # sill moulding
    sill = rrect(157, 1, 367, 9.4, 4)
    both(m.poly, sill, 255)
    st = [(0, 26), (1.4, 24), (3, 40), (4.6, 76), (6, 128), (7, 176), (7.8, 150), (8.8, 74), (10, 40)]
    v.rows(156, 0, 366.9, 10, st)
    v.rows(156, 341, 366.9, 351, [(351 - y, c) for y, c in reversed(st)])
    # cowl slots
    for i in range(14):
        for y in (127.5 + 3 * i, 185.5 + 3 * i):
            q = rrect(347.8, y - .62, 356.2, y + .62, .6)
            m.poly(q, 255)
            v.poly(q, 14)
    # gills in the front wings
    for i in range(4):
        x = 351 + 6 * i
        q = rrect(x, 60, x + 4, 73, 1.3)
        both(m.poly, q, 255)
        both(v.poly, q, 178)
        both(v.line, [(x + .5, 61.2), (x + .5, 71.8)], .7, 226, .12)
        both(v.line, [(x + 3.6, 61.2), (x + 3.6, 71.8)], .6, 112, .12)
        in_ = rrect(x + .95, 61.1, x + 3.1, 71.9, .9)
        both(v.poly, in_, 12)
        both(v.line, [(x + 2.7, 62.2), (x + 2.7, 70.8)], .55, 52, .2)
    # door handles: a plate with the flap in it
    for f in (lambda q: q, flip):
        q = f(rrect(193, 58, 209, 67, 1.3))
        m.poly(q, 255)
        v.poly(q, 150)
        v.line(f([(194, 58.6), (208, 58.6)]), .7, 210, .15)
        v.line(f([(194, 66.5), (208, 66.5)]), .7, 92, .15)
        v.poly(f(rrect(194.3, 59.4, 207.7, 65.7, .9)), 12, .1)
        v.poly(f(rrect(195, 61.2, 207, 65.2, .8)), 122, .12)
        v.line(f([(195.8, 61.8), (206.4, 61.8)]), .6, 206, .15)
        v.line(f([(195.8, 64.8), (206.4, 64.8)]), .5, 70, .15)
        v.poly(f(ellipse(203.4, 63.4, .95, .95)), 70, .08)
        v.poly(f(ellipse(203.4, 63.4, .55, .55)), 20)
        # side marker frames
        v.poly(f(rrect(15.8, 46.8, 35.2, 51.2, 1)), 150)
    # hood pins
    for cy in (117, 234):
        m.poly(ellipse(491, cy, 5.6, 5.6), 255)
        v.disc(491, cy, 5.6, [(0, 178), (3, 150), (4.6, 128), (5.6, 86)])
        v.line(ellipse(491, cy, 5.1, 5.1), .5, 196, .1)
        v.line(ellipse(491, cy, 3.7, 3.7), .4, 60, .1)
        for a in range(8):
            c, d = math.cos(math.radians(a * 45)), math.sin(math.radians(a * 45))
            v.poly(ellipse(491 + 4.4 * c, cy + 4.4 * d, .38, .38), 40)
        v.line([(488.6, cy), (493.4, cy)], .9, 24, .1)
        v.line([(488.6, cy - .7), (493.4, cy - .7)], .4, 222, .1)
    if not hemi:
        shaker(m, v, seal)
    # ---- the vinyl roof and the frames of the windows
    roof = spline(ROOF[:-1] + [ROOF[-1]]) + SIDE_TOP[1:] + [(319.2, 86.3), (274.3, 116), (274.3, 175.5)]
    whole = seal(roof)
    top = pic.canvas()
    top.poly(whole, 255)
    m.im.paste(255, (0, 0), top.im)
    v.im.paste(26, (0, 0), top.im)
    inner = seal([(150, 176), (150, 128), (152, 119.6), (158, 114.6), (166, 113), (262, 113), (268, 117), (270, 122), (270, 176)])
    v.poly(inner, 40, 1.6)
    grain(v, top)
    for q in ([(150, 131), (270, 131)],):         # the vinyl's two seams
        both(v.line, q, 1.1, 18, .25)
        both(v.line, [(x, y - .9) for x, y in q], .5, 56, .2)
    # glass, as far as it is painted: what shows are its edges
    front = seal([(274.3, 176), (274.3, 116), (319.2, 86.3), (324, 91), (329, 102), (331.6, 116), (333.3, 146), (334, 176)])
    rear = seal(REAR)
    sidew = [(146.6, 87.3)] + SIDE_TOP[1:] + [(288, 77.8), (214, 77.3), (190, 80), (160, 84)]
    glass_m, glass_v = pic.canvas(), pic.canvas(90)
    for q in (front, rear, sidew, flip(sidew)):
        glass_m.poly(q, 255)
        glass_v.poly(q, 130)
    both(glass_v.poly, [(276, 122), (329, 104), (333, 118), (276, 134)], 235, 4, .8)
    both(glass_v.poly, [(150, 90), (312, 90), (300, 97), (164, 97)], 240, 3.5, .9)

    def trim(q, side, w=2.):
        """Bright moulding on the car's side of a model edge."""
        c = offset(q, side * w / 2)
        m.line(c, w + .3, 255)
        v.line(offset(q, side * (w / 2 + .1)), w + .8, 34)
        v.line(c, w * .82, 128, .1)
        v.line(offset(q, side * w * .62), w * .34, 214, .16)
        v.line(offset(q, side * w * .2), w * .2, 78, .12)
    rim = spline(ROOF)
    # These two run from the middle outwards: joined there, open at their ends.
    trim(offset(rim[::-1] + flip(rim), .9), -1, 1.9)
    trim(SCREEN[::-1] + flip(SCREEN), -1, 2)
    trim(seal(REAR), 1, 2.1)
    trim(SIDE_TOP, -1, 2)
    trim(flip(SIDE_TOP), 1, 2)
    # the post between the side windows
    for f in (lambda q: q, flip):
        q = f([(186.2, 78.5), (190.8, 78.5), (190.8, 108), (186.2, 108)])
        m.poly(q, 255)
        v.poly(q, 118)
        v.line(f([(187.6, 78.5), (187.6, 108)]), .9, 196, .2)
        v.line(f([(190.2, 78.5), (190.2, 108)]), .9, 60, .2)
        glass_m.poly(q, 0)
    # belt moulding under the side windows
    belt = [(147, 86.6), (160, 83.3), (190, 79.3), (214, 76.6), (288, 77.1), (313, 77.8)]
    both(m.line, belt, 1.1, 255)
    both(v.line, belt, 2, 120)
    both(v.line, [(x, y - .25) for x, y in belt], .4, 206, .1)
    m.rect(0, 351, 512, 512, 0)

    lower(m, v, pal, hemi)
    pic.lay(m, v, grey)
    glass_m.rect(0, 351, 512, 512, 0)
    pic.lay(glass_m, glass_v, pal.ink([(0, 0x0F1212), (110, 0x161919), (180, 0x1F2424), (255, 0x252B2B)]))
    colours(pic, pal, hemi)
    return pic


def grain(v, mask):
    """The leather print of the vinyl: fine, and fading at small sizes by itself."""
    w, h = 512, 512
    r = random.Random(71)
    n = Image.frombytes('L', (w * 2, h * 2), bytes(r.randrange(256) for _ in range(w * h * 4)))
    n = n.filter(ImageFilter.GaussianBlur(.7)).resize(v.im.size, Image.BICUBIC if v.im.width >= 1024 else Image.BOX)
    add = Image.blend(v.im, ImageChops.overlay(v.im, n), .4)
    v.im.paste(add, (0, 0), mask.im)


def shaker(m, v, seal):
    """The scoop through the hood: a faceted black lid."""
    out = seal([(379, 175.5), (379, 153.4), (382.4, 149.8), (430.4, 149.8), (446.4, 175.5)])
    m.poly(out, 255)
    v.poly(out, 17)
    top = seal([(393.5, 175.5), (393.5, 158.4), (418.4, 158.4), (433, 175.5)])
    v.poly(seal([(384, 175.5), (384, 154), (393.5, 158.4), (393.5, 175.5)]), 34, .5)
    v.poly([(384, 154), (430, 151), (418.4, 158.4), (393.5, 158.4)], 26, .5)
    v.poly(flip([(384, 154), (430, 151), (418.4, 158.4), (393.5, 158.4)]), 26, .5)
    for f in (lambda q: q, flip):
        v.poly(f([(419, 158), (430.4, 151), (445, 174.6), (433.4, 174.6)]), 11, .3)
    v.poly(top, 22, .3)
    v.line(top + top[:1], .9, 58, .35)
    for f in (lambda q: q, flip):
        v.line(f([(418.4, 158.4), (430.4, 150)]), .8, 46, .3)
        v.line(f([(393.5, 158.4), (383, 151)]), .8, 40, .3)
    v.line([(433, 175.5), (446, 175.5)], .8, 50, .3)
    v.line(out + out[:1], .7, 40, .2)


def chrome_frame(m, v, q, w):
    q = q + q[:1]
    m.line(q, w + .8, 255)
    v.line(q, w + 1.4, 10)
    v.line(q, w * .92, 118, .1)
    v.line([(x, y - w * .16) for x, y in q], w * .4, 222, .16)
    v.line([(x, y + w * .34) for x, y in q], w * .18, 62, .1)


def lower(m, v, pal, hemi):
    """The rear and front panels, lamps' seats, badges and dashboard: greys."""
    # rear panel
    q = rrect(7.4, 357.4, 175.6, 392, 2.2)
    m.poly(q, 255)
    v.poly(q, 10)
    v.rows(11, 362, 172, 388, [(362, 12), (366, 26), (376, 30), (386, 38), (388, 30)])
    for x0, x1 in ((39, 74), (76, 108), (110, 145)):
        mid = x0 == 76
        r = rrect(x0, 364 if not mid else 363.4, x1, 387.4, 1)
        v.poly(r, 24 if mid else 30, .2)
        for i in range(12):                       # fine ribs of the grille
            v.line([(x0 + 1, 366 + i * 1.8), (x1 - 1, 366 + i * 1.8)], .5, 44, .1, .8)
            v.line([(x0 + 1, 366.8 + i * 1.8), (x1 - 1, 366.8 + i * 1.8)], .4, 12, .1, .8)
    for x in (74.6, 109.2):
        v.line([(x, 363), (x, 388)], .9, 72, .15)
    v.line([(75, 363.4), (109, 363.4)], .8, 66, .15)
    v.line([(75, 386.8), (109, 386.8)], .8, 66, .15)
    v.line([(38, 364), (38, 388)], .8, 8)
    v.line([(145.6, 364), (145.6, 388)], .8, 8)
    chrome_frame(m, v, rrect(9.2, 359.4, 173.8, 390.2, 1.4), 1.9)
    for a, b in ((0, 7.4), (176.6, 184)):
        m.line([(a, 384.4), (b, 384.4)], .8, 255)
        v.line([(a, 384.4), (b, 384.4)], 2, 8)
    m.line([(0, 402.4), (184, 402.4)], .9, 255)
    v.line([(0, 402.4), (184, 402.4)], 2, 8)
    for x0 in (50.4, 116.4):                      # where the tail pipes come out
        r = rrect(x0, 417.6, x0 + 17.4, 430.4, 2)
        m.poly(r, 255)
        v.poly(r, 8)
        v.line(r + r[:1], .6, 44, .15)
    for x0 in (27, 151):                          # bumper guards
        m.rect(x0, 397, x0 + 6, 424, 255)
        v.rows(x0, 397, x0 + 6, 424, [(0, 0)])
        v.rows(x0, 397, x0 + 6, 424, [(x0, 92), (x0 + 1, 176), (x0 + 2.2, 232), (x0 + 3.4, 180), (x0 + 5, 104), (x0 + 6, 60)], True)
        v.poly([(x0 + 2, 412), (x0 + 6, 408), (x0 + 6, 424), (x0, 424), (x0, 416)], 58, 2, .55)
        v.line([(x0 + .6, 397.8), (x0 + 5.4, 397.8)], 1, 236, .2)
    # tail lamp seat
    m.rect(186, 353, 223, 423, 255)
    v.rect(186, 353, 223, 423, 24)
    for y0, y1 in ((356.6, 371.6), (376.4, 418.6)):
        chrome_frame(m, v, rrect(191.2, y0 + .6, 218, y1 - .6, 2.6), 1.6)
    v.poly(rrect(192.4, 358.8, 216.8, 369.4, 1.6), 72)
    for i in range(12):
        v.line([(193.6 + 2 * i, 359.4), (193.6 + 2 * i, 368.8)], .5, 34, .1)
        v.line([(194.5 + 2 * i, 359.4), (194.5 + 2 * i, 368.8)], .4, 134, .12)
    # tail pipe end
    m.rect(225, 353, 239, 377, 255)
    v.rows(225, 353, 239, 377, [(353, 84), (357, 140), (360, 224), (364, 236), (367, 168), (367.8, 120), (368, 8), (377, 8)])
    # plates of the tail and the scoop
    m.rect(186, 424, 239, 440, 255)
    v.rect(186, 424, 239, 440, 28)
    v.rect(232.6, 424, 235.2, 440, 8)
    for q in cuda_word(191.6, 430.6, 3):
        v.line([(x + .35, y + .4) for x, y in q], 1.05, 8, .1)
        v.line(q, .95, 176)
        v.line([(x, y - .16) for x, y in q], .3, 226, .06)
    v.poly(ellipse(224, 432, 3.3, 3.3), 8, .1)
    v.disc(224, 432, 2.9, [(0, 190), (1.6, 150), (2.3, 110), (2.9, 170)])
    v.line(ellipse(224, 432, 2.6, 2.6), .35, 226, .06)
    v.poly(ellipse(224, 432, 1.2, 1.2), 70, .06)
    m.rect(184, 440, 252, 466, 255)
    v.rect(184, 440, 252, 466, 15)
    for q in cuda_word(190.6, 448.8, 3):
        v.line(q, 1., 168)
        v.line([(x, y - .16) for x, y in q], .3, 222, .06)
    # the mirrors' glass, under it all
    m.rect(176, 451, 223, 511, 255)
    v.rows(176, 466, 223, 511, [(466, 66), (478, 50), (492, 30), (504, 16), (511, 10)])
    v.rect(176, 451, 184, 466, 62)
    # front panel
    chrome_frame(m, v, spline([(323, 359.4, 1), (505, 359.4, 1), (508.6, 362.4), (509.8, 366, 1), (509.8, 380, 1), (507.8, 386), (505, 390, 1), (323, 390, 1), (320.2, 386), (318.2, 380, 1), (318.2, 366, 1), (319.4, 362.4)], True), 1.8)
    for x0 in (363, 380, 397, 417, 434, 451):     # the grille's six gills
        r = rrect(x0 - .4, 361.4, x0 + 14.4, 381.4, 2.2)
        m.poly(r, 255)
        v.poly(r, 132)
        v.line([(x0 + .4, 363), (x0 + .4, 380)], .6, 206, .12)
        v.line([(x0 + 1, 362), (x0 + 13, 362)], .6, 160, .12)
        v.line([(x0 + 1, 380.8), (x0 + 13, 380.8)], .8, 226, .14)
        v.line([(x0 + 13.8, 363), (x0 + 13.8, 380)], .5, 78, .1)
        v.poly(rrect(x0 + 1.3, 363, x0 + 12.7, 379.8, 1.4), 7)
        for i in range(8):
            v.line([(x0 + 2, 364.6 + 2 * i), (x0 + 12, 364.6 + 2 * i)], .4, 32, .12, .8)
    m.rect(316, 406.7, 512, 407.5, 255)
    v.rect(316, 406, 512, 408, 8)
    hole = spline([(365, 407, 1), (366, 410.6), (369.6, 415), (375, 418), (381, 419, 1), (396, 419, 1), (396, 407, 1)], True)
    for q in (hole, [(828 - p[0], p[1]) for p in hole], [(401, 407), (427, 407), (427, 419), (401, 419)]):
        m.poly(q, 255)
        v.poly(q, 8)
    for i in range(5):
        for a, b in ((371, 396), (401, 427), (432, 457)):
            v.line([(a, 409 + 2.1 * i), (b, 409 + 2.1 * i)], .4, 28, .12, .8)
    for cx in (340, 489):                         # driving lamps
        m.poly(ellipse(cx, 416.8, 5.8, 4.7), 255)
        v.poly(ellipse(cx, 416.8, 5.8, 4.7), 116)
        v.line(ellipse(cx, 416.8, 5.3, 4.2), .7, 222, .12)
        for i in range(9):
            x = cx - 4 + i
            h = 3.5 * math.sqrt(max(0, 1 - ((x - cx) / 4.7) ** 2))
            v.line([(x, 416.8 - h), (x, 416.8 + h)], .55, 236 if i % 2 else 128, .15)
        v.poly(ellipse(cx, 415.6, 2.4, 1.2), 250, .6, .8)
    # headlamps in their seats
    m.line([(342.5, 432), (342.5, 436.4)], .7, 255, 0, .8)
    m.line([(485.5, 432), (485.5, 436.4)], .7, 255, 0, .8)
    v.line([(342.5, 431), (342.5, 436.4)], 2, 10)
    v.line([(485.5, 431), (485.5, 436.4)], 2, 10)
    for q in ([(381, 437.4), (323.4, 437.4), (320, 440), (318.4, 445), (318.4, 460), (320.4, 466), (323.6, 469.2), (381, 469.2)],
              [(476, 437.4), (504.6, 437.4), (508, 440), (509.6, 445), (509.6, 460), (507.6, 466), (504.4, 469.2), (476, 469.2)]):
        m.line(q, 2.2, 255)
        v.line(q, 3, 10)
        v.line(q, 1.6, 120, .1)
        v.line([(x, y - .3) for x, y in q], .6, 214, .16)
    for cx, cy, r in ((334, 454, 13.6), (363, 454, 13.1), (492.5, 454, 14.2)):
        m.poly(ellipse(cx, cy, r + .9, r + .9), 255)
        lamp(v, cx, cy, r)
    m.rect(380, 429, 477, 512, 0)
    dash(m, v)


def lamp(v, cx, cy, r):
    """A sealed beam lamp: chrome ring, ribbed lens over a bright bowl."""
    v.poly(ellipse(cx, cy, r + .9, r + .9), 14)
    v.disc(cx, cy, r, [(0, 168), (r * .8, 150), (r * .87, 90), (r * .9, 220), (r, 120)])
    v.line(ellipse(cx, cy, r * .95, r * .95, 180, 330), r * .05, 246, .15)
    k = r * .84
    v.disc(cx, cy, k, [(0, 236), (k * .3, 206), (k * .7, 176), (k, 116)])
    v.poly(ellipse(cx, cy + k * .5, k * .72, k * .34), 246, k * .16, .75)
    v.poly(ellipse(cx, cy - k * .55, k * .7, k * .26), 84, k * .16, .55)
    n = 13
    for i in range(1, n):                         # flutes of the glass
        x = cx - k + 2 * k * i / n
        h = math.sqrt(max(0, k * k - (x - cx) ** 2)) - r * .04
        v.line([(x, cy - h), (x, cy + h)], r * .028, 70, r * .008, .55)
        v.line([(x + r * .035, cy - h), (x + r * .035, cy + h)], r * .022, 250, r * .008, .45)
    for y in (-.42, 0, .42):
        h = math.sqrt(1 - y * y) * k - r * .04
        v.line([(cx - h, cy + y * k), (cx + h, cy + y * k)], r * .03, 88, r * .01, .5)
    v.poly(ellipse(cx, cy, r * .17, r * .17), 60, r * .03)
    v.poly(ellipse(cx, cy, r * .12, r * .12), 224, r * .03)
    v.line(ellipse(cx, cy, k, k), r * .04, 34, r * .01)


def dash(m, v):
    m.rect(0, 451, 172, 511, 255)
    v.rows(0, 451, 172, 511, [(451, 62), (455, 46), (460, 28), (468, 18), (474, 8), (511, 8)])
    v.rect(10, 459, 76, 474, 9)
    for cx in (22.5, 36.5, 50.5, 64.5):
        v.poly(ellipse(cx, 468.6, 5.7, 5.7), 118)
        v.line(ellipse(cx, 468.6, 5.4, 5.4), .4, 190, .08)
        v.poly(ellipse(cx, 468.6, 4.8, 4.8), 12)
        for a in range(140, 401, 26):
            c, d = math.cos(math.radians(a)), math.sin(math.radians(a))
            v.line([(cx + 3.6 * c, 468.6 + 3.6 * d), (cx + 4.4 * c, 468.6 + 4.4 * d)], .35, 200)
        v.poly(ellipse(cx, 468.6, .8, .8), 120)
    q = rrect(79.4, 459.6, 108.4, 473.6, 1)
    v.poly(q, 18)
    v.line(q + q[:1], .7, 66, .1)
    v.poly(rrect(83, 463, 105, 470, .8), 8)
    v.rect(88, 465.4, 100, 466.6, 74)
    for x in (86, 102):
        v.poly(ellipse(x, 466, 1.1, 1.1), 90)


def colours(pic, pal, hemi):
    red = pal.ink([(0, 0x300000), (90, 0x480000), (170, 0x700000), (255, 0xB00000)])
    amber = pal.ink([(0, 0x662A05), (120, 0x6E2D05), (190, 0x7E3306), (255, 0x863606)])
    m, v = pic.canvas(), pic.canvas(120)
    q = rrect(17, 48, 34, 50.2, .5)               # markers in the rear wings
    both(m.poly, q, 255)
    both(v.line, [(18, 48.6), (33, 48.6)], .5, 230, .15)
    for i in range(17):
        both(v.line, [(17.5 + i, 48.2), (17.5 + i, 50)], .35, 20, .08, .7)
    lens(m, v, 192.4, 378, 216.8, 417, True)      # tail lamp
    for q in digits('440-6', 216.6, 448.2, 3.3, 4.2, 1.5):
        m.line(q, .95, 255)
        v.line(q, 1.4, 235)
    for cx in (22.5, 36.5, 50.5, 64.5):
        m.line([(cx, 468.6), (cx - 2.4, 471.2)], .5, 255)
        v.line([(cx, 468.6), (cx - 2.4, 471.2)], 1, 240)
    pic.lay(m, v, red)
    m, v = pic.canvas(), pic.canvas(150)
    q = rrect(472, 41, 489, 43.2, .5)
    both(m.poly, q, 255)
    both(v.line, [(473, 41.6), (488, 41.6)], .5, 250, .15)
    for i in range(17):
        both(v.line, [(472.5 + i, 41.2), (472.5 + i, 43)], .3, 10, .08, .7)
    m.rect(243, 353, 283, 377, 255)
    v.rect(243, 353, 283, 377, 120)
    v.line(rrect(243.8, 353.8, 282.2, 376.2, 1.2) + [(282.2, 375)], .7, 240, .1)
    pic.lay(m, v, amber)
    m, v = pic.canvas(), pic.canvas(8)
    for q in digits('MADMATT', 246.4, 360, 3.5, 6.4, 1.35) + digits('1971', 256, 370, 2.4, 3.6, 1.3):
        m.line(q, .8, 255)
    pic.lay(m, v, pal.grey())


def lens(m, v, x0, y0, x1, y1, down):
    q = rrect(x0, y0, x1, y1, 1.6)
    m.poly(q, 255)
    v.poly(q, 130)
    a, b = (x0, x1) if down else (y0, y1)
    n = 8
    for i in range(1, n):
        t = a + (b - a) * i / n
        L = (lambda d: [(t + d, y0 + .6), (t + d, y1 - .6)]) if down else (lambda d: [(x0 + .6, t + d), (x1 - .6, t + d)])
        v.line(L(0), .7, 40, .2, .9)
        v.line(L(.9), .5, 230, .2, .7)
    v.line(q + q[:1], .9, 24, .25)


# --------------------------------------------------------- lamps and wheels

def lamps(pal, s, lit):
    """The lamps' own picture: two headlamps, reversing lamp, tail lamp."""
    pic = Picture(128, 128, s, pal.near(64, 64, 64))
    grey = pal.grey()
    m, v = pic.canvas(), pic.canvas()
    L = ((17.5, 16.6, 13.3), (46.5, 16.6, 12.3))
    for cx, cy, r in L:
        m.poly(ellipse(cx, cy, r + .7, r + .7), 255)
        lamp(v, cx, cy, r)
    m.rect(4.6, 38.6, 16.4, 64.4, 255)
    v.rect(4.6, 38.6, 16.4, 64.4, 30)
    v.poly(rrect(5.4, 39.4, 15.6, 63.6, .8), 84)
    for i in range(9):
        y = 41 + i * 2.6
        v.line([(6, y), (15, y)], .7, 40, .2)
        v.line([(6, y + .9), (15, y + .9)], .5, 150, .2)
    pic.lay(m, v, grey)
    if lit:
        m, v = pic.canvas(), pic.canvas()
        for cx, cy, r in L:
            m.poly(ellipse(cx, cy, r * .88, r * .88), 255)
            lamp(v, cx, cy, r)
            v.poly(ellipse(cx, cy, r * .7, r * .7), 250, r * .25, .6)
        pic.lay(m, v, pal.ink([(20, 0x8A7A10), (90, 0xC0B018), (150, 0xF0E840), (200, 0xFFFF60), (232, 0xFFFFB0), (252, 0xFFFFFF)]))
    m, v = pic.canvas(), pic.canvas()
    m.poly([(23.6, 38.6), (60.4, 38.6), (63.4, 41.4), (63.4, 64.4), (23.6, 64.4)], 255)
    lens(pic.canvas(), v, 24, 39, 63, 64, False)
    if lit:
        v.poly(rrect(29, 43, 58, 60, 5), 235, 4, .8)
        for i in range(1, 8):
            v.line([(25, 39 + 25 * i / 8), (62, 39 + 25 * i / 8)], .6, 90, .2, .6)
        ink = pal.ink([(0, 0x480000), (60, 0xA01000), (130, 0xE03000), (190, 0xF84000), (255, 0xFF7020)])
    else:
        ink = pal.ink([(0, 0x200000), (70, 0x480000), (150, 0x780000), (255, 0xA80000)])
    pic.lay(m, v, ink)
    return pic


def wheel(pal, s, still):
    """The Rallye wheel. still: with its four slots, clear in the palette;
    otherwise the picture of the wheel at speed, without them."""
    pic = Picture(128, 128, s, pal.near(0, 0, 0))
    m, v = pic.canvas(), pic.canvas()
    c0 = 63.8
    m.rect(0, 0, 128, 128, 255)
    wall = [(46.6, 6), (48, 14), (49.4, 40), (51.5, 46), (54, 40), (57, 46), (60, 38), (61, 66), (61.7, 104), (62.2, 40), (62.8, 0)]
    for i in range(130):
        r = 62.8 - i * (62.8 - 46) / 130
        v.poly(ellipse(c0, c0, r, r, n=180), ramp_at(wall, r))
    for r, g in ((52.6, 62), (55.6, 24), (58.4, 60)):
        v.line(ellipse(c0, c0, r, r, n=180), .4, g, .12)
    rim = [(0, 96), (30, 128), (33, 120), (37, 96), (41, 74), (42, 30), (42.6, 90), (43.6, 176), (44.8, 214), (45.8, 150), (46.6, 70), (47.2, 20)]
    for i in range(150):
        r = 47.2 * (1 - i / 150)
        v.poly(ellipse(c0, c0, r, r, n=160), ramp_at(rim, r))
    v.line(ellipse(c0, c0, 44.6, 44.6, 200, 320), .7, 236, .2)
    slots = pic.canvas()
    for i in range(4 if still else 0):
        a0 = -88 + 90 * i
        arc = ellipse(c0, c0, 40.2 + .6, 40.2 + .6, a0, a0 + 42, 30)
        v.line(arc, 5.4, 150, .5, .8)
        v.line(arc, 4.6, 30, .15)
        v.line(ellipse(c0, c0, 37.9, 37.9, a0 + 2, a0 + 40, 30), .5, 176, .15, .8)
        slots.line(arc, 3.5, 255)
    # finned ring and cap
    v.poly(ellipse(c0, c0, 31, 31, n=140), 40, .3)
    v.line(ellipse(c0, c0, 30.4, 30.4, n=140), .6, 150, .12)
    for i in range(72):
        a = math.radians(i * 5)
        if i % 9 == 0:
            v.poly(ellipse(c0 + 27.4 * math.cos(a), c0 + 27.4 * math.sin(a), 1.4, 1.4), 128, .15)
            continue
        c, d = math.cos(a), math.sin(a)
        v.line([(c0 + 25.2 * c, c0 + 25.2 * d), (c0 + 29.2 * c, c0 + 29.2 * d)], .85, 156, .1)
    v.line(ellipse(c0, c0, 24, 24, n=120), .8, 18, .15)
    if still:
        cap = [(0, 186), (12, 168), (19, 146), (22, 120), (23.4, 84)]
    else:
        cap = [(0, 20), (6, 30), (13, 96), (17.4, 158), (19, 130), (23.4, 84)]
    for i in range(100):
        r = 23.4 * (1 - i / 100)
        v.poly(ellipse(c0, c0 - (i * .03 if still else 0), r, r), ramp_at(cap, r))
    v.line(ellipse(c0, c0, 22.6, 22.6, 190, 350), .6, 206, .2)
    if still:
        v.poly(ellipse(c0, c0 - 9, 12, 5), 226, 3, .55)
        v.line(ellipse(c0, c0, 9.6, 9.6), .6, 92, .15)
        v.line(ellipse(c0, c0 + .5, 9.6, 9.6, 10, 170), .4, 220, .12)
    pic.lay(m, v, pal.grey() if not still else pal.solid().grey())
    if still:                                     # the slots are holes
        z = slots.im.point(lambda a: 255 * (a > 127))
        for im, n in ((pic.a, pal.clear), (pic.b, pal.clear), (pic.t, 0)):
            im.paste(n, (0, 0), z)
    return pic


def entries(folder):
    """(palette, levels) for every picture of the two cars, one per key."""
    T, o, seen = game_textures(folder), [], set()
    for car in CARS:
        full, half = T[car, 'textures'], T[car, 'lores_pap']
        # The body's two sizes are one drawing, in the numbers both use.
        p, q = GamePalette(full[0]), GamePalette(half[0])
        p.used = q.used = sorted(set(p.used) & set(q.used))
        pics = chain(lambda w: body(p, w / 512, car == 'cuda_h'), 2048, 256)
        o += [(p, pics[:3]), (q, pics)]
        for i, draw in ((6, lambda p, s: lamps(p, s, 1)), (7, lambda p, s: lamps(p, s, 0)),
                        (2, lambda p, s: wheel(p, s, 0)), (5, lambda p, s: wheel(p, s, 1))):
            for t in (full[i], half[i]):
                p = GamePalette(t)
                if p.plane not in seen:
                    seen.add(p.plane)
                    o.append((p, chain(lambda w: draw(p, w / 128), 512, t[0])))
    return o


if __name__ == '__main__':
    T = game_textures(sys.argv[1])
    look = sys.argv[2] if len(sys.argv) > 2 else '.'
    for car in CARS:
        p = GamePalette(T[car, 'textures'][0])
        pic = body(p, 4, car == 'cuda_h')
        pic.look(p).save(os.path.join(look, car + '_body.png'))
    for i, f in ((2, lambda p: wheel(p, 4, 0)), (5, lambda p: wheel(p, 4, 1)), (6, lambda p: lamps(p, 4, 1)), (7, lambda p: lamps(p, 4, 0))):
        p = GamePalette(T['cuda', 'textures'][i])
        f(p).look(p).save(os.path.join(look, 'cuda_%d.png' % i))
