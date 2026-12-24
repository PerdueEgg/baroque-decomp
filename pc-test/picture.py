"""picture.py: draws floors that the PC program made (the last out.txt), seen from above. Each room has its own color, corridors are gray."""
import numpy as np,struct,colorsys
from PIL import Image,ImageDraw
d=open('out.txt','rb').read(); L=[l.split() for l in open('cases.txt')]; img=None; k=[]
p=0
for l in L:
    if len(l)==1: img=l[0]; continue
    n,=struct.unpack_from('<I',d,p); a=np.frombuffer(d,'<u4',2*n,p+4).reshape(-1,2); p+=4+8*n; k.append((img,l,a))
pick=[]; 
for name in ('BF01','BF03','BF08'):
    c=[x for x in k if x[0]=='img_%s.bin'%name and int(x[1][2])>=8]
    if c: pick.append(c[0])
S=7; W=Image.new('RGB',(3*(64*S+20)+20,64*S+60),(18,18,22)); dr=ImageDraw.Draw(W)
for q,(img,l,a) in enumerate(pick):
    m=np.frombuffer(open(img,'rb').read(),'<u4').copy(); m[a[:,0]//4]=a[:,1]
    sq=m[0xfb050//4:0xfb050//4+4096].reshape(64,64); rooms=m[0xff050//4:0xff050//4+16].tobytes()
    ox=20+q*(64*S+20); oy=40; dr.text((ox,14),'%s   random number %s   %s rooms wanted'%(img[4:-4],l[3],l[2]),fill=(220,220,220))
    dr.rectangle((ox-1,oy-1,ox+64*S,oy+64*S),outline=(60,60,70))
    for y in range(64):
        for x in range(64):
            v=int(sq[y,x])
            if v==0xffffff: continue
            r=rooms[(y//8)*8+x//8]; shape=v&0xff
            if shape==0xff: c=(45,45,52)                                  # solid, inside a room's piece
            elif shape>=0xe8: c=(165,165,170)                             # corridor
            else: c=tuple(int(255*t) for t in colorsys.hsv_to_rgb((r*0.137)%1,.55,.85))
            dr.rectangle((ox+x*S,oy+y*S,ox+x*S+S-2,oy+y*S+S-2),fill=c)
W.save('floors.png')
