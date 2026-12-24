#!/usr/bin/env python3
"""Builds a Baroque (PS1) code file from C and compares it with the one on the disc.

    build.py bright            build BRIGHT.BIN and compare the whole file
    build.py bright --report   also list every function that differs
    build.py bright --diff NAME   show the differences in one function
    build.py game              the same for GAME.BIN
    build.py overlays          the same for the 68 floor files, where each different function is checked once
    build.py main              check the finished functions of the main program, and show how far it is
"""
import glob, argparse, difflib, hashlib, os, re, struct, subprocess, sys, tomllib  # Python 3.11 or newer
import link as linker, overlays
from link import link, Obj
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CC_DIR = os.environ.get('BAROQUE_CC', os.path.join(ROOT, 'toolchain'))
CROSS = os.environ.get('CROSS', 'mipsel-linux-gnu-')

def sh(*a, **k):
    r = subprocess.run(a, capture_output=True, text=True, errors='replace', **k)
    if r.returncode: sys.exit('%s\n%s%s' % (' '.join(a), r.stdout, r.stderr))
    return r.stdout

class Names(dict):
    """The symbol list; a name like func_8002bf14 or D_80068e10 carries its own address."""
    def __missing__(self, k):
        m = re.match(r'(?:func|D|D8|D16|D32)_(8[0-9a-f]{7})$', k)
        if not m: raise KeyError(k)
        return int(m[1], 16)
    def get(self, k, d=None):
        try: return self[k]
        except KeyError: return d
    def __contains__(self, k): return self.get(k) is not None

def symbols(path):
    out = Names()
    for line in open(path, encoding='utf-8'):
        m = re.match(r'\s*(\w+)\s*=\s*(0x[0-9a-fA-F]+)', line)
        if not m: continue
        if out.get(m[1], int(m[2], 16)) != int(m[2], 16): sys.exit('%s: two addresses for %s' % (path, m[1]))
        out[m[1]] = int(m[2], 16)
    return out

def compile_c(src, obj, flags):
    env = dict(os.environ, WINEDEBUG='-all', MWCC_MIPS_VERSION='40')
    if os.path.exists(obj): os.remove(obj)
    exe = os.path.join(CC_DIR, 'mwccwrap.exe')
    if not os.path.exists(exe): sys.exit('no compiler in %s (see docs/toolchain.md)' % CC_DIR)
    run, drive = ([exe], '') if os.name == 'nt' else (['wine', exe], 'Z:')
    a = [*run, '-dll', 'cc_mips_40.dll', *flags, '-lang', 'c',
         '-I', drive + os.path.join(ROOT, 'include'), '-o', drive + obj, drive + src]
    r = subprocess.run(a, cwd=CC_DIR, env=env, capture_output=True, text=True, errors='replace')
    msg = '\n'.join(l for l in (r.stdout + r.stderr).splitlines() if 'ld.so' not in l and 'MWCIncludes' not in l and l.strip())
    if not os.path.exists(obj): sys.exit('compile failed: %s\n%s' % (src, msg))
    if msg: print(msg)

def disasm(data, base):
    p = os.path.join(ROOT, 'build', 'tmp.bin'); open(p, 'wb').write(data)
    o = sh(CROSS + 'objdump', '-D', '-z', '-b', 'binary', '-m', 'mips:3000', '-M', 'no-aliases,reg-names=32',
           '--adjust-vma=%#x' % base, p)
    return [re.sub(r'^\s*(\w+):\s+\w+\s+', '', l).strip() for l in o.splitlines() if re.match(r'^\s*[0-9a-f]+:\s', l)]

def differences(want, got, addr):
    x, y = disasm(want, addr), disasm(got, addr)
    n = sum(1 for t in difflib.SequenceMatcher(None, x, y, False).get_opcodes() if t[0] != 'equal')
    return x, y, '%d/%d instructions, %d differing spots' % (len(y), len(x), n)

