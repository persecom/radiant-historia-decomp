/* 6 functions from 0x020C4C60 to 0x020C55BC (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 data[27]; } Unk_020c4e00_27;
extern const Unk_020c4e00_27 data_02144540;
#include "panel_quad.h"
typedef PanelQuadPacket Unk_020c4fa4_10;
typedef struct { s16 data[27]; } Unk_020c4c60_27;
typedef PanelFourQuadTemplates Unk_020c4fa4_36;
extern const Unk_020c4fa4_10 data_02144504;
extern const Unk_020c4c60_27 data_02144578;
extern const Unk_020c4fa4_10 data_02144518;
extern const Unk_020c4fa4_10 data_0214452c;
extern const Unk_020c4fa4_36 data_021445b0;

extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
/* Draw three scaled panel strips at the animated screen position and depth. */
void func_020c4c60(s16 *animation, s16 depth) {
    Unk_020c4fa4_10 quad = data_02144504;
    Unk_020c4c60_27 stripTemplates = data_02144578;
    u16 stripIndex;
    s16 accumulatedWidth = 0;

    *(volatile u32 *)0x040004a4 = 0x1f00c0;
    func_020a3bbc(0);
    *(volatile u32 *)0x04000480 = (u16)(animation[STRIP_PANEL_BRIGHTNESS] | (animation[STRIP_PANEL_BRIGHTNESS] << 5) | (animation[STRIP_PANEL_BRIGHTNESS] << 10));

    for (stripIndex = 0; stripIndex < STRIP_PANEL_PIECE_COUNT; stripIndex++) {
        u16 templateOffset = stripIndex * STRIP_PANEL_TEMPLATE_STRIDE;
        s16 width;
        quad.data[1] = stripTemplates.data[templateOffset + 0];
        quad.data[2] = stripTemplates.data[templateOffset + 1];
        quad.data[3] = stripTemplates.data[templateOffset + 2];
        quad.data[4] = stripTemplates.data[templateOffset + 3];
        if (stripIndex == 0) {
            quad.data[5] = animation[STRIP_PANEL_TRANSLATE_X] + (256 - animation[STRIP_PANEL_REVEAL_X]) + stripTemplates.data[templateOffset + 4];
        } else if (stripIndex == 1 || stripIndex == 2) {
            quad.data[5] = accumulatedWidth + (animation[STRIP_PANEL_TRANSLATE_X] + (256 - animation[STRIP_PANEL_REVEAL_X]));
        }
        quad.data[6] = animation[5];
        quad.data[7] = depth;
        width = (animation[STRIP_PANEL_SCALE_PERCENT] * stripTemplates.data[templateOffset + 2]) / 100;
        quad.data[8] = width;
        quad.data[9] = animation[STRIP_PANEL_HEIGHT];
        accumulatedWidth += width;
        func_021098ac(quad.data);
    }
}

void func_020c4e00(s16 *animation, s16 depth) {
    /* Draw three textured panel strips with the current reveal and scale. */
    Unk_020c4fa4_10 quad = data_0214452c;
    Unk_020c4e00_27 stripTemplates = data_02144540;
    s16 *table;
    u16 stripIndex;
    s16 accumulatedWidth = 0;
    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_020a3bbc(0);
    *(volatile u32 *)0x4000480 = (u16)(animation[STRIP_PANEL_BRIGHTNESS] | (animation[STRIP_PANEL_BRIGHTNESS] << 5) | (animation[STRIP_PANEL_BRIGHTNESS] << 10));
    for (stripIndex = 0; stripIndex < STRIP_PANEL_PIECE_COUNT; stripIndex++) {
        u16 templateOffset = stripIndex * STRIP_PANEL_TEMPLATE_STRIDE;
        quad.data[1] = stripTemplates.data[templateOffset];
        quad.data[2] = stripTemplates.data[templateOffset + 1];
        quad.data[3] = stripTemplates.data[templateOffset + 2];
        quad.data[4] = stripTemplates.data[templateOffset + 3];
        if (stripIndex == 0) {
            quad.data[5] = animation[STRIP_PANEL_TRANSLATE_X] + (256 - animation[STRIP_PANEL_REVEAL_X] + stripTemplates.data[templateOffset + 4]);
        } else if ((u16)(stripIndex + 65535) <= 1) {
            quad.data[5] = animation[STRIP_PANEL_TRANSLATE_X] + (accumulatedWidth + (256 - animation[STRIP_PANEL_REVEAL_X]));
        }
        quad.data[6] = stripTemplates.data[templateOffset + 5];
        quad.data[7] = depth;
        {
            s16 width = animation[STRIP_PANEL_SCALE_PERCENT] * stripTemplates.data[templateOffset + 2] / 100;
            quad.data[8] = width;
            quad.data[9] = animation[STRIP_PANEL_HEIGHT];
            accumulatedWidth += width;
        }
        func_021098ac(&quad);
    }
}

