/* 37 functions from 0x020BE330 to 0x020BF330 (main), found by ds-decomp. */
#include "common.h"
#include "camera_motion.h"
#include "scene_skip_fade.h"
#include "field_camera_effect.h"
#include "gx_registers.h"
typedef BattleUiTexturedQuad Unk_020be490;
extern const Unk_020be490 data_02143db8;
extern void func_020a9ebc(s16 *,s16 *);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern u32 gLcgState[3];
static inline u16 RandomRange_bedf8(u32 limit) {
u32 value;
u16 max=limit;
gLcgState[0]=gLcgState[1]*gLcgState[0]+gLcgState[2];
value=gLcgState[0]>>16;
if(max) value=(value*max)>>16;
return value;
}

typedef struct { s32 x, y, z; } VecBf118;
static inline void SetVecBf118(VecBf118 *p, s32 x, s32 y, s32 z) {
p->x=x; p->y=y; p->z=z;
}

extern u8 *func_020becfc(void);
extern u8 *data_0216020c;
extern void func_020be30c(s16 *, s16 *);
extern void func_020be490(u8 *, s16, s16);
extern void func_020bec40(u16);
extern void func_020beb64(s32);
extern void func_020bec5c(s32);
extern void func_020be9b8(s32);
extern void func_020beb14(void);
extern void func_020bf24c(s32, u8);
extern void func_020c33d4(s32);
extern void func_02008f74(void *, s32, s32);
extern u32 data_02155c3c;
extern u8 *func_0210c594(s32, u32);
extern void func_020bed10();
extern void func_020f4668(void *);
extern void func_0210c5dc(void *);
extern s32 data_0216242c[10];
extern s32 *data_02155984;
extern s32 data_02151fcc;
extern u16 gCameraYaw;
extern u16 data_02151fca;
extern const s16 gSinCosTable[];
extern s32 data_02162360[];
extern void func_02108240(void);
extern void func_020a9e38(volatile s16 *, volatile s16 *);
extern void func_020a9d9c(s32, s32, s32, s32);
extern u8 *data_021600e4;
/* Draw each marker attached to an active, visible object-grid cell. */
void func_020be330(u8 *cell) {
    u16 flags = *(u16 *)(cell + OBJECT_GRID_CELL_FLAGS);
    s16 screenX;
    s16 screenY;
    u8 *marker;

    if ((flags & OBJECT_GRID_CELL_ACTIVE_MASK) == 0) {
        return;
    }
    if ((flags & OBJECT_GRID_CELL_HIDE_MARKERS) != 0) {
        return;
    }
    screenX = *(s16 *)(cell + OBJECT_GRID_CELL_ROW);
    screenY = *(s16 *)(cell + OBJECT_GRID_CELL_COLUMN);
    func_020be30c(&screenX, &screenY);
    marker = *(u8 **)cell;
    while (marker != NULL) {
        func_020be490(marker, screenX, screenY);
        marker = *(u8 **)(marker + OBJECT_GRID_MARKER_NEXT);
    }
}

