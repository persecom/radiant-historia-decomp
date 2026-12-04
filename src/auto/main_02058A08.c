/* 8 functions from 0x02058A08 to 0x02059888 (main), found by ds-decomp. */
#include "common.h"
#include "field_camera_effect.h"
typedef struct { s32 x,y,z; } Vec3_02059888;
extern u8 *data_02160204;
extern void *func_020bf308(s32);
extern void func_020bf344(void *, Vec3_02059888 *, Vec3_02059888 *, s32);
extern u8 *gFieldMgr;
extern s32 data_02162884[],data_02162814[];
extern u8 *func_02044f70(void);
extern void func_02044f80(void);
extern u8 *func_020f0a5c(s32);
extern u8 *func_020f0aa4(s32);
extern void func_020f0154(s32);
extern void func_020f0898(Vec3_02059888,s32,u16);
extern void func_020bebc8(u16);
extern void func_020bec04(u16);
extern void func_020bec90(u16);
extern void func_020bedb4(u8 *, s32, u16, u16, s32, s32);
extern u8 *func_020befb4(void);
extern void func_0210d27c(s32);
extern void func_020468e0(u8);
extern u8 *data_02160af0;
extern u8 *data_0216020c;
extern u8 *data_021600ac;

extern s32 func_020bf3a0(void *, f32);
extern void func_020bf330(void *);
extern s32 *func_020bed24(void);
extern s32 func_020bf118(s32 *, u8 *, s32, f32);
extern void func_020befc4(void *);
extern void func_020bed54(s32, s32);
extern u8 *func_020bed94(void);
extern s32 func_020bedf8(u8 *);
extern u8 *func_020becfc(void);
void func_020befd8(void *,void *,s32);
/* Set up the scripted camera path and scene actors, then advance the intro fade and exit phases. */
void func_02058a08(void) {
    Vec3_02059888 cameraPath[4];
    u8 *sceneObject,*cameraState,*fieldActor=0;
    s32 enabled=1;
    switch(*(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)){
        case CAMERA_INTRO_SETUP:
        *(s32*)(data_0216020c+148)=0;
        *(s32*)(*(u8* volatile*)&data_0216020c+152)=0x15a000;
        *(s32*)(*(u8* volatile*)&data_0216020c+0)=0xbe000;
        *(s32*)(*(u8* volatile*)&data_0216020c+16)=0;
        *(s32*)(*(u8* volatile*)&data_0216020c+8)=0x17c000;
        *(u16*)(*(u8* volatile*)&data_0216020c+142)=1495;
        *(s32*)(*(u8* volatile*)&data_0216020c+128)=160;
        *(s32*)(*(u8* volatile*)&data_0216020c+132)=29;
        *(s32*)(*(u8* volatile*)&data_0216020c+172)=0;
        *(s32*)(*(u8* volatile*)&data_0216020c+180)=0;
        *(s32*)(*(u8* volatile*)&data_0216020c+176)=0;
        func_020bec90(*(u16 *)(data_0216020c+0x8e));
        func_020bebc8((u16)*(s32 *)(data_0216020c+0x80));
        func_020bec04((u16)*(s32 *)(data_0216020c+0x84));
        data_0216020c[0xd8]=enabled;
        func_020bed24()[0]=0x77000;
        func_020bed24()[1]=0xe1000;
        func_020bed24()[2]=-0x3a3000;
        func_020beda0(func_020bed94());
        func_020befc4(func_020befb4());
        cameraPath[0].x=119;
        cameraPath[0].y=225;
        cameraPath[0].z=-931;
        cameraPath[1].x=40;
        cameraPath[1].y=380;
        cameraPath[1].z=-900;
        cameraPath[2].x=120;
        cameraPath[2].y=450;
        cameraPath[2].z=-880;
        cameraPath[3].x=-259;
        cameraPath[3].y=719;
        cameraPath[3].z=-850;
        func_020befd8(func_020befb4(),cameraPath,700);
        sceneObject=func_020f0a5c(0x3e4);
        sceneObject[0x45]=2;
        func_020f0154(0x2764);
        func_020f0898(*(Vec3_02059888*)(sceneObject+4),0x2764,0x1f5);
        sceneObject=func_020f0aa4(0x1f5);
        *(u32*)(sceneObject+20)|=0x11;
        goto nextActor;
        positionActor:
        if(*(u16*)(fieldActor+0x90)==0x1f5){
            *(s32*)(fieldActor+0)=0x10f000;
            *(s32*)(fieldActor+4)=0x43000;
            *(s32*)(fieldActor+8)=0xf7000;
        }
        if(*(u16*)(fieldActor+0x90)==0x1f6){
            *(s32*)(fieldActor+0)=0xa4000;
            *(s32*)(fieldActor+4)=0x4d000;
            *(s32*)(fieldActor+8)=0xed000;
        }
        nextActor:
        fieldActor=fieldActor ? *(u8**)(fieldActor+*(u16*)(gFieldMgr+0x6e)+4):*(u8**)(gFieldMgr+0x64);
        if(fieldActor)goto positionActor;
        *(s16 *)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET)=0;
        *(u16 *)(*(u8* volatile*)&data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=4;
        func_020bed54(4,1);
        break;
        case CAMERA_INTRO_FINISH_FADE:
        sceneObject=func_020f0aa4(0x1f5);
        *(u32 *)(sceneObject+20)|=0x11;
        func_02109828();
        *(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=enabled;
        break;
        case CAMERA_INTRO_RESTART:
        *(s16 *)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET)=0;
        *(u16 *)(*(u8* volatile*)&data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=4;
        break;
        case CAMERA_INTRO_PREPARE_FADE:
        func_020468e0(enabled);
        *(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=7;
        break;
        case CAMERA_INTRO_FADE:
        ++*(s16 *)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET);
        cameraState=*(u8* volatile*)&data_0216020c;
        if(*(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)>CAMERA_INTRO_FADE_FRAMES)*(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)=CAMERA_INTRO_FADE_FRAMES;
        cameraState=data_0216020c;
        data_02162884[0]=(*(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)*16)/CAMERA_INTRO_FADE_FRAMES-16;
        data_02162814[0]=(*(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)*16)/CAMERA_INTRO_FADE_FRAMES-16;
        if(*(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)==CAMERA_INTRO_FADE_FRAMES){
            *(s16 *)(cameraState+CAMERA_INTRO_TIMER_OFFSET)=0;
            *(u16 *)(*(u8* volatile*)&data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=2;
        }
        break;
        case CAMERA_INTRO_EXIT:
        data_02160204[0x11f]=data_0216020c[0xc1];
        *(s32 *)(data_021600ac+0xc)=enabled;
        data_02160204[0xd8]=18;
        break;
        case CAMERA_INTRO_SHOW_ACTOR:
        func_020f0a5c(0x3e4)[0x45]=enabled;
        *(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=5;
        break;
    }
}

/* Position the intro actors and camera, then run the thirty-frame fade and exit sequence. */
void func_02058e08(void) {
u8 *fieldActor=0; u8 *sequenceState=func_02044f70(); u8 *sceneObject;
switch(*(u32*)(sequenceState+16)){
case CAMERA_INTRO_SETUP:
*(s32*)(*(u8* volatile*)&data_0216020c+148)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+152)=1417216;
*(s32*)(*(u8* volatile*)&data_0216020c+0)=778240;
*(s32*)(*(u8* volatile*)&data_0216020c+16)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+8)=1556480;
*(u16*)(*(u8* volatile*)&data_0216020c+142)=1495;
*(s32*)(*(u8* volatile*)&data_0216020c+128)=160;
*(s32*)(*(u8* volatile*)&data_0216020c+132)=29;
*(s32*)(*(u8* volatile*)&data_0216020c+172)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+180)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+176)=0;
sceneObject=func_020f0a5c(0x3e4);func_020f0154(0x2764);func_020f0898(*(Vec3_02059888*)(sceneObject+4),0x2764,0x1f5);
sceneObject=func_020f0aa4(0x1f5);*(u32*)(sceneObject+20)|=0x11;
if(*(u8**)(*(u8**)sceneObject+0x100)) **(s32**)(*(u8**)sceneObject+0x100)=0x320000;
func_020bed54(1,1);
*(s16*)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET)=0;*(u32*)(sequenceState+16)=4;
*(u8*)(data_0216020c+0xd8)=1;
func_020bebc8((u16)*(u32*)(data_0216020c+0x80));
func_020bec04((u16)*(u32*)(data_0216020c+0x84));
func_020bec90(*(u16*)(data_0216020c+0x8e));
goto next;
loop:
*(s32*)(fieldActor+0)=0xd3000;*(s32*)(fieldActor+4)=0xa000;*(s32*)(fieldActor+8)=0xc1000;
if(*(u16*)(fieldActor+0x90)==0x1f5){*(s32*)(fieldActor+0)=0x10f000;*(s32*)(fieldActor+4)=0x43000;*(s32*)(fieldActor+8)=0xf7000;}
if(*(u16*)(fieldActor+0x90)==0x1f6){*(s32*)(fieldActor+0)=0xa4000;*(s32*)(fieldActor+4)=0x4d000;*(s32*)(fieldActor+8)=0xed000;}
next:
fieldActor = fieldActor ? *(u8**)(fieldActor+*(u16*)(gFieldMgr+0x6e)+4) : *(u8**)(gFieldMgr+0x64);
if(fieldActor) goto loop;
func_020468e0(1);break;
case CAMERA_INTRO_FINISH_FADE:*(u32*)(data_021600ac+16)=7;*(u32*)(sequenceState+16)=1;break;
case CAMERA_INTRO_RESTART:*(s16*)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET)=30;*(u32*)(sequenceState+16)=4;break;
case CAMERA_INTRO_PREPARE_FADE:func_020468e0(0);*(u32*)(data_021600ac+16)=12;*(u32*)(sequenceState+16)=5;break;
case CAMERA_INTRO_FADE:
++*(s16*)(*(u8* volatile*)&data_0216020c+CAMERA_INTRO_TIMER_OFFSET);
sceneObject=*(u8* volatile*)&data_0216020c;
if(*(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)>30) *(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)=30;
sceneObject=data_0216020c;
data_02162884[0]=(*(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)*16)/30-16;
data_02162814[0]=(*(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)*16)/30-16;
if(*(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)==30){*(s16*)(sceneObject+CAMERA_INTRO_TIMER_OFFSET)=0;*(u32*)(sequenceState+16)=2;}
break;
case CAMERA_INTRO_EXIT:func_02044f80();*(u32*)(sequenceState+16)=1;break;
}
}