/* Draw the four textured panel pieces when the panel's visible flag is set. */
void func_020c4fa4(u8 *panel) {
    PanelQuadPacket quad = data_02144518;
    PanelFourQuadTemplates templates = data_021445b0;
    u16 pieceIndex;
    if (!(*(u16 *)(panel + 4) & 1)) return;
    REG_G3_POLYGON_ATTR = 0x1f00c0;
    func_020a3bbc(1);
    for (pieceIndex = 0; pieceIndex < PANEL_QUAD_COUNT; pieceIndex++) {
        u16 templateOffset = pieceIndex * PANEL_QUAD_TEMPLATE_STRIDE;
        quad.data[1] = templates.data[templateOffset];
        quad.data[2] = templates.data[templateOffset + 1];
        quad.data[3] = templates.data[templateOffset + 2];
        quad.data[4] = templates.data[templateOffset + 3];
        quad.data[5] = templates.data[templateOffset + 4];
        quad.data[6] = templates.data[templateOffset + 5];
        quad.data[7] = templates.data[templateOffset + 6];
        quad.data[8] = templates.data[templateOffset + 7];
        quad.data[9] = templates.data[templateOffset + 8];
        func_021098ac(quad.data);
    }
}

void func_020c50b4(u16 *animation, s32 mode) {
    /* Initialize the strip panel animation at its closed or fully open endpoint. */
    if (mode == STRIP_PANEL_OPEN) {
        animation[STRIP_PANEL_SCALE_PERCENT] = 1;
        animation[STRIP_PANEL_REVEAL_X] = 0;
        animation[STRIP_PANEL_FRAME] = 0;
        animation[STRIP_PANEL_BRIGHTNESS] = 0;
        animation[STRIP_PANEL_HEIGHT] = 0;
        animation[STRIP_PANEL_TRANSLATE_Y] = 0;
        animation[STRIP_PANEL_TRANSLATE_X] = 0;
        return;
    }
    if (mode != STRIP_PANEL_CLOSE) return;
    animation[STRIP_PANEL_SCALE_PERCENT] = 100;
    animation[STRIP_PANEL_REVEAL_X] = 0x100;
    animation[STRIP_PANEL_FRAME] = 8;
    animation[STRIP_PANEL_BRIGHTNESS] = 0x1f;
    animation[STRIP_PANEL_HEIGHT] = 0xc0;
    animation[STRIP_PANEL_TRANSLATE_Y] = 0;
    animation[STRIP_PANEL_TRANSLATE_X] = 0;
}

