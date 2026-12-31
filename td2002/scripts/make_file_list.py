"""Writes single/td_files.h: the names and sizes of the game's files, which the
first start checks the player's own copy against.

    python scripts/make_file_list.py <extracted European game>
"""
import hashlib, os, sys
from pathlib import Path

root = Path(sys.argv[1])
rows = []
for d, _, fs in os.walk(root):
    for f in fs:
        if not f.endswith('.json'):
            p = Path(d, f)
            rows.append((p.relative_to(root).as_posix().lower(), p.stat().st_size))
sha = {n: hashlib.sha256((root / n).read_bytes()).digest() for n in ('default.xbe', 'tdgame.xbe')}
out = ['/* Made by scripts/make_file_list.py: the files of the European disc. */',
       'static const struct { const char *name; unsigned size; } k_files[] = {']
out += [f'    {{ "{n}", {s}u }},' for n, s in sorted(rows)]
out += ['};']
for n, h in sha.items():
    out.append('static const unsigned char k_sha_%s[32] = { %s };' % (n.split('.')[0], ', '.join('0x%02X' % b for b in h)))
Path(__file__).resolve().parent.parent.joinpath('single/td_files.h').write_text('\n'.join(out) + '\n', encoding='utf-8')
print(len(rows), 'files')