void func_02059128(void){
/* Initialize the alternate camera path and scene actor, then fade out and leave the intro. */
Vec3_02059888 cameraPath[4];
u8 *sceneObject,*sceneState;
s32 enabled=1;
switch(*(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)){
case CAMERA_INTRO_SETUP:
*(s32*)(data_0216020c+148)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+152)=0x15a000;
*(s32*)(*(u8* volatile*)&data_0216020c+0)=0xbe000;
*(s32*)(*(u8* volatile*)&data_0216020c+16)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+8)=0x17c000;
*(u16*)(*(u8* volatile*)&data_0216020c+142)=1495;
*(s32*)(*(u8* volatile*)&data_0216020c+128)=160;
*(s32*)(*(u8* volatile*)&data_0216020c+132)=29;
*(s32*)(*(u8* volatile*)&data_0216020c+172)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+180)=0;
*(s32*)(*(u8* volatile*)&data_0216020c+176)=0;
data_0216020c[0xd8]=enabled;
cameraPath[0].x=211;cameraPath[0].y=10;cameraPath[0].z=193;cameraPath[1].x=247;cameraPath[1].y=252;cameraPath[1].z=612;
func_020bf344(func_020bf308(0),&cameraPath[0],&cameraPath[1],150);
cameraPath[0].x=-126;cameraPath[0].y=354;cameraPath[0].z=-931;cameraPath[1].x=-126;cameraPath[1].y=488;cameraPath[1].z=-931;
func_020bf344(func_020bf308(enabled),&cameraPath[0],&cameraPath[1],60);
func_020bed24()[0]=-0x7e000;
func_020bed24()[1]=0x162000;
func_020bed24()[2]=-0x3a3000;
sceneObject=func_020f0a5c(0x3e4);func_020f0154(0x2764);func_020f0898(*(Vec3_02059888*)(sceneObject+4),0x2764,0x1f5);
sceneObject=func_020f0aa4(0x1f5);*(u32*)(sceneObject+20)|=0x11;
sceneState=*(u8 **)(*(u8 **)sceneObject+0x100);if(sceneState) *(s32 *)sceneState=0x320000;
data_02162884[0]=0;data_02162814[0]=0;
*(s32 *)(func_020becfc()+0x100)=200;
*(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=enabled;
break;
case CAMERA_INTRO_FINISH_FADE:
func_020f0a5c(0x3e4)[0x45]=enabled;
*(s32 *)(data_021600ac+0x10)=0;func_020468e0(0);
*(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=3;break;
case CAMERA_INTRO_RESTART:*(s16 *)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET)=60;break;
case CAMERA_INTRO_PREPARE_FADE:func_020468e0(enabled);*(u16 *)(data_0216020c+CAMERA_INTRO_PHASE_OFFSET)=5;break;
case CAMERA_INTRO_FADE:
--*(s16 *)(data_0216020c+CAMERA_INTRO_TIMER_OFFSET);
sceneState=*(u8* volatile*)&data_0216020c;
if(*(s16 *)(sceneState+CAMERA_INTRO_TIMER_OFFSET)<0)*(s16 *)(sceneState+CAMERA_INTRO_TIMER_OFFSET)=0;
sceneState=data_0216020c;
data_02162884[0]=(*(s16 *)(sceneState+CAMERA_INTRO_TIMER_OFFSET)*16)/60-16;
data_02162814[0]=(*(s16 *)(sceneState+CAMERA_INTRO_TIMER_OFFSET)*16)/60-16;
if(*(s16 *)(sceneState+CAMERA_INTRO_TIMER_OFFSET)==0)*(u16 *)(sceneState+CAMERA_INTRO_PHASE_OFFSET)=6;
break;
case CAMERA_INTRO_EXIT:data_02160204[0x11f]=data_0216020c[0xc1];*(s32 *)(data_021600ac+0xc)=enabled;data_02160204[0xd8]=18;break;
}}

