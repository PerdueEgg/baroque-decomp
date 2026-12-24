# build.sh host.c out.exe units... : the units' functions plus the host; every other name gets its address in the console
set -e
H=$1; O=$2; shift 2; Q=..; mkdir -p o; rm -f o/*
F="-std=gnu89 -w -O1 -g0 -fno-strict-aliasing -fwrapv -fno-builtin -ffunction-sections -fdata-sections -I$Q/include -I$Q/include/sdk"
for u in "$@"; do i686-w64-mingw32-gcc $F '-D__declspec(x)=' '-Dasm=PC_ASM' -c -x c <(python3 prep.py $u) -o o/$(echo $u | tr / _).o; done
i686-w64-mingw32-gcc -w -O1 -c $H -o o/host.o
python3 - <<'P'
import subprocess,glob,re
nm=lambda *a:subprocess.run(['i686-w64-mingw32-nm',*a],capture_output=True,text=True).stdout.split('\n')
o=[x for x in glob.glob('o/*.o') if 'host' not in x]
U={l.split()[-1][1:] for l in nm('-u',*o) if ' U ' in l}; T={l.split()[2][1:] for l in nm(*o) if len(l.split())==3 and l.split()[1] in 'TDBRC'}
T|={l.split()[2][1:] for l in nm('o/host.o') if len(l.split())==3 and l.split()[1]=='T'}
A={}
for f in sorted(x for x in glob.glob('../config/*.symbols') if 'bright' not in x):
    for l in open(f):
        m=re.match(r'(\w+)\s*=\s*(0x[0-9a-f]+)',l)
        if m: A.setdefault(m[1],m[2])
r=[]; bad=[]; I={int(A[t],16):t for t in T if t in A}
for t in T:
    m=re.match(r'(?:func|D)_([0-9a-f]{8})$',t)
    if m: I.setdefault(int(m[1],16),t)
for u in sorted(U-T-set('memcpy memset memmove strcpy strcmp strlen sprintf printf bcopy'.split())):
    a=A.get(u); m=re.search(r'_([0-9a-f]{8})$',u)
    if not a and m: a='0x'+m[1]
    if a and int(a,16) in I: r.append('_%s = _%s;'%(u,I[int(a,16)])); print('two names:',u,I[int(a,16)])
    elif a: r.append('_%s = %s;'%(u,a))
    else: bad.append(u); r.append('_%s = 0xdead0000;'%u)
open('o/syms.ld','w').write('\n'.join(r)); print(len(r),'names from the console;','without an address:',bad[:20])
P
i686-w64-mingw32-gcc -o $O o/*.o o/syms.ld -Wl,--large-address-aware -Wl,--gc-sections -Wl,--allow-multiple-definition -Wl,--image-base,0x400000 -static 2>&1 | head -20
