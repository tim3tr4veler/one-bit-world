import json,struct,os,sys
from bk import Pg
P=Pg(); m=json.loads(P.ev("()=>JSON.stringify(BK.meta())"))
strs=[''];sid={'':0}
def X(t):
  if t not in sid: sid[t]=len(strs);strs.append(t)
  return sid[t]
# title words used by the C code are plain ascii, so every ascii glyph goes in
p=struct.pack; u8=lambda *a:bytes(int(x)&255 for x in a); u16=lambda *a:b''.join(p('<H',int(round(x))&65535) for x in a); f=lambda *a:p('<%df'%len(a),*a)
def D(d):
  if not d: return u16(0,0)+u8(0)
  assert len(d['l'])==len(d['ll']); return u16(X(d['w']),X(d['lw']))+u8(len(d['l']))+b''.join(u16(X(a),X(b)) for a,b in zip(d['l'],d['ll']))
QC={'':0,'cat':1,'sax':2,'mus':3,'bird':4,'mask':5,'lion':6,'saf':7,'kite':8,'wu':9,'bazar':10,'desk':11}
qc=lambda q: QC[q] if q in QC else 20+int(q[1:])
def Tk(t): return u8(qc(t['q']),t['rew'],t['boost'],len(t['d']))+b''.join(D(d) for d in t['d'])
# pictures
os.makedirs('romfs',exist_ok=True); g=open('romfs/gfx.bin','wb'); ix=[];seen={};K={}
for k in(0,1):
  src=open('g%d.part'%k,'rb')
  for key,off,ln,h in json.load(open('g%d.part.json'%k)):
    if h not in seen: src.seek(off); b=src.read(ln); seen[h]=len(ix); ix.append((g.tell(),ln)); g.write(b)
    key=tuple(key)
    if key[0]=='B': K.setdefault(('B',key[1]),{})[key[2]]=(key[3],seen[h])
    elif key[0]=='W' and key[1]==0: K[('W',0)]=seen[h];wtop=key[2]
    else: K[key]=seen[h]
print('pictures',len(ix),'bytes',g.tell()); g.close()
rgb=lambda c:(c>>19&31)<<11|(c>>10&63)<<5|(c>>3&31)
S=[]
for s,r in enumerate(m['st']):
  B=K.get(('B',s),{}); b=u16(X(r['n']),X(r['sub']))+u8(r['c'])+u16(r['w'])+u8(r['ped']|r['world']<<1|r['pad']<<3|r['ave']<<4|r['sub_']<<5)+u16(K[('S',s)])
  b+=u8(len(B))+b''.join(u16(B[i][0]*1000,B[i][1]) for i in sorted(B))
  b+=u8(len(r['cones']))+u16(*r['cones'])
  b+=u8(len(r['tr']))+b''.join(u8(t['k'],t['d'],round(t['v']*100),t['dark'])+u16(t['x']) for t in r['tr'])
  b+=u8(len(r['pd']))+b''.join(u16(t['x'],t['v']*1000)+u8(t['k'],t['i']) for t in r['pd'])
  b+=u8(len(r['av']))+b''.join(u16(t['x'],X(t['n']),t['to'],t['tx'])+u8(t['ped']) for t in r['av'])
  b+=u8(len(r['lk']))+b''.join(u16(t['x'],t['to'],t['tx'],X(t['t']))+u8(t['foot'],t['gate'],t['kind'],t['up'],t['rt'])+u16(rgb(t['col'])) for t in r['lk'])
  b+=u8(len(r['mon']))+b''.join(u16(t['x'],t['w'],X(t['n']))+u8(t['ns']|t['act']<<1|t['look']<<3)+u16(t['sg'])+D(t['say']) for t in r['mon'])
  b+=u8(len(r['b']))
  for i,t in enumerate(r['b']):
    b+=u16(t['x'],t['w'],t['h'],t['door'],t['lad'],X(t['n']))+u8(t['fl'],t['nd']|t['nr']<<1|t['food']<<2|t['shop']<<3|t['bed']<<4|t['gate']<<5|t['tower']<<6)+p('<I',t['r']&0xffffffff)+u16(t['sg'])+D(t['say'])+D(t['buy'])+u16(K[('R',s,i)])
    b+=u8(*t['flg'])+u16(*t['coin'])+u16(t['rc'])+u8(len(t['pp']))+b''.join(u8(q['f'],q['x'],q['k'])+u16(q['pk']) for q in t['pp'])+u8(len(t['npc']))+b''.join(u8(q['f'],q['x'],q['k'])+Tk(q['t']) for q in t['npc'])
  b+=u8(len(r['npc']))+b''.join(u16(q['x'])+u8(q['k'])+Tk(q['t']) for q in r['npc'])
  b+=u8(len(r['cab']))+b''.join(u16(q['x'])+u8(q['k']) for q in r['cab'])
  b+=u16(*[v for q in r['mp'] for v in q]); po=[z for c in m['city'] for z in c['ps'] if z[0]==s]; b+=u8(po[0][1] if po else 0); S.append(b)
