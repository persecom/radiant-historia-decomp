/* 15 functions from 0x0207A6B8 to 0x0207B398 (main), found by ds-decomp. */
#include "common.h"
#include "falling_hazard.h"
#include "party_hp_adjustment.h"
#include "field_action_reset.h"
#include "field_actor_ai.h"
extern u8 data_0216242c[];
s32 func_02052a54(void *, s32);
s32 func_0210c2f4(void *, void *);
void func_0207ae48(s32, s32);
void *func_02044180(u16);
void linked_list_remove(void *, void *);
void func_0210c5dc(void *);
void func_02047820(u16);
void func_02047490(void);

extern void *data_021600ac;
extern void *data_02155c3c;
extern void *data_021600f0;
extern void *data_02160200;

void func_020477dc(void *, s32, s32);
void func_0206e8f0(s32, void *, s32);
void func_0210d27c(s32);

typedef struct {
    s32 x, y, z;
} Vec3_0207adbc;

extern void *gFieldMgr;
extern void *data_02160a80[];
extern u8 data_02162908[];
extern void func_021167f0(void *, s32);
extern s32 func_02079720(s32);
extern void func_020ea5d4(void *, s32);
extern u16 data_021626a8;
extern s32 func_02052520(void);
extern void *func_0210c594(s32, void *);
extern s32 func_020ef4c8(void *);
extern u8 *func_02046f90(s32, u16);
extern void func_020ed2d0(void *, s32);
/* Create a trigger's field hazard and actor unless that hazard ID is already active. */
u8 *func_0207a6b8(u8 *trigger) {
    u8 *hazard;
    u8 *actor;
    u8 *existingHazard;

    existingHazard = *(u8 **)((u8 *)data_021600ac + FALLING_HAZARD_LIST);
    while (existingHazard != NULL) {
        if (*(u16 *)(existingHazard + 4) == *(u16 *)(trigger + 0x10)) {
            return NULL;
        }
        existingHazard = *(u8 **)(existingHazard + FALLING_HAZARD_NEXT);
    }

    hazard = (u8 *)func_0210c594(0x3c, data_02155c3c);
    *(u16 *)(hazard + 4) = *(u16 *)(trigger + 0x10);
    *(u8 *)(hazard + 6) = *(u8 *)(trigger + 0x12);
    *(u16 *)(hazard + 8) = *(u16 *)(trigger + 0x14);
    *(u16 *)(hazard + 0xa) = *(u16 *)(trigger + 0x16);
    *(u8 *)(hazard + 0xc) = *(u8 *)(trigger + 0x18);

    if (*(s32 *)(trigger + 0x20) != 0) {
        *(Vec3_0207adbc *)(hazard + 0x20) = *(Vec3_0207adbc *)(trigger + 0x20);
    } else {
        *(Vec3_0207adbc *)(hazard + 0x20) = **(Vec3_0207adbc **)((u8 *)data_021600ac + 0x68);
    }
    *(Vec3_0207adbc *)(hazard + 0x10) = *(Vec3_0207adbc *)(hazard + 0x20);

    if (*(u8 *)(trigger + 0x12) == 3 || *(u8 *)(trigger + 0x12) == 4) {
        *(s32 *)(hazard + 0x10) += 0x80000;
    }
    *(s32 *)(hazard + 0x14) = func_020ef4c8(hazard + 0x20) + 0x80000;

    switch (*(u8 *)(trigger + 0x12)) {
    case 3:
    case 4:
        *(u8 **)(hazard + 0) = func_02046f90(0x157e, *(u16 *)(hazard + 4));
        func_020ed2d0(*(void **)(*(u8 **)(hazard + 0) + 0x108), 0xb);
        *(u32 *)(*(u8 **)(hazard + 0) + 0x80) &= ~0x400;
        *(u8 *)(*(u8 **)(hazard + 0) + 0x9d) = 8;
        *(u32 *)(*(u8 **)(hazard + 0) + 0xac) &= ~1;
        break;
    case 2:
        actor = func_02046f90(0x14ab, (u16)(*(u16 *)(trigger + 0x10) + FALLING_HAZARD_INSTANCE_BASE));
        *(u32 *)(actor + 0xac) &= ~1;
        *(u32 *)(actor + 0x80) &= ~0x400;
        *(u8 *)(actor + 0x9d) = 1;
        *(Vec3_0207adbc *)(actor + 0) = *(Vec3_0207adbc *)(hazard + 0x10);
        *(s32 *)(hazard + FALLING_HAZARD_GROUND_Y) = func_020ef4c8(actor);
        func_020477dc(actor, 0, 0);
        *(u8 *)(hazard + FALLING_HAZARD_FLAGS) |= 2;
        *(u8 **)(hazard + 0) = actor;
        break;
    }

    func_021167f0((u8 *)data_021600ac + FALLING_HAZARD_LIST, (s32)hazard);
    if (*(u8 *)(trigger + 0x12) == 3 || *(u8 *)(trigger + 0x12) == 4) {
        func_021167f0((u8 *)gFieldMgr + 0x40, *(s32 *)(hazard + 0));
    }
    return hazard;
}

