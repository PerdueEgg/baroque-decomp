#!/usr/bin/env python3
"""Copies the program files from the Japanese PlayStation disc (SLPM-86341) into retail/.

    extract.py "Baroque - Yuganda Mousou (Japan) (Track 1).bin"
"""
import os, re, struct, sys
from disc import Disc
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

def card_pictures(out):
    """the small pictures of the three files on the memory card, for src/main/data_card.c"""
    main = open(os.path.join(out, 'SLPM_863.41'), 'rb').read()[0x800:]; lines = []
    names = dict(re.findall(r'^(\w+) = (0x[0-9a-f]+)', open(os.path.join(ROOT, 'config', 'main.symbols')).read(), re.M))
    for n in ('scores', 'game', 'go_on'):
        at = int(names['g_save_title_' + n], 16) - 0x80010000
        lines.append('#define CARD_PICTURE_%s {%s}, {%s}' % (n.upper(), ', '.join('0x%x' % v for v in struct.unpack_from('<16H', main, at + 0x60)),
                                                             ', '.join('0x%08x' % v for v in struct.unpack_from('<96I', main, at + 0x80))))
    open(os.path.join(ROOT, 'include', 'card_pictures.h'), 'w').write('\n'.join(lines) + '\n')

def main():
    if len(sys.argv) != 2: sys.exit(__doc__)
    disc = Disc(sys.argv[1]); out = os.path.join(ROOT, 'retail'); os.makedirs(out, exist_ok=True); count = 0
    for path, (at, size) in disc.files.items():
        if path.startswith('SLPM_') or size < 1000000 and disc.sector(at)[:4] == b'MWo1':
            open(os.path.join(out, path.split('/')[-1]), 'wb').write(disc.read(path)); count += 1
    card_pictures(out)
    print('%d program files written to retail/' % count)
main()
