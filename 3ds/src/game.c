// One-bit World - the game itself, in plain C.
// Pictures, streets and texts are made from the browser game by the tools in tools/.
#include "plat.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "zlib.h"
#include "sprites.h"
#define G 106
#define TR 0x0821            // the see-through color
#define NST 1200
#define PI 3.14159265f
#define RGB(r,g,b) (u16_)(((r)>>3)<<11|((g)>>2)<<5|((b)>>3))
#define HEX(c) RGB(((c)>>16)&255,((c)>>8)&255,(c)&255)
u16_ top_px[2][VW*VH],bot_px[BW*BH];
static char err[96]; const char*game_error(void){return err[0]?err:0;}
static float clampf(float v,float a,float b){return v<a?a:v>b?b:v;}
static int clampi(int v,int a,int b){return v<a?a:v>b?b:v;}
static float fmodp(float v,float m){v=fmodf(v,m);return v<0?v+m:v;}
static unsigned hsn(int n,const int*v){u32_ h=2166136261u;for(int i=0;i<n;i++){h^=(u32_)(v[i]+77);h*=16777619u;h^=h>>13;}h=(h^h>>15)*2246822507u;return(h^h>>13)>>1;}
static unsigned hs(int a,int b){int v[2]={a,b};return hsn(2,v);}

// ---------- reading the data ----------
static u8_*WD; static u32_ sec[16]; static const u8_*rp;
static unsigned r8(void){return *rp++;} static int ri8(void){return(int8_t)*rp++;}
static unsigned r16(void){unsigned v=rp[0]|rp[1]<<8;rp+=2;return v;} static int ri16(void){return(int16_t)r16();}
static u32_ r32(void){u32_ v=rp[0]|rp[1]<<8|rp[2]<<16|(u32_)rp[3]<<24;rp+=4;return v;}
static float rf(void){u32_ v=r32();float f;memcpy(&f,&v,4);return f;}
static u32_ at32(const u8_*p){return p[0]|p[1]<<8|p[2]<<16|(u32_)p[3]<<24;}
static const u8_*item(int s,int i){const u8_*b=WD+sec[s];return b+at32(b+4+4*i);}
static const char*str(int i){return(const char*)item(0,i);}

typedef struct{int w,h,y0,K,n,F,nt,wide,ax,ay;u16_*pal,*til,*lut;u8_*ix,*td;int key,fr;void*mem;}Img;
static void img_free(Img*m){free(m->mem);free(m->lut);memset(m,0,sizeof*m);}
static int img_load(Img*m,int id){
  img_free(m); u32_ off,len; {const u8_*p=WD+sec[9]+4+8*id;off=at32(p);len=at32(p+4);}
  u8_*z=malloc(len); if(!z){snprintf(err,96,"OUT OF MEMORY");return 0;}
  if(!plat_read(1,off,len,z)){free(z);snprintf(err,96,"CANNOT READ PICTURE %d",id);return 0;}
  uLongf raw=at32(z); u8_*d=malloc(raw+4); if(!d){free(z);snprintf(err,96,"OUT OF MEMORY");return 0;}
  if(uncompress(d,&raw,z+4,len-4)!=Z_OK){free(z);free(d);snprintf(err,96,"BAD PICTURE %d",id);return 0;}
  free(z); const u16_*h=(u16_*)d; m->w=h[0];m->h=h[1];m->y0=h[2];m->K=h[3];m->n=h[4];m->F=h[5];m->nt=h[6];m->wide=h[7]==2;m->ax=(int16_t)h[8];m->ay=(int16_t)h[9];
  m->mem=d;m->pal=(u16_*)(d+20);m->til=m->pal+m->n*m->K;m->ix=(u8_*)(m->til+m->nt*2);m->td=m->ix+m->w*(m->h-m->y0)*(m->wide?2:1);
  m->lut=malloc(m->n*2);m->key=-1;m->fr=0;return 1;}
static u16_ mix(u16_ a,u16_ b,int t){ // t 0..32
  u32_ x=(a|(u32_)a<<16)&0x07e0f81f,y=(b|(u32_)b<<16)&0x07e0f81f;x=(x+((y-x)*t>>5))&0x07e0f81f;return x|x>>16;}
static int NQ=0,SEASON=1; // night 0..16, season 0..3
static void img_look(Img*m){int k=m->K==1?0:NQ*4+(m->K==8?SEASON:0);if(m->key==k)return;m->key=k;
  if(m->K==1){memcpy(m->lut,m->pal,m->n*2);return;}
  int e=m->K==8?SEASON*2:0;const u16_*p=m->pal+e;for(int i=0;i<m->n;i++,p+=m->K){u16_ a=p[0],b=p[1];m->lut[i]=a==b||NQ==0?a:NQ==16?b:a==TR||b==TR?(NQ>8?b:a):mix(a,b,NQ*2);}}
// things that move in a picture: a few small squares are swapped
static void img_frame(Img*m,int f){if(m->F<2||f==m->fr||!m->mem)return;m->fr=f;int bp=m->wide?2:1;const u8_*s=m->td+(size_t)f*m->nt*64*bp;
  for(int t=0;t<m->nt;t++,s+=64*bp){int x=m->til[t*2]*8,y=m->til[t*2+1]*8-m->y0,n=m->w-x<8?m->w-x:8;for(int j=0;j<8;j++)if(y+j>=0&&y+j<m->h-m->y0)memcpy(m->ix+((y+j)*m->w+x)*bp,s+j*8*bp,n*bp);}}

// ---------- drawing ----------
static u16_*C;static int CW,CH;
static void to(u16_*p,int w,int h){C=p;CW=w;CH=h;}
static void blit(Img*m,int x,int y,int flip){if(!m->mem)return;img_look(m);y+=m->y0;int h=m->h-m->y0,w=m->w,y0=y<0?-y:0,y1=y+h>CH?CH-y:h,x0=x<0?-x:0,x1=x+w>CW?CW-x:w;if(x0>=x1)return;const u16_*L=m->lut;
  for(int j=y0;j<y1;j++){u16_*d=C+(y+j)*CW+x+x0;int n=x1-x0;
    if(flip){if(m->wide){const u16_*s=(u16_*)m->ix+j*w+w-1-x0;while(n--){u16_ c=L[*s--];if(c!=TR)*d=c;d++;}}else{const u8_*s=m->ix+j*w+w-1-x0;while(n--){u16_ c=L[*s--];if(c!=TR)*d=c;d++;}}}
    else if(m->wide){const u16_*s=(u16_*)m->ix+j*w+x0;while(n--){u16_ c=L[*s++];if(c!=TR)*d=c;d++;}}
    else{const u8_*s=m->ix+j*w+x0;while(n--){u16_ c=L[*s++];if(c!=TR)*d=c;d++;}}}}
static void rect(int x,int y,int w,int h,u16_ c){int a=x<0?0:x,b=x+w>CW?CW:x+w,e=y+h>CH?CH:y+h;for(int j=y<0?0:y;j<e;j++)for(int i=a;i<b;i++)C[j*CW+i]=c;}
static void px(int x,int y,u16_ c){if((unsigned)x<(unsigned)CW&&(unsigned)y<(unsigned)CH)C[y*CW+x]=c;}
static void disc(int x,int y,int r,u16_ c){for(int j=-r;j<=r;j++)for(int i=-r;i<=r;i++)if(i*i+j*j<=r*r+1)px(x+i,y+j,c);}
static void ring(int x,int y,int r,u16_ c){for(int i=0;i<r*7;i++){float a=i*2*PI/(r*7);px(x+(int)roundf(cosf(a)*r),y+(int)roundf(sinf(a)*r),c);}}
static void line(int x0,int y0,int x1,int y1,int w,u16_ c){int n=abs(x1-x0)>abs(y1-y0)?abs(x1-x0):abs(y1-y0);if(!n)n=1;if(n>4000)return;for(int i=0;i<=n;i++)rect(x0+(x1-x0)*i/n-(w>>1),y0+(y1-y0)*i/n-(w>>1),w,w,c);}
static void box(int x,int y,int w,int h,u16_ f,u16_ e){rect(x,y,w,h,e);rect(x+1,y+1,w-2,h-2,f);}
// letters: small ones 3x5 with accents, Chinese, Japanese and Korean 12x12
static const u8_*FNT;static int NF_;
static int utf(const char**s){const u8_*p=(const u8_*)*s;int c=*p++;if(c>=0xf0){c=(c&7)<<18|(p[0]&63)<<12|(p[1]&63)<<6|(p[2]&63);p+=3;}else if(c>=0xe0){c=(c&15)<<12|(p[0]&63)<<6|(p[1]&63);p+=2;}else if(c>=0xc0){c=(c&31)<<6|(p[0]&63);p++;}*s=(const char*)p;return c;}
static const u8_*glyph(int c){int a=0,b=NF_-1;while(a<=b){int m=(a+b)>>1;const u8_*g=FNT+m*21;int v=g[0]|g[1]<<8;if(v==c)return g;if(v<c)a=m+1;else b=m-1;}return 0;}
static int big(const char*s){while(*s){int c=utf(&s);const u8_*g=glyph(c);if(g&&g[2]==12)return 1;}return 0;}
static int tw(const char*s){int w=-1;while(*s){const u8_*g=glyph(utf(&s));w+=g?g[2]:4;}return w<0?0:w;}
static int chr_(int c,int x,int y,u16_ col,int B){const u8_*g=glyph(c);if(!g)return B?6:4;const u8_*r=g+3;if(g[2]==12){for(int j=0;j<12;j++)for(int i=0;i<12;i++){int k=j*12+i;if(r[k>>3]>>(k&7)&1)px(x+i,y+j,col);}return 12;}
  int o=B?3:0;for(int j=0;j<13;j++)for(int i=0;i<6;i++)if(r[j]>>i&1)px(x+i,y+j-4+o,col);return g[2];}