/* Drop active hazards, apply impact effects or party damage, and remove finished actors. */
void func_0207a8cc(void) {
    s32 zero=0, one=1;
    u8 *player=*(u8 **)((u8 *)data_021600ac+0x68);
    u8 *actor;
    u8 *hazard=*(u8 **)((u8 *)data_021600ac+FALLING_HAZARD_LIST);
    u8 *nextHazard;
    s32 removeHazard;
    while(hazard) {
        nextHazard=*(u8 **)(hazard+FALLING_HAZARD_NEXT);
        if(hazard[7]==0 && hazard[6]==2) {
            removeHazard=zero;
            actor=*(u8 **)hazard;
            *(s32 *)(actor+4)-=FALLING_HAZARD_SPEED;
            if(!(hazard[FALLING_HAZARD_FLAGS]&4)) {
                s32 height=*(s32 *)(actor+4)>>12;
                if(height>=200) height=200;
                actor[FALLING_HAZARD_ALPHA]=16-(height*16)/200;
                if(actor[FALLING_HAZARD_ALPHA]==0) actor[FALLING_HAZARD_ALPHA]=one;
                else if(actor[FALLING_HAZARD_ALPHA]>=16) actor[FALLING_HAZARD_ALPHA]=16;
                if((*(s32 *)(hazard+FALLING_HAZARD_GROUND_Y)>>12)+10>height) actor[FALLING_HAZARD_ALPHA]=zero;
            }
            else actor[FALLING_HAZARD_ALPHA]=zero;
            if(*(s32 *)(actor+4)<=*(s32 *)(hazard+FALLING_HAZARD_GROUND_Y)) {
                *(s32 *)(actor+4)=*(s32 *)(hazard+FALLING_HAZARD_GROUND_Y);
                if((hazard[FALLING_HAZARD_FLAGS]&4) && (func_02052a54(actor,zero)&2)) {
                    *(u16 *)(actor+0x9a)=zero;
                    hazard[FALLING_HAZARD_FLAGS]=zero;
                    removeHazard=one;
                    *(s32 *)(actor+4)=*(s32 *)(data_0216242c+0x24)+0x100000;
                    *(u32 *)(actor+0x80)&=~2;
                }
                if(!(hazard[FALLING_HAZARD_FLAGS]&4) && (*(u32 *)(actor+0x80)&2)) {
                    func_0206e8f0(0x7c,actor,2);
                    func_020477dc(actor,one,zero);
                    actor[FALLING_HAZARD_ALPHA]=zero;
                    func_0210d27c(0x38);
                    hazard[FALLING_HAZARD_FLAGS]|=4;
                }
            }
            if(!(hazard[FALLING_HAZARD_FLAGS]&4) && func_0210c2f4(actor,player)<FALLING_HAZARD_HIT_RADIUS && *(s32 *)(actor+4)>=*(s32 *)(player+4) && *(s32 *)(actor+4)<=*(s32 *)(player+4)+FALLING_HAZARD_HIT_HEIGHT) {
                if(!(*(u32 *)(player+0xac)&0x2000)) {
                    func_0207ae48(zero,50);
                    func_0210d27c(0x2b);
                    func_0206e8f0(8,player,2);
                }
                removeHazard=one;
            }
            if(removeHazard) {
                actor=func_02044180((u16)(*(u16 *)(actor+0x90)-FALLING_HAZARD_INSTANCE_BASE));
                if(actor) {
                    linked_list_remove((u8 *)gFieldMgr+0xb8,actor);
                    if(actor) func_0210c5dc(actor);
                }
                hazard[7]=one;
                func_02047820((u16)(*(u16 *)(hazard+4)+FALLING_HAZARD_INSTANCE_BASE));
                func_02047490();
            }
        }
        hazard=nextHazard;
    }
}

