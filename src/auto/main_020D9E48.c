/* 15 functions from 0x020D9E48 to 0x020DAA60 (main), found by ds-decomp. */
#include "common.h"
extern s32 func_020db864(void *,void *,s32),func_0202c668(void *,s32,s32);
extern u8 *func_02023108(void *);
u8 *func_02064cb8(u32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
extern u8 *data_02160080;

extern u8 *data_02160258;
extern s32 data_02151fcc;
extern u32 gLcgState[3];
extern s32 func_02002404(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160080;
extern void func_020d626c(void *, void *);
extern void func_020223f8(void *, s32);
extern void func_02026ddc(void *);

/* Set the field camera heading from the horizontal direction between two points. */
void func_020d9e48(u32 *origin, u32 *target) {
    s32 deltaX = (s32)target[0] - (s32)origin[0];
    s32 deltaZ = (s32)target[2] - (s32)origin[2];
    *(u16 *)(data_02160258 + FIELD_CAMERA_HEADING) = func_02002404(deltaZ, deltaX);
}

/* Clear camera control bit 0 and distance flag bits 1 and 3. */
void func_020d9e7c(void) {
    u8 *camera = data_02160258;
    *(u32 *)(camera + FIELD_CAMERA_CONTROL_FLAGS) &= ~1;
    *(u32 *)(camera + FIELD_CAMERA_DISTANCE_FLAGS) &= ~2;
    *(u32 *)(camera + FIELD_CAMERA_DISTANCE_FLAGS) &= ~8;
}

BOOL func_020da008(s32);
BOOL func_020d9ea8(u32 requestedFlags,s32 distanceSelector) {
/* Update field-camera distance transitions and report which requested flags remain active. */
u8 *camera=data_02160258;
if(requestedFlags) *(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)|=requestedFlags;
if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&0x80000000) *(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)=0;
if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&2) *(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&=~1;
if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&0x10) *(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&=~8;
if(distanceSelector!=0) {
s32 targetDistance=0;
if(distanceSelector>=0x30) {
if(distanceSelector>0x30 && distanceSelector<=0x88) targetDistance=*(u16 *)(data_02160258+FIELD_CAMERA_BASE_DISTANCE)+*(u16 *)(data_02160258+FIELD_CAMERA_NEAR_INCREMENT);
else if(distanceSelector>0x88) targetDistance=*(u16 *)(data_02160258+FIELD_CAMERA_BASE_DISTANCE)+*(u16 *)(data_02160258+FIELD_CAMERA_FAR_INCREMENT);
}
if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&0x10) {
if(distanceSelector==0x30) targetDistance=*(u16 *)(data_02160258+FIELD_CAMERA_BASE_DISTANCE);
}
if(targetDistance!=0 && !(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&0x20)) {
func_020da008(targetDistance);
*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)|=0x10;
}
}
if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&1) {
data_02151fcc-=0x20000;
if((data_02151fcc>>12)<0x200) {
data_02151fcc=0x200000;
*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&=~1;
}
} else if(*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&8) {
data_02151fcc+=0x20000;
if((data_02151fcc>>12)>*(u16 *)(data_02160258+FIELD_CAMERA_BASE_DISTANCE)) {
data_02151fcc=*(u16 *)(data_02160258+FIELD_CAMERA_BASE_DISTANCE)<<12;
*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&=~8;
}
}
return (*(u32 *)(camera+FIELD_CAMERA_DISTANCE_FLAGS)&requestedFlags)!=0;
}

/* Step the field-camera distance toward the requested distance and report arrival. */
BOOL func_020da008(s32 targetDistance) {
    if (data_02151fcc - targetDistance < 0) {
        data_02151fcc += FIELD_CAMERA_DISTANCE_STEP_FX;
        if (data_02151fcc > (targetDistance << FIELD_CAMERA_FRACTION_BITS)) data_02151fcc = targetDistance << FIELD_CAMERA_FRACTION_BITS;
    } else {
        data_02151fcc -= FIELD_CAMERA_DISTANCE_STEP_FX;
        if (data_02151fcc < (targetDistance << FIELD_CAMERA_FRACTION_BITS)) data_02151fcc = targetDistance << FIELD_CAMERA_FRACTION_BITS;
    }
    return data_02151fcc == (targetDistance << FIELD_CAMERA_FRACTION_BITS);
}

