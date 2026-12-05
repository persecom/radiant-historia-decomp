/* 48 functions from 0x02007C2C to 0x02008BF4 (main), found by ds-decomp. */
#include "common.h"
extern volatile u32 data_0215d17c[8];
extern u32 func_02005870(u32);
extern void func_02008bf4(void);
extern u8 data_027e0000[];
extern u16 data_0215d138;
extern u64 func_02007904(void);
extern void func_020079a4(u8 *);
extern void func_02007a88(void *, u64);

extern u8 data_04000247;
extern s32 data_0215d144[];
typedef struct { s32 f0; s32 f1; s32 f2; s32 f3; s32 f4; } D;
extern u32 data_0215d15c;
extern u16 data_0215d160[10];
extern u32 func_02008354(u32);
extern void *data_0215d174[2];
extern void func_02008444(void);
extern void func_02006510(void *);
extern u16 data_0215d158;
extern void func_02009008(u32, u32, u32);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_02005a84(void);
extern u32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern void func_02005988(u32);
extern void func_02005a14(s32);
extern void func_02008a00(void);
extern void func_02005ab4(s32);
extern u32 func_02007664(void);
extern void func_01ff81b8(void);
extern void func_02008e08(void *, void *, u32);
extern u32 func_02008128(void);
extern void func_02008454(void);
extern void func_020081a4(u32);
extern u32 func_020081f0(void);
extern void func_020059e4(u32);
extern void func_02007ee4();
extern void func_02008414(void);
extern u32 func_020080d8(u32 arg0);
extern void func_0200813c(u32 arg0);
extern void func_020057e8(u32 irq, void (*handler)(void));
extern void func_020026e0(s32 count);
extern void func_020059b4(u32 irq);
extern void func_02007f24(void);
extern void func_02007dd4(u8 *);

extern void func_02008ab4(int, u32, u32, u32);
extern void func_01ff845c(u32, const void *, void *, u32, u32);

extern s32 func_0200808c(u8 *, s32, s32);
extern void func_02007e0c(u8 *);

#pragma opt_propagation off

#pragma optimization_level 3
extern void func_0200813c(u32);
#pragma push
#pragma opt_scheduling off

#pragma push
#pragma opt_scheduling off
/* Count scanline wraparounds while interrupts are disabled to obtain the alarm frame. */
u32 func_020080d8(u32 scanline) {
    u32 savedInterrupts = func_02008128();
    if ((s32)scanline < data_0215d144[VALARM_LAST_SCANLINE_WORD]) {
        data_0215d144[VALARM_FRAME_WORD]++;
    }
    data_0215d144[VALARM_LAST_SCANLINE_WORD] = scanline;
    func_0200813c(savedInterrupts);
    return data_0215d144[VALARM_FRAME_WORD];
}
#pragma pop
