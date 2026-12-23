{const C16=v=>(v>>19&31)<<11|(v>>10&63)<<5|(v>>3&31),SN=0xff000000;
// frames: [frame][look] -> Uint16Array. Gives one picture whose palette holds every look.
const tup=(fr,w,h)=>{const K=fr[0].length,F=fr.length,mp=new Map(),pal=[],idx=fr.map(()=>new Uint16Array(w*h));
 pal.push(...Array(K).fill(0x0821));{let a=0,b=0;for(let k=0;k<K;k++){a=(Math.imul(a^0x0821,0x01000193)+k*7919)|0;b=(Math.imul(b+0x0821,0x9E3779B1)^(b>>>15))|0}mp.set((a>>>0)*2097152+(b>>>11),0)}
 let n=1;for(let f=0;f<F;f++){const L=fr[f],o=idx[f];let last=-1,lp=-1;for(let i=0;i<w*h;i++){if(lp>=0){let same=1;for(let k=0;k<K;k++)if(L[k][i]!==L[k][lp]){same=0;break}if(same){o[i]=last;continue}}
  let a=0,b=0;for(let k=0;k<K;k++){const c=L[k][i];a=(Math.imul(a^c,0x01000193)+k*7919)|0;b=(Math.imul(b+c,0x9E3779B1)^(b>>>15))|0}const key=(a>>>0)*2097152+(b>>>11);let q=mp.get(key);if(q===undefined){q=n++;mp.set(key,q);for(let k=0;k<K;k++)pal.push(L[k][i])}o[i]=last=q;lp=i}}
 let y0=0;while(y0<h-1&&idx.every(o=>{for(let x=0;x<w;x++)if(o[y0*w+x])return false;return true}))y0++;
 const til=[];if(F>1)for(let by=0;by*8<h;by++)for(let bx=0;bx*8<w;bx++){let d=0;for(let j=by*8;j<Math.min(h,by*8+8)&&!d;j++)for(let i=bx*8;i<Math.min(w,bx*8+8);i++){const p=j*w+i;for(let f=1;f<F;f++)if(idx[f][p]!==idx[0][p]){d=1;break}if(d)break}
  if(d)til.push(bx,by)}
 const td=new Uint16Array(til.length/2*64*F);let t=0;for(let f=0;f<F&&F>1;f++)for(let q=0;q<til.length;q+=2)for(let j=0;j<8;j++)for(let i=0;i<8;i++){const x=til[q]*8+i,y=til[q+1]*8+j;td[t++]=x<w&&y<h?idx[f][y*w+x]:0}
 const E=BK.enc;return{w,h,y0,K,n,pal:E(new Uint16Array(pal)),idx:E(idx[0].slice(y0*w)),til:E(new Uint16Array(til)),td:E(td),F}};
const TS=[96,108,120,132];
BK.S=s=>{const fr=TS.map(t=>{const o=[];for(let e=0;e<4;e++)for(const n of[0,1])o.push(BK.street(s,n,e,t));return o});return tup(fr,wid(s),128+BK.UP)};
BK.Bk=s=>{const a=[];for(let e=0;e<4;e++)for(const n of[0,1])a.push(BK.back(s,n,e));const L=a[2];if(a.some(q=>q.length!==L.length))throw Error('layers '+s+' '+a.map(q=>q.length));return L.map((l,i)=>({par:l.par,...tup([a.map(q=>q[i].d)],l.w,l.h)}))};
BK.R=(s,i)=>{const b=B[s][i],a=[];for(const n of[0,1]){S.st=s;S.x=100;S.f=0;S.t=(n?23:11)*600;S.sea=1;NF=n;LITE=0;T=100;FX=-1;VER=6;COL=2;PC.clear();W=260;H=b.fl*46+24;OX=-2;OY=G-b.fl*46-12;cb.fill(SN,0,W*H);P=mk(0x3a4268,0x232a4a);{const oc=cls;P=flat(0x3a4268,0x232a4a,1)}bakeInside(b);a.push(BK.crop(W,H));W=160;H=128;OX=OY=0}return tup([a],260,b.fl*46+24)};
// small pictures: day and night
BK.spr=(fn,w,h,ox,oy,s=8)=>{const a=[];for(const n of[0,1]){S.st=s;S.sea=1;S.t=(n?23:11)*600;S.x=-900;S.in=-1;NF=n;LITE=0;T=100;FX=-1;VER=6;COL=2;PC.clear();W=w;H=h;OX=-ox;OY=-oy;VOX=OX;VOY=OY;cb.fill(SN,0,W*H);P=mk(0xc8b898,0x8a5a3a,null);const sh=0;fn();a.push(BK.crop(W,H));W=160;H=128;OX=OY=0;BC=null}
 let x0=w,x1=-1,y0=h,y1=-1;for(const q of a)for(let i=0;i<w*h;i++)if(q[i]!==0x0821){const x=i%w,y=i/w|0;x0=Math.min(x0,x);x1=Math.max(x1,x);y0=Math.min(y0,y);y1=Math.max(y1,y)}if(x1<0){x0=y0=x1=y1=0}
 const cw=x1-x0+1,ch=y1-y0+1,c=q=>{const o=new Uint16Array(cw*ch);for(let y=0;y<ch;y++)for(let x=0;x<cw;x++)o[y*cw+x]=q[(y+y0)*w+x+x0];return o};return{...tup([a.map(c)],cw,ch),ax:x0-ox,ay:y0-oy}};
const RK_=['EUROSTAR'];
BK.sprites=()=>{const o={},one=(n,...a)=>o[n]=BK.spr(...a);
 for(let k=0;k<12;k++)for(let f=0;f<3;f++)one('p'+k+'_'+f,()=>person(k,0,0,f,0),40,40,20,30);
 for(let f=0;f<3;f++)one('g'+f,()=>{BC=dude(0,1);blit(guy(f),-4,-16,0)},40,40,20,30);
 for(let k=0;k<19;k++)if(k!==16&&k!==17||k<18)for(const d of[0,1])for(const m of[0,1])try{one('c'+k+'_'+d+'_'+m,()=>carDraw(k,0,0,m,{v:0,n:1,dark:d}),160,80,80,60)}catch(e){o['c'+k+'_'+d+'_'+m]=o['c1_'+d+'_'+m]}
 for(const m of[0,1])one('taxi1_'+m,()=>carDraw(0,0,0,m,{v:0,hail:1}),160,80,80,60);
 one('helm',()=>helmet(0,0),40,40,20,20);
 one('coin',()=>{P=mk(0xe8c040,0xe05040,0xffd050);blit(COIN[0],-2,0)},20,20,8,8);one('coin1',()=>{P=mk(0xe8c040,0xe05040,0xffd050);blit(COIN[1],-2,0)},20,20,8,8);
 one('cone',()=>{P=flat(0xf07a28,0xf07a28);rect(-4,0,9,2);for(let i=0;i<4;i++)rect(-(3-i>>1)-1,-2*i-2,(3-i>>1)*2+2,i===1?1:2)},30,30,15,15);
 PIG.forEach((q,i)=>one('pig'+i,()=>{P=mk(0xe8c040,0xe05040,0xffd050);blit(q,0,-4)},30,30,10,15));SQ.forEach((q,i)=>one('sq'+i,()=>{P=mk(0xe8c040,0xe05040,0xffd050);blit(q,0,-5)},30,30,10,15));
 one('cat',()=>blit(CAT,-4,-6),30,30,15,20);one('sax',()=>blit(SAX,0,-8),30,30,15,20);
 one('mynah',()=>{P=mk(0xe8c040,0xe05040,0xffd050);blit(['.##...','####..','.#####','..####','..#.#.'],-3,-5,0)},30,30,15,20);
 one('mask',()=>{P=mk(0xe8c040,0xe05040,0xffd050);disc(0,-4,4);px(-2,-5,0);px(2,-5,0);rect(-3,-7,2,1,0);rect(2,-7,2,1,0);rect(-1,-2,3,1,0)},30,30,15,20);
 one('kite',()=>{P=mk(0xe8c040,0xe05040,0xffd050);tri(-5,-13,10,6);for(let j=0;j<6;j++)rect(-5+j,-6+j,11-j*2,1);line(0,0,8,-2)},40,40,20,25);
 one('lost',()=>{P=mk(0xe8c040,0xe05040,0xffd050);disc(0,-4,3);px(0,-4,0)},30,30,15,20);
 one('jet',()=>{P=flat(0xf8f8fc,0x2a5a9a);JET.map(l=>[...l].map(c=>c+c+c).join('')).flatMap(l=>[l,l,l]).forEach((l,j)=>{for(let i=0;i<l.length;i++)if(l[i]==='#')px(i,j)});for(let i=0;i<7;i++)rect(16+i*4,10,2,2,0)},80,50,10,5);
 for(let k=0;k<3;k++){one('rk'+k,()=>rkDraw(0,0,k,0),80,140,40,60);one('rkf'+k,()=>rkDraw(0,0,k,1),80,140,40,60)}one('ship',()=>rkDraw(0,0,0,0,1),80,60,40,30);
 [[14,0],[18,1],[24,2]].forEach(([q,k])=>one('pl'+k,()=>planet(0,0,q,k),80,80,40,40));
 one('kid',()=>{BC=dude(0,1);blit(HEAD,-4,-4,0)},30,30,15,15);
 return o};
BK.trains=()=>{const o={};for(const n of new Set([...RAILS.map(e=>e.t),'EXPRESS']))o[n]=BK.spr(()=>bakeTrain({t:n}),260,60,0,-70);return o};
BK.veh=c=>{const st=ST.findIndex((_,s)=>cityOf(s)===c);return linesOf(c).map((L,l)=>{const o=[];for(const d of[-1,1])for(const stop of[0,1])o.push(BK.spr(()=>tvDraw({L,l,i:0,x:0,d,stop},0),160,100,80,-40+0,st));return o})};
// ---- city map, whole ----
BK.map=c=>{P=UIP();const s0=[8,NEFT,CHA][c]??(TB+(c-3)*4);BKM=1;S.st=s0;S.x=300;S.in=-1;S.sea=1;S.t=11*600;NF=0;T=100;FX=-1;LITE=0;VER=6;COL=2;PC.clear();S.got={};S.way=null;S.fare=null;S.cab=-1;msel=0;mview=0;page=0;mz=2;txi=0;const o=new Uint16Array(320*224);
 for(let i=0;i<60;i++){mcx=0;mcy=0;const l=MAPS[c]&&MAPS[c].lid;mapView0();if(MAPS[c]&&MAPS[c].lid&&MAPS[c].lid===l)break}
 for(const X of[0,160])for(const Y of[-9,91,133]){mcx=X;mcy=Y;mapView0();for(let y=9;y<109;y++)for(let x=0;x<160;x++){const b=y+Y;if(b>=0&&b<224)o[b*320+x+X]=C16(cb[y*W+x])}}
 BKM=0;mcx=null;return tup([[o]],320,224)};
BK.world=()=>{const z=5,w=1800,h=840,top=430,o=new Uint16Array(w*h);for(let y=0;y<h;y++)for(let x=0;x<w;x++)o[y*w+x]=C16(wCol(-180+x/z,(top-y)/(z*WY))[1]);const g=new Uint16Array(160*120);for(let y=0;y<120;y++)for(let x=0;x<160;x++){const q=.445;g[y*160+x]=C16(wCol((x/q-180+10+540)%360-180,14+(66-y)/(q*WY))[1])}return{big:tup([[o]],w,h),top,small:tup([[g]],160,120)}};
BK.top=()=>{const k=[];for(const n of[0,1]){S.t=(n?21:11)*600;NF=n;T=10;W=200;H=128;VER=6;COL=2;PC.clear();fb.fill(0);cb.fill(SN);const lb=0;viewTop();k.push(BK.crop(200,128));W=160;H=128}return tup([k],200,128)};
// ---- everything that is not a picture ----
const U=t=>{t=String(t);return t.toUpperCase()};
BK.nb=s=>B[s];
BK.meta=()=>{S=fresh();S.got={};S.money=0;COL=2;VER=6;T=0;const IM=Object.keys(IMGT),o={im:IM.map(k=>IMGT[k])},LX=t=>{const i=IM.indexOf(t);return i>=0?'\x01'+i:t};
 const dl=(st,who,ls)=>{S.st=st;S.loc=0;say(who,ls);const e=dlg;S.loc=1;say(who,ls);const l=dlg;dlg=null;S.loc=0;return{w:U(e.who),l:e.ls.map(U),lw:U(l.who),ll:l.ls.map(q=>IMGT[q]?LX(q):U(q))}};
 const talk=(n,st)=>{S.st=st;const get=f=>{const r=[];for(const L of[0,1]){S.loc=L;dlg=null;f();r.push(dlg);dlg=null}S.loc=0;return{w:U(r[0].who),l:r[0].ls.map(U),lw:U(r[1].who),ll:r[1].ls.map(q=>IMGT[q]?LX(q):U(q))}};
  const Q={rosa:'cat',dex:'sax',sal:'mus',zhao:'bird',mei:'mask',lily:'lion',sevda:'saf',murad:'kite'}[n.id]||(/^t\d/.test(n.id)?n.id:null);const R={cat:25,sax:25,mus:20,bird:30,mask:25,lion:20,saf:25,kite:20};
  if(Q){const d=[];for(let i=0;i<4;i++){S.q=fresh().q;S.q[Q]=i;d.push(get(()=>n.talk()))}S.q=fresh().q;return{q:Q,rew:R[Q]||25,boost:/mus|saf/.test(Q)?1:0,d}}
  if(n.id==='wu'){const d=[];S.q=fresh().q;d.push(get(()=>n.talk()));S.q.lion=1;d.push(get(()=>n.talk()));S.q.lion=0;S.q.mus=1;d.push(get(()=>n.talk()));S.q=fresh().q;return{q:'wu',rew:0,boost:0,d}}
  if(n.id==='bazar'){const d=[];S.q=fresh().q;d.push(get(()=>n.talk()));S.q.saf=1;d.push(get(()=>n.talk()));S.q=fresh().q;return{q:'bazar',rew:0,boost:0,d}}
  if(n.id==='desk'){const d=[];S.ticket=0;S.money=120;d.push(get(()=>n.talk()));S.ticket=1;d.push(get(()=>n.talk()));S.ticket=0;S.money=5;d.push(get(()=>n.talk()));S.money=0;return{q:'desk',rew:0,boost:0,d}}
  return{q:'',rew:0,boost:n.id==='rauf'?1:0,d:[get(()=>n.talk())]}};
 const spk=Object.fromEntries(SIGHTS.map((m,i)=>[m.key,i]));o.sights=SIGHTS.map(m=>({s:m.s,x:m.x,w:m.w,n:U(m.name),key:m.key}));
 const mp=(s,x)=>{const v=mpos(s,x);return[Math.round(v[0]*2),Math.round(v[1]*2)]};
 S.x=0;S.y=G;S.cabs=fresh().cabs;
 o.st=ST.map((q,s)=>{S.st=s;S.x=0;const w=wid(s),c=cityOf(s),isP=PED.includes(s);const T0=T;T=0;
  const tr=WRLD(s)?[]:traffic().map(v=>v),T1=T;const p0=peds().map(p=>p.x);T=1000;const p1=peds();T=0;const tr1=[];
  const r={n:U(q[0]),sub:U(q[1]),c,w,ped:isP?1:0,world:WRLD(s),pad:isPad(s)?1:0,ave:isAve(s)?1:0,cones:WRLD(s)?[]:coneList(),tr:tr.map(v=>({k:v.k,d:v.d,v:v.v,n:v.n,dark:v.dark,x:v.x+120})),
   pd:peds().map((p,i)=>{const h=hs(s,p.i,5);return{x:(h>>3)%w,v:p.d*(.25+(h>>14)%4*.08),k:p.k,i:p.i}}),
   av:avs(s).map(a=>({x:a[0],n:U(a[1]),to:a[2],tx:a[3],ped:PED.includes(a[2])?1:0})),
   lk:LINK.filter(l=>l.s===s).map(l=>({x:l.x,to:l.to,tx:l.tx,t:U(l.t),foot:l.foot?1:0,gate:l.gate?1:0,kind:l.fun?(l.kind?2:1):l.t==='FUNICULAR'?1:l.t==='FERRY'?3:0,up:l.up?1:0,rt:l.rt?1:0,col:l.col||0xc83a30})),
   stops:0,sub_:stops0(s).includes(s)?1:0,
   mon:MON[s].map(m=>({x:m.x,w:m.w,n:U(m.name||''),ns:m.ns?1:0,say:m.ns||!m.say?null:dl(s,m.name,[m.say]),sg:spk[m.key]??-1,act:/^spair/.test(m.key)?1:PADK.includes(m.key)||/^m[nr]land$/.test(m.key)?2:0,look:/^(stad|zoo|msg|ferry|cycl|olym|deniz)$/.test(m.key)?1:0})),
   b:B[s].map(b=>{const nq=NPC.filter(n=>n.b&&n.b===b.key);const pp=[];for(let f=0;f<b.fl;f++){const R=resident(b,f);if(R)pp.push({f,x:R.x,k:R.k,pk:b.r+f*5,who:1})}
     return{x:b.x,w:b.w,h:b.h,door:b.door,fl:b.fl,lad:b.lad||0,nd:b.nd?1:0,nr:b.nr?1:0,food:b.shop&&FOOD.includes(b.shop)?1:0,shop:b.shop?1:0,n:U(b.name||''),r:b.r,sg:spk[b.key]??-1,
     bed:/home|hotel|inn/.test(b.key)?1:0,gate:/term|gyd|pek|^air_/.test(b.key)?1:0,tower:b.key==='tower'?1:0,say:b.say?dl(s,b.name,[b.say]):b.shop?(FOOD.includes(b.shop)?dl(s,b.shop,["Come back when you've got two dollars, pal."]):null):null,buy:b.shop&&FOOD.includes(b.shop)?dl(s,b.shop,["Hot and fresh. You'll run faster for a bit."]):null,
     flg:[...Array(b.fl)].map((_,f)=>flight(b,f)?1:0),pp,npc:nq.map(n=>({f:n.f,x:n.x,k:n.k,t:talk(n,s)})),
     coin:[...Array(b.fl)].map((_,f)=>{const c=coinIn(b,f);return c?c.x:-1}),rc:(c=>c?c.x:-1)(coinRoof(b))}}),
   npc:NPC.filter(n=>n.s===s).map(n=>({x:n.x,k:n.k,t:talk(n,s)})),
   cab:S.cabs.filter(c=>c.s===s).map(c=>({x:c.x,k:c.k|0})),
   mp:[...Array(33)].map((_,i)=>c>65?[0,0]:mp(s,w*i/32))};T=T0;return r});
 o.city=CITY.map((c,i)=>{const s0=ST.findIndex((_,s)=>cityOf(s)===i);S.st=s0;const to=c.a?SP[c.a]:null,R=RST[i];let pool=new Set(),hs0=[];
  const ss=ST.map((_,s)=>s).filter(s=>cityOf(s)===i);
  // each street may have its own talk
  const pools=[],pm={},ps={};for(const s of ss){S.st=s;S.loc=0;const E=chat();S.loc=1;const L=chat();S.loc=0;const k=E.length+'|'+E[0]+'|'+E[E.length-1]+'|'+L.length+'|'+L[0]+(s===MOTT||s===CANAL?'z':'');if(pm[k]===undefined){pm[k]=pools.length;pools.push({e:E.map(t=>dl(s,'PASSERBY',[t])),l:L.map(t=>dl(s,'PASSERBY',[t]))})}ps[s]=pm[k]}
  S.st=s0;const nb=dl(s0,'NEIGHBOR',['x']),un=dl(s0,'PASSERBY',['x']),st=i>65?[]:stops0(s0);
  return{n:U(c.n),lo:c.lo,la:c.la,z:c.z||0,sp:c.sp?1:0,hi:U(c.hi||''),as:to?to.s:-1,ax:to?to.door??to.x+(to.w>>1):0,pools,ps:Object.entries(ps).map(([a,b])=>[+a,b]),nb:[nb.w,nb.lw],stops:st.map(s=>({s,n:U(i&&(METRO[s]||METRO3[s])||ST[s][0]),d:U(i&&s<TB?ST[s][0]:ST[s][1])})),metro:U(['SUBWAY','BAKI METRO','BEIJING SUBWAY'][i]||(TOWN[i-3]||{}).metro||''),
   rail:R?{s:R.s,x:R.x,n:U(R.n),r:R.p?12:20,to:railOf(i).map(e=>({c:e.to,h:e.h,t:e.t}))}:null,
   qt:TOWN[i-3]?1:0,
   lines:i>65?[]:linesOf(i).map(L=>({n:U(lname(L)),k:L.k,c:L.c,len:L.len,cars:L.cars,ph:L.n.length*97,to:L.to.map(U),ev:L.ev.map(e=>({a:e.t0,b:e.t1,s:e.s,x0:e.x0,x1:e.x1,d:e.d,st:e.stop?1:0,bk:e.back|0}))})),fare:i>65?[]:([SUBS,FARES2,FARES3][i]||(b=>[b,b+2,b+3,...[...Array(9)].map((_,k)=>XB+(i-3)*12+k)])(TB+(i-3)*4)),piers:(i>65?[]:(linesOf(i),PIERS[i])).map(p=>({s:p.s,x:p.x,to:p.to,tx:p.tx,n:U(p.n),c:p.c})),
   lb:i>65?null:(l=>l?[l.dx,l.dy]:null)(wLabels()[i])}});
 const D=(st,w,l)=>dl(st,w,[l]);
 o.pick=[['cat',CANAL,SP.cat.x+16,SP.cat.h,'cat',D(CANAL,'PICKLES',"Mrrp. (She climbs into your jacket. Take her to Rosa on Bleecker St.)")],['bird',WALL2,SP.wt3.x+18,SP.wt3.h,'mynah',D(WALL2,'MYNAH BIRD',"Hero! Hero! (He hops on your hat. Take him to Uncle Zhao in the hutongs.)")],['mask',HUT,880,0,'mask',D(HUT,'YOU',"One red opera mask, a bit wet. Back to the Liyuan Theatre, Zhushikou.")],['kite',NIZ,SP.kite.x+16,SP.kite.h,'kite',D(NIZ,'YOU',"One kite, a little torn. Murad is on the Bulvar, by the water.")],['sax',PIER,15,0,'sax',D(PIER,'YOU',"One slightly damp saxophone. Back to the Blue Room, W 125 St.")],...TOWN.map((c,i)=>['t'+i,TB+i*4+2,486,0,'lost',D(TB+i*4+2,'YOU',c.lost.f)])];
 o.cars=[...Array(19)].map((_,k)=>CAR[k]?[CAR[k][0],CAR[k][1],CAR[k][2]]:['CAR',2.5,.06]);
 o.intro=dl(BLEECK,'YOU',["New hat. Five dollars. The whole world.","Walk with the pad. A talks and opens doors. B jumps.","The map is below. Touch a place and I'll find the way."]);
 o.moon=[dl(MOON,'YOU',["I'm on the Moon. In this hat. Mom won't believe it."]),dl(MARS,'YOU',["Mars! It smells like an old match box. Even through the helmet."])];
 o.start=[BLEECK,350,PORT_,MOON,MARS,RENT];
 o.pads=PADK.map(k=>SP[k].x+(SP[k].w>>1));
 return o};
BK.qsay=i=>{const L=TOWN[i].lost;return[0,L.f||L.got||L.g||L.p||'']};
BK.chars=str=>{const o={};for(const ch of str){let c='';if(F[ch]!==undefined||WG[ch]){W=24;H=24;OX=-8;OY=-8;fb.fill(0,0,W*H);COL=0;text(ch,0,0);const w=WG[ch]?6:4;const r=[];for(let y=0;y<13;y++){let v=0;for(let x=0;x<6;x++)if(fb[(y+4)*W+x+8])v|=1<<x;r.push(v)}o[ch]={w,r};COL=2;W=160;H=128;OX=OY=0}else if(HZ[ch])o[ch]={w:12,g:glyph(ch)};else o[ch]=null}return o};
}
