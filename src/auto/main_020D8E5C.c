/* 22 functions from 0x020D8E5C to 0x020D9E48 (main), found by ds-decomp. */
#include "common.h"
#include "camera_motion.h"

extern u16 gCameraYaw;
extern u16 data_02151fca;
extern u32 data_02151fcc;
extern u32 *data_02155984;
extern u8 *data_02160258;
extern void func_020f40a4(void);
extern void func_020f4144(void);
extern void func_0210c5dc(void *);
extern void func_020d9018(void);
extern void func_020d9cc0(void *);
extern void func_020f4668(void *);
extern const s16 gSinCosTable[];
extern u32 gLcgState[3];

static inline u16 Rand16_020d9a08(u32 *ctx, u16 max) {
    ctx[0] = ctx[1] * ctx[0] + ctx[2];
    if (max == 0) {
        return (u16)(ctx[0] >> 16);
    } else {
        return (u16)(((ctx[0] >> 16) * max) >> 16);
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
} Unk2Words;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk3Words;

void func_020d8e5c(s32 operation) {
    /* Create or destroy the field camera task during battle transitions. */
    if (operation == FIELD_CAMERA_TASK_CREATE) {
        func_020f40a4();
    } else if (operation == FIELD_CAMERA_TASK_DESTROY) {
        func_020f4144();
    }
}

extern u32 data_02155c3c;
extern u8 *func_0210c594(s32, u32);
void func_020d8e80(void) {
    /* Allocate the battle camera once and initialize its position and mode state. */
    u8 **cameraAddress = &data_02160258;
    u8 *camera;
    if (*cameraAddress != NULL) {
        return;
    }
    *cameraAddress = func_0210c594(BATTLE_CAMERA_BYTES, data_02155c3c);
    *(u32 *)(*cameraAddress + BATTLE_CAMERA_MODE) = 0;
    *(u32 *)(*cameraAddress + BATTLE_CAMERA_MODE_TIMER) = 0;
    *(u32 *)(*cameraAddress + BATTLE_CAMERA_MODE_FLAGS) = 0;
    *(u16 *)(*cameraAddress + 0x68) = 0;
    *(u32 *)(*cameraAddress + 0x6c) = 0;
    *(u32 *)(*cameraAddress + 0x70) = 0;
    *(u32 *)(*cameraAddress + BATTLE_CAMERA_FLAGS) = 0;
    *(u16 *)(*cameraAddress + 0x76) = 0;
    *(u16 *)(*cameraAddress + 0x78) = 0;
    *(u32 *)(*cameraAddress + BATTLE_CAMERA_TRACKED_POSITION) = 0;
    camera = *cameraAddress;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_18) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_18 + 4) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_18 + 8) = 0;
    camera = *cameraAddress;
    *(u32 *)(camera + BATTLE_CAMERA_POSITION) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_POSITION + 4) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_POSITION + 8) = 0;
    camera = *cameraAddress;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 4) = 0;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 8) = 0;
    camera = *cameraAddress;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_24) = 0x220000;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_24 + 4) = 0x30000;
    *(u32 *)(camera + BATTLE_CAMERA_VECTOR_24 + 8) = 0x1e0000;
}

void func_020d8f50(void) {
    /* Free the battle camera and clear its shared pointer. */
    u8 **cameraAddress = &data_02160258;
    if (*cameraAddress != NULL) {
        func_0210c5dc(*cameraAddress);
        *cameraAddress = NULL;
    }
}

void func_020d8f78(void) {
    /* Restore the battle camera's default orbit, distance limits and target. */
    gCameraYaw = CAMERA_HALF_TURN;
    data_02151fca = 0xccc;
    *(u16 *)(data_02160258 + FIELD_CAMERA_BASE_DISTANCE) = 0x300;
    *(u16 *)(data_02160258 + 0x8e) = 0x2c0;
    *(u16 *)(data_02160258 + 0x92) = 0x100;
    *(u16 *)(data_02160258 + 0x94) = 0x80;
    data_02151fcc = *(u16 *)(data_02160258 + FIELD_CAMERA_BASE_DISTANCE) << 12;
    data_02155984[0] = 0x165;
    data_02155984[1] = 0xff0;
    func_020d9018();
}

