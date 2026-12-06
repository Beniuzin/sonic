/* ===========================================================================
   SONIC.EXE  -  fan horror platformer for Game Boy Advance (Mode 4)
   Original code and original pixel art (Sonic-inspired). Not affiliated with SEGA.
   Controls: D-Pad = move | A = jump | B (hold) = run | START = begin
   =========================================================================== */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32;
typedef signed char s8; typedef signed short s16; typedef signed int s32;

#ifdef HOST
#include <string.h>
static u8 host_io[0x400] __attribute__((aligned(4)));
static u16 host_pal[256];
static u16 host_vram[0xC000];
#define IO16(o) (*(volatile u16*)(host_io+(o)))
#define IO32(o) (*(volatile u32*)(host_io+(o)))
#define PAL host_pal
#define VRAM host_vram
#else
#define IO16(o) (*(volatile u16*)(0x04000000+(o)))
#define IO32(o) (*(volatile u32*)(0x04000000+(o)))
#define PAL ((volatile u16*)0x05000000)
#define VRAM ((u16*)0x06000000)

/* tiny libc replacements (compiler may emit calls to these) */
void* memcpy(void* d,const void* s,unsigned n){ u8* a=(u8*)d; const u8* b=(const u8*)s; while(n--)*a++=*b++; return d; }
void* memset(void* d,int v,unsigned n){ u8* a=(u8*)d; while(n--)*a++=(u8)v; return d; }
#endif

#define RGB(r,g,b) ((r)|((g)<<5)|((b)<<10))

/* ----- input ----- */
#define K_A 1
#define K_B 2
#define K_SEL 4
#define K_START 8
#define K_RIGHT 16
#define K_LEFT 32
#define K_UP 64
#define K_DOWN 128

/* ----- palette ----- */
static const u16 PAL_BASE[34]={
 RGB(0,0,0),RGB(31,31,31),RGB(1,0,1),RGB(3,9,28),RGB(1,3,16),RGB(30,22,15),RGB(27,2,2),RGB(9,9,12),
 RGB(26,1,1),RGB(23,0,1),RGB(20,0,1),RGB(17,0,1),RGB(14,0,1),RGB(11,0,1),RGB(8,0,0),RGB(5,0,0),
 RGB(8,0,1),RGB(4,0,1),RGB(2,0,0),RGB(0,0,0),RGB(4,1,1),RGB(18,0,1),RGB(14,14,14),RGB(27,11,11),
 RGB(17,3,5),RGB(26,0,0),RGB(11,0,0),RGB(30,24,2),RGB(26,3,3),RGB(13,6,3),RGB(31,0,0),RGB(20,20,22),
 RGB(28,27,22),RGB(30,30,26)};

