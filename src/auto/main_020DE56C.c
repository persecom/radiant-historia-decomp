/* 14 functions from 0x020DE56C to 0x020DF56C (main), found by ds-decomp. */
#include "common.h"
#include "battle_search_ui.h"
#include "battle_command.h"
#include "battle_turn_conditions.h"
typedef BattleTargetOrder TargetOrder;
extern const TargetOrder data_02144948,data_02144934,data_0214495c;
extern s32 func_0202c658(void *);
extern u8 *func_0202c920(u8);
extern u8 *data_02160244,*data_02160260;
extern u32 gLcgState[3];
static inline u16 RandomRange_020de56c(u16 max) {
 u32 *state=gLcgState;
 u32 value=state[1]*state[0]+state[2];
 state[0]=value;
 if(max==0)return (u16)(value>>16);
 else return (u16)(((value>>16)*max)>>16);
}
extern u8 *func_02032240(void);

extern u8 *func_0202c7d8(s32);
extern void *func_020de534(void *);
extern u8 *data_02160a6c;
extern u8 *data_02160a74;

void func_020220b0(u32, u32);
s32 func_02065c44(void *);
void *func_020de56c(void *);
void func_020df224(void *, u8 *);
void func_020e2788(u32);
void *func_020de56c(void *actorObject) {
    /* Reuse an eligible target, then choose by grid preference or random party member. */
    u8 *actor=actorObject;
    u8 *previousTarget=*(u8 **)(*(u8 **)(actor+BATTLE_ACTOR_ACTION_CONTEXT)+4);
    if(previousTarget && *(u32 *)(*(u8 **)(previousTarget+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return previousTarget;
    switch(**(u8 **)(actor+BATTLE_ACTOR_UNIT)){
        case 0:
        switch(func_0202c658(actor)){
            default:goto finish;
            case 9:{
                BattleTargetOrder slot9Order=data_02144948;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot9Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
            case 10:{
                BattleTargetOrder slot10Order=data_02144934;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot10Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
            case 11:{
                BattleTargetOrder slot11Order=data_0214495c;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot11Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
        }
        previousTarget=0;
        finish:return previousTarget;
        case 1:{
            u8 *battleScene=data_02160a6c;
            s32 eligibleCount=0;
            u8 *candidate=*(u8 **)(battleScene+BATTLE_SCENE_ACTORS_AC);
            s32 targetIndex;
            u16 chosenIndex;
            while(candidate){
                if(*(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))eligibleCount++;
                candidate=*(u8 **)(candidate+BATTLE_ACTOR_NEXT_AC);
            }
            if(eligibleCount==0)return 0;
            chosenIndex=0;
            if(eligibleCount!=1){
                chosenIndex=RandomRange_020de56c(eligibleCount);
            }
            candidate=*(u8 **)(battleScene+BATTLE_SCENE_ACTORS_AC);
            for(targetIndex=0;candidate;candidate=*(u8 **)(candidate+BATTLE_ACTOR_NEXT_AC)){
                if(*(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY)){
                    if(chosenIndex==targetIndex)return candidate;
                    targetIndex++;
                }
            }
            break;
        }
    }
    return 0;
}

/* Return the first primary actor occupying one of the nine battle-grid cells. */
u8 *func_020de810(void) {
    u8 cellIndex;
    for (cellIndex = 0; cellIndex < BATTLE_GRID_CELL_COUNT; cellIndex++) {
        u8 *actor = func_0202c7d8((s8)cellIndex);
        if (actor != NULL) {
            return actor;
        }
    }
    return NULL;
}

/* For mode zero, return the first occupant found by probing cell indices 9 through 11. */
u8 *func_020de844(s32 mode) {
    if (mode == 0) {
        u8 probeIndex = 0;
        do {
            u8 *occupant = func_0202c7d8((s8)(u8)(probeIndex + 9));
            if (occupant != NULL) {
                return occupant;
            }
            probeIndex++;
        } while (probeIndex < 3);
    }
    return NULL;
}

#pragma opt_propagation off
void func_020de888(void)
{
  /* Group consecutive queued actions by actor side and mark their actors for execution. */
  u8 *queuedAction;
  u8 *actorOrAction;
  u8 *batch;
  u8 *actionOrActor;
  u8 *actionState;
  s32 batchIndex = 0;
  batch = *((u8 **) data_02160244);
  queuedAction = func_02032240();
  while (queuedAction)
  {
    if (batchIndex == 0)
    {
      *((u8 **) ((batch + BATTLE_BATCH_ACTIONS) + (batchIndex * 4))) = queuedAction;
      actionOrActor = *((u8 **) queuedAction);
      batch[BATTLE_BATCH_SIDE] = *(*((u8 **) (actionOrActor + BATTLE_ACTOR_UNIT)));
      actorOrAction = *((u8 **) (queuedAction + 8));
      if (((actorOrAction[0] == 4) && ((*((s32 *) (data_02160260 + 0x88))) == 0)) != 0)
      {
        s32 partyStatTotal = 0;
        s32 opposingStatAverage;
        u8 *actorLists = data_02160a6c;
        u16 randomPercent;
        u8 *actor = *((u8 **) (actorLists + BATTLE_SCENE_ACTORS_AC));
        while (actor)
        {
          partyStatTotal += *((s16 *) ((*((u8 **) (actor + BATTLE_ACTOR_UNIT))) + BATTLE_UNIT_STAT_BA));
          actor = *((u8 **) (actor + BATTLE_ACTOR_NEXT_AC));
        }
        opposingStatAverage = 0;
        actor = *((u8 **) (actorLists + BATTLE_SCENE_ACTORS_B8));
        while (actor)
        {
          opposingStatAverage += *((s16 *) ((*((u8 **) (actor + BATTLE_ACTOR_UNIT))) + BATTLE_UNIT_STAT_BA));
          actor = *((u8 **) (actor + BATTLE_ACTOR_NEXT_B8));
        }
        opposingStatAverage /= *((u16 *) (actorLists + BATTLE_SCENE_COUNT_C0));
        {
          u32 randomHigh = ((gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2]) >> 16);
          randomPercent = (u16) ((randomHigh * 100) >> 16);
        }
        if ((((partyStatTotal / 3) - (opposingStatAverage * 5)) + 60) >= randomPercent)
        {
          *((u32 *) ((*((u8 **) (actionOrActor + BATTLE_ACTOR_ACTION_CONTEXT))) + BATTLE_ACTION_FLAGS)) |= 4;
        }
      }
      if ((*((u16 *) (queuedAction + BATTLE_QUEUE_FLAGS))) & 2)
      {
        return;
      }
      actionState = *((u8 **) (actionOrActor + BATTLE_ACTOR_ACTION_CONTEXT));
      (*((s8 *) (actionState + BATTLE_ACTION_BATCH_USES)))++;
      *((u32 *) (actionState + BATTLE_ACTION_FLAGS)) |= 1;
      *((u32 *) (actionState + BATTLE_ACTION_FLAGS)) &= ~BATTLE_ACTION_KIND_3_FLAG;
      if (actorOrAction[0] == 3)
      {
        *((u32 *) (actionState + BATTLE_ACTION_FLAGS)) |= BATTLE_ACTION_KIND_3_FLAG;
      }
    }
    else
      if (batchIndex >= 1)
    {
      u8 *candidateState;
      s32 uniqueActor;
      s32 priorIndex;
      u8 actorSide;
      actorOrAction = *((u8 **) queuedAction);
      actionOrActor = *((u8 **) (queuedAction + 8));
      actorSide = *(*((u8 **) (actorOrAction + BATTLE_ACTOR_UNIT)));
      if (actorSide != batch[BATTLE_BATCH_SIDE])
      {
        return;
      }
      if ((actorSide == 1) && (actionOrActor[0x14] == 1))
      {
        return;
      }
      if ((*((u16 *) (queuedAction + BATTLE_QUEUE_FLAGS))) & 2)
      {
        return;
      }
      uniqueActor = 1;
      if (actorSide == 1)
      {
        for (priorIndex = 0; priorIndex < (*((s8 *) (batch + BATTLE_BATCH_COUNT))); priorIndex++)
        {
          if (actorOrAction == (*(*((u8 ***) ((batch + BATTLE_BATCH_ACTIONS) + (priorIndex * 4))))))
          {
            uniqueActor = 0;
          }
        }
      }
      if (!uniqueActor)
      {
        return;
      }
      if (actorSide == batch[BATTLE_BATCH_SIDE])
      {
        candidateState = *((u8 **) (actorOrAction + BATTLE_ACTOR_ACTION_CONTEXT));
        (*((s8 *) (candidateState + BATTLE_ACTION_BATCH_USES)))++;
        *((u32 *) (candidateState + BATTLE_ACTION_FLAGS)) |= 1;
        *((u32 *) (candidateState + BATTLE_ACTION_FLAGS)) &= ~BATTLE_ACTION_KIND_3_FLAG;
        if (actionOrActor[0] == 3)
        {
          *((u32 *) (candidateState + BATTLE_ACTION_FLAGS)) |= BATTLE_ACTION_KIND_3_FLAG;
        }
        (*((s8 *) (batch + BATTLE_BATCH_COUNT)))++;
        *((u8 **) ((batch + BATTLE_BATCH_ACTIONS) + (batchIndex * 4))) = queuedAction;
      }
    }
    batchIndex++;
    if (*((s8 *) (batch + BATTLE_BATCH_COUNT)) >= 10)
    {
      return;
    }
    queuedAction = *((u8 **) (queuedAction + BATTLE_QUEUE_NEXT));
  }
}
#pragma opt_propagation on
/* Build a 3x3(+sides) cell bitmask for a skill's AoE pattern around anchor cell. */
u32 func_020deaf0(u8 *skill, s32 cell, s32 side) {
    s32 neighbor;
    u32 mask = 1u << cell;
    if (skill == NULL) return 0;
    switch (skill[6]) {
    case BATTLE_AOE_COL:
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        neighbor = cell + 6;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_ROW_NEIGHBOR:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_PLUS:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_CUSTOM_BITS: {
        u16 i;
        u16 bits = *(u16 *)(skill + 0x38);
        for (i = 0; i < 12; i++) {
            if (bits & (1u << i)) mask |= 1u << i;
        }
        break;
    }
    case BATTLE_AOE_L_SHAPE:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell - 2;
        if (neighbor / 3 == (cell / 3) - 1 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_RING:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && cell - 3 >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        if (cell % 3 <= 1 && cell / 3 >= 1) mask |= 1u << (cell - 2);
        if (cell % 3 <= 1 && cell / 3 <= 1) mask |= 1u << (cell + 4);
        if (cell % 3 >= 1 && cell / 3 <= 1) mask |= 1u << (cell + 2);
        if (cell % 3 >= 1 && cell / 3 >= 1) mask |= 1u << (cell - 4);
        break;
    case BATTLE_AOE_FORWARD_FAN:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3 && cell + 3 < 9) mask |= 1u << neighbor;
        if (cell % 3 <= 1 && cell / 3 <= 1) mask |= 1u << (cell + 4);
        if (cell % 3 >= 1 && cell / 3 <= 1) mask |= 1u << (cell + 2);
        break;
    case BATTLE_AOE_SIDE:
        if (side == 0) mask |= 0xe00;
        else if (side == 1) mask |= 0x1ff;
        break;
    case BATTLE_AOE_RIGHT:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3 && neighbor < 9) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_ENEMY_SIDE:
        mask |= 0xe00;
        break;
    case BATTLE_AOE_FULL_COL: {
        s32 q = cell % 3;
        if (q == 0) mask |= 0x49;
        else if (q == 1) mask |= 0x92;
        else if (q == 2) mask |= 0x124;
        break;
    }
    case BATTLE_AOE_FULL_ROW:
        if (cell / 3 == 0) mask |= 0x7;
        else if (cell / 3 == 1) mask |= 0x38;
        else if (cell / 3 == 2) mask |= 0x1c0;
        break;
    case BATTLE_AOE_TWO_ROWS:
        if (cell / 3 == 0) mask |= 0x3f;
        else mask |= 0x1f8;
        break;
    case BATTLE_AOE_CROSS:
        mask |= 1u << cell;
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3 && cell + 3 < 9) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    }
    return mask;
}

void *func_020defcc(u16 enemyId) {
    /* Find an active enemy with this unit ID that has not joined the action group. */
    u8 *battleScene = data_02160a6c;
    u8 *enemy;
    if (battleScene == NULL) {
        return NULL;
    }
    enemy = *(u8 **)(battleScene + BATTLE_SCENE_ACTORS_70);
    while (enemy != NULL) {
        if (*(void **)(*(u8 **)(enemy + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_STATUS_ENABLED) != NULL) {
            if (*(u16 *)(enemy + BATTLE_ACTOR_UNIT_ID) == enemyId) {
                if (func_020de534(enemy) == NULL) {
                    return enemy;
                }
            }
        }
        enemy = *(u8 **)(enemy + BATTLE_ACTOR_NEXT_70);
    }
    return NULL;
}

/* Advance the battle menu transition and clear its flags when closing completes. */
BOOL func_020df03c(s32 direction) {
    u8 *battleUi = data_02160a74;
    volatile s16 *progress = (volatile s16 *)(battleUi + BATTLE_UI_TRANSITION_PROGRESS);
    if (direction == BATTLE_UI_TRANSITION_OPEN) {
        *progress = *progress + BATTLE_UI_TRANSITION_STEP;
        if (*progress <= BATTLE_UI_TRANSITION_DURATION) {
            goto incomplete;
        }
        *progress = BATTLE_UI_TRANSITION_DURATION;
        return TRUE;
    }
    if (direction == BATTLE_UI_TRANSITION_CLOSE) {
        *progress = *progress - BATTLE_UI_TRANSITION_STEP;
        if (*progress >= 0) {
            goto incomplete;
        }
        *progress = 0;
        *(u32 *)(battleUi + BATTLE_SEARCH_UI_FLAGS) &= ~BATTLE_UI_TRANSITION_FLAG_2;
        *(u32 *)(battleUi + BATTLE_SEARCH_UI_FLAGS) &= ~BATTLE_UI_TRANSITION_FLAG_800;
        return TRUE;
    }
incomplete:
    return FALSE;
}

/* Interpolate the battle menu's layout values from its opening or closing progress. */
void func_020df0c0(void) {
    u8 **uiAddress = &data_02160a74;
    u8 *battleUi = *uiAddress;
    *(s16 *)(battleUi + BATTLE_UI_TRANSITION_VALUE_A4) = (s16)(*(s16 *)(battleUi + BATTLE_UI_TRANSITION_PROGRESS) * 0x18 / BATTLE_UI_TRANSITION_DURATION + 0x32);
    *(s16 *)(battleUi + BATTLE_UI_TRANSITION_VALUE_A6) = (s16)(0x6 - *(s16 *)(battleUi + BATTLE_UI_TRANSITION_PROGRESS) * 0x6 / BATTLE_UI_TRANSITION_DURATION);
    *(s16 *)(battleUi + BATTLE_UI_TRANSITION_VALUE_AA) = (s16)(*(s16 *)(battleUi + BATTLE_UI_TRANSITION_PROGRESS) * 0xb4 / BATTLE_UI_TRANSITION_DURATION);
    *(s16 *)(battleUi + BATTLE_UI_TRANSITION_VALUE_AC) = (s16)(*(s16 *)(battleUi + BATTLE_UI_TRANSITION_PROGRESS) * 0x8e / BATTLE_UI_TRANSITION_DURATION);
}

void func_020df164(void) {
    /* Keep a party action's target consistent with its skill's target category. */
    u8 **uiPointer = &data_02160a74;
    u8 *battleUi = *uiPointer;
    u8 *actor;
    u8 *target;
    void *skill;
    u32 *action;
    *(s16 *)(battleUi + 0xca) = -1;
    action = **(u32 ***)(battleUi + BATTLE_SEARCH_UI_TURN);
    actor = (u8 *)action[BATTLE_SELECTED_ACTOR];
    target = (u8 *)action[BATTLE_SELECTED_TARGET];
    if (*(u8 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT)) != BATTLE_SEARCH_UNIT_PARTY) {
        return;
    }
    skill = (void *)action[BATTLE_SELECTED_SKILL];
    if (target != NULL) {
        if (func_02065c44(skill) == 0 && *(u8 *)(*(u8 **)(target + BATTLE_ACTOR_UNIT)) == BATTLE_SEARCH_UNIT_ENEMY) {
            action[BATTLE_SELECTED_TARGET] = (u32)actor;
            return;
        }
        if (*(u8 *)(*(u8 **)(target + BATTLE_ACTOR_UNIT)) != BATTLE_SEARCH_UNIT_PARTY) {
            return;
        }
        if (func_02065c44(skill) == 0) {
            return;
        }
        action[BATTLE_SELECTED_TARGET] = (u32)func_020de56c(actor);
    } else {
        if (func_02065c44(skill) == 0) {
            action[BATTLE_SELECTED_TARGET] = (u32)actor;
            return;
        }
        if (func_02065c44(skill) == 0) {
            return;
        }
        action[BATTLE_SELECTED_TARGET] = (u32)func_020de56c(actor);
    }
}

/* Apply the action's signed MP adjustment and clamp the actor to maximum MP. */
void func_020df224(void *actor, u8 *action) {
    s16 mpAdjustment;
    u8 *unit;
    s16 maximumMp;
    if (action != NULL && actor != NULL && *(s16 *)(action + BATTLE_SELECTED_ACTION_MP_ADJUSTMENT) != 0) {
        mpAdjustment = *(s16 *)(action + BATTLE_SELECTED_ACTION_MP_ADJUSTMENT);
        unit = *(u8 **)((u8 *)actor + BATTLE_COMMAND_ACTOR_DATA);
        *(s16 *)(unit + BATTLE_UNIT_MP) += mpAdjustment;
        unit = *(u8 **)((u8 *)actor + BATTLE_COMMAND_ACTOR_DATA);
        maximumMp = *(s16 *)(unit + BATTLE_UNIT_MAX_MP);
        if (*(s16 *)(unit + BATTLE_UNIT_MP) > maximumMp) {
            *(s16 *)(unit + BATTLE_UNIT_MP) = maximumMp;
        }
    }
}

/* Apply the action's MP adjustment, refund item actions, and refill eligible actors' gauge. */
void func_020df260(u8 *actor, u8 *action) {
    u8 gaugeActionIndex;
    u8 *unit;
    func_020df224(actor, action);
    if (action[0] == 5) {
        func_020220b0(action[1], 1);
        return;
    }
    gaugeActionIndex = (u8)((s8)(*(s8 *)(action + 0x1a) - 2));
    if (gaugeActionIndex > 1) {
        return;
    }
    unit = *(u8 **)(actor + BATTLE_COMMAND_ACTOR_DATA);
    *(s16 *)(unit + BATTLE_COMMAND_ACTOR_GAUGE) += 100;
    unit = *(u8 **)(actor + BATTLE_COMMAND_ACTOR_DATA);
    if (*(s16 *)(unit + BATTLE_COMMAND_ACTOR_GAUGE) <= 100) {
        return;
    }
    *(s16 *)(unit + BATTLE_COMMAND_ACTOR_GAUGE) = 100;
    func_020e2788((s16)(1U << *(u16 *)(actor + BATTLE_COMMAND_ACTOR_ID)));
}

/* Consume one item or a full battle gauge when the selected action requires it. */
BOOL func_020df2ec(u8 *actor, u8 *action) {
    u8 gaugeActionKind;
    u8 *unit;
    if (action[0] == 5) {
        if ((u32)func_02022068(action[1]) < 1) return FALSE;
        func_020220b0(action[1], -1);
        return TRUE;
    }
    gaugeActionKind = (u8)(s8)(*(s8 *)(action + 0x1a) - 2);
    if (gaugeActionKind <= 1) {
        u32 one = 1;
        unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        if (*(s16 *)(unit + BATTLE_UNIT_GAUGE) < BATTLE_GAUGE_FULL) return FALSE;
        *(s16 *)(unit + BATTLE_UNIT_GAUGE) -= BATTLE_GAUGE_FULL;
        ((void (*)(u32,s32))func_020e2788)((s16)(one << *(u16 *)(actor + 0x90)), 0);
        return one;
    }
    return TRUE;
}

extern void func_020220b0(u32, u32);
extern void func_020e2788(u32);
/* Clear, set, remove, or test battle UI input flags; tests succeed if any masked bit is set. */
s32 func_020df38c(s32 operation, u32 flagMask) {
    u8 *battleUi = data_02160a74;
    if (operation == BATTLE_UI_INPUT_CLEAR) {
        *(u32 *)(battleUi + BATTLE_UI_INPUT_FLAGS) = 0;
        goto end;
    }
    if (operation == BATTLE_UI_INPUT_SET) {
        *(u32 *)(battleUi + BATTLE_UI_INPUT_FLAGS) |= flagMask;
        goto end;
    }
    if (operation == BATTLE_UI_INPUT_REMOVE) {
        *(u32 *)(battleUi + BATTLE_UI_INPUT_FLAGS) &= ~flagMask;
        goto end;
    }
    if (operation == BATTLE_UI_INPUT_TEST) {
        if (*(u32 *)(battleUi + BATTLE_UI_INPUT_FLAGS) & flagMask) {
            return 1;
        }
    }
end:
    return 0;
}

extern u8 *func_020ddb90(u16);
void func_020df3f4(u8 *excludedActor, s32 mode) {
    /* Update party actor flag 2 and the paired actors' flag 0x2000 for the requested mode. */
    u8 *actor;
    u8 *pairedActor;

    if (mode == 0) {
        for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC); actor != NULL; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
            *(u32 *)(actor + BATTLE_ACTOR_FLAGS) |= 2;
            pairedActor = func_020ddb90((u16)(*(u16 *)(actor + 0x90) + 0x190));
            if (pairedActor != NULL) {
                *(u32 *)(pairedActor + BATTLE_ACTOR_FLAGS) &= ~0x2000;
            }
        }
    } else if (mode == 1) {
        for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC); actor != NULL; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
            if (excludedActor != actor) {
                *(u32 *)(actor + BATTLE_ACTOR_FLAGS) &= ~2;
                pairedActor = func_020ddb90((u16)(*(u16 *)(actor + 0x90) + 0x190));
                if (pairedActor != NULL) {
                    *(u32 *)(pairedActor + BATTLE_ACTOR_FLAGS) |= 0x2000;
                }
            }
        }
    } else if (mode == 2) {
        for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC); actor != NULL; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
            *(u32 *)(actor + BATTLE_ACTOR_FLAGS) &= ~2;
            pairedActor = func_020ddb90((u16)(*(u16 *)(actor + 0x90) + 0x190));
            if (pairedActor != NULL) {
                *(u32 *)(pairedActor + BATTLE_ACTOR_FLAGS) |= 0x2000;
            }
        }
    } else if (mode == 3) {
        for (actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC); actor != NULL; actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC)) {
            pairedActor = func_020ddb90((u16)(*(u16 *)(actor + 0x90) + 0x190));
            if (pairedActor != NULL) {
                *(u32 *)(pairedActor + BATTLE_ACTOR_FLAGS) |= 0x2000;
            }
        }
    }
}

