"""Turns each sign of the game's list into the small pictures and words it draws,
read straight out of cmd_list_disp() so nothing is copied by hand.
SIGNS[n] = [(row, 's', picture) | (row, 'm', word number)]"""
import re, os
H=os.path.dirname(os.path.abspath(__file__))
t=open(H+'/../../src/dc/train_menu.c',encoding='latin1').read()
a=t.index('while( *p != 0xff )',t.index('cmd_name_disp( list, cmd_top + i'))
body=t[a:]
SIGNS={}
cur=[];row=0;ops=[];yy=0
for l in body.split('\n')[1:]:
    l=l.strip()
    m=re.match(r'case\s+(\d+)\s*:',l)
    if m:
        if ops: pass
        cur.append(int(m[1]));continue
    if re.match(r'(default|\})',l) and not cur:
        if SIGNS: break
        continue
    m=re.match(r'y ([+-])= 32',l)
    if m: yy+=1 if m[1]=='+' else -1;continue
    m=re.match(r'cmd_spr\( x, y, (\d+)',l)
    if m: ops.append((yy,'s',int(m[1])));continue
    m=re.match(r'cmd_mes\( (\d+), \d+, x, y',l)
    if m: ops.append((yy,'m',int(m[1])));continue
    if l.startswith('break'):
        for c in cur: SIGNS[c]=ops
        cur=[];ops=[];yy=0
