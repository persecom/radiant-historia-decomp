/* 7 functions from 0x02056D10 to 0x02057AE4 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_0214656c[], data_0214658c[], data_021465b4[], data_021465dc[], data_02146608[], data_0214662c[];
extern void *func_021092d8(void *);
extern int func_020f685c(void *, int);
extern int func_02109444(void *);
extern void func_021093b0(void *);
extern void func_02005e80(void *, void *, ...);
extern void func_020f2524(void *, void *, int, void *, void *);

extern u8 *data_021600ac;

extern void linked_list_remove(void **, void *);
extern void func_0210c5dc(void *);
extern void func_020f4f04(void *);
extern void func_02056fbc(void);
extern s32 func_020a2c5c(s32, s32, s32, s32, s32);
extern s32 func_020a8844(s32, s32, s32, s32);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern void func_020a9610(void *, s32, s32, s32, s32, s32);
extern void func_02044820(u32);
extern void func_021167ac(void *, s32);
extern u8 *func_020bd438(s32);
extern u8 *func_02021f10(s32);
extern void func_02057244(void);
extern u32 data_02160204;
extern u32 data_02160078;
extern u32 data_02155c3c;
extern u8 data_02146568;
extern u8 *func_0210c594(s32, s32);
extern u8 *func_020f4d40(s32);
extern u8 *func_020f4c2c(s32);
extern u8 *func_020f4ec4(void);
extern s32 func_020f50bc(void *, void *, void *, ...);
typedef struct { s32 v[5]; } SpriteParams_02057244;
typedef struct { s32 v[546]; } SpriteTable_02057244;
extern const SpriteParams_02057244 data_0213f3c4;
extern const SpriteTable_02057244 data_0213f3d8;
extern f32 func_0201f8cc(u32),func_0201f884(s32);
extern f32 func_02020888(f32,f32),func_020201f4(f32,f32),func_02020604(f32,f32);
extern s32 func_0201ff0c(f32);
extern void func_0208c788(s32,s32,s32 *,s32 *);
extern void func_020f5114(void *, s32);
extern void func_021167f0(void *, void *);

#pragma push
#pragma opt_stores off
u8 *func_02057764(u16 numberId, s32 value, s16 x, s16 y, s16 depth, s8 spacing, u16 baseGlyph, u8 rightAligned, s16 alternateStyle) {
    /* Create a field HUD number as a linked set of decimal digit sprites. */
    u32 oamParameters[5] = {0};
    u8 *number;
    u8 *affineEntry;
    register s32 remainingValue = value;
    u8 digitIndex;
    u8 digitCount = 0;
    u8 *digitSprite;
    u8 *digitNode;
    u8 digit;

    number = func_0210c594(0x28, data_02155c3c);
    func_021167ac(number + FIELD_HUD_NUMBER_DIGITS, 8);
    *(u16 *)(number + 0) = numberId;
    *(u32 *)(number + 4) = value;
    *(u16 *)(number + FIELD_HUD_NUMBER_X) = x;
    *(u16 *)(number + FIELD_HUD_NUMBER_Y) = y;
    *(s16 *)(number + FIELD_HUD_NUMBER_DEPTH) = depth;
    *(u8 *)(number + FIELD_HUD_NUMBER_SPACING) = spacing;
    *(u16 *)(number + FIELD_HUD_NUMBER_BASE_GLYPH) = baseGlyph;
    *(u8 *)(number + FIELD_HUD_NUMBER_RIGHT_ALIGNED) = rightAligned;
    for (;;) {
        if (remainingValue == 0) break;
        digitCount++;
        remainingValue /= 10;
    }
    if (digitCount == 0) {
        digitCount = 1;
    }
    affineEntry = func_020f4d40(0);
    if (affineEntry == 0) {
        affineEntry = func_020f4c2c(0);
        *(u32 *)(affineEntry + 0x20) = 0x1000;
        *(u32 *)(affineEntry + 0x24) = 0x1000;
    }
    for (digitIndex = 0; digitIndex < digitCount; digitIndex++) {
        digitSprite = func_020f4ec4();
        digitNode = func_0210c594(0x10, data_02155c3c);
        digit = (u8)(value % 10);
        value /= 10;
        *(s32 *)(digitSprite + 8) = (rightAligned != 0) ? (x - digitIndex * spacing) : (spacing * (digitCount - 1 - digitIndex) + x);
        *(s32 *)(digitSprite + 0xc) = (alternateStyle == 0) ? (y - 1) : y;
        *(u16 *)(digitSprite + 0x44) = depth;
        *(u32 *)(digitSprite + 0x48) = numberId;
        if (alternateStyle == 0) {
            oamParameters[1] = 0x8000;
        } else {
            oamParameters[1] = 0;
        }
        oamParameters[3] = 0;
        oamParameters[2] = baseGlyph + digit * data_02146568;
        if (func_020f50bc(digitSprite, oamParameters, affineEntry, oamParameters[2]) == 0) {
            return 0;
        }
        func_020f5114(digitSprite, 1);
        *(u32 *)(digitNode + FIELD_HUD_DIGIT_SPRITE) = digitSprite;
        *(u8 *)(digitNode + 0) = digitIndex;
        func_021167f0(number + FIELD_HUD_NUMBER_DIGITS, digitNode);
    }
    func_021167f0(data_021600ac + FIELD_HUD_NUMBER_LIST, number);
    return number;
}
#pragma pop