static int text(const char*s,int x,int y,u16_ c){int B=big(s);while(*s)x+=chr_(utf(&s),x,y,c,B);return x;}
static void text2(const char*s,int x,int y,u16_ c){while(*s){const u8_*g=glyph(utf(&s));if(g)for(int j=0;j<13;j++)for(int i=0;i<6;i++)if(g[3+j]>>i&1)rect(x+i*2,y+(j-4)*2,2,2,c);x+=(g?g[2]:4)*2;}}
static void textc(const char*s,int x,int y,u16_ c){text(s,x-tw(s)/2,y,c);}
static void fit(const char*s,int x,int y,int w,u16_ c){int B=big(s),e=x+w;while(*s){const char*q=s;int k=utf(&q);const u8_*g=glyph(k);if(x+(g?g[2]:4)>e+1)return;x+=chr_(k,x,y,c,B);s=q;}}
static void label(const char*s,int x,int y){int w=tw(s);x=clampi(x-w/2,3,CW-w-3);y=clampi(y,3,CH-9);rect(x-3,y-3,w+6,11,HEX(0x1b2140));rect(x-2,y-2,w+4,9,HEX(0xfff2cf));text(s,x,y,HEX(0x1b2140));}
#define CRM HEX(0xfff2cf)
#define NVY HEX(0x1b2140)
#define GLD HEX(0xffd64a)

// ---------- the world ----------
typedef struct{const u8_*p;}Dlg;   // who, lines
typedef struct{int q,rew,boost,n;const u8_*d[4];}Talk;
typedef struct{int f,x,k,pk;int npc;Talk t;}Per;
typedef struct{int x,w,h,door,lad,name,fl,flags;u32_ r;int sg;const u8_*say,*buy;int room;u8_ flg[6];int16_t coin[6];int rc,np;Per p[10];}Bld;
typedef struct{int x,name,to,tx,ped;}Av;
typedef struct{int x,to,tx,name,foot,gate,kind,up,rt;u16_ col;}Lk;
typedef struct{int x,w,name,f,sg;const u8_*say;}Mon;
typedef struct{int k,d,x,dark;float v;}Tr;
typedef struct{int x,k,i;float v;}Pd;
typedef struct{int id,name,sub,c,w,flags,blob,nb,pool;struct{float par;int blob;}bk[6];int nc,co[24],nt;Tr tr[24];int npd;Pd pd[32];int nav;Av av[14];int nl;Lk lk[24];int nm;Mon m[40];int nbd;Bld b[48];int npc;struct{int x,k;Talk t;}n[6];int16_t mp[33][2];}Strip;
#define F_PED(s) ((s)->flags&1)
#define F_WORLD(s) ((s)->flags>>1&3)
#define F_PAD(s) ((s)->flags>>3&1)
#define F_AVE(s) ((s)->flags>>4&1)
#define F_SUB(s) ((s)->flags>>5&1)
static const u8_*rdlg(void){const u8_*p=rp;r16();r16();int n=r8();rp+=4*n;return n?p:0;}
static void rtalk(Talk*t){t->q=r8();t->rew=r8();t->boost=r8();t->n=r8();for(int i=0;i<t->n;i++){const u8_*d=rdlg();if(i<4)t->d[i]=d;}}
static struct{int s,x,k;}cabs[2600];static int ncab;
static void strip_read(Strip*t,int id,int cabonly){
  memset(t,0,sizeof*t);t->id=id;rp=item(1,id);t->name=r16();t->sub=r16();t->c=r8();t->w=r16();t->flags=r8();t->blob=r16();
  int n=r8();for(int i=0;i<n;i++){float p=r16()/1000.f;int b=r16();if(i<6){t->bk[i].par=p;t->bk[i].blob=b;t->nb=i+1;}}
  n=r8();for(int i=0;i<n;i++){int v=r16();if(i<24){t->co[i]=v;t->nc=i+1;}}
  n=r8();for(int i=0;i<n;i++){Tr q;q.k=r8();q.d=ri8();q.v=r8()/100.f;q.dark=r8();q.x=r16();if(i<24){t->tr[i]=q;t->nt=i+1;}}
  n=r8();for(int i=0;i<n;i++){Pd q;q.x=r16();q.v=ri16()/1000.f;q.k=r8();q.i=r8();if(i<32){t->pd[i]=q;t->npd=i+1;}}
  n=r8();for(int i=0;i<n;i++){Av q;q.x=r16();q.name=r16();q.to=r16();q.tx=r16();q.ped=r8();if(i<14){t->av[i]=q;t->nav=i+1;}}
  n=r8();for(int i=0;i<n;i++){Lk q;q.x=r16();q.to=r16();q.tx=r16();q.name=r16();q.foot=r8();q.gate=r8();q.kind=r8();q.up=r8();q.rt=r8();q.col=r16();if(i<24){t->lk[i]=q;t->nl=i+1;}}
  n=r8();for(int i=0;i<n;i++){Mon q;q.x=ri16();q.w=r16();q.name=r16();q.f=r8();q.sg=ri16();q.say=rdlg();if(i<40){t->m[i]=q;t->nm=i+1;}}
  n=r8();static Bld junk;for(int i=0;i<n;i++){Bld*b=i<48?&t->b[i]:&junk;memset(b,0,sizeof*b);b->x=r16();b->w=r16();b->h=r16();b->door=r16();b->lad=r16();b->name=r16();b->fl=r8();b->flags=r8();b->r=r32();b->sg=ri16();b->say=rdlg();b->buy=rdlg();b->room=r16();
    for(int f=0;f<b->fl;f++)b->flg[f]=r8();for(int f=0;f<b->fl;f++)b->coin[f]=ri16();b->rc=ri16();
    int m=r8();for(int j=0;j<m;j++){Per q;memset(&q,0,sizeof q);q.f=r8();q.x=r8();q.k=r8();q.pk=r16();if(b->np<10)b->p[b->np++]=q;}
    m=r8();for(int j=0;j<m;j++){Per q;memset(&q,0,sizeof q);q.f=r8();q.x=r8();q.k=r8();q.npc=1;rtalk(&q.t);if(b->np<10)b->p[b->np++]=q;}
    if(i<48)t->nbd=i+1;}
  n=r8();for(int i=0;i<n;i++){int x=r16(),k=r8();Talk q;memset(&q,0,sizeof q);rtalk(&q);if(i<6){t->n[i].x=x;t->n[i].k=k;t->n[i].t=q;t->npc=i+1;}}
  n=r8();for(int i=0;i<n;i++){int x=r16(),k=r8();if(cabonly&&ncab<2600){cabs[ncab].s=id;cabs[ncab].x=x;cabs[ncab].k=k;ncab++;}}
  for(int i=0;i<33;i++){t->mp[i][0]=ri16();t->mp[i][1]=ri16();}t->pool=r8();}
typedef struct{float a,b;int s,x0,x1,d,st,bk;}Ev;
typedef struct{int name,cars,ph,to[2],rail,veh[4],ne;float len;Ev*ev;}Line;
typedef struct{int id,name,sp,hi,as,ax,ldx,ldy,map;float lo,la,z;int npool;struct{int ne,nl;const u8_*e[32],*l[32];}po[5];int nbw[2];int ns;struct{int s,n,d;}st[20];int metro,rail,rs,rx,rn,rr,nto;struct{int c,t,b;float h;}to[24];int nl;Line L[20];int np;struct{int s,x,to,tx,n;}pr[8];int nf,fare[24],nst,str_[60];}City;
static void city_read(City*c,int id){
  for(int i=0;i<c->nl;i++)free(c->L[i].ev);memset(c,0,sizeof*c);c->id=id;rp=item(2,id);c->name=r16();c->lo=rf();c->la=rf();c->z=rf();c->sp=r8();c->hi=r16();c->as=ri16();c->ax=r16();c->ldx=ri16();c->ldy=ri16();c->map=r16();
  int n=r8();for(int i=0;i<n;i++){int m=r8();for(int j=0;j<m;j++){const u8_*d=rdlg();if(i<5&&j<32){c->po[i].e[j]=d;c->po[i].ne=j+1;}}m=r8();for(int j=0;j<m;j++){const u8_*d=rdlg();if(i<5&&j<32){c->po[i].l[j]=d;c->po[i].nl=j+1;}}if(i<5)c->npool=i+1;}
  c->nbw[0]=r16();c->nbw[1]=r16();n=r8();for(int i=0;i<n;i++){int s=r16(),a=r16(),d=r16();if(i<20){c->st[i].s=s;c->st[i].n=a;c->st[i].d=d;c->ns=i+1;}}c->metro=r16();
  c->rail=r8();if(c->rail){c->rs=r16();c->rx=r16();c->rn=r16();c->rr=r8();n=r8();for(int i=0;i<n;i++){int q=r8();float h=rf();int t=r16(),b=r16();if(i<24){c->to[i].c=q;c->to[i].h=h;c->to[i].t=t;c->to[i].b=b;c->nto=i+1;}}}
  n=r8();for(int i=0;i<n;i++){Line q;memset(&q,0,sizeof q);q.name=r16();q.len=rf();q.cars=r8();q.ph=r16();q.to[0]=r16();q.to[1]=r16();q.rail=r8();for(int j=0;j<4;j++)q.veh[j]=r16();q.ne=r16();q.ev=malloc(sizeof(Ev)*(q.ne+1));for(int j=0;j<q.ne;j++){Ev*e=&q.ev[j];e->a=rf();e->b=rf();e->s=r16();e->x0=ri16();e->x1=ri16();e->d=ri8();int f=r8();e->st=f&1;e->bk=f>>1&1;}if(i<20){c->L[i]=q;c->nl=i+1;}else free(q.ev);}
  n=r8();for(int i=0;i<n;i++){int a=r16(),b=r16(),d=r16(),e=r16(),f=r16();if(i<8){c->pr[i].s=a;c->pr[i].x=b;c->pr[i].to=d;c->pr[i].tx=e;c->pr[i].n=f;c->np=i+1;}}
  n=r8();for(int i=0;i<n;i++){int a=r16();if(i<24){c->fare[i]=a;c->nf=i+1;}}n=r8();for(int i=0;i<n;i++){int a=r16();if(i<60){c->str_[i]=a;c->nst=i+1;}}}

