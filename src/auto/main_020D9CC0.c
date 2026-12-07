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

extern u32 data_02155c3c;
extern u8 *func_0210c594(s32, u32);

extern u32 gLcgState[3];
extern void func_020d9d8c(u32);
extern void func_020d9da8(u32);
extern void func_020d9ea8(u32, s32);
extern void func_020d914c(s32);

/* Slide the camera target height toward its lower or upper battle UI limit. */
void func_020d9cc0(void *targetPosition) {
    s32 *target = (s32 *)targetPosition;
    if (func_020e27ec() != 0) {
        target[1] -= BATTLE_CAMERA_HEIGHT_STEP;
        if ((target[1] >> 12) < BATTLE_CAMERA_HEIGHT_MIN) {
            target[1] = BATTLE_CAMERA_HEIGHT_MIN_FX;
        }
    } else {
        target[1] += BATTLE_CAMERA_HEIGHT_STEP;
        if ((target[1] >> 12) > BATTLE_CAMERA_HEIGHT_MAX) {
            target[1] = BATTLE_CAMERA_HEIGHT_MAX_FX;
        }
    }
}

/* Set, extend, stop, or continuously run camera shake with optional fixed amplitude. */
void func_020d9d10(u32 operation, s16 frames, s16 amplitude) {
    u8 *camera = data_02160258;
    *(s16 *)(camera + CAMERA_SHAKE_AMPLITUDE) = 0;
    switch (operation) {
        case CAMERA_SHAKE_SET:
            *(s16 *)(camera + CAMERA_SHAKE_TIMER) = frames;
            break;
        case CAMERA_SHAKE_EXTEND:
            *(s16 *)(camera + CAMERA_SHAKE_TIMER) += frames;
            if (*(s16 *)(camera + CAMERA_SHAKE_TIMER) > CAMERA_SHAKE_MAX_FRAMES) {
                *(s16 *)(camera + CAMERA_SHAKE_TIMER) = CAMERA_SHAKE_MAX_FRAMES;
            }
            break;
        case CAMERA_SHAKE_STOP:
            *(s16 *)(camera + CAMERA_SHAKE_TIMER) = 0;
            break;
        case CAMERA_SHAKE_START_CONTINUOUS:
            *(s16 *)(camera + CAMERA_SHAKE_TIMER) = CAMERA_SHAKE_CONTINUOUS;
            *(s16 *)(camera + CAMERA_SHAKE_AMPLITUDE) = amplitude;
            break;
    }
    if (amplitude == 0) {
        *(s16 *)(camera + CAMERA_SHAKE_AMPLITUDE) = *(s16 *)(camera + CAMERA_SHAKE_TIMER);
    }
}

void func_020d9d8c(u32 arg0) {
    *(u32 *)(data_02160258 + 0x7c) |= arg0;
}

/* Clear the requested battle camera control flags. */
void func_020d9da8(u32 flagsToClear) {
    *(u32 *)(data_02160258 + BATTLE_CAMERA_FLAGS) &= ~flagsToClear;
}

/* Select the camera's tracked actor and ID, store tracking options, and clear field 0x58. */
void func_020d9dc8(u32 actorAddress, u32 actorId, u16 unk_50, u16 unk_74) {
    u8 *camera = data_02160258;
    *(u32 *)(camera + BATTLE_CAMERA_TRACKED_ACTOR) = actorAddress;
    *(u32 *)(camera + BATTLE_CAMERA_TRACKED_ACTOR_ID) = actorId;
    *(u16 *)(camera + BATTLE_CAMERA_TRACK_UNK_50) = unk_50;
    *(u16 *)(camera + BATTLE_CAMERA_TRACK_UNK_74) = unk_74;
    *(u32 *)(camera + BATTLE_CAMERA_TRACK_UNK_58) = 0;
}

void *func_020d9df4(void) {
    return *(void **)(data_02160258 + 0x80);
}

extern s32 func_020e27ec(void);
void func_020d9e08(u32 arg0) {
    *(u32 *)(data_02160258 + 0x80) = arg0;
}

void func_020d9e1c(u32 arg0) {
    u8 *p = data_02160258;
    if (*(u32 *)(p + 0x58) == 0) {
        *(u32 *)(p + 0x58) = arg0;
    }
}

u16 func_020d9e38(void) {
    return gCameraYaw;
}