/* Advance the camera Bezier path and clear its active flag after completion. */
s32 func_02059460(u8 *path) {
    if (((FieldCameraPath *)path)->fraction < 1.0f) {
        ((FieldCameraPath *)path)->fraction += 1.0f / ((FieldCameraPath *)path)->durationFrames;
        if (((FieldCameraPath *)path)->fraction > 1.0f) {
            ((FieldCameraPath *)path)->fraction = 1.0f;
        }
        if (func_020bf118(func_020bed24(), (u8 *)((FieldCameraPath *)path)->controlPoints, FIELD_CAMERA_PATH_POINT_COUNT, ((FieldCameraPath *)path)->fraction) != 0) {
            func_020bed24()[0] <<= FIELD_CAMERA_FX_SHIFT;
            func_020bed24()[1] <<= FIELD_CAMERA_FX_SHIFT;
            func_020bed24()[2] <<= FIELD_CAMERA_FX_SHIFT;
        }
    } else {
        func_020befc4(path);
        func_020bed54(FIELD_CAMERA_EFFECT_PATH, 0);
        return 0;
    }
    return 1;
}

s32 func_0205951c(void) {
    /* Apply timed shake to the path result or saved camera position until it expires. */
    u8 *shake = func_020bed94();
    if (*(s32 *)(shake + TIMED_SHAKE_DURATION) > 0) {
        if (func_020bedf8(shake) == 1) {
            s32 cameraX, cameraY;
            if (*(u16 *)(func_020becfc() + FIELD_CAMERA_EFFECT_FLAGS) & FIELD_CAMERA_EFFECT_PATH) {
                cameraX = func_020bed24()[0] + (*(s16 *)(shake + TIMED_SHAKE_OFFSET_X) << 12);
                cameraY = func_020bed24()[1] + (*(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) << 12);
            } else {
                cameraX = *(s32 *)shake + (*(s16 *)(shake + TIMED_SHAKE_OFFSET_X) << 12);
                cameraY = *(s32 *)(shake + 4) + (*(s16 *)(shake + TIMED_SHAKE_OFFSET_Y) << 12);
            }
            func_020bed24()[0] = cameraX; func_020bed24()[1] = cameraY;
        } else { func_020bed54(FIELD_CAMERA_EFFECT_SHAKE, 0); return 0; }
    }
    return 1;
}

