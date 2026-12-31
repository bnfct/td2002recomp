"""Draws the race HUD: writes ../tdgame/src/td_hud_data.h, the outlines
td_hud.c fills at the window's size.

usage: python scripts/make_hud.py <game files> [preview folder]

Lettering: the pixels of the game's digits give their straight edges and each
stair between two of them becomes the arc it stands for. The dials, the map's
frame and the start lights are this script's own drawings, at the places and in
the colours measured on the game's. The map: a city's 64 texel tiles are put
together, its roads' edges are traced as one drawing with the least bending
line that stays within half a texel of them, and every race adds its route.
With a preview folder it also draws the result there (needs the toolchain).
"""
import math
import multiprocessing
import struct
import subprocess
import sys
from pathlib import Path

from PIL import Image

from car_planes import morton, plane_hash, unpack

HERE = Path(__file__).resolve().parent.parent
OUT = HERE.parent / "tdgame" / "src" / "td_hud_data.h"
UNIT = 30          # a city's 1024 texels and its margin fit 16 bits
YELLOW, OLIVE = 0xFEE0C61E, 0xFE453D09


# ---- outlines -------------------------------------------------------------

def loops(m, w, h):
    """The edges round a mask's cells, inside on the right; corners don't join."""
    def at(x, y):
        return 0 <= x < w and 0 <= y < h and m[y * w + x]
    leave = {}
    for y in range(h + 1):
        for x in range(w + 1):
            a, b, c, d = at(x - 1, y - 1), at(x, y - 1), at(x - 1, y), at(x, y)
            o = [e for e, t in (((1, 0), d and not b), ((0, 1), c and not d), ((-1, 0), a and not c), ((0, -1), b and not a)) if t]
            if o:
                leave[x, y] = o
    out = []
    while leave:
        p, q, d = next(iter(leave)), [], None
        while p in leave:
            o = leave[p]
            e = o[0]
            if len(o) == 1:
                del leave[p]
            else:
                if d and (-d[1], d[0]) in o:
                    e = (-d[1], d[0])
                o.remove(e)
            q.append((*p, *e))
            p, d = (p[0] + e[0], p[1] + e[1]), e
        out.append(q)
    return out


def smooth(q, reach, rounds):
    """The middles of the edges, moved to the least bending within reach. A
    slope's stairs have a run of one cell at each step; where two longer runs
    meet the drawing has a square corner, which stays."""
    n, side = len(q), .6
    turns = [i for i in range(n) if q[i][2:] != q[i - 1][2:]]
    held, square = set(), []
    for k, i in enumerate(turns):
        before, after = (i - turns[k - 1]) % n or n, (turns[(k + 1) % len(turns)] - i) % n or n
        if min(before, after) >= 4:
            square.append(i)
            held |= {(i + d) % n for d in range(-min(before, 6), min(after, 6))}
    xs, ys = [x + dx / 2 for x, y, dx, dy in q], [y + dy / 2 for x, y, dx, dy in q]
    if n < 8:
        return list(zip(xs, ys))
    lim = []
    for p, k in ((xs, 2), (ys, 3)):
        r = [0 if i in held else side if e[k] else reach for i, e in enumerate(q)]
        lim.append(([v - u for v, u in zip(p, r)], [v + u for v, u in zip(p, r)]))
    for p, (lo, hi) in zip((xs, ys), lim):
        for _ in range(12):
            for i in range(n):
                p[i] = min(max((p[i - 1] + p[i + 1 - n]) / 2, lo[i]), hi[i])
        for _ in range(rounds):
            for i in range(n):
                v = p[i] + 1.5 * ((4 * (p[i - 1] + p[i + 1 - n]) - p[i - 2] - p[i + 2 - n]) / 6 - p[i])
                p[i] = lo[i] if v < lo[i] else hi[i] if v > hi[i] else v
    out, square = [], set(square)
    for i in range(n):
        if i in square:
            out.append(q[i][:2])
        out.append((xs[i], ys[i]))
    return out


def simplify(p, tol):
    n = len(p)
    if n < 5:
        return p
    k = max(range(n), key=lambda i: math.dist(p[i], p[0]))
    keep, todo = {0, k}, [(0, k), (k, n)]
    while todo:
        a, b = todo.pop()
        (ax, ay), (bx, by) = p[a], p[b % n]
        dx, dy = bx - ax, by - ay
        size, worst, at = math.hypot(dx, dy) or 1e-9, tol, -1
        for i in range(a + 1, b):
            x, y = p[i][0] - ax, p[i][1] - ay
            t = (x * dx + y * dy) / size
            d = abs(x * dy - y * dx) / size if 0 <= t <= size else min(math.hypot(x, y), math.hypot(x - dx, y - dy))
            if d > worst:
                worst, at = d, i
        if at >= 0:
            keep.add(at)
            todo += [(a, at), (at, b)]
    return [p[i] for i in sorted(keep)]


def area(p):
    return sum(p[i - 1][0] * p[i][1] - p[i][0] * p[i - 1][1] for i in range(len(p))) / 2


def arc(a, b, along_x):
    """A quarter ellipse from a to b that leaves a along x or y."""
    n = max(5, int(4 + 2 * max(abs(b[0] - a[0]), abs(b[1] - a[1]))))
    r = []
    for t in range(1, n + 1):
        s, c = math.sin(t / n * math.pi / 2), 1 - math.cos(t / n * math.pi / 2)
        u, v = (s, c) if along_x else (c, s)
        r.append((a[0] + (b[0] - a[0]) * u, a[1] + (b[1] - a[1]) * v))
    return r


def clean(p):
    p = [v for i, v in enumerate(p) if math.dist(v, p[i - 1]) > 1e-6]
    r = []
    for i, b in enumerate(p):
        a, c = p[i - 1], p[(i + 1) % len(p)]
        cross = (b[0] - a[0]) * (c[1] - b[1]) - (b[1] - a[1]) * (c[0] - b[0])
        if abs(cross) > 1e-6 or (b[0] - a[0]) * (c[0] - b[0]) + (b[1] - a[1]) * (c[1] - b[1]) < 0:
            r.append(b)
    return r


