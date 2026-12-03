/* 10 functions from 0x020F36B0 to 0x020F46A0 (main), found by ds-decomp. */
#include "common.h"
#include "camera_motion.h"
static inline s32 positionSide(const s32 *target, const s32 *current) {
s32 z = target[2]-current[2]>=0;
s32 x = target[0]-current[0]>=0;
s32 y = target[1]-current[1]>=0;
return x | (y<<1) | (z<<2);
}

typedef struct UnkF_020f36b0 {
    u8 unk00[4];
    u16 unk04;
} UnkF_020f36b0;

typedef struct UnkE_020f36b0 {
    u16 count;
    u8 unk02[2];
    UnkF_020f36b0 *items;
} UnkE_020f36b0;

extern s32 func_0201f884(s32);
extern s32 func_02020888(s32, s32);
extern s32 func_020201f4(s32, s32);
extern s32 func_0201ff0c(s32);

extern void func_020f4668(void *);
extern s32 func_020f3fcc(u8 *, s32, s32);
extern void *func_0210c518(u32, void *);
extern void func_02008e68(s32, void *, s32);
extern s32 func_02107d58(u32, u16, u16);
extern void func_0210d9e4(void *);
extern void func_0210da14(void *);
extern void func_0210c5dc(void *);

extern u32 data_02155c3c;
extern u8 *data_02155984;

typedef struct { u32 a, b, c; } Trip;
typedef struct {u8 flipY:1;u8 flipX:1;u8 rest:6;} SpriteFlipFlags;

typedef struct {
    u16 field_0;
    u16 field_2;
    u32 field_4;
} Unk_02151fc8;

extern u8 gCameraYaw[];

typedef struct {
    u8 field_0;
    u8 pad[3];
    void *field_4;
} Unk_02160c34;

extern Unk_02160c34 data_02160c34;

extern void func_020f4210(void);

extern void func_020e9dc0(void);
extern void func_0211a4c0(void *, u32, u32);
extern u8 *data_02160a6c;
extern u8 data_021612c8[], data_02170248[], data_02170204[], data_02162834[];
extern void func_02002028(s32);
extern long long func_02001fd0(void);
extern void func_021205ec(s32,void *,s32);
extern void func_0211a4d4(void *,s32,s32),func_02119da4(void *),func_02119f1c(void);
extern void func_0211a178(s32,s32,s32),func_0211a26c(s32,s32,s32);
extern void func_02119eb8(void *),func_0211a128(void),func_02119e4c(void);
extern s32 func_02013630(s32);
extern void func_02117be0(void *,s32);
extern void *func_021176b0(void *,u16);
extern void func_02118eec(void *,s32),func_02118ed0(void *,s32,s32),func_02118eb4(void *,u16),func_02118e94(void *,s32,s32);
static inline void ProjectSpritePosition(const s32 *pos,s32 *outX,s32 *outY) {
const s32 *m=(s32 *)data_02170248,*p=(s32 *)data_02170204;
s32 x,y,z;
s32 px,py,sx,sy;
long long inv;
x=m[9]+(s32)(((long long)pos[0]*m[0]+(long long)pos[1]*m[3]+(long long)pos[2]*m[6])>>12);
y=m[10]+(s32)(((long long)pos[0]*m[1]+(long long)pos[1]*m[4]+(long long)pos[2]*m[7])>>12);
z=m[11]+(s32)(((long long)pos[0]*m[2]+(long long)pos[1]*m[5]+(long long)pos[2]*m[8])>>12);
func_02002028(p[15]+(s32)(((long long)x*p[3]+(long long)y*p[7]+(long long)z*p[11])>>12));
px=p[12]+(s32)(((long long)x*p[0]+(long long)y*p[4]+(long long)z*p[8])>>12);
py=p[13]+(s32)(((long long)x*p[1]+(long long)y*p[5]+(long long)z*p[9])>>12);
inv=func_02001fd0();
sy=(s32)((inv*py+0x80000000LL)>>32);
sy=(sy+4096)>>1;
sy=((sy<<7)+(sy<<6)+2048)>>12;
sx=(s32)((inv*px+0x80000000LL)>>32);
sx=((((sx+4096)>>1)<<8)+2048)>>12;
sy=192-sy;
*outX=sx;*outY=sy;
}
#pragma optimization_level 3
#pragma opt_strength_reduction off

extern void func_020020f8(void *,void *,void *);
extern void func_020f4774(u32,u8);
#pragma push
#pragma optimization_level 4

