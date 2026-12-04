/* 15 functions from 0x020C0284 to 0x020C11F4 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
    s16 unk[10];
} Unk20;

static inline void SetRect_020c0660(Unk20 *p, s16 x, s16 y, s16 w, s16 h, s16 dw, s16 dh) {
p->unk[1]=x;p->unk[2]=y;p->unk[3]=w;p->unk[4]=h;p->unk[8]=dw;p->unk[9]=dh;
}
extern const Unk20 data_02143dcc;
extern const Unk20 data_02143e30;
extern const Unk20 data_02143df4;
extern const Unk20 data_02143e1c;
typedef struct {
    s32 data[16];
} Unk64;
extern const Unk64 data_02143e4c;
typedef struct {
    s32 data[286];
} Unk1144;
extern const Unk1144 data_02143e8c;
s32 _s32_div_f(s32,s32);
extern u8 *data_02160a6c;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *data_02160218;
extern void *func_0210c594(u32, u32);
extern s32 func_020dd9b4(void *, u32 *);
extern s32 func_02117d80();
extern s32 func_020dddfc(void *, void *, s32);
extern void func_020020f8(void *, void *, void *);
extern void update_field_objects(void);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
/* Draw a right-aligned decimal battle value with size growth and a value-dependent texture band. */
void func_020c0284(s32 x, s32 y, s32 depthOffset, s32 value, s16 sizeStep) {
    s32 divisor;
    s16 digitIndex, width, height;
    s32 growth;
    Unk20 quad = data_02143df4;
    *(volatile u32 *)0x40004a4 = 0x1f0080;
    if (value <= 6) {
        func_020a3bbc(BATTLE_NUMBER_TEXTURE_0);
    } else if (value <= 12) {
        func_020a3bbc(BATTLE_NUMBER_TEXTURE_1);
    } else if (value <= 18) {
        func_020a3bbc(BATTLE_NUMBER_TEXTURE_2);
    } else if (value <= 24) {
        func_020a3bbc(BATTLE_NUMBER_TEXTURE_3);
    } else {
        func_020a3bbc(BATTLE_NUMBER_TEXTURE_4);
    }
    quad.unk[UI_QUAD_SOURCE_X] = 0;
    quad.unk[UI_QUAD_SOURCE_Y] = 0;
    growth = sizeStep * BATTLE_NUMBER_GROWTH_STEP;
    width = BATTLE_NUMBER_GLYPH_WIDTH + growth;
    height = BATTLE_NUMBER_GLYPH_HEIGHT + growth;
    if (sizeStep == 0) {
        quad.unk[UI_QUAD_WIDTH] = width;
        quad.unk[UI_QUAD_HEIGHT] = height;
    } else {
        quad.unk[UI_QUAD_WIDTH] = BATTLE_NUMBER_GLYPH_WIDTH;
        quad.unk[UI_QUAD_HEIGHT] = BATTLE_NUMBER_GLYPH_HEIGHT;
    }
    quad.unk[UI_QUAD_Z] = depthOffset + BATTLE_NUMBER_DEPTH_BASE;
    quad.unk[UI_QUAD_TEXTURE_WIDTH] = width;
    quad.unk[UI_QUAD_TEXTURE_HEIGHT] = height;
    divisor = 1;
    digitIndex = 0;
    do {
        s16 digit;
        if (divisor == 1) {
            digit = value % 10;
        } else {
            digit = (value / divisor) % 10;
        }
        quad.unk[UI_QUAD_SOURCE_X] = digit * BATTLE_NUMBER_GLYPH_WIDTH;
        quad.unk[UI_QUAD_X] = x - digitIndex * width - ((s16)growth >> 1);
        quad.unk[UI_QUAD_Y] = y - ((s16)growth >> 1);
        func_021098ac(&quad);
        digitIndex++;
        divisor = (s16)divisor * (s16)10;
        if (value < divisor) {
            divisor = -1;
        }
    } while (divisor > 0);
}

