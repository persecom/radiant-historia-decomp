/* 23 functions from 0x020ADE8C to 0x020AEDC0 (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"

typedef struct Unk_02150788 {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_c;
    u32 field_10;
} Unk_02150788;

extern Unk_02150788 data_02150788[];
extern void func_02008f74(void *, s32, u32);
extern void *func_020ade60(s32);
extern u8 *func_0203be10(s32);
extern s32 func_0203be60(u8 *, s32, s32);
extern void func_020aed5c(s32);
extern void func_020aea1c(void);
extern void func_020ae530(void);
extern void func_0203be4c(void *);
extern void func_021098ac(void *);

/* Clear a shop animation record and restore its starting position or alpha. */
void func_020ade8c(s32 animationIndex) {
    u8 *animation = func_020ade60(animationIndex);
    s32 recordBytes = SHOP_ANIMATION_RECORD_BYTES;
    if (animation == NULL) {
        return;
    }
    func_02008f74(animation, 0, recordBytes);
    switch (animationIndex) {
    case SHOP_CYCLE_ANIMATION: *(s32 *)animation = SHOP_PANEL_START_X; break;
    case SHOP_LOWER_PANEL_ANIMATION: *(s32 *)(animation + SHOP_PANEL_ANIMATION_Y) = SHOP_PANEL_ENTRANCE_START_Y; break;
    case SHOP_PANEL_ALPHA_ANIMATION: animation[SHOP_PANEL_ENTRANCE_ALPHA] = 1; animation[SHOP_PANEL_CYCLE_STATE] = 1; break;
    case SHOP_SIDE_PANEL_ANIMATION: *(s32 *)animation = recordBytes - (SHOP_ANIMATION_RECORD_BYTES + SHOP_SIDE_PANEL_START_DISTANCE); break;
    case SHOP_SECOND_ALPHA_ANIMATION: animation[SHOP_PANEL_ENTRANCE_ALPHA] = 1; animation[SHOP_PANEL_CYCLE_STATE] = 1; break;
    }
}

/* Reset all shop panel position and alpha animations to their starting values. */
void func_020adf14(void) {
    s32 animationIndex;
    for (animationIndex = 0; animationIndex < SHOP_ANIMATION_COUNT; animationIndex++) {
        func_020ade8c(animationIndex);
    }
}
