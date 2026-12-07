/* 7 functions from 0x020617C8 to 0x02062578 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
#include "battle_action_children.h"
extern u8 *data_02160080;
void func_020612d0(void *);
void func_02060f0c(void *);
void func_02060ec8(void *);
void func_0205d204(void *);
void func_02060b4c(void *);
void func_02060ff8(void *);
void func_02061214(void *);
void func_02060cc4(void *);
void func_02060db4(void *);
void func_020606bc(void *);
void func_020607f4(void *);
void func_0206158c(void *);
void func_02061628(void *);
void func_020614e0(void *);
void func_020da2c8(void *);
void func_020da3e4(void *);
void func_020d626c(void *);
void func_020d64c8(void *);
s32 func_020624c8(void);
void func_020d0a40(s32);
s32 func_020ddb00(s32);
void func_0205b710(void *,s32);
u8 *func_02064cb8(void *,s32);
u8 *func_02022494(void *,s32);
u8 *func_0202b4d8(s32,void *);
s32 func_02065840(s32,s32);
void func_020263b4(void *,s32);
void func_020d60b8(u16);
void func_020d622c(void);
void func_0205ee3c(void *,s32);
u8 *func_020dde4c(u16);
u8 *func_0202f484(s32,void *);


extern u8 *data_02160a6c;
extern u8 *data_02160244;
extern void func_02030b7c(void *, s32, s32);

extern s32 func_0205bcb0(void *, u16);
extern u8 *func_0205bad4(void *);
extern u8 *func_020d56d8(void *, void *, void *, s32);
extern void func_0210d27c(s32);
extern void func_0202f41c(void *,void *,void *,s32,void *,u8,u8);
extern void func_0205baf8(void *);
extern s32 func_020d9df4(void);
extern void func_020d9e48(void *,void *);
extern void func_020d9dc8(void *,u16,s32,s32);
extern void func_020d9da8(s32);
extern void func_020d9ea8(s32,s32);
extern void func_020d5fd0(void *);
extern void func_020d4eb8(void *);
#pragma push
#pragma optimization_level 4
#pragma opt_pointer_aliasing off
void func_020617c8(u8 *actor) {
 /* Spawn and queue per-target action effects when the animation reaches its trigger frame. */
 u8 *target;
 u8 *selectedTarget;
 u8 *effectActor;
 u8 *actionState;
 u8 *targetNode;
 u16 targetIndex;
 u8 specialHit;
 s32 actionData;
 u8 usesOverride;
 s32 animationFlags;
 actionState = *(u8 **)(actor+ACTOR_SCRIPT_STATE);
 usesOverride=0;
 selectedTarget=0;
 animationFlags=func_0205bcb0(actor,(u16)*(u32 *)(actionState+0x34));
 if ((animationFlags&ACTOR_ANIMATION_FRAME_MATCH) && *(s16 *)(actionState+0x1c)==0) {
  *(s16 *)(actionState+0x1c)=1;
  if (!(actionState[ACTION_CHILD_OVERRIDE_FLAGS]&1)) {
   targetNode=func_0205bad4(actionState);
   actionData=*(s32 *)(actionState+8);
   selectedTarget=*(u8 **)actionState;
  } else {
   u8 *override=*(u8 **)(actionState+ACTION_CHILD_OVERRIDE);
   usesOverride=1;
   targetNode=*(u8 **)(*(u8 **)(override+0xc)+0x28);
   actionData=*(s32 *)(override+4);
  }
  for(targetIndex=0;targetNode; targetIndex++,targetNode=*(u8 **)(targetNode+ACTION_CHILD_NEXT)) {
   target=*(u8 **)targetNode;
   effectActor=func_020d56d8(actor,target,0,1);
   if(effectActor) {

    *(u16 *)(effectActor+ACTION_CHILD_ACTOR_ID)=targetIndex+0x276+(*(u16 *)(actor+ACTION_CHILD_ACTOR_ID)-0x65)*10;
    *(u32 *)effectActor=*(u32 *)target;
    *(u32 *)(effectActor+4)=*(u32 *)(target+4);
    *(u32 *)(effectActor+8)=*(u32 *)(target+8);
    if(*(s32 *)(actionState+0x30)==0) {
     specialHit=1;
     *(u16 *)(targetNode+4)|=0x10;
    } else specialHit=0;
    if(*(s16 *)(actionState+ACTION_CHILD_ACTOR_ID)) {
     func_0210d27c(*(s16 *)(actionState+ACTION_CHILD_ACTOR_ID));
     *(s16 *)(actionState+ACTION_CHILD_ACTOR_ID)=0;
    }
    func_0202f41c(effectActor,actor,target,actionData,targetNode,usesOverride,specialHit);
    *(s32 *)(effectActor+0x28)+=0x10000;
    if(*(s32 *)(effectActor+4)!=*(s32 *)(effectActor+0x28)) func_0205baf8(effectActor);
    if(selectedTarget==target && func_020d9df4()==*(u16 *)(actor+ACTION_CHILD_ACTOR_ID)) {
     func_020d9e48(effectActor,selectedTarget);
     func_020d9dc8(effectActor,*(u16 *)(effectActor+ACTION_CHILD_ACTOR_ID),10,1);
     func_020d9da8(0x20);
     func_020d9ea8(8,0);
    }
    func_020d56d8(actor,target,effectActor,2);
   }
  }
  func_020d5fd0(actor);
 }
 if(animationFlags&ACTOR_ANIMATION_RESOURCE_PENDING) func_020d4eb8(actor);
}
#pragma pop
