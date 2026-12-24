#!/usr/bin/env python3
"""Takes the creatures and characters out of the disc: every animation as a moving picture (.gif) and as a strip of its pictures (.png).

    creatures.py "Baroque - Yuganda Mousou (Japan) (Track 1).bin" empress eliza      whose name contains one of these words, into assets/creatures/
    creatures.py "..." all                                                         all of them

Which animations there are, and whose, is in config/creatures.tsv.
"""
import os, struct, sys
from disc import Disc, unpack
from models import Bytes, png, MAIN, FLOOR_FILES, FILE_NAMES, ROOT
SIZES = 0x800622a0                      # g_enemy_picture_sizes
WALLS = 16, 19, 42, 45                  # the Tower and the Sun hang on walls: one more pointer on the way to the model
STEP = 1 / 30                           # how long one count of an animation takes, in seconds

def gif(path, w, h, frames):
    """frames: [(rgba, seconds)]; at most 255 colors, and 0 = nothing there"""
    def lzw(dots, bits):
        out = bytearray(); acc = n = 0; clear, end = 1 << bits, (1 << bits) + 1
        def put(c):
            nonlocal acc, n
            acc |= c << n; n += size
            while n >= 8: out.append(acc & 255); acc >>= 8; n -= 8
        size = bits + 1; table = {bytes([i]): i for i in range(clear)}; put(clear); cur = b''; free = end + 1
        for d in dots:
            c = cur + bytes([d])
            if c in table: cur = c; continue
            put(table[cur]); table[c] = free; free += 1; cur = bytes([d])
            if free - 1 == 1 << size and size < 12: size += 1
            elif free == 4096: put(clear); size = bits + 1; table = {bytes([i]): i for i in range(clear)}; free = end + 1
        put(table[cur]); put(end)
        if n: out.append(acc & 255)
        return b''.join(bytes([len(out[i:i + 255])]) + out[i:i + 255] for i in range(0, len(out), 255)) + b'\0'
    o = bytearray(b'GIF89a' + struct.pack('<2H3B', w, h, 0, 0, 0) + b'\x21\xff\x0bNETSCAPE2.0\x03\x01\0\0\0')
    for rgba, seconds in frames:
        colors = {}; dots = bytearray(w * h)
        for i in range(w * h):
            c = rgba[4 * i:4 * i + 4]
            if c[3]: dots[i] = colors.setdefault(bytes(c[:3]), min(len(colors) + 1, 255))
        table = b'\0\0\0' + b''.join(list(colors)[:255]); bits = 2
        while 1 << bits < len(table) // 3: bits += 1
        o += b'\x21\xf9\x04\x09' + struct.pack('<H', max(2, round(seconds * 100))) + b'\0\0\x2c' + struct.pack('<4HB', 0, 0, w, h, 0x80 | bits - 1)
        o += table.ljust(3 << bits, b'\0') + bytes([bits]) + lzw(bytes(dots), bits)
    open(path, 'wb').write(o + b';')

class Files:
    """What the disc's own lists say about the files of each floor."""
    def __init__(self, disc):
        self.disc = disc; main = self.main = Bytes(disc.read('SLPM_863.41')[0x800:], MAIN); self.programs, self.pictures = {}, {}
        self.names = [main.text(main.w(FILE_NAMES + 4 * i))[1:].split(';')[0].replace('\\', '/') for i in range(266)]; self.lists = []
        for i in range(65):
            a = main.w(FLOOR_FILES + 4 * i); l = []
            while main.h(a) != 0xffff: l.append((self.names[main.h(a)], main.w(a + 4))); a += 8
            self.lists.append(l)

    def program(self, name):
        if name not in self.programs:
            path = next(p for p in self.disc.files if p.split('/')[-1] == name + '.BIN'); d = self.disc.read(path); self.programs[name] = path, Bytes(d, struct.unpack_from('<I', d, 8)[0])
        return self.programs[name]

    def picture(self, path):
        if path not in self.pictures: self.pictures[path] = unpack(self.disc.read(path) + b'\0')
        return self.pictures[path]

    def of(self, name, kind):
        """(picture file, where its color tables are) of creature kind on this floor: enemy_files_add in src/main/stage.c"""
        path, m = self.program(name); lo = m.base + 0x40 + struct.unpack_from('<I', m.d, 12)[0]; end = m.base + len(m.d) - 72
        base = lambda k: {24: 3, 25: 9, 26: 18}.get(k, k - 26 if 26 < k < 50 else k)
        inside = lambda a: lo <= a < end + 69
        for a in range(lo, end, 4):
            v = [m.w(a + 4 * i) for i in range(18)]
            if not (m.base + 0x40 <= v[9] < lo and v[1] < 0x200 and 0 < v[3] < 0x100 and inside(v[2]) and all(map(inside, v[4:9])) and v[12] and inside(v[12])): continue
            spawns = [(m.h(v[12] + 16 * i), m.w(v[12] + 16 * i + 4)) for i in range(v[13])]
            for l in self.lists:
                if not l or l[0][0] != path: continue
                files = {d: n for n, d in l if n[:5] in ('ENMY/', 'NPC/T', 'NPC/' + n[4:5])}
                for at in (0x80141800, 0x8013f800, 0x80147800):
                    seen = []; to = at
                    for k, c in spawns:
                        if not inside(c) or base(k) in seen: continue
                        if base(k) == base(kind) and to in files: return files[to], m.w(c)
                        seen.append(base(k)); b = base(k); to += self.main.w(SIZES + 4 * (b - 23 if b > 49 else b))
        return None

