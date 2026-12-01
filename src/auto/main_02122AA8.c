/* 16 functions from 0x021221E4 to 0x021231B0 (main), found by ds-decomp. */
#include "common.h"
static inline void cross_021221e4(const s32 *a, const s32 *b, s32 *out) {
 s32 x=(a[1]*b[2]-a[2]*b[1])>>12;
 s32 y=(a[2]*b[0]-a[0]*b[2])>>12;
 s32 z=(a[0]*b[1]-a[1]*b[0])>>12;
 out[0]=x; out[1]=y; out[2]=z;
}
extern const u8 data_02144f4c[], data_02144f4d[], data_02144f4e[], data_02144f4f[];
typedef struct { s16 x, y; } Pair_02122b9c;

extern void *data_02155ee8;
extern void *data_02155ed8;
extern u16 *func_02120c74(u8 *);
extern void *func_02121090(void *, u16, u16);
extern u8 func_02121040(void *, u8);
extern void func_02122fa0(void *, u8, u8 *);
extern u8 func_02121068();
void func_02008df0(u8, void *, u32);
s32 func_02120e30(void *, void *);
#pragma opt_propagation off
s32 func_0212251c(s32 *, const s16 *, const s16 *, u32);
void func_02002274(s32 *, s32 *);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_propagation on

#pragma opt_propagation on

extern u16 func_02122684(u8 *, u32, u32);

#pragma optimization_level 3

#pragma push
#pragma optimization_level 3
s32 func_02122aa8(u8 *base, u32 flags, s32 offset, u32 frame) {
    u32 end, a;
    s32 x, y;
    if (flags & 0x20000000) return offset;
    base += offset;
    if (flags & 0xc0000000) {
        end = (u16)flags;
        if (flags & 0x40000000) {
            if (frame & 1) {
                if (frame > end) { frame = (end >> 1) + 1; goto sample; }
                frame >>= 1; goto average;
            }
            frame >>= 1;
        } else {
            u32 rem = frame & 3;
            if (rem) {
                if (frame > end) { frame = (end >> 2) + rem; goto sample; }
                if (frame & 1) {
                    if (frame & 2) { frame >>= 2; a = frame + 1; } else { a = frame >> 2; frame = a + 1; }
                    if (flags & 0x10000000) { x = ((s16 *)base)[a]; y = ((s16 *)base)[frame]; }
                    else { x = ((s32 *)base)[a]; y = ((s32 *)base)[frame]; }
                    x *= 3;
                    x += y;
                    return x >> 2;
                }
                frame >>= 2; goto average;
            }
            frame >>= 2;
        }
    }
sample:
    if (flags & 0x10000000) return ((s16 *)base)[frame];
    return ((s32 *)base)[frame];
average:
    if (flags & 0x10000000) {
        u8 *b = base;
        base = (u8 *)((s16 *)b)[frame];
        flags = (((s16 *)b) + frame)[1];
    } else {
        s32 *p = (s32 *)base + frame;
        base = (u8 *)p[0];
        flags = p[1];
    }
    return ((s32)base + (s32)flags) >> 1;
}
#pragma pop