/* Advance linear camera motion and return its interpolated position in fixed point. */
s32 func_020595c0(u8 *motion, s32 *position) {
    if (*(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) < 1.0f) {
        *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) += 1.0f / *(f32 *)(motion + FIELD_CAMERA_LINEAR_DURATION);
        if (*(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) > 1.0f) {
            *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) = 1.0f;
        }
        if (func_020bf3a0(motion, *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION)) != 0) {
            position[0] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_X) << FIELD_CAMERA_FX_SHIFT;
            position[1] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_Y) << FIELD_CAMERA_FX_SHIFT;
            position[2] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_Z) << FIELD_CAMERA_FX_SHIFT;
        }
    } else {
        func_020bf330(motion);
        return 0;
    }
    return 1;
}

/* Advance linear camera motion, copy its result to fixed-point coordinates, and clear it when complete. */
s32 func_0205965c(u8 *motion) {
    if (*(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) < 1.0f) {
        *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) += 1.0f / *(f32 *)(motion + FIELD_CAMERA_LINEAR_DURATION);
        if (*(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) > 1.0f) {
            *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION) = 1.0f;
        }
        if (func_020bf3a0(motion, *(f32 *)(motion + FIELD_CAMERA_LINEAR_FRACTION)) != 0) {
            func_020bed24()[0] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_X) << FIELD_CAMERA_FX_SHIFT;
            func_020bed24()[1] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_Y) << FIELD_CAMERA_FX_SHIFT;
            func_020bed24()[2] = *(s32 *)(motion + FIELD_CAMERA_LINEAR_RESULT_Z) << FIELD_CAMERA_FX_SHIFT;
        }
    } else {
        func_020bf330(motion);
        return 0;
    }
    return 1;
}