#pragma opt_propagation off
/* Draw the outline of a battle-grid cell using the current UI scale and offset. */
void func_020be3a8(u8 *cell) {
    s16 screenX = *(s16 *)(cell + 0x1a); s16 screenY = *(s16 *)(cell + 0x1c);
    s32 cellSize = (*(s32 *)(data_021600e4 + 0x6c) << 5) / 4096;
    func_020be30c(&screenX, &screenY); func_020a9e38(&screenX, &screenY); cellSize = (s16)cellSize;
    func_020a9d9c(screenX, screenY, (s16)(screenX + cellSize), screenY);
    { s16 right = screenX + cellSize; func_020a9d9c(right, screenY, (s16)(screenX + cellSize), (s16)(screenY + cellSize)); }
    func_020a9d9c(screenX, (s16)(screenY + cellSize), (s16)(screenX + cellSize), (s16)(screenY + cellSize));
    func_020a9d9c(screenX, screenY, screenX, (s16)(screenY + cellSize));
}
#pragma opt_propagation on
/* Draw a centered, view-scaled marker using its texture variant and fade alpha. */
void func_020be490(u8 *marker, s16 x, s16 y) {
    BattleUiTexturedQuad quad = data_02143db8;
    s16 width = UI_MARKER_WIDTH, height = UI_MARKER_HEIGHT;
    s32 visible = 1, alpha;
    x += *(s16 *)marker; y += *(s16 *)(marker + UI_MARKER_Y);
    func_020a9e38(&x, &y);
    if (*(s8 *)(marker + UI_MARKER_ALPHA) <= 0) visible = 0;
    if (!visible) return;
    func_020a9ebc(&width, &height);
    alpha = *(s8 *)(marker + UI_MARKER_ALPHA);
    if (alpha < 0 || alpha > 31) alpha = 0;
    REG_G3_POLYGON_ATTR = (alpha << 16) | 0xc0;
    switch (marker[UI_MARKER_VARIANT]) {
    case 0:
        func_020a3bbc(UI_MARKER_TEXTURE);
        quad.v[UI_QUAD_FLAGS]=1; quad.v[UI_QUAD_SOURCE_X]=0; quad.v[UI_QUAD_SOURCE_Y]=0; quad.v[UI_QUAD_WIDTH]=64; quad.v[UI_QUAD_HEIGHT]=32;
        quad.v[UI_QUAD_X]=x-width/2; quad.v[UI_QUAD_Y]=y-height/2; quad.v[UI_QUAD_TEXTURE_WIDTH]=width; quad.v[UI_QUAD_TEXTURE_HEIGHT]=height;
        quad.v[UI_QUAD_Z]=*(s16 *)(marker+UI_MARKER_DEPTH);
        break;
    case 1:
        func_020a3bbc(UI_MARKER_TEXTURE);
        quad.v[UI_QUAD_FLAGS]=1; quad.v[UI_QUAD_SOURCE_X]=0; quad.v[UI_QUAD_SOURCE_Y]=32; quad.v[UI_QUAD_WIDTH]=64; quad.v[UI_QUAD_HEIGHT]=32;
        quad.v[UI_QUAD_X]=x-width/2; quad.v[UI_QUAD_Y]=y-height/2; quad.v[UI_QUAD_TEXTURE_WIDTH]=width; quad.v[UI_QUAD_TEXTURE_HEIGHT]=height;
        quad.v[UI_QUAD_Z]=*(s16 *)(marker+UI_MARKER_DEPTH);
        break;
    }
    func_021098ac(&quad);
}