def letters(m, w, h, run=3):
    """The outlines of pixel lettering; run: the shortest edge that is straight."""
    out = []
    for q in loops(m, w, h):
        v = [e[:2] for i, e in enumerate(q) if e[2:] != q[i - 1][2:]]
        n = len(v)
        ends = [(v[i], v[(i + 1) % n]) for i in range(n)]
        size = [abs(a[0] - b[0]) + abs(a[1] - b[1]) for a, b in ends]
        way = [((b[0] > a[0]) - (b[0] < a[0]), (b[1] > a[1]) - (b[1] < a[1])) for a, b in ends]
        s = [i for i in range(n) if size[i] >= run]
        if len(s) < 2:
            # a dot
            x, y = [p[0] for p in v], [p[1] for p in v]
            out.append(rrect(min(x), min(y), max(x), max(y), (max(x) - min(x)) * .42))
            continue
        more, dents = set(s), {}
        for k, i in enumerate(s):
            j = s[(k + 1) % len(s)]
            between = [(i + t) % n for t in range(1, (j - i) % n)]
            if not between:
                continue
            if way[i] == (-way[j][0], -way[j][1]):
                # a stroke's end: its outermost edge
                more.add(max((e for e in between if way[e][0] == 0) if way[i][0] else (e for e in between if way[e][1] == 0),
                             key=lambda e: ends[e][0][0] * way[i][0] + ends[e][0][1] * way[i][1]))
            elif way[i] == way[j]:
                # a dent in a side
                into = (-way[i][1], way[i][0])
                deep = [ends[e][0][0] * into[0] + ends[e][0][1] * into[1] for e in between]
                a, b = ends[i][1], ends[j][0]
                if max(deep) > max(a[0] * into[0] + a[1] * into[1], b[0] * into[0] + b[1] * into[1]):
                    d = [ends[e][0] for e, t in zip(between, deep) if t == max(deep)]
                    e = [ends[e][1] for e in between if ends[e][1][0] * into[0] + ends[e][1][1] * into[1] == max(deep)]
                    dents[i] = ((d[0][0] + e[-1][0]) / 2, (d[0][1] + e[-1][1]) / 2)
        s, p = sorted(more), []
        for k, i in enumerate(s):
            j = s[(k + 1) % len(s)]
            a, b = ends[i][1], ends[j][0]
            p += [ends[i][0], a]
            if a == b:
                continue
            if i in dents:
                p += arc(a, dents[i], way[i][0] != 0) if abs(dents[i][0] - a[0]) + abs(dents[i][1] - a[1]) > 3 else [dents[i]]
            elif (way[i][0] == 0) != (way[j][0] == 0) and max(abs(a[0] - b[0]), abs(a[1] - b[1])) <= 9:
                p += arc(a, b, way[i][0] != 0)
            p.append(b)
        out.append(clean(p))
    return out


def inset(p, d):
    """The outline moved inwards by d (inside on the right)."""
    r, n = [], len(p)
    for i in range(n):
        a, b, c = p[i - 1], p[i], p[(i + 1) % n]
        u, v = (b[0] - a[0], b[1] - a[1]), (c[0] - b[0], c[1] - b[1])
        lu, lv = math.hypot(*u), math.hypot(*v)
        n1, n2 = (-u[1] / lu, u[0] / lu), (-v[1] / lv, v[0] / lv)
        k = 1 + n1[0] * n2[0] + n1[1] * n2[1]
        k = max(k, .35)
        r.append((b[0] + d * (n1[0] + n2[0]) / k, b[1] + d * (n1[1] + n2[1]) / k))
    return r


def rounded(*v):
    """A polygon of (x, y[, radius])."""
    out, n = [], len(v)
    for i in range(n):
        a, b, c = v[i - 1], v[i], v[(i + 1) % n]
        r = b[2] if len(b) > 2 else 0
        if not r:
            out.append(b[:2])
            continue
        la, lc = math.dist(a[:2], b[:2]), math.dist(c[:2], b[:2])
        ua, uc = ((a[0] - b[0]) / la, (a[1] - b[1]) / la), ((c[0] - b[0]) / lc, (c[1] - b[1]) / lc)
        half = math.acos(max(-1, min(1, ua[0] * uc[0] + ua[1] * uc[1]))) / 2
        t = r / math.tan(half)
        m = (ua[0] + uc[0], ua[1] + uc[1])
        lm = math.hypot(*m)
        o = (b[0] + m[0] / lm * r / math.sin(half), b[1] + m[1] / lm * r / math.sin(half))
        s, e = (b[0] + ua[0] * t, b[1] + ua[1] * t), (b[0] + uc[0] * t, b[1] + uc[1] * t)
        a0 = math.atan2(s[1] - o[1], s[0] - o[0])
        turn = (math.atan2(e[1] - o[1], e[0] - o[0]) - a0 + math.pi) % (2 * math.pi) - math.pi
        k = max(3, int(abs(turn) * (3 + r)))
        out += [(o[0] + r * math.cos(a0 + turn * q / k), o[1] + r * math.sin(a0 + turn * q / k)) for q in range(k + 1)]
    return out


def rrect(x0, y0, x1, y1, r):
    return rounded((x0, y0, r), (x1, y0, r), (x1, y1, r), (x0, y1, r))


def rect(x0, y0, x1, y1):
    return [(x0, y0), (x1, y0), (x1, y1), (x0, y1)]


def ellipse(cx, cy, rx, ry, n=96):
    return [(cx + rx * math.cos(2 * math.pi * k / n), cy + ry * math.sin(2 * math.pi * k / n)) for k in range(n)]


def hole(p):
    return p[::-1]


# ---- the table ------------------------------------------------------------

