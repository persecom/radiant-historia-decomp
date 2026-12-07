/* 13 functions from 0x020607F4 to 0x020617C8 (main), found by ds-decomp. */
#include "common.h"
#include "actor_motion.h"
#include "battle_action_children.h"
extern void *data_02155c3c;
extern u8 *data_02160a74;
extern u8 *data_02160a6c;
extern void *func_0210c594(s32,void *);
extern void *func_02064cb8(void *,s32);
extern void func_020a5ce4(void *);
extern void func_020daa60(void *,void *,void *,void *,s32);
extern void func_020da8c0(void *,s32);
extern void func_0210c5dc(void *);
extern void func_020d4e90(void *,void *);
extern void func_020b52f4(s32);
extern void actor_set_anim_state(void *,s32,s32);

extern u8 *func_020d56d8(u8 *, s32, s32, s32);
extern u8 **data_02160244;
extern void func_020d5fd0(u8 *);
extern void func_020d4eb8(u8 *);
extern void *func_0205bad4(void *);
extern s32 func_020dde4c(u32);
extern void func_020de0a8(void *);
extern void func_020bfff4(u16);
extern void func_020223f8(void *, s32);
extern void actor_apply_dot_effects(void *, s32);

u32 *func_0202c5a0(u8 *);
extern void func_0205bc60(u8 *, u8 *, s32);
extern void func_02030b7c(u8 *, s32, s32);
extern s32 func_0202bf08(u8 *, u8);
extern void func_020db6f0(u8 *, s16);
extern void func_020676c4(s32, u16);
extern void func_020ddd5c(u8 *);
extern void func_020020f8(u8 *, u8 *, u8 *);
/* Settle knockback and launch motion, trigger landing traps, and apply falling damage. */
void func_020607f4(u8 *actor) {
    u8 *otherActor;
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *motion = *(u8 **)(actor + 0x124);
    u8 completedSteps = 0;

    if (*(s32 *)(actor + 0x78) == 0x4b0) {
        func_0205bc60(actor, &completedSteps, 5);
    } else {
        func_0205bc60(actor, &completedSteps, 0x14);
    }

    if (*(s32 *)(actor + 4) == 0x20000 && completedSteps >= 1 && action[0x7c] == 0) {
        if (*(s32 *)(actor + 0x78) == 0x4b0) {
            u32 *homePosition = func_0202c5a0(actor);
            *(u32 *)(actor + 0) = homePosition[0];
            *(u32 *)(actor + 4) = homePosition[1];
            *(u32 *)(actor + 8) = homePosition[2];
        }
        if (*(s32 *)(actor + 0x78) == 0x4b0) {
            func_02030b7c(actor, 4, 0x1ff);
        } else {
            func_02030b7c(actor, 1, 0x1ff);
        }
        if (((u8 *)data_02160244)[0x170] == 1 && (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x8c) & 8) == 0) {
            otherActor = *(u8 **)(data_02160a6c + 0xb8);
            while (otherActor != 0) {
                if (otherActor != 0 && *(u8 **)(otherActor + BATTLE_ACTOR_UNIT) != 0) {
                    u32 flags = *(u32 *)(*(u8 **)(otherActor + BATTLE_ACTOR_UNIT) + 0x8c);
                    if ((flags & 8) && !(flags & 0x800)) {
                        s16 cell;
                        for (cell = 0; cell < 9; cell++) {
                            if (func_0202bf08(otherActor, cell) && func_0202bf08(actor, cell)) {
                                *(u32 *)(*(u8 **)(otherActor + BATTLE_ACTOR_UNIT) + 0x8c) |= 0x800;
                                func_02030b7c(otherActor, 1, 0x1ff);
                            }
                        }
                    }
                }
                otherActor = *(u8 **)(otherActor + 0x174);
            }
        }
        action[0x7c] = 1;
        if (*(u16 *)(action + 0x1e) & 0x400) {
            *(u16 *)(action + 0x1e) &= (u16)~0x400;
        }
    }

    if (*(u16 *)motion == 1) {
        u32 flags = *(u32 *)(motion + 8);
        if (flags & 0x20) {
            *(s32 *)(actor + 4) += *(s32 *)(motion + 0xc);
            *(s32 *)(motion + 0xc) = (*(s32 *)(motion + 0xc) * 0xd80) / 0x1000;
            if (*(s32 *)(motion + 0xc) < 0x200) {
                completedSteps++;
                *(s32 *)(motion + 0xc) = 0;
                *(u16 *)motion = 3;
                *(u32 *)(motion + 8) &= ~0x20;
            }
        } else if (flags & 0x40) {
            *(s32 *)(actor + 4) += *(s32 *)(motion + 0xc);
            *(s32 *)(motion + 0xc) -= 0x2000;
            if (*(s32 *)(actor + 4) < 0x20000) {
                u32 unitFlags;
                *(s32 *)(actor + 4) = 0x20000;
                unitFlags = *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x8c);
                if ((unitFlags & 8) == 0 || ((unitFlags & 8) != 0 && (unitFlags & 0x800) != 0)) {
                    func_020db6f0(actor, *(s16 *)(motion + 0x10));
                    *(s16 *)(motion + 0x10) = 0;
                }
                completedSteps++;
                *(s32 *)(motion + 0xc) = 0;
                *(u16 *)motion = 5;
            }
        }
    } else {
        completedSteps++;
    }

    if (completedSteps >= 2) {
        u32 flags;
        func_020676c4(0x6b, *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET));
        flags = *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x78);
        if (!(flags & 0x20) && *(s16 *)(motion + 2) == 0 && *(u16 *)motion == 0) {
            *(s32 *)(actor + 0x78) = 0x4b0;
            func_020ddd5c(actor);
            *(s32 *)(action + 0x24) = 0;
            *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x6c) = 0;
        } else if ((flags & 0x20) && *(s16 *)(motion + 2) == 0 && *(u16 *)motion == 0) {
            *(s32 *)(actor + 0x78) = 0x4b0;
            func_020ddd5c(actor);
            *(s32 *)(action + 0x24) = 0;
            *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x6c) = 0;
        }
    } else {
        func_020020f8(actor, actor + 0x30, actor);
    }
}

