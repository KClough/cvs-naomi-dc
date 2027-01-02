"""The game's own menu textures: textures(FILE) with FILE as SPR_LEV or DM03 (its POL and TEX)"""
import struct
import faces
rd=faces.rd
def decode(d,o,w,h,t):
    fmt=('1555','565','4444')[t&3]; kind=t>>8&255
    if kind in(3,4):     # VQ: 256 blocks of 2x2, then a twiddled byte each
        book=struct.unpack_from('<1024H',d,o); n=w//2; idx=d[o+2048:o+2048+n*n]; r=[None]*(w*h)
        for y in range(n):
            for x in range(n):
                b=idx[faces.spread(x)<<1|faces.spread(y)]*4
                for k,(i,j) in enumerate(((0,0),(0,1),(1,0),(1,1))): r[(2*y+j)*w+2*x+i]=faces.px(book[b+k],fmt)
        return r
    v=struct.unpack_from('<%dH'%(w*h),d,o)
    if kind==9: return [faces.px(p,fmt) for p in v]
    m=min(w,h); r=[]
    for y in range(h):
        for x in range(w):
            r.append(faces.px(v[(x//m+y//m)*m*m+(faces.spread(x%m)<<1|faces.spread(y%m))],fmt))
    return r
def heads(d,at):
    while at+16<=len(d):
        w,h,t,a=struct.unpack_from('<hhII',d,at)
        if w<=0: return
        yield w,h,t,a; at+=16
def textures(n):
    if n.startswith('SPR') or n in('COMMON_',):
        raw=rd(n+'.BIN'); d=raw
        w=struct.unpack_from('<hhI',d)
        if not(0<w[0]<=1024 and 0<w[1]<=1024 and w[2]<0x10000 and w[0]&w[0]-1==0): d=struct.pack('<%dH'%len(u:=faces.unlz(raw)),*u)
        base=0; hs=list(heads(d,0))
    else:
        p=rd(n+'POL.BIN'); b=struct.unpack_from('<4I',p); base=b[0]-16; hs=list(heads(p,b[2]-base)); u=faces.unlz(rd(n+'TEX.BIN')); d=struct.pack('<%dH'%len(u),*u); base=hs[0][3]
    for i,(w,h,t,a) in enumerate(hs):
        try: yield i,w,h,t,decode(d,a-base,w,h,t)
        except Exception as e: print(n,i,w,h,hex(t),hex(a),repr(e))
