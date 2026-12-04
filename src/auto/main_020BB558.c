/* 6 functions from 0x020BB558 to 0x020BC394 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
typedef UiSignedTexturedQuadWords Unk_020bbb1c_10;
typedef UiPairedQuadTemplates Unk_020bbb1c_18;
typedef struct { s16 data[24]; } Unk_020bb558_24;
typedef struct { s16 data[12]; } Unk_020bb558_12;
#define ABS(x) ((x) >= 0 ? (x) : -(x))
extern const Unk_020bbb1c_10 gTextboxSprite;
extern const Unk_020bb558_24 gTextboxLeftLayout, gTextboxRightLayout;
extern const Unk_020bb558_12 gTextboxCapA, gTextboxCapB, gTextboxCapC;
extern const Unk_020bbb1c_18 gTextboxBottomLayout;
extern const Unk_020bbb1c_10 data_02143c90;
extern const Unk_020bbb1c_18 data_02143cec;
extern const Unk_020bbb1c_10 data_02143c68;
extern const Unk_020bbb1c_18 data_02143d34;

extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
/* Draw the dialogue textbox frame (sides, caps, continue cue, bottom bar) from its layout tables. */
void draw_textbox_frame(u8 *box) {
    Unk_020bbb1c_10 sprite = gTextboxSprite;
    u16 flags = *(u16 *)(box + 0x10c);
    u16 i;

    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_020a3bbc(*(u16 *)(box + 0x112));

    if (flags & 1) {
        Unk_020bb558_24 buf = gTextboxLeftLayout;
        for (i = 0; i < 3; i++) {
            u16 idx = i * 8;
            sprite.data[1] = buf.data[idx];
            sprite.data[2] = buf.data[idx + 1];
            sprite.data[3] = ABS(buf.data[idx + 2]);
            sprite.data[4] = ABS(buf.data[idx + 3]);
            sprite.data[8] = buf.data[idx + 6];
            sprite.data[9] = buf.data[idx + 7];
            sprite.data[5] = buf.data[idx + 4];
            sprite.data[6] = buf.data[idx + 5];
            func_021098ac(&sprite);
        }
    }
    if (flags & 2) {
        Unk_020bb558_24 buf = gTextboxRightLayout;
        for (i = 0; i < 3; i++) {
            u16 idx = i * 8;
            sprite.data[1] = buf.data[idx];
            sprite.data[2] = buf.data[idx + 1];
            sprite.data[3] = ABS(buf.data[idx + 2]);
            sprite.data[4] = ABS(buf.data[idx + 3]);
            sprite.data[8] = buf.data[idx + 6];
            sprite.data[9] = buf.data[idx + 7];
            sprite.data[5] = buf.data[idx + 4];
            sprite.data[6] = buf.data[idx + 5];
            func_021098ac(&sprite);
        }
    }
    i = 0;
    if (flags & 0x20) i = 1;
    if (flags & 4) {
        Unk_020bb558_12 buf = gTextboxCapA;
        u16 idx = i * 6;
        sprite.data[1] = buf.data[idx];
        sprite.data[2] = buf.data[idx + 1];
        sprite.data[3] = ABS(buf.data[idx + 4]);
        sprite.data[4] = ABS(buf.data[idx + 5]);
        sprite.data[8] = buf.data[idx + 4];
        sprite.data[9] = buf.data[idx + 5];
        sprite.data[5] = buf.data[idx + 2];
        sprite.data[6] = buf.data[idx + 3];
        sprite.data[7] = sprite.data[7] + 1;
        func_021098ac(&sprite);
    }
    if (flags & 8) {
        Unk_020bb558_12 buf = gTextboxCapB;
        u16 idx = i * 6;
        sprite.data[1] = buf.data[idx];
        sprite.data[2] = buf.data[idx + 1];
        sprite.data[3] = ABS(buf.data[idx + 4]);
        sprite.data[4] = ABS(buf.data[idx + 5]);
        sprite.data[8] = buf.data[idx + 4];
        sprite.data[9] = buf.data[idx + 5];
        sprite.data[5] = buf.data[idx + 2];
        sprite.data[6] = buf.data[idx + 3];
        sprite.data[7] = sprite.data[7] + 1;
        func_021098ac(&sprite);
    }
    if (flags & 0x10) {
        Unk_020bb558_12 buf = gTextboxCapC;
        u16 idx = i * 6;
        sprite.data[1] = buf.data[idx];
        sprite.data[2] = buf.data[idx + 1];
        sprite.data[3] = ABS(buf.data[idx + 4]);
        sprite.data[4] = ABS(buf.data[idx + 5]);
        sprite.data[8] = buf.data[idx + 4];
        sprite.data[9] = buf.data[idx + 5];
        sprite.data[5] = buf.data[idx + 2];
        sprite.data[6] = buf.data[idx + 3];
        sprite.data[7] = sprite.data[7] + 1;
        func_021098ac(&sprite);
    }
    if (flags & 0x40) {
        if (*(s8 *)(box + 0x10e) >= 15) {
            sprite.data[1] = 83;
            sprite.data[2] = 42;
            sprite.data[3] = 9;
            sprite.data[4] = 5;
            sprite.data[8] = 9;
            sprite.data[9] = 5;
            sprite.data[5] = 221;
            sprite.data[6] = 50;
            sprite.data[7] = sprite.data[7] + 1;
            func_021098ac(&sprite);
        }
    }
    if (!(flags & 0x80)) return;
    box += 0x100;
    {
        Unk_020bbb1c_18 buf = gTextboxBottomLayout;
        for (i = 0; i < 3; i++) {
            u16 idx = i * 6;
            sprite.data[1] = buf.data[idx];
            sprite.data[2] = buf.data[idx + 1];
            s32 a = ABS(buf.data[idx + 4]);
            s32 b = ABS(buf.data[idx + 5]);
            sprite.data[3] = a;
            sprite.data[4] = b;
            if (i != 1) sprite.data[8] = buf.data[idx + 4];
            else sprite.data[8] = *(s16 *)(box + 0x10);
            sprite.data[9] = buf.data[idx + 5];
            if (i != 2) sprite.data[5] = buf.data[idx + 2];
            else sprite.data[5] = *(s16 *)(box + 0x10) + buf.data[idx + 2];
            sprite.data[6] = buf.data[idx + 3];
            func_021098ac(&sprite);
        }
    }
}

