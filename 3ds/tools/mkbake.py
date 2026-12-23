# makes bake.html: the game with a wide canvas, plus an exporter
import os;H=os.path.dirname(os.path.abspath(__file__))
s=open(os.path.join(H,'../../index.html')).read()
def r(a,b,n=1):
    global s
    assert s.count(a)>=1,a[:80]
    s=s.replace(a,b)
r("const W=160,H=128,G=106,fb=new Uint8Array(W*H);","let W=160,H=128;const G=106,fb=new Uint8Array(3400*300);")
r("const cb=new Uint32Array(W*H),","const cb=new Uint32Array(3400*300),")
r("Math.abs(a-OX-80)<116","true")
r("if(Math.abs(x-OX-80)>112)continue;","")
import re
r("const bgRow=(q,o,par,seed","const bgRow=(...a)=>{BKH(a[2]);bgRow0(...a)},bgRow0=(q,o,par,seed")
r("const hills=(o,k,base","const hills=(...a)=>{BKH(a[1]);hills0(...a)},hills0=(o,k,base")
r(" if(has('rice'))"," if(has('rice')||has('field')||has('pine'))BKH(.2);if(has('rice'))")
r("let W=160,H=128;","let BKH=()=>{},W=160,H=128;")
# the street without the things that move
a=s.index("const street=()=>{");b=s.index("const weather0=()");st=s[a:b].split("\n")
i0=[i for i,l in enumerate(st) if l.startswith(" if(COL)P=UIP();rect(0,G,ww,200,0)")][0]
i1=[i for i,l in enumerate(st) if '// things on roofs' in l][0]
lan=[l for l in st if 's===MOTT||s===QM)for(let k=' in l]
assert len(lan)==1
SB="const bakeStreet=()=>{const s=S.st,ww=wid(s);\n"+"\n".join(st[i0:i1])+"\n"+lan[0]+"};\n"
a=s.index("const spaceStreet=()=>{");b=s.index("// what is known about a place without city streets");sp=s[a:b].split("\n")
j=[i for i,l in enumerate(sp) if l.startswith(" OX=o;OY=oy;VOX=OX")][0]
hl=[l for l in sp if l.startswith(" const hc=")][0]
SB+="const bakeSpace=()=>{const s=S.st,ww=wid(s),w=WRLD(s);LITE=w===1?1:0;\n"+sp[j].replace("OX=o;OY=oy;VOX=OX;VOY=OY;","").replace("LITE=w===1?1:0;","")+"\n"+"\n".join(sp[j+1:j+3])+"LITE=0};\n"
hl=hl.replace("for(const[k,h,sd,c]of[[.1,34,3,hc[0]],[.28,18,70,hc[1]]])for(let x=0","for(const[k,h,sd,c]of[[.1,34,3,hc[0]],[.28,18,70,hc[1]]]){BKH(k);for(let x=0")+"}"
SB+="const bakeSpHills=()=>{const s=S.st,w=WRLD(s),o=0,oy=0;\n"+hl+"};\n"
i=s.rindex('hot?.ready?hot')

# inside of a building without the people who move
a=s.index("const inside=()=>{");b=s.index("// ---------- full-screen views ----------");L=s[a:b].split("\n")
L[0]="const bakeInside=b=>{const roof=G-b.fl*46;"
L=[l for l in L if not l.startswith("  const c=coinIn(b,f)")]
k=[i for i,l in enumerate(L) if l.startswith("  const r=resident(b,f)")][0]
assert "for(const n of NPC)" in L[k+1] and L[k+2].startswith(" if(lift)")
L=L[:k]+[" }","LITE=0};"]
SB+="\n".join(L)+"\n"
r(" // compass\n {const a=151"," // compass\n if(!BKM){const a=151")
r(" {const p=mpos(me.s,me.x),a=Math.round(p[0]*mz)"," if(!BKM){const p=mpos(me.s,me.x),a=Math.round(p[0]*mz)")
r(" {const h=T%400<200?"," if(!BKM){const h=T%400<200?")
r("if(!mfr){mcx+=(cam[0]-mcx)*.14","if(!mfr&&!BKM){mcx+=(cam[0]-mcx)*.14")
r("zDraw();if(mview)","if(!BKM)zDraw();if(mview)")
r("r.s===S.st?3:2))return","!BKM&&r.s===S.st?3:2))return")
r("let BKH=","let BKM=0,BKH=")
a=s.index(" // the train\n const[bc,sc,nose]");b=s.index(" for(let k=0;k<3;k++){const x=((k*110-D*2.4)")
tr=s[a:b].split("\n");tr[1]=tr[1].replace("j=T%9<2?1:0","j=0").replace("(D*0|0)","0")
SB+="const bakeTrain=q=>{const y=G-6;\n"+tr[1]+"\n const x0=66;car(x0-64,66,0,0);car(x0+4,66,0,1);car(x0+72,64,1,0)};\n"
i=s.rindex('hot?.ready?hot');s=s[:i]+"\n;"+SB+open(H+'/bake.js').read()+open(H+'/bake2.js').read()+"\nwindow.BK=BK;"+s[i:]
open('bake.html','w').write(s)
