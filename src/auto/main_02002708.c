/* 40 functions from 0x02001D9C to 0x02002D9C (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 x, y;
} Vec2;

typedef struct {
    Vec2 xy;
    s32 z;
} Vec3n;

extern u16 data_02145ba0;
extern u16 data_0215cd20;
extern void func_0200f1bc(void);
void func_02002058(s32 arg0, s32 arg1);
void func_02002028(u32 arg0);
s32 func_02001ff4(void);

u32 func_02002708(s32 arg0) {
volatile u16 *reg=(volatile u16 *)0x4000004;
u32 old=*reg & 8;
if(arg0) *reg=*reg | 8;else *reg=*reg & 0xfff7;
return old;
}

extern u16 data_02145ba0;
extern void func_02002028(u32);
extern s32 func_02001ff4(void);
u16 func_02002740(void) {
    return data_02145ba0;
}

/* Save the main display mode, disable display output, and snapshot the VBlank counter. */
void func_02002750(void) {
    u32 displayControl = *(volatile u32 *)GX_REG_DISPCNT;
    data_02145ba0 = 0;
    data_0215cd20 = (u16)((displayControl & GX_DISPLAY_MODE_MASK) >> GX_DISPLAY_MODE_SHIFT);
    *(volatile u32 *)GX_REG_DISPCNT = displayControl & ~GX_DISPLAY_MODE_MASK;
    func_0200f1bc();
}