/* Reset the battle camera target, adjust its height, and apply it to the view. */
void func_020d9018(void) {
    u8 *volatile *cameraAddress = &data_02160258;
    u8 *camera = *cameraAddress;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET) = BATTLE_CAMERA_DEFAULT_TARGET_XZ;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 4) = BATTLE_CAMERA_HEIGHT_MIN_FX;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 8) = BATTLE_CAMERA_DEFAULT_TARGET_XZ;
    func_020d9cc0(*cameraAddress + BATTLE_CAMERA_TARGET);
    func_020f4668(*cameraAddress + BATTLE_CAMERA_TARGET);
}

#pragma optimization_level 2
/* Copy a fixed-point position into the battle camera's target. */
void func_020d9058(Unk3Words *target) {
    u64 packedXY = *(u64 *)target;
    u8 *camera = data_02160258;
    u32 z = ((CameraPosition *)target)->z;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET) = (u32)packedXY;
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 4) = (u32)(packedXY >> 32);
    *(u32 *)(camera + BATTLE_CAMERA_TARGET + 8) = z;
}
#pragma optimization_level 4
void func_020d907c(u32 arg0) {
    *(u32 *)(data_02160258 + 0x54) = arg0;
}

#pragma optimize_for_size on
void func_020d9090(void) {
    /* Copy the tracked position into the battle camera's target when attached. */
    u8 *camera = data_02160258;
    CameraPosition *trackedPosition = *(CameraPosition **)(camera + BATTLE_CAMERA_TRACKED_POSITION);
    if (trackedPosition != NULL) {
        s32 x = trackedPosition->x;
        s32 z = trackedPosition->z;
        s32 y = trackedPosition->y;
        *(s32 *)(camera + BATTLE_CAMERA_TARGET) = x;
        *(s32 *)(camera + BATTLE_CAMERA_TARGET + 4) = y;
        *(s32 *)(camera + BATTLE_CAMERA_TARGET + 8) = z;
    }
}
#pragma optimize_for_size off
s32 func_020d90bc(s32 precision) {
    /* Test whether the camera is within 10 units, or 1 unit, of its tracked position in X/Z. */
    u8 *camera = data_02160258;
    u8 *trackedPosition = *(u8 **)(camera + BATTLE_CAMERA_TRACKED_POSITION);
    s32 deltaX = *(s32 *)trackedPosition - *(s32 *)camera;
    s32 deltaZ = *(s32 *)(trackedPosition + 8) - *(s32 *)(camera + 8);
    if (precision == 0) {
        if (deltaX < 0) deltaX = -deltaX;
        if (deltaX < 0xa000) {
            if (deltaZ < 0) deltaZ = -deltaZ;
            if (deltaZ < 0xa000) {
                return 1;
            }
        }
    } else if (precision == 1) {
        if (deltaX < 0) deltaX = -deltaX;
        if (deltaX < 0x1000) {
            if (deltaZ < 0) deltaZ = -deltaZ;
            if (deltaZ < 0x1000) {
                return 1;
            }
        }
    }
    return 0;
}

void func_020d914c(s32 preset) {
    /* Select one of the two battle camera target positions. */
    CameraPosition target;
    switch (preset) {
        case BATTLE_CAMERA_TARGET_RIGHT:
            target.x = 0x260000;
            target.y = 0x30000;
            target.z = 0x1e0000;
            func_020d9058((Unk3Words *)&target);
            break;
        case BATTLE_CAMERA_TARGET_LEFT:
            target.x = 0x1f0000;
            target.y = 0x30000;
            target.z = 0x1e0000;
            func_020d9058((Unk3Words *)&target);
            break;
    }
}