/* Draw the ratio meter frame and current-value fill when visible. */
void func_020c0454(u8 *owner, s32 visible) {
    Unk20 quad = data_02143e1c;
    s32 percent;
    s32 width;
    if (!visible) return;
    percent = _s32_div_f(*(s32 *)(*(u8 **)(owner + RATIO_BAR_RECORD) + RATIO_BAR_CURRENT) * 100, *(s32 *)(*(u8 **)(owner + RATIO_BAR_RECORD) + RATIO_BAR_MAXIMUM));
    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_020a3bbc(RATIO_BAR_TEXTURE);
    quad.unk[UI_QUAD_SOURCE_X] = 0; quad.unk[UI_QUAD_SOURCE_Y] = 0; quad.unk[UI_QUAD_WIDTH] = 0xc2; quad.unk[UI_QUAD_HEIGHT] = 5;
    quad.unk[UI_QUAD_TEXTURE_WIDTH] = 0xc2; quad.unk[UI_QUAD_TEXTURE_HEIGHT] = 5; quad.unk[UI_QUAD_X] = 4; quad.unk[UI_QUAD_Y] = 0xb7;
    func_021098ac(&quad);
    if (*(s32 *)(*(u8 **)(owner + RATIO_BAR_RECORD) + RATIO_BAR_CURRENT) <= 0) return;
    quad.unk[UI_QUAD_Z]++;
    width = percent * RATIO_BAR_FILL_WIDTH / 100;
    quad.unk[UI_QUAD_SOURCE_X] = 0; quad.unk[UI_QUAD_SOURCE_Y] = 5; quad.unk[UI_QUAD_WIDTH] = width; quad.unk[UI_QUAD_HEIGHT] = 3;
    quad.unk[UI_QUAD_TEXTURE_WIDTH] = width; quad.unk[UI_QUAD_TEXTURE_HEIGHT] = 3; quad.unk[UI_QUAD_X] = 5; quad.unk[UI_QUAD_Y] = 0xb8;
    func_021098ac(&quad);
}

/* Draw a marker above each battle actor whose marker flag is set. */
void func_020c0588(void) {
    Unk20 markerQuad = data_02143dcc;
    *(volatile u32 *)0x040004a4 = 0x001f00c0;
    func_020a3bbc(BATTLE_MARKER_TEXTURE);
    markerQuad.unk[UI_QUAD_SOURCE_X] = 0;
    markerQuad.unk[UI_QUAD_SOURCE_Y] = 0;
    markerQuad.unk[UI_QUAD_WIDTH] = BATTLE_MARKER_SIZE;
    markerQuad.unk[UI_QUAD_HEIGHT] = BATTLE_MARKER_SIZE;
    markerQuad.unk[UI_QUAD_TEXTURE_WIDTH] = BATTLE_MARKER_SIZE;
    markerQuad.unk[UI_QUAD_TEXTURE_HEIGHT] = BATTLE_MARKER_SIZE;
    {
        u8 *actor = *(u8 **)((u8 *)data_02160a6c + BATTLE_SCENE_ACTORS_70);
        while (actor != NULL) {
            if (*(u32 *)(actor + BATTLE_ACTOR_FLAGS) & BATTLE_ACTOR_SHOW_MARKER) {
                u8 *markerOffset = *(u8 **)(actor + BATTLE_ACTOR_MARKER_OFFSET);
                markerQuad.unk[UI_QUAD_X] = *(u32 *)(actor + BATTLE_ACTOR_SCREEN_X) - BATTLE_MARKER_HALF_WIDTH;
                markerQuad.unk[UI_QUAD_Y] = *(u32 *)(actor + BATTLE_ACTOR_SCREEN_Y) - *(u32 *)(markerOffset + BATTLE_MARKER_OFFSET_Y) - BATTLE_MARKER_SIZE;
                func_021098ac(&markerQuad);
            }
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
        }
    }
}

#pragma push
#pragma opt_propagation off
