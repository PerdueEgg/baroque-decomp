#!/usr/bin/env python3
"""extract.py DISC: copies the program files of the Saturn version (T-33901G V1.004) into retail/. DISC: the first track, .bin (2352 bytes a sector) or .iso."""
import os, struct, sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    disc = open(sys.argv[1], 'rb')
    raw = disc.read(12) == b'\0' + b'\xff' * 10 + b'\0'

    def read(sector, size):
        data = b''
        for n in range((size + 2047) // 2048):
            disc.seek((sector + n) * (2352 if raw else 2048) + (16 if raw else 0))
            data += disc.read(2048)
        return data[:size]

    if b'T-33901G' not in read(0, 2048):
        sys.exit('This is not the first track of the Saturn version.')
    root = read(16, 2048)[156:190]
    start, size = struct.unpack('<I', root[2:6])[0], struct.unpack('<I', root[10:14])[0]
    listing, at, count = read(start, size), 0, 0
    os.makedirs(os.path.join(HERE, 'retail'), exist_ok=True)
    while at < size:
        length = listing[at]
        if not length:
            at = (at // 2048 + 1) * 2048
            continue
        name = listing[at + 33:at + 33 + listing[at + 32]].decode('latin1').split(';')[0]
        if name.endswith('.BIN') and os.path.basename(name) == name:
            where, long_ = struct.unpack('<I', listing[at + 2:at + 6])[0], struct.unpack('<I', listing[at + 10:at + 14])[0]
            open(os.path.join(HERE, 'retail', name), 'wb').write(read(where, long_))
            count += 1
        at += length
    print(count, 'files in retail/')


if __name__ == '__main__':
    main()
