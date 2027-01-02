#!/usr/bin/env python3
"""Makes movelist.bin, the data of the second screen's move list, from your own disc: the game's letters, signs, groove
logos, screens and portraits, and its 61 lists. It holds game data: keep it to yourself, don't publish it.
usage: make_data.py DISC_FOLDER movelist.bin     (the unpacked Dreamcast disc with the English patch: 1ST_READ.BIN and the rest)"""
import re,struct,sys
if len(sys.argv)!=3: sys.exit(__doc__)
import dump,faces,signs,textures

# words -------------------------------------------------------------------------------------------------------
def mes(n): return [x.replace('\u3000',' ').strip() for x in dump.mes['cmd_mes_%02d'%n]]
# a sign is its number in the game's own picture (cmd_uv); then what the list adds
LK,HK,LP,HP,PLUS,OR,THEN=20,21,22,23,24,27,0x28
LEFT,RIGHT=5,1
PIC={n:[n] for n in range(29)}
def words(s):
    """a word with arrows in it: the words apart, a small mark for 'then'"""
    out=[]
    for i,p in enumerate(s.replace('Ｘ','x').replace('２','2').replace('３','3').split('→')):
        if i: out.append(THEN)
        if p.strip(): out.append(p.strip())
    return out
def rows(code):
    r=[[],[]]
    for c in code:
        ops=signs.SIGNS[c]
        if c in (56,57):    # Cammy's catches: pl0c.c takes left or right only, narrower than the game's own 'not up'
            r[0]+=words(mes(ops[0][2])[0]); r[1]+=[LEFT,OR,RIGHT,PLUS,LP,OR,HP]; continue
        if c==29: ops=[(0,'m',2)]
        for y,k,n in ops:
            if k=='s':
                if n==3: r[y]+=['ANY WAY BUT']       # the up arrow, then 'EXCL.': read so in pl08.c (down, forward or back)
                r[y]+=PIC[n]
            elif n==26: r[y]+=[PLUS] if 3 in r[y] else []
            else:
                for i,w in enumerate(mes(n)): r[y if i==0 else 1]+=words(w)
    return [x for x in r if x]
def pack(rs):
    b=b''
    for r in rs:
        for t in r:
            b+=bytes([t+1]) if isinstance(t,int) else bytes([0x30,len(t)])+t.encode('ascii')
        b+=b'\0'
    return bytes([len(rs)])+b
def card(name,kind,rs):
    n=name.replace("''",'"').encode('ascii'); return bytes([kind,len(n)])+n+pack(rs)

# what both grooves share, and each groove's own (pl_act.c, pl_main.c) ------------------------------------------------
NEAR='NEAR OPPONENT'
BOTH=[('Roll',3,[[LP,PLUS,LK]]),('Throw',3,[[LEFT,OR,RIGHT,PLUS,HP,OR,HK],[NEAR]]),('Taunt',3,[['HOLD',LK,PLUS,'START']])]
CAP=[('Super at level 1',4,[['MOVE',PLUS,LP,OR,LK]]),('Super at level 2',4,[['MOVE',PLUS,HP,OR,HK]]),
     ('Super at level 3',4,[['MOVE',PLUS,LP,PLUS,HP,OR,LK,PLUS,HK]])]
SNK=[('Charge the gauge',3,[['HOLD',HP,PLUS,HK]]),('Super',4,[['DURING MAX, OR LIFE UNDER 30%']]),
     ('Strongest super',4,[['DURING MAX AND LIFE UNDER 30%']])]

# pictures -----------------------------------------------------------------------------------------------------
def tex(n,i):
    for k,w,h,t,q in textures.textures(n):
        if k==i: return w,[c for y in reversed(range(h)) for c in q[y*w:y*w+w]]      # they are kept upside down
def cut(t,x,y,w,h): return w,h,[t[1][(y+j)*t[0]+x+i] for j in range(h) for i in range(w)]
def pic(p): return struct.pack('<HH%dI'%(p[0]*p[1]),p[0],p[1],*[a<<24|r<<16|g<<8|b for r,g,b,a in p[2]])

ORDER="ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890&?!_-\1\1,."         # the alphabet of the game's ranking, 29 apart
OWN={'"':["###..###","###..###","###..###",".##...##","##...##."],"'":["###","###","###",".##","##."],'%':["####......####","####.....####.","####....####..","####...####...","......####....",".....####.....","....####......","...####...####","..####....####",".####.....####","####......####"],
     '/':[".......####","......####.",".....####..","....####...","...####....","..####.....",".####......","####......."],':':["####","####","####","","","","","####","####","####"],
     '(':["..####",".####.","####..","####..","####..","####..","####..","####..","####..",".####.","..####"],
     '>':["####......",".####.....","..####....","...####...","....####..",".....####.","....####..","...####...","..####....",".####.....","####......"]}
