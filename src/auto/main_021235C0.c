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
#pragma scheduling off

#pragma push
#pragma opt_common_subs off
#pragma opt_dead_assignments on
void func_021235c0(s32 *arg0, u8 *arg1) {
s32 w=*(u16*)(arg1+0x2c)<<12;
s32 h=*(u16*)(arg1+0x2e)<<12;
s32 val;
func_02002058(h,w);
val=*(s16*)(arg1+0x22); arg0[0]=val; arg0[5]=val;
arg0[1]=(-*(s16*)(arg1+0x20)*func_02001ff4())>>12;
func_02002058(w,h);
{
s32 s1=*(s16*)(arg1+0x20), s2=*(s16*)(arg1+0x22);
s32 w2=*(u16*)(arg1+0x2c), f24=*(s32*)(arg1+0x24);
s32 sum=s1+s2, diff=s1-s2;
s32 neg=(s32)(0U-(u32)sum);
w=((w2*(neg+0x1000))<<3)-((f24*w2)<<4);
{
s32 h2=*(u16*)(arg1+0x2e), f28=*(s32*)(arg1+0x28);
s2=h2*(diff+0x1000U);
h=(s2<<3)+((f28*h2)<<4); arg0[12]=w; arg0[13]=h;
}
}
arg0[4]=(*(s16*)(arg1+0x20)*func_02001ff4())>>12;
}
#pragma pop
/* temporary placement for objdiff mapping test */
void func_02124130(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 a = *(s32 *)(arg1 + 0x18);
    s32 b = *(s32 *)(arg1 + 0x1c);
    s32 y = *(s32 *)(arg1 + 0x28);
    s32 x = *(s32 *)(arg1 + 0x24);
    s32 h = *(u16 *)(arg1 + 0x2e);
    s32 w = *(u16 *)(arg1 + 0x2c);
    arg0[0] = a;
    arg0[5] = b;
    arg0[1] = 0;
    w = (s32)(((s64)a * (((-w) << 11) - (x * w))) >> 8) + (w << 15);
    h = (s32)(((s64)b * ((y * h) + ((-h) << 11))) >> 8) + (h << 15);
    arg0[12] = w;
    arg0[13] = h;
    arg0[4] = 0;
}