void func_02060b4c(u8 *actor) {
    /* Apply a triggered action to each target once, then advance pending commands. */
    s32 targetActor;
    u8 *actionState = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *node, *targetData, *skill;
    s32 triggerFlags;
    if (actionState[BATTLE_SETUP_OVERRIDE_FLAGS] & 1) {
        u8 *overrideAction = *(u8 **)(actionState + BATTLE_SETUP_OVERRIDE);
        targetData = *(u8 **)(overrideAction + 0xc);
        skill = *(u8 **)(overrideAction + 4);
        node = *(u8 **)(targetData + 0x28);
    } else {
        skill = *(u8 **)(actionState + BATTLE_ACTION_SKILL);
        node = func_0205bad4(actionState);
        targetData = *(u8 **)(actionState + BATTLE_ACTION_TARGET_DATA);
    }
    triggerFlags = func_0205bcb0(actor, (u16)*(s32 *)(actionState + BATTLE_ACTION_TRIGGER_ID));
    if ((triggerFlags & 1) && *(s16 *)(actionState + BATTLE_ACTION_PHASE) == 0) {
        s32 one = 1;
        *(s16 *)(actionState + BATTLE_ACTION_PHASE) = one;
        func_020d3fe8(actor, node, skill);
        func_020d3160(one, *(u16 *)(skill + 0x16), targetData, *(u16 *)(actor + 0x90) & 255);
        if (node) {
            s32 zero = 0, one = 1, effectArgument = 0;
            do {
                targetActor = *(s32 *)node;
                func_020d9e48(actor, targetActor);
                if (*(s32 *)(actionState + BATTLE_ACTION_ARGUMENT_0) == 0) *(u16 *)(node + 4) |= 0x10;
                func_020d56d8(actor, targetActor, zero, one);
                func_020d56d8(actor, targetActor, zero, 2);
                if (*(s16 *)(actionState + BATTLE_ACTION_SOUND_ID)) {
                    func_0210d27c(*(s16 *)(actionState + BATTLE_ACTION_SOUND_ID));
                    *(s16 *)(actionState + BATTLE_ACTION_SOUND_ID) = zero;
                }
                func_020daefc(actor, targetActor, skill, effectArgument, node, effectArgument, effectArgument);
                node = *(u8 **)(node + 0x18);
            } while (node);
        }
        func_020d5fd0(actor);
        func_020d9da8(32);
        func_020d9ea8(8, 0);
    }
    if (triggerFlags & 2) func_020d4eb8(actor);
}

