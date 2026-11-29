/* 25 functions from 0x0200D63C to 0x0200E5E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad0[4]; void (*callback)(s32,s32,s32); u8 pad8[8]; u16 f10, f12; u8 *entries; u16 count; u8 pad1a[0x1a]; u16 f34, f36; volatile u16 f38, f3a; } State0200dcd4;

extern u8 data_0215f000[];
extern s32 data_0215f01c[];
typedef struct { u16 x,y,z,w; } Coord0200e138;
extern s32 func_0200a6e4(s32,u32,s32);
static inline s32 Send0200dcd4(u32 a, u32 b) {
 if(func_0200a6e4(6,(b&255)|0x02000100,0)<0) return 0;
 if(func_0200a6e4(6,a|0x01010000,0)<0) return 0;
 return 1;
}
extern u8 data_0215efa0[];
extern u32 data_0215effc;
extern void func_0200b988(void *, void *, u32, u32, u32);
extern void func_0200d63c();
extern void func_0200bc24(void);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_0200d868(s32, u32, s32);
extern s32 func_0200df4c(s16 *, u16, u16, u16, u16, u16, u16, u16, u16);
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData0200dddc;
extern void func_0200dddc();
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);
extern u8 data_0215f03c[];
extern void func_0200e320(u32);
extern void func_0200e418(u32, u32, u32);
extern s32 func_02008128(void);
extern void func_0200813c();
extern void func_0200e974(u32);
static inline s32 Shift0200df4c(s32 v) {
#pragma push
#pragma opt_strength_reduction off
    return (v << 9) >> 16;
#pragma pop
}

extern u32 data_0215ef98[];
extern u8 data_02145c0c[];
extern u8 data_02145c10[];
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_0200b594(void *);
extern void func_0200b5b8(void *, void *, s32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern void func_0200d4e0(void *, void *, s32);
extern void func_0200d3f4(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200d634(void *);
extern void func_0200b178(void *);
extern void func_0200d5a0(void);
extern void func_0200d558(void);
extern void func_0200d610(void);
extern void func_0200d624(void);
extern void func_0200d62c(void);

extern void func_02008414(void);

#pragma optimization_level 3

s32 func_0200a6e4(s32,u32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma opt_strength_reduction off

#pragma push
#pragma opt_strength_reduction off
s32 func_0200df4c(s16 *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2) {
    s32 xDotSize;
    s32 yDotSize;
    s32 x0;
    s32 y0;
    s32 rawdy; s32 dy; s32 irq;

    if (raw_x1 >= 0x1000 || raw_y1 >= 0x1000 || raw_x2 >= 0x1000 || raw_y2 >= 0x1000) {
        return 1;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return 1;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2) {
        return 1;
    }

    irq=func_02008128();

    *(volatile u16 *)0x04000280 = 0;
    *(volatile s32 *)0x04000290 = (raw_x1 - raw_x2) << 8;
    *(volatile u64 *)0x04000298 = (u32)(dx1 - dx2);

    rawdy=raw_y1-raw_y2;
dy = dy1 - dy2;

    while (*(volatile u16 *)0x04000280 & 0x8000) {}
    xDotSize = *(volatile s32 *)0x040002a0;

    *(volatile u16 *)0x04000280 = 0;
    *(volatile s32 *)0x04000290 = rawdy << 8;
    *(u64 *)0x04000298 = (u32)dy;

    if (xDotSize >= 0x8000 || xDotSize < -0x8000) {
        func_0200813c(irq);
        return 1;
    }
    calibrate[2] = (s16)xDotSize;

    x0 = ((((raw_x1 + raw_x2) << 8) - (s32)((volatile s16 *)calibrate)[2] * (dx1 + dx2)) << 9) >> 16;
    if (x0 >= 0x8000 || x0 < -0x8000) {
        func_0200813c(irq);
        return 1;
    }
    calibrate[0] = (s16)x0;

    while (*(volatile u16 *)0x04000280 & 0x8000) {}
    yDotSize = *(volatile s32 *)0x040002a0;
    func_0200813c(irq);

    if (yDotSize >= 0x8000 || yDotSize < -0x8000) {
        return 1;
    }
    calibrate[3] = (s16)yDotSize;

    y0 = (s16)(((raw_y1 + raw_y2) << 8) - (s32)calibrate[3] * (dy1 + dy2));
#pragma push
#pragma opt_strength_reduction off
    y0 = (y0 << 9) >> 16;
#pragma pop
    if (y0 >= 0x8000 || y0 < -0x8000) {
        return 1;
    }
    calibrate[1] = (s16)y0;

    return 0;
}
#pragma pop
