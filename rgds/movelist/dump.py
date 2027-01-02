"""The game's own command lists in English: the names from the patched disc's program, the signs from cmd_data.c"""
import re,sys
from pathlib import Path
import faces
S=Path(__file__).resolve().parents[2]; sys.path.insert(0,str(S/"ports/port/tools"))
import english
BIN=faces.rd("1ST_READ.BIN")
TSV=S/"ports/port/data/english_text.tsv"
def load(mod,path):
    t=path.read_text(encoding="cp932",errors="surrogateescape")
    for m,v,r in reversed(english.listed(t,mod,TSV)):
        o=(r[3]&0x1fffffff)-0x0c010000; s=BIN[o:BIN.index(b"\0",o)]
        t=t[:m.start()]+'"'+s.decode("cp932","replace").replace('"',"''")+'"'+t[m.end():]
    return t
def strs(t,pre): return {m[1]:re.findall(r'"([^"]*)"',m[2]) for m in re.finditer(r'char \*('+pre+r'\w*)\[\d*\] = \{(.*?)\}',t)}
c=load("cmd_data",S/"src/dc/cmd_data.c"); tm=load("train_menu",S/"src/dc/train_menu.c")
names=strs(c,"cmd_name"); heads=strs(c,"cmd_head"); mes=strs(tm,"cmd_mes_")
data={m[1]:[int(x,0) for x in m[2].split(",")] for m in re.finditer(r'Uint8 (cmd_data\d+)\[\d+\] = \{([^}]*)\}',c)}
def lst(pre): return [re.findall(r'cmd_\w+',m[1]) for m in re.finditer(r'\*'+pre+r'\d+\[\d+\] = \{.*?\n(.*?)\}',c,re.S)]
nl,dl=lst("cmd_names"),lst("cmd_datas"); hl=[heads[k] for k in sorted(heads)]
LISTS=[(hl[i],[(" ".join(names[n]),data[d]) for n,d in zip(nl[i],dl[i])]) for i in range(len(nl))]
