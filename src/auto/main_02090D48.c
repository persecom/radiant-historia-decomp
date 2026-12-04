/* 5 functions from 0x02090D48 to 0x02091CD8 (main), found by ds-decomp. */
#include "common.h"
#include "textured_quad.h"
#include "quad_renderer.h"

typedef struct {
    u16 unk[10];
} Unk20;

typedef struct {
    s16 f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
} Unk20s;

extern const Unk20 data_02140f54;
extern const Unk20 data_02140f68;
extern const Unk20 data_02141120;
extern const Unk20 data_02140fb8;

extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern const Unk20 data_02140fa4, data_02140f90;
extern u8 *data_0216010c;
extern void func_02092814(s32, s32, s16, s16, s16, s16, s16);
extern void func_0209250c(s16, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16);
extern void func_020895a0(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_0208dc14(s16, s16, s16, s16, s32);
extern void func_020a30c4(u16);
extern void func_020a8810(void *, s32);
extern void func_020a994c(void *);
extern s32 func_02085110(u8);
extern u8 *func_02021f10(s32);
void func_02090d48(s32 separatorKind,s16 x,s16 y,s16 leftWidth,s16 rightWidth,s16 depth) {
/* Draw a capped horizontal strip with an optional separator between its two spans. */
Unk20 quad=data_02140fb8;
s32 separatorWidth=0;
func_020a3bbc(0x40);
((s16 *)quad.unk)[QUAD_Z]=depth;
((s16 *)quad.unk)[QUAD_SOURCE_Y]=((s16 *)quad.unk)[QUAD_SOURCE_X]=0;
((s16 *)quad.unk)[QUAD_WIDTH]=2;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=2;
((s16 *)quad.unk)[QUAD_X]=x;
((s16 *)quad.unk)[QUAD_Y]=y;
func_021098ac(&quad);
s32 bodyX=x+2;
((s16 *)quad.unk)[QUAD_SOURCE_X]=1;
((s16 *)quad.unk)[QUAD_SOURCE_Y]=0;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=2;
((s16 *)quad.unk)[QUAD_X]=bodyX;
((s16 *)quad.unk)[QUAD_Y]=y;
((s16 *)quad.unk)[QUAD_WIDTH]=leftWidth;
func_021098ac(&quad);
if(separatorKind==1) {
((s16 *)quad.unk)[QUAD_SOURCE_Y]=0;
separatorWidth=7;
((s16 *)quad.unk)[QUAD_SOURCE_X]=4;
((s16 *)quad.unk)[QUAD_WIDTH]=separatorWidth;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=separatorWidth;
((s16 *)quad.unk)[QUAD_X]=bodyX+leftWidth;
((s16 *)quad.unk)[QUAD_Y]=y;
func_021098ac(&quad);
} else if(separatorKind==2) {
((s16 *)quad.unk)[QUAD_SOURCE_Y]=0;
separatorWidth=5;
((s16 *)quad.unk)[QUAD_SOURCE_X]=11;
((s16 *)quad.unk)[QUAD_WIDTH]=separatorWidth;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=separatorWidth;
((s16 *)quad.unk)[QUAD_X]=bodyX+leftWidth;
((s16 *)quad.unk)[QUAD_Y]=y;
func_021098ac(&quad);
}
s32 rightX=separatorWidth+(bodyX+leftWidth);
((s16 *)quad.unk)[QUAD_SOURCE_X]=1;
((s16 *)quad.unk)[QUAD_SOURCE_Y]=0;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=2;
((s16 *)quad.unk)[QUAD_X]=rightX;
((s16 *)quad.unk)[QUAD_Y]=y;
((s16 *)quad.unk)[QUAD_WIDTH]=rightWidth;
func_021098ac(&quad);
((s16 *)quad.unk)[QUAD_SOURCE_X]=2;
((s16 *)quad.unk)[QUAD_SOURCE_Y]=0;
((s16 *)quad.unk)[QUAD_WIDTH]=2;
((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=2;
((s16 *)quad.unk)[QUAD_X]=rightWidth+rightX;
((s16 *)quad.unk)[QUAD_Y]=y;
func_021098ac(&quad);
}

void func_020a3bbc(s32);
void func_020922f8(s32, s32, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s16);
void func_02090ea8(s16 x, s16 y, s16 z) {
    struct S50 { u8 pad[0x50]; };
    struct UnkP {
        u8 pad[0x38];
        u16 unk38;
        u16 unk3a;
        u16 unk3c[3];
    };
    struct UnkG {
        u8 pad[0x539c];
        s16 unk539c;
    };
    Unk20 a = data_02140fa4;
    Unk20 b = data_02140f90;
    u8 *g = data_0216010c;
    struct UnkP *p = (struct UnkP *)func_02021f10(func_02085110(g[0x50dc]));
    s32 i;

    func_02092814(6, 0, x, y, 180, 128, z);
    func_02092814(30, 1, (s16)(x + 3), (s16)(y + 0x16), 173, 41, (s16)(z + 1));
    func_02092814(30, 1, (s16)(x + 3), (s16)(y + 0x40), 173, 62, (s16)(z + 1));
    func_020a8810(*(void **)(data_0216010c + 0x70), 0x16);
    func_020895a0(0, (x + 0x22) << 12, (y + 5) << 12, 0x5a, 4, (u16)(func_02085110(data_0216010c[0x50dc]) + 1), 0, 0, 0);

    if (!(((struct UnkG *)data_0216010c)->unk539c & 4)) {
        ((struct UnkG *)data_0216010c)->unk539c &= ~1;
    }

    if (g[0x50dd] == 0) {
        func_0209250c(0x30, 1, (s16)(x + 0x1a), (s16)(y + 0x18), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
        func_020a8810(*(void **)(data_0216010c + 0xc0), 0x13);
        if (p->unk38 != 0) {
            ((struct UnkG *)data_0216010c)->unk539c |= 1;
        }
    } else {
        func_0209250c(0x2f, 1, (s16)(x + 0x1a), (s16)(y + 0x18), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
        func_020a8810(*(void **)(data_0216010c + 0xc0), 0x14);
    }
    func_0208dc14(1, (s16)(x + 6), (s16)(y + 0x18), (s16)(z + 2), 0);
    if (p->unk38 != 0) {
        func_020895a0(1, (x + 0x32) << 12, (y + 0x1a) << 12, 0x5a, 0, p->unk38, 0, 0, 0);
        ((s16 *)b.unk)[5] = x + 0x1c;
        ((s16 *)b.unk)[6] = y + 0x19;
        ((s16 *)b.unk)[7] = z + 3;
        func_020a30c4(p->unk38);
        func_021098ac(&b);
    } else {
        func_020a994c(data_0216010c + 0xc4);
    }

    if (g[0x50dd] == 1) {
        func_0209250c(0x30, 1, (s16)(x + 0x1a), (s16)(y + 0x2c), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
        func_020a8810(*(void **)(data_0216010c + 0x110), 0x13);
        if (p->unk3a != 0) {
            ((struct UnkG *)data_0216010c)->unk539c |= 1;
        }
    } else {
        func_0209250c(0x2f, 1, (s16)(x + 0x1a), (s16)(y + 0x2c), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
        func_020a8810(*(void **)(data_0216010c + 0x110), 0x14);
    }
    func_0208dc14(2, (s16)(x + 6), (s16)(y + 0x2c), (s16)(z + 2), 0);
    if (p->unk3a != 0) {
        func_020895a0(2, (x + 0x32) << 12, (y + 0x2e) << 12, 0x5a, 0, p->unk3a, 0, 0, 0);
        ((s16 *)b.unk)[5] = x + 0x1c;
        ((s16 *)b.unk)[6] = y + 0x2d;
        ((s16 *)b.unk)[7] = z + 3;
        func_020a30c4(p->unk3a);
        func_021098ac(&b);
    } else {
        func_020a994c(data_0216010c + 0x114);
    }

    for (i = 0; i < 3; i++) {
        if (g[0x50dd] == i + 2) {
            func_0209250c(0x30, 1, (s16)(x + 0x1a), (s16)(y + 0x42 + i * 0x14), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
            func_020a8810(*(void **)(&((struct S50 *)data_0216010c)[i].pad[0x160]), 0x13);
            if (p->unk3c[i] != 0) {
                ((struct UnkG *)data_0216010c)->unk539c |= 1;
            }
        } else {
            func_0209250c(0x2f, 1, (s16)(x + 0x1a), (s16)(y + 0x42 + i * 0x14), 155, 19, 8, 16, 4, 2, 4, 4, (s16)(z + 2));
            func_020a8810(*(void **)(&((struct S50 *)data_0216010c)[i].pad[0x160]), 0x14);
        }
        if (p->unk3c[i] != 0) {
            func_020895a0((u16)(i + 3), (x + 0x32) << 12, (y + 0x44 + i * 0x14) << 12, 0x5a, 0, p->unk3c[i], 0, 0, 0);
            ((s16 *)b.unk)[5] = x + 0x1c;
            ((s16 *)b.unk)[6] = y + 0x44 + i * 0x14;
            ((s16 *)b.unk)[7] = z + 3;
            func_020a30c4(p->unk3c[i]);
            func_021098ac(&b);
        } else {
            func_020a994c(&((struct S50 *)(data_0216010c + 0x74))[i + 3]);
        }
        func_0208dc14(3, (s16)(x + 6), (s16)(y + 0x42 + i * 0x14), (s16)(z + 2), 0);
    }

    if ((*(s16 *)(data_0216010c + 0x534e) & 2) || (*(s16 *)(data_0216010c + 0x534e) & 4)) {
        func_020a3bbc(0x38);
        *(s16 *)(data_0216010c + 0x534e) &= ~4;
    } else {
        func_020a3bbc(0x37);
    }
    ((s16 *)a.unk)[1] = 0;
    ((s16 *)a.unk)[2] = 0;
    ((s16 *)a.unk)[5] = x + 0xa;
    ((s16 *)a.unk)[6] = y + 4;
    ((s16 *)a.unk)[7] = z + 1;
    func_021098ac(&a);

    if ((*(s16 *)(data_0216010c + 0x531a) & 2) || (*(s16 *)(data_0216010c + 0x531a) & 4)) {
        func_020a3bbc(0x38);
        *(s16 *)(data_0216010c + 0x531a) &= ~4;
    } else {
        func_020a3bbc(0x37);
    }
    ((s16 *)a.unk)[1] = 0x10;
    ((s16 *)a.unk)[2] = 0;
    ((s16 *)a.unk)[5] = x + 0x57;
    ((s16 *)a.unk)[6] = y + 4;
    ((s16 *)a.unk)[7] = z + 1;
    func_021098ac(&a);

    func_020922f8(8, 0, (s16)(x + 0x1a), (s16)(y + 4), 0x3c, 0xf, 8, 0xe, 4, 4, 4, 4, (s16)(z + 1));
}

/* Draw a textured frame with stretched edges and an optional separately sliced center. */
void func_02091814(s16 mode, s16 x, s16 y, s16 width, s16 height, s16 sourceWidth, s16 sourceHeight, s16 z, s16 borderWidth, s16 centerSourceWidth, s16 borderHeight, s16 centerSourceY) {
    Unk20 quad = data_02140f68;
    s16 edge;
    s16 interiorX;

    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x000C00C0;
    func_020a3bbc(0x4d);
    ((s16 *)quad.unk)[QUAD_Z] = z;

    for (edge = 0; edge < 2; edge++) {
        ((s16 *)quad.unk)[QUAD_SOURCE_X] = 0x12;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = edge * (sourceHeight - borderWidth);
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = ((s16 *)quad.unk)[QUAD_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = ((s16 *)quad.unk)[QUAD_HEIGHT] = borderHeight;
        ((s16 *)quad.unk)[QUAD_X] = x;
        ((s16 *)quad.unk)[QUAD_Y] = y + edge * (height - borderHeight);
        func_021098ac(&quad);

        ((s16 *)quad.unk)[QUAD_SOURCE_X] = sourceWidth + 0x12 - borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = edge * (sourceHeight - borderWidth);
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = ((s16 *)quad.unk)[QUAD_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = ((s16 *)quad.unk)[QUAD_HEIGHT] = borderHeight;
        ((s16 *)quad.unk)[QUAD_X] = x + width - borderWidth;
        ((s16 *)quad.unk)[QUAD_Y] = y + edge * (height - borderHeight);
        func_021098ac(&quad);

        ((s16 *)quad.unk)[QUAD_SOURCE_X] = edge * (sourceWidth - borderWidth) + 0x12;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = centerSourceY;
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = borderHeight;
        ((s16 *)quad.unk)[QUAD_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_HEIGHT] = height - borderHeight * 2;
        ((s16 *)quad.unk)[QUAD_X] = x + edge * (width - borderWidth);
        ((s16 *)quad.unk)[QUAD_Y] = y + borderHeight;
        func_021098ac(&quad);
    }

    interiorX = x + borderWidth;
    if (mode == 0) {
        ((s16 *)quad.unk)[QUAD_SOURCE_X] = borderWidth + 0x12;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = 0;
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = centerSourceWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = sourceHeight;
        ((s16 *)quad.unk)[QUAD_X] = interiorX;
        ((s16 *)quad.unk)[QUAD_Y] = y;
        ((s16 *)quad.unk)[QUAD_WIDTH] = width - borderWidth * 2;
        ((s16 *)quad.unk)[QUAD_HEIGHT] = height;
        func_021098ac(&quad);
    } else {
        ((s16 *)quad.unk)[QUAD_SOURCE_X] = centerSourceWidth + 0x12;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = 0;
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = borderHeight;
        ((s16 *)quad.unk)[QUAD_X] = interiorX;
        ((s16 *)quad.unk)[QUAD_Y] = y;
        ((s16 *)quad.unk)[QUAD_WIDTH] = width - borderWidth * 2;
        ((s16 *)quad.unk)[QUAD_HEIGHT] = borderHeight;
        func_021098ac(&quad);

        if (width > borderWidth * 2 && height > borderHeight * 2) {
            ((s16 *)quad.unk)[QUAD_SOURCE_X] = centerSourceWidth + 0x12;
            ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = centerSourceWidth;
            ((s16 *)quad.unk)[QUAD_SOURCE_Y] = ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = centerSourceY;
            ((s16 *)quad.unk)[QUAD_X] = interiorX;
            ((s16 *)quad.unk)[QUAD_Y] = y + borderHeight;
            ((s16 *)quad.unk)[QUAD_WIDTH] = width - borderWidth * 2;
            ((s16 *)quad.unk)[QUAD_HEIGHT] = height - borderHeight * 2;
            func_021098ac(&quad);
        }

        ((s16 *)quad.unk)[QUAD_SOURCE_X] = centerSourceWidth + 0x12;
        ((s16 *)quad.unk)[QUAD_SOURCE_Y] = sourceHeight - borderHeight;
        ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH] = borderWidth;
        ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT] = borderHeight;
        ((s16 *)quad.unk)[QUAD_X] = interiorX;
        ((s16 *)quad.unk)[QUAD_Y] = y + height - borderHeight;
        ((s16 *)quad.unk)[QUAD_WIDTH] = width - borderWidth * 2;
        ((s16 *)quad.unk)[QUAD_HEIGHT] = borderHeight;
        func_021098ac(&quad);
    }

    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = 0x001F00C0;
}

/* Draw four mirrored corner decorations at the bounds of a rectangular UI region. */
void func_02091b38(s32 kind, s16 x, s16 y, s16 horizontalSpan, s16 verticalSpan, s16 depth) {
 Unk20 quad = data_02141120;
 s16 cornerWidth, cornerHeight;
 func_020a3bbc(0x4d);
 ((s16 *)quad.unk)[QUAD_Z]=depth;
 if(kind == 1) { ((s16 *)quad.unk)[QUAD_SOURCE_X]=18; cornerHeight=8; ((s16 *)quad.unk)[QUAD_SOURCE_Y]=cornerHeight; cornerWidth=7; }
 else { cornerWidth=17; cornerHeight=11; ((s16 *)quad.unk)[QUAD_SOURCE_X]=((s16 *)quad.unk)[QUAD_SOURCE_Y]=0; }
 ((s16 *)quad.unk)[QUAD_X]=x; ((s16 *)quad.unk)[QUAD_Y]=y;
 ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT]=cornerHeight; ((s16 *)quad.unk)[QUAD_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_HEIGHT]=cornerHeight;
 func_021098ac(&quad);
 ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT]=-cornerHeight; ((s16 *)quad.unk)[QUAD_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_HEIGHT]=cornerHeight; ((s16 *)quad.unk)[QUAD_X]=x; ((s16 *)quad.unk)[QUAD_Y]=y+verticalSpan;
 func_021098ac(&quad);
 ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=-cornerWidth; ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT]=cornerHeight; ((s16 *)quad.unk)[QUAD_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_HEIGHT]=cornerHeight; ((s16 *)quad.unk)[QUAD_X]=x+horizontalSpan; ((s16 *)quad.unk)[QUAD_Y]=y;
 func_021098ac(&quad);
 ((s16 *)quad.unk)[QUAD_SOURCE_WIDTH]=-cornerWidth; ((s16 *)quad.unk)[QUAD_SOURCE_HEIGHT]=-cornerHeight; ((s16 *)quad.unk)[QUAD_WIDTH]=cornerWidth; ((s16 *)quad.unk)[QUAD_HEIGHT]=cornerHeight; ((s16 *)quad.unk)[QUAD_X]=x+horizontalSpan; ((s16 *)quad.unk)[QUAD_Y]=y+verticalSpan;
 func_021098ac(&quad);
}

/* Draw an atlas ornament and its vertically mirrored lower half at the supplied position. */
void func_02091c54(u16 x, u16 y, u16 depth) {
    Unk20 quad = data_02140f54;
    func_020a3bbc(UI_MIRRORED_PAIR_TEXTURE);
    quad.unk[QUAD_Z] = depth;
    quad.unk[QUAD_X] = x;
    quad.unk[QUAD_Y] = y;
    func_021098ac(&quad);
    *(s16 *)&quad.unk[QUAD_SOURCE_HEIGHT] = -UI_MIRRORED_PAIR_HEIGHT;
    quad.unk[QUAD_X] = x;
    quad.unk[QUAD_Y] = y + UI_MIRRORED_PAIR_HEIGHT;
    func_021098ac(&quad);
}
