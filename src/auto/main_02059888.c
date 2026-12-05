/* 6 functions from 0x02059888 to 0x0205A83C (main), found by ds-decomp. */
#include "common.h"
#include "scene_skip_fade.h"
#include "actor_motion.h"
extern u16 data_021626aa[];
extern u8 *data_021600b0;
extern s32 func_020595c0(void *,void *);
extern void func_0210d27c(s32);
extern s32 func_02064b84(s32,s32,s32,s32);

extern u8 *data_02160a74;
extern u8 *data_021600ac;
extern u8 *data_0216020c;
extern s32 data_02162884[];
extern s32 data_02162814[];
typedef struct {
    s32 x, y, z;
} Vec3_02059888;
extern void func_020e4c38(void);
extern void func_020e86c0(s32);
extern void *func_020bf308(s32);
extern void func_020bf344(void *, s32 *, s32 *, s32);
extern void func_020bed54(s32, s32);
extern u8 *func_020becfc(void);
extern void func_020477dc(void *, s32, s32);
extern u8 *func_02044f70(void);
extern u8 *func_020bed44(void);
extern u8 *func_020f0a5c(s32);
extern void func_020f0154(s32);
extern void func_020f0898();
extern u8 *func_020f0aa4(s32);
extern u8 *func_020bed24(void),*func_020bed34(void);
extern void func_020bf330(void *);
extern s32 func_0205965c(void *);
extern void func_0206e8f0(s32,void *,s32);
/* Initialize the opening scene transition, spawning its model and setting two camera tracks. */
void func_02059888(void) {
    u8 *player = *(u8 **)(data_021600ac + 0x68);
    s32 trackEnd[3];
    s32 trackStart[3];
    u8 *transition;
    u8 *sourceMarker;
    u8 *modelInstance;

    if (!(*(u32 *)(func_02044f70() + 0xc) & 0x20) && !(*(u32 *)(func_02044f70() + 0xc) & 0x10)) {
        *(u16 *)(player + 0x9a) = 0x1f;
        *(u32 *)(player + 0x80) |= 0x40000;
        *(u16 *)(data_0216020c + 0xba) = 0;
        func_020bed54(0x200, 1);
        return;
    }

    transition = data_0216020c;
    *(s32 *)(transition + 0x94) = 0;
    *(s32 *)(transition + 0x98) = 0x15a000;
    *(s32 *)(transition + 0) = 0xbe000;
    *(s32 *)(transition + 0x10) = 0;
    *(s32 *)(transition + 8) = 0x17c000;
    *(u16 *)(transition + 0x8e) = 0x5d7;
    *(s32 *)(transition + 0x80) = 0xa0;
    *(s32 *)(transition + 0x84) = 0x1d;
    *(s32 *)(transition + 0xac) = 0;
    *(s32 *)(transition + 0xb4) = 0;
    *(s32 *)(transition + 0xb0) = 0;
    data_02162884[0] = 0;
    data_02162814[0] = 0;
    *(u16 *)(transition + 0xbe) = 2;

    *(s32 *)(func_020bed44() + 4) = -0x25000;
    sourceMarker = func_020f0a5c(SCENE_OPENING_MARKER_ID);
    func_020f0154(SCENE_OPENING_MODEL_ID);
    func_020f0898(*(Vec3_02059888 *)(sourceMarker + 4), SCENE_OPENING_MODEL_ID, SCENE_OPENING_INSTANCE_ID);
    modelInstance = func_020f0aa4(SCENE_OPENING_INSTANCE_ID);
    *(u32 *)(modelInstance + 0x14) |= 0x11;
    if (*(u8 **)(*(u8 **)modelInstance + 0x100) != NULL) {
        **(s32 **)(*(u8 **)modelInstance + 0x100) = 0x320000;
    }

    trackStart[0] = 0xd3;
    trackStart[1] = 0xa;
    trackStart[2] = 0xc1;
    trackEnd[0] = 0xe9;
    trackEnd[1] = 0xfc;
    trackEnd[2] = 0x264;
    func_020bf344(func_020bf308(0), trackStart, trackEnd, SCENE_OPENING_CAMERA_FRAMES);

    trackStart[0] = -0x7e;
    trackStart[1] = 0x162;
    trackStart[2] = -0x3a3;
    trackEnd[0] = -0x7e;
    trackEnd[1] = 0x1e8;
    trackEnd[2] = -0x3a3;
    func_020bf344(func_020bf308(1), trackStart, trackEnd, SCENE_OPENING_TARGET_FRAMES);

    *(u16 *)(func_020becfc() + 0xd8) = 0;
    func_020bed54(8, 1);
    func_020bed54(0x10, 1);
    func_020477dc(player, 1, 0);
    *(s32 *)(func_020becfc() + 0x100) = 0;
    *(u16 *)(player + 0x92) = 0;
}