#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
/* Advance camera tracking, distance, yaw and pitch, snapping completed motion to its target. */
void func_020f4210(void){
    s32 sideBefore=0,zeroVelocity=0,zeroValue=0,cameraChanged=0;
    s32 *camera;
    s32 *motion=(s32 *)data_02160c34.field_4;
    s32 angleStep,nextAngleStep;
    u16 currentAngle,targetAngle;
    Unk_02151fc8 *orbit;
    s32 sideAfter;
    if(*(u16 *)((u8 *)motion+0x38)==0){
        {
            u32 moving=*(u32 *)((u8 *)motion+0x2c)|*(u32 *)((u8 *)motion+0x30)|*(u32 *)((u8 *)motion+0x34);
            if(moving!=0){
                camera=(s32 *)data_02155984;
                cameraChanged=((s32)(*(u32 *)((u8 *)motion+0x20)-*(u32 *)((u8 *)camera+0x20))>=0) | (((s32)(*(u32 *)((u8 *)motion+0x24)-*(u32 *)((u8 *)camera+0x24))>=0)<<1) | (((s32)(*(u32 *)((u8 *)motion+0x28)-*(u32 *)((u8 *)camera+0x28))>=0)<<2);
                func_020020f8(camera+8,(s32 *)((u8 *)motion+0x2c),camera+8);
                camera=(s32 *)data_02155984;
                motion=(s32 *)data_02160c34.field_4;
                sideAfter=((s32)(*(u32 *)((u8 *)motion+0x20)-*(u32 *)((u8 *)camera+0x20))>=0) | (((s32)(*(u32 *)((u8 *)motion+0x24)-*(u32 *)((u8 *)camera+0x24))>=0)<<1) | (((s32)(*(u32 *)((u8 *)motion+0x28)-*(u32 *)((u8 *)camera+0x28))>=0)<<2);
                if(cameraChanged!=sideAfter){
                    motion=*(s32 *volatile *)&data_02160c34.field_4;
                    *(Trip *)((u8 *)camera+0x20)=*(Trip *)((u8 *)motion+0x20);
                    *(u32 *)((u8 *)motion+0x2c)=sideBefore;
                    *(u32 *)((u8 *)motion+0x30)=sideBefore;
                    *(u32 *)((u8 *)motion+0x34)=sideBefore;
                }
                cameraChanged=1;
            }
        }
    }
    else if(*(u16 *)((u8 *)motion+0x38)&1){
        func_020f4774(*(u32 *)((u8 *)motion+0x3c),*((u8 *)motion+0x40));
        motion=(s32 *)data_02160c34.field_4;
        {
            u32 moving=*(u32 *)((u8 *)motion+0x2c)|*(u32 *)((u8 *)motion+0x30)|*(u32 *)((u8 *)motion+0x34);
            if(moving!=0){
                s32 distance=0;
                long axisDistance;
                camera=(s32 *)data_02155984;
                sideBefore=((s32)(*(u32 *)((u8 *)motion+0x20)-*(u32 *)((u8 *)camera+0x20))>=0) | (((s32)(*(u32 *)((u8 *)motion+0x24)-*(u32 *)((u8 *)camera+0x24))>=0)<<1) | (((s32)(*(u32 *)((u8 *)motion+0x28)-*(u32 *)((u8 *)camera+0x28))>=0)<<2);
                func_020020f8(camera+8,(s32 *)((u8 *)motion+0x2c),camera+8);
                {
                    s32 *camera=(s32 *)data_02155984;
                    s32 *trackingMotion=(s32 *)data_02160c34.field_4;
                    sideAfter=((s32)(*(u32 *)((u8 *)trackingMotion+0x20)-*(u32 *)((u8 *)camera+0x20))>=0) | (((s32)(*(u32 *)((u8 *)trackingMotion+0x24)-*(u32 *)((u8 *)camera+0x24))>=0)<<1) | (((s32)(*(u32 *)((u8 *)trackingMotion+0x28)-*(u32 *)((u8 *)camera+0x28))>=0)<<2);
                    axisDistance=*(s32 *)((u8 *)trackingMotion+32)-*(s32 *)((u8 *)camera+32);
                    distance+=(axisDistance<0?-axisDistance:axisDistance);
                    axisDistance=*(s32 *)((u8 *)trackingMotion+36)-*(s32 *)((u8 *)camera+36);
                    distance+=(axisDistance<0?-axisDistance:axisDistance);
                    axisDistance=*(s32 *)((u8 *)trackingMotion+40)-*(s32 *)((u8 *)camera+40);
                    distance+=(axisDistance<0?-axisDistance:axisDistance);
                    if(sideBefore!=sideAfter || distance<CAMERA_TRACKING_SNAP_DISTANCE){
                        trackingMotion=*(s32 *volatile *)&data_02160c34.field_4;
                        *(Trip *)((u8 *)camera+0x20)=*(Trip *)((u8 *)trackingMotion+0x20);
                        *(u32 *)((u8 *)trackingMotion+0x2c)=zeroVelocity;
                        *(u32 *)((u8 *)trackingMotion+0x30)=zeroVelocity;
                        *(u32 *)((u8 *)trackingMotion+0x34)=zeroVelocity;
                        trackingMotion=(s32 *)data_02160c34.field_4;
                        *(u16 *)((u8 *)trackingMotion+0x38)&=0xfffe;
                        trackingMotion=(s32 *)data_02160c34.field_4;
                        *(u32 *)((u8 *)trackingMotion+0x3c)=zeroVelocity;
                    }
                }
                cameraChanged=1;
            }
        }
    }
    motion=(s32 *)data_02160c34.field_4;
    orbit=(Unk_02151fc8 *)gCameraYaw;
    if(*(u16 *)((u8 *)motion+0x4c)){
        orbit->field_4+=*(u32 *)((u8 *)motion+0x48);
        --*(u16 *)((u8 *)motion+0x4c);
        motion=(s32 *)data_02160c34.field_4;
        if(*(u16 *)((u8 *)motion+0x4c)==0){
            orbit->field_4=*(u32 *)((u8 *)motion+0x48);
            *(u32 *)((u8 *)motion+0x44)=zeroValue;
        }
    }
    motion=(s32 *)data_02160c34.field_4;
    if(*(u16 *)((u8 *)motion+26)){
        angleStep=*(u16 *)((u8 *)motion+26);
        targetAngle=*(u16 *)((u8 *)motion+24),currentAngle=orbit->field_0;
        if(currentAngle<targetAngle){
            if(targetAngle-currentAngle>=CAMERA_HALF_TURN)goto negate0;
        }
        else{
            if(currentAngle-targetAngle<CAMERA_HALF_TURN){
                negate0: angleStep=-angleStep;
            }
        }
        orbit->field_0+=(u16)angleStep;
        {
            s32 *motionReloaded=(s32 *)data_02160c34.field_4;
            targetAngle=*(u16 *)((u8 *)motionReloaded+24);
            currentAngle=*(volatile u16 *)&orbit->field_0;
            nextAngleStep=*(u16 *)((u8 *)motionReloaded+26);
            if(currentAngle<targetAngle){
                if(targetAngle-currentAngle>=CAMERA_HALF_TURN)goto negate1;
            }
            else{
                if(currentAngle-targetAngle<CAMERA_HALF_TURN){
                    negate1: nextAngleStep=-nextAngleStep;
                }
            }
        }
        if(angleStep!=nextAngleStep){
            *(u16 *)((u8 *)motion+26)=zeroValue;
            motion=(s32 *)data_02160c34.field_4;
            orbit->field_0=*(u16 *)((u8 *)motion+24);
        }
        cameraChanged=1;
    }
    if(*(u16 *)((u8 *)motion+30)){
        angleStep=*(u16 *)((u8 *)motion+30);
        targetAngle=*(u16 *)((u8 *)motion+28),currentAngle=orbit->field_2;
        if(currentAngle<targetAngle){
            if(targetAngle-currentAngle>=CAMERA_HALF_TURN)goto negate2;
        }
        else{
            if(currentAngle-targetAngle<CAMERA_HALF_TURN){
                negate2: angleStep=-angleStep;
            }
        }
        orbit->field_2+=(u16)angleStep;
        {
            s32 *motionReloaded=(s32 *)data_02160c34.field_4;
            targetAngle=*(u16 *)((u8 *)motionReloaded+28);
            currentAngle=*(volatile u16 *)&orbit->field_2;
            nextAngleStep=*(u16 *)((u8 *)motionReloaded+30);
            if(currentAngle<targetAngle){
                if(targetAngle-currentAngle>=CAMERA_HALF_TURN)goto negate3;
            }
            else{
                if(currentAngle-targetAngle<CAMERA_HALF_TURN){
                    negate3: nextAngleStep=-nextAngleStep;
                }
            }
        }
        if(angleStep!=nextAngleStep){
            *(u16 *)((u8 *)motion+30)=zeroValue;
            motion=(s32 *)data_02160c34.field_4;
            orbit->field_2=*(u16 *)((u8 *)motion+28);
        }
        cameraChanged=1;
    }
    if(cameraChanged)func_02107d58(orbit->field_4,orbit->field_2,orbit->field_0);
}
#pragma pop