/* Queue a field interaction from button or touch input and select its directional indicator animation. */
s32 func_0207ab34(s32 interaction) {
u8 *indicator;
u8 *actorOrIndicator;
u8 *field=data_021600ac;
actorOrIndicator=*(u8 **)(field+0x68);
if(data_021626a8&1) {
*(s32 *)(field+0x10)=8;
*(s32 *)(field+0x370)=interaction;
func_021167f0((u8 *)gFieldMgr+0x40,interaction);
*(u32 *)(actorOrIndicator+0xac)|=0x2000000;
indicator=*(u8 **)((u8 *)data_02160a80[0]+0x3c);
while(indicator) {if(*(u32 *)(indicator+8)==0x32c9) goto buttonIndicatorFound;indicator=*(u8 **)(indicator+0x38);}
indicator=0;
buttonIndicatorFound:
if(indicator) {
s32 direction=func_02079720(interaction);
if(direction==4) return 0;
if(direction==0 || direction==2) func_020ea5d4(indicator,5); else func_020ea5d4(indicator,4);
}
return 1;
}
if(func_02052520()) {
field[0x374]=0;
*(s32 *)(field+0x10)=8;
*(s32 *)(field+0x370)=interaction;
func_021167f0((u8 *)gFieldMgr+0x40,interaction);
*(u32 *)(actorOrIndicator+0xac)|=0x2000000;
actorOrIndicator=*(u8 **)((u8 *)data_02160a80[0]+0x3c);
while(actorOrIndicator) {if(*(u32 *)(actorOrIndicator+8)==0x32c9) goto touchIndicatorFound;actorOrIndicator=*(u8 **)(actorOrIndicator+0x38);}
actorOrIndicator=0;
touchIndicatorFound:
{
s32 direction=func_02079720(interaction);
if(direction==4) return 0;
if(direction==0 || direction==2) func_020ea5d4(actorOrIndicator,5); else func_020ea5d4(actorOrIndicator,4);
}
field[0x374]++;
if(*(u16 *)(data_02162908+4)==0) field[0x374]=0;
return 1;
}
return 0;
}

/* Queue an interaction and select its indicator animation from the player's facing. */
void func_0207ace8(s32 interaction) {
    u8 *field = (u8 *)data_021600ac;
    u8 *indicator;
    s32 direction;
    field[FIELD_INTERACTION_INDICATOR_ACTIVE] = 0;
    *(s32 *)(field + FIELD_INTERACTION_MODE) = FIELD_INTERACTION_MODE_ACTIVE;
    *(s32 *)(field + FIELD_INTERACTION_TARGET) = interaction;
    func_021167f0((u8 *)gFieldMgr + FIELD_MANAGER_INTERACTION_LIST, interaction);
    indicator = *(u8 **)((u8 *)data_02160a80[0] + FIELD_INDICATOR_LIST);
    while (indicator != NULL) {
        if (*(u32 *)(indicator + FIELD_INDICATOR_ID) == FIELD_INTERACTION_INDICATOR_ID) {
            goto found;
        }
        indicator = *(u8 **)(indicator + FIELD_INDICATOR_NEXT);
    }
    indicator = NULL;
found:
    direction = func_02079720(interaction);
    if (direction == FIELD_INDICATOR_DIRECTION_INVALID) {
        return;
    }
    if (direction == 0 || direction == 2) {
        func_020ea5d4(indicator, FIELD_INDICATOR_VERTICAL);
    } else {
        func_020ea5d4(indicator, FIELD_INDICATOR_HORIZONTAL);
    }
    field[FIELD_INTERACTION_INDICATOR_ACTIVE]++;
    if (*(u16 *)(data_02162908 + FIELD_TOUCH_ACTIVE) == 0) {
        field[FIELD_INTERACTION_INDICATOR_ACTIVE] = 0;
    }
}

