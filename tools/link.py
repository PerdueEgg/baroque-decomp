"""A small linker for the objects CodeWarrior writes.

CodeWarrior's linker places functions one by one, and not in source order. This does the same: every
function and every datum goes where the symbol list says, or, if it is not listed, after the one before it.
"""
import struct, sys

class Obj:
    def __init__(self, path):
        d = open(path, 'rb').read(); self.path = path
        shoff, = struct.unpack_from('<I', d, 32); n, sx = struct.unpack_from('<HH', d, 48)
        sh = [struct.unpack_from('<10I', d, shoff + 40 * i) for i in range(n)]
        st = lambda t, p: d[sh[t][4] + p:d.index(b'\0', sh[t][4] + p)].decode('latin1')
        self.sec = {i: [st(sx, s[0]), bytearray(d[s[4]:s[4] + s[5]]) if s[1] == 1 else bytearray(s[5]), s[1]] for i, s in enumerate(sh)}
        self.sym = []; self.rel = {}
        for s in sh:
            if s[1] == 2:
                for i in range(s[5] // 16):
                    nm, v, z, info, _, x = struct.unpack_from('<IIIBBH', d, s[4] + 16 * i)
                    self.sym.append((st(s[6], nm), v, z, info & 15, info >> 4, x))
        for s in sh:
            if s[1] in (4, 9):
                e = 12 if s[1] == 4 else 8
                for i in range(s[5] // e):
                    r = struct.unpack_from('<IIi' if e == 12 else '<II', d, s[4] + e * i)
                    self.rel.setdefault(s[7], []).append((r[0], r[1] & 255, r[1] >> 8, r[2] if e == 12 else None))

DISC = None     # (bytes, address): the original program; unlisted data (jump tables) goes where its code looks for it

def follow(objs, chunks, where):
    """Finds the address of unlisted data by reading the original instructions that refer to it."""
    img, base = DISC
    spot = {(oi, si, v): c for c in chunks['d'] if c[5] is None for oi, si, v in [c[:3]]}
    for oi, o in enumerate(objs):
        for si, rels in o.rel.items():
            hi = {}
            for off, ty, s, add in sorted(rels):
                n, v, z, t, b, x = o.sym[s]
                if ty not in (5, 6): continue
                c = spot.get((oi, x, v + (add or 0) if t == 3 else v))
                a = next((a + off - v0 for v0, z0, a in where.get((oi, si), []) if v0 <= off < v0 + z0), None)
                if c is None or a is None or not 0 <= a - base <= len(img) - 4: continue
                imm, op = struct.unpack_from('<HH', img, a - base)
                if ty == 5 and op >> 10 == 0x0f: hi[id(c)] = imm
                elif ty == 6 and op >> 10 != 0x0f and id(c) in hi and c[5] is None:
                    at = (hi[id(c)] << 16) + ((imm ^ 0x8000) - 0x8000)
                    if at % 4 == 0 and base <= at < base + len(img) - c[3]: c[5] = at   # else the code differs too much
    # a text in quotes: where the table that holds it points to
    for oi, o in enumerate(objs):
        for si, rels in o.rel.items():
            held = [(v, z, c) for v, z, c in [(c[2], c[3], c[5]) for c in chunks['d'] if c[:2] == [oi, si]] if c is not None]
            for off, ty, s, add in rels if held else []:
                n, v, z, t, b, x = o.sym[s]
                if ty != 2: continue
                if add is None: add, = struct.unpack_from('<i', o.sec[si][1], off)
                c = spot.get((oi, x, v + add if t == 3 else v))
                if c is None or c[4][0] != '@': continue
                a = next((a + off - v0 for v0, z0, a in held if v0 <= off < v0 + z0), None) if c[5] is None else None
                if a is None or not 0 <= a - base <= len(img) - 4: continue
                at, = struct.unpack_from('<I', img, a - base)
                if base <= at < base + len(img) - c[3]: c[5] = at

def link(paths, known, gp, base, pin_data=None):
    """Returns (text, data, {name: (address, size)}, messages).

    pin_data (the address of the data) puts every listed name at its listed address, whatever the sizes:
    for comparing single functions while others are still wrong.
    """
    near = getattr(known, 'near', None)     # the floor files: the same thing has another address in each
    objs = [Obj(p) for p in paths]; msgs = []; found = set(); where = {}; addr = {}; chunks = {'t': [], 'd': []}
    for oi, o in enumerate(objs):
        for si, (name, body, typ) in o.sec.items():
            kind = {'.text': 't', '.data': 'd', '.rodata': 'd', '.rdata': 'd'}.get(name)
            here = sorted((v, z, n, t) for n, v, z, t, b, x in o.sym if x == si and t in (1, 2) and z)
            if not kind:
                if here: msgs.append('%s: %s would hold %s' % (o.path, name, ', '.join(h[2] for h in here)))
                continue
            for v, z, n, t in here: chunks[kind].append([oi, si, v, z, n])
    def place(kind, start):
        at = start
        for c in chunks[kind]: c.append(known.get(c[4]))
        if kind == 'd' and DISC:
            w = {}
            for oi, si, v, z, n, _, a in chunks['t']: w.setdefault((oi, si), []).append((v, z, a))
            follow(objs, chunks, w)
            for c in chunks['d']:
                if c[5] is not None and c[4] not in known: found.add(id(c))
        # unlisted things follow the thing before them
        prev = None
        for c in chunks[kind]:
            if c[5] is None: c[5] = (prev[5] + prev[3] + 3) & ~3 if prev else start
            prev = c
        for c in sorted(chunks[kind], key=lambda c: c[5]):
            at = (at + 3) & ~3
            if pin_data and (c[4] in known or id(c) in found): at = c[5]
            c.append(at); at += c[3]
        return (at + 3) & ~3
    tend = place('t', base)
    if pin_data: tend = pin_data
    dend = place('d', tend)
    for k in chunks:
        for oi, si, v, z, n, _, a in chunks[k]:
            where.setdefault((oi, si), []).append((v, z, a)); addr[n] = (a, z)
    def local(oi, si, off):
        for v, z, a in where.get((oi, si), []):
            if v <= off < v + max(z, 1): return a + off - v
        return None
    def cut(oi, si, off):
        return any(v <= off < v + z and a + off - v >= end.get(a, a + z) for v, z, a in where.get((oi, si), []))
    def value(oi, s, place=0):
        n, v, z, t, b, x = objs[oi].sym[s]
        if near and n in known: return near(known[n], place)
        if 0 < x < 0xff00: return local(oi, x, v)
        if n in addr: return addr[n][0]
        if n in known: return known[n]
        msgs.append('undefined: ' + n); return 0
    img = bytearray(max(dend, max((c[6] + c[3] for k in chunks for c in chunks[k]), default=dend)) - base)
    # a function that is still too long must not spoil the one after it
    end = {}
    if pin_data:
        at = sorted(c[6] for k in chunks for c in chunks[k])
        for i, a in enumerate(at[:-1]):
            if at[i + 1] > a: end[a] = at[i + 1]
    for k in chunks:
        for oi, si, v, z, n, _, a in chunks[k]:
            m = min(z, end.get(a, a + z) - a)
            img[a - base:a - base + m] = objs[oi].sec[si][1][v:v + m]
    for oi, o in enumerate(objs):
        for si, rels in o.rel.items():
            hi = {}
            for ri, (off, ty, s, add) in enumerate(rels):
                a = local(oi, si, off)
                if a is None or cut(oi, si, off): continue
                p = a - base; w, = struct.unpack_from('<I', img, p)
                sec_sym = o.sym[s][3] == 3
                if ty == 4: A = (w & 0x3ffffff) << 2
                elif ty in (5, 6, 7): A = ((w & 0xffff) ^ 0x8000) - 0x8000
                else: A = w - (1 << 32) if w >> 31 else w
                if ty == 5 and add is None:
                    # the high half comes with the low half that follows it
                    lo = next((r[0] for r in rels[ri + 1:] if r[1] == 6 and r[2] == s), None)
                    imm = struct.unpack_from('<H', o.sec[si][1], lo)[0] if lo is not None else 0
                    A = ((w & 0xffff) << 16) + ((imm ^ 0x8000) - 0x8000)
                if add is not None: A = add
                S = local(oi, o.sym[s][5], o.sym[s][1] + (A if ty == 2 else 0)) if sec_sym else value(oi, s, a)
                if sec_sym and ty == 2: A = 0
                if S is None: msgs.append('cannot resolve %s+%#x' % (o.path, off)); continue
                if ty == 2: w = S + A
                elif ty == 4: w = w & 0xfc000000 | (S + A) >> 2 & 0x3ffffff
                elif ty == 5: w = w & 0xffff0000 | (S + A + 0x8000) >> 16 & 0xffff
                elif ty == 6: w = w & 0xffff0000 | (S + A) & 0xffff
                elif ty == 7:
                    x = S + A - gp
                    if not -0x8000 <= x < 0x8000: msgs.append('out of $gp range: ' + o.sym[s][0])
                    w = w & 0xffff0000 | x & 0xffff
                else: msgs.append('relocation type %d' % ty)
                struct.pack_into('<I', img, p, w & 0xffffffff)
    if found:
        # unlisted data whose place is known must also hold the original's bytes
        for k in ('d',):
            for c in chunks[k]:
                oi, si, v, z, n, _, a = c
                if id(c) in found and img[a - base:a - base + z] != DISC[0][a - DISC[1]:a - DISC[1] + z]: msgs.append('table differs: %s at %#x' % (n, a))
    return bytes(img[:tend - base]), bytes(img[tend - base:]), addr, sorted(set(msgs))