void func_020be650(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_020be678(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_020be6a0(void) {
    /* Reset field camera distance and tracking, then apply any enabled camera effect. */
    u8 *cameraEffect = func_020becfc();
    u16 applyFlags;
    func_020bec40(*(u16 *)(data_0216020c + FIELD_CAMERA_CONFIGURED_DISTANCE));
    func_020beb64(0);
    func_020bec5c(0);
    func_020be9b8(0);
    func_020beb14();
    applyFlags = *(u16 *)(cameraEffect + FIELD_CAMERA_EFFECT_APPLY_FLAGS);
    if (applyFlags == 0 || (applyFlags & FIELD_CAMERA_EFFECT_SKIP_APPLY) != 0) {
        return;
    }
    func_020bf24c(0, (u8)applyFlags);
}

void func_020be704(void) {
    /* Reset field camera distance and direction, then apply enabled embedded effects. */
    u8 *effect = func_020becfc();
    u16 applyFlags;
    func_020bec40(*(u16 *)(data_0216020c + FIELD_CAMERA_CONFIGURED_DISTANCE));
    func_020beb64(1);
    func_020bec5c(1);
    func_020be9b8(1);
    applyFlags = *(u16 *)(effect + FIELD_CAMERA_EFFECT_APPLY_FLAGS);
    if (applyFlags == 0 || (applyFlags & FIELD_CAMERA_EFFECT_SKIP_APPLY) != 0) {
        return;
    }
    func_020bf24c(1, (u8)applyFlags);
}

void func_020be764(void) {
    func_020c33d4(0);
}

extern void func_020c33d4(s32);
void func_020be774(void) {
    func_020c33d4(1);
}

/* Allocate field camera state, clear its motion fields and vectors, and reset embedded effects. */
void func_020be784(void) {
    u8 *cameraState;
    data_0216020c = func_0210c594(FIELD_CAMERA_BYTES, data_02155c3c);
    *(u32 *)(data_0216020c + 0x4c) = 0;
    *(u32 *)(data_0216020c + 0x50) = 0;
    *(u32 *)(data_0216020c + 0x54) = 0;
    *(u16 *)(data_0216020c + 0x58) = 0;
    *(u32 *)(data_0216020c + 0x5c) = 0;
    *(u32 *)(data_0216020c + 0x60) = 0;
    *(u32 *)(data_0216020c + 0x6c) = 0;
    *(u16 *)(data_0216020c + 0x66) = 0;
    *(u16 *)(data_0216020c + 0x68) = 0;
    *(u32 *)(data_0216020c + 0x44) = 0;
    cameraState = data_0216020c;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR18_X) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR18_Y) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR18_Z) = 0;
    cameraState = data_0216020c;
    *(u32 *)(cameraState + FIELD_CAMERA_POSITION_X) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_POSITION_Y) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_POSITION_Z) = 0;
    cameraState = data_0216020c;
    *(u32 *)(cameraState + FIELD_CAMERA_DIRECTION_X) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_DIRECTION_Y) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_DIRECTION_Z) = 0;
    cameraState = data_0216020c;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR24_X) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR24_Y) = 0;
    *(u32 *)(cameraState + FIELD_CAMERA_VECTOR24_Z) = 0;
    func_020becfc();
    func_020bed10();
}

/* Free the field camera state and clear its global pointer. */
void func_020be844(void) {
    if (data_0216020c == NULL) {
        return;
    }
    if (data_0216020c != NULL) {
        func_0210c5dc(data_0216020c);
    }
    data_0216020c = NULL;
}

/* Reset camera projection and position, then apply the initial yaw-based offset. */
void func_020be874(void) {
u8 *cameraState;
s32 trigIndex;
s16 yawCosine,yawSine;
gCameraYaw=CAMERA_HALF_TURN;
data_02151fca=0xccc;
data_02151fcc=0x200000;
data_02155984=data_02162360;
data_02155984[0]=0x165;
data_02155984[1]=0xff0;
data_02155984=data_0216242c;
data_02155984[0]=0x165;
data_02155984[1]=0xff0;
cameraState=data_0216020c;
*(s32 *)(cameraState+0xc)=0x200000;
*(s32 *)(cameraState+0x10)=0;
*(s32 *)(cameraState+0x14)=0x200000;
*(s32 *)(data_0216020c+0x84)=32;
*(s32 *)(data_0216020c+0x80)=180;
*(s16 *)(data_0216020c+0x8e)=1024;
trigIndex=(gCameraYaw>>4)*2;
yawCosine=gSinCosTable[trigIndex+1];
yawSine=gSinCosTable[trigIndex];
*(s32 *)(data_0216020c+0xc)=*(s16 *)(data_0216020c+0x8e)*yawCosine;
*(s32 *)(data_0216020c+0x14)=*(s16 *)(data_0216020c+0x8e)*yawSine;
*(s32 *)(data_0216020c+0)=0xc4000;
*(s32 *)(data_0216020c+4)=0;
*(s32 *)(data_0216020c+8)=0x90000;
*(s32 *)(data_0216020c+0x94)=0;
*(s32 *)(data_0216020c+0x98)=0xb8000;
*(s32 *)(data_0216020c+0x9c)=0;
func_020f4668(data_0216020c+0xc);
}

