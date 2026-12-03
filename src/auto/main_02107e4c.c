/* 38 functions from 0x021078D0 to 0x021088CC (main), found by ds-decomp. */
#include "common.h"

extern void func_021190bc(void *, void *);
extern void func_021190d4(void *, void *);
extern s32 func_021083d8(void *, u32, u32, u32, u32);
extern void *func_02117630(void *, s32);
extern void *func_0210c518(u32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_021086f8(void);
extern void func_02119000(void *, void *, void *);
extern void func_02108680(void *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern u32 data_02162860;
extern const s16 gSinCosTable[];

static inline s16 FX_SinIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2];
}

static inline s16 FX_CosIdx(s32 idx) {
    return gSinCosTable[(idx >> 4) * 2 + 1];
}

static inline s32 FX_Mul12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} VecFx32;

extern u32 gLcgState[3];

static inline u16 rand_range_02107e4c(u16 max) {
    u32 x = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = x;
    if (max == 0) {
        return (u16)(x >> 16);
    }
    return (u16)(((x >> 16) * max) >> 16);
}

extern void func_02107d84(u32, s32, s32, s32);
extern void func_02107e4c(void *);
extern void func_02002128(void *, void *, void *);
extern void func_02002274(void *, void *);
extern u32 data_02155984;
extern void func_02008f74(void *, s32, u32);
extern void func_02107cf4(void);
extern u8 data_0215599c[];
extern u8 data_02155988[];
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern void func_0210dae0(void *);
extern void func_0210db40(void *);

extern void func_021254a8(void);
extern u8 data_02161088[28];
extern void func_02118178(void *, s32);
extern u8 data_021610a4[28];
extern void func_0211809c(void *, s32, s32);
extern void func_02119d48(void *);
extern void func_02119c80(void *);
extern void func_02119d38(void *, void *);
extern void func_02107860(void);

#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off

#pragma pop
extern u32 data_02162834[];
extern u8 data_02170204[];
extern u32 data_021701fc[];
extern VecFx32 data_0217043c;
extern VecFx32 data_02170448;
extern u8 data_02170248[];
extern VecFx32 data_02170454;
extern void func_0210c398(void *);
extern void func_021205ec(s32, void *, s32);
extern void func_02001c50(s32, s32, s32, s32, s32, s32, void *);
extern void func_02108258(void *);
extern void func_02001720(VecFx32 *, VecFx32 *, VecFx32 *, void *);
extern void func_0211d7a4(void);
extern void func_02001134(void *, void *);

/* Apply camera bob, shake and pan, then update projection, view and inverse rotation matrices. */
void func_02107e4c(void *cameraState)
{
    u8 *camera = (u8 *)cameraState;
    VecFx32 position = *(VecFx32 *)(camera + CAMERA_VIEW_POSITION);
    VecFx32 target = *(VecFx32 *)(camera + CAMERA_VIEW_TARGET);
    s32 projectionMode;
    s32 projectionIdentity;

    if (*(s32 *)(camera + CAMERA_VIEW_BOB_TARGET) != 0 || *(s32 *)(camera + CAMERA_VIEW_BOB_REMAINING) != 0) {
        s32 bobOffset;
        *(u16 *)(camera + CAMERA_VIEW_BOB_PHASE) += (u16)(*(s32 *)(camera + CAMERA_VIEW_BOB_SPEED) << data_02162834[0]);
        func_0210c398(camera + CAMERA_VIEW_BOB);
        bobOffset = FX_Mul12(FX_CosIdx(*(u16 *)(camera + CAMERA_VIEW_BOB_PHASE)), *(s32 *)(camera + CAMERA_VIEW_BOB));
        *(s32 *)(camera + CAMERA_VIEW_BOB_OFFSET) = bobOffset;
        position.y += bobOffset;
        target.y += bobOffset;
        if (*(s32 *)(camera + CAMERA_VIEW_BOB_TARGET) == 0 && *(s32 *)(camera + CAMERA_VIEW_BOB_REMAINING) == 0) {
            *(u16 *)(camera + CAMERA_VIEW_BOB_PHASE) = 0;
        }
    } else {
        *(s32 *)(camera + CAMERA_VIEW_BOB_OFFSET) = 0;
    }

    if (*(u8 *)(camera + CAMERA_VIEW_SHAKE_FRAMES) != 0) {
        s32 shake;
        shake = (*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) != 0) ? ((s32)rand_range_02107e4c((u16)(*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) * 2)) - *(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE)) : 0;
        position.x += shake << 12;
        shake = (*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) != 0) ? ((s32)rand_range_02107e4c((u16)(*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) * 2)) - *(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE)) : 0;
        position.y += shake << 12;
        shake = (*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) != 0) ? ((s32)rand_range_02107e4c((u16)(*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) * 2)) - *(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE)) : 0;
        target.x += shake << 12;
        shake = (*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) != 0) ? ((s32)rand_range_02107e4c((u16)(*(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE) * 2)) - *(u8 *)(camera + CAMERA_VIEW_SHAKE_AMPLITUDE)) : 0;
        target.y += shake << 12;
        (*(u8 *)(camera + CAMERA_VIEW_SHAKE_FRAMES))--;
    }

    projectionMode = 0;
    func_021205ec(0x10, &projectionMode, 1);
    func_021205ec(0x15, NULL, 0);
    func_02001c50(*(s32 *)(camera + 0), *(s32 *)(camera + 4), *(s32 *)(camera + 8), *(s32 *)(camera + 0xc), *(s32 *)(camera + 0x10), 0x1000, data_02170204);
    data_021701fc[0x3f] &= ~0x50;
    projectionIdentity = 0;
    func_021205ec(0x13, &projectionIdentity, 1);
    func_02108258(camera);
    func_0210c398(camera + CAMERA_VIEW_PAN);
    if (*(s32 *)(camera + CAMERA_VIEW_PAN) != 0) {
        s32 dx = FX_Mul12(*(s32 *)(camera + CAMERA_VIEW_FORWARD_Z), *(s32 *)(camera + CAMERA_VIEW_PAN));
        s32 dz = FX_Mul12(-(*(s32 *)(camera + CAMERA_VIEW_FORWARD_X)), *(s32 *)(camera + CAMERA_VIEW_PAN));
        position.x += dx;
        position.z += dz;
        target.x += dx;
        target.z += dz;
    }

    data_0217043c = position;
    data_02170448 = *(VecFx32 *)(camera + CAMERA_VIEW_UP);
    data_02170454 = target;
    func_02001720(&position, (VecFx32 *)(camera + CAMERA_VIEW_UP), &target, data_02170248);
    data_021701fc[0x3f] &= ~0xe8;
    func_0211d7a4();
    func_02001134(data_02170248, camera + CAMERA_VIEW_INVERSE_ROTATION);
}