class Table:
    def __init__(self):
        self.pt, self.path, self.stop, self.paint, self.op, self.pic, self.tex = [], [], [], [], [], [], {}
        self.known = {}

    def paths(self, ps):
        """Where a list of outlines starts, and how many it is."""
        ps = [[(round(x * UNIT), round(y * UNIT)) for x, y in p] for p in ps]
        key = repr(ps)
        if key not in self.known:
            self.known[key] = len(self.path), len(ps)
            for p in ps:
                assert all(-32768 <= c < 32768 for v in p for c in v)
                self.path.append((len(self.pt), len(p)))
                self.pt += p
        return self.known[key]

    def colour(self, kind, g, stops):
        p = kind, tuple(g) + (0,) * (4 - len(g)), len(self.stop), len(stops)
        self.stop += stops
        self.paint.append(p)
        return len(self.paint) - 1

    def picture(self, ops, back=0):
        at = len(self.op)
        for o in ops:
            kind, ps, paint = o[:3]
            opt = o[3] if len(o) > 3 else {}
            if isinstance(paint, int):
                paint = "SOLID", (), [(0, paint)]
            if kind == "ROAD":
                n = self.colour("SOLID", (), [(0, OLIVE)])
                self.colour("SOLID", (), [(0, YELLOW)])
            else:
                n = self.colour(*paint)
            sx, sy, tx, ty = opt.get("to", (1, 1, 0, 0))
            self.op.append((kind, opt.get("atop", 0), opt.get("open", 0), n, *self.paths(ps), opt.get("width", 0), sx, sy, tx, ty))
        self.pic.append((at, len(self.op) - at, back))
        return len(self.pic) - 1

    def texture(self, plane, w, h, pic, x=0, y=0, route=(0, 0), on=-1, off=-1):
        """on, off: palette entries that are the route's and the other roads'
        colour. Races share tiles and swap the two."""
        self.tex.setdefault((plane, on, off), (w, h, pic, x, y, *route, on, off))

    def write(self, f):
        def rows(v, n):
            return ",\n".join(", ".join(v[i:i + n]) for i in range(0, len(v), n))

        def num(v):
            s = f"{v:.5g}"
            return s + ("f" if "." in s or "e" in s else ".0f")
        f.write_text("\n".join([
            "/* Made by td2002/scripts/make_hud.py. */",
            f"#define HUD_UNIT (1.0f / {UNIT})",
            "static const int16_t k_pt[] = {", rows([f"{x},{y}" for x, y in self.pt], 14), "};",
            "static const struct path k_path[] = {", rows(["{%d,%d}" % p for p in self.path], 12), "};",
            "static const struct stop k_stop[] = {", rows(["{%s,0x%08X}" % (num(a), c) for a, c in self.stop], 6), "};",
            "static const struct paint k_paint[] = {",
            rows(["{%s,{%s},%d,%d}" % (k, ",".join(map(num, g)), a, n) for k, g, a, n in self.paint], 3), "};",
            "static const struct op k_op[] = {",
            rows(["{%s,%d,%d,%d,%d,%d,%s}" % (*o[:6], ",".join(map(num, o[6:]))) for o in self.op], 2), "};",
            "static const struct pic k_pic[] = {", rows(["{%d,%d,0x%08X}" % p for p in self.pic], 6), "};",
            "static const struct tex k_tex[] = {",
            rows(["{0x%016Xu,%d,%d,%d,%d,%d,%d,%d,%d,%d}" % (k[0], *v) for k, v in sorted(self.tex.items())], 3), "};", ""]))


# ---- the game's pictures --------------------------------------------------

def archive(game):
    d, r = (game / "overlays" / "Overlays_A.xdt").read_bytes(), {}
    for n in range(struct.unpack_from("<I", d, 8)[0]):
        rec = d[64 + 64 * n:128 + 64 * n]
        r[rec[:48].split(b"\0")[0].decode("latin1").lower()] = unpack(d, struct.unpack_from("<I", rec, 56)[0])
    # a packed file's end can miss the last bytes read ahead
    return r


def textures(b):
    """(width, height, RGBA rows, plane hash) of a texture file's entries."""
    at, r = (0x200 + struct.unpack_from("<I", b, 8)[0] + 511) & ~511, []
    for i in range(struct.unpack_from("<I", b, 0x10)[0]):
        fmt, size = struct.unpack_from("<2I", b, 0x244 + 0x54 * i)
        w, h = 1 << (fmt >> 20 & 15), 1 << (fmt >> 24 & 15)
        pal, px = b[at:at + 1024], b[at + 1024:at + 1024 + size]
        col = [(pal[4 * k + 2], pal[4 * k + 1], pal[4 * k], pal[4 * k + 3]) for k in range(256)]
        r.append((w, h, [[col[px[morton(x, y, w, h)]] for x in range(w)] for y in range(h)], plane_hash(px), col))
        at += 1024 + size
    return r


# ---- the speedometer's sheet ----------------------------------------------

DIGITS = [
    [rrect(0, 0, 7, 12, 2.9), hole(rrect(2.5, 1.9, 4.5, 10.1, .95))],
    [rounded((2.1, 0), (4.9, 0), (4.9, 12), (2.3, 12), (2.3, 3.4), (0, 3.4), (0, 1.7), (1.4, 1.3, .6))],
    [rounded((0, 4.2), (0, 0, 2.9), (6.9, 0, 2.9), (6.9, 5.2, 2), (2.9, 9.8, .3), (6.9, 9.8), (6.9, 12), (0, 12), (0, 9.7, .5),
             (4.4, 4.9, 1), (4.4, 1.9, .9), (2.5, 1.9, .9), (2.5, 4.2))],
    [rounded((0, 3.9), (0, 0, 2.9), (6.9, 0, 2.9), (6.9, 5.7, 1.2), (6.1, 5.85), (7, 6, 1.3), (7, 12, 2.9), (0, 12, 2.9), (0, 8.1), (2.5, 8.1),
             (2.5, 10.1, .9), (4.5, 10.1, .9), (4.5, 6.8, .7), (2.7, 6.8), (2.7, 5), (4.4, 5, .7), (4.4, 1.9, .9), (2.5, 1.9, .9), (2.5, 3.9))],
    [rounded((3, 0), (6.2, 0), (6.2, 7.6), (7.3, 7.6), (7.3, 9.6), (6.2, 9.6), (6.2, 12), (3.7, 12), (3.7, 9.6), (-.2, 9.6), (-.2, 7.5)),
     hole(rounded((3.7, 3.3), (3.7, 7.6), (1.8, 7.6)))],
    [rounded((.4, 0), (6.6, 0), (6.6, 2.1), (2.7, 2.1), (2.7, 4.5), (3.5, 3.9, .5), (7, 3.9, 2.4), (7, 12, 2.9), (0, 12, 2.9), (0, 8.1), (2.5, 8.1),
             (2.5, 10.1, .9), (4.5, 10.1, .9), (4.5, 5.8, .9), (2.7, 5.8, .6), (2.7, 6.8), (.4, 6.8))],
    [rounded((0, 0, 2.9), (7, 0, 2.9), (7, 3.9), (4.5, 3.9), (4.5, 1.9, .9), (2.5, 1.9, .9), (2.5, 5.2), (3.4, 4.7, .5), (7, 4.7, 2.4), (7, 12, 2.9), (0, 12, 2.9)),
     hole(rrect(2.5, 6.6, 4.5, 10.1, .9))],
    [rounded((.2, 0), (6.2, 0), (6.2, 2.3), (3.7, 12), (1.1, 12), (3.7, 2.2), (.2, 2.2))],
    [rrect(.2, 0, 6.8, 6.6, 2.6), rrect(0, 5.1, 7, 12, 2.8), hole(rrect(2.5, 1.8, 4.5, 4.9, .9)), hole(rrect(2.5, 6.8, 4.5, 10.2, .9))]]