static Strip*st;static City cy;static Strip*cs[60];       // this street, this city and all its streets (for the map and the way)
static Img street,back[6],room,mapI,spr[SP_N],veh[4];static int vehOf=-1;
static struct{int s,x,w,n;u32_ h;}*sg;static int nsg,NC;
static struct{int q,s,x,h,spr;const u8_*d;}pick[80];static int npick;
static struct{int n;float v,a;}car[20];
static const u8_*dIntro,*dMoon[2];static int START_S,START_X,PORT0,MOON0,MARS0,RENT,PADX[3],bWorld,wTop,bSmall,bTop;

static float mox,moy;static int mfree,mzoom=1;static int wzoom=1;static const float WZ[4]={.5f,1,2,3};static int ptouch,ptx,pty,pmove;
// ---------- the state of the game ----------
#define SAVEV 0x4f425731
typedef struct{u32_ v;int st;float x,y;int in,f,face,money;float t;int day,sea,loc,ticket,seen,boost,nf,rk;int ways,wayx,wayn;u8_ q[100];u32_ got[8192];}Save;
static Save S;
enum{M_TITLE,M_PLAY,M_LIST,M_WORLD,M_FLY,M_RAIL,M_METRO,M_ROCKET,M_FUN,M_BOAT,M_TAXI,M_VIEW};
static int mode,T,TC;static float vx,vy,anim,camx=-1e9f,hop,hv;static int air,climb,cab=-1;static struct{int on,f;float t;}stair;static int lift=-1;
static struct{int l,i,on,r;}ride;static char msg[96];static int msgT;static int fade;static void(*fadeFn)(void);
static struct{int on,s,x,d,dx,act,t,pay,k;}fare;static int cone[24];
static struct{float x,y,vx,vy;int k,sq;}bird[40];static int nbird;static float NFl=0;
static const Input*I;static int HIT;
static u32_ hstr(const char*s){u32_ h=2166136261u;while(*s)h=(h^(u8_)*s++)*16777619u;return h;}
static int got(u32_ h){if(!h)h=1;for(u32_ i=h&8191,n=0;n<8192;n++,i=(i+1)&8191){if(!S.got[i])return 0;if(S.got[i]==h)return 1;}return 0;}
static void setgot(u32_ h){if(!h)h=1;for(u32_ i=h&8191,n=0;n<8192;n++,i=(i+1)&8191){if(S.got[i]==h)return;if(!S.got[i]){S.got[i]=h;return;}}}
static u32_ hcity(int c){char b[16];snprintf(b,16,"c%d",c);return hstr(b);}
static u32_ hcoin(int a,int b,int f){char s[32];snprintf(s,32,"i%d.%d.%d",a,b,f);return hstr(s);}
static int isDay(void){int h=(int)(S.t/600)%24;return h>=6&&h<19;}
static void beep(float f,float d,float a,int ty,float v){plat_beep(f,d,a,ty,v);}
#define BP(f,d) beep(f,d,0,0,.035f)
static void tune(void){static const int n[]={294,349,440,523,494,440,349,392,349,294};for(int i=0;i<10;i++)beep(n[i],.22f,i*.19f,1,.09f);}
static void note(const char*m){snprintf(msg,96,"%s",m);msgT=150;}
static void note2(const char*a,const char*b){snprintf(msg,96,"%s - %s",a,b);msgT=150;}
static void pay(int n){char b[24];S.money+=n;snprintf(b,24,"+$%d",n);note(b);BP(784,.08);beep(1047,.16f,.08f,0,.035f);}
static void save(void){plat_save(&S,sizeof S);}
// ---------- talking ----------
static struct{const u8_*d;int i,n,len,q,rew,boost;const char*one,*who;}dl;static int dlOn;
static int dlgn(const u8_*d){return d[4];}
static const char*dlgw(const u8_*d){return str(S.loc?d[2]|d[3]<<8:d[0]|d[1]<<8);}
static const char*dlgl(const u8_*d,int i){const u8_*p=d+5+i*4;return str(S.loc?p[2]|p[3]<<8:p[0]|p[1]<<8);}
static void say(const u8_*d){if(!d)return;memset(&dl,0,sizeof dl);dl.d=d;dl.q=-1;dlOn=1;}
static void sayT(const char*who,const char*l){static char a[40],b[300];snprintf(a,40,"%s",who);snprintf(b,300,"%s",l);memset(&dl,0,sizeof dl);dl.one=b;dl.who=a;dl.q=-1;dlOn=1;}
enum{Q_SET=1,Q_PAY=2,Q_TICKET=3,Q_MAP=4};static int dact,dq,dv;
static void endtalk(void){int a=dact;dact=0;if(a==Q_SET)S.q[dq]=dv;if(a==Q_PAY){S.q[dq]=3;pay(dv);tune();}if(a==Q_TICKET){S.money-=RENT;S.ticket=1;BP(523,.1);beep(784,.2f,.1f,0,.035f);}save();}
static void talk(const Talk*t){int q=t->q;dact=0;
  if(q==9){int k=S.q[6]==1?1:S.q[3]==1?2:0;say(t->d[k]);if(k){dact=Q_SET;dq=k==1?6:3;dv=2;}return;}
  if(q==10){int k=S.q[7]==1;say(t->d[k]);if(k){dact=Q_SET;dq=7;dv=2;}return;}
  if(q==11){if(S.ticket)say(t->d[1]);else if(S.money>=RENT){say(t->d[0]);dact=Q_TICKET;}else say(t->d[2]);return;}
  if(!q){say(t->d[0]);if(t->boost)S.boost=1800;return;}
  int v=S.q[q]>3?3:S.q[q];say(t->d[v]);if(v==0){dact=Q_SET;dq=q;dv=1;}if(v==2){dact=Q_PAY;dq=q;dv=t->rew;}if(v>=2&&t->boost)S.boost=1800;}
static int talkN;
static void chat(int n){int p=st->pool<cy.npool?st->pool:0,N=S.loc?cy.po[p].nl:cy.po[p].ne;if(!N)return;int k=(n+talkN++*5)%N;say(S.loc?cy.po[p].l[k]:cy.po[p].e[k]);}

// ---------- moving between places ----------
static void go(void(*f)(void)){if(!fade){fade=1;fadeFn=f;}}
static void flock(void){nbird=0;if(F_WORLD(st))return;for(int g=0;g<st->w/205&&nbird<36;g++)for(int i=0;i<4;i++){int v[4]={st->id,g,i,T};unsigned r=hsn(4,v);bird[nbird].x=80+g*200+r%50;bird[nbird].y=G;bird[nbird].vx=bird[nbird].vy=0;bird[nbird].k=r>>8&63;bird[nbird].sq=st->id==26&&(r&1);nbird++;}}
static void img_strip(void){img_load(&street,st->blob);for(int i=0;i<6;i++)if(i<st->nb)img_load(&back[i],st->bk[i].blob);else img_free(&back[i]);}
static void load_city(int c){if(cy.nst&&cy.id==c)return;for(int i=0;i<60;i++){free(cs[i]);cs[i]=0;}city_read(&cy,c);for(int i=0;i<cy.nst;i++){cs[i]=malloc(sizeof(Strip));if(!cs[i]){snprintf(err,96,"OUT OF MEMORY");return;}strip_read(cs[i],cy.str_[i],0);}
  if(cy.map!=65535)img_load(&mapI,cy.map);else img_free(&mapI);vehOf=-1;for(int i=0;i<4;i++)img_free(&veh[i]);}
static Strip*strip_of(int s){for(int i=0;i<cy.nst;i++)if(cs[i]&&cs[i]->id==s)return cs[i];return 0;}
static int city_of(int s){const u8_*p=item(1,s);return p[4];}
static int strname(int s){const u8_*p=item(1,s);return p[0]|p[1]<<8;}
static void into(int s,float x){mox=moy=0;mfree=0;load_city(city_of(s));st=strip_of(s);S.st=s;S.x=x;img_strip();stair.on=0;flock();camx=-1e9f;vx=vy=0;air=climb=0;memset(cone,0,sizeof cone);setgot(hcity(st->c));}
static int bi;static void f_enter(void){Bld*b=&st->b[bi];S.in=bi;img_load(&room,b->room);S.x=S.f?100:22;S.y=G-S.f*46;S.face=1;camx=-1e9f;vx=vy=0;climb=air=0;stair.on=0;BP(220,.06);}
static void enter(int i,int f){bi=i;S.f=f;go(f_enter);}
static void outside(void){S.in=-1;img_free(&room);stair.on=0;camx=-1e9f;vx=vy=0;air=climb=0;flock();}
static void f_leave(void){Bld*b=&st->b[S.in];outside();S.x=b->door;S.y=G;S.f=0;BP(180,.06);}
static void f_roof(void){Bld*b=&st->b[S.in];outside();S.x=b->x+b->w/2;S.y=G-b->h;}
static int gs;static float gx;static void f_move(void){float v=vx;if(cab>=0)cabs[cab].s=gs;into(gs,gx);S.y=G;vx=v*.3f;note2(str(st->name),str(st->sub));}
static void moveTo(int s,int x){gs=s;gx=x;BP(300,.05);go(f_move);}
static void addhours(float h){S.t+=h*600;while(S.t<0)S.t+=14400;while(S.t>=14400){S.t-=14400;S.day++;if(S.day%4==0)S.sea=(S.sea+1)&3;}}

