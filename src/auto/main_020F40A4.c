/* 10 functions from 0x020F36B0 to 0x020F46A0 (main), found by ds-decomp. */
#include "common.h"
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
static inline void SpriteApplyFlip(s32 *sx, s32 *sy, s32 poly, u8 *flagByte) {
if (((SpriteFlipFlags *)flagByte)->flipX) *sx *= poly - 4;
else if (((SpriteFlipFlags *)flagByte)->flipY) *sy *= poly - 4;
}

typedef struct {
    u16 field_0;
    u16 field_2;
    u32 field_4;
} Unk_02151fc8;

extern u8 gCameraYaw[];

typedef struct {
    u8 field_0;
    u8 pad[3];
    void *cameraTask;
} Unk_02160c34;

extern Unk_02160c34 data_02160c34;

extern void func_020f4210(void);

extern void func_020e9dc0(void);
extern void func_0211a4c0(void *, u32, u32);
extern u8 *data_02160a6c;
extern u8 data_021612c8[], data_02162834[];
extern s32 data_02170248[], data_02170204[];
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
const s32 *m=data_02170248;
s32 x,y,z;
s32 px,py,sx,sy;
long long inv;
x=m[9]+(s32)(((long long)pos[0]*m[0]+(long long)pos[1]*m[3]+(long long)pos[2]*m[6])>>12);
y=m[10]+(s32)(((long long)pos[0]*m[1]+(long long)pos[1]*m[4]+(long long)pos[2]*m[7])>>12);
z=m[11]+(s32)(((long long)pos[0]*m[2]+(long long)pos[1]*m[5]+(long long)pos[2]*m[8])>>12);
func_02002028(data_02170204[15]+(s32)(((long long)x*data_02170204[3]+(long long)y*data_02170204[7]+(long long)z*data_02170204[11])>>12));
px=data_02170204[12]+(s32)(((long long)x*data_02170204[0]+(long long)y*data_02170204[4]+(long long)z*data_02170204[8])>>12);
py=data_02170204[13]+(s32)(((long long)x*data_02170204[1]+(long long)y*data_02170204[5]+(long long)z*data_02170204[9])>>12);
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
#pragma opt_peephole off

#pragma optimization_level 3
#pragma opt_strength_reduction off
#pragma opt_peephole off

void func_020f40a4(void) {
    /* Allocate the camera motion task and initialize the default orbit. */
    void *cameraTask;

    if (data_02160c34.cameraTask != NULL) {
        return;
    }
    cameraTask = func_0210c518(FIELD_CAMERA_TASK_SIZE, (void *)data_02155c3c);
    data_02160c34.cameraTask = cameraTask;
    func_02008e68(0, cameraTask, FIELD_CAMERA_TASK_SIZE);
    *(u32 *)(gCameraYaw + 4) = FIELD_CAMERA_DEFAULT_DISTANCE;
    *(u16 *)(gCameraYaw + 2) = FIELD_CAMERA_DEFAULT_PITCH;
    *(u16 *)gCameraYaw = FIELD_CAMERA_DEFAULT_YAW;
    data_02160c34.field_0 = 0;
    func_02107d58(FIELD_CAMERA_DEFAULT_DISTANCE, FIELD_CAMERA_DEFAULT_PITCH, FIELD_CAMERA_DEFAULT_YAW);
    *(void **)data_02160c34.cameraTask = func_020f4210;
    *(u32 *)((u8 *)data_02160c34.cameraTask + 4) = FIELD_CAMERA_TASK_PRIORITY;
    func_0210d9e4(data_02160c34.cameraTask);
}

/* Remove the camera motion task from its queue, free it, and clear the task pointer. */
void func_020f4144(void) {
    func_0210da14(data_02160c34.cameraTask);
    if (data_02160c34.cameraTask != NULL) {
        func_0210c5dc(data_02160c34.cameraTask);
        data_02160c34.cameraTask = NULL;
    }
}

/* Apply pending camera target and yaw changes, then refresh the camera orbit. */
void func_020f4174(void) {
    u8 *cameraTask = ((u8 *)data_02160c34.cameraTask);
    u32 targetChanged = *(u32 *)(cameraTask + 0x2c) | *(u32 *)(cameraTask + 0x30) | *(u32 *)(cameraTask + 0x34);
    if (targetChanged != 0) {
        *(Trip *)(data_02155984 + CAMERA_VIEW_TARGET) = *(Trip *)(cameraTask + 0x20);
        *(u32 *)(cameraTask + 0x2c) = 0;
        *(u32 *)(cameraTask + 0x30) = 0;
        *(u32 *)(cameraTask + 0x34) = 0;
    }
    cameraTask = ((u8 *)data_02160c34.cameraTask);
    if (*(u16 *)(cameraTask + 0x1a) != 0) {
        *(u16 *)(cameraTask + 0x1a) = 0;
        *(u16 *)gCameraYaw = *(u16 *)(((u8 *)data_02160c34.cameraTask) + 0x18);
    }
    func_02107d58(*(u32 *)(gCameraYaw + 4), *(u16 *)(gCameraYaw + 2), *(u16 *)gCameraYaw);
}

extern void func_020020f8(void *,void *,void *);
extern void func_020f4774(u32,u8);
#pragma push
#pragma optimization_level 4