static const char* const SPR_SONIC_STAND[16]={
"D.......BB......",
"..DDDDD.BB......",
"...DDDBBBBBWB...",
"....DBBBBBWWWB..",
".....BBBBBWWKB..",
"DDDDBBBBBBWWKSB.",
"..DDDBBBBBSWSSKK",
"....DBBBBBSSSSS.",
"...DDDBBBBBSSS..",
"..DDDBBBSSSS....",
".D...BBBSSSSS...",
".....BBBSSSS.WW.",
"......BBSSBS.W..",
"......WBBBBW....",
".....RRRR.RRRR..",
".....RRRR.RRRR..",
};
static const char* const SPR_SONIC_RUN1[16]={
"D.......BB......",
"..DDDDD.BB......",
"...DDDBBBBBWB...",
"....DBBBBBWWWB..",
".....BBBBBWWKB..",
"DDDDBBBBBBWWKSB.",
"..DDDBBBBBSWSSKK",
"....DBBBBBSSSSS.",
"...DDDBBBBBSSS..",
"..DDDBBBSSSS....",
".D...BBBSSSSS...",
".....BBBSSSS.WW.",
"......BBSSBB.W..",
"...W.B.BBB..RWR.",
"..RRRR.....RRRRR",
"..RRRR......RRR.",
};
static const char* const SPR_SONIC_RUN2[16]={
"D.......BB......",
"..DDDDD.BB......",
"...DDDBBBBBWB...",
"....DBBBBBWWWB..",
".....BBBBBWWKB..",
"DDDDBBBBBBWWKSB.",
"..DDDBBBBBSWSSKK",
"....DBBBBBSSSSS.",
"...DDDBBBBBSSS..",
"..DDDBBBSSSS....",
".D...BBBSSSSS...",
".....BBBSSWS.WW.",
"......BBSRRR.W..",
".......BRRRRR...",
".......RRRR.....",
".......RRR......",
};
static const char* const SPR_SONIC_BALL[16]={
"................",
".......DD.......",
"....DDDDDDDD....",
"...DDBBDBBBDD...",
"..DDBBDBDBBBDD..",
"..DBBDBBBSSSBD..",
"..DBDBBBBSSSBD..",
".DDDBBBBBSSSBDD.",
".DDBBBBBBBDBBDD.",
"..DBBBBBBDBBBD..",
"..DBBBBBDBBBBD..",
"..DDBBBDBBBBDD..",
"...DDBBBBBBDD...",
"....DDDDDDDD....",
".......DD.......",
"................",
};
static const char* const SPR_EGGMAN[20]={
"....................",
".......SSSSSSS......",
".....SSSSSSSSSSS....",
".....SSSSSSSSSSS....",
".....KKKKKKKKKKK....",
".....SYKEYSYEKYS....",
".....SYYYYSYYYYS....",
".....SSSSMMMSSSS....",
".....MMMMMMMMMMM....",
"...OMMMMMMMMMMMMMO..",
"...OMMMMMMMMMMMMMO..",
"..OOOMMMMMMMMMMMOOO.",
"..OOOOOOOMMMOOOOOOO.",
".OOOOOOOOOGOOOOOOOOO",
"..OOOKKKKGGGKKKKKKK.",
".OOOOOOOOOGOOOOOOOO.",
"OOOOOOOOOOOOOOOOOO..",
"...OKKKKOOOOOKKKKO..",
"...KKKKKKOOOKKKKKK..",
"...KKKKKKOOOKKKKKK..",
};
static const char* const SPR_FLICKY[16]={
"................",
"..X.............",
"...X............",
"....X...........",
"....XX.FFF......",
"....XFXFWWWF....",
"....FXFWWEEWb...",
"...FFXXWWEEWbb..",
"...FFFfXWWWFbbbb",
"...FFfffffffbF..",
"...FXffffffxfF..",
"...FffffffxffF..",
"....fffXffxff...",
".....ffffxff....",
"......fffXf.....",
"......f...f.....",
};
static const char* const SPR_FACE[16]={
".......DD.......",
"....DDBBBBDD....",
"...DBBBBBBBBD...",
"..DBBBBBBBBBBD..",
".DBBKKKBBBKKKBD.",
".DBKKKKKBKKKKBD.",
".DBKEEKKBKEEKKD.",
".BBKKEKKBKKEKBB.",
".BBBXKKBBBKXKBB.",
".DBBKKKKKKKKBBD.",
".DBWKWKWKWKWKBD.",
".DBXKKXKKXKKXBD.",
"..DKWKWKWKWKWD..",
"...DKKKKKKKKD...",
"....XDBBBBDD....",
".......DD..X....",
};
static const char* const SPR_RING[8]={
"...GG...",
".GYGGGG.",
".GG..GG.",
"GG....GG",
"GG....GG",
".GG..GG.",
".GGGGGG.",
"...GG...",
};


static const u16 NOTE[36]={1046,1102,1155,1205,1253,1297,1339,1379,1417,1452,1486,1517,1547,1575,1602,1627,1650,1673,1694,1714,1732,1750,1767,1783,1798,1812,1825,1837,1849,1860,1871,1881,1890,1899,1907,1915};


/* ---------------------------------------------------------------- state */
#define WORLD_W 2640
#define NEN 9
#define NRING 24
static const s16 EN_X0[NEN]={420,640,900,1080,1330,1520,1740,1900,2040};
static const s16 RING_X[NRING]={200,230,260,520,550,580,760,790,1000,1030,1060,1240,1270,1500,1530,1560,1800,1830,2050,2080,2110,2150,2180,2210};

enum { ST_TITLE, ST_CUT, ST_PLAY, ST_KILL, ST_END };
enum { CUT_INTRO, CUT_EGG, CUT_END };

static u16* back; static int page;
static u32 rs=0x1234567u;
static int state, frame, keys, oldkeys, pressed;
static int px,py,vx,vy,face,og,aniF,rings,inv,chk,shake;
static int en_x[NEN],en_d[NEN],en_alive[NEN];
static u8 ring_got[NRING];
static int eg_x,eg_active,eg_alive,egg_seen,kill_t;
static int scare_t,scare_len,scare_die,scare_cd,trig;
static int gold_seen;
static int glitch_t,pal_t,pal_mode,pal_force,pal_last=-1,gold_blood;
static int cut_kind,cut_i,cut_n,cut_t;
static const char* const* cut_txt;
static int mus_i,mus_t,mus_mode,mus_cd,mus_len,sfx_t,title_t,end_t;
static int drip_x[8],drip_l[8];
int dbg_god=0;