s32 func_02059700(void) {
    /* Trigger position-dependent camera shake, advance active effects, and finish when they stop. */
    u32 shakeOrigin[3];
    u8 *scene, *sceneObject, *actor, *actorPosition;
    u8 *camera;
    s32 actorX;

    func_020becfc();
    scene = data_02160af0;
    camera = data_0216020c;
    sceneObject = *(u8 **)(scene + 0x64);
    if (sceneObject != NULL && *(u32 *)(sceneObject + 0x10) == 0x3e4) {
        actor = *(u8 **)(sceneObject + 0);
        if (actor != NULL && (actorPosition = *(u8 **)(actor + 0xfc)) != NULL) {
            actorX = *(s32 *)(actorPosition + 0) >> 12;
            if (actorX == 0x21c) {
                shakeOrigin[0] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_X);
                shakeOrigin[1] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_Y);
                shakeOrigin[2] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_Z);
                func_020bedb4(func_020bed94(), (s32)shakeOrigin, 10, 10, 0, 0xc);
            } else if (actorX == 0x2ac) {
                shakeOrigin[0] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_X);
                shakeOrigin[1] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_Y);
                shakeOrigin[2] = *(u32 *)(camera + FIELD_CAMERA_TRACKED_Z);
                func_020bedb4(func_020bed94(), (s32)shakeOrigin, 10, 10, 0, 0x8);
            } else {
                goto updateEffects;
            }
            func_020bed54(2, 1);
            func_0210d27c(0x18);
        }
    }
updateEffects:
    if (*(u16 *)(func_020becfc() + FIELD_CAMERA_EFFECT_FLAGS) & 4) {
        func_02059460(func_020befb4());
    }
    if (*(u16 *)(func_020becfc() + FIELD_CAMERA_EFFECT_FLAGS) & 2) {
        ((s32 (*)(u8 *))func_0205951c)(camera);
    }
    if (*(u16 *)(func_020becfc() + FIELD_CAMERA_EFFECT_FLAGS) & 2) goto effectsActive;
    if (*(u16 *)(func_020becfc() + FIELD_CAMERA_EFFECT_FLAGS) & 4) goto effectsActive;
    func_020bed54(1, 1);
    *(u16 *)(camera + CAMERA_INTRO_TIMER_OFFSET) = 0;
    *(u32 *)(data_021600ac + 0x10) = 0xc;
    func_020468e0(0);
    return 0;
effectsActive:
    return 1;
}

