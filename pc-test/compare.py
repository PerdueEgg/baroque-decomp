"""compare.py N: makes N floors per floor file with the disc's own code (in an emulator) and with our C (as a PC program), and compares the memory"""
import sys,struct,subprocess,zlib,random,time
sys.path[:0]=['../tools','.']
import overlays; from images import *
from unicorn import *; from unicorn.mips_const import *
import numpy as np
def read(f):
    d=open(f,'rb').read(); p=0; r=[]
    while p<len(d): n,=struct.unpack_from('<I',d,p); r.append(dict(np.frombuffer(d,'<u4',2*n,p+4).reshape(-1,2).tolist())); p+=4+8*n
    return r
N=int(sys.argv[1]); cases=[]; lines=[]; names={}
RND=random.Random(1)
for f in overlays.ORDER:
    m,b,n=ram(f); g=lambda a:struct.unpack_from('<I',m,a&0x1fffff)[0]
    for a in floor_data(m,b,n)[::-1]:
        p=struct.unpack_from('<2H',m,g(a+0x28)&0x1fffff) if g(a+0x28) else (99,0); rs=g(a+0x20); c=g(rs+4)&0xffff
        if 1<=p[0]<=c<30 and p[1]<=16: break
    else: continue
    struct.pack_into('<I',m,(a+0x30)&0x1fffff,0); struct.pack_into('<I',m,(a+0x2c)&0x1fffff,0)       # enemies and effects are made by the floor's own code
    open('img_%s.bin'%f,'wb').write(m); lines.append('img_%s.bin'%f)
    for k in range(N):
        s=RND.getrandbits(32); cnt=RND.randint(1,min(c,12)); reg=RND.choice((0x102,0x105,0x203,2)); cases.append((f,rs,cnt,s,reg,a)); lines.append('- %x %d %x %x %d'%(rs,cnt,s,a,reg))
def fix(l): return l.replace('- ','x ',1)
open('cases.txt','w').write('\n'.join(map(fix,lines))+'\n')
t=time.time(); subprocess.run(['wine','gen.exe','cases.txt','out.txt'],stderr=subprocess.DEVNULL); pc=read('out.txt'); t1=time.time()
ok=0; bad=[]; imgs={}
u=Uc(UC_ARCH_MIPS,UC_MODE_MIPS32|UC_MODE_LITTLE_ENDIAN); u.mem_map(0,0x200000); u.mem_map(0x700000,0x100000); u.mem_map(0x1f800000,0x1000)
for i,(f,rs,cnt,s,reg,fd) in enumerate(cases):
    if f not in imgs: imgs={f:open('img_%s.bin'%f,'rb').read()}
    m=bytearray(imgs[f]); c0=np.frombuffer(bytes(m[:0x1f0000]),'<u4'); struct.pack_into('<I',m,0x6900c,rs); struct.pack_into('<I',m,0x68eac,s); struct.pack_into('<I',m,0x68e8c,fd); struct.pack_into('<H',m,0xbf698,reg)
    u.mem_write(0,bytes(m)); u.reg_write(UC_MIPS_REG_4,cnt); u.reg_write(UC_MIPS_REG_29,0x807f0000); u.reg_write(UC_MIPS_REG_28,0x800704e0); u.reg_write(UC_MIPS_REG_31,0x807f8000)
    try: u.emu_start(0x800cf7d0,0x807f8000,count=50000000)
    except UcError as e: bad.append((f,hex(rs),cnt,hex(s),hex(reg),'emulator',str(e),hex(u.reg_read(UC_MIPS_REG_PC)))); continue
    r=np.frombuffer(bytes(u.mem_read(0,0x1f0000)),'<u4'); k=np.nonzero(r!=c0)[0]; a=dict(zip((k*4).tolist(),r[k].tolist()))
    if i>=len(pc): bad.append((f,'no result')); continue
    p=pc[i]; df=[(hex(q),hex(a.get(q,int(c0[q//4]))),hex(p.get(q,int(c0[q//4])))) for q in sorted(set(a)|set(p)) if a.get(q)!=p.get(q)]
    code=[x for x in df if 0x400000<=int(x[2],16)<0x900000]      # places of functions are others on the PC
    if len(df)==len(code): ok+=1
    else: bad.append((f,hex(rs),cnt,hex(s),hex(reg),len(a),len(df),[x for x in df if x not in code][:5]))
print(len(cases),'floors,',ok,'the same in all memory;','PC %.1f s, emulator %.1f s'%(t1-t,time.time()-t1))
if bad: print(*bad[:12],sep='\n')
