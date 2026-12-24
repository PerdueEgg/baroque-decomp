"""The floor files (BF01.BIN and the rest): 68 programs that share most of their code.

Every one of them is loaded to nearly the same address, and the same creature is found in up to 33 of them, each time
at another address. To give everything an address of its own, file number k (see ORDER) is moved up by
k * 0x50000 + a constant: only the upper halves of addresses change. A function that is the same in several files is
kept once, under the address it has in the first of them.

    overlays.py list            what is in config/overlays.functions.tsv, made again from the disc's files
    overlays.py where 0x8137f7  which file and real address a moved address stands for
"""
import bisect, hashlib, os, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BASE, STEP = 0x81000000, 0x50000
ORDER = ('BF01 BF02 BF03 BF04 BF04C BF05 BF05_0 BF06 BF06_0 BF07 BF07_2 BF08 BF09 BF09_2 BF10 BF10F BF11 BF11F BF12 BF12F '
         'BF13 BF13F BF14 BF14_0 BF15 BF15_0 BF16 BF16_0 BF17 BF17_0 BF18 BF18_0 BF19 BF19_0 BF20 BF20_0 BF21 BF21_2 BF21_3 '
         'BF22 BF22S GROUND GROUND00 GROUND01 GROUND02 GROUND03 GROUND04 GROUND05 GROUND06 GROUND07 LAB MOVIE STEST TRAIN '
         'TRN00 TRN01 TRN02 TRN_00 TRN_01 TRN_02 TRN_03 TRN_04 TRN_05 TRN_06 TRN_07 TRN_08 TRN_09 TURO').split()
low = lambda x: ((x & 0xffff) ^ 0x8000) - 0x8000
target = lambda x: (x & 0x3ffffff) << 2 | 0x80000000
RETURN = 0x03e00008