/* Start a target action, attach its effect, and save the player's position. */
void func_0207adbc(void *targetActor) {
    u8 *action = *(u8 **)((u8 *)data_021600f0 + FIELD_ACTION_PRIMARY_BLOCK);
    u8 *player;
    action[FIELD_ACTION_STATE] = FIELD_ACTION_ACTIVE;
    *(u16 *)(action + FIELD_ACTION_TARGET_ID) = *(u16 *)((u8 *)targetActor + FIELD_ACTION_ACTOR_ID);
    *(u16 *)(action + FIELD_ACTION_TIMER) = FIELD_ACTION_INITIAL_TIMER;
    func_0206e8f0(FIELD_ACTION_EFFECT, targetActor, FIELD_ACTION_ATTACHMENT_REFERENCE);
    player = *(u8 **)((u8 *)data_021600ac + FIELD_ACTION_PLAYER_ACTOR);
    *(FieldActionPosition *)(player + FIELD_ACTION_SAVED_POSITION) = *(FieldActionPosition *)player;
    *(s32 *)((u8 *)data_021600ac + FIELD_ACTION_STARTED) = 1;
    func_0210d27c(FIELD_ACTION_SOUND);
}

BOOL func_0207ae24(void) {
    /* Report whether the primary field action is active. */
    return (*(u8 **)((u8 *)data_021600f0 + FIELD_ACTION_PRIMARY_BLOCK))[FIELD_ACTION_STATE] == FIELD_ACTION_ACTIVE;
}

void *func_020bd438(u8);
void *func_02021f10(u8);
void func_02057f5c(void);
/* Damage or heal active party members by a fixed amount or max-HP percentage, then refresh the HUD. */
void func_0207ae48(s32 adjustmentMode, s32 amount) {
    u16 adjustment;
    u8 slotIndex;
    if (amount == 0) return;
    adjustment = (u16)amount;
    for (slotIndex = 0; slotIndex < PARTY_HP_ADJUST_SLOT_COUNT; slotIndex++) {
        u8 *slot = func_020bd438(slotIndex);
        u8 *member;
        if (!slot || !(*(u16 *)slot & PARTY_HP_ADJUST_SLOT_ACTIVE)) continue;
        member = func_02021f10(slot[PARTY_HP_ADJUST_SLOT_CHARACTER]);
        if (!member) continue;
        if (adjustmentMode == PARTY_HP_ADJUST_FIXED) {
            if (amount > 0) {
                if (*(u16 *)(member + PARTY_CURRENT_HP) > amount) *(u16 *)(member + PARTY_CURRENT_HP) -= adjustment;
                else *(u16 *)(member + PARTY_CURRENT_HP) = 1;
            } else {
                s32 maxHp = *(u16 *)(member + PARTY_MAX_HP) + *(s16 *)(member + PARTY_BONUS_HP);
                if (*(u16 *)(member + PARTY_CURRENT_HP) - amount > maxHp) *(u16 *)(member + PARTY_CURRENT_HP) = maxHp;
                else *(u16 *)(member + PARTY_CURRENT_HP) -= adjustment;
            }
        } else {
            s32 maxHp = *(u16 *)(member + PARTY_MAX_HP) + *(s16 *)(member + PARTY_BONUS_HP);
            s32 magnitude = amount;
            u16 hpDelta;
            if (amount < 0) magnitude = -amount;
            hpDelta = maxHp * magnitude / PARTY_HP_ADJUST_PERCENT_SCALE;
            if (amount > 0) {
                if (*(u16 *)(member + PARTY_CURRENT_HP) > hpDelta) *(u16 *)(member + PARTY_CURRENT_HP) -= hpDelta;
                else *(u16 *)(member + PARTY_CURRENT_HP) = 1;
            } else {
                if (*(u16 *)(member + PARTY_CURRENT_HP) + hpDelta > maxHp) *(u16 *)(member + PARTY_CURRENT_HP) = maxHp;
                else *(u16 *)(member + PARTY_CURRENT_HP) += hpDelta;
            }
        }
    }
    func_02057f5c();
}