s32 func_020dddf0(void *, void *);
s32 func_020ddc8c(void *, void *);
void func_020020f8(void *, void *, void *);
void func_020f46a0(s32);
/* Keep the camera target within ten units of the anchor and restore locked yaw. */
void func_020be9b8(s32 unused) {
VecBf118 target,anchor;
s32 distance,angle,tableIndex;
s16 sine,cosine;
u8 *followState=data_0216020c;
if(!followState) return;
SetVecBf118(&anchor,*(s32 *)(followState+CAMERA_FOLLOW_ANCHOR_X),*(s32 *)(followState+CAMERA_FOLLOW_ANCHOR_Y),*(s32 *)(followState+CAMERA_FOLLOW_ANCHOR_Z));
SetVecBf118(&target,data_02155984[8],anchor.y-0x4000,data_02155984[10]);
distance=func_020dddf0(&target,&anchor);
angle=func_020ddc8c(&anchor,&target);
if(distance>0xa000) {
tableIndex=(angle%65536)>>4;
sine=gSinCosTable[tableIndex*2];cosine=gSinCosTable[tableIndex*2+1];
target.x=target.x-((target.x-anchor.x)-sine*10);
target.z=target.z-((target.z-anchor.z)-cosine*10);
}
func_020020f8(&target,data_0216020c,&target);
if(data_0216020c[CAMERA_FOLLOW_FREE_YAW]==0) {
if(*(s32 *)(data_0216020c+CAMERA_FOLLOW_LOCKED_YAW)==0) *(s32 *)(data_0216020c+CAMERA_FOLLOW_LOCKED_YAW)=gCameraYaw;
gCameraYaw=*(s32 *)(data_0216020c+CAMERA_FOLLOW_LOCKED_YAW);
func_020f46a0(0);
}
func_020f4668(&target);
}

/* Select the primary camera, apply vertical bob and configured distance, and refresh its direction. */
void func_020beb14(void) {
    data_02155984 = data_0216242c;
    ((s32 *)data_02155984)[9] += *(s32 *)(data_0216020c + CAMERA_VIEW_BOB);
    data_02151fcc = *(s16 *)(data_0216020c + FIELD_CAMERA_TARGET_RADIUS) + 0x80;
    func_02108240();
}

void func_020beb64(s32 directionMode) {
    /* Set the field camera's horizontal direction from the current yaw. */
    switch (directionMode) {
    case 1: {
        u16 yaw = gCameraYaw;
        *(s32 *)(data_0216020c + FIELD_CAMERA_DIRECTION_X) = gSinCosTable[((yaw >> 4) * 2) + 1];
        *(s32 *)(data_0216020c + FIELD_CAMERA_DIRECTION_Z) = gSinCosTable[(yaw >> 4) * 2];
        break;
    }
    default:
        *(s32 *)(data_0216020c + FIELD_CAMERA_DIRECTION_X) = gSinCosTable[((gCameraYaw >> 4) * 2) + 1];
        *(s32 *)(data_0216020c + FIELD_CAMERA_DIRECTION_Z) = gSinCosTable[(gCameraYaw >> 4) * 2];
        break;
    }
}

/* Convert integer degrees to the camera's 16-bit turn angle. */
void func_020bebc8(s32 degrees) {
    gCameraYaw = (u16)((((s64)(degrees << 12) * CAMERA_DEGREES_TO_TURN_MULTIPLIER) + CAMERA_DEGREES_TO_TURN_ROUNDING) >> 44);
}

extern u16 data_02151fca;
/* Convert integer pitch degrees to the camera's 16-bit turn angle. */
void func_020bec04(s32 pitchDegrees) {
    data_02151fca = (u16)((((s64)(pitchDegrees << 12) * CAMERA_DEGREES_TO_TURN_MULTIPLIER) + CAMERA_DEGREES_TO_TURN_ROUNDING) >> 44);
}

void func_020bec40(u16 arg0) {
    if (arg0 < 0x20) {
        arg0 = 0x20;
    }
    data_02151fcc = (s32)arg0 << 12;
}

