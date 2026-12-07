/* 32 functions from 0x02106928 to 0x021078D0 (main), found by ds-decomp. */
#include "common.h"

typedef struct UnkNode_02106aa0 {
    s16 unk00;
    u8 unk02;
    u8 unk03;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0a;
    s16 unk0c;
    s16 unk0e;
    s16 unk10;
    s16 unk12;
    s32 unk14;
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s16 unk24;
    u8 unk26;
    u8 unk27[9];
    struct UnkNode_02106aa0 *next;
} UnkNode_02106aa0;

typedef struct UnkStruct_02106928 {
    void (*unk00)(void);
    s32 unk04;
    u8 unk08[0xC];
    void (*unk14)(void);
    s32 unk18;
    u8 unk1c[0xC];
    u8 unk28[0xC];
    UnkNode_02106aa0 *unk34;
    u8 unk38[0x8];
} UnkStruct_02106928;

extern u32 data_02155968;
extern u32 data_02155c3c;
extern UnkStruct_02106928 *data_02161064;
extern u8 *data_02161068;
extern u8 data_02161088[28];
extern u32 *data_02161070[];

extern void func_0200fa3c(u16);
extern void *func_0210c594(s32, u32);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
extern void func_02106aa0(void);
extern void func_02106b18(void);
extern void func_02118234(void *);
extern void func_02118570(void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_021071fc(void);
extern void func_021098ac(void *);
extern void func_02005e80(char *, char *, ...);
extern void func_0210701c(u16);
extern void func_0201064c(void *);
extern void func_0210721c(void);
extern u32 data_0216106c;
extern void func_02117f54(u32, u32, u32, u32);
extern void func_02118008(u32, u32, u32, u32);
extern void func_020105e0(u32, u32, u32, u32, u32, u32, u32, u32, u32);
extern s32 func_020106a0(void);
extern s32 func_020106ac(void);
extern char data_02155974[];
extern char data_0215597c[];
extern void *func_0210ad14(void *, void *, void *);
extern s32 func_0210ab44(void **, char *, s32 *);
extern s32 func_021177fc(void *, void **);
extern s32 func_02117878(void *, void **);

extern void func_0210eb80(void *);
extern void func_0210da14(void *);

extern char data_02155950[];
extern char data_02155960[];
extern char data_02155964[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern char *func_020f68bc(void *, void *);
extern void func_021093b0(void *);
extern void *func_02106f6c(void *, u16);

extern void func_0200fa4c(u16);

extern char data_0215596c[];
extern void func_02005e80(char *, char *, ...);
extern void *func_0210aa5c(u32 *, char *, u32 *);

extern void func_02002880(void *, void *, u32, u32, u32, u32);

extern u8 data_021610a4[28];

extern u32 *data_02161070[];
#pragma push
#pragma opt_lifetimes on

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
s32 func_02107860(u8 *cell, u8 *transform, u8 *surface) {
    /* Test the cell's bounding square against the render surface in 20.12 coordinates. */
    u8 radius = *(u16 *)(cell + 2) & 63;
    s32 centerY = *(s32 *)(transform + 20), surfaceY = *(s32 *)(surface + SCREEN_SURFACE_Y);
    radius <<= 2;
    register s32 centerX = *(s32 *)(transform + 16), surfaceX = *(s32 *)surface;
    s32 relativeX = centerX - surfaceX, relativeY = centerY - surfaceY;
    s32 bottom = relativeY + (radius << 12), top = relativeY - (radius << 12);
    s32 left = relativeX - (radius << 12), right = relativeX + (radius << 12);
    if (bottom > 0 && top < *(s32 *)(surface + SCREEN_SURFACE_HEIGHT) && right > 0 && left < *(s32 *)(surface + SCREEN_SURFACE_WIDTH)) return 1;
    return 0;
}
#pragma pop
