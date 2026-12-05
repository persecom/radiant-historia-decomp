/* 20 functions from 0x021231B0 to 0x021241A4 (main), found by ds-decomp. */
#include "common.h"
#include "joint_matrix_commands.h"
extern s32 data_02171264[], data_02171268[], data_0217126c[];
extern void func_02008e38(const void *, void *, u32);
static inline void ScalePair_02123da4(s32 scale, u32 *a, u32 *b) {
 s32 x=((s64)scale*(s32)*a)>>12;
 s32 y=((s64)scale*(s32)*b)>>12;
 *a=x;*b=y;
}
extern u8 *data_02170460;
extern s32 data_02171270[],data_02171274[],data_02171278[];

typedef struct { s32 x, y, z; } Vec_02123a6c;
static inline void mul_02123a6c(Vec_02123a6c *a, Vec_02123a6c *b, Vec_02123a6c *v) {
s32 x=((s64)a->x*b->x)>>12;
s32 y=((s64)a->y*b->y)>>12;
s32 z=((s64)a->z*b->z)>>12;
v->x=x;v->y=y;v->z=z;
}

extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_021205ec(s32, void *, s32);
static inline void G3dGeTranslate_02123a6c(s32 x, s32 y, s32 z) {
    s32 v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    func_021205ec(0x1c, v, 3);
}
extern void (*data_021560f0[8])(s32 *, u8 *);
/* Sample a node's visibility bit after clamping the animation's fixed-point frame. */
void func_021231b0(u32 *visibility, u8 *animation, u32 nodeIndex) {
    u8 *resource = *(u8 **)(animation + 8);
    s32 frame = *(s32 *)(animation + 0);
    s32 frameLimit = *(u16 *)(resource + 4) << 12;
    u32 bit;
    if (frame >= frameLimit) {
        frame = frameLimit - 1;
    } else if (frame < 0) {
        frame = 0;
    }
    bit = (frame >> 12) * *(u16 *)(resource + 6) + nodeIndex;
    *visibility = *(u32 *)(resource + 0xc + (bit >> 5) * 4) & (1 << (bit & 0x1f));
}

void func_02123204(u8 *result) {
    /* Apply a joint's rotation and translation, then its nonidentity scale. */
    u32 flags = *(u32 *)result;
    if (!(flags & JOINT_TRANSLATION_ZERO)) {
        if (!(flags & JOINT_ROTATION_IDENTITY)) {
            func_021205ec(JOINT_MTX_MULT_4X3, result + JOINT_RESULT_ROTATION, 0xc);
        } else {
            func_021205ec(JOINT_MTX_TRANSLATE, result + JOINT_RESULT_TRANSLATION, 3);
        }
    } else if (!(flags & JOINT_ROTATION_IDENTITY)) {
        func_021205ec(JOINT_MTX_MULT_3X3, result + JOINT_RESULT_ROTATION, 9);
    }
    if (!(*(u32 *)result & JOINT_SCALE_ONE)) {
        func_021205ec(JOINT_MTX_SCALE, result + JOINT_RESULT_SCALE, 3);
    }
}

/* Copy the node scale or mark it as unit scale, with no scale compensation. */
void func_02123278(u32 *result, u32 *scale, s32 unusedNode, u32 nodeFlags) {
    if ((nodeFlags & JOINT_NODE_SCALE_ONE) == 0) {
        u32 x = scale[0];
        u32 y = scale[1];
        u32 z = scale[2];
        result[1] = x;
        result[1] = x;
        result[2] = y;
        result[3] = z;
    } else {
        result[0] |= JOINT_SCALE_ONE;
    }
    result[0] |= JOINT_SCALE_EX0_ONE | JOINT_SCALE_EX1_ONE;
}

/* Emit the joint transform, applying scale compensation before rotation when requested. */
void func_021232b4(u8 *result) {
    u32 flags = *(u32 *)result;
    s32 translationPending = 0;
    if (!(flags & JOINT_TRANSLATION_ZERO)) {
        translationPending = 1;
    }
    if ((flags & JOINT_SCALE_COMPENSATION) && !(flags & JOINT_SCALE_EX0_ONE)) {
        if (translationPending) {
            func_021205ec(JOINT_MTX_TRANSLATE, result + JOINT_RESULT_TRANSLATION, 3);
            translationPending = 0;
        }
        func_021205ec(JOINT_MTX_SCALE, result + JOINT_RESULT_SCALE_EX0, 3);
    }
    if (!(*(u32 *)result & JOINT_ROTATION_IDENTITY)) {
        if (translationPending) {
            func_021205ec(JOINT_MTX_MULT_4X3, result + JOINT_RESULT_ROTATION, 0xc);
        } else {
            func_021205ec(JOINT_MTX_MULT_3X3, result + JOINT_RESULT_ROTATION, 9);
        }
    } else if (translationPending) {
        func_021205ec(JOINT_MTX_TRANSLATE, result + JOINT_RESULT_TRANSLATION, 3);
    }
    if (!(*(u32 *)result & JOINT_SCALE_ONE)) {
        func_021205ec(JOINT_MTX_SCALE, result + JOINT_RESULT_SCALE, 3);
    }
}
