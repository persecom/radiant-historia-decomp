/* 38 functions from 0x020C7408 to 0x020C83F4 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_manager.h"

extern void func_0210c5dc(void *);
extern u32 func_020c73b8(void);
extern void func_020c74fc(void *);
extern void func_020c753c(void *);
extern void func_020c7630(void *);
extern void func_020c7f6c(void *, s32, s16);
extern void func_020f4f04(void *);
extern void func_020f4ea4(u32, s32);
extern s32 _s32_div_f(s32, s32);
extern void func_020c6dbc(void);
extern void func_020c992c(void);
extern void *func_0210c594(s32, void *);
extern void *data_02155c3c;
extern void func_020c9940(void *);
extern u32 func_020c7754(u32 **);
extern void func_020c7818(void *);
extern void func_020c85e8(void *);
extern void *func_020a94b8(void *);
extern s32 func_020c73c0(void *);
extern void func_020c9b64(void *);
extern void func_020c9a04(void *, s32);
extern u32 func_020c9c34(void *);
extern u8 *ui_child_list_get(void *, u32);
extern void func_020c9b24(void *, u32, s32);
extern void ui_widget_layout_slices(void *);
extern void func_020c83f4(void *, void *, s32, s32);
extern void func_020c8310(void **);
extern void func_020c84ac(void *);
extern u32 data_02162880;
extern void func_020c8568(void *, s32, s32);
extern void func_020a9068(u8);
extern void func_0210db70(void *);
extern u8 *func_020a84b8(s32, s32);
extern void func_020c8640(void *, s32);
extern void func_0210dba0(void *);
BOOL func_020c7408(void) {
    return (func_020c73b8() & 4) != 0;
}

BOOL func_020c7420(void) {
    return (func_020c73b8() & 8) != 0;
}

s32 func_020c7438(void) {
    return 1;
}

s32 func_020c7440(void) {
    return 0;
}

void func_020c7448(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

s32 func_020c745c(void *fadeTask) {
    /* Advance the repeating UI fade and apply either stepped or interpolated alpha. */
    if (*(s32 *)((u8 *)fadeTask + UI_FADE_TARGET) == 0) {
        return UI_FADE_NO_TARGET;
    }
    switch (*(u8 *)((u8 *)fadeTask + UI_FADE_PHASE)) {
    case 0: {
        u16 duration = *(u16 *)((u8 *)fadeTask + UI_FADE_DURATION);
        *(u16 *)((u8 *)fadeTask + UI_FADE_TICK) += 1;
        if (*(u16 *)((u8 *)fadeTask + UI_FADE_TICK) > duration) {
            *(u8 *)((u8 *)fadeTask + UI_FADE_PHASE) = 1;
            *(u16 *)((u8 *)fadeTask + UI_FADE_TICK) = duration;
        }
        break;
    }
    case 1:
        *(u16 *)((u8 *)fadeTask + UI_FADE_TICK) -= 1;
        if (*(u16 *)((u8 *)fadeTask + UI_FADE_TICK) == 0) {
            *(u16 *)((u8 *)fadeTask + UI_FADE_TICK) = 0;
            *(u8 *)((u8 *)fadeTask + UI_FADE_PHASE) = 0;
        }
        break;
    }
    switch (*(u8 *)((u8 *)fadeTask + UI_FADE_MODE)) {
    case 0:
        func_020c74fc(fadeTask);
        break;
    case 1:
        func_020c753c(fadeTask);
        break;
    }
    return UI_FADE_RUNNING;
}

/* Apply fully opaque or transparent alpha according to the repeating fade phase. */
void func_020c74fc(void *fadeTask) {
    u8 *fade = fadeTask;
    u8 phase = fade[UI_FADE_PHASE];
    u8 *widget = *(u8 **)(fade + UI_FADE_TARGET);
    switch (phase) {
    case 0:
        ((void (*)(u8 *, s32))(*(void **)(widget + UI_FADE_SET_ALPHA)))(widget, 0x1f);
        break;
    case 1:
        ((void (*)(u8 *, s32))(*(void **)(widget + UI_FADE_SET_ALPHA)))(widget, 0);
        break;
    }
}

