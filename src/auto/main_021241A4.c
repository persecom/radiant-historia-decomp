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
void func_021241a4(s32 *__restrict arg0, u8 *__restrict arg1) {
    arg0[0] = 0x1000;
    arg0[5] = 0x1000;
    arg0[1] = 0;
    arg0[12] = (-*(s32 *)(arg1 + 0x24) * *(u16 *)(arg1 + 0x2c)) << 4;
    arg0[13] = (*(s32 *)(arg1 + 0x28) * *(u16 *)(arg1 + 0x2e)) << 4;
    arg0[4] = 0;
}

void func_021241f0(s32 *out, u8 *p)
{
  s32 w = (*((u16 *) (p + 0x2c))) << 12;
  s32 h = (*((u16 *) (p + 0x2e))) << 12;
  s32 c;
  s32 s;
  s32 sx;
  s32 sy;
  s32 cx;
  s32 ss;
  s32 cy;
  s32 ys;
  func_02002058(h, w);
  c = *((s16 *) (p + 0x22));
  sx = *((s32 *) (p + 0x18));
  s = *((s16 *) (p + 0x20));
  sy = *((s32 *) (p + 0x1c));
  cx = (((s64) sx) * c) >> 12;
  ss = (((s64) sx) * s) >> 12;
  cy = (((s64) sy) * c) >> 12;
  ys = (((s64) sy) * s) >> 12;
  out[0] = cx;
  out[5] = cy;
  out[1] = (ys * func_02001ff4()) >> 12;
  func_02002058(w, h);
  {
    s32 w2 = *((u16 *) (p + 0x2c));
    s32 h2 = *((u16 *) (p + 0x2e));
    s32 x = (-w2) << 11;
    s32 y = (-h2) << 11;
    s64 a = ((s64) cx) * x;
    out[12] = ((s32) ((a - (((s64) ss) * y)) >> 8)) + (w2 << 15);
    out[13] = ((s32) (((((s64) ys) * x) + (((s64) cy) * y)) >> 8)) + (h2 << 15);
  }
  out[4] = ((-ss) * func_02001ff4()) >> 12;
}

#pragma push
#pragma opt_peephole off
void func_021242e4(s32 *arg0, u8 *arg1) {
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
        u16 w2 = *(u16 *)(arg1 + 0x2c);
        s16 c = *(s16 *)(arg1 + 0x22);
        s32 y = -h2 << 11;
        s16 s = *(s16 *)(arg1 + 0x20);
        s32 x = -w2 << 11;
        s64 a = (s64)c * x;
        s64 b = (s64)s * x + (s64)c * y;
        s32 t12 = (s32)((a - (s64)s * y) >> 8);
        s32 t13 = (s32)(b >> 8);
        arg0[12] = t12 + (w2 << 15);
        arg0[13] = t13 + (h2 << 15);
    }
    arg0[4] = (-*(s16 *)(arg1 + 0x20) * func_02001ff4()) >> 12;
}
#pragma pop
void func_021243ac(s32 *__restrict arg0, u8 *__restrict arg1) {
 s32 x=*(s32*)(arg1+0x18);
 s32 y=*(s32*)(arg1+0x1c);
 arg0[5]=y;
 arg0[0]=x;
 arg0[1]=0;
 arg0[12]=((0x1000-x)* *(u16*)(arg1+0x2c))<<3;
 arg0[13]=((0x1000-y)* *(u16*)(arg1+0x2e))<<3;
 arg0[4]=0;
}

void func_021243f4(s32 *arg0) {
    arg0[0] = 0x1000;
    arg0[1] = 0;
    arg0[4] = 0;
    arg0[5] = 0x1000;
    arg0[12] = 0;
    arg0[13] = 0;
}

