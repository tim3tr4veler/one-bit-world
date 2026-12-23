// One-bit World on the Nintendo 3DS: screens, buttons, touch, sound and the SD card
#include <3ds.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#include <math.h>
#include <sys/stat.h>
#include <time.h>
#include "plat.h"
#define SAVE_DIR "sdmc:/3ds/one-bit-world"
#define SAVE_FILE SAVE_DIR "/save.bin"
static FILE*fl[2];static u32 sz[2];
int plat_open(void){const char*n[2]={"romfs:/world.bin","romfs:/gfx.bin"};for(int i=0;i<2;i++){fl[i]=fopen(n[i],"rb");if(!fl[i])return 0;fseek(fl[i],0,SEEK_END);sz[i]=ftell(fl[i]);setvbuf(fl[i],0,_IONBF,0);}return 1;}
int plat_read(int f,u32_ o,u32_ n,void*b){return fseek(fl[f],o,SEEK_SET)==0&&fread(b,1,n,fl[f])==n;}
u32_ plat_size(int f){return sz[f];}
int plat_load(void*b,int n){FILE*f=fopen(SAVE_FILE,"rb");if(!f)return 0;int k=fread(b,1,n,f);fclose(f);return k==n;}
void plat_save(const void*b,int n){mkdir("sdmc:/3ds",0777);mkdir(SAVE_DIR,0777);FILE*f=fopen(SAVE_FILE ".new","wb");if(!f)return;int k=fwrite(b,1,n,f);k=fclose(f)==0&&k==n;if(k){remove(SAVE_FILE);rename(SAVE_FILE ".new",SAVE_FILE);}}
int plat_season(void){time_t t=time(0);struct tm*q=gmtime(&t);static const int S[]={3,3,0,0,0,1,1,1,2,2,2,3};return q?S[q->tm_mon]:1;}
// sound: twelve simple voices mixed on the processor
#define RATE 22050
#define BUF 512
static struct{float ph,st,v;int ty,wait,left,len;}vo[24];static int snd;static s16*mixb;static ndspWaveBuf wb[4];
void plat_beep(float f,float d,float at,int ty,float v){if(!snd)return;int b=0;for(int i=0;i<24;i++){if(vo[i].left<=0){b=i;break;}if(vo[i].left<vo[b].left)b=i;}vo[b].ph=0;vo[b].st=f/RATE;vo[b].v=v*(ty==1?26000:15000);vo[b].ty=ty;vo[b].wait=at*RATE;vo[b].left=vo[b].len=d*RATE;}
static void fill(s16*o){static int acc[BUF];memset(acc,0,sizeof acc);for(int i=0;i<24;i++){if(vo[i].left<=0)continue;int a=0;if(vo[i].wait){a=vo[i].wait<BUF?vo[i].wait:BUF;vo[i].wait-=a;}
    for(;a<BUF&&vo[i].left>0;a++,vo[i].left--){float p=vo[i].ph,s=vo[i].ty==0?(p<.5f?1:-1):vo[i].ty==1?(p<.5f?4*p-1:3-4*p):2*p-1;float e=(float)vo[i].left/vo[i].len;acc[a]+=(int)(s*vo[i].v*e);p+=vo[i].st;if(p>=1)p-=1;vo[i].ph=p;}}
  for(int i=0;i<BUF;i++){int v=acc[i];o[i]=v>32000?32000:v<-32000?-32000:v;}DSP_FlushDataCache(o,BUF*2);}
