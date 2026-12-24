"""which functions the disc's own code went through while it made the floors of cases.txt"""
import struct,re,bisect,sys
from unicorn import *; from unicorn.mips_const import *
S={}
for f in ('main','game'):
    for l in open('../config/%s.functions.tsv'%f):
        p=l.split()
        if p and p[0].startswith('0x'): S[int(p[0],16)]=p[0]
N={}
for f in ('main','game'):
    for l in open('../config/%s.symbols'%f):
        m=re.match(r'(\w+)\s*=\s*(0x[0-9a-f]+)',l)
        if m: N.setdefault(int(m[2],16),m[1])
K=sorted(S); seen=set()
u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN); u.mem_map(0,0x200000); u.mem_map(0x700000,0x100000); u.mem_map(0x1f800000,0x1000)
u.hook_add(UC_HOOK_BLOCK,lambda uc,a,s,d: seen.add(a|0x80000000)); img=None
for i,l in enumerate(open('cases.txt')):
    p=l.split()
    if len(p)==1: img=open(p[0],'rb').read(); k=0; continue
    k+=1
    if k>12: continue
    m=bytearray(img); I=lambda a,v:struct.pack_into('<I',m,a,v)
    I(0x6900c,int(p[1],16)); I(0x68eac,int(p[3],16)); I(0x68e8c,int(p[4],16)); struct.pack_into('<H',m,0xbf698,int(p[5]))
    u.mem_write(0,bytes(m))
    for r,v in ((UC_MIPS_REG_4,int(p[2])),(UC_MIPS_REG_29,0x807f0000),(UC_MIPS_REG_28,0x800704e0),(UC_MIPS_REG_31,0x807f8000)): u.reg_write(r,v)
    u.emu_start(0x800cf7d0,0x807f8000)
fn={K[bisect.bisect_right(K,a)-1] for a in seen}
print(' '.join(sorted(N.get(a,hex(a)) for a in fn)))
