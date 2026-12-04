/* 10 functions from 0x020A3814 to 0x020A47C8 (main), found by ds-decomp. */
#include "common.h"
extern void *func_0203be10(s32);
extern void func_0210fe1c(void *, u32, char *, s32);
extern void func_02108ffc(void);
extern void func_020a37f0(void *, void *, u32);
extern void func_0210e9e8(void *, s32, u32, void *);
extern void func_0210ea6c(void *, s32, u32, void *);

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_020a3bbc;

extern void **data_0216012c;
extern void func_0203c168(void *);
extern void func_0210c5dc(void *);
extern void func_021098ac(void *);

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkPair_021430cc;

typedef CampNumberResources UnkStruct_020a473c;

extern UnkPair_021430cc data_021430cc[5];
extern u32 data_02155c3c;
extern UnkStruct_020a473c *data_02160130;
extern char data_0214fe18[];
extern char data_0214fe38[];
extern char data_0214fe40[];
extern void *func_0210c594(s32, u32);
extern void *func_02109c60(char *, u32 *);
extern void func_02005e80(char *, const char *, ...);
extern u16 data_021430c8[2];
extern u8 *data_02160204;
extern void func_020a3ce8(s16 *);
extern void func_020a48d0(s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    u32 unk0, unk4, unk8, unkc, unk10, unk14, unk18;
} Fmt_020a3c54;

static inline void draw_quad_020a3d8c(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8) {
    s16 buf[9];
    buf[0] = a0;
    buf[1] = a1;
    buf[2] = a2;
    buf[3] = a3;
    buf[4] = a4;
    buf[5] = a5;
    buf[6] = a6;
    buf[7] = a7;
    buf[8] = a8;
    func_020a3ce8(buf);
}

extern void func_0203be60(void *, u32, u32);
extern void func_021091b4(void);

#pragma push
#pragma optimization_level 3

#pragma push
#pragma optimize 3

#pragma push
#pragma optimization_level 3
#pragma scheduling off
#pragma opt_propagation off

#pragma pop

/* Expand a compact textured quad, selecting explicit draw dimensions when supplied. */
void func_020a3ce8(s16 *quadBody) {
    s16 quad[10];
    quad[UI_QUAD_SOURCE_X] = quadBody[UI_QUAD_BODY_SOURCE_X];
    quad[UI_QUAD_SOURCE_Y] = quadBody[UI_QUAD_BODY_SOURCE_Y];
    quad[UI_QUAD_WIDTH] = quadBody[UI_QUAD_BODY_WIDTH];
    quad[UI_QUAD_HEIGHT] = quadBody[UI_QUAD_BODY_HEIGHT];
    quad[UI_QUAD_X] = quadBody[UI_QUAD_BODY_X];
    quad[UI_QUAD_Y] = quadBody[UI_QUAD_BODY_Y];
    quad[UI_QUAD_Z] = quadBody[UI_QUAD_BODY_Z];
    if ((quadBody[UI_QUAD_BODY_DRAW_WIDTH] != 0 && quadBody[UI_QUAD_BODY_DRAW_WIDTH] != quadBody[UI_QUAD_BODY_WIDTH]) || (quadBody[UI_QUAD_BODY_DRAW_HEIGHT] != 0 && quadBody[UI_QUAD_BODY_DRAW_HEIGHT] != quadBody[UI_QUAD_BODY_HEIGHT])) {
        quad[UI_QUAD_FLAGS] = UI_QUAD_USE_DRAW_SIZE;
        quad[UI_QUAD_TEXTURE_WIDTH] = quadBody[UI_QUAD_BODY_DRAW_WIDTH];
        quad[UI_QUAD_TEXTURE_HEIGHT] = quadBody[UI_QUAD_BODY_DRAW_HEIGHT];
    } else {
        quad[UI_QUAD_FLAGS] = 0;
        quad[UI_QUAD_TEXTURE_WIDTH] = quadBody[UI_QUAD_BODY_WIDTH];
        quad[UI_QUAD_TEXTURE_HEIGHT] = quadBody[UI_QUAD_BODY_HEIGHT];
    }
    func_021098ac(quad);
}