/* Draw the three-piece textbox strip with its center stretched to 130 pixels. */
void func_020bbb1c(void) {
    UiSignedTexturedQuadWords quad = data_02143c90;
    UiPairedQuadTemplates layout = data_02143cec;
    s16 piece;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x1f0080;
    func_020a3bbc(10);
    quad.data[QUAD_DESC_POSITION_Z] = 700;
    for (piece = 0; piece < 3; piece++) {
        s16 layoutIndex = piece * 6;
        quad.data[QUAD_DESC_TEXTURE_X] = layout.data[layoutIndex];
        quad.data[QUAD_DESC_TEXTURE_Y] = layout.data[layoutIndex + 1];
        quad.data[QUAD_DESC_TEXTURE_WIDTH] = layout.data[layoutIndex + 4];
        quad.data[QUAD_DESC_TEXTURE_HEIGHT] = layout.data[layoutIndex + 5];
        quad.data[QUAD_DESC_POSITION_X] = layout.data[layoutIndex + 2];
        quad.data[QUAD_DESC_POSITION_Y] = layout.data[layoutIndex + 3];
        quad.data[QUAD_DESC_DISPLAY_WIDTH] = layout.data[layoutIndex + 4];
        quad.data[QUAD_DESC_DISPLAY_HEIGHT] = layout.data[layoutIndex + 5];
        if (piece == 1) quad.data[QUAD_DESC_DISPLAY_WIDTH] = 130;
        func_021098ac(&quad);
    }
}

/* Draw a three-piece textured strip, stretching its center piece to 180 pixels. */
void func_020bbc24(void) {
    Unk_020bbb1c_10 quad;
    Unk_020bbb1c_18 layout;
    s16 piece;
    quad = data_02143c68;
    layout = data_02143d34;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x1f0080;
    func_020a3bbc(10);
    quad.data[QUAD_DESC_POSITION_Z] = 700;
    for (piece = 0; piece < 3; piece++) {
        s16 layoutIndex = piece * 6;
        quad.data[QUAD_DESC_TEXTURE_X] = layout.data[layoutIndex];
        quad.data[QUAD_DESC_TEXTURE_Y] = layout.data[layoutIndex + 1];
        quad.data[QUAD_DESC_TEXTURE_WIDTH] = layout.data[layoutIndex + 4];
        quad.data[QUAD_DESC_TEXTURE_HEIGHT] = layout.data[layoutIndex + 5];
        quad.data[QUAD_DESC_POSITION_X] = layout.data[layoutIndex + 2];
        quad.data[QUAD_DESC_POSITION_Y] = layout.data[layoutIndex + 3];
        quad.data[QUAD_DESC_DISPLAY_WIDTH] = layout.data[layoutIndex + 4];
        quad.data[QUAD_DESC_DISPLAY_HEIGHT] = layout.data[layoutIndex + 5];
        if (piece == 1) quad.data[QUAD_DESC_DISPLAY_WIDTH] = 180;
        func_021098ac(quad.data);
    }
}