extern s32 func_0201f8cc(u32);
extern s32 func_02020888(s32, s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_020203d4(s32, s32);
extern s32 func_0201ff40(s32);
/* Apply the current phase's interpolated alpha to the target UI widget. */
void func_020c753c(void *fadeTask) {
    u8 *fade = fadeTask;
    u8 *widget = *(u8 **)(fade + UI_FADE_TARGET);
    switch (fade[UI_FADE_PHASE]) {
    case 0: {
        s32 tickFloat = func_0201f8cc(*(u16 *)(fade + UI_FADE_TICK));
        s32 durationFloat = func_0201f8cc(*(u16 *)(fade + UI_FADE_DURATION));
        s32 progressFloat = func_02020888(tickFloat, durationFloat);
        s32 scaledAlphaFloat = func_020201f4(0x41800000, progressFloat);
        s32 alphaFloat = func_020203d4(0x41700000, scaledAlphaFloat);
        u8 alpha = (u8)func_0201ff40(alphaFloat);
        ((void (*)(u8 *, s32))(*(void **)(widget + UI_FADE_SET_ALPHA)))(widget, alpha);
        break;
    }
    case 1: {
        s32 tickFloat = func_0201f8cc(*(u16 *)(fade + UI_FADE_TICK));
        s32 durationFloat = func_0201f8cc(*(u16 *)(fade + UI_FADE_DURATION));
        s32 progressFloat = func_02020888(tickFloat, durationFloat);
        s32 scaledAlphaFloat = func_020201f4(0x41700000, progressFloat);
        u8 alpha = (u8)(func_0201ff40(scaledAlphaFloat) + 0x10);
        ((void (*)(u8 *, s32))(*(void **)(widget + UI_FADE_SET_ALPHA)))(widget, alpha);
        break;
    }
    }
}

s32 func_020c7604(void) {
    return 0;
}

void func_020c760c(u8 *cursorWidget) {
    /* Release the cursor sprite, then free its owning widget. */
    func_020c7630(cursorWidget + UI_CURSOR_SPRITE);
    if (cursorWidget != NULL) {
        func_0210c5dc(cursorWidget);
    }
}

void func_020c7630(void *spriteSlot) {
    /* Destroy the sprite stored in this slot and clear the owner's pointer. */
    if (*(void **)spriteSlot != NULL) {
        func_020f4f04(*(void **)spriteSlot);
        *(void **)spriteSlot = NULL;
    }
}

extern void *func_020f4d40(s32);
extern void *func_020f4c2c(s32);
extern void *func_020f4ec4(void);
extern void func_020f50bc(void *, void *, void *);
extern void func_020f5114(void *, s32);
extern void func_020c7760(void *, s16, s16);
s32 func_020c7654(u8 *widget, s32 affineId, s32 spriteSize, s32 centerX, s32 centerY, s32 tileIndex, s32 drawLayer, s32 paletteIndex, s32 affineIndex) {
    /* Create a hidden cursor sprite and center it on the requested point. */
    s32 oamParams[5];
    u8 *affine;

    func_020c7630(widget + UI_CURSOR_SPRITE);
    affine = func_020f4d40(affineId);
    if (affine == NULL) {
        affine = func_020f4c2c(affineId);
        *(s32 *)(affine + SPRITE_AFFINE_SCALE_X) = UI_CURSOR_UNIT_SCALE;
        *(s32 *)(affine + SPRITE_AFFINE_SCALE_Y) = UI_CURSOR_UNIT_SCALE;
    }
    *(u8 **)(widget + UI_CURSOR_SPRITE) = func_020f4ec4();
    *(s32 *)(*(u8 **)(widget + UI_CURSOR_SPRITE) + SPRITE_X) = centerX;
    *(s32 *)(*(u8 **)(widget + UI_CURSOR_SPRITE) + SPRITE_Y) = centerY;
    *(u16 *)(*(u8 **)(widget + UI_CURSOR_SPRITE) + SPRITE_DRAW_LAYER) = drawLayer;
    *(s32 *)(*(u8 **)(widget + UI_CURSOR_SPRITE) + SPRITE_AFFINE_INDEX) = affineIndex;
    oamParams[0] = 0;
    oamParams[1] = spriteSize;
    oamParams[2] = tileIndex;
    oamParams[3] = paletteIndex;
    oamParams[4] = UI_CURSOR_OAM_FLAGS;
    func_020f50bc(*(void **)(widget + UI_CURSOR_SPRITE), oamParams, affine);
    func_020f5114(*(void **)(widget + UI_CURSOR_SPRITE), 1);
    func_020c7760(widget, (s16)centerX, (s16)centerY);
    return 0;
}

/* Set the tile index in the cursor widget's sprite OAM data. */
s32 func_020c7734(u8 *cursorWidget, s32 tileIndex) {
    func_020f4ea4(func_020c7754((u32 **)(cursorWidget + UI_CURSOR_SPRITE)), tileIndex);
    return 0;
}

u32 func_020c7754(u32 **arg0) {
    return **arg0;
}