s32 func_02059abc(void) {
s32 v2[3],v1[3];
s32 zero=0;
s32 *scale;
u8 *p,*obj;
s32 exiting=0;
obj=*(u8**)(data_021600ac+0x68);
func_020becfc();
p=data_0216020c;
scale=*(s32**)(*(u8**)func_020f0aa4(501)+0x100);
if(*(u16*)(func_020becfc()+0xd8)&0x400)exiting=1;
if(*(u32*)(func_02044f70()+12)&0x40){
s32 sixteen=16;
if(!(*(u16*)(func_020becfc()+0xd8)&0x40)){
if(*(s16*)(p+0xba)<=0)*(s16*)(p+0xba)=sixteen;
--*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)<0)*(s16*)(p+0xba)=zero;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==0){
*(s16*)(p+0xba)=zero;func_02059888();data_02162884[0]=zero-16;data_02162814[0]=zero-16;
func_020bed54(64,1);
}
return 1;
}else if((*(u16*)(func_020becfc()+0xd8)&0x40) && exiting==0){
++*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)>16)*(s16*)(p+0xba)=16;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==16){
*(s16*)(p+0xba)=0;func_020bed54(64,0);*(u32*)(func_02044f70()+12)&=~64;
}
}
}
if((*(u32*)(func_02044f70()+12)&32) || (*(u32*)(func_02044f70()+12)&16)){
if(*(s32*)(func_020becfc()+0x100)==60){*(s16*)(data_0216020c+0xba)=16;func_020bed54(32,1);}
if(*(s32*)(func_020becfc()+0x100)==90){*(s16*)(data_0216020c+0xba)=zero;func_020bed54(64,1);}
if(*(s32*)(func_020becfc()+0x100)==110 && scale){
if(*(u32*)(func_02044f70()+12)&32)*scale=0x5aa000;
else if(*(u32*)(func_02044f70()+12)&16)*scale=0x4e2000;
func_0210d27c(117);
}
if(*(s32*)(func_020becfc()+0x100)==130){*(s16*)(data_0216020c+0xba)=12;func_020bed54(256,1);}
if(*(u16*)(func_020becfc()+0xd8)&8){
if(func_020595c0(func_020bf308(zero),obj)==0){func_020477dc(obj,2,zero);func_020bed54(8,zero);}
else if(*(s32*)(func_020becfc()+0x100)<75 || *(s32*)(func_020becfc()+0x100)>90){
if(*(s32*)(func_020becfc()+0x100)%10==0)func_0210d27c(34);
}
}
if(*(u16*)(func_020becfc()+0xd8)&16){
if(!func_0205965c(func_020bf308(1)))func_020bed54(16,0);
}
if((*(u16*)(func_020becfc()+0xd8)&32) && !(*(u32*)(func_02044f70()+12)&64) && exiting==0){
--*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)<0)*(s16*)(p+0xba)=zero;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==0){
func_020bed54(32,zero);
*(s32*)func_020bed24()=0xe4000;
*(s32*)(func_020bed24()+4)=0x140000;
*(s32*)(func_020bed24()+8)=-0x2e000;
*(s32*)func_020bed34()=0xe5000;
*(s32*)(func_020bed34()+4)=0x115000;
*(s32*)(func_020bed34()+8)=0x17c000;
func_020bf330(func_020bf308(zero));
v1[0]=223;v2[0]=223;v2[2]=571;v1[1]=226;v1[2]=482;v2[1]=264;
func_020bf344(func_020bf308(zero),v1,v2,60);
func_020bf330(func_020bf308(1));
v1[0]=304;v1[1]=320;v2[1]=320;v1[2]=-46;v2[2]=-46;v2[0]=184;
func_020bf344(func_020bf308(1),v1,v2,60);
*(s32*)(func_020bed44()+4)=0x4d000;
func_020bed54(16,1);func_020bed54(128,1);
}
}
if((*(u16*)(func_020becfc()+0xd8)&64) && !(*(u32*)(func_02044f70()+12)&64) && exiting==0){
++*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)>16)*(s16*)(p+0xba)=16;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==16)func_020bed54(64,0);
}
if(*(u16*)(func_020becfc()+0xd8)&256){
--*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)<0)*(s16*)(p+0xba)=zero;
data_02162884[0]=(-(*(s16*)(p+0xba)*16))/12+16;
data_02162814[0]=(-(*(s16*)(p+0xba)*16))/12+16;
if(*(s16*)(p+0xba)==0)func_020bed54(256,0);
}
if(!(*(u16*)(func_020becfc()+0xd8)&256) && *(s32*)(func_020becfc()+0x100)>=160 && exiting==0){
data_02162884[0]=-16;data_02162814[0]=-16;*(s16*)(p+0xba)=0;return 0;
}
if(1250<=(*scale>>12))*scale+=0x2000;
}else if(*(s32*)(func_020becfc()+0x100)>=30){
if(*(s32*)(func_020becfc()+0x100)==30){func_0206e8f0(123,obj,2);func_0210d27c(117);}
if((*(u16*)(func_020becfc()+0xd8)&512) && exiting==0){
(*(s16*)(p+0xba))++;
*(s16*)(obj+0x9a)=(*(volatile s16*)(p+0xba)*-31)/16+31;
if(*(volatile s16*)(obj+0x9a)<=0)*(s16*)(obj+0x9a)=1;
if(*(s16*)(p+0xba)==16){*(s16*)(p+0xba)=16;func_020bed54(512,0);func_020bed54(32,1);}
}
if((*(u16*)(func_020becfc()+0xd8)&32) && exiting==0){
--*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)<0)*(s16*)(p+0xba)=zero;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==0){*(s16*)(p+0xba)=0;return 0;}
}
}
if(exiting==1){
--*(s16*)(p+0xba);if(*(volatile s16*)(p+0xba)<0)*(s16*)(p+0xba)=zero;
*(s16*)(obj+0x9a)=1;
data_02162884[0]=(*(s16*)(p+0xba)*16)/16-16;data_02162814[0]=(*(s16*)(p+0xba)*16)/16-16;
if(*(s16*)(p+0xba)==0){*(s16*)(p+0xba)=0;return 0;}
}
if(!(*(u16*)(func_020becfc()+0xd8)&1024)){
if((data_021626aa[0]&1)||(data_021626aa[0]&8)||func_02064b84(0,0,256,196)){
if(data_02162884[0]<=0 && data_02162814[0]<=0){
if(!(*(u16*)(func_020becfc()+0xd8)&32)){
if(!(*(u16*)(func_020becfc()+0xd8)&64))*(s16*)(p+0xba)=16;
}
func_020bed54(1024,1);func_0210d27c(117);
}
}
}
++*(s32*)(func_020becfc()+0x100);
*(s32*)(data_021600b0+0xa0)=0;
return 1;
}

