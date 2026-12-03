/* 4 functions from 0x020DB864 to 0x020DC7EC (main), found by ds-decomp. */
#include "common.h"
#include "battle_scene_init.h"
extern volatile u32 data_02162870[],data_02162868[],data_02160668[];
extern char * volatile data_02160268[];
extern char data_021514bc[],data_021514cc[],data_021514d8[],data_021514e4[],data_021514f8[],data_0215150c[];
extern s32 data_02162814,data_02162884;
extern u64 func_02007904(void);
extern void func_02108d34(s32,f32);
extern void func_020a2c20(void);
extern void func_020dc170(void);

extern u32 data_02155c3c, data_02162830, data_02162834[], data_0216281c, data_02162820[], data_0216bf84;
extern void func_020dc994(void), func_020dc998(void), func_020dc99c(void);
extern u8 *func_0210c594(s32, u32);
extern u8 *func_020bb034(s32);
extern u8 *data_02160204, *data_02160258, *data_02160a6c, *data_02160244;
extern volatile u32 data_0216025c[];
extern u8 *func_020f0a5c(u16);
extern u8 *func_020ddb90(u16);
extern u8 *func_020bf4dc(s32);
extern void *func_020de270(void);

extern u8 *func_02030698(void *, s32);

extern void func_02109264(s32);
extern void func_021089e8(s32,s32,s32);
extern void func_0210d6a4(s32,s32);
#pragma push
#pragma opt_loop_invariants off

#pragma pop
void func_020dc4b8(void);

/* Initialize battle subsystems, register scene tasks, and restore the selected scene model. */
void func_020dc170(void){

u8 *sceneState;

s32 zero=0, one=1, taskPriority=BATTLE_SCENE_TASK_PRIORITY;

func_020a2c20();

*(volatile u16 *)0x4000304 &= ~0x8000;

func_0210f7b0();
func_020f4928();
func_020df6d4();
func_020bf65c();
func_020c0d1c();

func_020d8e5c(zero);
func_02120524(one);
func_020eb180(zero,zero);

func_020eaaa0(taskPriority);
func_020f25b0(taskPriority);

func_020ec12c();
func_020d850c();
func_020dcad8();
func_020eff5c(zero);

func_020d8e80();
func_020d0418();
func_020d8f78();
func_020bc794();
func_020bcf78(0x38);

func_020b485c();
func_0202f388();
func_02063e84();
func_02065a30();
func_02065bbc();
func_021070c4();
func_02026cec();
func_020de458();
func_020a2dd0();
func_020a2fe4();

func_020e9d0c(taskPriority);
func_0203157c();
func_0202f508();

sceneState=func_0210c594(BATTLE_SCENE_STATE_SIZE,data_02155c3c);

data_0216025c[1]=(u32)sceneState;

*(void (**)(void))sceneState=func_020dc994;

*(u32 *)((u8 *)data_0216025c[1]+4)=taskPriority+9;

func_0210d9e4(data_0216025c[1]);

*(void (**)(void))((u8 *)data_0216025c[1]+0x14)=func_020dc998;

*(u32 *)((u8 *)data_0216025c[1]+0x18)=taskPriority-1;

func_0210db70((u8 *)data_0216025c[1]+0x14);

*(void (**)(void))((u8 *)data_0216025c[1]+0x28)=func_020dc99c;

*(u32 *)((u8 *)data_0216025c[1]+0x2c)=taskPriority;

func_0210dae0((u8 *)data_0216025c[1]+0x28);

*(u32 *)((u8 *)data_0216025c[1]+0x50)=10;

*(u32 *)((u8 *)data_0216025c[1]+0x54)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x58)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x5c)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x64)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x6c)=0x200000;

*(u32 *)((u8 *)data_0216025c[1]+0x70)=0x1f000;

*(u32 *)((u8 *)data_0216025c[1]+0x74)=0x200000;

*(u32 *)((u8 *)data_0216025c[1]+0x78)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x7c)=zero;

*(u32 *)((u8 *)data_0216025c[1]+0x88)=zero;

if(data_02160204[BATTLE_SCENE_ENTRY_MODE]==0 || data_02160204[BATTLE_SCENE_ENTRY_MODE]==2){

if(*(u16 *)(data_02160204+BATTLE_SCENE_SAVED_MODEL_ID)==0) *(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID)=3;

else{

*(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID)=*(u16 *)(data_02160204+BATTLE_SCENE_SAVED_MODEL_ID);

*(u16 *)((u8 *)data_0216025c[1]+0x48)=data_02160204[0xfe]|(data_02160204[0xff]<<5)|(data_02160204[0x100]<<10);

}

*(u16 *)((u8 *)data_0216025c[1]+0x48)=0;

func_020f0154(*(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID));

if(*(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID)==24) *(u16 *)((u8 *)data_0216025c[1]+0x8e)=1;

if(data_02160204[0x135]==1){
func_020d6724();
data_02160204[0x11c]=1;
}

func_020dc4b8();

}
else if(data_02160204[BATTLE_SCENE_ENTRY_MODE]==1){
func_020b4c60(*(u16 *)(data_02160204+0xd4),*(u16 *)(data_02160204+0x8a),one,zero,zero,zero);

}

