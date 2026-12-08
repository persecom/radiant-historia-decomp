/* 37 functions from 0x02009B24 to 0x0200A980 (main), found by ds-decomp. */
#include "common.h"

typedef struct { u16 wave[2]; u8 envelope[6]; } InstParam_a348;
typedef struct { u8 type; InstParam_a348 param; } InstData_a348;
typedef struct { u8 pad[0x38]; u32 instCount; u32 instOffset[1]; } BankData_a348;
typedef struct { u32 prgNo; s32 index; } InstPos_a348;
typedef struct { u8 min; u8 max; InstData_a348 instOffset[1]; } DrumSet_a348;
typedef struct { u8 key[8]; InstData_a348 instOffset[1]; } KeySplit_a348;

extern u32 data_0215d1b8[9];
extern u8 data_0215ec80[0x60];
extern void *data_0215ece8[32];

extern void func_02006510(void *);
extern void func_02006560(void *, u32);
extern s32 func_0200a85c(s32);

typedef struct Unk_0200a328 {
    u32 field_0;
    u32 field_4;
} Unk_0200a328;

typedef struct ChanBits {
    u32 ch : 5;
    u32 pad : 27;
} ChanBits;
typedef union ChanCmd {
    u32 raw;
    ChanBits bits;
} ChanCmd;
extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern s32 func_02009964(s32);
extern void func_02009ec4(void);
s32 func_02009d58(u32);
extern void func_0200a674(s32, void *);
extern void func_020081a4(s32);
extern u32 *data_0215ece0;
extern void func_02006d8c(void *, s32);

extern void func_0200a578(void);
extern u8 data_0215d480[0x1000];
extern u32 data_0215d1dc[9];
extern void func_02006dc4(void *, int);
extern s32 func_0200a6e4(s32, u32, s32);

extern u32 func_02009da8(void);
extern u32 func_02009de4(void);
extern void func_02009ffc(u32);

extern u8 data_0215ec80[0x60];
extern void func_0200a674(s32, void *);
extern s32 func_02009f34(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_020081a4(s32);
extern s32 func_0200a6e4();

extern u32 *data_0215ece0;
extern void func_02006d8c(void *, s32);
extern void func_02006dc4(void *, s32);

extern const u8 data_0213e61c[724];
extern void func_0200986c(void);
extern void func_02009880(void);
extern void func_02006da8(void *, s32);

extern s32 func_0200698c(void);

#pragma push
#pragma opt_dead_code off
s32 func_0200a348(u8 *bank, u8 *inst, u32 *pos) {
 while(pos[0] < *(u32 *)(bank+0x38)) {
  u32 value=*(u32 *)(bank+0x3c+pos[0]*4);
  s32 type=value&255;
  u32 offset=value>>8;
  inst[0]=value;
  switch(type) {
  case 1: case 2: case 3: case 4: case 5: {
   volatile u16 *src=(volatile u16 *)(bank+offset);
   u16 a=src[0],b=src[1],c=src[2],d=src[3],e=src[4];
   u16 *dst=(u16 *)(inst+2);
   dst[0]=a;dst[1]=b;dst[4]=e;dst[2]=c;dst[3]=d;
   pos[0]++; return 1;
  }
  case 16: {
   u8 *drum=bank+offset;
   while(pos[1]<(u32)(drum[1]-drum[0]+1)) {
    volatile u16 *src=(volatile u16 *)(drum+pos[1]*12+2);
    u16 a=src[0],b=src[1],c=src[2],d=src[3],e=src[4],f=src[5];
    u16 *dst=(u16 *)inst;
    dst[0]=a;dst[1]=b;dst[5]=f;dst[2]=c;dst[3]=d;dst[4]=e;
    pos[1]++; return 1;
   } break;
  }
  case 17: {
   u8 *key=bank+offset;
   while(pos[1]<8) {
    if(!key[pos[1]]) break;
    {
    volatile u16 *src=(volatile u16 *)(key+pos[1]*12+8);
    u16 a=src[0],b=src[1],c=src[2],d=src[3],e=src[4],f=src[5];
    u16 *dst=(u16 *)inst;
    dst[0]=a;dst[1]=b;dst[5]=f;dst[2]=c;dst[3]=d;dst[4]=e;
    pos[1]++; return 1;
    }
   } break;
  }
  }
  pos[0]++;pos[1]=0;
 }
 return 0;
}
#pragma pop