# Numbers' places on the 7000 dial, from its middle (77.4, 77.1).
PLACES = [(45, 119), (26, 98), (18, 70), (26, 43), (46.6, 23), (74, 16), (102.5, 24), (123, 45), (129.5, 73)]
# Each dial: middle, last whole number, where its plate ends, its marks by the eighth.
DIALS = {
    "ps6000_t.xdt": (77.4, 76.45, 7, -15.2, 4.5, 5.5, 7),
    "ps6700_t.xdt": (77.5, 77.35, 7, 0, 5.25, 6.125, 7.5),
    "ps7000_t.xdt": (77.4, 77.1, 8, 14.8, 5.5, 6.5, 8),
    "ps7500_t.xdt": (76.7, 76.5, 8, 29.4, 6.25, 7.125, 8.5),
    "ps8000_t.xdt": (76.5, 77.3, 8, 29.7, 6.5, 7.5, 8.5)}


def dial(spec, rows):
    cx, cy, last, end, yellow, red, stop = spec
    plate, ink = 0x9E000000, 0x9EFFFFFF

    def ray(a, r, side=0):
        a = math.radians(a)
        return cx + r * math.cos(a) - side * math.sin(a), cy + r * math.sin(a) + side * math.cos(a)

    def mark(v, r0, r1, half):
        a = 120 + 30 * v
        return [ray(a, r0, -half), ray(a, r1, -half), ray(a, r1, half), ray(a, r0, half)]
    a0, a1 = 105.2, 360 + end
    turn = [a0 + (a1 - a0) * k / 160 for k in range(161)]
    ring = [ray(a, 75.2) for a in turn] + [ray(a, 43.2) for a in reversed(turn)]
    major, minor, marks = [], [], {"y": [], "r": []}
    for k in range(int(stop * 8) + 1):
        v = k / 8
        if v == int(v):
            major.append(mark(v, 62.4, 71.8, 1.75))
        elif v >= red:
            marks["r"].append(mark(v, 62.6, 71.6, 1.05))
        elif v >= yellow:
            marks["y"].append(mark(v, 62.6, 71.6, 1.05))
        elif k % 4 == 0:
            minor.append(mark(v, 62.4, 71.4, 1.05))
        elif k % 2 == 0:
            minor.append(mark(v, 65.8, 71.4, .7))
    ops = [("FILL", [ring, ellipse(cx, cy, 13.3, 13.3)], plate), ("FILL", major + minor, ink)]
    def tone(good):
        t = {}
        for y in range(152):
            for x in range(154):
                c = rows[y][x]
                if good(c):
                    t[c] = t.get(c, 0) + 1
        c = max(t, key=t.get)
        return c[3] << 24 | c[0] << 16 | c[1] << 8 | c[2]
    ops += [("FILL", marks["y"], tone(lambda c: c[0] > 150 and c[1] > 110 and c[2] < 100)),
            ("FILL", marks["r"], tone(lambda c: c[0] > 150 and c[1] < 40))]
    for n in range(last + 1):
        x, y = PLACES[n]
        ops.append(("FILL", DIGITS[n], ink, {"to": (1, 1, x + cx - 77.4, y + cy - 77.1)}))
    return ops


def lettering(rows, box, fill, shadow=None, ghost=None, line=0xFE000000, extra=()):
    """The digits or words inside box, over their shadow and an unlit 8."""
    x0, y0, x1, y1 = box
    w, h = x1 - x0, y1 - y0
    lit = (line >> 24) - 4
    shapes = letters(bytes(rows[y][x][3] >= lit for y in range(y0, y1) for x in range(x0, x1)), w, h)
    shapes = [[(x + x0, y + y0) for x, y in p] for p in shapes] + list(extra)
    ops = list(ghost or [])
    if shadow:
        ops.append(("FILL", shapes, shadow[1], {"to": (1, 1, shadow[0], shadow[0])}))
    ops += [("FILL", shapes, line), ("FILL", [inset(p, 1) for p in shapes], fill)]
    return ops


def sheet(spec, rows):
    amber = 0xFEFFAA1D
    ops = dial(spec, rows)
    # speed, unlit eights behind
    eight = lettering(rows, (158, 147, 183, 163), 0)[0][1]
    # its cell in this column is every 18 rows; the last one is the 8 alone
    ghost = [("FILL", eight, 0x80000000, {"to": (1, 1, 0, 18 * k - 144)}) for k in range(11)]
    ops += lettering(rows, (156, 0, 186, 182), amber, ghost=ghost)
    ops += lettering(rows, (186, 0, 232, 170), amber, shadow=(2, 0x80000000))
    # time left: the 8 is the second column's fourth
    big = lettering(rows, (316, 124, 378, 163), 0)[0][1]
    back = [("FILL", big, 0x40000000, {"to": (1, 1, -62 * (1 - c), 41 * k - 123)}) for c in (0, 1) for k in range(5)]
    ops += lettering(rows, (254, 0, 316, 208), amber, shadow=(3, 0xBE000000), ghost=back[:5])
    ops += lettering(rows, (316, 0, 380, 208), amber, shadow=(3, 0xBE000000), ghost=back[5:])
    ops += lettering(rows, (382, 0, 398, 145), amber, shadow=(1, 0x80000000))
    ops += lettering(rows, (402, 0, 432, 182), amber)
    ops.append(("FILL", eight, 0x80000000, {"to": (1, 1, 246, 36)}))
    slash = [(443, 3), (451, 3), (444, 19), (436, 19)]
    ops += [("FILL", [slash], 0xFE000000), ("FILL", [inset(slash, 1)], amber)]
    for y, fill, line in ((160, 0x80FFFFFF, 0x80000000), (175, amber, 0xFE000000), (190, 0xFEFFFFFF, 0xFE000000), (205, 0xFEFFFFFF, 0xFE000000),
                          (220, 0x80FFFFFF, 0x80000000), (235, 0xFEFFFFFF, 0xFE000000)):
        ops += lettering(rows, (0, y, 106, y + 13), fill, line=line)
    ops += lettering(rows, (106, 226, 460, 253), 0xFEFFFFFF, shadow=(3, 0xBE000000))
    # the needle
    ops.append(("FILL", [[(1, 250.1), (83, 251.6), (83, 253.6), (1, 255)]], 0xFEE20500))
    return ops