extern void func_020a46cc(s16, s16, s16, s16, s16, s16, s16);
void func_020a3d8c(u8 *arg0, u8 *arg1) {
    s16 arr[2];
    s32 i;
    s32 v34, hp, maxHp, mp, maxMp, gauge;
    s16 w;
    u16 icon;

    if (arg1 == NULL) {
        return;
    }

    *(volatile u32 *)0x04000444 = 0;
    {
        s32 x = *(s16 *)(arg0 + 0x18) << 12;
        s32 z = *(s16 *)(arg0 + 0x1c) << 12;
        s32 y = *(s16 *)(arg0 + 0x1a) << 12;
        *(volatile u32 *)0x04000470 = x;
        *(volatile u32 *)0x04000470 = y;
        *(volatile u32 *)0x04000470 = z;
    }

    if (*(s32 *)(arg0 + 0x20) == 0) {
        func_020a3bbc(*(s32 *)(arg0 + 0xc));
    } else if (*(s32 *)(arg0 + 0x20) == 1) {
        func_020a3bbc(*(s32 *)(arg0 + 0x10));
    }

    draw_quad_020a3d8c(0, 0, 2, 2, 0, 0, 1, 2, 2);
    draw_quad_020a3d8c(0x1e, 0, 2, 2, 0x4e, 0, 1, 2, 2);
    draw_quad_020a3d8c(0, 0x1e, 2, 2, 0, 0x1d, 1, 2, 2);
    draw_quad_020a3d8c(0x1e, 0x1e, 2, 2, 0x4e, 0x1d, 1, 2, 2);
    draw_quad_020a3d8c(3, 0, 1, 1, 0, 2, 1, 2, 0x1b);
    draw_quad_020a3d8c(3, 0, 1, 1, 0x4e, 2, 1, 2, 0x1b);
    draw_quad_020a3d8c(3, 0, 1, 1, 2, 0, 1, 0x4c, 0x1f);

    func_020a3bbc(*(s32 *)(arg0 + 4));
    draw_quad_020a3d8c(0xa, 0, 1, 1, 2, 2, 3, 0x2a, 1);
    draw_quad_020a3d8c(0xa, 0, 1, 1, 2, 0x16, 3, 0x2a, 1);
    draw_quad_020a3d8c(0xa, 0, 1, 1, 2, 2, 3, 1, 0x15);
    draw_quad_020a3d8c(0xa, 0, 1, 1, 0x2b, 2, 3, 1, 0x15);
    draw_quad_020a3d8c(4, 7, 1, 1, 3, 3, 2, 0x28, 0x13);

    func_020a3c54(*(s32 *)(arg0 + 4));
    arr[0] = data_021430c8[0];
    arr[1] = data_021430c8[1];
    for (i = 0; i < 2; i++) {
        draw_quad_020a3d8c(0, 0xb, 1, 4, 0x2d, arr[i], 2, 0, 0);
        draw_quad_020a3d8c(1, 0xb, 1, 4, 0x2e, arr[i], 2, 0x1f, 4);
        draw_quad_020a3d8c(0, 0xb, 1, 4, 0x4d, arr[i], 2, 0, 0);
    }

    if (data_02160204[0x11c] == 1) {
        s32 flag = 0;
        s8 v;
        func_020a3bbc(0);
        v = *(s8 *)(arg0 + 0x28);
        if (v != 0 && (v % 6) > 2) {
            flag = 1;
        }
        if (flag == 0) {
            for (i = 0; i < 25; i++) {
                func_020a46cc(0, 7, 4, 4, (s16)(i * 3 + 2), 25, 2);
            }
        } else {
            for (i = 0; i < 25; i++) {
                func_020a46cc(8, 7, 4, 4, (s16)(i * 3 + 2), 25, 2);
            }
        }
    }

    func_020a3bbc(*(s32 *)(arg0 + 4));
    draw_quad_020a3d8c(1, 0, 9, 7, 2, 0x10, 4, 0, 0);
    draw_quad_020a3d8c(0xa, 0, 0xb, 6, 0x2d, 3, 2, 0, 0);
    draw_quad_020a3d8c(0x15, 0, 0xb, 5, 0x2d, 0xe, 2, 0, 0);

    func_020a3bbc(*(s32 *)(arg0 + 0));
    draw_quad_020a3d8c(2, 1, 0x28, 0x13, 3, 3, 3, 0, 0);

    if (*(s16 *)(arg1 + 0xbc) != 0) {
        func_020a3bbc(*(s32 *)(arg0 + 8));
        *(volatile u32 *)0x040004a4 = 0x1480c0;
        draw_quad_020a3d8c(0, 5, 1, 1, 3, 3, 4, 0x28, 0x13);
        *(volatile u32 *)0x040004a4 = 0x1f0080;
    }

    v34 = *(s16 *)(arg1 + 0x34);
    hp = *(s32 *)(arg1 + 4);
    maxHp = *(s32 *)(arg1 + 8);
    mp = *(s16 *)(arg1 + 0xc);
    maxMp = *(s16 *)(arg1 + 0xe);
    gauge = *(s16 *)(arg1 + 0x5a);

    func_020a3bbc(*(s32 *)(arg0 + 8));
    if (hp != 0) {
        w = (hp * 31) / maxHp;
    } else {
        w = 0;
    }
    if (w != 0) {
        draw_quad_020a3d8c(0, 1, 0x1f, 2, 0x2e, 9, 3, w, 2);
    } else if (hp != 0) {
        draw_quad_020a3d8c(0, 1, 0x1f, 2, 0x2e, 9, 3, 1, 2);
    }

    if (mp != 0) {
        w = (mp * 31) / maxMp;
    } else {
        w = 0;
    }
    if (w != 0) {
        draw_quad_020a3d8c(4, 3, 2, 2, 0x2e, 0x14, 3, w, 2);
    } else if (mp != 0) {
        draw_quad_020a3d8c(4, 3, 2, 2, 0x2e, 0x14, 3, 1, 2);
    }

    if (data_02160204[0x11c] == 1) {
        s32 k;
        s32 cnt;
        if (gauge >= 100) {
            gauge = 100;
        }
        cnt = (gauge * 25) / 100;
        func_020a3bbc(*(s32 *)(arg0 + 8));
        for (k = 0; k < 25; k++) {
            if (k < cnt) {
                draw_quad_020a3d8c(0, 3, 2, 2, (s16)((k + 1) * 3), 0x1a, 4, 2, 2);
            }
        }
    }

    func_020a3bbc(3);
    func_020a48d0(v34, 2, 0x10, 0x10, 4, 5, 0);
    func_020a48d0(hp, 4, 0x48, 2, 2, 5, 0);
    func_020a48d0(mp, 3, 0x48, 0xd, 2, 5, 0);

    icon = *(u16 *)(*(u8 **)(arg1 + 0xa0) + 2);
    if (icon != 0) {
        func_020a3bbc(icon);
        draw_quad_020a3d8c(0, 0, 0xc, 0xc, 2, 2, 4, 0xc, 0xc);
    }

    *(volatile u32 *)0x04000448 = 1;
}

/* Draw a textured rectangle at the supplied screen position with its original dimensions. */
void func_020a46cc(s16 textureX, s16 textureY, s16 width, s16 height, s16 x, s16 y, s16 z) {
    BattleUiSpriteQuad quad;
    quad = *(BattleUiSpriteQuad *)data_021430cc;
    quad.textureX = textureX;
    quad.textureY = textureY;
    quad.textureWidth = width;
    quad.textureHeight = height;
    quad.x = x;
    quad.y = y;
    quad.z = z;
    quad.width = width;
    quad.height = height;
    func_021098ac(&quad);
}

void func_020a473c(void) {
    /* Load the camp menu's digit texture and palette into a zeroed resource block. */
    u32 paletteSize;
    char palettePath[0x1c];
    CampNumberResources *resources = func_0210c594(CAMP_NUMBER_RESOURCE_ALLOCATION_SIZE, data_02155c3c);
    data_02160130 = resources;
    data_02160130->textureData = func_02109c60(data_0214fe18, &resources->textureSize);
    func_02005e80(palettePath, data_0214fe38, data_0214fe40, 1);
    data_02160130->paletteData = func_02109c60(palettePath, &paletteSize);
    data_02160130->paletteSize = paletteSize;
}