// shortest way through the city: every corner is a point
static struct{int s,x,to,tx,foot;}port[700];static int nport,portC=-1;static float pd[700];static int16_t pf[700];static u8_ pdn[700];
static void ports(void){if(portC==cy.id)return;portC=cy.id;nport=0;for(int i=0;i<cy.nst;i++){Strip*t=cs[i];for(int j=0;j<t->nav&&nport<700;j++){port[nport].s=t->id;port[nport].x=t->av[j].x;port[nport].to=t->av[j].to;port[nport].tx=t->av[j].tx;port[nport++].foot=t->av[j].ped;}
  for(int j=0;j<t->nl&&nport<700;j++){if(city_of(t->lk[j].to)!=cy.id)continue;port[nport].s=t->id;port[nport].x=t->lk[j].x;port[nport].to=t->lk[j].to;port[nport].tx=t->lk[j].tx;port[nport++].foot=t->lk[j].foot;}}}
static int path[64],npath;
static float route(int s,float x,int z,float zx,int foot){ports();float best=s==z?fabsf(x-zx):1e9f;int at=-1;npath=0;for(int i=0;i<nport;i++){pd[i]=1e9f;pdn[i]=0;pf[i]=-1;if(port[i].s==s&&(foot||!port[i].foot))pd[i]=fabsf(port[i].x-x)+30;}
  for(;;){int k=-1;float d=best;for(int i=0;i<nport;i++)if(!pdn[i]&&pd[i]<d){d=pd[i];k=i;}if(k<0)break;pdn[k]=1;int a=port[k].to;float ax=port[k].tx;if(a==z&&d+fabsf(ax-zx)<best){best=d+fabsf(ax-zx);at=k;}
    for(int i=0;i<nport;i++)if(!pdn[i]&&port[i].s==a&&(foot||!port[i].foot)){float e=d+fabsf(port[i].x-ax)+30;if(e<pd[i]){pd[i]=e;pf[i]=k;}}}
  int tmp[64],n=0;for(int k=at;k>=0&&n<64;k=pf[k])tmp[n++]=k;for(int i=0;i<n;i++)path[i]=tmp[n-1-i];npath=n;return best;}
static struct{int s,z,zx,x,foot;int n,p[64];}gc={-1};
static void way(int z,int zx){int f=cab<0,q=(int)S.x/12;if(gc.s==S.st&&gc.z==z&&gc.zx==zx&&gc.x==q&&gc.foot==f)return;route(S.st,S.x,z,zx,f);gc.s=S.st;gc.z=z;gc.zx=zx;gc.x=q;gc.foot=f;gc.n=npath;memcpy(gc.p,path,sizeof path);}
static void guide(char*o,int n,int z,int zx){way(z,zx);if(gc.n){int k=gc.p[0];if(fabsf(port[k].x-S.x)<20)snprintf(o,n,"^ TURN HERE");else snprintf(o,n,"%s%s",port[k].x<S.x?"< ":"> ",str(strname(port[k].to)));}else if(z!=S.st)snprintf(o,n,"NO WAY THERE");else if(fabsf(zx-S.x)<20)snprintf(o,n,"HERE!");else snprintf(o,n,"%s%d M",zx<S.x?"< ":"> ",(int)fabsf(zx-S.x));}
static void newFare(void){fare.on=0;if(!cy.nf)return;int v[3]={S.nf++,S.money,(int)S.t};unsigned r=hsn(3,v);int N=cy.nf,a=0;for(int i=0;i<N;i++)if(cy.fare[i]==S.st)a=i;static const int A[]={260,520,780};a=(a+N-2+r%5)%N;if(a<0)a=0;
  fare.s=cy.fare[a];fare.d=cy.fare[(a+1+(r>>4)%(N-1))%N];fare.x=A[(r>>8)%3]+((r>>8)&4?60:-60);fare.dx=A[(r>>12)%3]+((r>>12)&4?60:-60);fare.act=0;fare.k=(r>>16)%12;fare.on=1;}
static int isTaxi(void){if(cab<0)return 0;int k=cabs[cab].k;return k==0||k==10||k==12||k==18;}

// buses and trams
static void vat(int l,int i,Ev**eo,float*x){Line*L=&cy.L[l];float t=fmodp(TC+i*L->len/L->cars+L->ph,L->len);int a=0,b=L->ne-1;while(a<b){int m=(a+b+1)>>1;if(L->ev[m].a<=t)a=m;else b=m-1;}Ev*e=&L->ev[a];float u=e->b>e->a?(t-e->a)/(e->b-e->a):0,k=e->st?0:clampf(u-sinf(u*2*PI)/(2*PI)*.55f,0,1);*eo=e;*x=e->x0+(e->x1-e->x0)*k;}

// ---------- what can be done here ----------
enum{A_NONE,A_TALK,A_PASS,A_NB,A_BUY,A_SAY,A_GATE,A_SLEEP,A_EXIT,A_LIFT,A_STAIRS,A_MOVE,A_ENTER,A_INSIDE,A_LINK,A_TRAIN,A_FLY,A_PAD,A_LOOK,A_METRO,A_CAR,A_OUT,A_BOARD,A_ETA,A_PIER,A_OFF,A_BELL};
typedef struct{int x,y,a,p,q;float d;int up,dn,ac;char t[64];}Spot;static Spot sp[80];static int nsp;
static Spot*add(int x,int y,float d,int a,int p,int keys,const char*t){if(nsp>=80)return &sp[79];Spot*s=&sp[nsp++];s->x=x;s->y=y;s->d=d;s->a=a;s->p=p;s->q=0;s->up=keys&1;s->dn=keys>>1&1;s->ac=keys>>2&1;snprintf(s->t,64,"%s",t);return s;}
static int near(float x,float r,float y){return fabsf(S.x-x)<r&&fabsf(S.y-y)<6;}
static int footx(int f){return f%2?246:206;} static int headx(int f){return f%2?206:246;}
static float pedx(const Pd*p){return fmodp(p->x+p->v*T,st->w);}
static int spcmp(const void*a,const void*b){float d=((Spot*)a)->d-((Spot*)b)->d;return d<0?-1:d>0?1:0;}
static int cstop(void){for(int i=0;i<cy.ns;i++)if(cy.st[i].s==S.st)return i;return -1;}
static void spots(void){nsp=0;char b_[80];
  if(S.in>=0){Bld*b=&st->b[S.in];int fy=G-S.f*46;
    for(int i=0;i<b->np;i++)if(b->p[i].f==S.f&&near(b->p[i].x,16,fy))add(b->p[i].x,fy-25,fabsf(S.x-b->p[i].x),b->p[i].npc?A_TALK:A_NB,i,4,"TALK");
    if(!S.f&&near(150,17,fy)){if(b->flags&4)add(150,fy-25,2,A_BUY,0,4,"BUY $2");else if(b->flags&8)add(150,fy-25,2,A_PASS,b->r%97,4,"TALK");else if(b->say)add(150,fy-25,2,A_SAY,0,4,"TALK");}
    if(b->flags&32&&S.f==1&&near(158,22,fy))add(158,fy-27,-2,A_GATE,0,4,"GATE 1: FLY");
    if(b->flags&16&&S.f==1&&near(138,16,fy))add(138,fy-25,1,A_SLEEP,0,4,"SLEEP");
    if(!S.f&&near(20,11,fy))add(24,fy-33,fabsf(S.x-20),A_EXIT,0,6,"EXIT");
    if(near(100,9,fy)){int top=S.f==b->fl-1,tower=b->flags>>6&1,shut=(b->flags&2)&&!tower;add(100,fy-35,fabsf(S.x-100),A_LIFT,0,5,top&&shut?"~ LIFT":top?(tower?"^ THE TOP":"^ ROOF"):S.f?"^ LIFT ~":"^ LIFT");if(S.f){Spot*s=add(100,fy-35,fabsf(S.x-100)+.1f,A_LIFT,1,2,"");(void)s;}}
    if(!stair.on&&b->flg[S.f]&&near(footx(S.f),9,fy))add(228,fy-37,fabsf(S.x-footx(S.f)),A_NONE,0,0,"^ STAIRS");
  }else if(ride.on){Ev*e;float x;vat(ride.l,ride.i,&e,&x);Line*L=&cy.L[ride.l];if(e->st)add(x,G-50,0,A_OFF,0,4,"GET OFF HERE");else{int n=e-L->ev;for(int k=0;k<L->ne;k++){n=(n+1)%L->ne;if(L->ev[n].st)break;}snprintf(b_,80,"%s%s",ride.r?"STOPPING: ":"NEXT: ",str(strname(L->ev[n].s)));add(x,G-50,0,A_BELL,0,4,b_);}}
  else if(cab>=0){
    for(int i=0;i<st->nl;i++)if(!st->lk[i].foot&&near(st->lk[i].x,28,G)){snprintf(b_,80,"^ %s",str(st->lk[i].name));add(st->lk[i].x,G-60,1,A_LINK,i,1,b_);}
    for(int i=0;i<st->nav;i++)if(!st->av[i].ped&&near(st->av[i].x,24,G)){snprintf(b_,80,"^ TURN: %s",str(st->av[i].name));add(st->av[i].x,G-60,0,A_MOVE,i,3,b_);}
    add(S.x,0,99,A_OUT,0,4,"");
  }else{
    for(int i=0;i<st->nbd;i++){Bld*c=&st->b[i];int nd=c->flags&1,nr=c->flags&2;if(!nd&&near(c->door,8,G))add(c->door,G-27,fabsf(S.x-c->door),A_ENTER,i,5,"ENTER");if(!nd&&!nr&&near(c->x+c->w/2,8,G-c->h))add(c->x+c->w/2,G-c->h-25,1,A_INSIDE,i,6,"~ INSIDE");}
    if(S.y==G){
      for(int l=0;l<cy.nl;l++)for(int i=0;i<cy.L[l].cars;i++){Ev*e;float x;vat(l,i,&e,&x);if(e->st&&e->s==S.st&&near(e->x0,24,G)){snprintf(b_,80,"%s > %s",str(cy.L[l].name),str(cy.L[l].to[e->bk]));Spot*s=add(e->x0,G-34,-3,A_BOARD,l,4,b_);s->q=i;}}
      {float bq=1e9f;int bl=-1,bx=0;for(int l=0;l<cy.nl;l++){Line*L=&cy.L[l];for(int j=0;j<L->ne;j++){Ev*e=&L->ev[j];if(e->st&&e->s==S.st&&near(e->x0,24,G))for(int i=0;i<L->cars;i++){float t=fmodp(TC+i*L->len/L->cars+L->ph,L->len),q=fmodp(e->a-t,L->len);if(t>=e->a&&t<e->b)q=0;if(q<bq){bq=q;bl=l;bx=e->x0;}}}}if(bl>=0&&bq>0){snprintf(b_,80,"%s IN %d S",str(cy.L[bl].name),(int)(bq/60)+1);add(bx,G-34,12,A_ETA,bl,4,b_);}}
      for(int i=0;i<cy.np;i++)if(cy.pr[i].s==S.st&&near(cy.pr[i].x,16,G))add(cy.pr[i].x,G-34,1,A_PIER,i,4,str(cy.pr[i].n));
      for(int i=0;i<st->nl;i++)if(near(st->lk[i].x,14,G)){snprintf(b_,80,"%s%s",st->lk[i].gate?"^ ":"",str(st->lk[i].name));add(st->lk[i].x,G-(st->lk[i].gate?48:42),1,A_LINK,i,5,b_);}
      if(cy.rail&&cy.rs==S.st&&near(cy.rx,cy.rr,G)&&cy.nto){snprintf(b_,80,"TRAINS: %s",str(cy.rn));add(cy.rx,G-36,-1,A_TRAIN,0,5,b_);}
      for(int i=0;i<st->nm;i++){Mon*m=&st->m[i];int a=m->f>>1&3,c=m->x+m->w/2;if(a&&near(c,m->w/2.4f,G))add(c,G-30,0,a==1?A_FLY:A_PAD,0,5,a==1?"FLY":F_WORLD(st)?"LAUNCH":"FLY TO SPACE");
        if(!(m->f&1)&&m->say&&near(c,m->w/3>16?m->w/3:16,G)){if(m->f&8)snprintf(b_,80,"LOOK");else snprintf(b_,80,"LOOK: %s",str(m->name));add(c,G-27,9,A_LOOK,i,4,b_);}}
      for(int i=0;i<st->nav;i++)if(near(st->av[i].x,16,G)){snprintf(b_,80,"^ TURN: %s",str(st->av[i].name));add(st->av[i].x,G-60,3,A_MOVE,i,7,b_);}
      for(int i=0;i<st->npc;i++)if(near(st->n[i].x,16,G))add(st->n[i].x,G-27,0,A_TALK,i,4,"TALK");
      if(cstop()>=0&&near(478,12,G))add(478,G-34,2,A_METRO,0,6,st->c?"METRO":"SUBWAY");
      for(int i=0;i<ncab;i++)if(cabs[i].s==S.st&&near(cabs[i].x,20,G)){int k=cabs[i].k;snprintf(b_,80,"DRIVE %s",str(car[k].n));add(cabs[i].x,G-14,fabsf(S.x-cabs[i].x)<10?-1:fabsf(S.x-cabs[i].x)+3,A_CAR,i,4,b_);}
      for(int i=0;i<st->npd;i++){float x=pedx(&st->pd[i]);if(near(x,9,G))add(x,G-25,fabsf(S.x-x)+6,A_PASS,st->pd[i].k*7+st->pd[i].i*3,4,"TALK");}}}
  qsort(sp,nsp,sizeof(Spot),spcmp);}