void func_0205a3cc(void) {
    /* Start the player's sixty-frame exit motion, reset its timer and face the player backward. */
    u8 *player = *(u8 **)(data_021600ac + ACTOR_WORLD_PLAYER);
    s32 trackEnd[3];
    s32 trackStart[3];

    trackStart[0] = 0xd3;
    trackStart[1] = 0xa;
    trackStart[2] = 0xc1;
    trackEnd[0] = 0xdd;
    trackEnd[1] = -0xa;
    trackEnd[2] = 0x33;
    func_020bf344(func_020bf308(0), trackStart, trackEnd, SCENE_EXIT_MOTION_FRAMES);
    func_020bed54(SCENE_MOTION_ACTIVE, 1);
    *(s32 *)(func_020becfc() + SCENE_FRAME_OFFSET) = 0;
    *(u16 *)(player + ACTOR_HEADING) = SCENE_EXIT_ACTOR_HEADING;
    func_020477dc(player, 0, 0);
}

/* Advance scene motion and fade, accepting button or touch input to skip. */
s32 func_0205a464(void) {
    s32 zero=0;
    u8 *movingObject=*(u8 **)(data_021600ac+0x68);
    u8 *scene=data_0216020c;
    s32 skipRequested=zero;
    if(*(u16*)(func_020becfc()+SCENE_CONTROL_FLAGS_OFFSET)&SCENE_SKIP_REQUESTED) skipRequested=1;
    if(*(s32*)(func_020becfc()+SCENE_FRAME_OFFSET)==SCENE_FADE_START_FRAME) {func_020bed54(SCENE_FADE_ACTIVE,1);*(s16*)(data_0216020c+SCENE_FADE_COUNTER_OFFSET)=16;}
    if(*(u16*)(func_020becfc()+SCENE_CONTROL_FLAGS_OFFSET)&8) {
        if(!func_020595c0(func_020bf308(zero),movingObject)) func_020bed54(8,zero);
        else if(*(s32*)(func_020becfc()+SCENE_FRAME_OFFSET)%16==0) func_0210d27c(SCENE_MOTION_SOUND_ID);
    }
    if((*(u16*)(func_020becfc()+SCENE_CONTROL_FLAGS_OFFSET)&SCENE_FADE_ACTIVE) && skipRequested==0) {
        --*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET);
        if(*(volatile s16*)(scene+SCENE_FADE_COUNTER_OFFSET)<0) *(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=zero;
        data_02162884[0]=(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)*16)/16-16;
        data_02162814[0]=(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)*16)/16-16;
        if(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)==0) {*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=zero;func_020bed54(SCENE_FADE_ACTIVE,zero);return zero;}
    }
    if(skipRequested==1) {
        --*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET);
        if(*(volatile s16*)(scene+SCENE_FADE_COUNTER_OFFSET)<0) *(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=zero;
        data_02162884[0]=(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)*16)/16-16;
        data_02162814[0]=(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)*16)/16-16;
        if(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)==0) {*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=0;return 0;}
    }
    if(!(*(u16*)(func_020becfc()+SCENE_CONTROL_FLAGS_OFFSET)&SCENE_SKIP_REQUESTED)) {
        if((data_021626aa[0]&1)||(data_021626aa[0]&8)||func_02064b84(0,0,256,196)) {
            if(!(*(u16*)(func_020becfc()+SCENE_CONTROL_FLAGS_OFFSET)&SCENE_FADE_ACTIVE)) *(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=16;
            else if(*(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)>16) *(s16*)(scene+SCENE_FADE_COUNTER_OFFSET)=16;
            func_020bed54(SCENE_SKIP_REQUESTED,1);
        }
    }
    ++*(s32*)(func_020becfc()+SCENE_FRAME_OFFSET);
    *(s32*)(data_021600b0+0xa0)=zero;
    return 1;
}

