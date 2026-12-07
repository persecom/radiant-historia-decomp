/* 25 functions from 0x0210A7E4 to 0x0210B7A4 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 flags; u8 pad4[0x30]; u32 field34, field38; } Header_0210b4cc;
static inline void Set34_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field34=value;
if(!p->field38)p->flags &= ~1;
}
static inline void Set38_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field38=value;
if(!p->field38)p->flags &= ~1;
}
extern u8 data_02155c00[];
extern void (*data_02156154)(u32);
extern void func_02005e80(void *,void *,...);
extern void *func_0210ab44(void *,s32,s32);
extern u32 func_0210f20c(void *,u32,u32,u32);
extern void func_0210e3dc(void);
extern s32 func_0211860c(void *,s32);
extern u32 func_02118600(void *,s32);

extern u8 data_02155c08[8];
extern u8 data_02155c10[8];
extern void *data_0215615c;
extern void func_0210c5dc(void *);
extern void *func_02109b14(s32, s32);
extern s32 func_02109f84(void *);
extern s32 func_02117774(void *, void *);
extern s32 func_021178d4(void *, void *);
extern void *func_02117904(void *, u32);
extern void *func_0210eb98(void *, s32);
extern s32 func_0210f3ec(void *, s32);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, s32, s32);
extern void func_0210f3ac(void *, void *, s32);
extern u32 data_02155c3c;
extern void *func_0210c518(u32, u32);
void func_0210b0ac(u8 *);
extern void func_0210b848(void *);
extern void func_02006dc4(u32, u32);
extern u32 *func_0210a4b4(void);
extern u32 *func_0210a4c0(void);
extern void func_0211883c(void *, u32, s32, u32);
extern void func_02118624(void *, u32, s32, u32);
extern s32 func_02117878(void *, u32 *);
extern void func_02118d0c(void *, u32, s32, s32, u32);
extern void func_02118c14(void *, s32, s32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_0210afcc(void *);
extern void func_021167ac(void *, s32);
extern void func_0210dae0(void *);
extern u32 data_02155c18[];
extern u8 data_02162618[];
extern u8 data_02162624[];
extern u8 data_02162648[];
extern void func_02120bb0(void *);
static inline void call_bb0_0210b27c(u8 *field, void *data) { func_02120bb0(data); }
extern u8 *func_02120fe4(s32, s32);
extern u8 *func_02120b8c(void *, u8 *, u32);

typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 bit4 : 1;
    u16 bit5 : 1;
    u16 bit6 : 1;
    u16 bit7 : 1;
    u16 bit8 : 1;
    u16 pad9 : 7;
} Flags_0210afcc;

typedef struct {
    u8 pad[0x80];
    u16 arr[0x10];
    u16 pad_a0;
    u16 unkA2;
    Flags_0210afcc flags;
} Unk_0210afcc;
typedef struct { u8 pad[0x100]; Unk_0210afcc sub; } Unk_0210b300;

extern void func_0210b300();
extern u8 data_02170248[];
extern void func_02120754(void *,s32,s32,u32);
extern void func_021205ec(u32,const void *,u32);
extern void func_0211e078(void *);

extern s32 func_021177c0(void *, void *);

extern u32 func_0210f170(void *, u32, s32, s32);
extern void func_0210e3dc(void);
extern s32 func_021185c0(void *, s32);
extern u32 func_021185b8(void *, s32);

extern void func_0210af80(void);
#pragma push
#pragma peephole off

#pragma push
#pragma optimization_level 3
#pragma peephole off
#pragma opt_reorder off
#pragma opt_lifetimes off
void func_0210afcc(void *arg) {
    s32 z = 0;
    s32 two = 2;
    void (*fp)(void) = func_0210af80;
    u8 *arg0 = arg;
    Unk_0210afcc *s = (Unk_0210afcc *)(arg0 + 0x100);
    s32 i;
    u8 c1f = 0x1f;

    s->flags.bit3 = 0;
    s->flags.bit1 = 0;
    s->flags.bit2 = s->flags.bit1;
    *(u32 *)(arg0 + 0x104) = 0x1000;
    *(u8 *)(arg0 + 0x128) = (u8)z;
    s->flags.bit0 = 1;
    *(u32 *)(arg0 + 0x12c) = (u32)z;
    *(u32 *)(arg0 + 0x130) = (u32)two;
    *(u8 *)(arg0 + 0x134) = (u8)z;
    *(u8 *)(arg0 + 0x135) = c1f;
    *(u32 *)(arg0 + 0x138) = (u32)z;
    *(volatile u16 *)((u8 *)s + 0xa4) &= ~0x100;
    *(void **)(arg0 + 0x1a8) = fp;
    s->unkA2 = (u16)(c1f + 0x3c8);
    for (i = z; i < 0x10; i++) {
        *(u16 *)(arg0 + 0x180 + i * 2) = (u16)(c1f + 0x3c8);
    }
}
#pragma pop