def frames(m, a):
    """[(time, pieces, model)] of an animation"""
    out = []
    while True:
        t, parts, model = m.h(a), m.w(a + 4), m.w(a + 8); a += 12
        if t & 0xff00 == 0xff00: return out
        out.append((t, parts, model))

def show(m, parts, model, pictures, cluts):
    """one picture put together: {(x, y): color}, or None when it is not made of flat pieces"""
    pieces = []
    while m.b(parts + 4): n = m.w(parts); c = m.b(parts + 6); pieces.append((n & 0xfffff if c & 0x80 else n, m.b(parts + 4), m.b(parts + 5), c & 0x7f)); parts += 8
    verts, shapes, faces = m.w(model + 4), m.w(model + 12), m.w(model + 20); dots = {}
    if not pieces or not all(m.has(p) for p in (verts, shapes, faces)) or m.h(model + 16) > 64: return None
    q = [m.s(verts + 6 * j, 1)[0] for j in m.d[shapes + 8 - m.base:shapes + 10 - m.base]]; DOT = abs(q[0] - q[1]) / pieces[0][1] or 32        # so many units are one dot
    for i in reversed(range(m.h(model + 16))):
        q = faces + 20 * i; flags, n = m.h(q), m.h(q + 8)
        if n >= len(pieces): return None
        at, w, h, table = pieces[n]; c = [m.s(verts + 6 * j, 3) for j in m.d[shapes + 12 * i + 8 - m.base:shapes + 12 * i + 12 - m.base]]
        if at + w * h // 2 > len(pictures): return None
        # corners: left top, right top, right bottom, left bottom of the piece
        ox, oy = c[0][0] / DOT, c[0][1] / DOT; ux, uy = (c[1][0] - c[0][0]) / DOT, (c[1][1] - c[0][1]) / DOT; vx, vy = (c[3][0] - c[0][0]) / DOT, (c[3][1] - c[0][1]) / DOT
        area = ux * vy - uy * vx
        if not area: continue
        xs = [p[0] / DOT for p in c]; ys = [p[1] / DOT for p in c]
        for y in range(int(min(ys) // 1), int(max(ys)) + 1):
            for x in range(int(min(xs) // 1), int(max(xs)) + 1):
                px, py = x + .5 - ox, y + .5 - oy; u, v = (px * vy - py * vx) / area, (ux * py - uy * px) / area
                if not (0 <= u < 1 and 0 <= v < 1): continue
                if flags & 0x10: u = 1 - u - 1e-9
                if flags & 0x20: v = 1 - v - 1e-9
                k = int(v * h) * w + int(u * w); k = pictures[at + k // 2] >> (k & 1) * 4 & 15; e = cluts + 32 * table + 2 * k
                if e + 2 > len(pictures): return None
                k, = struct.unpack_from('<H', pictures, e)
                if k: dots[x, y] = bytes([(s << 3 | s >> 2) for s in (k & 31, k >> 5 & 31, k >> 10 & 31)] + [255])
    return dots

def main():
    if len(sys.argv) < 3: sys.exit(__doc__)
    files = Files(Disc(sys.argv[1])); words = sys.argv[2:]; total = 0
    for line in open(os.path.join(ROOT, 'config', 'creatures.tsv'), encoding='utf-8'):
        if line[0] == '#' or not line.strip(): continue
        name, kind, program, anims = line.rstrip('\n').split('\t')
        if words != ['all'] and not any(w in name for w in words): continue
        found = files.of(program, int(kind))
        if not found: print('%s: no picture file' % name); continue
        path, cluts = found; m = files.program(program)[1]; pictures = files.picture(path); folder = os.path.join(ROOT, 'assets', 'creatures', name); done = 0
        for n, a in enumerate(anims.split(), 1):
            l = [(t, show(m, p, m.w(q) if int(kind) in WALLS else q, pictures, cluts)) for t, p, q in frames(m, int(a, 16)) if m.has(p) and m.has(q)]; l = [(t, d) for t, d in l if d]
            if not l: continue
            x0, y0 = (min(p[i] for _, d in l for p in d) for i in (0, 1)); w, h = (max(p[i] for _, d in l for p in d) + 1 - o for i, o in ((0, x0), (1, y0))); shots = []
            for t, d in l:
                b = bytearray(4 * w * h)
                for (x, y), c in d.items(): k = 4 * ((y - y0) * w + x - x0); b[k:k + 4] = c
                shots.append((b, t * STEP))
            os.makedirs(folder, exist_ok=True); done += 1; gif(os.path.join(folder, 'anim_%02d.gif' % n), w, h, shots)
            png(os.path.join(folder, 'anim_%02d.png' % n), w * len(shots), h, b''.join(b[4 * w * y:4 * w * (y + 1)] for y in range(h) for b, _ in shots))
        total += done; print('%s: %d animations (from %s)' % (name, done, path))
    print('%d animations' % total)
if __name__ == '__main__': main()