u8 *func_020e5630(u8, u32,s32);
void func_020e580c(void *,void *,s32);
void func_020a8810(void *,s32);
void func_020e24bc(void *,s32,s32,u32,s32);
void func_020e2be4(void *,u16,s32);
void func_0205a6d4(void) {
/* Commit the selected action, save its menu selection, and begin target selection. */
u8 *battleUi=data_02160a74;
s32 zero=0,one=1;
u8 *action=func_020e5630((u8)*(s16 *)(battleUi+BATTLE_UI_SELECTED_COMMAND),*(u32 *)(battleUi+BATTLE_UI_ACTIVE_ACTOR),zero);
func_020e580c(**(void ***)(battleUi+0xa0),action,one);
*(s16 *)(battleUi+BATTLE_UI_SELECTION_COLUMN)=zero;
*(s16 *)(battleUi+BATTLE_UI_SELECTION_ROW)=zero;
*(u8 **)(battleUi+BATTLE_UI_SELECTED_ACTION)=action;
*(s16 *)(battleUi+BATTLE_UI_ACTION_ANIMATION)=zero;
*(u16 *)(battleUi+BATTLE_UI_ACTION_NAME_ID)=*(u16 *)(action+0x20);
*(s16 *)(battleUi+BATTLE_UI_ACTION_COMMAND)=*(s16 *)(battleUi+BATTLE_UI_SELECTED_COMMAND);
*(u16 *)(*(u8 **)(battleUi+BATTLE_UI_AUX_RECORDS+*(s16 *)(battleUi+BATTLE_UI_SELECTED_RECORD)*4))|=2;
*(s16 *)(*(u8 **)(battleUi+BATTLE_UI_AUX_RECORDS+*(s16 *)(battleUi+BATTLE_UI_SELECTED_RECORD)*4)+2)=*(s16 *)(battleUi+BATTLE_UI_SELECTED_COMMAND);
*(s16 *)(*(u8 **)(battleUi+BATTLE_UI_AUX_RECORDS+*(s16 *)(battleUi+BATTLE_UI_SELECTED_RECORD)*4)+4)=*(s16 *)(battleUi+BATTLE_UI_SELECTION_ROW);
*(s16 *)(*(u8 **)(battleUi+BATTLE_UI_AUX_RECORDS+*(s16 *)(battleUi+BATTLE_UI_SELECTED_RECORD)*4)+6)=zero;
*(u8 **)(*(u8 **)(battleUi+BATTLE_UI_AUX_RECORDS+*(s16 *)(battleUi+BATTLE_UI_SELECTED_RECORD)*4)+8)=action;
*(u32 *)(battleUi+0x58)|=0x900;
*(s16 *)(battleUi+0x13e)=zero;
*(s16 *)(battleUi+0x140)=one;
*(s16 *)(battleUi+0x142)=30;
func_020a8810(*(void **)(*(u8 **)(battleUi+0x7c)+4),19);
func_020e24bc(*(void **)(battleUi+0x7c),zero,zero,*(u16 *)(action+0x20),zero);
*(u16 *)(battleUi+0x19a)=*(u16 *)(battleUi+0x18e);
*(u16 *)(battleUi+0x180)=*(u16 *)(battleUi+0x182);
func_020e86c0(10);
u16 commandType=*(volatile u16 *)(battleUi+BATTLE_UI_SELECTED_COMMAND);
func_020e2be4(*(void *volatile *)(battleUi+0xa0),commandType,2);
}

/* Clear change-picker flag 1 and actor highlighting, then enter battle command state 13. */
void func_0205a810(void) {
    data_02160a74[BATTLE_CHANGE_PICKER_FLAGS] &= 0xfd;
    func_020e4c38();
    func_020e86c0(0xd);
}