/* Move the actor back to its home position, then finish the return command. */
void func_02060cc4(u8 *actor) {
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 phase = *(s16 *)(action + ACTOR_APPROACH_PHASE);
    if (phase == 0) {
        u32 *homePosition = func_0202c5a0(actor);
        u32 x, y, z;
        s32 zero = 0, one = 1;
        x = homePosition[0]; *(u32 *)(actor + ACTOR_HOME_POSITION) = x;
        y = homePosition[1]; *(u32 *)(actor + ACTOR_HOME_POSITION + 4) = y;
        z = homePosition[2]; *(u32 *)(actor + ACTOR_HOME_POSITION + 8) = z;
        *(u32 *)(actor + ACTOR_DESTINATION) = x;
        *(u32 *)(actor + ACTOR_DESTINATION + 4) = y;
        *(u32 *)(actor + ACTOR_DESTINATION_Z) = z;
        *(u16 *)(actor + ACTOR_HEADING) = func_020ddc8c(actor, actor + ACTOR_DESTINATION);
        *(u32 *)(actor + ACTOR_VELOCITY_X) = zero;
        *(u32 *)(actor + ACTOR_VELOCITY_Y) = zero;
        *(u32 *)(actor + ACTOR_VELOCITY_Z) = zero;
        func_020ddcd4(actor);
        func_020d56d8(actor, zero, zero, one);
        func_020d5fd0(actor);
        *(u16 *)(action + ACTOR_APPROACH_PHASE) = one;
    } else if (phase == 1) {
        u32 x, y, z;
        if (!func_0205ba98(actor, 5)) return;
        if (*(u32 *)(actor + BATTLE_ACTOR_FLAGS) & 0x20) func_020ddfd0(actor, 1);
        else func_020ddfd0(actor, 0);
        x = *(volatile u32 *)(actor + ACTOR_HOME_POSITION);
        y = *(volatile u32 *)(actor + ACTOR_HOME_POSITION + 4);
        z = *(volatile u32 *)(actor + ACTOR_HOME_POSITION + 8);
        *(u32 *)(actor) = x;
        *(u32 *)(actor + 4) = y;
        *(u32 *)(actor + 8) = z;
        *(u32 *)(action + ACTOR_COMMAND_STATE) = 0x270f;
    }
}

void func_02060db4(u8 *actor) {
    /* Move toward the action's target cell, then snap into place and apply landing traps. */
    u8 *action = *(u8 **)(actor + BATTLE_MOVE_ACTION);
    u32 destination[3];
    if (*(s16 *)(action + BATTLE_MOVE_PHASE) == 0) {
        u32 x, y, z;
        s32 zero = 0, one = 1;
        func_0202bcd4(destination, action[BATTLE_MOVE_TARGET_CELL]);
        x = destination[0]; *(u32 *)(actor + BATTLE_MOVE_SAVED_POSITION) = x;
        y = destination[1]; *(u32 *)(actor + BATTLE_MOVE_SAVED_POSITION + 4) = y;
        z = destination[2]; *(u32 *)(actor + BATTLE_MOVE_SAVED_POSITION + 8) = z;
        *(u32 *)(actor + BATTLE_MOVE_DESTINATION) = x;
        *(u32 *)(actor + BATTLE_MOVE_DESTINATION + 4) = y;
        *(u32 *)(actor + BATTLE_MOVE_DESTINATION + 8) = z;
        *(u16 *)(actor + BATTLE_MOVE_HEADING) = func_020ddc8c(actor, actor + BATTLE_MOVE_DESTINATION);
        *(u32 *)(actor + BATTLE_MOVE_VELOCITY) = zero;
        *(u32 *)(actor + BATTLE_MOVE_VELOCITY + 4) = zero;
        *(u32 *)(actor + BATTLE_MOVE_VELOCITY + 8) = zero;
        func_020ddcd4(actor);
        func_020d56d8(actor, zero, zero, one);
        func_020d5fd0(actor);
        *(u16 *)(action + BATTLE_MOVE_PHASE) = one;
    }
    if (!func_0205ba98(actor, 10)) return;
    *(u32 *)(actor + BATTLE_MOVE_VELOCITY) = 0;
    *(u32 *)(actor + BATTLE_MOVE_VELOCITY + 4) = 0;
    *(u32 *)(actor + BATTLE_MOVE_VELOCITY + 8) = 0;
    func_0202bcd4(destination, action[BATTLE_MOVE_TARGET_CELL]);
    *(u32 *)actor = destination[0];
    *(u32 *)(actor + 4) = destination[1];
    *(u32 *)(actor + 8) = destination[2];
    func_0202c328(actor, action[BATTLE_MOVE_TARGET_CELL]);
    func_02030b7c(actor, 1, 511);
    *(u32 *)(action + BATTLE_MOVE_COMPLETION) = BATTLE_MOVE_COMPLETE;
}