/* Clear field-action state and release the player's action flags. */
void func_0207af60(void) {
    u8 *action = *(u8 **)((u8 *)data_021600f0 + FIELD_ACTION_PRIMARY_BLOCK);
    u8 *secondaryAction = *(u8 **)((u8 *)data_021600f0 + FIELD_ACTION_SECONDARY_BLOCK);
    u8 *field;
    if (action[FIELD_ACTION_STATE] == FIELD_ACTION_ACTIVE) {
        *((u8 *)data_021600ac + FIELD_ACTION_FINISHED_FLAG) = 1;
    }
    action[FIELD_ACTION_STATE] = 0;
    *(u16 *)(action + FIELD_ACTION_TIMER) = 0;
    *(u16 *)(action + FIELD_ACTION_TARGET_ID) = 0;
    secondaryAction[FIELD_ACTION_STATE] = 0;
    field = data_021600ac;
    if (field != NULL) {
        u8 *player = *(u8 **)(field + FIELD_ACTION_PLAYER_ACTOR);
        if (player != NULL) {
            *(u32 *)(player + FIELD_ACTION_ACTOR_FLAGS) &= ~FIELD_ACTION_CLEAR_FLAGS;
        }
    }
}

void func_0207b148(void);
extern void *data_02155c3c;
void *func_0210c594(s32, void *);
void func_021167ac(void *, s32);
void func_0207cc6c(void);
void func_0207ccb4(void);
void func_0207ccfc(void);
void func_0207cd44(void);
void func_0207cd8c(void);
void func_0207afc8(void) {
    /* Allocate the five field object lists and install their removal callbacks once. */
    if(data_021600f0) return;
    data_021600f0=func_0210c594(FIELD_OBJECT_GROUPS_SIZE,data_02155c3c);
    *(void **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_0)=func_0210c594(24,data_02155c3c);
    *(void **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_1)=func_0210c594(36,data_02155c3c);
    *(void **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_2)=func_0210c594(20,data_02155c3c);
    *(void **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_3)=func_0210c594(20,data_02155c3c);
    *(void **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_4)=func_0210c594(20,data_02155c3c);
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_0)+FIELD_OBJECT_GROUP_LIST,FIELD_OBJECT_GROUP_0_LINK);
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_1)+FIELD_OBJECT_GROUP_LIST,FIELD_OBJECT_GROUP_1_LINK);
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_2)+FIELD_OBJECT_GROUP_LIST,FIELD_OBJECT_GROUP_2_LINK);
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_3)+FIELD_OBJECT_GROUP_LIST,FIELD_OBJECT_GROUP_3_LINK);
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_4)+FIELD_OBJECT_GROUP_LIST,FIELD_OBJECT_GROUP_4_LINK);
    *(void (**)(void))(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_0)+FIELD_OBJECT_GROUP_REMOVE_CALLBACK)=func_0207cc6c;
    *(void (**)(void))(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_1)+FIELD_OBJECT_GROUP_REMOVE_CALLBACK)=func_0207ccb4;
    *(void (**)(void))(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_2)+FIELD_OBJECT_GROUP_REMOVE_CALLBACK)=func_0207ccfc;
    *(void (**)(void))(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_3)+FIELD_OBJECT_GROUP_REMOVE_CALLBACK)=func_0207cd44;
    *(void (**)(void))(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_4)+FIELD_OBJECT_GROUP_REMOVE_CALLBACK)=func_0207cd8c;
    func_021167ac(*(u8 **)((u8 *)data_021600f0+FIELD_OBJECT_GROUP_1)+FIELD_OBJECT_GROUP_1_AUX_LIST,12);
    func_0207b148();
}