# ---- the map's frame, the lamps, the markers ------------------------------

def frame():
    outer = rounded((1.4, 3.9, 13.5), (126.4, 3.9, 17.5), (126.4, 127, 15), (1.4, 127, 15))
    inner = rounded((4.5, 7.4, 9.5), (116, 7.4, 12), (116, 118.2, 13), (4.5, 118.2, 13.5))
    metal = [outer, hole(inner)]
    top = [(3.9, 0xFCB3B2AC), (4.9, 0xFCB0AFA8), (5.3, 0xFC54524E), (6.3, 0xFC5C5A56), (7.4, 0xFC66645F)]
    foot = [(118.2, 0xFCF4F1EC), (120, 0xFCF8F4EE), (120.6, 0xFCA9A59D), (125, 0xFCA6A29A), (126, 0xFC706E69), (127, 0xFC2C2926)]
    left = [(14, 0xFC6B6965), (24, 0xFC54534E), (34, 0xFC403F3D), (46, 0xFC2A2B2D), (62, 0xFC171B21), (74, 0xFC2A2B2D), (86, 0xFC474642),
            (100, 0xFC56544F), (110, 0xFC7A7771), (116, 0xFC9A968F)]
    right = [(12, 0xFC5C5A56), (18, 0xFC66645F), (28, 0xFC5A5954), (40, 0xFC5A5954), (52, 0xFC6C6A66), (70, 0xFC73716E), (84, 0xFC5F5D59),
             (100, 0xFC64625E), (112, 0xFC73716E), (117, 0xFC8B8781)]
    dark, light = 0xFC050401, 0xFCA9A59D

    def down(stops):
        return "LINEAR", (0, 0, 0, 128), [(y / 128, c) for y, c in stops]
    ops = [("FILL", metal, down(top + right + foot)),
           # the left side is the same metal in a darker light
           ("FILL", [rounded((1.4, 3.9, 13.5), (60, 3.9), (60, 7.4), (4.5, 7.4, 9.5), (4.5, 118.2, 13.5), (60, 118.2), (60, 127), (1.4, 127, 15))],
            down(top + left + foot)),
           # light on the upper right edge and in the lower corners, shade under them
           ("STROKE", [outer], ("LINEAR", (100, 0, 128, 26), [(0, 0x00C8C4B8), (.3, 0xD0BDBBB2), (.62, 0x90A9A59D), (1, 0x00A9A59D)]), {"width": 2.4, "atop": 1}),
           ("STROKE", [inner], ("LINEAR", (0, 100, 0, 118.2), [(0, 0x00F8F4EE), (.55, 0x70F2EEE8), (1, 0xF0FCF8F3)]), {"width": 3.6, "atop": 1}),
           ("STROKE", [outer], ("LINEAR", (0, 108, 0, 126), [(0, 0x00100E0C), (.5, 0xA0100E0C), (1, 0xE0181513)]), {"width": 1.8, "atop": 1}),
           ]
    # the panel under the four lamps
    ops.append(("FILL", [rect(119, 30, 126, 103)], ("LINEAR", (0, 30, 0, 103), [(0, 0xFC2A2B2D), (.5, 0xFC202327), (.78, 0xFC4C4A47), (1, 0xFC4C4A47)]), {"atop": 1}))
    for k in range(4):
        y = 30 + 19 * k
        ops += [("FILL", [rect(119, y, 126, y + 16)], dark, {"atop": 1}), ("FILL", [rect(120, y + 15, 126, y + 16)], 0xFCDEDAD2, {"atop": 1}),
                ("FILL", [rect(125, y + 1, 126, y + 15)], light, {"atop": 1}), ("FILL", [rect(120, y + 1, 125, y + 15)], 0xFC5C0707)]
    wells, lamps, sills = [], [], []
    for k in range(8):
        x = 17 + 12 * k
        wells.append(rect(x, 120, x + 10, 121))
        lamps.append(rect(x, 121, x + 10, 125))
        sills.append(rect(x, 125, x + 10, 126))
    ops += [("FILL", wells, dark), ("FILL", lamps, 0xFC0F8000), ("FILL", sills, 0xFCFCF9F5),
            # the sheet's middle holds the lamps' glow and plain lights
            ("FILL", [rect(64, -1, 96, 129)], 0),
            ("FILL", [rect(64, 0, 80, 28)], ("BOX", (69, 6, 74, 20), [(0, 0xE6FFFFFF), (.05, 0x9CFFFFFF), (1.3, 0x76FFFFFF), (3, 0x44FFFFFF), (4.6, 0x20FFFFFF), (6.4, 0x00FFFFFF)])),
            ("FILL", [rect(64, 28, 88, 48)], ("BOX", (70, 38, 80, 42), [(0, 0xE6FFFFFF), (.05, 0x9CFFFFFF), (1.3, 0x72FFFFFF), (3, 0x3CFFFFFF), (4.6, 0x18FFFFFF), (6.2, 0x00FFFFFF)])),
            ("FILL", [rect(64, 48, 74, 52), rect(80, 48, 85, 62)], 0xFE7F7F7F)]
    return ops


