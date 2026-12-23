// test build for a PC: plays a script and saves pictures
#include "game.c"
static FILE*F_[2];static u32_ SZ[2];
int plat_open(void){F_[0]=fopen("romfs/world.bin","rb");F_[1]=fopen("romfs/gfx.bin","rb");for(int i=0;i<2;i++){if(!F_[i])return 0;fseek(F_[i],0,SEEK_END);SZ[i]=ftell(F_[i]);}return 1;}
int plat_read(int f,u32_ o,u32_ n,void*b){fseek(F_[f],o,SEEK_SET);return fread(b,1,n,F_[f])==n;}
u32_ plat_size(int f){return SZ[f];} static char sv[70000];static int svn;
int plat_load(void*b,int n){if(svn!=n)return 0;memcpy(b,sv,n);return 1;} void plat_save(const void*b,int n){memcpy(sv,b,n);svn=n;}
void plat_beep(float a,float b,float c,int d,float e){} int plat_season(void){return 1;}
static float dep=0;static Input in;static void step(unsigned held,unsigned hit){in.held=held;in.hit=hit;game_step(&in);game_draw(dep);if(err[0]){printf("ERR %s\n",err);exit(1);}}
static void shot(const char*n){static unsigned char o[400*492*3];memset(o,60,sizeof o);for(int y=0;y<240;y++)for(int x=0;x<400;x++){u16_ c=top_px[dep>0?(x/2*0):0][y/2*VW+x/2];int k=(y*400+x)*3;o[k]=(c>>11)*255/31;o[k+1]=(c>>5&63)*255/63;o[k+2]=(c&31)*255/31;}
  for(int y=0;y<240;y++)for(int x=0;x<320;x++){u16_ c=bot_px[y/2*BW+x/2];int k=((y+250)*400+x+40)*3;o[k]=(c>>11)*255/31;o[k+1]=(c>>5&63)*255/63;o[k+2]=(c&31)*255/31;}char f[80];snprintf(f,80,"shots/%s.ppm",n);FILE*q=fopen(f,"wb");fprintf(q,"P6 400 492 255\n");fwrite(o,1,sizeof o,q);fclose(q);}
static unsigned key(const char*s){static const char*N[]={"left","right","up","down","a","b","x","y","start","select","l","r"};for(int i=0;i<12;i++)if(!strcmp(s,N[i]))return 1u<<i;return 0;}
int main(int c,char**v){if(!game_init()){printf("init: %s\n",err);return 1;}char l[200],a[40];int x,y,z;FILE*f=fopen(v[1],"r");while(fgets(l,200,f)){
  if(sscanf(l,"wait %d",&x)==1)while(x--)step(0,0);else if(sscanf(l,"press %39s",a)==1){step(key(a),key(a));step(0,0);}else if(sscanf(l,"hold %39s %d",a,&x)==2){step(key(a),key(a));while(x--)step(key(a),0);}
  else if(sscanf(l,"touch %d %d",&x,&y)==2){in.touch=1;in.tx=x;in.ty=y;step(0,0);step(0,0);in.touch=0;step(0,0);step(0,0);}else if(sscanf(l,"drag %d %d %d",&x,&y,&z)==3){in.touch=1;in.tx=80;in.ty=60;step(0,0);for(int i=1;i<=z;i++){in.tx=80+x*i/z;in.ty=60+y*i/z;step(0,0);}in.touch=0;step(0,0);}
  else if(sscanf(l,"shot %39s",a)==1)shot(a);else if(sscanf(l,"go %d %d",&x,&y)==2){mode=M_PLAY;dlOn=0;fade=0;S.in=-1;cab=-1;ride.on=0;stair.on=0;lift=-1;into(x,y);S.y=G;}else if(sscanf(l,"in %d %d",&x,&y)==2){bi=x;S.f=y;f_enter();}else if(sscanf(l,"at %d",&x)==1)S.x=x;
  else if(sscanf(l,"time %d",&x)==1){S.t=x*600;NFl=isDay()?0:1;}else if(sscanf(l,"sea %d",&x)==1)S.sea=x;else if(sscanf(l,"loc %d",&x)==1)S.loc=x;else if(sscanf(l,"money %d",&x)==1)S.money=x;else if(sscanf(l,"q %d %d",&x,&y)==2)S.q[x]=y;else if(sscanf(l,"depth %d",&x)==1)dep=x/100.f;
  else if(!strncmp(l,"state",5))printf("st %d %s x %.0f y %.0f in %d f %d mode %d $%d cab %d dlg %d ways %d t %.1f sp0 %s\n",S.st,str(st->name),S.x,S.y,S.in,S.f,mode,S.money,cab,dlOn,S.ways,S.t/600,nsp?sp[0].t:"-");
  else if(!strncmp(l,"gate",4)){for(int i=0;i<st->nbd;i++)if(st->b[i].flags&32){bi=i;S.f=1;f_enter();S.x=158;}}
  else if(sscanf(l,"link %d",&x)==1){int k=0;for(int i=0;i<st->nl;i++)if(st->lk[i].kind==x){S.x=st->lk[i].x;k=1;}printf("link %d %d\n",x,k);}
  else if(!strncmp(l,"station",7)){into(cy.rs,cy.rx);S.y=G;}else if(!strncmp(l,"pad",3)){for(int i=0;i<st->nm;i++)if((st->m[i].f>>1&3)==2)S.x=st->m[i].x+st->m[i].w/2;}
  else if(sscanf(l,"car %d",&x)==1){for(int i=0;i<ncab;i++)if(cabs[i].s==S.st&&cabs[i].k==x)S.x=cabs[i].x;}else if(!strncmp(l,"fare",4))printf("fare on %d act %d s %d x %d d %d dx %d pay %d\n",fare.on,fare.act,fare.s,fare.x,fare.d,fare.dx,fare.pay);
  else if(!strncmp(l,"npc",3)){S.x=st->n[0].x+(l[3]=='l'?-10:0);}else if(!strncmp(l,"all",3)){int n=at32(WD+sec[1]);for(int i=0;i<n;i++){into(i,300);S.y=G;for(int k=0;k<4;k++)step(0,0);for(int b=0;b<st->nbd;b++)if(!(st->b[b].flags&1)){bi=b;S.f=0;f_enter();step(0,0);step(0,0);outside();}}printf("all %d streets ok\n",n);}}
  return 0;}