static void sound_init(void){if(R_FAILED(ndspInit()))return;mixb=linearAlloc(BUF*2*4);if(!mixb){ndspExit();return;}snd=1;ndspSetOutputMode(NDSP_OUTPUT_STEREO);ndspChnSetInterp(0,NDSP_INTERP_LINEAR);ndspChnSetRate(0,RATE);ndspChnSetFormat(0,NDSP_FORMAT_MONO_PCM16);float m[12]={0};m[0]=m[1]=.8f;ndspChnSetMix(0,m);memset(wb,0,sizeof wb);for(int i=0;i<4;i++){wb[i].data_vaddr=mixb+i*BUF;wb[i].nsamples=BUF;fill(mixb+i*BUF);ndspChnWaveBufAdd(0,&wb[i]);}}
static void sound_run(void){if(snd)for(int i=0;i<4;i++)if(wb[i].status==NDSP_WBUF_DONE){fill((s16*)wb[i].data_vaddr);ndspChnWaveBufAdd(0,&wb[i]);}}
// every game pixel becomes 2x2 on the screen; the screens of the 3DS lie on their side
static void show(gfxScreen_t s,gfx3dSide_t e,const u16_*p,int w,int h){u16 a,b;u32*o=(u32*)gfxGetFramebuffer(s,e,&a,&b);for(int x=0;x<w;x++){const u16_*q=p+x+(h-1)*w;u32*o2=o+h;for(int y=0;y<h;y++,q-=w){u32 c=*q;c|=c<<16;*o++=c;*o2++=c;}o=o2;}}
u32 __stacksize__=128*1024;
// a short diary of the start, so a problem on a real console can be found: 3ds/one-bit-world/log.txt
static void diary(const char*m){static int n;mkdir("sdmc:/3ds",0777);mkdir(SAVE_DIR,0777);FILE*f=fopen(SAVE_DIR "/log.txt",n++?"a":"w");if(f){fprintf(f,"%8lu ms  %s\n",(unsigned long)(svcGetSystemTick()/268112),m);fclose(f);}}
static void plain(u16 c){for(int b=0;b<2;b++){for(int s=0;s<3;s++){u16 w,h;u16*p=(u16*)gfxGetFramebuffer(s==2?GFX_BOTTOM:GFX_TOP,s==1?GFX_RIGHT:GFX_LEFT,&w,&h);for(int i=0;i<w*h;i++)p[i]=c;}gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();}}
int main(void){
  gfxInit(GSP_RGB565_OES,GSP_RGB565_OES,false);gfxSet3D(true);gfxSetDoubleBuffering(GFX_BOTTOM,true);bool n3=false;APT_CheckNew3DS(&n3);if(n3)osSetSpeedupEnable(true);
  plain(0x1908);diary(n3?"screens ready, New 3DS":"screens ready, Old 3DS");
  bool rom=R_SUCCEEDED(romfsInit());diary(rom?"data found":"NO DATA");sound_init();diary(snd?"sound ready":"no sound");int ok=rom&&game_init();diary(ok?"game ready":rom?game_error():"stopped");
  if(!ok){gfxExit();gfxInitDefault();consoleInit(GFX_TOP,0);printf("\n One-bit World could not start.\n\n %s\n\n Press START to leave.",rom?game_error():"The game data is missing.");while(aptMainLoop()){hidScanInput();if(hidKeysDown()&KEY_START)break;gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();}gfxExit();return 0;}
  u64 last=osGetTime();float acc=0;unsigned pend=0;int slow=0;
  while(aptMainLoop()){hidScanInput();u32 h=hidKeysHeld(),d=hidKeysDown();circlePosition cp;hidCircleRead(&cp);static u32 cold;u32 ch=0;if(cp.dx<-45)ch|=KEY_DLEFT;if(cp.dx>45)ch|=KEY_DRIGHT;if(cp.dy>70)ch|=KEY_DUP;if(cp.dy<-70)ch|=KEY_DDOWN;d|=ch&~cold;cold=ch;h|=ch;
    static const u32 M[][2]={{KEY_DLEFT,K_LEFT},{KEY_DRIGHT,K_RIGHT},{KEY_DUP,K_UP},{KEY_DDOWN,K_DOWN},{KEY_A,K_A},{KEY_B,K_B},{KEY_X,K_X},{KEY_Y,K_Y},{KEY_START,K_START},{KEY_SELECT,K_SELECT},{KEY_L,K_L},{KEY_R,K_R}};
    static Input in;in.held=0;
#ifdef QUITTEST
    {static int f;if(++f==400)break;}
#endif
   for(int i=0;i<12;i++){if(h&M[i][0])in.held|=M[i][1];if(d&M[i][0])pend|=M[i][1];}
    if(h&KEY_TOUCH){touchPosition t;hidTouchRead(&t);in.touch=1;in.tx=t.px/2;in.ty=t.py/2;}else in.touch=0;
    // the game counts 60 steps a second even when a picture takes longer
    u64 now=osGetTime();acc+=(now-last)*.06f;last=now;if(acc>4)acc=4;int n=0;while(acc>=.5f&&n<4){in.hit=pend;pend=0;game_step(&in);acc-=1;n++;}
    if(game_error()){diary(game_error());break;}
    float s3=osGet3DSliderState();
#ifdef PROF
    s3=1;static float ta,tb;u64 t0=svcGetSystemTick();
#endif
    game_draw(s3);
#ifdef PROF
    u64 t1=svcGetSystemTick();
#endif
    show(GFX_TOP,GFX_LEFT,top_px[0],VW,VH);if(s3>.02f)show(GFX_TOP,GFX_RIGHT,top_px[1],VW,VH);else show(GFX_TOP,GFX_RIGHT,top_px[0],VW,VH);show(GFX_BOTTOM,GFX_LEFT,bot_px,BW,BH);
#ifdef PROF
    {static int k;ta+=(t1-t0)/268111.856f;tb+=(svcGetSystemTick()-t1)/268111.856f;if(++k%60==0){char b[90];snprintf(b,90,"draw %.2f ms  show %.2f ms  mem %lu",ta/60,tb/60,(unsigned long)osGetMemRegionFree(MEMREGION_APPLICATION)/1024);svcOutputDebugString(b,strlen(b));ta=tb=0;}}
#endif

    sound_run();{static int f;if(!f++)diary("first picture");}gfxFlushBuffers();gfxSwapBuffers();gspWaitForVBlank();(void)slow;}
  diary("closing");game_quit();
  // the data files must be closed before the data itself goes away, or the console stops with an error
  for(int i=0;i<2;i++)if(fl[i]){fclose(fl[i]);fl[i]=0;}
  if(snd){snd=0;ndspChnWaveBufClear(0);ndspExit();linearFree(mixb);}
  romfsExit();diary("closed well");gfxExit();return 0;}
