"""Writes src/td_cars.h: the textures of every car in cars/Cars_A.xdt.

usage: python scripts/car_planes.py <game files>

Two tables: the hash of each texture's index plane, which is how the renderer
knows a car, and for each half size texture the full size one it was made
from. No picture data goes into the header.
"""
import struct
import sys
from pathlib import Path

LENGTHS = [3, 4, 5, 6, 7, 8, 9, 10, 11, 13, 15, 17, 19, 23, 27, 31, 35, 43, 51, 59, 67, 83, 99, 115, 131, 163, 195, 227, 258]
LENGTH_BITS = [0] * 8 + [1] * 4 + [2] * 4 + [3] * 4 + [4] * 4 + [5] * 4 + [0]
DISTANCES = [1, 2, 3, 4, 5, 7, 9, 13, 17, 25, 33, 49, 65, 97, 129, 193, 257, 385, 513, 769, 1025, 1537, 2049, 3073, 4097, 6145, 8193, 12289, 16385, 24577]
DISTANCE_BITS = [0, 0, 0, 0] + [n // 2 for n in range(2, 28)]


def unpack(data, at):
    """An SNK0 entry: deflate-like, with fixed 5 bit distance codes."""
    assert data[at:at + 4] == b"SNK0"
    size = struct.unpack_from("<I", data, at + 12)[0]
    pos, buf, held, out = at + 16, 0, 0, bytearray()

    def bits(n):
        nonlocal pos, buf, held
        while held < n:
            buf |= data[pos] << held
            pos += 1
            held += 8
        v = buf & (1 << n) - 1
        buf >>= n
        held -= n
        return v

    while len(out) < size:
        lens = []
        for _ in range(143):
            b = bits(8)
            lens += [b >> 4, b & 15]
        code, table = 0, {}
        for n in range(1, 16):
            for s in range(286):
                if lens[s] == n:
                    table[n, code] = s
                    code += 1
            code <<= 1
        while True:
            code = n = 0
            while (n, code) not in table:
                code = code << 1 | bits(1)
                n += 1
            s = table[n, code]
            if s == 256:
                break
            if s < 256:
                out.append(s)
                continue
            n = LENGTHS[s - 257] + bits(LENGTH_BITS[s - 257])
            d = bits(5)
            d = DISTANCES[d] + bits(DISTANCE_BITS[d])
            for _ in range(n):
                out.append(out[-d])
    return bytes(out)


def plane_hash(d):
    """nv2a_tex_hash with NV2A_TEX_HASH_SEED."""
    m, p, seed = (1 << 64) - 1, 0x100000001B3, 0xCBF29CE484222325
    a, b, c, e = seed, seed ^ 1, seed ^ 2, seed ^ 3
    w = struct.unpack("<%dQ" % (len(d) // 8), d)
    for i in range(0, len(w), 4):
        a = (a ^ w[i]) * p & m
        b = (b ^ w[i + 1]) * p & m
        c = (c ^ w[i + 2]) * p & m
        e = (e ^ w[i + 3]) * p & m
    return ((a ^ b << 1 ^ c << 2 ^ e << 3) & m) * p & m


def textures(b):
    at, r = 0x600, []
    for i in range(struct.unpack_from("<I", b, 0x10)[0]):
        fmt = struct.unpack_from("<I", b, 0x244 + 0x54 * i)[0]
        w, h = 1 << (fmt >> 20 & 15), 1 << (fmt >> 24 & 15)
        r.append((w, h, b[at:at + 1024], b[at + 1024:at + 1024 + w * h]))
        at += 1024 + w * h
    return r


def morton(x, y, w, h):
    v = p = 0
    for i in range(10):
        if 1 << i < w:
            v |= (x >> i & 1) << p
            p += 1
        if 1 << i < h:
            v |= (y >> i & 1) << p
            p += 1
    return v


def differ(lo, hi):
    """How far a small texture is from the full size one, per texel (RGBA)."""
    w, h, pal, px = lo
    own = pal if w == 256 else hi[2]      # the body's palette is the paint's
    total = 0
    for y in range(0, h, 2):
        for x in range(0, w, 2):
            a = pal[4 * px[morton(x, y, w, h)]:][:4]
            total += min(sum(abs(p - q) for p, q in zip(a, own[4 * hi[3][morton(2 * x + u, 2 * y + v, 2 * w, 2 * h)]:][:4]))
                         for u in (0, 1) for v in (0, 1))
    return total / (w * h / 4)


def main():
    data = (Path(sys.argv[1]) / "cars" / "Cars_A.xdt").read_bytes()
    cars, planes, full, left = {}, set(), {}, []
    for n in range(struct.unpack_from("<I", data, 8)[0]):
        rec = data[64 + 64 * n:128 + 64 * n]
        name = rec[:48].split(b"\0")[0].decode("latin1").lower()
        if not name.endswith("_t.xdt"):
            continue
        car, kind = name.split("\\")[:2]
        cars.setdefault(car, {})[kind] = n, textures(unpack(data, struct.unpack_from("<I", rec, 56)[0]))
    for kinds in cars.values():
        for _, ts in kinds.values():
            planes |= {plane_hash(t[3]) for t in ts}
    big = {plane_hash(t[3]) for k in cars.values() for t in k["textures"][1]}
    for car, kinds in sorted(cars.items()):
        n, his = kinds["textures"]
        for i, lo in enumerate(kinds.get("lores_pap", (0, []))[1]):
            key = plane_hash(lo[3])
            if key in big or key in full:
                continue
            if his[i][0] == 2 * lo[0] and his[i][1] == 2 * lo[1] and differ(lo, his[i]) < 40:
                full[key] = n, i
            else:
                left.append(f"{car} {i}")
    out = ["/* The textures of the 44 cars, by the hash of their index planes",
           " * (nv2a_stage_plane_hash), sorted. Made by scripts/car_planes.py. */",
           "#ifndef TD_CARS_H", "#define TD_CARS_H", "", "#include <stdint.h>", "",
           "/* Redraws the cars' textures (nv2a_tex_redraw.h) while PC SETTINGS, Car",
           " * texture is at High Resolution. archive: cars/Cars_A.xdt, for the full size",
           " * version of the half size textures; scale: how much larger than those. */",
           "void td_cars_init(const char *archive, int scale);", "", "#ifdef TD_CARS_TABLES",
           "static const uint64_t k_planes[] = {"]
    ps = sorted(planes)
    out += ["    " + " ".join(f"0x{h:016X}ull," for h in ps[i:i + 4]) for i in range(0, len(ps), 4)]
    out += ["};", "", "/* A half size texture: the full size one's archive entry and number. */",
            "static const struct { uint64_t plane; uint8_t entry, texture; } k_full[] = {"]
    fs = sorted(full.items())
    out += ["    " + " ".join(f"{{ 0x{h:016X}ull, {e}, {t} }}," for h, (e, t) in fs[i:i + 2]) for i in range(0, len(fs), 2)]
    out += ["};", "#endif", "", "#endif", ""]
    (Path(__file__).parent.parent / "src" / "td_cars.h").write_text("\n".join(out), newline="\n")
    print(len(cars), "cars,", len(planes), "textures,", len(full), "with a full size version; without:", left)


if __name__ == "__main__":
    main()
