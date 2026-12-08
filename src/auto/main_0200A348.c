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
s32 func_0200a348(const u8 *bank,u8 *out,u32 *pos) {
while(pos[0]<*(u32 *)(bank+0x38)) {
u32 entry=*(u32 *)(bank+0x3c+pos[0]*4);
s32 type=entry&255;
u32 offset=entry>>8;
out[0]=entry;
switch(type) {
case 1: case 2: case 3: case 4: case 5: {
const u8 *base=bank+offset;
const volatile u16 *src=(const volatile u16 *)(base+0); u16 *dst=(u16 *)(out+2);
u16 v0=src[0];
u16 v1=src[1];
u16 v2=src[2];
u16 v3=src[3];
u16 v4=src[4];
dst[0]=v0;
dst[1]=v1;
dst[4]=v4;
dst[2]=v2;
dst[3]=v3;
pos[0]++; return 1;
}
case 16: {
const u8 *base=bank+offset;
while(pos[1]<(u32)(base[1]-base[0]+1)) {
base+=pos[1]*12;
const volatile u16 *src=(const volatile u16 *)(base+2); u16 *dst=(u16 *)(out+0);
u16 v0=src[0];
u16 v1=src[1];
u16 v2=src[2];
u16 v3=src[3];
u16 v4=src[4];
u16 v5=src[5];
dst[0]=v0;
dst[1]=v1;
dst[5]=v5;
dst[2]=v2;
dst[3]=v3;
dst[4]=v4;
pos[1]++;return 1;
} break;
}
case 17: {
const u8 *base=bank+offset;
while(pos[1]<8) {
if(base[pos[1]]==0) break;
base+=pos[1]*12;
const volatile u16 *src=(const volatile u16 *)(base+8); u16 *dst=(u16 *)(out+0);
u16 v0=src[0];
u16 v1=src[1];
u16 v2=src[2];
u16 v3=src[3];
u16 v4=src[4];
u16 v5=src[5];
dst[0]=v0;
dst[1]=v1;
dst[5]=v5;
dst[2]=v2;
dst[3]=v3;
dst[4]=v4;
pos[1]++;return 1;
} break;
}
}
pos[0]++;pos[1]=0;
}
return 0;
}
#pragma pop