/* Initialize the field object selection to the first eligible entry. */
void func_0207b148(void) {
    if (data_021600f0 == NULL) {
        return;
    }
    *(u8 *)data_021600f0 = 0;
    if (*(u8 *)data_021600f0 == 0) {
        if ((*(u32 *)((u8 *)data_02160200 + FIELD_OBJECT_SELECTION_FLAGS) & FIELD_OBJECT_SELECTION_0_MASK) != 0) {
            return;
        }
    }
    (*(u8 *)data_021600f0)++;
    if (*(u8 *)data_021600f0 == 1) {
        if ((*(u32 *)((u8 *)data_02160200 + FIELD_OBJECT_SELECTION_FLAGS) & FIELD_OBJECT_SELECTION_1_MASK) != 0) {
            return;
        }
    }
    (*(u8 *)data_021600f0)++;
    if (*(u8 *)data_021600f0 == 2) {
        if ((*(u32 *)((u8 *)data_02160200 + FIELD_OBJECT_SELECTION_FLAGS) & FIELD_OBJECT_SELECTION_2_MASK) != 0) {
            return;
        }
    }
    (*(u8 *)data_021600f0)++;
    if (*(u8 *)data_021600f0 == 3) {
        if (data_02160200 != NULL) {
            return;
        }
    }
}

void func_0207b214(void) {
}

void func_0207b218(void) {
    u32 eligible[4];
    u32 flags;
    /* Walk the field object selection backward until it names an eligible entry. */
    if (data_021600f0 == NULL) {
        return;
    }
    flags = *(u32 *)((u8 *)data_02160200 + 0x34);
    eligible[0] = flags & 0x10;
    eligible[1] = flags & 0x8;
    eligible[2] = flags & 0x20;
    eligible[3] = flags & 0x40;
    if (eligible[2] == 0 && eligible[3] == 0 && eligible[1] == 0 && eligible[0] == 0) {
        return;
    }
    while (1) {
        u8 selection = *(u8 *)data_021600f0;
        if (eligible[selection] != 0) {
            return;
        }
        if (selection != 0) {
            *(u8 *)data_021600f0 = selection - 1;
        } else {
            *(u8 *)data_021600f0 = 3;
        }
    }
}

/* Start the group-0 field action, save the player's position, and play its sound. */
void func_0207b2c0(void) {
    u8 *actionGroup = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_0);
    u8 *playerActor = *(u8 **)((u8 *)data_021600ac + 0x68);
    func_020477dc(playerActor, 5, 1);
    *(u16 *)(actionGroup + 2) = 0x15;
    actionGroup[0] = 1;
    *(u32 *)(playerActor + 0xac) |= 0x800;
    *(u32 *)(playerActor + 0xac) &= ~0x40;
    *(Vec3_0207adbc *)(playerActor + 0x24) = *(Vec3_0207adbc *)playerActor;
    func_0210d27c(0x62);
}

void func_020477dc(void *, s32, s32);
/* Report whether the group-0 field action is active, if its manager exists. */
BOOL func_0207b32c(void) {
    if (data_021600f0 == NULL) {
        return FALSE;
    }
    return (*(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_0))[0] != 0;
}

/* Check whether behavior 0x47 or 0x51 has no pending action latch. */
BOOL func_0207b35c(void *actor) {
    u8 *ai = *(u8 **)((u8 *)actor + FIELD_ACTOR_AI);
    if (ai == NULL) {
        return FALSE;
    }
    if (ai[FIELD_AI_BEHAVIOR] == 0x47 || ai[FIELD_AI_BEHAVIOR] == 0x51) {
        if (*(u16 *)(ai + FIELD_AI_ACTION_LATCH) == 0) {
            return TRUE;
        }
    }
    return FALSE;
}