/* Dispatch the first two motion effect slots, skip their commands, then start the next action. */
void func_02060ec8(u8 *actor) {
    s32 zero = 0;
    func_020d56d8(actor, zero, zero, 1);
    func_020d56d8(actor, zero, zero, 2);
    func_020d5fd0(actor);
    func_020d4eb8(actor);
}

/* Run command effects once, then advance after the frame delay or animation trigger completes. */
void func_02060f0c(u8 *actor) {
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 triggerFlags;
    if (*(s16 *)(action + BATTLE_ACTION_PHASE) == 0) {
        *(s16 *)(action + BATTLE_ACTION_PHASE) = 1;
        func_020d56d8(actor, 0, 0, 1);
        func_020d5fd0(actor);
    }
    if (*(s32 *)(action + BATTLE_ACTION_ARGUMENT_0) > -1) {
        ++*(s32 *)(action + BATTLE_ACTION_RECOVERY_TIMER);
        if (*(s32 *)(action + BATTLE_ACTION_RECOVERY_TIMER) > *(s32 *)(action + BATTLE_ACTION_ARGUMENT_0))
            func_020d4eb8(actor);
    } else if (*(s32 *)(action + BATTLE_ACTION_TRIGGER_ID) > -1) {
        triggerFlags = func_0205bcb0(actor, (u16)*(s32 *)(action + BATTLE_ACTION_TRIGGER_ID));
        if ((triggerFlags & 1) && *(s32 *)(action + BATTLE_ACTION_RECOVERY_TIMER) == 0) {
            *(s32 *)(action + BATTLE_ACTION_RECOVERY_TIMER) = 1;
            if (*(s16 *)(action + BATTLE_ACTION_SOUND_ID) != 0) {
                func_0210d27c(*(s16 *)(action + BATTLE_ACTION_SOUND_ID));
                *(s16 *)(action + BATTLE_ACTION_SOUND_ID) = 0;
            }
            func_020d56d8(actor, 0, 0, 1);
            func_020d5fd0(actor);
        }
        if (triggerFlags & 2)
            func_020d4eb8(actor);
    }
}