*(u8 **)((u8 *)data_0216025c[1]+0x4c)=func_020bb034(0);

*(u16 *)(*(u8 **)((u8 *)data_0216025c[1]+0x4c)+0x112)=9;

func_020b52e0(*(u8 **)((u8 *)data_0216025c[1]+0x4c));

*(u32 *)(data_02160244+0x78)=0;

data_02162830=30;
data_02162834[0]=1;
data_0216281c=2;
data_02162820[0]=2;
data_0216bf84=1;

func_020a4c98(1);

}

extern s32 func_020bd490(s32, u8);
extern void func_020e2834(u8 *, u8, u8);
void func_020dc4b8(void) {
/* Restore the scene model, create encounter actors and UI, and initialize party battle records. */
s32 partyMemberIndexQuery=3;
u8 *sceneNode, *sceneModel, *savedModel, *partyActor;
s8 partySlot;
u16 actorId;
s32 enabled=1, zero=0;
sceneNode=func_020f0a5c(*(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID));
if(sceneNode){
sceneModel=*(u8 **)sceneNode;
*(u32 *)(sceneNode+0x14)|=1; savedModel=((u8 *)data_0216025c[1]);
*(u32 *)(sceneModel+0x6c)=*(u32 *)(savedModel+0x6c);
*(u32 *)(sceneModel+0x70)=*(u32 *)(savedModel+0x70);
*(u32 *)(sceneModel+0x74)=*(u32 *)(savedModel+0x74);
*(u32 *)(sceneModel+0xf4)=enabled;
if(*(u16 *)(data_02160204+BATTLE_SCENE_MODEL_ID)==15){
*(u32 *)(((u8 *)data_0216025c[1])+0x6c)=0x160000;
*(u32 *)(((u8 *)data_0216025c[1])+0x74)=0x1ba000;
*(u16 *)(data_02160258+0x8e)=0x400;
*(u16 *)(data_02160258+0x90)=0x400;
*(u16 *)(data_02160258+0x92)=0x100;
*(u16 *)(data_02160258+0x94)=0x80;
savedModel=((u8 *)data_0216025c[1]);
*(u32 *)(sceneModel+0x6c)=*(u32 *)(savedModel+0x6c);
*(u32 *)(sceneModel+0x70)=*(u32 *)(savedModel+0x70);
*(u32 *)(sceneModel+0x74)=*(u32 *)(savedModel+0x74);
*(u32 *)(sceneModel+0xf4)=enabled;
}}
if(*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_GROUP)==0 && data_02160204[BATTLE_SCENE_ENTRY_MODE]==0){
func_020d67f8(); func_020d708c(0,0,*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_ID),0);
}else if(*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_GROUP)==0 && data_02160204[BATTLE_SCENE_ENTRY_MODE]==2){
func_020d67f8(); func_020d708c(zero,1,*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_ID),zero); data_02160204[BATTLE_SCENE_ENTRY_MODE]=zero;
}else if(data_02160204[BATTLE_SCENE_ENTRY_MODE]==0 && *(s8 *)(data_02160204+0xe0)==1){
func_020d67f8(); func_020d708c((u16)((*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_GROUP)-1)/20+1),0,*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_ID),0);
}else if(data_02160204[BATTLE_SCENE_ENTRY_MODE]!=1){
func_020d67f8(); func_020d7e7c((u16)((*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_GROUP)-1)/20+1),0,*(u16 *)(data_02160204+BATTLE_SCENE_ENCOUNTER_ID));
}
func_020d2e98(); func_020d91bc(1); func_020d08d0();
partyActor=*(u8 **)(data_02160a6c+0xac);
while(partyActor){actorId=*(u16 *)(partyActor+0x90); func_020e2834(partyActor,func_020bd490(partyMemberIndexQuery,actorId),actorId); partyActor=*(u8 **)(partyActor+0x16c);}
func_02092b04();func_020c0e64();func_020c1038();func_020c11f4();func_0202b398();func_0202b41c();func_0202b694();func_020a31c8(1);
sceneNode=*(u8 **)(data_02160a6c+0xb8);
while(sceneNode){if(*(u32 *)(*(u8 **)(sceneNode+0x118)+0x8c)&8)data_02160244[0x170]=enabled;sceneNode=*(u8 **)(sceneNode+0x174);}
for(partySlot=0;partySlot<BATTLE_SCENE_PARTY_SLOTS;partySlot++){sceneNode=func_020ddb90((u16)partySlot);if(sceneNode){
*(u8 **)(data_02160244+0x60+partySlot*4)=func_020bf4dc(partySlot);
**(u32 **)(data_02160244+0x60+partySlot*4)=*(u16 *)(sceneNode+0x90)+1;
*(u32 *)(*(u8 **)(data_02160244+0x60+partySlot*4)+0x20)=*(u32 *)(sceneNode+0x1c0);
}}
data_02160204[0x140]=zero;
if(!*(void **)(data_02160204+0x10c))*(void **)(data_02160204+0x10c)=func_020de270();
}

