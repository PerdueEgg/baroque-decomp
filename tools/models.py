#!/usr/bin/env python3
"""Takes the rooms of the floors out of the disc as 3D models (.glb: Blender, Windows 3D Viewer), and their pictures (.png).

    models.py "Baroque - Yuganda Mousou (Japan) (Track 1).bin" BF04 BF12      these floors, into assets/
    models.py "..." all                                                      every floor

Nothing of the game is in the project itself: this reads it from the disc each time. For each floor: every room put together, all
the pieces that the rooms are made of side by side (pieces.glb), and the pictures.
"""
import json, math, os, struct, sys, zlib
from disc import Disc
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
MAIN = 0x80010000; FLOOR_FILES, FILE_NAMES = 0x800627f4, 0x80060d58       # g_floor_files, g_file_names

class Bytes:
    def __init__(self, data, base): self.d, self.base = data, base
    def w(self, a): return struct.unpack_from('<I', self.d, a - self.base)[0]
    def h(self, a): return struct.unpack_from('<H', self.d, a - self.base)[0]
    def b(self, a): return self.d[a - self.base]
    def s(self, a, n): return struct.unpack_from('<%dh' % n, self.d, a - self.base)
    def has(self, a): return self.base <= a < self.base + len(self.d) - 3
    def text(self, a): i = a - self.base; return self.d[i:self.d.index(b'\0', i)].decode('ascii')

def png(path, w, h, rgba):
    def part(k, d): return struct.pack('>I', len(d)) + k + d + struct.pack('>I', zlib.crc32(k + d))
    raw = b''.join(b'\0' + rgba[y * w * 4:(y + 1) * w * 4] for y in range(h))
    data = b'\x89PNG\r\n\x1a\n' + part(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 6, 0, 0, 0)) + part(b'IDAT', zlib.compress(raw, 9)) + part(b'IEND', b'')
    if path: open(path, 'wb').write(data)
    return data

def turned(x, y, z):
    """matrix_rotation of src/main/math3d.c; 4096 = once around"""
    a = [v * math.tau / 4096 for v in (x, y, z)]; (sx, sy, sz), (cx, cy, cz) = map(math.sin, a), map(math.cos, a)
    return ((sx * sy * sz + cy * cz, sx * sy * cz - cy * sz, cx * sy), (cx * sz, cx * cz, -sx), (sx * cy * sz - sy * cz, sx * cy * cz + sy * sz, cx * cy))

