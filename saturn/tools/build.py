#!/usr/bin/env python3
"""build.py [part of a name] [-v]: compiles the Saturn functions and compares them with the disc's, byte for byte.

Needs: retail/*.BIN (tools/extract.py), the compiler (SATURN_CC1, or toolchain/cc1) and GNU binutils for sh-elf in the path. See README.md.
config/NAME.txt lists for src/NAME.c in which program file its functions are, and where. config/symbols.txt: where everything else is."""
import os, re, struct, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'tools'))
from disc import unpack

CC1 = os.environ.get('SATURN_CC1', os.path.join(HERE, 'toolchain', 'cc1'))
FLAGS = ['-quiet', '-O2', '-m2']
BASE = {'AAA': 0x06004000, 'BRQ': 0x06058000, 'CPK': 0x06058000, 'BRIGHT': 0x06058000}
FLOOR = 0x060b8000


def program(name):
    data = open(os.path.join(HERE, 'retail', name + '.BIN'), 'rb').read()
    return (data, BASE[name]) if name in BASE else (unpack(data + b'\0'), FLOOR)


def table(path):
    for line in open(path):
        line = line.split('#')[0].strip()
        if line:
            name, value = line.split('=')
            yield name.strip(), value.strip()


def run(*command, **more):
    return subprocess.run(command, capture_output=True, text=True, **more)


def functions(unit, symbols, folder):
    """name, what the disc has, what we have"""
    places, where = {}, None
    for name, value in table(os.path.join(HERE, 'config', unit + '.txt')):
        if name == 'file':
            where = value
        else:
            places[name] = int(value, 16)
    data, base = program(where)
    source = os.path.join(HERE, 'src', unit + '.c')
    text = run('cpp', '-P', '-I', os.path.join(HERE, 'include'), source).stdout
    done = run(CC1, *FLAGS, input=text)
    if done.returncode:
        sys.exit(unit + ': ' + done.stderr)
    code = done.stdout
    # one function at a time, each at its place, so that one that differs does not move the others
    parts = re.split(r'(?m)^(?=\t\.align 2\n(?:\t\.align 2\n)?\t\.global\t_\w+\n_\w+:)', code)
    known = dict(symbols, **places)
    for part in parts[1:]:
        name = re.search(r'\.global\t_(\w+)', part)[1]
        if name not in places:
            continue
        s, o, elf, out = (os.path.join(folder, 'x.' + e) for e in ('s', 'o', 'elf', 'bin'))
        open(s, 'w').write('\t.text\n' + part)
        done = run('sh-elf-as', '-o', o, s)
        if done.returncode:
            sys.exit(name + ': ' + done.stderr)
        wants = [u.split()[-1] for u in run('sh-elf-nm', '-u', o).stdout.split('\n') if u.strip()]
        for w in wants:
            if w[1:] not in known:
                sys.exit('%s: where is %s? (config/symbols.txt)' % (name, w[1:]))
        run('sh-elf-ld', '-Ttext', hex(places[name]), '-e', '0', '-o', elf, o, *['--defsym=%s=%#x' % (w, known[w[1:]]) for w in wants])
        run('sh-elf-objcopy', '-O', 'binary', '-j', '.text', elf, out)
        ours = open(out, 'rb').read()
        at = places[name] - base
        yield name, data[at:at + len(ours)], ours


def main():
    only = [a for a in sys.argv[1:] if a != '-v']
    symbols = {n: int(v, 16) for n, v in table(os.path.join(HERE, 'config', 'symbols.txt'))}
    good = count = size = 0
    with tempfile.TemporaryDirectory() as folder:
        for unit in sorted(f[:-4] for f in os.listdir(os.path.join(HERE, 'config')) if f != 'symbols.txt'):
            if only and not any(o in unit for o in only):
                continue
            bad = []
            for name, disc, ours in functions(unit, symbols, folder):
                count += 1
                # the last word may be filled up with "nop"
                same = disc == ours or (ours[-2:] == b'\0\x09' and disc[:-2] == ours[:-2])
                if same:
                    good += 1
                    size += len(ours)
                else:
                    off = sum(a != b for a, b in zip(disc, ours))
                    bad.append('%s (%d of %d bytes)' % (name, off, len(ours)))
                    if '-v' in sys.argv:
                        for t, d in (('disc', disc), ('ours', ours)):
                            p = os.path.join(folder, t)
                            open(p, 'wb').write(d)
                            print('----', t, name)
                            print(run('sh-elf-objdump', '-D', '-z', '-b', 'binary', '-m', 'sh2', '-EB', p).stdout)
            print('%-24s %s' % (unit, 'all the same' if not bad else 'differ: ' + ', '.join(bad)))
    print('%d of %d functions are the same as on the disc (%d bytes)' % (good, count, size))


if __name__ == '__main__':
    main()
