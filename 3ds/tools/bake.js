const BK={};
{const NONE=0xff000000|0;const SN=NONE>>>0;
const full={};
const setup=(s,night,sea,t)=>{S.st=s;S.x=-900;S.y=G;S.in=-1;S.cab=-1;S.ride=null;S.fare=null;S.sea=sea;S.t=(night?23:11)*600;NF=night?1:0;LITE=0;T=t;TC=0;FX=-1;S.q.t0=0;mode='play';VER=6;COL=2;PC.clear();const town=townOf(s);if(town&&town.sum&&sea===3)S.sea=1};
const crop=(w,h,x0=0,y0=0)=>{const o=new Uint16Array(w*h);for(let y=0;y<h;y++)for(let x=0;x<w;x++){const c=cb[(y+y0)*W+x+x0];o[y*w+x]=c===SN?0x0821:(v=>v===0x0821?0x0841:v)((c>>19&31)<<11|(c>>10&63)<<5|(c>>3&31))}return o};
BK.crop=crop;
// one street, all of it, from 120 pixels above the ground line up
BK.UP=132;
BK.street=(s,night,sea,t=100)=>{setup(s,night,sea,t);W=wid(s);H=128+BK.UP;OX=0;OY=-BK.UP;cb.fill(SN,0,W*H);P=UIP();BKH=()=>{};WRLD(s)?bakeSpace():bakeStreet();const r=crop(W,H);r.w=W;r.h=H;W=160;H=128;OX=OY=0;return r};
// what stands behind it: layers, each with its own speed
BK.BU=50;
BK.back=(s,night,sea,t=100)=>{setup(s,night,sea,t);const ww=wid(s);W=220+Math.ceil(ww*.46);H=128+BK.BU;OX=0;OY=-BK.BU*2;cb.fill(SN,0,W*H);const L=[];let par=.06;const h=()=>{const w=Math.min(W,204+Math.ceil(ww*par));const d=crop(w,H);if(d.some(v=>v!==0x0821))L.push({par,w,h:H,d});cb.fill(SN,0,W*H)};BKH=p=>{if(Math.abs(p-par)>.011){h();par=p}};
 if(WRLD(s)){OY=-BK.BU;bakeSpHills()}else{P=HZP();skyline0()}h();BKH=()=>{};W=160;H=128;OX=OY=0;return L};
BK.enc=a=>{const b=new Uint8Array(a.buffer);let s='';for(let i=0;i<b.length;i+=32768)s+=String.fromCharCode.apply(null,b.subarray(i,i+32768));return btoa(s)};
}
