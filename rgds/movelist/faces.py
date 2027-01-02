"""The disc's files (read only, from the folder make_data.py is given), and how the game packs and orders its pictures"""
import os,struct,sys
def rd(n):
    """a file of the disc, its name in capitals or not"""
    for f in os.listdir(sys.argv[1]):
        if f.upper()==n: return open(os.path.join(sys.argv[1],f),'rb').read()
    sys.exit(f'{n} is not in {sys.argv[1]}: give the folder of the unpacked disc')
def unlz(s,o=0):
    out=[];bit=0;n16=len(s)//2;v=struct.unpack('<%dH'%n16,s[:n16*2]);i=o//2
    while i<n16:
        if not bit: flag=v[i];i+=1;bit=0x8000
        if flag&bit:
            w=v[i];i+=1
            if w>>11: n=w>>11;w&=0x7ff
            else: n=v[i];i+=1
            if not w:
                if not n: break
                out+=[0]*n
            else:
                for _ in range(n): out.append(out[-w])
        else: out.append(v[i]);i+=1
        bit>>=1
    return out
def spread(v):
    r=0
    for b in range(10): r|=(v>>b&1)<<2*b
    return r
def px(p,fmt):
    if fmt=='565': return ((p>>11)*255//31,(p>>5&63)*255//63,(p&31)*255//31,255)
    if fmt=='4444': return ((p>>8&15)*17,(p>>4&15)*17,(p&15)*17,(p>>12)*17)
    return ((p>>10&31)*255//31,(p>>5&31)*255//31,(p&31)*255//31,255 if p>>15 else 0)
