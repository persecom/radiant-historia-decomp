/* 20 functions from 0x021231B0 to 0x021241A4 (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02171264[], data_02171268[], data_0217126c[];
extern void func_02008e38(const void *, void *, u32);
static inline void ScalePair_02123da4(s32 scale, u32 *a, u32 *b) {
 s32 x=((s64)scale*(s32)*a)>>12;
 s32 y=((s64)scale*(s32)*b)>>12;
 *a=x;*b=y;
}
extern u8 *data_02170460;
extern s32 data_02171270[],data_02171274[],data_02171278[];

typedef struct { s32 x, y, z; } Vec_02123a6c;
static inline void mul_02123a6c(Vec_02123a6c *a, Vec_02123a6c *b, Vec_02123a6c *v) {
s32 x=((s64)a->x*b->x)>>12;
s32 y=((s64)a->y*b->y)>>12;
s32 z=((s64)a->z*b->z)>>12;
v->x=x;v->y=y;v->z=z;
}

extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_021205ec(s32, void *, s32);
static inline void G3dGeTranslate_02123a6c(s32 x, s32 y, s32 z) {
    s32 v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    func_021205ec(0x1c, v, 3);
}
extern void (*data_021560f0[8])(s32 *, u8 *);

#pragma push
#pragma optimization_level 3

#pragma pop

#pragma push
#pragma opt_lifetimes on
typedef struct { u8 pad[0x18]; s32 s, t; u8 pad2[4]; s32 a, b; u16 w, h; } S_02123684;
#pragma push
#pragma opt_lifetimes on
#pragma optimization_level 3
void func_02123684(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 scaleS = *(s32 *)(arg1 + 0x18);
    s32 scaleT = *(s32 *)(arg1 + 0x1c);
    s64 pT;
    s64 pS;
    u16 w, h;
    pS = (s64)scaleS * *(s32 *)(arg1 + 0x24);
    pT = (s64)scaleT * *(s32 *)(arg1 + 0x28);
    w = *(u16 *)(arg1 + 0x2c);
    h = *(u16 *)(arg1 + 0x2e);
    arg0[0] = scaleS;
    arg0[5] = scaleT;
    arg0[1] = 0;
    arg0[12] = w * -((s32)(pS >> 8));
    arg0[13] = ((h * (-(scaleT << 1) + 0x2000U)) << 3) + h * (s32)(pT >> 8);
    arg0[4] = 0;
}
#pragma pop