extern u32 gLcgState[3];
extern void func_020d9d8c(u32);
extern void func_020d9da8(u32);
extern void func_020d9ea8(u32, s32);
extern void func_020d914c(s32);
/* Select a battle camera mode and initialize its position and zoom transitions. */
void func_020d91bc(s32 mode) {
    s32 zero = 0;
    u8 **cameraAddress = &data_02160258;
    u8 *camera;

    *(s32 *)(*cameraAddress + BATTLE_CAMERA_MODE) = mode;
    *(s32 *)(*cameraAddress + BATTLE_CAMERA_MODE_TIMER) = zero;
    func_020d9d8c(BATTLE_CAMERA_RETURN_YAW);

    switch (mode) {
    case 2:
        camera = *cameraAddress;
        *(s32 *)(camera + 0x0) = 0x200000;
        *(s32 *)(camera + 0x4) = 0x30000;
        *(s32 *)(camera + 0x8) = 0x200000;
        camera = *cameraAddress;
        *(s32 *)(camera + 0xc) = 0x200000;
        *(s32 *)(camera + 0x10) = 0x30000;
        *(s32 *)(camera + 0x14) = 0x200000;
        break;
    case 3:
        func_020d9ea8(BATTLE_CAMERA_ZOOM_OUT, 0x30);
        *(s32 *)(*cameraAddress + BATTLE_CAMERA_MODE_TIMER) = zero;
        func_020d914c(1);
        break;
    case 4:
        *(s32 *)(*cameraAddress + BATTLE_CAMERA_MODE_TIMER) = zero;
        *(s32 *)(*cameraAddress + BATTLE_CAMERA_MODE_FLAGS) = zero;
        camera = *cameraAddress;
        *(s32 *)(camera + 0x18) = zero;
        *(s32 *)(camera + 0x1c) = zero;
        *(s32 *)(camera + 0x20) = zero;
        {
            u32 x = gLcgState[0];
            u32 multiplier = gLcgState[1];
            u32 increment = gLcgState[2];
            x = multiplier * x + increment;
            gLcgState[0] = x;
            if ((u16)(((x >> 16) * 10) >> 16) > 5) {
                *(u32 *)(*cameraAddress + BATTLE_CAMERA_MODE_FLAGS) |= 1;
            }
        }
        BattleCamera_ClearFlags(0x40);
        break;
    case 5:
        func_020d9ea8(BATTLE_CAMERA_ZOOM_RESET, zero);
        func_020d9ea8(BATTLE_CAMERA_ZOOM_IN, 0x30);
        break;
    case 7:
        func_020d914c(1);
        break;
    case 8:
        camera = *cameraAddress;
        {s32 z=*(s32 *)(camera+8), y=*(s32 *)(camera+4), x=*(s32 *)camera;
*(s32 *)(camera+0x30)=x;
*(s32 *)(camera+0x34)=y;
*(s32 *)(camera+0x38)=z;}
        break;
    case 12:
        camera = *cameraAddress;
        *(s32 *)(camera + 0xc) = 0x200000;
        *(s32 *)(camera + 0x10) = 0x30000;
        *(s32 *)(camera + 0x14) = 0x1e0000;
        func_020d9ea8(BATTLE_CAMERA_ZOOM_OUT, 0x30);
        break;
    case 14:
        camera = *cameraAddress;
        *(s32 *)(camera + 0x0) = 0x1ae000;
        *(s32 *)(camera + 0x4) = 0x30000;
        *(s32 *)(camera + 0x8) = 0x200000;
        camera = *cameraAddress;
        *(s32 *)(camera + 0xc) = 0x1ae000;
        *(s32 *)(camera + 0x10) = 0x30000;
        *(s32 *)(camera + 0x14) = 0x200000;
        break;
    case 15:
        camera = *cameraAddress;
        *(s32 *)(camera + 0x0) = 0x294000;
        *(s32 *)(camera + 0x4) = 0x30000;
        *(s32 *)(camera + 0x8) = 0x200000;
        camera = *cameraAddress;
        *(s32 *)(camera + 0xc) = 0x294000;
        *(s32 *)(camera + 0x10) = 0x30000;
        *(s32 *)(camera + 0x14) = 0x200000;
        break;
    }
}