typedef struct { s32 x,y,vx,vy; u8 life,col; } Part;
static Part pt[64];
typedef struct { s16 x,y; } Decal;
static Decal dec[48]; static int dec_n;

static const char* const T_INTRO[3]={
 "THE FLICKIES\nSTOPPED SINGING.",
 "SOMETHING WEARS\nTHEIR SKIN NOW.",
 "EGGMAN...\nI CAN HEAR YOU\nBREATHING." };
static const char* const T_EGG[2]={
 "EGGMAN:\nS-SONIC...? YOUR\nEYES...",
 "EGGMAN:\nSTAY BACK! I DID\nNOT WANT THIS!" };
static const char* const T_END[3]={
 "THE SCREAMING\nSTOPPED.",
 "THERE IS NO ONE\nLEFT TO SAVE.",
 "YOU WILL PLAY\nAGAIN." };

static u32 rnd(void){ rs=rs*1664525u+1013904223u; return rs>>8; }
static int rndn(int n){ return (int)((rnd()*(u32)n)>>24); }
static int iabs(int a){ return a<0?-a:a; }

/* ---------------------------------------------------------------- video */
static volatile u16 dma_val;
static void dma_fill(u16* dst,u16 v,u32 n){
#ifdef HOST
  while(n--)*dst++=v;
#else
  dma_val=v; IO32(0xD4)=(u32)&dma_val; IO32(0xD8)=(u32)dst; IO32(0xDC)=n|(2u<<23)|(1u<<31);
#endif
}
static void fill_screen(u8 c){ dma_fill(back,(u16)(c|(c<<8)),19200); }

static void fillrect(int x,int y,int w,int h,u8 c){
  int x0=x>>1, x1=(x+w+1)>>1;
  if(x0<0)x0=0; if(x1>120)x1=120;
  if(y<0){h+=y;y=0;} if(y+h>160)h=160-y;
  if(x0>=x1||h<=0)return;
  u16 v=(u16)(c|(c<<8));
  for(int j=0;j<h;j++){ u16* p=back+(y+j)*120+x0; for(int i=x0;i<x1;i++)*p++=v; }
}
static int cmap(char c){
  switch(c){
   case 'W':return 1; case 'K':return 2; case 'B':return 3; case 'D':return 4; case 'S':return 5;
   case 'R':return 6; case 'F':return 23; case 'f':return 24; case 'X':return 25; case 'x':return 26;
   case 'G':return 27; case 'O':return 28; case 'M':return 29; case 'E':return 30; case 'g':return 31;
   case 'b':return 32; case 'Y':return 33; }
  return 0;
}
static void draw_spr(const char* const* r,int w,int h,int x,int y,int s,int fx,int fy){
  x&=~1;
  for(int j=0;j<h;j++){
    const char* row=r[fy?h-1-j:j];
    for(int i=0;i<w;i++){
      int c=cmap(row[fx?w-1-i:i]);
      if(c) fillrect(x+i*s,y+j*s,s,s,(u8)c);
    }
  }
}