OWN[')']=[r[::-1] for r in OWN['(']]; OWN['<']=[r[::-1] for r in OWN['>']]
def font():
    t=tex('DM09',5); b=b''
    for c in range(32,127):
        ch=chr(c).upper(); rows=[0]*24; w=9
        if ch in ORDER:
            i=ORDER.index(ch); x,y=i%8*29+3,i//8*29+3
            g=[[t[1][(y+j)*t[0]+x+k][3]>127 for k in range(24)] for j in range(24)]
            on=[k for k in range(24) if any(r[k] for r in g)]; x0,w=on[0],on[-1]-on[0]+1
            rows=[sum(r[x0+k]<<k for k in range(w)) for r in g]
        elif ch in OWN:
            g=OWN[ch]; w=max(map(len,g)); tall=1 if ch in "'\"" else 2 if len(g)<12 else 1
            if ch==':': tall=1
            top=1 if ch in "'\"" else 1+(21-len(g)*tall)//2
            for j,r in enumerate(g):
                for e in range(tall): rows[min(23,top+j*tall+e)]=sum((p=='#')<<k for k,p in enumerate(r))
        b+=struct.pack('<I24I',w,*rows)
    return b
def sign_pics():
    t=tex('SPR_LEV',0); b=b''
    for n in range(29):
        x,y,w,h=n%5*24,n//5*24,24,24
        if n==24: x,y,w,h=96,96,16,16
        elif n==25: x,y,w,h=112,96,8,24
        elif n==26: x,y,w,h=120,96,8,24
        elif n==27: x,y,w,h=96,112,16,16
        elif n==28: x,y,w,h=0,120,8,8
        p=cut(t,x,y,w,h)
        if 20<=n<24:            # the L or the H is taken out of the disc: the handheld's own letter goes there
            q=p[2]; col=q[6*24+13] if n<22 else q[13*24+5]
            for j in range(14):
                for i in range(12 if n in(21,23) else 10) if j<11 else range(5):
                    r,g,bb,a=q[j*24+i]; white=a and min(r,g,bb)>150; dark=a and max(r,g,bb)<60
                    if white or dark: q[j*24+i]=col if (i-11.5)**2+(j-12)**2<90 else (0,0,0,255) if (i-11.5)**2+(j-12)**2<118 else (0,0,0,0)
        b+=pic(p)
    return b

WALL=[(1,1,3),(12,0,0),(14,1,1),(4,2,1),(16,1,3),(2,0,0),(6,1,2),(11,1,2),(9,0,2),(14,3,2),(7,2,1),(16,2,0),(12,2,1)]      # the groove select's screens: picture, across, down
def main(out):
    if not all(n.replace('\u3000','').isascii() for h,c in dump.LISTS for n in h+[x for x,_ in c]): sys.exit('The moves\' names come from the English patch, and this disc does not have it.')
    lists=[]
    for head,cards in dump.LISTS:
        h=[x.replace('\u3000',' ').strip() for x in head]; ex='EXTRA' in h; h=[x for x in h if x and x!='EXTRA']
        who={'AWAKENED RYU':('RYU','AWAKENED'),'MOONLIT MADNESS IORI':('IORI','MOONLIT MADNESS')}.get(h[-1],(h[-1],''))
        if ex: who=(who[0],'EXTRA')
        n=who[0].encode('ascii'); m=who[1].encode('ascii')
        lists.append(bytes([len(n)])+n+bytes([len(m)])+m+bytes([len(cards)])+b''.join(card(nm,c[0],rows(c[1:-1])) for nm,c in cards))
    for nm,own in (('CAPCOM',CAP),('SNK',SNK)):
        n=nm.encode(); lists.append(bytes([len(n)])+n+b'\0'+bytes([len(BOTH+own)])+b''.join(card(*c) for c in own+BOTH))
    t=open(dump.S/'src/dc/train_menu.c',encoding='latin1').read()
    m=re.search(r'cmd_list_no\[2\]\[\d+\]\s*=\s*\{(.*?)\}\s*;',t,re.S); no=[int(x) for x in re.findall(r'\d+',re.sub(r'/\*.*?\*/','',m[1],flags=re.S))]
    assert len(no)==70,len(no)
    logo=tex('DM00',19); tv={n:tex('DM00',n) for n,_,_ in WALL}; u=faces.unlz(faces.rd('DC01FAC.BIN')); assert len(u)==38*16384
    face=b''.join(struct.pack('<16384H',*[u[f*16384+(faces.spread(x)<<1|faces.spread(127-y))] for y in range(128) for x in range(128)]) for f in range(38))
    parts=[bytes(no),font(),sign_pics(),pic(cut(logo,0,0,256,46))+pic(cut(logo,28,47,203,50)),
           b''.join(pic(cut(tv[n],x*64,y*64,64,64)) for n,x,y in WALL),face]
    o=b'';tab=[]
    for l in lists: tab.append(len(o)); o+=l
    parts.append(struct.pack('<I%dI'%len(tab),len(tab),*tab)+o)
    b=b'';off=[];base=8+4*len(parts)
    for p in parts: off.append(base+len(b)); b+=p+b'\0'*(-len(p)%4)
    data=struct.pack('<4sI%dI'%len(off),b'MLC2',base+len(b),*off)+b; open(out,'wb').write(data); print(len(data),'bytes,',len(lists),'lists')
if __name__=='__main__': main(sys.argv[2])