class Floor:
    def __init__(self, disc, name):
        self.name = name; path = next(p for p in disc.files if p.split('/')[-1] == name + '.BIN'); data = disc.read(path)
        base, code = struct.unpack_from('<2I', data, 8); self.m = m = Bytes(data, base); lo = base + 0x40 + code
        inside = lambda a: lo <= a < base + len(data) - 3
        for a in range(lo, base + len(data) - 72, 4):          # FloorData (include/globals.h)
            v = [m.w(a + 4 * i) for i in range(18)]
            if base + 0x40 <= v[9] < lo and v[1] < 0x200 and 0 < v[3] < 0x100 and inside(v[2]) and all(map(inside, v[4:9])) and inside(m.w(v[8])) and m.w(v[8] + 4) < 64: break
        else: sys.exit('%s has no rooms' % name)
        self.v = v
        # which file its pictures are in: the list of files that are loaded with it
        main = Bytes(disc.read('SLPM_863.41')[0x800:], MAIN); names = [main.text(main.w(FILE_NAMES + 4 * i))[1:].split(';')[0].replace('\\', '/') for i in range(266)]
        for i in range(65):
            a = main.w(FLOOR_FILES + 4 * i); l = []
            while main.h(a) != 0xffff: l.append(names[main.h(a)]); a += 8
            if path in l: self.file = next(x for x in l if x.startswith('MAP/')); break
        else: sys.exit('%s is in no list of files' % name)
        self.pictures = disc.read(self.file); self.used = {}

    def color(self, table, n):
        v, = struct.unpack_from('<H', self.pictures, self.v[0] + 32 * table + 2 * n)
        return bytes((0, 0, 0, 0)) if v == 0 else bytes([(c << 3 | c >> 2) for c in (v & 31, v >> 5 & 31, v >> 10 & 31)] + [255])

    def picture(self, image, table):
        """width, height, dots of one of its pictures in the colors of one of its color tables; 16 colors, two dots a byte"""
        if (image, table) not in self.used:
            a = self.v[2] + 8 * image; at, w, h = self.m.w(a), self.m.b(a + 4), self.m.b(a + 5); c = [self.color(table, n) for n in range(16)]
            self.used[image, table] = w, h, b''.join(c[self.pictures[at + (y * w + x) // 2] >> (x & 1) * 4 & 15] for y in range(h) for x in range(w))
        return self.used[image, table]

    def parts(self, models, n):
        """the parts of piece n: (model, place, turn)"""
        a = models + 8 * n; p = self.m.w(a)
        return [(self.m.w(q), self.m.s(q + 4, 3), self.m.s(q + 10, 3)) for q in range(p, p + 16 * self.m.b(a + 4), 16)] if p else []

    def count(self, models):
        n = 0
        while self.m.w(models + 8 * n): n += 1
        return n

class Glb:
    """One model: faces are collected for each picture, then written as a glTF 2.0 file."""
    def __init__(self, floor): self.floor, self.faces = floor, {}

    def add(self, models, n, x, z, way):
        """puts piece n at x, z (in squares), turned by way quarters"""
        f, m = self.floor, self.floor.m; whole = turned(0, way * 1024, 0)
        for model, place, turn in f.parts(models, n):
            own = turned(*turn); verts, shapes, faces, shades = m.w(model + 4), m.w(model + 12), m.w(model + 20), m.w(model + 24)
            def world(i):
                p = [v / 64 for v in m.s(verts + 6 * i, 3)]
                p = [sum(own[r][c] * p[c] for c in range(3)) + place[r] for r in range(3)]
                p = [sum(whole[r][c] * p[c] for c in range(3)) for r in range(3)]
                return p[0] / 128 + x, -p[1] / 128, -p[2] / 128 + z
            for i in range(m.h(model + 16)):
                q = faces + 20 * i; flags, mode, table, image = m.h(q), m.h(q + 2), m.w(q + 4) & 0x7fffffff, m.h(q + 8)
                l, r, t, b = 0, 1, 0, 1
                if flags & 0x10: l, r = r, l
                if flags & 0x20: t, b = b, t
                corners = [world(c) for c in m.d[shapes + 12 * i + 8 - m.base:shapes + 12 * i + 12 - m.base]]
                c = m.w(shades + 4 * i) if shades and m.has(shades) else 0
                c = [m.w(c + 4 * j) for j in range(4)] if c and m.has(c) else [0x808080] * 4
                c = [tuple(min(1, (v >> s & 255) / 128) ** 2.2 for s in (0, 8, 16)) for v in c]
                self.faces.setdefault((image, table, mode & 7 in (1, 3, 6, 7)), []).append((corners, ((l, t), (r, t), (r, b), (l, b)), c))

    def write(self, path):
        g = dict(asset={'version': '2.0', 'generator': 'Baroque decompilation, tools/models.py'}, scene=0, scenes=[{'nodes': [0]}], nodes=[{'mesh': 0}],
                 meshes=[{'primitives': []}], materials=[], textures=[], images=[], samplers=[{'magFilter': 9728, 'minFilter': 9728, 'wrapS': 33071, 'wrapT': 33071}],
                 accessors=[], bufferViews=[], buffers=[], extensionsUsed=['KHR_materials_unlit'])
        out = bytearray()
        def view(d):
            while len(out) % 4: out.append(0)
            g['bufferViews'].append({'buffer': 0, 'byteOffset': len(out), 'byteLength': len(d)}); out.extend(d); return len(g['bufferViews']) - 1
        def numbers(l, kind, n, how='f', ct=5126):
            flat = [x for v in l for x in v] if n > 1 else l
            a = {'bufferView': view(struct.pack('<%d%s' % (len(flat), how), *flat)), 'componentType': ct, 'count': len(l), 'type': kind}
            if kind == 'VEC3' and l is pos: a.update(min=[min(v[i] for v in l) for i in range(3)], max=[max(v[i] for v in l) for i in range(3)])
            g['accessors'].append(a); return len(g['accessors']) - 1
        for (image, table, light), faces in sorted(self.faces.items()):
            pos = []; uv = []; col = []; idx = []
            for c, t, k in faces:
                n = len(pos); pos += c; uv += t; col += k; idx += [n, n + 1, n + 2, n, n + 2, n + 3]
            w, h, dots = self.floor.picture(image, table); k = len(g['materials'])
            g['images'].append({'bufferView': view(png(None, w, h, dots)), 'mimeType': 'image/png'}); g['textures'].append({'sampler': 0, 'source': k})
            mat = {'name': 'picture %d colors %d' % (image, table), 'pbrMetallicRoughness': {'baseColorTexture': {'index': k}, 'metallicFactor': 0, 'roughnessFactor': 1},
                   'alphaMode': 'MASK', 'doubleSided': True, 'extensions': {'KHR_materials_unlit': {}}}
            if light: mat['alphaMode'] = 'BLEND'; mat['pbrMetallicRoughness']['baseColorFactor'] = [1, 1, 1, 0.5]
            g['materials'].append(mat)
            g['meshes'][0]['primitives'].append({'attributes': {'POSITION': numbers(pos, 'VEC3', 3), 'TEXCOORD_0': numbers(uv, 'VEC2', 2), 'COLOR_0': numbers(col, 'VEC3', 3)},
                                                 'indices': numbers(idx, 'SCALAR', 1, 'I', 5125), 'material': k})
        while len(out) % 4: out.append(0)
        g['buffers'] = [{'byteLength': len(out)}]; j = json.dumps(g, separators=(',', ':')).encode(); j += b' ' * (-len(j) % 4)
        open(path, 'wb').write(struct.pack('<4s2I', b'glTF', 2, 28 + len(j) + len(out)) + struct.pack('<I4s', len(j), b'JSON') + j + struct.pack('<I4s', len(out), b'BIN\0') + out)

def rooms(f, folder):
    m, squares, walls = f.m, f.v[4], f.v[5]; r, n = m.w(f.v[8]), m.w(f.v[8] + 4) & 0xffff; have, have_walls = f.count(squares), f.count(walls)
    for i in range(n):
        a = r + 36 * i; shape, looks, things = m.w(a + 4), m.w(a + 8), m.w(a + 28); x0, y0, w, h = (m.b(shape + j) for j in range(4)); g = Glb(f)
        for k in range(w * h):
            what = m.b(shape + 4 + k); way = m.b(looks + k // 4) >> 6 - k % 4 * 2 & 3 if looks else 0       # the highest two bits first
            if what < have: g.add(squares, what, k % w, k // w, way)
            elif 0xec <= what < min(255, 0xec + have_walls):      # 255 = nothing here
                g.add(walls, what - 0xec, k % w, k // w, 0)
        if g.faces: g.write(os.path.join(folder, 'room_%02d.glb' % i))
    g = Glb(f)
    for k in range(have): g.add(squares, k, k % 12 * 1.5, k // 12 * 1.5, 0)
    for k in range(have_walls): g.add(walls, k, k % 12 * 1.5, (k // 12 + have // 12 + 2) * 1.5, 0)
    g.write(os.path.join(folder, 'pieces.glb')); return n, have + have_walls

def main():
    if len(sys.argv) < 3: sys.exit(__doc__)
    disc = Disc(sys.argv[1]); names = [x.upper() for x in sys.argv[2:]]
    every = sorted({p.split('/')[-1][:-4] for p in disc.files if p.startswith('BIN') and p.endswith('.BIN')} - {'GAME', 'MOVIE', 'BRIGHT', 'STEST', 'TRAIN'})
    for name in every if names == ['ALL'] else names:
        f = Floor(disc, name); folder = os.path.join(ROOT, 'assets', name); os.makedirs(os.path.join(folder, 'pictures'), exist_ok=True)
        n, k = rooms(f, folder)
        for (image, table), (w, h, dots) in sorted(f.used.items()): png(os.path.join(folder, 'pictures', 'picture_%03d_colors_%02d.png' % (image, table)), w, h, dots)
        print('%s: %d rooms, %d pieces, %d pictures (from %s)' % (name, n, k, len(f.used), f.file))
if __name__ == '__main__': main()