// ---------- menus on the lower screen ----------
typedef struct{char t[40],r[20];int v;}It;static It li[26];static int nli,lsel,ltop,lkind;static char lt[48];
enum{L_TRAIN,L_METRO,L_PAD,L_MENU,L_CAR};
static void lopen(int k,const char*t){lkind=k;snprintf(lt,48,"%s",t);nli=lsel=ltop=0;mode=M_LIST;BP(500,.05);}
static void ladd(const char*t,const char*r,int v){if(nli>=26)return;snprintf(li[nli].t,40,"%s",t);snprintf(li[nli].r,20,"%s",r);li[nli++].v=v;}
static struct{int n,N,a,b,c,k;float h;int sa,sb;float x;}sc;static Img si,sj[6];static int nsj;static float sjp[6];static u16_ cSky;
static void bk_other(int s){static Strip t;for(int i=0;i<6;i++)img_free(&sj[i]);strip_read(&t,s,0);nsj=t.nb;for(int i=0;i<t.nb;i++){sjp[i]=t.bk[i].par;img_load(&sj[i],t.bk[i].blob);}}
static void hTxt(char*o,int n,float h){if(h<1)snprintf(o,n,"%d MIN",(int)(h*60+.5f));else if(h>=48)snprintf(o,n,"%d DAYS",(int)(h/24+.5f));else{int q=(int)(h*2+.5f);if(q&1)snprintf(o,n,"%d 1/2 H",q/2);else snprintf(o,n,"%d H",q/2);}}
static void trainMenu(void){char b[60],r[20];snprintf(b,60,"%s - TRAINS",str(cy.rn));lopen(L_TRAIN,b);for(int i=0;i<cy.nto;i++){hTxt(r,20,cy.to[i].h);const u8_*p=item(2,cy.to[i].c);ladd(str(p[0]|p[1]<<8),r,i);}}
static void metroMenu(void){char b[60];snprintf(b,60,"%s - WHERE TO?",str(cy.metro));lopen(L_METRO,b);for(int i=0;i<cy.ns;i++){ladd(str(cy.st[i].n),cy.st[i].s==S.st?"HERE":"",i);if(cy.st[i].s==S.st)lsel=i;}ltop=clampi(lsel-4,0,nli>9?nli-9:0);}
static void padMenu(void){int w=F_WORLD(st);lopen(L_PAD,w?"THE LANDER - WHERE TO?":"LAUNCH CONTROL - WHERE TO?");if(w!=1)ladd("THE MOON",w?"7 MONTHS":"3 DAYS",MOON0);if(w!=2)ladd("MARS","7 MONTHS",MARS0);if(w)ladd("HOME, EARTH",w==1?"3 DAYS":"7 MONTHS",PORT0+S.rk);}
static void mainMenu(void){lopen(L_MENU,"MENU");ladd("BACK TO THE GAME","",0);ladd("SPEECH",S.loc?"LOCAL":"ENGLISH",1);ladd("TIME",isDay()?"DAY":"NIGHT",2);static const char*N[]={"SPRING","SUMMER","AUTUMN","WINTER"};ladd("SEASON",N[S.sea],3);ladd("SAVE NOW","",4);ladd("START OVER","",5);}
static void carMenu(int i){lopen(L_CAR,str(car[cabs[i].k].n));ladd("DRIVE IT MYSELF","",i);ladd("TAKE ME SOMEWHERE","",-1);}
// scenes
static void startScene(int m,int N){msgT=0;mode=m;sc.n=0;sc.N=N;}
static void f_train(void){int i=sc.k;img_load(&si,cy.to[i].b);const u8_*p;(void)p;int to_=cy.to[i].c;static City t;city_read(&t,to_);sc.b=t.rs;sc.x=t.rx;sc.c=to_;sc.h=cy.to[i].h+(t.z-cy.z);bk_other(t.rs);startScene(M_RAIL,360);BP(392,.2);beep(523,.3f,.2f,0,.035f);}
static void f_endtrain(void){int c=sc.c;S.money=S.money>2?S.money-2:0;addhours(sc.h);cab=-1;S.in=-1;S.y=G;S.ways=-1;into(sc.b,sc.x);mode=M_PLAY;(void)c;note(str(cy.hi));tune();newFare();save();img_free(&si);}
static void f_metro(void){startScene(M_METRO,150);}
static void f_endmetro(void){into(cy.st[sc.k].s,478);S.y=G;mode=M_PLAY;note2(str(st->name),str(st->sub));BP(880,.1);save();}
static void f_fly(void){static City t;city_read(&t,sc.c);sc.b=t.as;sc.x=t.ax;sc.h+=t.z-cy.z;S.in=-1;img_free(&room);img_strip();bk_other(t.as);startScene(M_FLY,420);}
static void f_endfly(void){addhours(sc.h);S.in=-1;S.f=0;S.y=G;S.ways=-1;cab=-1;into(sc.b,sc.x);mode=M_PLAY;note(str(cy.hi));tune();newFare();save();}
static void f_rocket(void){cab=-1;int w=F_WORLD(st);if(!w)S.rk=S.st-PORT0;bk_other(sc.b);startScene(M_ROCKET,640);}
static void f_endrocket(void){int to_=sc.b,w=to_>=MARS0?2:to_>=MOON0?1:0,f=F_WORLD(st);addhours(w==2||f==2?5:9);S.day+=w==2||f==2?12:3;S.y=G;S.in=-1;S.ways=-1;into(to_,w?100:PADX[clampi(to_-PORT0,0,2)]);mode=M_PLAY;note(w==1?"THE EAGLE... THE HAT HAS LANDED":w==2?"WELCOME TO MARS":"WELCOME HOME");tune();char b[8];snprintf(b,8,"w%d",w);if(w&&!got(hstr(b))){setgot(hstr(b));S.money+=w*50;say(dMoon[w-1]);}save();}
static void f_fun(void){startScene(M_FUN,st->lk[sc.k].rt?520:320);BP(262,.15);beep(330,.2f,.15f,0,.035f);}
static void f_endfun(void){Lk*l=&st->lk[sc.k];into(l->to,l->tx);S.y=G;mode=M_PLAY;note2(str(st->name),str(st->sub));save();}
static void f_boat(void){startScene(M_BOAT,380);beep(147,.5f,0,0,.05f);beep(196,.5f,0,0,.04f);}
static void f_endboat(void){into(sc.b,sc.x);S.y=G;mode=M_PLAY;note2(str(st->name),str(st->sub));save();}
static void f_taxi(void){S.money-=sc.c;startScene(M_TAXI,260);int p=st->pool<cy.npool?st->pool:0,N=S.loc?cy.po[p].nl:cy.po[p].ne;sc.a=N?(T*7+talkN++)%N:-1;}
static void f_endtaxi(void){into(sc.b,sc.x);S.y=G;S.ways=-1;mode=M_PLAY;note("THANK YOU!");save();}
static void f_view(void){img_load(&si,bTop);startScene(M_VIEW,0);tune();}
static void f_endview(void){img_free(&si);mode=M_PLAY;}
static void f_sleep(void){int h=(int)(S.t/600)%24;if(!isDay()&&h>=19)S.day++;S.t=isDay()?20*600:8*600;note(isDay()?"GOOD MORNING":"GOOD EVENING");save();}