void func_020bec5c(s32 viewIndex) {
    /* Select the primary (0) or secondary (1) camera view. */
    if (viewIndex == 0) {
        data_02155984 = data_0216242c;
    } else if (viewIndex == 1) {
        data_02155984 = data_02162360;
    }
}

/* Recompute the camera target's horizontal offset from yaw and radius, then apply it. */
void func_020bec90(void) {
    u16 yaw = gCameraYaw;
    *(s32 *)(data_0216020c + FIELD_CAMERA_TARGET_X) = *(s16 *)(data_0216020c + FIELD_CAMERA_TARGET_RADIUS) * gSinCosTable[(yaw >> 4) * 2 + 1];
    *(s32 *)(data_0216020c + FIELD_CAMERA_TARGET_Z) = *(s16 *)(data_0216020c + FIELD_CAMERA_TARGET_RADIUS) * gSinCosTable[(yaw >> 4) * 2];
    func_020f4668(data_0216020c + FIELD_CAMERA_TARGET_X);
}

extern void func_020f4668(void *);
u8 *func_020becfc(void) {
    return data_0216020c + 0xdc;
}

void func_020bed10(void *arg0) {
    func_02008f74(arg0, 0, 0x104);
}

u8 *func_020bed24(void) {
    return func_020becfc() + 0xdc;
}

u8 *func_020bed34(void) {
    return func_020becfc() + 0xe8;
}

u8 *func_020bed44(void) {
    return func_020becfc() + 0xf4;
}

/* Set or clear the requested scene control flags, including camera effects and fades. */
void func_020bed54(u16 flagMask, s32 enabled) {
    u8 *sceneControl = func_020becfc();
    if (enabled != 0) {
        *(u16 *)(sceneControl + SCENE_CONTROL_FLAGS_OFFSET) |= flagMask;
        return;
    }
    if ((*(u16 *)(sceneControl + SCENE_CONTROL_FLAGS_OFFSET) & flagMask) != 0) {
        *(u16 *)(sceneControl + SCENE_CONTROL_FLAGS_OFFSET) &= (u16)~flagMask;
    }
}

void func_020bed94(void) {
    func_020becfc();
}

extern void func_02009008(void *, void *, s32);
extern s32 func_0201f884(s32);
extern u8 *func_020bf3fc(void);
extern u8 *func_020bf408(void);
void func_020beda0(void *arg0) {
    func_02008f74(arg0, 0, 0x1c);
}

/* Set the shake origin, amplitudes, start delay, and duration. */
void func_020bedb4(u8 *shake, s32 originAddress, u16 amplitudeX, u16 amplitudeY, s32 delayFrames, s32 durationFrames) {
    *(u16 *)(shake + TIMED_SHAKE_AMPLITUDE_X) = amplitudeX;
    *(u16 *)(shake + TIMED_SHAKE_OFFSET_Y) = 0;
    *(u16 *)(shake + TIMED_SHAKE_OFFSET_X) = 0;
    *(u16 *)(shake + TIMED_SHAKE_AMPLITUDE_Y) = amplitudeY;
    *(s32 *)(shake + TIMED_SHAKE_FRAME) = -delayFrames;
    *(s32 *)(shake + TIMED_SHAKE_DURATION) = durationFrames;
    func_02009008(originAddress, shake, 0xc);
}

