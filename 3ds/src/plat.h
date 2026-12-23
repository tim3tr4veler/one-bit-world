// what the game needs from the machine it runs on (3DS now, ESP32 or a PC later)
#pragma once
#include <stdint.h>
#include <stddef.h>
typedef uint8_t u8_; typedef uint16_t u16_; typedef uint32_t u32_;
enum{K_LEFT=1,K_RIGHT=2,K_UP=4,K_DOWN=8,K_A=16,K_B=32,K_X=64,K_Y=128,K_START=256,K_SELECT=512,K_L=1024,K_R=2048};
#define VW 200
#define VH 120
#define BW 160
#define BH 120
typedef struct{unsigned held,hit;int touch,tx,ty;float depth;}Input;      // touch in the 160x120 picture
extern u16_ top_px[2][VW*VH],bot_px[BW*BH];                               // two eyes above, the map below
int  plat_open(void);                                                     // the two data files
int  plat_read(int file,u32_ off,u32_ len,void*buf);                      // 0 world.bin, 1 gfx.bin
u32_ plat_size(int file);
int  plat_load(void*buf,int len);                                         // the saved game
void plat_save(const void*buf,int len);
void plat_beep(float freq,float dur,float at,int type,float vol);         // 0 square 1 triangle 2 saw
int  plat_season(void);                                                   // from the clock of the machine
int  game_init(void);
void game_step(const Input*in);
void game_draw(float depth);
const char*game_error(void);
void game_quit(void);                                                     // saves