// the world map
static struct{float lo,la,z;int n,sp,x,y,dx,dy;}ct[80];static int gsel;static float wx,wy;static int wall,wdrag,wset;static Img wI,pcI,pcB[6];static int pcN,pcFor=-1,pcT;static float pcP[6];
static float km(int a,int b){float r=PI/180,u=sinf(ct[a].la*r)*sinf(ct[b].la*r)+cosf(ct[a].la*r)*cosf(ct[b].la*r)*cosf((ct[a].lo-ct[b].lo)*r);return 6371*acosf(clampf(u,-1,1));}
static float hrs(int a,int b){return roundf((km(a,b)/850+.5f)*2)/2;}
static void openWorld(void){mode=M_WORLD;wzoom=1;if(gsel==cy.id||gsel>=NC||ct[gsel].sp)gsel=cy.id?0:1;wall=0;img_load(&wI,bWorld);wx=ct[cy.id].x;wy=ct[cy.id].y;wset=0;pcFor=-1;pcT=0;BP(500,.05);}
static void closeWorld(void){img_free(&wI);img_free(&pcI);for(int i=0;i<6;i++)img_free(&pcB[i]);pcFor=-1;}
static int wnear(int dx,int dy){int b=-1;float bd=1e9f;for(int i=0;i<NC;i++){if(i==gsel||i==cy.id||ct[i].sp)continue;float x=fmodp(ct[i].lo-ct[gsel].lo+540,360)-180,y=(ct[i].la-ct[gsel].la)*1.2f,f=x*dx+y*dy,s=fabsf(x*dy)+fabsf(y*dx);if(f<=0||s>f*1.6f)continue;if(f+s*2<bd){bd=f+s*2;b=i;}}return b;}

static void act(Spot*s,int key){ // key: 1 up, 2 down, 4 A
  Bld*b=S.in>=0?&st->b[S.in]:0;switch(s->a){
  case A_TALK:talk(b?&b->p[s->p].t:&st->n[s->p].t);break;
  case A_NB:chat(b->p[s->p].pk);break;
  case A_PASS:chat(s->p);break;
  case A_BUY:if(S.money<2)say(b->say);else{S.money-=2;S.boost=1800;say(b->buy);BP(660,.1);}break;
  case A_SAY:say(b->say);break;
  case A_GATE:case A_FLY:openWorld();break;
  case A_SLEEP:go(f_sleep);break;
  case A_EXIT:go(f_leave);break;
  case A_LIFT:{int top=S.f==b->fl-1,tower=b->flags>>6&1;if(s->p||(key==2)){if(S.f){lift=S.f-1;BP(330,.12);}}else if(tower){if(!S.ticket)sayT("LIFT","TICKETS AT THE FRONT DESK, PLEASE.");else go(f_view);}else if(top){if(b->flags&2)note("TOP FLOOR");else go(f_roof);}else{lift=S.f+1;BP(440,.12);}break;}
  case A_MOVE:moveTo(st->av[s->p].to,st->av[s->p].tx);break;
  case A_ENTER:enter(s->p,0);break;
  case A_INSIDE:enter(s->p,st->b[s->p].fl-1);break;
  case A_LINK:{Lk*l=&st->lk[s->p];if(l->kind==1||l->kind==2){sc.k=s->p;go(f_fun);}else if(l->kind==3){sc.b=l->to;sc.x=l->tx;go(f_boat);}else moveTo(l->to,l->tx);break;}
  case A_TRAIN:trainMenu();break;
  case A_PAD:padMenu();break;
  case A_LOOK:say(st->m[s->p].say);break;
  case A_METRO:metroMenu();break;
  case A_CAR:{int k=cabs[s->p].k;if(k==0||k==10||k==12){carMenu(s->p);break;}cab=s->p;S.x=cabs[cab].x;vx=0;hop=0;if(k==18&&!fare.on)newFare();BP(110,.2);beep(140,.2f,.1f,0,.035f);break;}
  case A_OUT:if(fabsf(vx)>1)note("SLOW DOWN FIRST");else{cabs[cab].x=S.x;cabs[cab].s=S.st;cab=-1;vx=0;hop=0;BP(200,.08);}break;
  case A_BOARD:ride.on=1;ride.l=s->p;ride.i=s->q;ride.r=0;vx=0;{char m[80];snprintf(m,80,"ON BOARD %s",str(cy.L[s->p].name));note(m);}beep(1568,.1f,0,1,.1f);beep(1568,.18f,.16f,1,.1f);break;
  case A_ETA:note(s->t);break;
  case A_PIER:sc.b=cy.pr[s->p].to;sc.x=cy.pr[s->p].tx;go(f_boat);break;
  case A_OFF:{Ev*e;float x;vat(ride.l,ride.i,&e,&x);S.x=clampf(x,20,st->w-20);S.y=G;ride.on=0;BP(330,.06);save();break;}
  case A_BELL:ride.r=1;beep(1319,.12f,0,1,.09f);note("STOP REQUESTED");break;}}
static int use(int key){for(int i=0;i<nsp;i++)if((key==1&&sp[i].up)||(key==2&&sp[i].dn)||(key==4&&sp[i].ac)){Spot s=sp[i];act(&s,key);return 1;}return 0;}
static int gr2;static void f_ridest(void){Ev*e;float x;vat(ride.l,ride.i,&e,&x);if(e->s!=S.st){into(e->s,clampf(x,20,2000));S.y=G;note2(str(st->name),str(st->sub));}(void)gr2;}
static void take(int x,float y,u32_ h,int v){if(x<0||fabsf(S.x-x)>=7||fabsf(S.y-y)>=9||got(h))return;setgot(h);pay(v);}
static void flip(void){S.t=isDay()?21*600:9*600;note(isDay()?"GOOD MORNING":"GOOD EVENING");}
static void season(void){static const char*N[]={"SPRING IS HERE","SUMMER IS HERE","AUTUMN IS HERE","WINTER IS HERE"};S.sea=(S.sea+1)&3;note(N[S.sea]);BP(523,.08);beep(659,.12f,.08f,0,.035f);}
static void speech(void){S.loc^=1;note(S.loc?"LOCALS SPEAK LOCAL":"EVERYONE SPEAKS ENGLISH");save();}
static void fresh(void){int l=S.loc;memset(&S,0,sizeof S);S.v=SAVEV;S.st=START_S;S.x=START_X;S.y=G;S.in=-1;S.face=1;S.money=5;S.t=9*600;S.sea=plat_season();S.loc=l;S.nf=1;S.ways=-1;}
static void f_over(void){fresh();cab=-1;ride.on=0;fare.on=0;into(S.st,S.x);mode=M_TITLE;}

static void driving(int dir){
  if(HIT&K_DOWN||HIT&K_Y){static const int H[]={392,349,523,311,262,440};int k=cabs[cab].k;float h=k<6?H[k]:k==11?466:370;beep(h,.18f,0,0,.05f);beep(h*1.26f,.18f,0,0,.04f);for(int i=0;i<nbird;i++)if(!bird[i].vx&&fabsf(bird[i].x-S.x)<70){bird[i].vx=bird[i].x<S.x?-1.6f:1.6f;bird[i].vy=bird[i].sq?0:-1.5f;}}
  if(HIT&K_UP&&use(1))return;float mxv=car[cabs[cab].k].v;vx=clampf(vx+dir*car[cabs[cab].k].a,-mxv,mxv);if(!dir)vx*=.95f;if(dir&&dir*vx<0)vx*=.9f;if(dir)S.face=dir;S.x+=vx;float lo=st->id==11?150:24,hi=st->w-24;if(S.x<lo||S.x>hi){S.x=clampf(S.x,lo,hi);vx=0;}
  if(HIT&K_B&&!hop){hv=2.5f;hop=.1f;BP(260,.1);}if(hop){hop+=hv;hv-=.15f;if(hop<=0){hop=0;BP(90,.05);}}
  for(int i=0;i<st->nc;i++)if(!cone[i]&&hop<6&&fabsf(S.x-st->co[i])<18){cone[i]=T;vx*=.25f;beep(120,.15f,0,2,.035f);if(fare.act){fare.pay=fare.pay>6?fare.pay-2:4;note("BUMP! TIP -$2");}}
  if(fare.on&&isTaxi()&&fabsf(vx)<.5f&&!hop){if(!fare.act&&fare.s==S.st&&fabsf(S.x-fare.x)<26){fare.act=1;fare.t=0;fare.pay=(8+(int)(route(fare.s,fare.x,fare.d,fare.dx,0)/150))*(cabs[cab].k==18?2:1);if(fare.pay>90)fare.pay=90;gc.s=-1;char b[160];snprintf(b,160,"%s, PLEASE. STEP ON IT, BUT MIND THE CONES!",str(strname(fare.d)));sayT("FARE",b);}
    else if(fare.act&&fare.d==S.st&&fabsf(S.x-fare.dx)<26){pay(fare.pay);newFare();save();}}
  if(fare.act&&++fare.t%420==0&&fare.pay>5)fare.pay--;}