class Overlay:
    def __init__(self, name):
        d = self.data = open(os.path.join(ROOT, 'retail', name + '.BIN'), 'rb').read(); self.name = name
        _, self.id, self.base, self.size, self.dsize = struct.unpack_from('<4s4I', d, 0)
        self.code = self.base + 0x40; self.end = self.code + self.size
        self.words = struct.unpack_from('<%dI' % (self.size // 4), d, 0x40)
        self.moved = BASE + ORDER.index(name) * STEP + (self.base & 0xffff) - self.base     # what is added to addresses
        self.tables = set(); self.pointed = set()       # jump tables of switches; functions that only data points to
        self._functions()
        w = self.words
        for p in range(0x40 + self.size, len(d) - 3, 4):
            v, = struct.unpack_from('<I', d, p); t = (v - self.code) // 4
            if self.code + 8 <= v < self.end and v % 4 == 0 and p not in self.tables and (w[t - 2] == RETURN or w[t - 2] >> 26 == 2):
                self.pointed.add(t)
        for i, x in enumerate(w):                       # and those that code hands on to others
            if x >> 26 != 9: continue
            for q in range(i - 1, max(-1, i - 9), -1):
                if w[q] >> 26 == 0xf and w[q] >> 16 & 31 == x >> 21 & 31:
                    v = ((w[q] & 0xffff) << 16) + low(x) & 0xffffffff; t = (v - self.code) // 4
                    if self.code + 8 <= v < self.end and v % 4 == 0 and w[t - 2] == RETURN: self.pointed.add(t)
                    break
        self.functions = self._functions()

    def _functions(self):
        w, n, d = self.words, len(self.words), self.data
        known = sorted({(target(x) - self.code) // 4 for x in w if x >> 26 == 3 and self.code <= target(x) < self.end} | self.pointed)
        i = 0; out = []
        while True:
            while i < n and not w[i]: i += 1
            if i >= n: return out
            s = far = i; q = bisect.bisect_right(known, s); limit = known[q] if q < len(known) else n
            while i < limit:
                x = w[i]; op = x >> 26
                if op in (1, 4, 5, 6, 7) or op in (0x11, 0x12) and x >> 21 & 31 == 8: far = max(far, min(i + 1 + low(x), limit - 1))
                elif op == 2:
                    t = (target(x) - self.code) // 4
                    if i + 2 <= t < limit and i + 1 >= far:
                        i += 2; break                   # nothing goes past the jump: the function ends by handing on to a later one
                    if s <= t < limit: far = max(far, t)
                    elif i + 1 >= far: i += 2; break
                elif x == RETURN:
                    if i + 1 >= far: i += 2; break
                elif op == 0 and x & 0x3f == 8:         # a switch: every address in its table is inside the function
                    far = max(far, i + 2); at = self._table(s, i)
                    while at is not None and 0 <= at - self.base < len(d) - 4:
                        v, = struct.unpack_from('<I', d, at - self.base); t = v - self.code
                        if t % 4 or not s * 4 <= t < limit * 4: break
                        self.tables.add(at - self.base); far = max(far, t // 4); at += 4
                i += 1
            out.append((self.code + 4 * s, 4 * (i - s)))

    def _table(self, s, i):
        w = self.words
        for q in range(i - 1, max(s, i - 12), -1):
            if w[q] >> 26 != 0x23: continue
            lo = low(w[q])
            for p in range(q - 1, max(s, q - 12), -1):
                if w[p] >> 26 == 9 and w[p] >> 21 & 31 == w[p] >> 16 & 31 and w[p - 1] >> 26 == 0xf: return ((w[p - 1] & 0xffff) << 16) + low(w[p])
                if w[p] >> 26 == 0xf: return ((w[p] & 0xffff) << 16) + lo
            return None

    def inside(self, a): return self.base <= a < self.base + len(self.data)

    def key(self, at, size):
        """The same for two functions that differ only in where things lie."""
        w = self.words[(at - self.code) // 4:][:size // 4]; out = []; high = {}
        for i, x in enumerate(w):
            op = x >> 26; rs = x >> 21 & 31; rt = x >> 16 & 31
            if op == 3 and target(x) >= self.base: x = 0x0c000000
            elif op == 2: x = 0x08000000 | (target(x) - at) // 4 & 0xffffff
            elif op == 0xf:
                if 0x8010 <= x & 0xffff <= 0x8020: high[rt] = i; x &= ~0xffff
                else: high.pop(rt, None)
            elif op in (8, 9, 13) or op >= 0x20:
                if rs in high: x &= ~0xffff
                if op < 0x20 and rt in high and high[rt] != i: high.pop(rt, None)
            out.append(x)
        return hashlib.md5(struct.pack('<%dI' % len(out), *out)).hexdigest()[:10]

    def refs(self, at, size):
        """What the function mentions inside this file: [(number of the instruction, address)]"""
        a = (at - self.code) // 4; w = self.words; high = {}; out = []; later = {}; dead = False
        outside = lambda t: self.inside(t) and not at <= t < at + size
        for i in range(a, a + size // 4):
            if i in later:
                if dead is True: high = dict(later[i])
                else:
                    for r, v in later[i].items(): high.setdefault(r, v)
                dead = False
            x = w[i]; op = x >> 26; rs = x >> 21 & 31; rt = x >> 16 & 31; rd = x >> 11 & 31
            if op in (2, 3) and (op == 3 and self.inside(target(x)) or outside(target(x))): out.append((i - a, target(x)))
            if op == 0xf: high[rt] = (x & 0xffff) << 16; continue
            if (op in (8, 9, 13) or op >= 0x20) and rs in high:
                t = high[rs] | x & 0xffff if op == 13 else high[rs] + low(x)
                if outside(t): out.append((i - a, t))
            if op in (1, 4, 5, 6, 7) and low(x) > 0: later.setdefault(i + 1 + low(x), {}).update(high)
            gone = None
            if op == 0:
                if x & 63 in (0x20, 0x21) and (rs in high) != (rt in high):
                    high[rd] = high[rs] if rs in high else high[rt]; continue
                gone = rd
            elif 8 <= op <= 14 or 0x20 <= op <= 0x26 or op == 0x12 and rs in (0, 2): gone = rt
            if gone: high.pop(gone, None)
            if op == 2 or x == RETURN or op == 4 and rs == rt == 0:
                if op == 2 and at <= target(x) < at + size: later.setdefault((target(x) - self.code) // 4, {}).update(high)
                dead = 'next'
            elif dead == 'next': dead = True; high = {}
        return out

    def moved_code(self):
        """The code with every address inside this file moved up."""
        w = list(self.words); n = len(w); dl = self.moved
        for at, size in self.functions:
            a = (at - self.code) // 4; z = a + size // 4; high = {}; uses = {}; later = {}; dead = False
            for i in range(a, z):
                if i in later:
                    if dead is True: high = dict(later[i])
                    else:
                        for r, v in later[i].items(): high.setdefault(r, v)
                    dead = False
                x = self.words[i]; op = x >> 26; rs = x >> 21 & 31; rt = x >> 16 & 31; rd = x >> 11 & 31
                if op == 0xf:
                    high[rt] = i; uses.setdefault(i, set())
                    # taken along from the place that the branch before it goes to: used only there
                    b = self.words[i - 1] if i > a else 0; k = i + low(b) if b >> 26 in (1, 4, 5, 6, 7) else 0
                    for y in self.words[k:min(k + 4, z)] if a < k < z else ():
                        if (y >> 26 in (8, 9) or y >> 26 >= 0x20) and y >> 21 & 31 == rt: uses[i].add(((x & 0xffff) << 16) + low(y)); break
                    continue
                if (op in (8, 9, 13) or op >= 0x20) and rs in high:
                    h = (self.words[high[rs]] & 0xffff) << 16; uses[high[rs]].add(h | x & 0xffff if op == 13 else h + low(x))
                if op in (1, 4, 5, 6, 7) and low(x) > 0: later.setdefault(i + 1 + low(x), {}).update(high)
                gone = None
                if op == 0:
                    if x & 63 in (0x20, 0x21) and (rs in high) != (rt in high):
                        high[rd] = high[rs] if rs in high else high[rt]; continue
                    gone = rd
                elif 8 <= op <= 14 or 0x20 <= op <= 0x26 or op == 0x12 and rs in (0, 2): gone = rt
                if gone: high.pop(gone, None)
                if op == 2 or x == RETURN or op == 4 and rs == rt == 0:
                    if op == 2 and a <= (target(x) - self.code) // 4 < z: later.setdefault((target(x) - self.code) // 4, {}).update(high)
                    dead = 'next'
                elif dead == 'next': dead = True; high = {}
            for i, t in uses.items():
                v = (self.words[i] & 0xffff) << 16
                if 0x800c0000 <= v <= 0x80200000 and (any(map(self.inside, t)) if t else self.inside(v)): w[i] += dl >> 16
        for i, x in enumerate(self.words):
            if x >> 26 in (2, 3) and self.inside(target(x)): w[i] = x & 0xfc000000 | target(x) + dl >> 2 & 0x3ffffff
        return struct.pack('<%dI' % n, *w)

    def moved_data(self):
        b = bytearray(self.data[0x40 + self.size:])
        for p in range(0, len(b) - 3, 4):
            v, = struct.unpack_from('<I', b, p)
            if self.inside(v): struct.pack_into('<I', b, p, v + self.moved)
        return bytes(b)

class World:
    """All of them together.

    image: every file at its moved address, from BASE on
    functions: {moved address of the first copy: (size, [(file, real address) of every copy])}
    """
    def __init__(self):
        img = bytearray(); first = {}; self.functions = {}; self.home = {}; self.files = [Overlay(n) for n in ORDER]
        for o in self.files:
            at = o.base + o.moved - BASE; img += bytes(at - len(img)) + o.data[:0x40] + o.moved_code() + o.moved_data()
            for a, z in o.functions:
                v = first.setdefault(o.key(a, z), a + o.moved); self.home[a + o.moved] = v
                self.functions.setdefault(v, (z, []))[1].append((o.name, a))
        self.image = bytes(img); self.found = {}

    def near(self, a, place):
        """Address a as the file that holds place has it: code and data that files share lie elsewhere in each."""
        j, k = (a - BASE) // STEP, (place - BASE) // STEP
        if a < BASE or place < BASE or j == k: return a
        if a in self.home: return self._near(a, j, k, place)      # a file may hold two copies: the nearer one
        if (a, k) not in self.found: self.found[a, k] = self._near(a, j, k, place)
        return self.found[a, k]

    def _near(self, a, j, k, place):
        there = self.files[k]; here = self.files[j]
        if a in self.home:
            c = [x for n, x in self.functions[self.home[a]][1] if n == ORDER[k]]
            if c: return min(c, key=lambda x: abs(x + there.moved - place)) + there.moved
        votes = {}
        for z, c in self.functions.values():
            m = [x for n, x in c if n == ORDER[j]]; t = [x for n, x in c if n == ORDER[k]]
            if len(m) != 1 or len(t) != 1: continue
            for (_, p), (_, q) in zip(here.refs(m[0], z), there.refs(t[0], z)):
                if p == a - here.moved: votes[q] = votes.get(q, 0) + z
        return max(votes, key=votes.get) + there.moved if votes else a

def real(a):
    k = (a - BASE) // STEP; o = Overlay(ORDER[k]); return o.name, a - o.moved

if __name__ == '__main__':
    if sys.argv[1:2] == ['where']: print('%s %#x' % real(int(sys.argv[2], 16)))
    elif sys.argv[1:2] == ['list']:
        p = os.path.join(ROOT, 'config', 'overlays.functions.tsv'); f = World().functions
        with open(p, 'w', newline='\n') as t:
            t.write('# moved address, size, and where the function really is: file and address of each copy\n')
            for v, (z, c) in sorted(f.items()): t.write('%#x\t%d\t%s\n' % (v, z, ' '.join('%s:%x' % x for x in c)))
        print('%d different functions in %d places' % (len(f), sum(len(c) for _, c in f.values())))
    else: sys.exit(__doc__)