/* Test whether the camera is near its target within the supplied vertical tolerance. */
BOOL func_020da060(s32 verticalTolerance) {
    s32 *cameraPosition = (s32 *)data_02160258;
    s32 deltaX = cameraPosition[FIELD_CAMERA_CURRENT_X_WORD] - cameraPosition[FIELD_CAMERA_TARGET_X_WORD];
    s32 deltaY;
    s32 deltaZ;
    if (deltaX < 0) deltaX = -deltaX;
    deltaY = cameraPosition[FIELD_CAMERA_CURRENT_Y_WORD] - cameraPosition[FIELD_CAMERA_TARGET_Y_WORD];
    if (deltaY < 0) deltaY = -deltaY;
    deltaZ = cameraPosition[FIELD_CAMERA_CURRENT_Z_WORD] - cameraPosition[FIELD_CAMERA_TARGET_Z_WORD];
    if (deltaX < FIELD_CAMERA_TARGET_TOLERANCE_FX && deltaY <= (verticalTolerance << FIELD_CAMERA_FRACTION_BITS)) {
        if (deltaZ < 0) deltaZ = -deltaZ;
        if (deltaZ < FIELD_CAMERA_TARGET_TOLERANCE_FX) {
            return TRUE;
        }
    }
    return FALSE;
}

void func_020da0c8(s32 arg0) {
    data_02151fcc = arg0 << 12;
}

extern s32 func_020d2e14(s32, s32);
extern void func_0202b6ec(void);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202e4cc(void);
extern s32 func_020981fc(u16);
extern void func_02108ffc(void);
extern u16 func_020329d8(void *);
extern void func_020d0a40(s32);
extern u8 *data_0216011c;
extern u8 *data_02160244;
extern u8 *data_02160090;
/* Rebuild battle occupancy and cached turn indices before entering battle flow state 4. */
void func_020da0dc(void) {
    u8 *turnEntry;
    u8 *battleObject;
    u8 objectKind;

    func_020d2e14(3, 1);
    func_0202b6ec();
    func_0202b398();
    func_0202b41c();
    func_0202e4cc();
    if (func_020981fc(6) != 0) {
        *(u16 *)(data_0216011c + BATTLE_UI_PHASE) = *(u16 *)(data_0216011c + BATTLE_UI_SAVED_PHASE);
        *(u16 *)(data_0216011c + BATTLE_UI_MODE) = *(u16 *)(data_0216011c + BATTLE_UI_SAVED_MODE);
    }
    *(u16 *)(data_02160244 + BATTLE_GRID_FIELD_108) = 0;
    *(u16 *)(data_02160244 + BATTLE_GRID_FIELD_108) = 1;
    func_02108ffc();
    turnEntry = *(u8 **)(data_02160090 + BATTLE_CACHED_TURN_LIST);
    while (turnEntry != NULL) {
        battleObject = *(u8 **)(turnEntry + 0);
        if (battleObject != NULL) {
            objectKind = *(u8 *)(battleObject + BATTLE_TURN_OBJECT_KIND);
            if (objectKind == 0) {
                *(u16 *)(turnEntry + BATTLE_CACHED_TURN_INDEX) = func_020329d8(*(void **)(battleObject + BATTLE_TURN_OBJECT_UNIT));
            } else if (objectKind == 3) {
                *(u16 *)(turnEntry + BATTLE_CACHED_TURN_INDEX) = func_020329d8(*(void **)(battleObject + BATTLE_TURN_OBJECT_UNIT));
            } else {
                *(u16 *)(turnEntry + BATTLE_CACHED_TURN_INDEX) = BATTLE_CACHED_TURN_FALLBACK;
            }
        }
        turnEntry = *(u8 **)(turnEntry + BATTLE_CACHED_TURN_NEXT);
    }
    func_020d0a40(4);
}

#pragma push
#pragma opt_propagation off