static void walking(int dir){Bld*b=S.in>=0?&st->b[S.in]:0,*lad=0;if(!b)for(int i=0;i<st->nbd;i++){Bld*q=&st->b[i];if(q->lad&&fabsf(S.x-q->lad)<6&&S.y<=G&&S.y>=G-q->h){lad=q;break;}}
  int up=I->held&K_UP,dn=I->held&K_DOWN;
  if(climb){if(!lad)climb=0;else{int d=(up?1:0)-(dn?1:0);S.y-=d*1.1f;if(d)anim+=.12f;S.x=lad->lad;if(S.y<=G-lad->h){S.y=G-lad->h;climb=0;}if(S.y>=G){S.y=G;climb=0;}if(HIT&K_B||(dir&&!d)){climb=0;vy=HIT&K_B?-2:0;air=1;}return;}}
  if(HIT&K_UP&&use(1))return;
  if(lad&&((up&&S.y>G-lad->h)||(dn&&S.y<G))){climb=1;air=0;vy=0;return;}
  if(b&&!air){if(up&&b->flg[S.f]&&fabsf(S.x-footx(S.f))<9){stair.on=1;stair.f=S.f;stair.t=.01f;return;}if(dn&&S.f&&fabsf(S.x-headx(S.f-1))<9){stair.on=1;stair.f=S.f-1;stair.t=.99f;return;}}
  float m=S.boost?2.1f:1.35f;vx+=(dir*m-vx)*.25f;if(fabsf(vx)<.05f)vx=0;if(dir)S.face=dir;S.x+=vx;if(!air)anim=dir?anim+(S.boost?.2f:.14f):0;S.x=clampf(S.x,b?12:6,b?247:st->w-8);
  if(!air&&HIT&K_B){vy=-3.1f;air=1;BP(330,.06);beep(440,.06f,.04f,0,.035f);}
  float g=b?G-S.f*46:G;if(!b)for(int i=0;i<st->nbd;i++){Bld*q=&st->b[i];if(S.x>q->x-2&&S.x<q->x+q->w+2&&G-q->h>=S.y-.01f&&G-q->h<g)g=G-q->h;}
  if(!air&&S.y<g){air=1;vy=0;}
  if(air){static const float gv[]={.17f,.05f,.085f};int w=F_WORLD(st);vy+=gv[w];float mv=w?2.2f:4;if(vy>mv)vy=mv;float ny=S.y+vy;if(b&&ny<G-S.f*46-24)vy=0;if(vy>=0&&ny>=g){S.y=g;air=0;vy=0;}else S.y=ny;}
  if(b){take(b->coin[S.f],G-S.f*46,hcoin(st->id,S.in,S.f),2);return;}
  for(int i=0;i<st->nbd;i++)take(st->b[i].rc,G-st->b[i].h,hcoin(st->id,i,99),1);
  for(int i=0;i<npick;i++)if(pick[i].s==S.st&&S.q[pick[i].q]==1&&fabsf(S.x-pick[i].x)<9&&fabsf(S.y-(G-pick[i].h))<5){S.q[pick[i].q]=2;BP(880,.1);say(pick[i].d);}
  for(int i=0;i<nbird;i++){if(!bird[i].vx&&S.y==G&&fabsf(bird[i].x-S.x)<16){bird[i].vx=(bird[i].x<S.x?-1:1)*(1+bird[i].k/60.f);bird[i].vy=bird[i].sq?0:-1.4f-bird[i].k/90.f;}}}
static void birds(void){for(int i=0;i<nbird;i++)if(bird[i].vx){bird[i].x+=bird[i].vx;bird[i].y+=bird[i].vy;}}

static void mapTouch(void);static void mapPick(int,int);static void mapZoom(int);static float MZF(void);
static void wZoom(int d){if(d<0){if(wall)return;if(wzoom)wzoom--;else wall=1;}else if(wall){wall=0;wzoom=0;}else if(wzoom<3)wzoom++;BP(d>0?520:400,.05);}
static void doList(void){int v=li[lsel].v;switch(lkind){
  case L_TRAIN:if(S.money<2){note("YOU NEED $2");BP(150,.2);return;}sc.k=v;go(f_train);break;
  case L_METRO:if(cy.st[v].s==S.st)mode=M_PLAY;else{sc.k=v;go(f_metro);}break;
  case L_PAD:sc.b=v;go(f_rocket);break;
  case L_CAR:if(v<0){mode=M_PLAY;note("TOUCH A PLACE ON THE MAP");mzoom=0;break;}cab=v;S.x=cabs[v].x;vx=0;hop=0;if(!fare.on)newFare();mode=M_PLAY;BP(110,.2);beep(140,.2f,.1f,0,.035f);break;
  case L_MENU:mode=M_PLAY;if(v==1)speech();if(v==2)flip();if(v==3)season();if(v==4){save();note("SAVED");}if(v==5){lopen(L_MENU,"START OVER? ALL PROGRESS GOES");ladd("NO, KEEP PLAYING","",0);ladd("YES, START OVER","",6);}if(v==6)go(f_over);break;}}
