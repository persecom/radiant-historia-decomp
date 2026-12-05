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
extern u8 *func_02057764(u16, s32, s16, s16, s16, s8, u16, u8, s32);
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

#pragma scheduling on

void *func_020579dc(u16 numberId) {
    /* Find a field HUD number by its identifier. */
    u8 *number = *(u8 **)(data_021600ac + FIELD_HUD_NUMBER_LIST);
    while (number != NULL) {
        if (*(u16 *)(number + FIELD_HUD_NUMBER_ID) == numberId) {
            return number;
        }
        number = *(u8 **)(number + FIELD_HUD_NUMBER_NEXT);
    }
    return NULL;
}

void func_02057a18(u16 numberId, s32 value, s32 renderMode) {
    /* Recreate a HUD number with a new value, preserving its placement and digit style. */
    u8 *number = (u8 *)func_020579dc(numberId);
    if (number != NULL) {
        u8 *digit = *(u8 **)(number + FIELD_HUD_NUMBER_DIGITS);
        while (digit != NULL) {
            void *sprite = *(void **)(digit + FIELD_HUD_DIGIT_SPRITE);
            u8 *nextDigit = *(u8 **)(digit + FIELD_HUD_DIGIT_NEXT);
            func_020f4f04(sprite);
            linked_list_remove((void **)(number + FIELD_HUD_NUMBER_DIGITS), digit);
            if (digit != NULL) func_0210c5dc(digit);
            digit = nextDigit;
        }
        linked_list_remove((void **)(data_021600ac + FIELD_HUD_NUMBER_LIST), number);
        func_02057764(
            *(u16 *)number,
            value,
            *(s16 *)(number + FIELD_HUD_NUMBER_X),
            *(s16 *)(number + FIELD_HUD_NUMBER_Y),
            *(s16 *)(number + FIELD_HUD_NUMBER_DEPTH),
            *(s8 *)(number + FIELD_HUD_NUMBER_SPACING),
            *(u16 *)(number + FIELD_HUD_NUMBER_BASE_GLYPH),
            *(u8 *)(number + FIELD_HUD_NUMBER_RIGHT_ALIGNED),
            renderMode
        );
        if (number != NULL) func_0210c5dc(number);
    }
}

