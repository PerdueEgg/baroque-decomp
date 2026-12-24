"""The console's 2 MB of memory with the main program, GAME.BIN and one floor file in it; finds the floor's own data."""
import struct
R='../retail/'
def ram(floor):
    m=bytearray(0x200000); d=open(R+'SLPM_863.41','rb').read(); m[0x10000:0x10000+len(d)-0x800]=d[0x800:]
    for f in ('GAME',floor):
        d=open(R+f+'.BIN','rb').read(); b=struct.unpack_from('<I',d,8)[0]&0x1fffff; m[b:b+len(d)]=d
    return m,b,len(d)
def floor_data(m,b,n):
    g=lambda a:struct.unpack_from('<I',m,a&0x1fffff)[0]
    ok=lambda a:0x80000000+b<=a<0x80000000+b+n-8 and a%4==0
    def rs(a):
        s=g(a)
        return ok(s) and ok(g(s)) and 1<=(g(s+4)&0xffff)<60 and ok(g(g(s)+0x14))
    return [a for a in range(0x80000000+b+0x40,0x80000000+b+n-0x48,4) if rs(a+0x20) and rs(a+0x10) and rs(a+0x14) or (rs(a+0x20) and ok(g(a+0x28)) and ok(g(a+0x30)) and 1<=(g(a+0x34)&0xffff)<200 and ok(g(a+8)))]
if __name__=='__main__':
    import sys; sys.path.insert(0,'../tools'); import overlays
    for f in overlays.ORDER:
        m,b,n=ram(f); L=floor_data(m,b,n); g=lambda a:struct.unpack_from('<I',m,a&0x1fffff)[0]
        print(f,[hex(a) for a in L][:4],[(g(g(a+0x20)+4)&0xffff, struct.unpack_from('<6H',m,g(a+0x28)&0x1fffff) if g(a+0x28) else 0) for a in L[:2]])
