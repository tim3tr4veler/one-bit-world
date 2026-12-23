import json,struct,zlib,base64,hashlib,sys,os
from multiprocessing import Process,Queue
B64=base64.b64decode
def blob(q):
  n=q['n'];small=n<=256
  import numpy as np
  def ix(b): a=np.frombuffer(B64(b),np.uint16); return a.astype(np.uint8).tobytes() if small else a.tobytes()
  til=B64(q['til'])
  h=struct.pack('<HHHHHHHHhh',q['w'],q['h'],q['y0'],q['K'],n,q['F'],len(til)//4,1 if small else 2,q.get('ax',0),q.get('ay',0))
  d=h+B64(q['pal'])+til+ix(q['idx'])+ix(q['td'])
  return struct.pack('<I',len(d))+zlib.compress(d,9)
def work(k,N,lst,meta,out):
  from bk import Pg
  P=Pg();f=open(out,'wb');ind=[]
  def put(key,q): b=blob(q);ind.append((key,f.tell(),len(b),hashlib.md5(b).hexdigest()));f.write(b)
  for i,s in enumerate(lst):
    put(('S',s),P.ev("s=>BK.S(s)",s))
    for j,q in enumerate(P.ev("s=>BK.Bk(s)",s)): put(('B',s,j,q['par']),q)
    for j,q in enumerate(P.ev("s=>B[s].map((_,i)=>BK.R(s,i))".replace('B[s]','BK.nb(s)'),s)): put(('R',s,j),q)
    if i%50==0: print(k,i,len(lst),f.tell()>>20,flush=True)
  if k==0:
    for c in range(66):
      put(('M',c),P.ev("c=>BK.map(c)",c))
      for l,L in enumerate(P.ev("c=>BK.veh(c)",c)):
        for j,q in enumerate(L): put(('V',c,l,j),q)
    for n,q in P.ev("()=>BK.sprites()").items(): put(('P',n),q)
    for n,q in P.ev("()=>BK.trains()").items(): put(('T',n),q)
    w=P.ev("()=>BK.world()"); put(('W',0,w['top']),w['big']);put(('W',1),w['small']);put(('O',0),P.ev("()=>BK.top()"))
  f.close();json.dump(ind,open(out+'.json','w'));print(k,'done',P.errs,flush=True)
if __name__=='__main__':
  n=1083;ps=[Process(target=work,args=(k,2,list(range(k,n,2)),0,'g%d.part'%k)) for k in(0,1)]
  [p.start() for p in ps];[p.join() for p in ps];print([p.exitcode for p in ps])
