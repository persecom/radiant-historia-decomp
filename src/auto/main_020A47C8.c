/* 15 functions from 0x020A47C8 to 0x020A56CC (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_0210d27c(s32);
typedef struct { s16 v[11]; } Rec11_020a4c98;
typedef struct { Rec11_020a4c98 rec[10]; } Buf220_020a4c98;
typedef struct { s16 v[110]; } Flat110_020a4c98;
extern const Buf220_020a4c98 data_021434a0;
extern const Buf220_020a4c98 data_021433c4;
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);

typedef struct UnkStruct_020a4f04 {
    u8 unk00[0x48];
    void *unk48;
} UnkStruct_020a4f04;

typedef struct UnkStruct_02160134 {
    UnkStruct_020a4f04 *unk00;
    void *unk04;
} UnkStruct_02160134;

typedef struct UnkStruct_02160200 {
    u8 unk00[0x15c];
    s32 unk15c;
    s32 unk160;
} UnkStruct_02160200;

extern UnkStruct_02160134 data_02160134;
extern u8 *data_02160130;
extern u32 data_02155c3c;
extern UnkStruct_02160200 *data_02160200;
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, u32);
#include "ui_digit_quad.h"
typedef UiDigitQuad UnkStruct_020a48d0;

typedef struct Unk20 {
    u16 unk[10];
} Unk20;

typedef struct Unk18 {
    u16 unk[9];
} Unk18;

typedef struct S16x10_020a49a4 { s16 m[10]; } S16x10_020a49a4;

extern const Unk20 data_02143388;
extern const Unk20 data_0214339c;
extern const S16x10_020a49a4 data_02143360;
extern u8 *gFieldMgr;
extern s32 func_02109754(s32);
extern void func_02109840(void),func_020a56cc(void);
extern void func_02109884(s32,s32),func_02108cc8(s32);

extern const Unk18 data_02143374;
extern const UnkStruct_020a48d0 data_02143350;
extern void func_021098ac(void *);
extern void linked_list_remove(void *, void *);

extern u32 (*data_02156150)(u32, s32, s32);
extern u32 (*data_02156158)(u32, s32, s32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_020a4898(u32);
void func_020a47c8(void) {
    /* Allocate and upload the shared UI texture and palette, then select its base palette. */
    u8 *texture = data_02160130;
    u32 texelBytes = *(u32 *)(texture + UI_UPLOAD_TEXEL_BYTES);
    u32 paletteBytes;

    *(u32 *)(texture + UI_UPLOAD_TEXTURE_KEY) = data_02156150(texelBytes, 0, 0);
    func_0200439c();
    func_020043f8(*(void **)texture, ((u32)(u16)*(u32 *)(texture + UI_UPLOAD_TEXTURE_KEY)) << 3, texelBytes);
    func_02004544();

    *(u32 *)(texture + UI_UPLOAD_TEXTURE_PARAM) = (((u32)(u16)*(u32 *)(texture + UI_UPLOAD_TEXTURE_KEY)) & UI_UPLOAD_KEY_ADDRESS_MASK) | UI_UPLOAD_TEXTURE_FORMAT;

    paletteBytes = (*(u32 *)(texture + UI_UPLOAD_PALETTE_BYTES) + 3) & ~3;
    func_02004588();
    *(u32 *)(texture + UI_UPLOAD_PALETTE_KEY) = data_02156158(paletteBytes, 1, 0);
    func_020045bc(*(void **)(texture + UI_UPLOAD_PALETTE), ((u32)(u16)*(u32 *)(texture + UI_UPLOAD_PALETTE_KEY)) << 3, paletteBytes);
    func_0200462c();

    texture[UI_UPLOAD_PALETTE_SELECTION] = 1;
    func_020a4898(0);
}

void func_020a4898(u32 paletteSelection) {
    /* Select the camp number palette parameter unless it is already selected. */
    u8 *resources = data_02160130;
    if (resources[UI_UPLOAD_PALETTE_SELECTION] == paletteSelection) {
        return;
    }
    resources[UI_UPLOAD_PALETTE_SELECTION] = paletteSelection;
    *(u32 *)(resources + UI_UPLOAD_PALETTE_PARAM) = (u16)(*(u32 *)(resources + paletteSelection * 4 + UI_UPLOAD_PALETTE_KEY)) & UI_UPLOAD_KEY_ADDRESS_MASK;
}

/* Draw an unsigned decimal value right to left, optionally padding with zeroes. */
void func_020a48d0(u32 value, s32 digitCount, s16 x, s16 y, s16 z, s32 digitSpacing, s32 padZeroes) {
    UiDigitQuad digitQuad = data_02143350;
    s32 digitIndex;
    digitQuad.x = x;
    digitQuad.y = y;
    digitQuad.z = z;
    for (digitIndex = 0; digitIndex < digitCount; digitIndex++) {
        digitQuad.sourceX = (value % 10) * UI_SMALL_DIGIT_WIDTH;
        func_021098ac(&digitQuad);
        if (value != 0) {
            value /= 10;
        }
        if (padZeroes == 0 && value == 0) {
            return;
        }
        digitQuad.x -= (s16)digitSpacing;
    }
}

#pragma push
#pragma opt_reorder off