/* Advance the panel opening or closing animation; return one after clamping its endpoint. */
s32 func_020c5128(s16 *animation, s32 direction) {
    if (direction == STRIP_PANEL_OPEN) {
        animation[STRIP_PANEL_FRAME]++;
        animation[STRIP_PANEL_SCALE_PERCENT] = (animation[STRIP_PANEL_FRAME] * 100) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_REVEAL_X] = (animation[STRIP_PANEL_FRAME] * 256) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_BRIGHTNESS] = (animation[STRIP_PANEL_FRAME] * 10) / STRIP_PANEL_DURATION + 21;
        animation[STRIP_PANEL_HEIGHT] = 232 - (animation[STRIP_PANEL_FRAME] * 40) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_TRANSLATE_Y] = (animation[STRIP_PANEL_FRAME] * 40) / STRIP_PANEL_DURATION - 40;
        animation[STRIP_PANEL_TRANSLATE_X] = 100 - (animation[STRIP_PANEL_FRAME] * 100) / STRIP_PANEL_DURATION;
        if (animation[STRIP_PANEL_FRAME] > STRIP_PANEL_DURATION) {
            animation[STRIP_PANEL_SCALE_PERCENT] = 100;
            animation[STRIP_PANEL_REVEAL_X] = 256;
            animation[STRIP_PANEL_FRAME] = STRIP_PANEL_DURATION;
            animation[STRIP_PANEL_BRIGHTNESS] = 31;
            animation[STRIP_PANEL_HEIGHT] = 192;
            animation[STRIP_PANEL_TRANSLATE_Y] = 0;
            animation[STRIP_PANEL_TRANSLATE_X] = 0;
            return 1;
        }
    } else if (direction == STRIP_PANEL_CLOSE) {
        animation[STRIP_PANEL_FRAME]--;
        animation[STRIP_PANEL_SCALE_PERCENT] = (animation[STRIP_PANEL_FRAME] * 100) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_REVEAL_X] = (animation[STRIP_PANEL_FRAME] * 256) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_BRIGHTNESS] = (animation[STRIP_PANEL_FRAME] * 10) / STRIP_PANEL_DURATION + 21;
        animation[STRIP_PANEL_HEIGHT] = 232 - (animation[STRIP_PANEL_FRAME] * 40) / STRIP_PANEL_DURATION;
        animation[STRIP_PANEL_TRANSLATE_Y] = (animation[STRIP_PANEL_FRAME] * 40) / STRIP_PANEL_DURATION - 40;
        animation[STRIP_PANEL_TRANSLATE_X] = 100 - (animation[STRIP_PANEL_FRAME] * 100) / STRIP_PANEL_DURATION;
        if (animation[STRIP_PANEL_FRAME] < 0) {
            animation[STRIP_PANEL_SCALE_PERCENT] = 1;
            animation[STRIP_PANEL_REVEAL_X] = 0;
            animation[STRIP_PANEL_FRAME] = 0;
            animation[STRIP_PANEL_BRIGHTNESS] = 0;
            animation[STRIP_PANEL_HEIGHT] = 0;
            animation[STRIP_PANEL_TRANSLATE_Y] = 0;
            animation[STRIP_PANEL_TRANSLATE_X] = 0;
            return 1;
        }
    }
    return 0;
}