C=[]
for c,r in enumerate(m['city']):
  b=u16(X(r['n']))+f(r['lo'],r['la'],r['z'])+u8(r['sp'])+u16(X(r['hi']),r['as'],r['ax'],*(r['lb'] or [0,0]),K.get(('M',c),65535))
  b+=u8(len(r['pools']))+b''.join(u8(len(q['e']))+b''.join(D(d) for d in q['e'])+u8(len(q['l']))+b''.join(D(d) for d in q['l']) for q in r['pools'])
  b+=u16(X(r['nb'][0]),X(r['nb'][1]))+u8(len(r['stops']))+b''.join(u16(q['s'],X(q['n']),X(q['d'])) for q in r['stops'])+u16(X(r['metro']))
  R=r['rail']; b+=u8(1 if R else 0)
  if R: b+=u16(R['s'],R['x'],X(R['n']))+u8(R['r'],len(R['to']))+b''.join(u8(q['c'])+f(q['h'])+u16(X(q['t']),K.get(('T',q['t']),K[('T','EXPRESS')])) for q in R['to'])
  b+=u8(len(r['lines']))
  for l,q in enumerate(r['lines']):
    tt=(q['to']+q['to'])[:2]; b+=u16(X(q['n']))+f(q['len'])+u8(q['cars'])+u16(q['ph'],X(tt[0]),X(tt[1]))+u8(0 if 'bus' in q['k'] else 1)+u16(*[K[('V',c,l,j)] for j in range(4)])+u16(len(q['ev']))+b''.join(f(e['a'],e['b'])+u16(e['s'],e['x0'],e['x1'])+u8(e['d'],e['st']|e['bk']<<1) for e in q['ev'])
  b+=u8(len(r['piers']))+b''.join(u16(q['s'],q['x'],q['to'],q['tx'],X(q['n'])) for q in r['piers'])
  b+=u8(len(r['fare']))+u16(*r['fare']); ss=[s for s,q in enumerate(m['st']) if q['c']==c]; b+=u8(len(ss))+u16(*ss); C.append(b)
def H(t):
  h=2166136261
  for ch in t.encode(): h=((h^ch)*16777619)&0xffffffff
  return h
sg=b''.join(u16(q['s'],q['x'],q['w'],X(q['n']))+p('<I',H('s:'+q['key'])) for q in m['sights'])
spn=[k[1] for k in K if k[0]=='P']
pk=b''.join(u8(qc(q[0]))+u16(q[1],q[2],q[3],spn.index(q[4]))+D(q[5]) for q in m['pick'])
cr=b''.join(u16(X(q[0]))+f(q[1],q[2]) for q in m['cars'])
ms=D(m['intro'])+D(m['moon'][0])+D(m['moon'][1])+u16(*m['start'])+u16(*m['pads'])+u16(K[('W',0)],wtop,K[('W',1)],K[('O',0)])
im=[]
for q in m['im']:
  b=u8(q['h'],len(q['r'])|(128 if q.get('rtl') else 0))
  for l in q['r']:
    w=l['w'];hx=l['b'];n=int(hx,16) if hx else 0;tot=len(hx)*4; per=tot//q['h']; b+=u16(w)
    for y in range(q['h']):
      row=(n>>(tot-per*(y+1)))&((1<<per)-1); bits=[(row>>(per-1-x))&1 if x<per else 0 for x in range(w)]
      b+=bytes(sum(bits[i+j]<<j for j in range(8) if i+j<w) for i in range(0,w,8))
  im.append(b)
ch=set(''.join(t for t in strs if not t.startswith('\x01')))|set(chr(i) for i in range(32,97))
fo=P.ev("s=>BK.chars(s)",''.join(sorted(ch))); miss=[c for c in fo if fo[c] is None]; print('no glyph for',miss)
G=b'';n=0
for c in sorted(fo,key=ord):
  q=fo[c]
  if q is None: continue
  n+=1
  if 'r' in q: G+=u16(ord(c))+u8(q['w'])+bytes(q['r'])+bytes(18-13)
  else:
    bt=bytearray(18)
    for a,b_ in q['g']:
      if 0<=a<12 and 0<=b_<12: k=b_*12+a; bt[k>>3]|=1<<(k&7)
    G+=u16(ord(c))+u8(12)+bytes(bt)
assert max(map(ord,ch))<65536
def tab(L):
  o=p('<I',len(L));pos=4+4*len(L)+4;off=[];d=b''
  for x in L: off.append(pos+len(d));d+=x
  return o+b''.join(p('<I',x) for x in off)+p('<I',pos+len(d))+d
def strt(t):
  return b'\x01'+u16(int(t[1:])) if t.startswith('\x01') else t.encode()+b'\0'
secs=[tab([strt(t) for t in strs]),tab(S),tab(C),p('<I',len(m['sights']))+sg,tab(im),p('<I',n)+G,p('<I',len(m['pick']))+pk,cr,ms,p('<I',len(ix))+b''.join(p('<II',*q) for q in ix)]
secs=[x+bytes(-len(x)%4) for x in secs]; pos=4+4*len(secs);o=b'OBW1'
for x in secs: o+=p('<I',pos);pos+=len(x)
open('romfs/world.bin','wb').write(o+b''.join(secs)); print('world.bin',pos,'strings',len(strs),'images',len(im),P.errs)
open('sprites.h','w').write('// made by pack2.py\nenum{'+','.join('SP_'+n for n in spn)+',SP_N};\nstatic const unsigned short SPR_BLOB[SP_N]={'+','.join(str(K[('P',n)]) for n in spn)+'};\n')