void game_step(const Input*in){I=in;HIT=in->hit;T++;if(msgT)msgT--;SEASON=S.sea&3;
  NFl+=clampf((isDay()?0:1)-NFl,-.03f,.03f);NQ=F_WORLD(st)==1?0:(int)(NFl*16+.5f);
  int tap=0;if(in->touch&&!ptouch){pmove=0;}if(in->touch&&ptouch&&(abs(in->tx-ptx)+abs(in->ty-pty)>0)&&(pmove||abs(in->tx-ptx)+abs(in->ty-pty)>2))pmove=1;if(!in->touch&&ptouch&&!pmove)tap=1;
  int ddx=in->touch&&ptouch&&pmove?in->tx-ptx:0,ddy=in->touch&&ptouch&&pmove?in->ty-pty:0;int tx=in->touch?in->tx:ptx,ty=in->touch?in->ty:pty;if(!in->touch||!ptouch||pmove){ptx=in->touch?in->tx:ptx;pty=in->touch?in->ty:pty;}ptouch=in->touch;
  if(fade){fade++;if(fade==12&&fadeFn){void(*f)(void)=fadeFn;fadeFn=0;f();}if(fade>=24)fade=0;return;}
  int ok=HIT&(K_A|K_B);
  if(dlOn){const char*l=dl.d?dlgl(dl.d,dl.i):dl.one;int len=0;if(*l==1)len=40;else for(const char*p=l;*p;len++)utf(&p);int han=*l!=1&&big(l);dl.len=len;if(dl.n<len*4){dl.n+=han?1:*l==1?2:3;if(T%5==0)beep(300+dl.len%20*20,.025f,0,0,.02f);}
    if(ok||tap){if(dl.n<len*4)dl.n=len*4;else if(++dl.i>=(dl.d?dlgn(dl.d):1)){dlOn=0;endtalk();}else dl.n=0;}return;}
  switch(mode){
  case M_TITLE:camx+=.3f;if(ok||tap||HIT&K_START){camx=-1e9f;mode=M_PLAY;if(!S.seen){S.seen=1;say(dIntro);}}return;
  case M_LIST:if(HIT&(K_B|K_START|K_X)){mode=M_PLAY;return;}if(HIT&K_UP)lsel=(lsel+nli-1)%nli,BP(400,.04);if(HIT&K_DOWN)lsel=(lsel+1)%nli,BP(400,.04);if(lsel<ltop)ltop=lsel;if(lsel>ltop+8)ltop=lsel-8;if(tap&&ty>=12&&ty<12+10*9){int k=ltop+(ty-12)/10;if(k<nli){lsel=k;doList();}return;}if(tap&&ty>=106){mode=M_PLAY;return;}if(ddy&&nli>9){static int ac;ac-=ddy;while(ac>9){ac-=10;if(ltop<nli-9)ltop++;}while(ac<-9){ac+=10;if(ltop)ltop--;}lsel=clampi(lsel,ltop,ltop+8);}if(HIT&K_A)doList();return;
  case M_WORLD:{pcT++;if(HIT&K_B){closeWorld();mode=M_PLAY;return;}if(HIT&(K_X|K_R))wZoom(HIT&K_X&&wzoom==3?-9:1);if(HIT&K_L)wZoom(-1);int d=-1;if(HIT&K_LEFT)d=wnear(-1,0);if(HIT&K_RIGHT)d=wnear(1,0);if(HIT&K_UP)d=wnear(0,1);if(HIT&K_DOWN)d=wnear(0,-1);if(d>=0){gsel=d;pcT=0;wset=0;BP(500,.04);}
    if(!wall&&(ddx||ddy)){wx-=ddx/WZ[wzoom];wy-=ddy/WZ[wzoom];wset=1;}else if(!wset){int a=cy.id;float gx_=ct[gsel].x,gy_=ct[gsel].y,ax=ct[a].x,ay=ct[a].y;if(fabsf(gx_-ax)*WZ[wzoom]<120&&fabsf(gy_-ay)*WZ[wzoom]<70){gx_=(gx_+ax)/2;gy_=(gy_+ay)/2;}wx+=(gx_-wx)*.12f;wy+=(gy_-wy)*.12f;}wx=clampf(wx,80,1720);wy=clampf(wy,60,780);
    if(tap){if(ty>=103){if(tx>=100){sc.c=gsel;sc.h=hrs(cy.id,gsel);closeWorld();go(f_fly);}else if(tx<40){closeWorld();mode=M_PLAY;}else if(tx<70)wZoom(-1);else wZoom(1);return;}int b=-1;float bd=18;for(int i=0;i<NC;i++){if(ct[i].sp||i==cy.id)continue;float x,y;if(wall){x=fmodp(ct[i].lo+170,360)*.445f;y=66-(ct[i].la-14)*.445f*1.22f;}else{x=(ct[i].x-wx)*WZ[wzoom]+80;y=(ct[i].y-wy)*WZ[wzoom]+56;}float q=hypotf(x-tx,y-ty);if(!wall&&wzoom){float lx=x+ct[i].dx,ly=y+ct[i].dy,w=tw(str(ct[i].n))+4;if(tx>=lx-2&&tx<lx+w+2&&ty>=ly-2&&ty<ly+9)q=0;}if(q<bd){bd=q;b=i;}}if(b>=0){gsel=b;pcT=0;BP(500,.04);if(wall||!wzoom){wall=0;wzoom=1;wset=0;wx=ct[b].x;wy=ct[b].y;}}return;}
    if(HIT&K_A){sc.c=gsel;sc.h=hrs(cy.id,gsel);closeWorld();go(f_fly);}
    if(pcT==14&&pcFor!=gsel){static City t;static Strip s;pcFor=gsel;city_read(&t,gsel);int q=gsel<3?(gsel==0?4:gsel==1?29:48):t.str_[0];strip_read(&s,q,0);img_load(&pcI,s.blob);pcN=s.nb;for(int i=0;i<6;i++)if(i<s.nb){pcP[i]=s.bk[i].par;img_load(&pcB[i],s.bk[i].blob);}else img_free(&pcB[i]);}return;}
  case M_VIEW:if(++sc.n>60&&ok)go(f_endview);return;
  case M_FLY:case M_RAIL:case M_METRO:case M_ROCKET:case M_FUN:case M_BOAT:case M_TAXI:{sc.n++;int n=sc.n;
    if(mode==M_FLY&&n%9==0)beep(70,.12f,0,1,.05f);if(mode==M_RAIL&&n%11==0)beep(n&1?74:82,.05f,0,1,.05f);if(mode==M_METRO&&n%14==0)BP(90,.06);if(mode==M_FUN&&n%12==0)beep(66,.05f,0,1,.05f);if(mode==M_TAXI&&n%13==0)beep(70,.05f,0,1,.04f);if(mode==M_BOAT&&n%22==0)beep(58,.07f,0,1,.04f);
    if(mode==M_ROCKET){if(n<150&&n%30==0)beep(n<120?660:990,.12f,0,0,.05f);if(n>150&&n<300&&n%4==0)beep(40+hs(n,1)%30,.12f,0,2,.05f);if(n>540&&n<620&&n%5==0)beep(50+hs(n,1)%20,.1f,0,2,.04f);}
    if(n>=sc.N||(n>40&&(ok||tap))){static void(*const E[])(void)={f_endfly,f_endtrain,f_endmetro,f_endrocket,f_endfun,f_endboat,f_endtaxi};go(E[mode-M_FLY]);sc.n=sc.N-1<n?sc.N-1:n;}return;}}
  // playing
  TC++;S.t+=.8f;if(S.t>=14400){S.t-=14400;S.day++;if(S.day%4==0)season();}if(S.boost)S.boost--;
  if(HIT&K_START){mainMenu();return;}if(HIT&K_SELECT)speech();if(HIT&K_L)mapZoom(-1);if(HIT&K_R)mapZoom(1);if(HIT&K_X&&mapI.mem){mfree^=1;mox=moy=0;BP(440,.05);}
  if(tap){ptx=tx;pty=ty;mapTouch();if(mode!=M_PLAY||fade)return;}if(ddx||ddy){mox-=ddx/MZF();moy-=ddy/MZF();if(!mox)mox=.01f;}
  if(mfree){float v=2.2f/MZF();if(in->held&K_LEFT)mox-=v;if(in->held&K_RIGHT)mox+=v;if(in->held&K_UP)moy-=v;if(in->held&K_DOWN)moy+=v;if(HIT&K_A)mapPick(80,58);if(HIT&K_B){mfree=0;mox=moy=0;}birds();spots();return;}
  if(S.ways>=0&&S.in<0&&S.st==S.ways&&fabsf(S.x-S.wayx)<14&&fabsf(vx)<2){note("YOU MADE IT");S.ways=-1;BP(784,.08);beep(1047,.12f,.08f,0,.035f);}
  if(lift>=0){float y=G-lift*46;S.y+=y>S.y?1:-1;if(fabsf(y-S.y)<1){S.y=y;S.f=lift;lift=-1;BP(880,.08);}return;}
  int dir=(in->held&K_RIGHT?1:0)-(in->held&K_LEFT?1:0);if(dir&&!ptouch)mox=moy=0;birds();
  if(S.in<0)for(int i=0;i<nsg;i++)if(sg[i].s==S.st&&S.x>sg[i].x+4&&S.x<sg[i].x+sg[i].w-4&&!got(sg[i].h)){setgot(sg[i].h);S.money+=2;char b[80];snprintf(b,80,"%s +$2",str(sg[i].n));note(b);BP(784,.08);beep(988,.08f,.08f,0,.035f);beep(1175,.16f,.16f,0,.035f);}
  spots();
  if(ride.on){Ev*e;float x;vat(ride.l,ride.i,&e,&x);if(e->s!=S.st){go(f_ridest);return;}S.x=clampf(x,20,st->w-20);S.y=G;S.face=e->d;vx=0;if((e->st&&ride.r)||HIT&K_A)use(4);else if(HIT&K_DOWN)beep(1568,.1f,0,1,.1f);return;}
  if(stair.on){int f=stair.f,up=(in->held&K_UP?1:0)-(in->held&K_DOWN?1:0);Bld*b=&st->b[S.in];if(!up)up=dir*(f%2?-1:1);if(up){stair.t+=up*(S.boost?.034f:.022f);anim+=.14f;S.face=up*(f%2?-1:1);}else anim=0;float t=clampf(stair.t,0,1);S.x=footx(f)+(headx(f)-footx(f))*t;S.y=G-(f+t)*46;
    if(stair.t>=1){stair.on=0;if(f==b->fl-1)go(f_roof);else{S.f=f+1;S.y=G-S.f*46;}}else if(stair.t<0){stair.on=0;S.f=f;S.y=G-f*46;}return;}
  if(HIT&K_A&&use(4))return;if(HIT&K_DOWN&&use(2))return;
  if(cab>=0)driving(dir);else walking(dir);
  if(T%1800==0)save();}
#include "draw.c"
static int secs(void){for(int i=0;i<10;i++)sec[i]=at32(WD+4+4*i);return 1;}
int game_init(void){if(!plat_open()){snprintf(err,96,"DATA FILES ARE MISSING");return 0;}u32_ n=plat_size(0);WD=malloc(n);if(!WD||!plat_read(0,0,n,WD)||memcmp(WD,"OBW1",4)){snprintf(err,96,"CANNOT READ WORLD.BIN");return 0;}secs();
  FNT=WD+sec[5]+4;NF_=at32(WD+sec[5]);
  rp=WD+sec[3];nsg=r32();sg=malloc(nsg*sizeof*sg);for(int i=0;i<nsg;i++){sg[i].s=r16();sg[i].x=ri16();sg[i].w=r16();sg[i].n=r16();sg[i].h=r32();}
  rp=WD+sec[6];npick=r32();for(int i=0;i<npick;i++){int a=r8(),b=r16(),c=r16(),d=r16(),e=r16();const u8_*f=rdlg();if(i<80){pick[i].q=a;pick[i].s=b;pick[i].x=c;pick[i].h=d;pick[i].spr=e;pick[i].d=f;}}
  rp=WD+sec[7];for(int i=0;i<19;i++){car[i].n=r16();car[i].v=rf();car[i].a=rf();}
  rp=WD+sec[8];dIntro=rdlg();dMoon[0]=rdlg();dMoon[1]=rdlg();START_S=r16();START_X=r16();PORT0=r16();MOON0=r16();MARS0=r16();RENT=r16();for(int i=0;i<3;i++)PADX[i]=r16();bWorld=r16();wTop=r16();bSmall=r16();bTop=r16();
  NC=at32(WD+sec[2]);for(int i=0;i<NC;i++){rp=item(2,i);ct[i].n=r16();ct[i].lo=rf();ct[i].la=rf();ct[i].z=rf();ct[i].sp=r8();r16();r16();r16();ct[i].dx=ri16();ct[i].dy=ri16();ct[i].x=(int)roundf((ct[i].lo+180)*5);ct[i].y=wTop-(int)roundf(ct[i].la*5*1.22f);}
  {Strip*t=malloc(sizeof*t);int ns=at32(WD+sec[1]);for(int i=0;i<ns;i++)strip_read(t,i,1);free(t);}
  for(int i=0;i<SP_N;i++)if(!img_load(&spr[i],SPR_BLOB[i]))return 0;img_load(&smallI,bSmall);
  int k=plat_load(&S,sizeof S);if(!k||S.v!=SAVEV||S.st<0||S.st>=(int)at32(WD+sec[1])){memset(&S,0,sizeof S);fresh();}
  if(S.ways>=0&&city_of(S.ways)!=city_of(S.st))S.ways=-1;gsel=S.st%NC;int in=S.in;float x=S.x,y=S.y;S.in=-1;into(S.st,x);S.y=y;if(in>=0&&in<st->nbd){S.in=in;S.f=clampi(S.f,0,st->b[in].fl-1);S.y=G-S.f*46;img_load(&room,st->b[in].room);}else{S.f=0;if(S.y<G){S.y=G;}}
  NFl=isDay()?0:1;mode=M_TITLE;camx=0;return !err[0];}

void game_quit(void){if(!err[0]&&S.v==SAVEV)save();}