extern u8 *data_021601f4;
extern u8 data_021512b8[];
extern u8 data_021512d4[];
extern s32 data_0216bf84;
extern u16 data_021626a8;
extern u16 data_021628f8;
extern u8 *func_020a8604(s32, s32);
extern void func_020a8810(void *, s32);
extern void *func_020a94b8(void *);
extern void func_020ec548(void *);
extern u8 *func_020ec294(u16, u16, s32, s32);
extern void func_0203bc34(void *, void *, u16, s32, s32, s32);
extern void func_020a899c(void *);
#pragma optimization_level 3
/* Open the time travel information panel, reveal its text and portrait, and handle dismissal. */
void func_020c52c0(void) {
    u8 *titleLayer;
    u8 *subtitleLayer;
    u8 *infoState;
    void *transition;
    u16 nextPhase = 0;

    infoState = *(u8 **)(data_021601f4 + TIME_INFO_STATE);
    titleLayer = *(u8 **)(data_021601f4 + TIME_INFO_TITLE);
    subtitleLayer = *(u8 **)(data_021601f4 + TIME_INFO_SUBTITLE);
    transition = *(void **)(data_021601f4 + TIME_INFO_TRANSITION);

    switch (*(u16 *)(infoState + TIME_INFO_PHASE)) {
    case TIME_INFO_SETUP:
        *(u8 **)(titleLayer + 4) = func_020a8604(5, 2);
        *(u8 **)(subtitleLayer + 4) = func_020a8604(5, 2);
        func_020a8810(*(u8 **)(titleLayer + 4), 0x1e);
        *(void **)(titleLayer + 0) = func_020a94b8(data_021512b8);
        func_020a8810(*(u8 **)(subtitleLayer + 4), 0x1e);
        *(void **)(subtitleLayer + 0) = func_020a94b8(data_021512d4);
        if (*(u16 *)(infoState + TIME_INFO_TEXT_ID) == 0) {
            *(u16 *)(infoState + TIME_INFO_TEXT_ID) = 1;
        }
        *(s32 *)(*(u8 **)(titleLayer + 4) + 0x44) = 0;
        *(s32 *)(*(u8 **)(titleLayer + 4) + 0x48) = 0x2e000;
        *(s32 *)(*(u8 **)(titleLayer + 4) + 0x4c) = 0xc8000;
        (*(void (**)(void *))(*(u8 **)(titleLayer + 4) + 4))(*(u8 **)(titleLayer + 4));
        *(s32 *)(*(u8 **)(subtitleLayer + 4) + 0x44) = 0;
        *(s32 *)(*(u8 **)(subtitleLayer + 4) + 0x48) = 0x5a000;
        *(s32 *)(*(u8 **)(subtitleLayer + 4) + 0x4c) = 0xc8000;
        (*(void (**)(void *))(*(u8 **)(subtitleLayer + 4) + 4))(*(u8 **)(subtitleLayer + 4));
        if (*(u8 **)(infoState + TIME_INFO_SPRITE) != NULL) {
            func_020ec548(*(u8 **)(infoState + TIME_INFO_SPRITE));
            *(u8 **)(infoState + TIME_INFO_SPRITE) = NULL;
        }
        if (*(u16 *)(infoState + TIME_INFO_SPRITE_ID) == 0) {
            *(u16 *)(infoState + TIME_INFO_SPRITE_ID) = 1;
        }
        {
            u8 *portrait = func_020ec294((u16)(*(u16 *)(infoState + TIME_INFO_SPRITE_ID) + 0xfa0), 0x63, 0x8000, 0);
            *(s32 *)(portrait + 0x14) = 0x94000;
            *(s32 *)(portrait + 0x18) = 0x6a000;
            *(s32 *)(portrait + 0x1c) = 0x64000;
            *(u32 *)(portrait + 0x4) &= ~1;
            *(s16 *)(infoState + TIME_INFO_ALPHA) = -0x1e;
            *(u8 **)(infoState + TIME_INFO_SPRITE) = portrait;
        }
        func_020c50b4((u16 *)transition, 0);
        nextPhase = TIME_INFO_OPENING;
        break;
    case TIME_INFO_OPENING:
        if (func_020c5128((s16 *)transition, 0) != 0) {
            nextPhase = TIME_INFO_WAIT;
        }
        break;
    case TIME_INFO_WAIT:
        data_0216bf84 = 1;
        *(u16 *)(infoState + TIME_INFO_FLAGS) |= TIME_INFO_VISIBLE;
        if (!(*(u16 *)(infoState + TIME_INFO_FLAGS) & TIME_INFO_TEXT_STARTED)) {
            *(u16 *)(infoState + TIME_INFO_FLAGS) |= TIME_INFO_TEXT_STARTED;
            func_0203bc34(*(void **)(titleLayer + 0), *(void **)(titleLayer + 4), *(u16 *)(infoState + TIME_INFO_TEXT_ID), 0x8a, 0, 1);
            func_0203bc34(*(void **)(subtitleLayer + 0), *(void **)(subtitleLayer + 4), *(u16 *)(infoState + TIME_INFO_TEXT_ID), 0x8a, 0, 1);
            func_020a899c(*(void **)(titleLayer + 4));
            func_020a899c(*(void **)(subtitleLayer + 4));
        }
        if (*(s32 *)(titleLayer + 0x20) == 0) {
            *(u16 *)(infoState + TIME_INFO_FLAGS) |= TIME_INFO_TEXT_COMPLETE;
        }
        *(s16 *)(infoState + TIME_INFO_ALPHA) += 4;
        if (*(s16 *)(infoState + TIME_INFO_ALPHA) > 0x1f) {
            *(s16 *)(infoState + TIME_INFO_ALPHA) = 0x1f;
        }
        if (*(s16 *)(infoState + TIME_INFO_ALPHA) > 1) {
            u8 *portrait = *(u8 **)(infoState + TIME_INFO_SPRITE);
            *(*(u8 **)(*(u8 **)(portrait + 0) + 8) + 0x71) = (u8)*(s16 *)(infoState + TIME_INFO_ALPHA);
            *(u32 *)(portrait + 4) |= 1;
        }
        *(s16 *)(infoState + TIME_INFO_TIMER) += 1;
        if (*(s16 *)(infoState + TIME_INFO_TIMER) > 0x32) {
            *(s16 *)(infoState + TIME_INFO_TIMER) = 0x32;
        }
        if ((data_021626a8 & 1) || data_021628f8 != 0) {
            if (!(*(u16 *)(infoState + TIME_INFO_FLAGS) & TIME_INFO_TEXT_COMPLETE)) {
                *(s16 *)(infoState + TIME_INFO_ALPHA) = 0x1f;
                *(u16 *)(infoState + TIME_INFO_FLAGS) |= TIME_INFO_TEXT_COMPLETE;
            } else if (*(u16 *)(infoState + TIME_INFO_FLAGS) & TIME_INFO_TEXT_COMPLETE) {
                *(s32 *)(data_021601f4 + TIME_INFO_DISMISSED) = 1;
            }
        }
        break;
    }

    if (nextPhase != 0) {
        *(u16 *)(infoState + TIME_INFO_PHASE) = nextPhase;
    }
}
#pragma optimization_level 4
