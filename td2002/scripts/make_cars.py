#!/usr/bin/env python3
"""Writes packaging/textures/cars.pack: every car redrawn by hand.

    python make_cars.py <game files> <supra.pack from make_supra.py> <out.pack>

The Supra's entries are taken over as they are; the two Cudas are drawn by
make_cuda.py. A picture that another one's levels already hold is stored once.
"""
import os, struct, sys

import make_cuda
from make_supra import FLAGS

HEAD, ENTRY = '<4sIIIQII', '<QIIIIQ'


def read(path):
    d = open(path, 'rb').read()
    magic, ver, n, _, at, _, _ = struct.unpack_from(HEAD, d)
    assert (magic, ver) == (b'XRTP', 6)
    for i in range(n):
        plane, w, h, levels, flags, o = struct.unpack_from(ENTRY, d, at + 32 * i)
        yield plane, w, h, levels, flags, d[o:o + sum((w >> k) * (h >> k) * 4 for k in range(levels))]


def main():
    game, supra, out = sys.argv[1:4]
    items = list(read(supra))
    for p, pics in make_cuda.entries(game):
        w, h = pics[0].a.size
        items.append((p.plane, w, h, len(pics), FLAGS, b''.join(x.words() for x in pics)))
    assert len({i[0] for i in items}) == len(items)
    at, index, kept = 32, [], []
    with open(out, 'wb') as f:
        f.write(bytes(32))
        for plane, w, h, levels, flags, raw in sorted(items, key=lambda i: -len(i[5])):
            o = next((o for o, r in kept if r[:len(raw)] == raw), None)
            if o is None:
                o = at
                kept.append((o, raw))
                f.write(raw)
                at += len(raw)
            index.append((plane, w, h, levels, flags, o))
        for e in sorted(index):
            f.write(struct.pack(ENTRY, *e))
        f.seek(0)
        f.write(struct.pack(HEAD, b'XRTP', 6, len(index), 4, at, 0, 8))
    print(out, os.path.getsize(out), 'bytes,', len(index), 'entries,', len(kept), 'pictures')


if __name__ == '__main__':
    main()