def program(a, cfg, retail, bd):
    """A program that is only partly in C: each function is compared on its own."""
    names = {}
    for n in ('main', 'game', 'overlays', 'scripts', 'floors') if a.image == 'overlays' else ('game', 'main') if a.image == 'main' else ('main', a.image): names.update(symbols(os.path.join(ROOT, 'config', n + '.symbols')))
    names = Names(names); size = {}; copies = {}
    skip = cfg.get('header', 0x800); scratch = cfg['load'] + 0xf0000 & ~0xffff   # an address after the program
    if a.image == 'overlays':
        world = overlays.World(); retail = world.image; names.near = world.near; scratch = cfg['load'] + len(retail) + 0xffff & ~0xffff
        size = {v: z for v, (z, _) in world.functions.items()}; copies = {v: len(c) for v, (_, c) in world.functions.items()}
        for line in open(os.path.join(ROOT, 'config', 'overlays.sdk.tsv'), encoding='utf-8'):      # Sony's own
            if line[:2] == '0x': v = int(line.split()[0], 16); size.pop(v, None); copies.pop(v, None)
    else:
      for line in open(os.path.join(ROOT, 'config', a.image + '.functions.tsv'), encoding='utf-8'):
          if line[:2] == '0x': v, n = line.split(); size[int(v, 16)] = int(n)
    good = {}; bad = 0; linker.DISC = (retail[skip:], cfg['load'])
    lo, hi = cfg.get('data', (0, 0)); have = bytearray(hi - lo)   # which bytes of the tables are done
    units = []; tab = [0, 0, 0]
    for u in cfg['units']:
        if '*' not in u['source']: units.append(u); continue
        units += [dict(u, source='/'.join(('src', os.path.basename(os.path.dirname(f)), os.path.basename(f)))) for f in sorted(glob.glob(os.path.join(ROOT, u['source'])))]
    for u in units:
        sub = os.path.join(bd, ('floor_data' if 'floor_data' in u['source'] else 'data') if u.get('data') else ''); os.makedirs(sub, exist_ok=True)
        o = os.path.join(sub, os.path.basename(u['source'])[:-2] + '.o')
        compile_c(os.path.join(ROOT, u['source']), o, u.get('flags', cfg['flags']))
        text, _, addr, msgs = link([o], names, cfg['gp'], cfg['load'], scratch)
        for m in msgs[:20]: print('link: ' + m)
        ok = total = tables = 0
        if u.get('data'):               # nothing but tables: every one must be the same as on the disc
            for k, (v, z) in sorted(addr.items(), key=lambda t: t[1]):
                if k[0] == '@' or not z: continue
                tab[0] += 1
                if k not in names: print('  %s: no address for this table' % k); bad += 1
                elif text[v - cfg['load']:][:z] == retail[v - cfg['load'] + skip:][:z]: tab[1] += 1; tab[2] += z
                else: bad += 1; print('  %s: differs from the disc' % k)
            continue
        for k, (v, z) in sorted(addr.items(), key=lambda t: t[1]):
            if lo <= v < hi and z:      # a table, or the jump table of a switch
                if text[v - cfg['load']:][:z] == retail[v - cfg['load'] + skip:][:z]: have[v - lo:v - lo + z] = b'\1' * z
                elif k[0] != '@': bad += 1; print('  %s: differs from the disc' % k)
                if k[0] != '@': tables += 1
                continue
            if v >= scratch or k[0] == '@' or k == 'code_before': continue
            total += 1
            if k not in names or v not in size: print('  %s: no such function on the disc' % k); bad += 1; continue
            want = retail[v - cfg['load'] + skip:][:size[v]]; got = text[v - cfg['load']:][:z]
            if got == want: ok += 1; good[v] = k; continue
            bad += 1; x, y, how = differences(want, got, v)
            print('  %-24s differs: %s' % (k, how))
            if a.diff == k: print('\n'.join(difflib.unified_diff(x, y, 'disc', 'ours', lineterm='', n=3)))
        if tables: print('%-24s %d tables' % (u['source'], tables))
        else: print('%-24s %d of %d functions match' % (u['source'], ok, total))
    done = sum(size[v] for v in good); full = sum(size.values())
    print('%s: %d of %d game functions done (%.1f%% of the code)' % (cfg['file'], len(good), len(size), 100 * done / full))
    if tab[0]: print('scripts, texts and animations: %d of %d tables match, %d bytes' % (tab[1], tab[0], tab[2]))
    if copies: print('counting every copy: %d of %d' % (sum(copies[v] for v in good), sum(copies.values())))
    if hi:
        raw = retail[lo - cfg['load'] + skip:hi - cfg['load'] + skip]
        for a_, b_ in cfg.get('data_sony', []): have[a_ - lo:b_ - lo] = b'\2' * (b_ - a_)      # Sony's own tables
        left = [i for i in range(hi - lo) if not have[i] and not (raw[i] == 0 and any(have[max(0, i - 3):i]))]
        full = hi - lo - have.count(2)
        print('data: %d of %d bytes done%s' % (full - len(left), full, ', the first other one at %#x' % (lo + left[0]) if left else ''))
    sys.exit(1 if bad else 0)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('image'); ap.add_argument('--report', action='store_true'); ap.add_argument('--diff')
    a = ap.parse_args()
    cfg = tomllib.load(open(os.path.join(ROOT, 'config', 'images.toml'), 'rb'))[a.image]
    bd = os.path.join(ROOT, 'build', a.image); os.makedirs(bd, exist_ok=True)
    if a.image == 'overlays': program(a, cfg, None, bd)
    path = os.path.join(ROOT, 'retail', cfg['file'])
    if not os.path.exists(path): sys.exit('retail/%s is missing: run tools/extract.py first' % cfg['file'])
    retail = open(path, 'rb').read()
    if hashlib.sha256(retail).hexdigest() != cfg['sha256']: sys.exit('retail/%s is not the expected file' % cfg['file'])
    if cfg.get('kind') == 'program': program(a, cfg, retail, bd)
    objs = []
    for u in cfg['units']:
        o = os.path.join(bd, os.path.basename(u['source'])[:-2] + '.o')
        compile_c(os.path.join(ROOT, u['source']), o, u.get('flags', cfg['flags'])); objs.append(o)
    names = symbols(os.path.join(ROOT, 'config', a.image + '.symbols'))
    ext = symbols(os.path.join(ROOT, 'config', 'main.symbols'))
    # an overlay may have its own thing of the same name as one in the main program
    for o in objs:
        for n, v, z, t, b, x in Obj(o).sym:
            if x and x < 0xff00: ext.pop(n, None)
    base = cfg['load'] + 0x40
    text, data, addr, msgs = link(objs, Names({**ext, **names}), cfg['gp'], base)
    for m in msgs[:20]: print('link: ' + m)
    head = struct.pack('<4s7I32s', b'MWo1', cfg['id'], cfg['load'], len(text), len(data), 0, 0, 0, cfg['name'].encode())
    out = head + text + data + b'\0' * 4   # the linker ends every overlay with one zero word
    open(os.path.join(bd, cfg['file']), 'wb').write(out)
    # function by function, each at its own address
    text, _, addr, _ = link(objs, Names({**ext, **names}), cfg['gp'], base, base + struct.unpack_from('<I', retail, 12)[0])
    fn = {k: v for k, v in addr.items() if k in names}
    tend = base + struct.unpack_from('<I', retail, 12)[0]
    code = sorted((v, k) for k, v in names.items() if base <= v < tend)
    good = 0; bad = []
    for i, (v, k) in enumerate(code):
        want = retail[v - cfg['load']:(code[i + 1][0] if i + 1 < len(code) else tend) - cfg['load']]
        if k not in fn: bad.append((k, 'missing')); continue
        av, sz = fn[k]; got = text[av - base:av - base + sz]
        if got == want: good += 1; continue
        if a.diff != k and not a.report: bad.append((k, '')); continue
        x, y = disasm(want, v), disasm(got, v)
        n = sum(1 for t in difflib.SequenceMatcher(None, x, y, False).get_opcodes() if t[0] != 'equal')
        bad.append((k, '%d/%d instructions, %d differing spots' % (len(y), len(x), n)))
        if a.diff == k: print('\n'.join(difflib.unified_diff(x, y, 'disc', 'ours', lineterm='', n=3)))
    print('%s: %d of %d functions match' % (cfg['file'], good, len(code)))
    if a.report:
        for b in bad: print('  %-22s %s' % b)
    dv = tend - cfg['load']; rd = retail[dv:len(retail) - 4]
    if data == rd: print('data: all %d bytes match' % len(rd))
    else: print('data: %d bytes, disc has %d; first difference at %s' % (len(data), len(rd),
        next((hex(tend + i) for i in range(min(len(data), len(rd))) if data[i] != rd[i]), 'the end')))
    same = out == retail
    print('SHA-256 %s' % hashlib.sha256(out).hexdigest()); print('WHOLE FILE: ' + ('IDENTICAL' if same else 'different'))
    sys.exit(0 if same else 1)
main()