#pragma optimization_level 3
/* Advance timed camera shake, randomizing its offsets until the duration expires. */
s32 func_020bedf8(u8 *shake) {
    s32 amplitudeX = *(s16 *)(shake + TIMED_SHAKE_AMPLITUDE_X) << 12;
    s32 amplitudeY = *(s16 *)(shake + TIMED_SHAKE_AMPLITUDE_Y) << 12;
    s32 magnitudeX = 0, magnitudeY = 0;
    s32 frame = (*(s32 *)(shake + TIMED_SHAKE_FRAME))++;
    s32 randomSignX, randomSignY, previousSignX, previousSignY;
    if (frame < 0) return 1;
    if (frame == *(s32 *)(shake + TIMED_SHAKE_DURATION)) { func_020beda0(shake); return 0; }
    amplitudeX >>= 12; amplitudeY >>= 12;
    if (amplitudeX > 0) {
        u16 randomValue;
        gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
        if ((u16)amplitudeX == 0) randomValue = gLcgState[0] >> 16;
        else randomValue = ((gLcgState[0] >> 16) * (u16)amplitudeX) >> 16;
        magnitudeX = randomValue + (amplitudeX >> 1);
    }
    if (amplitudeY > 0) {
        u16 randomValue;
        gLcgState[0] = gLcgState[1] * gLcgState[0] + gLcgState[2];
        if ((u16)amplitudeY == 0) randomValue = gLcgState[0] >> 16;
        else randomValue = ((gLcgState[0] >> 16) * (u16)amplitudeY) >> 16;
        magnitudeY = randomValue + (amplitudeY >> 1);
    }
    randomSignX = RandomRange_bedf8(1) * 2 - 1;
    randomSignY = RandomRange_bedf8(1) * 2 - 1;
    previousSignX = *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) > 0 ? 1 : -1;
    previousSignY = *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) > 0 ? 1 : -1;
    if (*(s16 *)(shake + TIMED_SHAKE_OFFSET_X) == 0 && *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) == 0) {
        *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) = magnitudeX * randomSignX; *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) = magnitudeY * randomSignY;
    } else if (*(s16 *)(shake + TIMED_SHAKE_OFFSET_X) == 0) {
        *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) = magnitudeX * randomSignX; *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) = magnitudeY * previousSignY;
    } else if (*(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) == 0) {
        *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) = magnitudeX * previousSignX; *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) = magnitudeY * randomSignY;
    } else if (RandomRange_bedf8(1) == 0) {
        *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) = magnitudeX * randomSignX; *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) = magnitudeY * previousSignY;
    } else {
        *(s16 *)(shake + TIMED_SHAKE_OFFSET_X) = magnitudeX * previousSignX; *(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) = magnitudeY * randomSignY;
    }
    return 1;
}
#pragma optimization_level 4
u8 *func_020befb4(void) {
    return func_020becfc() + 0x1c;
}

void func_020befc4(void *arg0) {
    func_02008f74(arg0, 0, 0x38);
}

/* Copy four camera path control points, set its duration, and reset progress. */
void func_020befd8(u8 *path, s32 controlPointsAddress, s32 durationFrames) {
    *(s32 *)(path + FIELD_CAMERA_PATH_DURATION) = func_0201f884(durationFrames);
    func_02009008(controlPointsAddress, path + FIELD_CAMERA_PATH_POINTS, FIELD_CAMERA_PATH_POINTS_BYTES);
    *(s32 *)(path + FIELD_CAMERA_PATH_FRACTION) = 0;
}

/* Interpolate three integer components as (1 - weight) * start + weight * end. */
void func_020bf00c(s32 *result, s32 *start, s32 *end, s32 weightBits) {
    result[0] = func_0201ff0c(func_020203d4(func_020201f4(func_02020604(CAMERA_LERP_ONE_BITS, weightBits), func_0201f884(start[0])), func_020201f4(weightBits, func_0201f884(end[0]))));
    result[1] = func_0201ff0c(func_020203d4(func_020201f4(func_02020604(CAMERA_LERP_ONE_BITS, weightBits), func_0201f884(start[1])), func_020201f4(weightBits, func_0201f884(end[1]))));
    result[2] = func_0201ff0c(func_020203d4(func_020201f4(func_02020604(CAMERA_LERP_ONE_BITS, weightBits), func_0201f884(start[2])), func_020201f4(weightBits, func_0201f884(end[2]))));
}