def lamps():
    """Ring, lens and glow; the game stretches them to circles."""
    x, y = 48.5, 16
    # an unlit lamp: a dark reflector, its bulb, and the road's light in the lower half
    bowl = [(0, 0xFF4A4A4A), (.3, 0xFF484848), (.36, 0xFF5E5E5E), (.7, 0xFF565656), (.88, 0xFF4E4E4E), (1, 0xFF6A6A6A)]
    glow = [(0, 0xFCFFFFFF), (.34, 0xFCFFFFFF), (.46, 0xE8FFFFFF), (.54, 0xCCFFFFFF), (.615, 0x9EFFFFFF), (.69, 0x6EFFFFFF), (.77, 0x42FFFFFF),
            (.85, 0x22FFFFFF), (.92, 0x10FFFFFF), (1, 0x04FFFFFF), (1.06, 0x00FFFFFF)]
    lens = ellipse(x, y, 9.6, 14)

    def light(cx, cy, rx, ry, stops):
        return "FILL", [lens], ("ELLIPSE", (cx, cy, rx, ry), stops), {"atop": 1}
    # the lens lies over the ring's inner edge
    ring = [ellipse(16.5, 16, 11.5, 15), hole(ellipse(16.5, 16, 9.2, 13.4))]
    return [("FILL", ring, ("LINEAR", (8, 3, 25, 29), [(0, 0xFE7E7E7A), (.5, 0xFE686866), (1, 0xFE545454)])),
            ("FILL", [ellipse(16.5, 16, 10.7, 14.5), hole(ellipse(16.5, 16, 9.2, 13.4))],
             ("LINEAR", (8, 3, 25, 29), [(0, 0xFF62625F), (.5, 0xFF585856), (1, 0xFF484848)]), {"atop": 1}),
            ("FILL", [lens], ("ELLIPSE", (x, y, 9.6, 14), bowl)),
            light(x, 27.5, 9, 9.5, [(0, 0xE0C0C0C0), (.45, 0xC0B8B8B8), (.8, 0x50A8A8A8), (1, 0x00A0A0A0)]),
            light(x, 12.6, 6.6, 6.2, [(0, 0x00909090), (.72, 0x00909090), (.86, 0x90A0A0A0), (1, 0x00909090)]),
            ("FILL", [ellipse(x, 14.6, 3.6, 4.6)], ("ELLIPSE", (x, 14.6, 3.6, 4.6), [(0, 0x90343434), (.7, 0xA0343434), (1, 0x00343434)]), {"atop": 1}),
            ("FILL", [ellipse(x, 15.6, 2.7, 3.6)], ("ELLIPSE", (x - .4, 14.8, 2.9, 3.9), [(0, 0xFFC4C4C4), (.55, 0xFFA8A8A8), (1, 0xFF7C7C7C)]), {"atop": 1}),
            ("FILL", [rect(65, 0, 96, 32)], ("ELLIPSE", (80.3, 16, 13, 17.3), glow))]


def markers():
    bow = [(64 - 57.6 * math.cos(math.pi / 2 * k / 80), 64 - 57.6 * math.sin(math.pi / 2 * k / 80)) for k in range(81)]
    bow = [(6.4, 68)] + bow + [(68, 6.4)]
    return [("STROKE", [bow], 0xC0FFFFFF, {"width": .9, "open": 1}), ("STROKE", [[(24.6, 24.6), (29.8, 29.8)]], 0xD8FFFFFF, {"width": 1.3, "open": 1}),
            ("FILL", [[(64.5, 8), (64.5, 19), (58.7, 19)], [(8.5, 64.5), (18, 59.5), (18, 64.5)]], 0xFEFFFFFF),
            ("FILL", [rect(64.5, -1, 129, 65)], 0),
            # a car: the game shows six texels of the seven; the rim keeps two apart
            ("FILL", [ellipse(123.5, 4.5, 3, 3)], 0xC0000000), ("FILL", [ellipse(123.5, 4.5, 2.6, 2.6)], 0xFEFFFFFF)]


def arrow(level, body):
    """The police car's sign: a badge, filled up to a level."""
    half = [(44.5, 3, 1), (50.5, 9, 1), (50.5, 17.3), (55.3, 17.3, 2), (62.3, 24, 2), (62.3, 27.6, 2), (36.5, 60.9, 2.6)]
    outer = rounded(*half, *[(64 - v[0], *v[1:]) for v in reversed(half)])
    core = [(42.7, 15.5, 2), (42.7, 26.7, 1.6), (49.2, 26.7, 2.2), (52.8, 30.6, 2), (32, 55, 1.6)]
    inner = inset(rounded(*core, *[(64 - v[0], *v[1:]) for v in reversed(core[:-1])]), -.9)
    ops = [("FILL", [outer], 0xFE000000), ("FILL", [inset(outer, 1.1)], body), ("FILL", [inner], 0xFE000000)]
    empty, well = inset(inner, 1.2), inset(inner, 2.3)
    if level is None:
        return ops + [("FILL", [empty], 0)]

    def part(p, low):
        """What of p lies under the level, or over it."""
        cut = []
        for i, b in enumerate(p):
            a = p[i - 1]
            if (a[1] < level) != (b[1] < level):
                cut.append((a[0] + (b[0] - a[0]) * (level - a[1]) / (b[1] - a[1]), level))
            if (b[1] >= level) == low:
                cut.append(b)
        return cut
    return ops + ([("FILL", [part(empty, False)], 0)] if level else []) + [("FILL", [part(well, True)], body)]


# ---- the cities -----------------------------------------------------------

def races(game):
    """name: (number of tiles, columns, grid) from the race program's table."""
    d = (game / "TDGame.xbe").read_bytes()
    base, count, at = struct.unpack_from("<I", d, 0x104)[0], *struct.unpack_from("<2I", d, 0x11C)
    parts = [struct.unpack_from("<4I", d, at - base + 56 * i + 4) for i in range(count)]

    def off(va):
        return next(r + va - v for v, _, r, n in parts if v <= va < v + n)
    out = {}
    for t in range(46):
        n, c, _, grid = struct.unpack_from("<BBHI", d, off(0x175188) + 28 * t)
        if n:
            name = d[off(struct.unpack_from("<I", d, off(0x175188) + 28 * t + 24)[0]):][:8].split(b"\0")[0].decode()
            out[name] = c, d[off(grid):][:c * 16]
    return out


def tiles(b):
    r = []
    for k in range(256):
        n, o = struct.unpack_from("<2I", b, 8 * k)
        if n:
            r.append(unpack(b[2048 + o:2048 + o + n] + bytes(64), 0))
    return r