void func_0202f41c(u8 *,u8 *,s32,u8 *,u8 *,u8,u8);
#pragma push
#pragma optimization_level 3
void func_02060ff8(u8 *sourceActor)
{
  /* Spawn action child actors at the trigger frame and queue their deferred battle effects. */
  s32 targetData;
  s32 firstTarget;
  u8 *effectActor;
  u8 *actionState = *((u8 **) (sourceActor + BATTLE_ACTOR_ACTION_CONTEXT));
  u8 *targetNode;
  u16 childIndex;
  s32 zero = 0;
  u8 *actionData;
  u8 overrideMode;
  u8 specialHit;
  s32 animationFlags = func_0205bcb0(sourceActor, (u16) (*((s32 *) (actionState + 0x34))));
  if ((animationFlags & 1) && (!(*((s16 *) (actionState + 0x1c)))))
  {
    overrideMode = 1;
    *((s16 *) (actionState + 0x1c)) = 1;
    if (!(actionState[ACTION_CHILD_OVERRIDE_FLAGS] & 1))
    {
      targetNode = func_0205bad4(actionState);
      actionData = *((u8 **) (actionState + 8));
      firstTarget = *((s32 *) actionState);
      overrideMode = zero;
    }
    else
    {
      u8 *context = *((u8 **) (actionState + ACTION_CHILD_OVERRIDE));
      u8 *targetSet = *((u8 **) (context + 12));
      actionData = *((u8 **) (context + 4));
      targetNode = *((u8 **) (targetSet + 0x28));
      firstTarget = zero;
    }
    for (childIndex = 0; targetNode; childIndex++, targetNode = *((u8 **) (targetNode + ACTION_CHILD_NEXT)))
    {
      targetData = *((s32 *) targetNode);
      if (!firstTarget)
      {
        firstTarget = targetData;
      }
      effectActor = func_020d56d8(sourceActor, targetData, zero, 1);
      if (effectActor)
      {
        *((u16 *) (effectActor + ACTION_CHILD_ACTOR_ID)) = (((*((u16 *) (sourceActor + ACTION_CHILD_ACTOR_ID))) - 101) * 10) + (childIndex + 630);
        func_020d2b78(effectActor, targetData, zero, 1);
        if (!(*((s32 *) (actionState + 0x30))))
        {
          *((u16 *) (targetNode + 4)) |= 16;
          specialHit = 1;
        }
        else
        {
          specialHit = zero;
        }
        if (*((s16 *) (actionState + 0x90)))
        {
          func_0210d27c(*((s16 *) (actionState + 0x90)));
          *((s16 *) (actionState + 0x90)) = zero;
        }
        func_0202f41c(effectActor, sourceActor, targetData, actionData, targetNode, overrideMode, specialHit);
        *((s32 *) (effectActor + 0x28)) += 0x10000;
        if ((*((s32 *) (effectActor + 4))) != (*((s32 *) (effectActor + 0x28))))
        {
          func_0205baf8(effectActor);
        }
        {
          u8 *context = *data_02160244;
          if (context[0x6c] == 6)
          {
            context[0x6c] = 7;
            func_020d9e48(effectActor, firstTarget);
            func_020d9dc8(effectActor, *((u16 *) (effectActor + ACTION_CHILD_ACTOR_ID)), 10, 1);
            func_020d9da8(32);
            func_020d9ea8(8, zero);
          }
        }
        func_020d56d8(sourceActor, targetData, (s32) effectActor, 2);
      }
    }

    func_020d5fd0(sourceActor);
  }
  if (animationFlags & 2)
  {
    func_020d4eb8(sourceActor);
  }
}
#pragma pop
/* Finish the action's child-actor wait when none of its reserved actor IDs remain active. */
void func_02061214(u8 *actor) {
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u16 childIdOffset;
    u8 *childNode;
    u16 activeCount, childIndex;
    if ((action[ACTION_CHILD_OVERRIDE_FLAGS] & 1) == 0) {
        childNode = func_0205bad4(action);
        childIdOffset = (*(u16 *)(actor + ACTION_CHILD_ACTOR_ID) - ACTION_CHILD_OWNER_FIRST_ID) * ACTION_CHILD_IDS_PER_OWNER;
    } else {
        u8 *override = *(u8 **)(action + ACTION_CHILD_OVERRIDE);
        childNode = *(u8 **)(*(u8 **)(override + ACTION_CHILD_TARGET_DATA) + ACTION_CHILD_LIST);
        childIdOffset = (*(u16 *)(actor + ACTION_CHILD_ACTOR_ID) - ACTION_CHILD_OWNER_FIRST_ID) * ACTION_CHILD_IDS_PER_OWNER;
    }
    childIndex = 0;
    activeCount = 0;
    if (childNode != NULL) {
        do {
            if (func_020dde4c(childIdOffset + ACTION_CHILD_ID_LOW + ACTION_CHILD_ID_HIGH + childIndex) != 0) {
                activeCount++;
            }
            childIndex++;
            childNode = *(u8 **)(childNode + ACTION_CHILD_NEXT);
        } while (childNode != NULL);
    }
    if (activeCount == 0) {
        *(u32 *)(action + ACTION_CHILD_WAIT_COUNTER) = ACTION_CHILD_WAIT_FINISHED;
    }
}