/* Evaluate a 3D Bezier curve by repeatedly interpolating adjacent control points. */
s32 func_020bf118(void *out, VecBf118 *controlPoints, s32 pointCount, f32 fraction)
{
    s32 factor, pairIndex, pointIndex, rowLength;
    s32 factorial = 1;
    s32 nextIndex = 0;
    s32 rowEnd = 0;
    VecBf118 *interpolatedPoints;
    s32 rowStart = 0;

    if (fraction > 1.0f) {
        return 0;
    }

    for (factor = pointCount - 1; factor > 0; factor--) {
        factorial *= factor;
    }

    interpolatedPoints = (VecBf118 *)func_0210c594((factorial + pointCount) * 0x90, data_02155c3c);

    for (pointIndex = 0; pointIndex < pointCount; pointIndex++) {
        interpolatedPoints[pointIndex] = controlPoints[pointIndex];
        nextIndex++;
    }

    for (rowLength = pointCount - 1; rowLength > 0; rowLength--) {
        for (pairIndex = 0; pairIndex < rowLength; pairIndex++) {
            ((void (*)(void *, void *, void *, f32))func_020bf00c)(&interpolatedPoints[nextIndex], &interpolatedPoints[rowStart + pairIndex], &interpolatedPoints[(rowStart + pairIndex) + 1], fraction);
            nextIndex++;
            rowEnd++;
        }
        rowEnd++;
        rowStart = rowEnd;
    }

    func_02009008(&interpolatedPoints[rowStart], out, 12);
    if (interpolatedPoints) {
        func_0210c5dc(interpolatedPoints);
    }
    return 1;
}

/* Copy the battle camera into the active view, optionally restoring its target and target height. */
void func_020bf24c(s32 preserveTargetHeight, u8 flags) {
    u8 *viewVector;
    u8 *cameraVector;

    func_020befb4();
    viewVector = func_020bf3fc();
    cameraVector = func_020bed24();
    *(s32 *)(viewVector + CAMERA_VECTOR_X) = *(s32 *)(cameraVector + CAMERA_VECTOR_X);
    viewVector = func_020bf3fc();
    cameraVector = func_020bed24();
    *(s32 *)(viewVector + CAMERA_VECTOR_Y) = *(s32 *)(cameraVector + CAMERA_VECTOR_Y);
    viewVector = func_020bf3fc();
    cameraVector = func_020bed24();
    *(s32 *)(viewVector + CAMERA_VECTOR_Z) = *(s32 *)(cameraVector + CAMERA_VECTOR_Z);

    if ((flags & BATTLE_CAMERA_APPLY_TARGET) != 0) {
        viewVector = func_020bf408();
        cameraVector = func_020bed34();
        *(s32 *)(viewVector + CAMERA_VECTOR_X) = *(s32 *)(cameraVector + CAMERA_VECTOR_X);
        viewVector = func_020bf408();
        cameraVector = func_020bed34();
        *(s32 *)(viewVector + CAMERA_VECTOR_Z) = *(s32 *)(cameraVector + CAMERA_VECTOR_Z);
        viewVector = func_020bf408();
        cameraVector = func_020bed34();
        *(s32 *)(viewVector + CAMERA_VECTOR_Y) = *(s32 *)(cameraVector + CAMERA_VECTOR_Y);
    }

    if (preserveTargetHeight == 0) {
        viewVector = func_020bf408();
        cameraVector = func_020bed44();
        *(s32 *)(viewVector + CAMERA_VECTOR_Y) = *(s32 *)(viewVector + CAMERA_VECTOR_Y) + *(s32 *)(cameraVector + CAMERA_VECTOR_Y);
    }
    func_02108240();
}

/* Get one of the three camera linear-motion tracks, or NULL for an invalid index. */
void *func_020bf308(u32 trackIndex) {
    if (trackIndex >= FIELD_CAMERA_LINEAR_TRACK_COUNT) {
        return NULL;
    }
    return func_020becfc() + FIELD_CAMERA_LINEAR_TRACKS + trackIndex * FIELD_CAMERA_LINEAR_TRACK_BYTES;
}