def whole(ts, cols, grid):
    w = 64 * cols
    m = bytearray(w * 1024)
    for i, k in enumerate(grid):
        for y in range(64):
            at = (i // cols * 64 + y) * w + i % cols * 64
            m[at:at + 64] = ts[k][64 * y:64 * y + 64]
    return m, w, 1024


def pieces(cells, w):
    cells, out = set(cells), []
    while cells:
        todo, c = [cells.pop()], []
        while todo:
            i = todo.pop()
            c.append(i)
            for d in (-1, 1, -w, w, -w - 1, 1 - w, w - 1, w + 1):
                if i + d in cells:
                    cells.discard(i + d)
                    todo.append(i + d)
        out.append(c)
    return out


def off_seams(p):
    """A straight edge along a tile's border ends where the tile does, hard and
    in steps once the map turns: it goes a little inwards,
    to the tile that has the road and its colour."""
    p, n = [list(v) for v in p], len(p)
    move = []
    for i in range(n):
        a, b = p[i - 1], p[i]
        for k in (0, 1):
            at = 64 * round(a[k] / 64)
            if abs(a[k] - at) < .02 and abs(b[k] - at) < .02 and abs(a[1 - k] - b[1 - k]) > 2:
                out = (1 if b[1 - k] > a[1 - k] else -1) * (-1 if k else 1)
                move += [((i - 1) % n, k, at - out * .45), (i, k, at - out * .45)]
    for i, k, v in move:
        p[i][k] = v
    return [tuple(v) for v in p]


def trace(m, w, h, reach, rounds, tol):
    """Outlines of a mask that goes on past its edges."""
    p = 6
    wide = bytearray((w + 2 * p) * (h + 2 * p))
    for y in range(h + 2 * p):
        row = m[min(max(y - p, 0), h - 1) * w:][:w]
        wide[y * (w + 2 * p):(y + 1) * (w + 2 * p)] = row[:1] * p + row + row[-1:] * p
    out = []
    for q in loops(wide, w + 2 * p, h + 2 * p):
        if len(q) > 11:
            out.append(off_seams(simplify(smooth([(x - p, y - p, dx, dy) for x, y, dx, dy in q], reach, rounds), tol)))
    return out


def classes(m, col):
    """Per cell: 0 ground, 1 grid, 2 outline, 3 road, 4 the race's route."""
    def kind(c):
        if c == (224, 198, 30, 254):
            return 4
        if c == (69, 61, 9, 254):
            return 3
        return 2 if c[3] > 250 else 1 if c[3] > 150 else 0
    return m.translate(bytes(kind(c) for c in col))


def city(job):
    """The roads' outlines, and the lines of the grid."""
    m, w, h = job
    cells = range(w * h)
    road = bytearray(v > 2 for v in m)

    def ground(i, r):
        x, y = i % w, i // w
        return any(0 <= x + a < w and 0 <= y + e < h and m[i + a + e * w] < 2 for a in range(-r, r + 1) for e in range(-r, r + 1))
    black = {i for i in cells if m[i] == 2}
    edge = {i for i in black if ground(i, 2)}
    # Black inside a road: gaps between two roads stay, cracks between a road's own pieces go.
    rest = black - edge
    fat = [i for i in rest if any(all(i + a + e * w + p + q * w in black for p in (0, 1) for q in (0, 1)) for a in (-1, 0) for e in (-1, 0))]
    keep = set()
    for c in pieces(fat, w):
        if len(c) >= (6 if any(i + d in edge for i in c for d in (-1, 1, -w, w)) else 14):
            keep |= set(c)
    for i in rest - keep:
        road[i] = 1
    for i in edge:
        if 0 < i % w < w - 1 and w <= i < w * (h - 1) and road[i - 1] + road[i + 1] + road[i - w] + road[i + w] >= 3:
            road[i] = 1
    # The game hides half of a line's texel (td_hud.c).
    grid = [rect(x + .5, -8, x + 1, h + 8) for x in range(w) if sum(m[x::w][k] == 1 for k in range(0, h, 8)) > 60]
    grid += [rect(-8, y + .5, w + 8, y + 1) for y in range(h) if sum(m[y * w + k] == 1 for k in range(0, w, 8)) > w // 8 * .6]
    return trace(road, w, h, .5, 900, .035), grid


def route(job):
    """The part of the road a race uses, spread over what is not road."""
    m, w, h = job
    own = bytearray(m)
    line = [i for i in range(w * h) if own[i] > 2]
    for v in range(w * h):
        if own[v] < 3:
            own[v] = 0
    for _ in range(7):
        more = []
        for i in line:
            for d in (-1, 1, -w, w):
                if 0 <= i + d < w * h and not own[i + d]:
                    own[i + d] = own[i]
                    more.append(i + d)
        line = more
    return trace(bytes(v == 4 for v in own), w, h, .5, 150, .08)


def police(outline, rows):
    """The same roads on the police race's small map: where, and how big."""
    want = {(x, y) for y in range(256) for x in range(256) if rows[y][x][0] > 120 and rows[y][x][3] > 200}
    xs, ys = [x for p in outline for x, _ in p], [y for p in outline for _, y in p]
    mask = Image.new("1", (800, 1040))
    from PIL import ImageDraw
    d = ImageDraw.Draw(mask)
    for p in sorted(outline, key=lambda p: -abs(area(p))):
        d.polygon([(x + 10, y + 10) for x, y in p], fill=area(p) > 0)
    px = mask.load()

    def score(v):
        sx, sy, tx, ty = v
        n = 0
        for x, y in want:
            u, t = int((x + .5 - tx) / sx + 10), int((y + .5 - ty) / sy + 10)
            n += 0 <= u < 800 and 0 <= t < 1040 and px[u, t] != 0
        return n
    x0, x1 = min(x for x, _ in want), max(x for x, _ in want) + 1
    y0, y1 = min(y for _, y in want), max(y for _, y in want) + 1
    sx, sy = (x1 - x0) / (max(xs) - min(xs)), (y1 - y0) / (max(ys) - min(ys))
    best = [sx, sy, x0 - min(xs) * sx, y0 - min(ys) * sy]
    top = score(best)
    for step in (4, 2, 1, .5, .25, .12):
        moved = True
        while moved:
            moved = False
            for k, u in ((2, 1), (3, 1), (0, .004), (1, .002)):
                for s in (-1, 1):
                    v = list(best)
                    v[k] += s * u * step
                    if k < 2:
                        v[k + 2] -= s * u * step * (256 if k == 0 else 512)
                    n = score(v)
                    if n > top:
                        best, top, moved = v, n, True
    print("police map: scale %.4f %.4f at %.2f %.2f, %d of %d cells" % (*best, top, len(want)))
    return best


def main():
    game = Path(sys.argv[1])
    files, t = archive(game), Table()
    show = []
    for name, spec in DIALS.items():
        w, h, rows, plane, _ = textures(files[name])[0]
        t.texture(plane, w, h, t.picture(sheet(spec, rows)))
        show.append((name, plane, rows))
    w, h, rows, plane, _ = textures(files["overlays_t.xdt"])[0]
    t.texture(plane, w, h, t.picture(lamps(), 0x00FEFEFE))
    show.append(("lamps", plane, rows))

    maps, jobs = {}, []
    pic_frame, pic_mark = t.picture(frame()), t.picture(markers(), 0x00FFFFFF)
    for name, (cols, grid) in races(game).items():
        ex = textures(files[f"map\\screenmap{name}_t.xdt"])
        t.texture(ex[0][3], 128, 128, pic_frame)
        t.texture(ex[1][3], 128, 64, pic_mark)
        if name == "t12":
            show += [("frame", ex[0][3], ex[0][2]), ("markers", ex[1][3], ex[1][2])]
        ts = tiles(files[f"map\\{name}.smp"])
        m, w, h = whole(ts, cols, grid)
        maps[name] = ts, cols, grid, (classes(bytes(m), ex[2][4]), w, h), ex[2][4]
    where = {"sf": "sanfran", "t": "tokyo", "l": "london", "m": "monaco"}
    first = {k: next(n for n in maps if n.rstrip("0123456789") == k) for k in where}
    with multiprocessing.Pool(min(8, multiprocessing.cpu_count())) as pool:
        cities = pool.map_async(city, [maps[n][3] for n in first.values()])
        routes = dict(zip(maps, pool.map(route, [v[3] for v in maps.values()], 1)))
        cities = dict(zip(where, cities.get()))
    black, spread = 0xFE000000, [morton(x, y, 64, 64) for y in range(64) for x in range(64)]
    pics = {}
    for k, (roads, grid) in cities.items():
        w = maps[first[k]][3][1]
        pics[k] = t.picture([("FILL", [rect(-8, -8, w + 8, 1032)], 0x60000000), ("FILL", grid, 0xB2000000),
                             ("STROKE", roads, black, {"width": 3.8}), ("ROAD", roads, None)])
        ex = textures(files[f"copmap_{where[k]}_t.xdt"])
        rows = ex[0][2]
        at = police(roads, rows)
        x0, x1 = (43, 213) if k == "sf" else (63, 193)
        box = rrect(x0 + 1, 21, x1 - 1, 235, 15)
        tint = max((rows[y][x] for x in range(100, 140) for y in range(24, 230) if rows[y][x][3] < 160), key=[c for r in rows[24:230] for c in r].count)
        lines = [rect(x + .7, 21, x + 2.2, 235) for x in range(31, x1 - 2, 32) if x > x0 + 4] + [rect(x0 + 1, y + .7, x1 - 1, y + 2.2) for y in range(31, 234, 32)]
        t.texture(ex[0][3], 256, 256, t.picture([
            ("FILL", [box], tint[3] << 24 | tint[0] << 16 | tint[1] << 8 | tint[2]),
            ("FILL", lines, min(tint[3] + 24, 255) << 24 | 0x2E2E2E), ("STROKE", [box], black, {"width": 2}),
            ("STROKE", roads, black, {"width": 3.2, "to": at}),
            ("FILL", roads, 0xFEFEB900, {"to": at})]))
        show.append((f"police {where[k]}", ex[0][3], rows))
        for i in range(1, 5):
            t.texture(ex[i][3], 64, 64, t.picture(arrow((0, 29.5, 41, None)[i - 1], 0xFEFFAA1D if i < 4 else 0xFEFF1220)))
            if k == "t":
                show.append((f"badge {i}", ex[i][3], ex[i][2]))
    for name, (ts, cols, grid, _, col) in maps.items():
        roles = classes(bytes(range(256)), col)
        k = name.rstrip("0123456789")
        way = t.paths(routes[name])
        for i, n in enumerate(grid):
            tile = bytearray(4096)
            for a, b in zip(spread, ts[n]):
                tile[a] = b
            used = set(ts[n][:4096])
            on, off = (min((v for v in used if roles[v] == r), default=-1) for r in (4, 3))
            t.texture(plane_hash(bytes(tile)), 64, 64, pics[k], i % cols * 64, i // cols * 64, way, on, off)
    t.write(OUT)
    print(f"{OUT}: {len(t.pt)} points, {len(t.path)} outlines, {len(t.op)} shapes, {len(t.pic)} pictures, {len(t.tex)} textures")
    if len(sys.argv) > 2:
        preview(Path(sys.argv[2]), t, show, maps)


def preview(folder, t, show, maps):
    folder.mkdir(exist_ok=True)
    cc = next((HERE / "third_party").glob("llvm-mingw-*/bin/clang.exe"))
    exe = folder / "td_hud.exe"
    subprocess.run([cc, "-O2", "-DTD_HUD_TOOL", OUT.with_name("td_hud.c"), "-o", exe], check=True)
    index = {p[0]: i for i, p in enumerate(sorted(t.tex))}
    for name, plane, rows in show:
        w, h = t.tex[plane, -1, -1][:2]
        s = 4 if w > 200 else 8
        raw = folder / "out.raw"
        print(name, subprocess.run([exe, str(index[plane]), str(s), raw], check=True, capture_output=True, text=True).stdout.strip())
        new = Image.frombytes("RGBA", (w * s, h * s), raw.read_bytes(), "raw", "BGRA")
        old = Image.new("RGBA", (w, h))
        old.putdata([c for r in rows for c in r])
        new.save(folder / f"{name.split('.')[0]}.png")
        old.save(folder / f"{name.split('.')[0]}_old.png")
        # how far the new one is from the old at the old size
        small, off = new.resize((w, h), Image.BOX).load(), 0
        for y in range(h):
            for x in range(w):
                a, b = small[x, y], rows[y][x]
                off += sum(abs(a[c] * a[3] - b[c] * b[3]) for c in range(3)) / 765 + abs(a[3] - b[3])
        print("  mean difference per texel: %.2f of 255" % (off / w / h))


if __name__ == "__main__":
    main()