void func_02124418(const u8 *arg0)
{
  s32 data[19];
  u32 flags = *((const u32 *) arg0);
  unsigned int new_var;
  u32 zero = 0;
  s32 scale;
  if (flags & 8)
  {
    data[0] = 0x101610;
  }
  else
  {
    data[0] = 0x101810;
  }
  data[1] = 3;
  data[18] = 2;
  data[16] = zero;
  data[13] = zero;
  data[12] = (new_var = zero);
  data[11] = new_var;
  data[10] = zero;
  data[9] = zero;
  data[8] = zero;
  data[5] = zero;
  data[4] = new_var;
  data[17] = 0x1000;
  ((void (*)(s32 *, u8 *)) data_02156110[(*((const u32 *) arg0)) & 7])(&data[2], (u8 *) arg0);
  scale = *((const s32 *) (arg0 + 0x30));
  if (scale != 0x1000)
  {
    data[2] = (s32) ((((s64) scale) * data[2]) >> 12);
    data[3] = (s32) ((((s64) scale) * data[3]) >> 12);
    data[14] = (s32) ((((s64) scale) * data[14]) >> 12);
  }
  scale = *((const s32 *) (arg0 + 0x34));
  if (scale != 0x1000)
  {
    data[6] = (s32) ((((s64) scale) * data[6]) >> 12);
    data[7] = (s32) ((((s64) scale) * data[7]) >> 12);
    data[15] = (s32) ((((s64) scale) * data[15]) >> 12);
  }
  func_021205ec(data[0], (s32 *) (((u8 *) data) + 4), 0x12);
}
#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void func_02124550(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 w = *(u16 *)(arg1 + 0x2c) << 12;
    s32 h = *(u16 *)(arg1 + 0x2e) << 12;
    s32 c, s, sx, sy, ss, cy, ys;

    func_02002058(h, w);
    c = *(s16 *)(arg1 + 0x22);
    sx = *(s32 *)(arg1 + 0x18);
    sy = *(s32 *)(arg1 + 0x1c);
    arg0[0] = ((s64)sx * c) >> 12;
    cy = ((s64)sy * c) >> 12;
    s = *(s16 *)(arg1 + 0x20);
    arg0[5] = cy;
    ss = ((s64)sx * s) >> 12;
    {
        s32 fn = func_02001ff4();
        ys = ((s64)sy * s) >> 12;
        arg0[1] = (ys * fn) >> 12;
    }
    func_02002058(w, h);
    {
        s64 a = ((s64)*(s32 *)(arg1 + 0x24) * s - (s64)*(s32 *)(arg1 + 0x28) * *(s16 *)(arg1 + 0x22)) >> 12;
        s64 b = ((s64)*(s32 *)(arg1 + 0x24) * *(s16 *)(arg1 + 0x22) + (s64)*(s32 *)(arg1 + 0x28) * s) >> 12;
        arg0[13] = (-*(u16 *)(arg1 + 0x2e) * ((cy - 0x1000) + (s32)((a * (s64)sy) >> 12))) << 4;
        arg0[12] = (*(u16 *)(arg1 + 0x2c) * (ss - (s32)((b * *(s32 *)(arg1 + 0x18)) >> 12))) << 4;
    }
    arg0[4] = (-ss * func_02001ff4()) >> 12;
}
#pragma pop
void func_021246b0(s32 *arg0, u8 *arg1) {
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
        s32 a = *(s16 *)(arg1 + 0x20) - (s32)(((s64)*(s32 *)(arg1 + 0x24) * *(s16 *)(arg1 + 0x22) + (s64)*(s32 *)(arg1 + 0x28) * *(s16 *)(arg1 + 0x20)) >> 12);
        s32 b = *(s16 *)(arg1 + 0x22) + (s32)(((s64)*(s32 *)(arg1 + 0x24) * *(s16 *)(arg1 + 0x20) - (s64)*(s32 *)(arg1 + 0x28) * *(s16 *)(arg1 + 0x22)) >> 12) - 0x1000;
        u16 h2 = *(u16 *)(arg1 + 0x2e);
        u16 w2 = *(u16 *)(arg1 + 0x2c);
        arg0[12] = (w2 * a) << 4;
        arg0[13] = (-h2 * b) << 4;
    }
    arg0[4] = (-*(s16 *)(arg1 + 0x20) * func_02001ff4()) >> 12;
}

#pragma push
#pragma scheduling off
