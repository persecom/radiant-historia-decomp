/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"

typedef struct { u32 f[6]; } Row24;
extern Row24 data_0215617c[];
extern u32 data_02156160[];
extern u16 data_02173170;
extern u32 data_02156150;
extern u32 data_02156154;
extern void func_021205ec(u32, void *, s32);
extern void (*data_02156130[8])(s32 *, u8 *);
extern void (*data_02156110[8])(s32 *, u8 *);

extern void func_02003c78(void);
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_02124c78(void);
extern u32 func_02124cf8();
extern Row24 data_02156194, data_021561ac;
extern Row24 *data_02156168[];

extern int func_02124e60(void);

#pragma push
#pragma opt_strength_reduction off

#pragma pop

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma scheduling off

void func_02124788(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 ty = *(s32 *)(arg1 + 0x28);
    s32 sx = *(s32 *)(arg1 + 0x18);
    s32 sy = *(s32 *)(arg1 + 0x1c);
    s32 tx = *(s32 *)(arg1 + 0x24);
    s64 p1 = (s64)(-ty) * sy;
    s64 p2 = (s64)tx * sx;
    s32 h = (u16)*(u16 *)(arg1 + 0x2e);
    s32 w = (u16)*(u16 *)(arg1 + 0x2c);
    arg0[0] = sx;
    arg0[5] = sy;
    arg0[1] = 0;
    arg0[12] = (w * -(s32)(p2 >> 12)) << 4;
    arg0[13] = (-h * (sy + (s32)(p1 >> 12) - 0x1000)) << 4;
    arg0[4] = 0;
}
#pragma push
#pragma optimization_level 1
void func_02124800(s32 *arg0, u8 *arg1) {
    register u32 h;
    register u32 ty;
    register u32 tx;
    register u32 w;
    register u32 s;
    register u32 t;
    register u32 nh;

    h = *(u16 *)(arg1 + 0x2e);
    ty = (u32)*(s32 *)(arg1 + 0x28);
    tx = (u32)*(s32 *)(arg1 + 0x24);
    w = *(u16 *)(arg1 + 0x2c);

    tx = 0u - tx;
    ty = 0u - ty;
    s = (u32)w * tx;
    nh = 0u - (u32)h;
    t = nh * ty;

    {
        register s32 one = 0x1000;
        register s32 zero = 0;

        arg0[5] = one;
        arg0[0] = one;
        arg0[1] = zero;

        s <<= 4;
        t <<= 4;

        arg0[12] = (s32)s;
        arg0[13] = (s32)t;
        arg0[4] = zero;
    }
}
#pragma optimization_level 4
#pragma opt_propagation off
void func_02124850(s32 *out, u8 *p) {
    s32 w = *(u16 *)(p + 0x2c) << 12;
    s32 h = *(u16 *)(p + 0x2e) << 12;
    s32 sy, ss, c, s, sx, cx, cy;
    func_02002058(h, w);
    c = *(s16 *)(p + 0x22);
    sx = *(s32 *)(p + 0x18);
    s = *(s16 *)(p + 0x20);
    sy = *(s32 *)(p + 0x1c);
    cx = ((s64)sx * c) >> 12;
    ss = ((s64)sx * s) >> 12;
    cy = ((s64)sy * c) >> 12;
    out[5] = cy;
    out[0] = cx;
    out[1] = (((s32)(((s64)sy * s) >> 12)) * func_02001ff4()) >> 12;
    func_02002058(w, h);
    {
        s32 w2 = *(u16 *)(p + 0x2c);
        s32 h2 = *(u16 *)(p + 0x2e);
        out[12] = (w2 * ss) << 4;
        out[13] = (-h2 * (cy - 0x1000)) << 4;
    }
    out[4] = (-ss * func_02001ff4()) >> 12;
}
void func_0212491c(s32 *arg0, u8 *arg1) {
    s32 w = *(u16 *)(arg1 + 0x2c) << 12;
    s32 h = *(u16 *)(arg1 + 0x2e) << 12;
    s32 val;

    func_02002058(h, w);
    val = *(s16 *)(arg1 + 0x22);
    arg0[0] = val;
    arg0[5] = val;
    arg0[1] = (*(s16 *)(arg1 + 0x20) * func_02001ff4()) >> 12;
    func_02002058(w, h);
    {
        u16 h2 = *(u16 *)(arg1 + 0x2e);
        s16 s2 = *(s16 *)(arg1 + 0x22);
        u16 w2 = *(u16 *)(arg1 + 0x2c);
        s16 s1 = *(s16 *)(arg1 + 0x20);
        arg0[12] = (w2 * s1) << 4;
        arg0[13] = (-h2 * (s2 - 0x1000)) << 4;
    }
    arg0[4] = (-*(s16 *)(arg1 + 0x20) * func_02001ff4()) >> 12;
}

#pragma opt_propagation off
void func_021249bc(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 x = *(s32 *)(arg1 + 0x18);
    s32 y = *(s32 *)(arg1 + 0x1c);
    arg0[5] = y;
    arg0[0] = x;
    arg0[1] = 0;
    arg0[12] = 0;
    arg0[13] = (-(*(u16 *)(arg1 + 0x2e)) * (y - 0x1000)) << 4;
    arg0[4] = 0;
}
#pragma opt_propagation on
void func_021249f8(s32 *arg0) {
    arg0[0] = 0x1000;
    arg0[1] = 0;
    arg0[4] = 0;
    arg0[5] = 0x1000;
    arg0[12] = 0;
    arg0[13] = 0;
}

#pragma opt_propagation off
