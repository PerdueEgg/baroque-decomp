"""Reads files from a raw (2352 bytes a sector) PlayStation disc image."""
import struct, sys

class Disc:
    def __init__(self, path):
        self.f = open(path, 'rb'); self.files = {}
        head = self.sector(16)
        if head[1:6] != b'CD001': sys.exit('this is not a raw (2352 bytes a sector) PlayStation track')
        self._walk(struct.unpack_from('<I', head, 158)[0], struct.unpack_from('<I', head, 166)[0], '')
        if 'SLPM_863.41' not in self.files: print('WARNING: this is not the SLPM-86341 disc the project is made for')

    def sector(self, n):
        self.f.seek(n * 2352 + 24); return self.f.read(2048)

    def _read(self, lba, size): return b''.join(self.sector(lba + i) for i in range((size + 2047) // 2048))[:size]

    def _walk(self, lba, size, at):
        d = self._read(lba, size); i = 0
        while i < len(d):
            n = d[i]
            if not n: i = (i // 2048 + 1) * 2048; continue
            r = d[i:i + n]; i += n; start, = struct.unpack_from('<I', r, 2); length, = struct.unpack_from('<I', r, 10)
            name = r[33:33 + r[32]].decode('ascii', 'replace').split(';')[0]
            if name in ('\0', '\1', ''): continue
            if r[25] & 2: self._walk(start, length, at + name + '/')
            else: self.files[at + name] = (start, length)

    def read(self, name): return self._read(*self.files[name])

def unpack(src):
    """The game's own packing (unpack in src/main/file.c)."""
    out = bytearray(); i = 0
    while src[i]:
        c = src[i]; i += 1
        if c & 0x80:
            at = len(out) - src[i] - 1; i += 1
            for _ in range((c & 0x7f) + 3): out.append(out[at]); at += 1
        else: out += src[i:i + c]; i += c
    return bytes(out)