#pragma push
#pragma optimization_level 3
void func_020d93b8(void) {
    /* Advance battle camera motion, yaw return and shake, then apply its position. */
    u8 *camera = data_02160258;
    s16 shakeFrames;

    if (*(s32 *)(camera + BATTLE_CAMERA_MODE) == 1) {
        return;
    }

    switch (*(s32 *)(camera + BATTLE_CAMERA_MODE)) {
    case 2: {
        s32 deltaX = (*(s32 *)camera - *(s32 *)(camera + 12)) / 5;
        s32 deltaZ;
        *(s32 *)camera -= deltaX;
        deltaZ = (*(s32 *)(camera + 8) - *(s32 *)(camera + 20)) / 5;
        *(s32 *)(camera + 8) -= deltaZ;
        break;
    }
    case 3: {
        u8 *updatedCamera;
        s32 deltaX;
        s32 deltaZ;
        func_020d9ea8(0, 0);
        updatedCamera = data_02160258;
        deltaX = (*(s32 *)updatedCamera - *(s32 *)(updatedCamera + 12)) / 5;
        *(s32 *)updatedCamera -= deltaX;
        deltaZ = (*(s32 *)(updatedCamera + 8) - *(s32 *)(updatedCamera + 20)) / 5;
        *(s32 *)(updatedCamera + 8) -= deltaZ;
        *(s32 *)(updatedCamera + 4) -= (*(s32 *)(updatedCamera + 4) - *(s32 *)(updatedCamera + 16)) / 4;
        if ((deltaX < 0 ? -deltaX : deltaX) < 0x1000 && (deltaZ < 0 ? -deltaZ : deltaZ) < 0x1000) {
            BattleCamera_SetMode(4);
            *(s32 *)(camera + 0x84) = 0;
        }
        break;
    }
    case 4: {
        s32 deltaX = (*(s32 *)camera - *(s32 *)(camera + 12)) / 5;
        s32 deltaZ;
        *(s32 *)camera -= deltaX;
        deltaZ = (*(s32 *)(camera + 8) - *(s32 *)(camera + 20)) / 5;
        *(s32 *)(camera + 8) -= deltaZ;
        if ((deltaX < 0 ? -deltaX : deltaX) < 0x1000 && (deltaZ < 0 ? -deltaZ : deltaZ) < 0x1000) {
            *(s32 *)(camera + 0x84) = 0;
        }
        break;
    }
    case 12: {
        s32 deltaX = (*(s32 *)camera - *(s32 *)(camera + 12)) / 5;
        s32 deltaZ;
        *(s32 *)camera -= deltaX;
        deltaZ = (*(s32 *)(camera + 8) - *(s32 *)(camera + 20)) / 5;
        *(s32 *)(camera + 8) -= deltaZ;
        if ((deltaX < 0 ? -deltaX : deltaX) < 0x1000 && (deltaZ < 0 ? -deltaZ : deltaZ) < 0x1000) {
            BattleCamera_SetMode(13);
            *(s32 *)(camera + 0x84) = 0;
        }
        break;
    }
    case 5: {
        u8 *updatedCamera;
        s32 deltaX;
        s32 deltaZ;
        func_020d9ea8(0, 0);
        updatedCamera = data_02160258;
        deltaX = (*(s32 *)updatedCamera - *(s32 *)(updatedCamera + 12)) / 5;
        *(s32 *)updatedCamera -= deltaX;
        deltaZ = (*(s32 *)(updatedCamera + 8) - *(s32 *)(updatedCamera + 20)) / 5;
        *(s32 *)(updatedCamera + 8) -= deltaZ;
        break;
    }
    case 6: {
        u8 *updatedCamera;
        s32 axisDelta;
        func_020d9ea8(0, 0);
        updatedCamera = data_02160258;
        axisDelta = *(s32 *)updatedCamera - *(s32 *)(updatedCamera + 12);
        *(s32 *)updatedCamera -= axisDelta / 8;
        axisDelta = *(s32 *)(updatedCamera + 8) - *(s32 *)(updatedCamera + 20);
        *(s32 *)(updatedCamera + 8) -= axisDelta / 8;
        axisDelta = *(s32 *)(updatedCamera + 4) - *(s32 *)(updatedCamera + 16);
        *(s32 *)(updatedCamera + 4) -= axisDelta / 4;
        break;
    }
    case 7: {
        s32 deltaY = *(s32 *)(camera + 4) - *(s32 *)(camera + 16);
        u8 *updatedCamera;
        s32 deltaX;
        s32 deltaZ;
        if (deltaY < 0x1000) {
            *(s32 *)(camera + 4) = *(s32 *)(camera + 16);
        } else {
            *(s32 *)(camera + 4) -= deltaY >> 2;
        }
        updatedCamera = data_02160258;
        deltaX = (*(s32 *)updatedCamera - *(s32 *)(updatedCamera + 12)) / 5;
        *(s32 *)updatedCamera -= deltaX;
        deltaZ = (*(s32 *)(updatedCamera + 8) - *(s32 *)(updatedCamera + 20)) / 5;
        *(s32 *)(updatedCamera + 8) -= deltaZ;
        break;
    }
    case 8: {
        s32 height;
        s32 x, y, z;
        s32 savedZ = *(s32 *)(camera + 0x38);
        *(s32 *)(camera + 0x34) += 0x40000;
        *(s32 *)(camera + 0x38) = savedZ;
        height = *(s32 *)(camera + 0x34) >> 12;
        if (height >= 200 && height <= 300) {
            *(s32 *)(camera + 0x34) = 0x4b0000;
        }
        if ((*(s32 *)(camera + 0x34) >> 12) > 1864) {
            *(s32 *)(camera + 0x34) = 1864 << 12;
        }
        z = *(s32 *)(camera + 0x38);
        y = *(s32 *)(camera + 0x34);
        x = *(s32 *)(camera + 0x30);
        *(s32 *)(camera + 0x0) = x;
        *(s32 *)(camera + 0x4) = y;
        *(s32 *)(camera + 0x8) = z;
        break;
    }
    case 9: {
        s32 x = *(s32 *)(camera + 0x30);
        s32 z = *(s32 *)(camera + 0x38);
        *(s32 *)(camera + 0x0) = x;
        *(s32 *)(camera + 0x4) = BATTLE_CAMERA_HEIGHT_MAX_FX;
        *(s32 *)(camera + 0x8) = z;
        break;
    }
    case 10: {
        s32 deltaX = (*(s32 *)camera - *(s32 *)(camera + 12)) / 5;
        s32 deltaZ;
        *(s32 *)camera -= deltaX;
        deltaZ = (*(s32 *)(camera + 8) - *(s32 *)(camera + 20)) / 5;
        *(s32 *)(camera + 8) -= deltaZ;
        break;
    }
    case 11: {
        s32 deltaX = (*(s32 *)camera - *(s32 *)(camera + 12)) / 5;
        s32 deltaZ;
        *(s32 *)camera -= deltaX;
        deltaZ = (*(s32 *)(camera + 8) - *(s32 *)(camera + 20)) / 5;
        *(s32 *)(camera + 8) -= deltaZ;
        break;
    }
    case 0:
    case 1:
    case 13:
        break;
    }

    if ((*(u32 *)(camera + BATTLE_CAMERA_FLAGS) & BATTLE_CAMERA_RETURN_YAW) && gCameraYaw != CAMERA_HALF_TURN) {
        if (gCameraYaw > CAMERA_HALF_TURN) {
            gCameraYaw -= 108;
            if (*(volatile u16 *)&gCameraYaw < CAMERA_HALF_TURN) {
                gCameraYaw = CAMERA_HALF_TURN;
            }
        } else {
            gCameraYaw += 108;
            if (*(volatile u16 *)&gCameraYaw > CAMERA_HALF_TURN) {
                gCameraYaw = CAMERA_HALF_TURN;
            }
        }
    }

    shakeFrames = *(s16 *)(camera + CAMERA_SHAKE_TIMER);
    if (shakeFrames != 0) {
        if (shakeFrames == CAMERA_SHAKE_CONTINUOUS) {
            s32 angleIndex = (((s32)gCameraYaw) >> 4) * 2;
            s32 yawCosine = gSinCosTable[((((s32)gCameraYaw) >> 4) * 2) + 1];
            s32 deltaX = (*(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) * 2) - *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) : 0;
            s32 yawSine;
            s32 deltaZ;
            *(s32 *)(camera + 0) += yawCosine * deltaX;
            yawSine = gSinCosTable[angleIndex];
            deltaZ = (*(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) * 2) - *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) : 0;
            *(s32 *)(camera + 8) += yawSine * deltaZ;
        } else {
            if (*(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) == 0) {
                s32 angleIndex = (((s32)gCameraYaw) >> 4) * 2;
                s32 yawCosine = gSinCosTable[((((s32)gCameraYaw) >> 4) * 2) + 1];
                s32 deltaX = (*(s16 *)(camera + CAMERA_SHAKE_TIMER) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(s16 *)(camera + CAMERA_SHAKE_TIMER) * 2) - *(s16 *)(camera + CAMERA_SHAKE_TIMER) : 0;
                s32 yawSine;
                s32 deltaZ;
                *(s32 *)(camera + 0) += yawCosine * deltaX;
                yawSine = gSinCosTable[angleIndex];
                deltaZ = (*(s16 *)(camera + CAMERA_SHAKE_TIMER) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(s16 *)(camera + CAMERA_SHAKE_TIMER) * 2) - *(s16 *)(camera + CAMERA_SHAKE_TIMER) : 0;
                *(s32 *)(camera + 8) += yawSine * deltaZ;
            } else {
                s32 angleIndex = (((s32)gCameraYaw) >> 4) * 2;
                s32 yawCosine = gSinCosTable[((((s32)gCameraYaw) >> 4) * 2) + 1];
                s32 deltaX = (*(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) * 2) - *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) : 0;
                s32 yawSine;
                s32 deltaZ;
                *(s32 *)(camera + 0) += yawCosine * deltaX;
                yawSine = gSinCosTable[angleIndex];
                deltaZ = (*(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) != 0) ? (s32)Rand16_020d9a08(gLcgState, *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) * 2) - *(u16 *)(camera + CAMERA_SHAKE_AMPLITUDE) : 0;
                *(s32 *)(camera + 8) += yawSine * deltaZ;
            }
            (*(s16 *)(camera + CAMERA_SHAKE_TIMER))--;
        }
    }

    if (*(s32 *)(camera + 4) < BATTLE_CAMERA_HEIGHT_MIN_FX) {
        *(s32 *)(camera + 4) = BATTLE_CAMERA_HEIGHT_MIN_FX;
    }
    func_020f4668(camera);
}
#pragma pop
/* Submit a shaken camera position without changing the controller's base position. */
void func_020d9a08(void)
{
  u8 *camera = data_02160258;
  u8 *shakeTimerAddress;
  s32 shakenPosition[3];
  int cosineEntryOffset;
  s16 shakeFrames;
  shakenPosition[0] = *((s32 *) (camera + 0));
  shakenPosition[1] = *((s32 *) (camera + 4));
  shakenPosition[2] = *((s32 *) (camera + 8));
  shakeFrames = *((s16 *) (camera + CAMERA_SHAKE_TIMER));
  if (shakeFrames != 0)
  {
    if (shakeFrames == CAMERA_SHAKE_CONTINUOUS)
    {
      s32 angleIndex = (((s32) gCameraYaw) >> 4) * 2;
      s32 yawCosine = gSinCosTable[((((s32) gCameraYaw) >> 4) * 2) + 1];
      s32 randomX = ((*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) != 0) ? (((s32) Rand16_020d9a08(gLcgState, (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) * 2)) - (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE)))) : (0);
      s32 yawSine;
      s32 randomZ;
      shakenPosition[0] += yawCosine * randomX;
      yawSine = gSinCosTable[angleIndex];
      randomZ = ((*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) != 0) ? (((s32) Rand16_020d9a08(gLcgState, (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) * 2)) - (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE)))) : (0);
      shakenPosition[2] += yawSine * randomZ;
    }
    else
    {
      cosineEntryOffset = 1;
      if ((*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) == 0)
      {
        s32 angleIndex = (((s32) gCameraYaw) >> 4) * 2;
        s32 yawCosine = gSinCosTable[((((s32) gCameraYaw) >> 4) * 2) + cosineEntryOffset];
        s32 randomX = (shakeFrames != 0) ? (((s32) Rand16_020d9a08(gLcgState, shakeFrames * 2)) - (*((s16 *) (camera + CAMERA_SHAKE_TIMER)))) : (0);
        s32 yawSine;
        s32 randomZ;
        shakenPosition[0] += yawCosine * randomX;
        yawSine = gSinCosTable[angleIndex];
        randomZ = ((*((s16 *) (camera + CAMERA_SHAKE_TIMER))) != 0) ? (((s32) Rand16_020d9a08(gLcgState, (*((s16 *) (camera + CAMERA_SHAKE_TIMER))) * 2)) - (*((s16 *) (camera + CAMERA_SHAKE_TIMER)))) : (0);
        shakenPosition[2] += yawSine * randomZ;
      }
      else
      {
        s32 angleIndex = (((s32) gCameraYaw) >> 4) * 2;
        s32 yawCosine = gSinCosTable[((((s32) gCameraYaw) >> 4) * 2) + cosineEntryOffset];
        s32 randomX = ((*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) != 0) ? (((s32) Rand16_020d9a08(gLcgState, (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) * 2)) - (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE)))) : (0);
        s32 yawSine;
        s32 randomZ;
        shakenPosition[0] += yawCosine * randomX;
        yawSine = gSinCosTable[angleIndex];
        randomZ = ((*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) != 0) ? (((s32) Rand16_020d9a08(gLcgState, (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE))) * 2)) - (*((u16 *) (camera + CAMERA_SHAKE_AMPLITUDE)))) : (0);
        shakenPosition[2] += yawSine * randomZ;
      }
      shakeTimerAddress = camera + CAMERA_SHAKE_TIMER;
      (*((s16 *) shakeTimerAddress))--;
    }
    if (cosineEntryOffset)
    {
    }
  }
  func_020f4668(shakenPosition);
}
