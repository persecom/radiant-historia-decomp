/* 28 functions from 0x0211A178 to 0x0211B0E8 (main), found by ds-decomp. */
#include "common.h"
typedef union {
 u32 word[2];
 struct { u32 unused0:13; u32 format:1; u32 unused1:14; u32 flipX:1; u32 flipY:1; u32 size:2;
 u32 tile:10; u32 unused2:2; u32 palette:4; u32 unused3:16; } bits;
} SpriteOam_1a8ac;
typedef struct { s32 width,height,format,palette,transparent,mapping; } SpriteTex_1a8ac;
static inline void set_tex_1a8ac(s32 format, u32 address, s32 width, s32 height, s32 transparent) {
 *(volatile u32 *)0x40004a8 = (format<<26)|(address>>3)|0x40000000|(width<<20)|(height<<23)|(transparent<<29);
}
extern u16 data_02144d84[][4];
extern u16 data_02144d6c[][4];
extern s32 data_02144db8[8];
extern s32 data_02144dd8[][4];
extern s32 data_02144e08[][4];
extern s32 data_02144db0[2];
extern u32 data_02145ba4;
void func_02006dc4(void *, u32);
void func_02008690(u32, void *, void *, u32, s32);
void func_02008e08(void *, void *, u32);
typedef struct { s32 v[6]; } Mtx23;

extern s32 data_0216f234[4];
extern u16 data_02155eb0[];
extern u16 data_0216f2c4[][4];
static inline s32 Active0211a3ac(void) {
 if(data_0216f234[1]==0 && data_02155eb0[0]!=0xfffe) return 1;
 return 0;
}
extern s32 data_0216f3d4[];
extern s32 data_0216f3d8[];
extern s32 data_0216f244[];
extern s32 data_0216f3c4[][6];
extern s32 data_0216f6c4[][6];
void func_0211a4e0(void *, void *, void *);
extern u32 data_02144d9c[5];
extern u32 data_021701d8[4];
extern u32 data_021701cc[3];
extern u16 data_02144e48[8];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
} U32x3;

extern u32 data_02155ed0[4];


extern void func_0211c5fc(void);
#pragma push
#pragma optimization_level 2
/* Translate the current 2D transform and depth, composing both matrices outside direct mode. */
void func_0211a178(s32 x, s32 y, s32 z) {
    volatile s32 translation[6];
    void *translationMatrix;
    if (data_0216f234[1]) {
        s32 stackIndex = data_0216f234[3];
        data_0216f3c4[stackIndex][4] += x;
        data_0216f3c4[stackIndex][5] += y;
        data_0216f244[stackIndex] += z;
        return;
    }
    translation[0] = 0x1000;
    translation[1] = 0;
    translation[2] = 0;
    translation[3] = 0x1000;
    translation[5] = y;
    translation[4] = x;
    translationMatrix = (void *)translation;
    func_0211a4e0(translationMatrix, data_0216f3c4[data_0216f234[3]], data_0216f3c4[data_0216f234[3]]);
    func_0211a4e0(translationMatrix, data_0216f6c4[data_0216f234[3]], data_0216f6c4[data_0216f234[3]]);
    data_0216f244[data_0216f234[3]] += z;
}
#pragma pop
s32 func_02001fc0(s32);
#pragma optimization_level 4