/* 5x7 font: A-Z . , ! ? - : */
static const u8 FONT[32][7]={
{14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},
{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},{14,17,16,23,17,17,15},{17,17,17,31,17,17,17},
{14,4,4,4,4,4,14},{7,2,2,2,2,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
{17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},
{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},{15,16,16,14,1,1,30},{31,4,4,4,4,4,4},
{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
{17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
{0,0,0,0,0,12,12},{0,0,0,0,12,4,8},{4,4,4,4,4,0,4},{14,17,1,6,4,0,4},{0,0,0,31,0,0,0},{0,12,12,0,12,12,0}};
static int gidx(char c){
  if(c>='A'&&c<='Z')return c-'A';
  switch(c){case '.':return 26;case ',':return 27;case '!':return 28;case '?':return 29;case '-':return 30;case ':':return 31;}
  return -1;
}
static void draw_text(const char* s,int x,int y,int col,int xs,int ys,int maxc){
  int cx=x&~1, cy=y, n=0;
  while(*s && n<maxc){
    char c=*s++; n++;
    if(c=='\n'){ cx=x&~1; cy+=9*ys; continue; }
    int g=gidx(c);
    if(g>=0){
      for(int j=0;j<7;j++){ int bits=FONT[g][j];
        for(int i=0;i<5;i++) if(bits&(16>>i)) fillrect(cx+i*2*xs,cy+j*ys,2*xs,ys,(u8)col); }
    }
    cx+=12*xs;
  }
}
static int text_len(const char* s){ int n=0; while(*s){ n++; s++; } return n; }

/* ---------------------------------------------------------------- palette */
static u16 basecol(int i){
  if(i==27&&gold_blood) return RGB(24,0,0);
  return PAL_BASE[i];
}
static void set_pal(int mode){
  for(int i=0;i<34;i++){
    u16 c=basecol(i); int r=c&31,g=(c>>5)&31,b=(c>>10)&31;
    if(mode==1){ r=31-r; g=31-g; b=31-b; }
    else if(mode==2){ int t=r; r=b; b=t; }
    else if(mode==3){ int a=(r+g+b)>>1; if(a>31)a=31; r=g=b=a; }
    PAL[i]=(u16)RGB(r,g,b);
  }
}

/* ---------------------------------------------------------------- sound */
static void snd_init(void){ IO16(0x84)=0x80; IO16(0x80)=0xFF77; IO16(0x82)=2; }
static void sfx_jump(void){ IO16(0x60)=0x23; IO16(0x62)=0x8280; IO16(0x64)=0x8000|NOTE[19]; }
static void sfx_ring(void){ IO16(0x60)=0; IO16(0x62)=(9<<12)|(1<<8)|(2<<6); IO16(0x64)=0x8000|NOTE[31]; }
static void sfx_splat(void){ IO16(0x78)=(13<<12)|(3<<8); IO16(0x7C)=0x8000|(5<<4)|3; }
static void sfx_hit(void){ IO16(0x60)=0x79; IO16(0x62)=(12<<12)|(3<<8)|(2<<6); IO16(0x64)=0x8000|NOTE[24]; sfx_splat(); }
static void sfx_scare(void){
  IO16(0x78)=(15<<12)|(7<<8); IO16(0x7C)=0x8000|(1<<4)|1;
  IO16(0x60)=0x79; IO16(0x62)=(15<<12)|(7<<8)|(1<<6); IO16(0x64)=0x8000|1983;
}
static void music(void){
  if(state==ST_TITLE||state==ST_END) return;
  if(glitch_t>0){ /* bugged pitch: write frequency without retriggering */
    int r=NOTE[12+rndn(20)]+rndn(60)-30; if(r<1)r=1; if(r>2040)r=2040; IO16(0x6C)=(u16)r;
  }
  if(--mus_t>0) return;
  mus_t=mus_len+(mus_mode==3?rndn(10):0);
  static const u8 TUNE[16]={24,22,19,18,19,15,12,255,24,23,19,17,15,14,11,255};
  int i=mus_i&15, n;
  if(mus_mode==1) n=TUNE[15-i]; else n=TUNE[i];
  if(n!=255 && mus_mode==2){ n=36-n; if(n>35)n=35; }
  if(n!=255){
    int r=NOTE[n];
    if(mus_mode==3){ r+=rndn(41)-20; if(rndn(4)==0) r-=90; if(r<1)r=1; }
    if(mus_mode==1) IO16(0x68)=(0<<12)|(1<<11)|(1<<8)|(2<<6);
    else IO16(0x68)=(10<<12)|(2<<8)|(2<<6);
    IO16(0x6C)=0x8000|(u16)r;
  }
  mus_i++;
  if(i==15){ if(--mus_cd<=0){ mus_mode=rndn(4); mus_cd=1+rndn(3); } }
}

/* ---------------------------------------------------------------- world */
static int gy(int x){
  if(x<0)x=0;
  int sec=(x>>8)&1;
  int t=(x>>2)&63; if(t>=32)t=63-t;
  return 118-(sec?((t*3)>>2):0);
}
static void add_decal(int x,int y){ dec[dec_n&47].x=(s16)x; dec[dec_n&47].y=(s16)y; dec_n++; }
static void blood(int wx,int wy,int n){
  for(int k=0;k<n;k++){
    int i=-1; for(int j=0;j<64;j++) if(pt[j].life==0){ i=j; break; }
    if(i<0) return;
    pt[i].x=wx<<8; pt[i].y=wy<<8; pt[i].vx=(rndn(200)-100)*8; pt[i].vy=-(300+rndn(200)*5);
    pt[i].life=(u8)(40+rndn(30)); pt[i].col=(u8)(rndn(3)?25:26);
  }
}
static void parts_update(void){
  for(int i=0;i<64;i++) if(pt[i].life){
    pt[i].x+=pt[i].vx; pt[i].y+=pt[i].vy; pt[i].vy+=60; pt[i].life--;
    int wx=pt[i].x>>8, wy=pt[i].y>>8;
    if(wy>=gy(wx)){ add_decal(wx,gy(wx)+rndn(6)); pt[i].life=0; }
  }
}
static void reset_level_things(void){
  for(int i=0;i<NEN;i++){ en_x[i]=EN_X0[i]; en_d[i]=(i&1)?1:-1; en_alive[i]=1; }
  for(int i=0;i<NRING;i++) ring_got[i]=0;
  for(int i=0;i<64;i++) pt[i].life=0;
}
static void respawn(void){
  px=chk<<8; py=(gy(chk+16)-32)<<8; vx=vy=0; rings=0; inv=70; scare_die=0;
  reset_level_things();
  if(egg_seen){ eg_x=2290; eg_active=1; eg_alive=1; }
}
static void game_reset(void){
  state=ST_TITLE; px=40<<8; py=0; vx=vy=0; face=0; rings=0; inv=0; chk=40; egg_seen=0; eg_active=0; eg_alive=0;
  scare_t=0; scare_cd=900+rndn(1500); trig=0; glitch_t=0; pal_t=0; pal_mode=0; pal_force=0; gold_blood=0;
  mus_i=0; mus_t=1; mus_mode=0; mus_cd=2; mus_len=14; title_t=0; end_t=0; kill_t=0; shake=0;
  for(int i=0;i<48;i++){ dec[i].x=0; dec[i].y=-50; }
  for(int i=0;i<8;i++){ drip_x[i]=rndn(120)*2; drip_l[i]=rndn(40); }
  reset_level_things();
}

static void start_cut(int kind){
  cut_kind=kind; cut_i=0; cut_t=0; state=ST_CUT;
  if(kind==CUT_INTRO){ cut_txt=T_INTRO; cut_n=3; }
  else if(kind==CUT_EGG){ cut_txt=T_EGG; cut_n=2; }
  else { cut_txt=T_END; cut_n=3; }
  mus_mode=1; mus_len=22;
}
static void start_scare(int len,int die){
  scare_t=len; scare_len=len; scare_die=die; sfx_scare();
}

/* ---------------------------------------------------------------- effects */
static void tear(void){
  int y0=rndn(150), h=2+rndn(12), s=rndn(13)-6; if(s==0)s=3;
  for(int y=y0;y<y0+h&&y<160;y++){
    u16* r=back+y*120;
    if(s>0){ for(int i=119;i>=s;i--) r[i]=r[i-s]; }
    else { int m=-s; for(int i=0;i<120-m;i++) r[i]=r[i+m]; }
  }
}
static void corrupt(void){
  int h=2+rndn(10), sy=rndn(148), dy=rndn(148), hx=rndn(60), w=10+rndn(50), sx=rndn(60);
  for(int j=0;j<h;j++){
    u16* d=back+(dy+j)*120+hx; u16* s=back+(sy+j)*120+sx;
    for(int i=0;i<w;i++) d[i]=s[i];
  }
}
static void static_noise(int n){
  for(int i=0;i<n;i++) fillrect(rndn(120)*2,rndn(160),2,1,(u8)(rndn(2)?1:2));
}
static void post_fx(int fear){
  static_noise(4+fear*10);
  if(glitch_t>0){ glitch_t--; tear(); if(rndn(2)) corrupt(); }
  else if(rndn(300)<fear*2+1) glitch_t=2+rndn(8);
  if(pal_t>0){ pal_t--; if(pal_t==0) pal_mode=0; }
  else if(rndn(500)<fear*2+(state==ST_PLAY?1:0)){ pal_mode=1+rndn(3); pal_t=2+rndn(5); }
}

/* ---------------------------------------------------------------- scene drawing */
static void draw_sky_and_hills(int cam){
  for(int b=0;b<14;b++) dma_fill(back+b*960,(u16)((15-(b>>1))|((15-(b>>1))<<8)),960);
  for(int b=14;b<20;b++) dma_fill(back+b*960,0x1414,960);
  for(int sx=0;sx<240;sx+=4){
    int wx=sx+(cam>>3); int t=(wx>>2)&63; if(t>=32)t=63-t;
    int top=70-t; fillrect(sx,top,4,120-top,16);
  }
  for(int sx=0;sx<240;sx+=4){
    int wx=sx+(cam>>1)+60; int t=(wx>>1)&63; if(t>=32)t=63-t;
    int top=96-t; fillrect(sx,top,4,120-top,17);
  }
}
static void draw_chains(int cam){
  for(int k=0;k<40;k++){
    int sx=k*72+20-(cam>>1);
    if(sx<-12||sx>240) continue;
    int len=24+((k*37)&63);
    fillrect(sx,0,2,len,22);
    fillrect(sx-4,len,10,8,23); fillrect(sx-2,len+8,6,3,24);
    fillrect(sx,len+2,2,2,1); fillrect(sx,len+3,2,1,30);
    if(((frame>>5)+k)&3) {} else fillrect(sx,len+2,2,2,23);
  }
}
static void draw_drips(void){
  for(int i=0;i<8;i++){
    if((frame&3)==0){ drip_l[i]++; if(drip_l[i]>150){ drip_l[i]=0; drip_x[i]=rndn(120)*2; } }
    fillrect(drip_x[i],0,2,drip_l[i],26); fillrect(drip_x[i],drip_l[i]-2,2,3,25);
  }
}
static void draw_ground(int cam,int flat){
  for(int sx=0;sx<240;sx+=4){
    int wx=cam+sx+2; int g=flat?flat:gy(wx);
    fillrect(sx,g,4,160-g,20); fillrect(sx,g,4,3,21);
    u32 h=(((u32)(wx>>2))*2654435761u)>>28;
    if(h<5) fillrect(sx,g+6+(int)h*9,4,3,19);
  }
}
static void draw_decals(int cam){
  for(int i=0;i<48;i++){ if(dec[i].y<0) continue; int sx=dec[i].x-cam;
    if(sx<-8||sx>240) continue; fillrect(sx,dec[i].y,4,2,26); fillrect(sx+2,dec[i].y,2,1,25); }
}
static void draw_parts(int cam){
  for(int i=0;i<64;i++) if(pt[i].life) fillrect((pt[i].x>>8)-cam,pt[i].y>>8,2,2,pt[i].col);
}
static void draw_sonic(int sx,int sy,int s,int mode){
  const char* const* sp=SPR_SONIC_STAND;
  if(mode==1) sp=((aniF>>7)&1)?SPR_SONIC_RUN2:SPR_SONIC_RUN1;
  else if(mode==2) sp=SPR_SONIC_BALL;
  draw_spr(sp,16,16,sx,sy,s,face,glitch_t>0&&rndn(3)==0);
}

static void draw_dialog_box(void){
  fillrect(8,96,224,64,2); fillrect(8,96,224,2,25); fillrect(8,158,224,2,25);
  fillrect(8,96,2,64,25); fillrect(230,96,2,64,25);
  const char* s=cut_txt[cut_i];
  int n=cut_t>>1;
  draw_text(s,18,103,1,1,2,n);
  if(n>=text_len(s) && ((frame>>4)&1)) fillrect(216,146,6,6,25);
}

/* ---------------------------------------------------------------- game init */
void game_init(void){
  IO16(0x204)=0x4317;
  IO16(0)=4|0x400; page=0; back=VRAM+0x5000;
  set_pal(0); snd_init(); game_reset();
}

static void flip(void){
#ifndef HOST
  while(IO16(0x06)>=160);
  while(IO16(0x06)<160);
#endif
  page^=1;
  IO16(0)=(u16)(4|0x400|(page?0x10:0));
  back=page?VRAM:(VRAM+0x5000);
}

/* ---------------------------------------------------------------- per-state */
static void do_title(void){
  title_t++;
  fill_screen(2);
  for(int b=0;b<20;b++) if(rndn(5)==0) fillrect(0,rndn(160),240,1+rndn(3),(u8)(15-rndn(3)));
  draw_drips();
  const char* t="SONIC.EXE";
  for(int i=0;i<9;i++){
    int yo=0; if(rndn(40)==0) yo=rndn(9)-4;
    int col=(rndn(30)==0)?1:30;
    char b[2]; b[0]=t[i]; b[1]=0;
    draw_text(b,12+i*24,36+yo,col,2,4,1);
  }
  if((title_t>>5)&1) draw_text("PRESS START",54,104,1,1,2,99);
  draw_text("WARNING:\nGORE AND FLASHING.",30,126,22,1,1,99);
  if(rndn(100)<4) tear();
  if(pressed&K_START){ game_reset(); state=ST_TITLE; start_cut(CUT_INTRO); }
}

static void do_cut(void){
  cut_t++;
  int flat=96;
  draw_sky_and_hills(0); draw_chains(frame>>2); draw_ground(0,flat); draw_drips();
  int jx=(glitch_t>0)?(rndn(5)-2)*2:0;
  if(cut_kind==CUT_INTRO){
    draw_sonic(24+jx,0,6,0);
    draw_spr(SPR_FLICKY,16,16,150,20+((frame>>4)&1)*2,4,0,0);
    draw_spr(SPR_FLICKY,16,16,196,50,2,1,0);
  } else if(cut_kind==CUT_EGG){
    draw_sonic(16+jx,32,4,0);
    draw_spr(SPR_EGGMAN,20,20,140-jx,16,4,1,0);
  } else {
    fillrect(60,flat-4,120,10,26); fillrect(80,flat-6,60,6,25);
    draw_sonic(72+jx,0,6,0);
  }
  draw_dialog_box();
  if(rndn(60)==0) glitch_t=2+rndn(4);
  int total=text_len(cut_txt[cut_i]);
  if(pressed&(K_A|K_B|K_START)){
    if((cut_t>>1)<total) cut_t=total*2;
    else {
      cut_i++; cut_t=0;
      if(cut_i>=cut_n){
        if(cut_kind==CUT_END){ state=ST_END; end_t=0; mus_mode=0; }
        else {
          state=ST_PLAY; mus_len=14; mus_mode=0;
          if(cut_kind==CUT_EGG){ egg_seen=1; chk=1950; eg_x=2290; eg_active=1; eg_alive=1; }
        }
      }
    }
  }
}

static void do_end(void){
  end_t++;
  fill_screen(2);
  if(rndn(3)==0) fillrect(0,rndn(160),240,1+rndn(2),(u8)(14+rndn(2)));
  draw_text("THE END?",24+((glitch_t>0)?(rndn(5)-2)*2:0),50,30,2,4,99);
  if(end_t>150 && ((end_t>>5)&1)) draw_text("PRESS START",54,120,22,1,2,99);
  if(rndn(80)==0) glitch_t=2+rndn(5);
  if(end_t>150 && (pressed&K_START)){ game_reset(); }
}

static void play_update(int fear){
  int run=(keys&K_B)?1:0;
  int maxv=run?1100:640;
  if(keys&K_RIGHT){ vx+=40; if(vx<0)vx+=40; face=0; }
  else if(keys&K_LEFT){ vx-=40; if(vx>0)vx-=40; face=1; }
  else { if(vx>0){vx-=30;if(vx<0)vx=0;} else if(vx<0){vx+=30;if(vx>0)vx=0;} }
  if(vx>maxv)vx=maxv; if(vx<-maxv)vx=-maxv;
  if((pressed&K_A)&&og){ vy=-1200; og=0; sfx_jump(); }
  if(!(keys&K_A)&&vy<-500) vy=-500;
  px+=vx; py+=vy; vy+=70; if(vy>1100)vy=1100;
  if(px<0){px=0;vx=0;} if(px>((WORLD_W-40)<<8)){px=(WORLD_W-40)<<8;vx=0;}
  int g=gy((px>>8)+16)-32, y=py>>8, was=og;
  if(vy>=0&&(y>=g||(was&&g-y<=5))){ py=g<<8; vy=0; og=1; } else og=0;
  aniF+=iabs(vx)>>5;
  if(inv>0)inv--;
  int pxw=px>>8, pyw=py>>8;
  if(pxw>1100&&chk<1100)chk=1100;

  /* rings */
  for(int i=0;i<NRING;i++) if(!ring_got[i]){
    int ry=gy(RING_X[i])-48;
    if(iabs(pxw+16-(RING_X[i]+8))<20&&iabs(pyw+16-(ry+8))<24){ ring_got[i]=1; if(rings<99)rings++; sfx_ring(); }
  }
  if(pxw>1200) gold_blood=1;
  /* flesh flickies */
  for(int i=0;i<NEN;i++) if(en_alive[i]){
    if(frame&1) en_x[i]+=en_d[i];
    if(en_x[i]<EN_X0[i]-40) en_d[i]=1; if(en_x[i]>EN_X0[i]+40) en_d[i]=-1;
    int ex=en_x[i], ey=gy(ex+16)-32;
    if(pxw+6<ex+28&&pxw+26>ex+4&&pyw+4<ey+32&&pyw+32>ey+6){
      if(vy>0&&pyw+32<ey+22){
        en_alive[i]=0; blood(ex+16,ey+16,26); sfx_splat(); vy=-900; shake=6; add_decal(ex+8,gy(ex+16));
      } else if(inv==0&&!dbg_god){
        if(rings>0){ rings=0; inv=100; vx=(pxw+16<ex+16)?-700:700; vy=-800; og=0; blood(pxw+16,pyw+16,16); sfx_hit(); shake=8; }
        else { blood(pxw+16,pyw+16,40); start_scare(48,1); }
      }
    }
  }
  /* eggman */
  if(eg_active&&eg_alive){
    if(eg_x<2500&&(frame&1)==0) eg_x+=3; else if(eg_x<2500) eg_x+=0;
    int egy=gy(eg_x+20)-40;
    if(pxw+6<eg_x+36&&pxw+26>eg_x+4&&pyw+4<egy+40&&pyw+32>egy){ state=ST_KILL; kill_t=0; sfx_scare(); }
  }
  if(!egg_seen&&pxw>2000){ start_cut(CUT_EGG); eg_x=2290; eg_active=1; eg_alive=1; }
  /* scripted scares */
  if(pxw>520&&!(trig&1)){ trig|=1; start_scare(30,0); }
  if(pxw>1350&&!(trig&2)){ trig|=2; start_scare(30,0); }
  if(pxw>1880&&!(trig&4)){ trig|=4; start_scare(36,0); }
  if(--scare_cd<=0){ scare_cd=900+rndn(1800); if(fear>0) start_scare(3,0); }
  if(shake>0)shake--;
  parts_update();
}

static void play_draw(int fear){
  int pxw=px>>8, pyw=py>>8;
  int cam=pxw-100; if(cam<0)cam=0; if(cam>WORLD_W-240)cam=WORLD_W-240;
  if(shake>0) cam+=rndn(7)-3;
  draw_sky_and_hills(cam); draw_chains(cam); draw_drips(); draw_ground(cam,0); draw_decals(cam);
  for(int i=0;i<NRING;i++) if(!ring_got[i]){ int sx=RING_X[i]-cam; if(sx>-20&&sx<240)
    draw_spr(SPR_RING,8,8,sx,gy(RING_X[i])-48,2,0,0); }
  for(int i=0;i<NEN;i++) if(en_alive[i]){ int sx=en_x[i]-cam; if(sx>-40&&sx<240)
    draw_spr(SPR_FLICKY,16,16,sx,gy(en_x[i]+16)-32+(((frame>>3)&1)?0:1),2,en_d[i]>0?0:1,0); }
  if(eg_active&&eg_alive){ int sx=eg_x-cam; if(sx>-44&&sx<240){
    int jx=(state==ST_KILL)?(rndn(5)-2)*2:0;
    draw_spr(SPR_EGGMAN,20,20,sx+jx,gy(eg_x+20)-40,2,1,0); } }
  int mode=og?((iabs(vx)>120)?1:0):2;
  if(!(inv&2)||inv==0) draw_sonic(pxw-cam,pyw,2,mode);
  draw_parts(cam);
  for(int i=0;i<rings&&i<16;i++) fillrect(6+i*6,6,4,4,27);
  if(rings==0&&((frame>>4)&1)) fillrect(6,6,4,4,26);
  (void)fear;
}

static void do_play(void){
  int pxw=px>>8;
  int fear=pxw>1700?3:(pxw>1000?2:(pxw>400?1:0));
  if(scare_t>0){
    /* jumpscare frame */
    fill_screen((scare_t&2)?2:15);
    int ox=(rndn(4)-2)*2, oy=rndn(7)-3;
    draw_spr(SPR_FACE,16,16,40+ox,oy,10,0,0);
    static_noise(80);
    if(scare_t>=scare_len-1) fill_screen(1);
    pal_force=(scare_t&2)?1:0;
    scare_t--;
    if(scare_t==0){ pal_force=0; if(scare_die) respawn(); }
    return;
  }
  play_update(fear);
  if(state!=ST_PLAY) { play_draw(fear); return; }
  play_draw(fear);
  post_fx(fear);
}

static void do_kill(void){
  kill_t++;
  int pxw=px>>8;
  parts_update();
  if(kill_t<45) blood(eg_x+20+rndn(20)-10,gy(eg_x+20)-20+rndn(20),5);
  if(kill_t==12){ eg_alive=0; sfx_splat(); }
  if(kill_t<40&&(kill_t&3)==0) sfx_splat();
  shake=4; pal_force=(kill_t<40&&((kill_t>>1)&1))?1:0;
  play_draw(3);
  static_noise(30+kill_t);
  if(rndn(2)) tear();
  if(kill_t>110){ pal_force=0; for(int i=0;i<48;i++){} start_cut(CUT_END); }
  (void)pxw;
}

void game_frame(void){
  frame++;
  keys=(~IO16(0x130))&0x3FF; pressed=keys&~oldkeys; oldkeys=keys;
  switch(state){
    case ST_TITLE: do_title(); break;
    case ST_CUT:   do_cut(); post_fx(1); break;
    case ST_PLAY:  do_play(); break;
    case ST_KILL:  do_kill(); break;
    case ST_END:   do_end(); break;
  }
  music();
  { int m=pal_force?pal_force:pal_mode;
    if(m!=pal_last||gold_blood!=gold_seen){ set_pal(m); pal_last=m; gold_seen=gold_blood; } }
  flip();
}

#ifndef HOST
int main(void){ game_init(); for(;;) game_frame(); return 0; }
#endif