/* Build skill targets from explicit masks or a valid target's grid position, then advance its battle script. */
void func_020612d0(u8 *actor){
    u8 *target;
    u8 *action=*(u8 **)(actor+BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *skill,*targetList;
    s32 zero=0;
    if(!(action[0x76]&1)){
        targetList=*(u8 **)(action+12);
        skill=*(u8 **)(action+8);
        target=*(u8 **)(targetList+4);
    }
    else {
        u8 *targetData=*(u8 **)(action+0x78);
        skill=*(u8 **)(targetData+4);
        targetList=*(u8 **)(targetData+12);
        target=*(u8 **)(targetData+8);
    }
    switch(skill[0]){
        case 1:break;
        case 2:case 7:
        func_02030b7c(actor,zero,BATTLE_GRID_ALL_CELLS_MASK);
        if(skill[6]==7){
            if(func_02065c44(skill)==1){
                func_0202cbf8(*(u16 *)(skill+0x38),targetList);
                *(s32 *)action=func_0202e260(1);
                {
                    s32 cellOrMask=func_0202cc74(*(u16 *)(skill+0x38));
                    if(cellOrMask)*(u16 *)(data_02160a74+0x1e0)=cellOrMask;
                }
            }
            else{
                *(s32 *)action=zero;
                func_0202c950(*(u16 *)(skill+0x38),targetList,zero);
            }
            if(skill[0x3a])action[0x75]=3;
        }
        else{
            switch(skill[7]){
                case 1:case 2:case 3:case 4:
                if(target){
                    func_02032b98(targetList,target,zero);
                    action[0x75]=zero;
                }
                break;
                case 5:case 6:case 9:case 11:{
                    s32 targetValid=1;
                    if(!target)targetValid=zero;
                    else{
                        u8 *targetData=*(u8 **)(target+BATTLE_ACTOR_UNIT);
                        if(!*(s32 *)(targetData+0x70))targetValid=zero;
                        if(targetData[0]!=1)targetValid=0;
                    }
                    if(!targetValid){
                        if(skill[7]==6)func_0202c950(func_0202e84c(actor),targetList,0);
                    }
                    else{
                        u8 *targetData=*(u8 **)(target+0x124);
                        u8 cellOrMask=func_0202c658(target);
                        {
                            s32 cellAdjustment=*(s8 *)(targetList+0x12);
                            if(cellAdjustment==0){
                            }
                            else if(cellAdjustment==1)cellOrMask++;
                            else if(cellAdjustment==2)cellOrMask-=3;
                            else if(cellAdjustment==3)cellOrMask-=2;
                            else if(cellAdjustment==4)cellOrMask=7;
                        }
                        func_0202c950(func_020deaf0(skill,cellOrMask,**(u8 **)(target+BATTLE_ACTOR_UNIT)),targetList,*(s16 *)(targetData+2));
                    }
                    break;
                }
            }
        }
        break;
    }
    func_020d4eb8(actor);
}

/* Restore idle stance, stop movement, and apply pending status damage. */
void func_020614e0(u8 *actor) {
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 zero = 0;
    if (*(s16 *)(actor + BATTLE_IDLE_ACTOR_FIELD_98) == 0) {
        func_020de0a8(actor);
    }
    func_020bfff4(*(u16 *)(actor + ACTOR_INSTANCE_ID));
    if ((action[ACTION_CHILD_OVERRIDE_FLAGS] & 1) == 0) {
        func_020223f8(action, 0);
    }
    *(s32 *)(actor + ACTOR_VELOCITY_X) = zero;
    *(s32 *)(actor + ACTOR_VELOCITY_Y) = zero;
    *(s32 *)(actor + ACTOR_VELOCITY_Z) = zero;
    actor_apply_dot_effects(actor, 0xa);
    *(s32 *)(action + ACTION_CHILD_WAIT_COUNTER) = zero;
}

/* Mark the current target entry once and queue action state 0x578 for a living actor. */
void func_02061540(u8 *actor) {
    u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *targetEntry;
    u8 targetFlags;
    if (*(u32 *)(unit + BATTLE_UNIT_HP) == 0) return;
    if (*(u32 *)(action + 0x18) & 8) return;
    targetEntry = *(u8 **)(action + 0x58);
    if (targetEntry == NULL) return;
    targetFlags = targetEntry[4];
    if ((targetFlags & 1) == 0) {
        targetEntry[4] = targetFlags | 1;
        *(u32 *)(action + BATTLE_ACTION_NEXT_STATE) = 0x578;
    }
}

void func_0206158c(u8 *actor) {
    /* Restart motion 90 when the linked actor reaches action state 909 and field 0x6c is clear. */
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
    u8 *linkedActor = **(u8 ***)(action + 0x58);
    if (*(u32 *)(unit + 0x6c) != 0 || *(u32 *)(*(u8 **)(linkedActor + BATTLE_ACTOR_ACTION_CONTEXT) + BATTLE_ACTION_NEXT_STATE) != 0x38d) return;
    *(u16 *)(action + BATTLE_ACTION_PHASE) = 0;
    if (*(u32 *)(actor + BATTLE_SETUP_MOTION)) {
        func_02026c00(*(u32 *)(actor + BATTLE_SETUP_MOTION));
        *(u32 *)(actor + BATTLE_SETUP_MOTION) = 0;
    }
    *(u32 *)(actor + BATTLE_SETUP_MOTION) = load_battle_motion((u16)((*(u16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x4c) / 10) * 10 + 1), 0x5a);
    func_020d4eb8(actor);
}

/* Apply the queued hit at its animation event, preserve the target's last HP, and finish recovery. */
void func_02061628(u8 *actor){
    u8 *target;
    u8 *actionContext=*(u8**)(actor+BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *targetEntry=*(u8**)(actionContext+0x58);
    s32 animationEvents=func_0205bcb0(actor,(u16)*(u32*)(actionContext+0x34));
    if((animationEvents&1)&&*(s16*)(actionContext+0x1c)==0&&*(u16*)(actionContext+0x60)!=0){
        s32 one=1;
        u8 *damageInfo;
        void *trick;
        *(s16*)(actionContext+0x1c)=one;
        target=*(u8**)targetEntry;
        trick=func_02064cb8(*(void**)(actor+BATTLE_ACTOR_TRICKS),11);
        damageInfo=func_0210c594(0x1c,data_02155c3c);
        *(u8**)damageInfo=target;
        *(u16*)(damageInfo+4)|=0x10;
        *(u16*)(data_02160a74+0x1e0)|=(u16)(one<<*(u16*)(target+BATTLE_ACTOR_ID_OFFSET));
        func_020a5ce4(*(void**)(data_02160a74+0x78));
        func_0210d27c(0x6b);
        *(u32*)(damageInfo+8)=*(u32*)(targetEntry+8);
        func_020daa60(actor,target,trick,damageInfo,6);
        func_020da8c0(target,9);
        if(damageInfo)func_0210c5dc(damageInfo);
        {
            u8 *targetUnit=*(u8**)(target+BATTLE_ACTOR_UNIT);
            if(*(s32*)(targetUnit+BATTLE_UNIT_HP)<=0)*(s32*)(targetUnit+BATTLE_UNIT_HP)=1;
        }
        *(u32*)(*(u8**)(target+BATTLE_ACTOR_ACTION_CONTEXT)+0x24)=0x38e;
        (*(s8*)(*(u8**)(target+BATTLE_ACTOR_ACTION_CONTEXT)+0xac))--;
        func_020d4e90(actor,targetEntry);
    }
    if(animationEvents&2){
        s32 zero=0;
        func_020b52f4(zero);
        func_020a5ce4(*(void**)(data_02160a74+0x94));
        actor_set_anim_state(actor,zero,zero);
        if(*(u32*)(actor+0x1c0)==1){
            u32 savedX=*(u32*)(actor+0xec),savedZ=*(u32*)(actor+0xf4);
            *(u32*)(actor+0x1c0)=zero;
            *(u32*)(actor+8)=savedZ;
            *(u32*)actor=savedX;
        }
        *(u32*)(actionContext+BATTLE_ACTION_NEXT_STATE)=0;
    }
}

