/* 2 functions from 0x0205EE3C to 0x0205FA44 (main), found by ds-decomp. */
#include "common.h"

extern u8 **data_02160244;
extern void func_020d9da8(int);
extern void func_020d9ea8(int, int);
extern int func_0205bcb0(void *, u16);
extern s32 func_020db1f4(void *, void *, int, int);
extern s32 func_020db298(void *,void *,s32,s32);
extern s32 func_020230c8(u32,s32);
extern void func_020d60b8(s32),func_020d3f38(s32),func_020d9090(void),func_020619c8(void *);
extern void func_0206e7a0(s32,void *,void *,s32);
extern void func_02060110(void *,void *,void *,s32,void *);
typedef struct {s32 x,y,z;u8 f0c,pad0d;u16 f0e;u8 f10,pad11;u16 f12;u8 f14;} ActionEffect;
extern void func_0210d27c(int);
extern void func_020daefc(void *, void *, void *, int, void *, int, int);
extern u8 *func_0205bad4(void *);
extern void func_020d3fe8(void *, void *, void *);
extern int func_020d3160(int, int, void *, int);
extern void func_02030468(void *, int);
extern void func_020d907c(void *);
extern void func_020d56d8(void *, void *, int, int);
extern void actor_set_anim_state(void *, int, int);
extern void func_020bfff4(u16);
static inline void apply_self_action(u8 *self,u8 *action,u8 *ctx) {
s32 zero=0;
func_020daefc(self,self,action,zero,0,0,zero);
if(*(s16*)(ctx+0x90)){func_0210d27c(*(s16*)(ctx+0x90));*(s16*)(ctx+0x90)=zero;}
}

void func_020d5fd0(void *);
void func_020d4eb8(void *);
#pragma push
#pragma optimization_level 4
#pragma opt_propagation off
#pragma scheduling off

#pragma pop

/* Apply a battle action on its animation cue, then advance after the recovery delay. */
void func_0205f6cc(u8 *actor) {
    u8 *target, *actionData, *actionContext, *targetNode, *targetUnit, *action;
    s16 affectedCount;
    int animationFlags;
    int one=1, eight=8;
    actionContext=*(u8**)(actor+BATTLE_ACTOR_ACTION_CONTEXT);
    func_020d9da8(0x20);
    func_020d9ea8(eight,0x30);
    animationFlags=func_0205bcb0(actor,(u16)*(u32*)(actionContext+0x34));
    if ((animationFlags&1) && *(s16*)(actionContext+BATTLE_ACTION_PHASE)==0) {
        *(s16*)(actionContext+BATTLE_ACTION_PHASE)=one;
        action=*(u8**)(actionContext+8);
        actionData=*(u8**)(actionContext+12);
        switch(action[7]) {
            case 8:
            func_020db1f4(actor,action,actionData[0x43],0x200-one);
            if (*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)) {
                func_0210d27c(*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID));
                *(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)=0;
            }
            break;
            case 10:
            func_020daefc(actor,actor,action,0,0,0,0);
            if (*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)) {
                func_0210d27c(*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID));
                *(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)=0;
            }
            break;
            default:
            if(action[0]!=5) {
                func_020d3fe8(actor,func_0205bad4(actionContext),action);
                func_020d3160(one,*(s16*)(action+0x16)&255,actionData,*(u16*)(actor+0x90)&255);
                {
                    s16 comboCount=func_020d3160(eight,0,0,0);
                    u8 *actorUnit=*(u8**)(actor+BATTLE_ACTOR_UNIT);
                    if(actorUnit[0]==0 && comboCount>=2) func_02030468(actorUnit,5);
                }
            }
            affectedCount=0;
            targetNode=func_0205bad4(actionContext);
            while(targetNode) {
                target=*(u8**)targetNode;
                if(target && *(u32*)(*(u8**)(target+BATTLE_ACTOR_UNIT)+0x70)) {
                    targetUnit=*(u8**)(target+BATTLE_ACTOR_UNIT);
                    if(targetUnit[0]==0 && (*(u8**)(actor+BATTLE_ACTOR_UNIT))[0]==1) {
                        if(*(u16*)(*data_02160244+0x7e)==0) {
                            (*data_02160244)[0x6c]=2;
                            *(u16*)(*data_02160244+0x7e)=one;
                        }
                    }
                    else if(targetUnit[0]==1 && (*(u8**)(actor+BATTLE_ACTOR_UNIT))[0]==0 && *(u16*)(*data_02160244+0x7e)==0) {
                        func_020d907c(target);
                        (*data_02160244)[0x6c]=one;
                        *(u16*)(*data_02160244+0x7e)=one;
                    }
                    if(*(u16*)(actionContext+0x40)&2) *(u16*)(targetNode+4)|=0x10;
                    func_020daefc(actor,target,action,0,targetNode,0,0);
                    if(*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)) func_0210d27c(*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID));
                    affectedCount++;
                    func_020d56d8(actor,target,0,one);
                    func_020d56d8(actor,target,0,2);
                }
                targetNode=*(u8**)(targetNode+0x18);
            }
            if(action[0]!=5 && (*(u8**)(actor+BATTLE_ACTOR_UNIT))[0]==0 && affectedCount!=0) func_02030468(*(u8**)(actor+BATTLE_ACTOR_UNIT),1);
            if(*(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)) *(s16*)(actionContext+BATTLE_ACTION_SOUND_ID)=0;
            break;
        }
    }
    if(animationFlags&2) {
        actor_set_anim_state(actor,0,0);
        *(s16*)(actionContext+BATTLE_ACTION_PHASE)=2;
    }
    if(*(s16*)(actionContext+BATTLE_ACTION_PHASE)!=2) return;
    if(++*(int*)(actionContext+BATTLE_ACTION_RECOVERY_TIMER)<=10) return;
    func_020bfff4(*(u16*)(actor+0x90));
    if((*(u8**)(actor+BATTLE_ACTOR_UNIT))[0]==0) {
        *(u16*)(actionContext+0x1e)|=0x100;
        *(int*)(actionContext+BATTLE_ACTION_NEXT_STATE)=0x12b;
        return;
    }
    if((*(u8**)(actor+BATTLE_ACTOR_UNIT))[0]==1) *(int*)(actionContext+BATTLE_ACTION_NEXT_STATE)=0x270f;
}
