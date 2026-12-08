/* 15 functions from 0x020437F0 to 0x020447A4 (main), found by ds-decomp. */
#include "common.h"
#include "scene_callbacks.h"
#include "field_save_snapshot.h"
#include "actor_motion.h"
#include "field_actor_ai.h"
extern u8 data_02146438[],data_02146460[];
extern u8 data_02146408[],data_02146410[];
extern void *data_021600b8;
extern u8 *func_0204680c(void *,u32);
extern void func_0210eb98(void *,s32,s32,s32);
extern u8 *func_020f57e8(void);
extern void func_021167f0();
extern u16 data_021626a8,data_021626a6;
extern void func_020447a4(void *);
extern void func_02046794(void);

extern u8 *gFieldMgr;
extern u32 gLcgState[3];

static inline s32 in_rect_02043de4(u8 *node, u8 *player) {
    s32 z = *(s32 *)(player + 8);
    s32 x = *(s32 *)(player + 0);
    if (x >= *(s32 *)(node + 0) && x <= *(s32 *)(node + 8) &&
        z >= *(s32 *)(node + 4) && z <= *(s32 *)(node + 0xc)) {
        return 1;
    }
    return 0;
}

static inline u16 rand_range_02043de4(u16 max) {
    u32 x = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = x;
    if (max == 0) {
        return (u16)(x >> 16);
    }
    return (u16)(((x >> 16) * max) >> 16);
}
extern u8 *data_02160204;
extern u8 data_021600a8[8];
extern void func_0210f978(void);
extern void func_020eff5c(u32);
extern void func_020f40a4(void);
extern void func_0203d7c0(void);
extern void func_020eb180(u32, u32);
extern void func_020ec12c(void);
extern void func_0203e61c(void);
extern void func_0203ee20(u32);
extern void func_020f5760(void);
extern void func_020469f4(void);
extern void func_02046594(void);
extern void func_020e9eb0(void);
extern void func_020a31c8(u32);
extern void func_020f0090(u32);
extern void func_020f4144(void);
extern void func_0203d800(void);
extern void func_020eb344(u32, u32);
extern void func_020ec218(void);
extern void func_0203e6bc(void);
extern void func_0203ef0c(u32);
extern void func_020f5798(void);
extern void func_0210c5dc(void *);
extern void func_02046600(void);
extern void func_020e9f44(void);
extern void func_020a3b84(void);
extern void func_0210f138(void);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_020423f8(void);
extern void func_020415d0(void);
extern void func_02042634(void);
/* Initialize field graphics, camera, dialogue, sprites, and conditional field tasks. */
void func_020437f0(void) {
    u32 zero = 0;
    func_0210f978();
    func_020eff5c(zero);
    func_020f40a4();
    func_0203d7c0();
    func_020eb180(1, zero);
    func_020ec12c();
    func_0203e61c();
    func_0203ee20(zero);
    func_020f5760();
    if (data_02160204[FIELD_STATE_KEEP_TASKS] == 0) {
        func_020469f4();
        func_02046594();
    }
    func_020e9eb0();
    if (data_02160204[FIELD_RUNTIME_CURRENT_MODE] != 3) {
        func_020a31c8(0);
    }
}

/* Tear down field graphics, actors, dialogue and sprites, then run scene exit callbacks. */
void func_02043870(void) {
    u32 zero = 0;
    func_020f0090(zero);
    func_020f4144();
    func_0203d800();
    func_020eb344(1, zero);
    func_020ec218();
    func_0203e6bc();
    func_0203ef0c(zero);
    func_020f5798();
    {
        u8 **fieldManagerSlot = &gFieldMgr;
        if (*fieldManagerSlot != NULL) {
            func_0210c5dc(*fieldManagerSlot);
            *fieldManagerSlot = NULL;
        }
    }
    func_02046600();
    func_020e9f44();
    func_020a3b84();
    func_0210f138();
}

/* Register the field controller, player interaction, and HUD frame tasks. */
void func_020438d8(void) {
    register u32 interactionPriority = FIELD_INTERACTION_PRIORITY;
    *(void **)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_UPDATE_TASK) = (void *)func_020423f8;
    *(u32 *)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_UPDATE_TASK_PRIORITY) = FIELD_UPDATE_PRIORITY;
    func_0210d9e4(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_UPDATE_TASK);
    *(void **)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_INTERACTION_TASK) = (void *)func_020415d0;
    *(u32 *)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_INTERACTION_TASK_PRIORITY) = interactionPriority;
    func_0210d9e4(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_INTERACTION_TASK);
    *(void **)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_HUD_TASK) = (void *)func_02042634;
    *(u32 *)(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_HUD_TASK_PRIORITY) = interactionPriority - FIELD_HUD_PRIORITY_DELTA;
    func_0210db70(*(u8 **)(data_021600a8 + FIELD_CONTROLLER_SLOT) + FIELD_HUD_TASK);
}

extern s32 func_0210c2f4(void *, s32 *);
extern void func_02047820(u16);
extern void func_020522d4(void *, s32, s32);
extern void func_020468b0(s32);
extern void func_02052904(s32);
extern void func_0205443c(s32);
extern u8 *func_020f0aa4(void);
extern void func_02047490(void);
extern void func_0210d568(s32);
/* Find a field action actor by instance ID and return its hit-info halfword at offset 8. */
u16 func_02043964(u16 instanceId) {
    u8 *actor = *(u8 **)(gFieldMgr + FIELD_MANAGER_ACTION_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + ACTOR_INSTANCE_ID) == instanceId) {
            break;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_ACTION_NEXT);
    }
    if (actor != NULL) {
        return *(u16 *)(*(u8 **)(actor + ACTOR_HIT_INFO) + 8);
    }
    return 0;
}

extern u32 data_02146324[4];
extern u16 data_02160098;
extern void func_0207af60(void);
extern void func_0207c2dc(void);
#pragma push
#pragma optimization_level 3
#pragma opt_scheduling off
u32 func_020439a8(void) {
    u8 *node, *pos;
    u32 ret = 0;
    s32 one = 1;
    s32 zero = 0;

    pos = *(u8 **)(*(u8 **)(data_021600a8 + 4) + 0x68);
    node = *(u8 **)(gFieldMgr + 0x88);
    if (node == NULL) {
        goto end;
    }
    do {
        s32 z = *(s32 *)(pos + 8);
        s32 x = *(s32 *)(pos + 0);
        s32 hit;
        if (x >= *(s32 *)(node + 0) && x <= *(s32 *)(node + 8) &&
            z >= *(s32 *)(node + 4) && z <= *(s32 *)(node + 0xc)) {
            hit = 1;
        } else {
            hit = 0;
        }
        if (hit != 0) {
            u16 val = *(u16 *)(node + 0x14);
            if (val != 0 && val != *(u16 *)(data_02160204 + 0x72)) {
                *(u16 *)(data_02160204 + 0x72) = val;
                data_02146324[3] = 2;
                ret = one;
                *(u32 *)(*(u8 **)(data_021600a8 + 4) + 0xc) = one;
                *(u32 *)(*(u8 **)(data_021600a8 + 4) + 0x10) = zero;
                *(u16 *)(data_02160204 + 0x74) = zero;
                *(u16 *)(data_02160204 + 0x76) = zero;
                *(u8 *)(data_02160204 + 0x7a) = zero;
                *(u8 *)(data_02160204 + 0x85) = one;
                goto call;
            } else {
                if (*(u16 *)(data_02160204 + 0x72) == 500 || val != 0) {
                    goto stores;
                }
                {
                    u32 mode = 4;
                    ret = 1;
                    data_02146324[3] = mode;
                    *(u32 *)(*(u8 *volatile *)((u8 *)data_021600a8 + 4) + 0xc) = ret;
                }
call:
                func_0207af60();
stores:
                *(u16 *)(data_02160204 + 0x74) = *(u32 *)(node + 0x18);
                *(u16 *)(data_02160204 + 0x76) = *(u32 *)(node + 0x1c);
                data_02160098 = *(u16 *)(node + 0x12);
                *(u8 *)(data_02160204 + 0x7a) = zero;
                func_0207c2dc();
            }
        }
        node = *(u8 **)(node + 0x28);
    } while (node != NULL);
end:
    if (ret != 0) {
        *(u16 *)(data_02160204 + 0x78) = *(u16 *)(pos + 0x92);
    }
    return ret;
}
#pragma pop
extern u8 *data_0216009c;
/* Select the camera mode from the last field rectangle containing the player. */
void func_02043b28(void) {
    u32 regionType = 9;
    u8 *playerPosition = *(u8 **)(*(u8 **)(data_021600a8 + 4) + 0x68);
    u8 *region = *(u8 **)(gFieldMgr + 0x94);
    if (region != NULL) {
        s32 playerX, playerZ;
        playerZ = *(s32 *)(playerPosition + 8);
        playerX = *(s32 *)(playerPosition + 0);
        while (region != NULL) {
            s32 containsPlayer;
            if (playerX >= *(s32 *)(region + 0) && playerX <= *(s32 *)(region + 8) &&
                playerZ >= *(s32 *)(region + 4) && playerZ <= *(s32 *)(region + 0xc)) {
                containsPlayer = 1;
            } else {
                containsPlayer = 0;
            }
            if (containsPlayer != 0) {
                regionType = *(u8 *)(region + 0x10);
            }
            region = *(u8 **)(region + 0x18);
        }
    }
    if (regionType == 9) {
        *(u16 *)(data_0216009c + 0x60) = 0;
        return;
    }
    if (regionType == 1 || regionType == 3) {
        *(u16 *)(data_0216009c + 0x60) = 5;
        return;
    }
    if (regionType == 2 || regionType == 4) {
        *(u16 *)(data_0216009c + 0x60) = 6;
    }
}

s32 func_02043c10(void) {
    /* Start event or entry scripts when the player enters an enabled field rectangle. */
    s32 triggered = 0;
    u8 *trigger;
    u8 *player = *(u8 **)(*(u8 **)(data_021600a8 + 4) + 0x68);
    s32 one = 1, three = 3, two = 2;
    if (*(u32 *)(player + FIELD_ENTRY_PLAYER_FLAGS) & FIELD_ENTRY_DISABLED) return triggered;
    trigger = *(u8 **)(gFieldMgr + FIELD_ENTRY_LIST);
    while (trigger) {
        s32 z = *(s32 *)(player + 8), x = *(s32 *)player, inside;
        if (x >= *(s32 *)trigger && x <= *(s32 *)(trigger + FIELD_ENTRY_MAX_X) &&
            z >= *(s32 *)(trigger + FIELD_ENTRY_MIN_Z) && z <= *(s32 *)(trigger + FIELD_ENTRY_MAX_Z))
            inside = 1;
        else inside = 0;
        if (inside) {
            triggered = one;
            if (trigger[FIELD_ENTRY_EVENT_GROUP]) {
                u8 *script;
                *(u16 *)(data_02160204 + 0xd4) = trigger[FIELD_ENTRY_EVENT_GROUP];
                script = func_0204680c(data_02146408, *(u16 *)(trigger + FIELD_ENTRY_SCRIPT_ID));
                if (script) script[FIELD_ENTRY_SCRIPT_STATE] = 7;
                data_02160204[0x7e] = 1;
                func_020522d4(player, 0, 0);
                func_02052904(2);
                func_0205443c(1);
                func_0207c2dc();
                func_0207af60();
                break;
            }
            *(u32 *)(*(u8 **)(data_021600a8 + 4) + 0x10) = three;
            func_020522d4(player, 0, 0);
            func_020468b0(one);
            func_02052904(two);
            func_0205443c(one);
            func_0210eb98(data_02146410, ((s32)*(u16 *)(data_02160204 + 0x72) - 1) / 20 + 1,
                         *(u16 *)(data_02160204 + 0x72), *(u16 *)(trigger + FIELD_ENTRY_SCRIPT_ID));
            {
                u8 *script = func_020f57e8();
                script[FIELD_ENTRY_SCRIPT_STATE] = two;
                func_021167f0(data_021600b8, script);
            }
            if (*(u8 **)(data_021600a8 + 4)) {
                u8 *playerActor = *(u8 **)(*(u8 **)(data_021600a8 + 4) + 0x68);
                if (playerActor) {
                    func_0207af60();
                    *(u32 *)(playerActor + FIELD_ENTRY_PLAYER_FLAGS) &= ~0x44a;
                }
            }
            func_0207c2dc();
        }
        trigger = *(u8 **)(trigger + FIELD_ENTRY_NEXT);
    }
    return triggered;
}

extern u32 data_02155c3c;
extern void func_0207ae48(s32, u8);
extern s32 func_0207a6b8(void *);
extern u8 *func_02046f90(s32, u16);
extern void func_02052240();
extern u8 *func_0210c594(s32, u32);
extern void func_020477dc(void *, s32, s32);
/* Update hazards whose rectangular regions contain the player, applying damage or spawning actors. */
void func_02043de4(void)
{
    u8 *trigger;
    u8 *player;

    player = *(u8 **)(*(u8 **)(data_021600a8 + 4) + 0x68);
    trigger = *(u8 **)(gFieldMgr + 0xb8);

    while (trigger != NULL) {
        switch (*(u8 *)(trigger + FIELD_TRIGGER_TYPE)) {
        case FIELD_TRIGGER_PARTY_DAMAGE:
            if (in_rect_02043de4(trigger, player) != 0) {
                if (*(u16 *)(trigger + FIELD_TRIGGER_TIMER) > *(u16 *)(trigger + FIELD_TRIGGER_INTERVAL) + *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY)) {
                    func_0207ae48(1, *(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER));
                    *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY);
                }
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) += 1;
            } else {
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = 0;
            }
            break;

        case FIELD_TRIGGER_SPAWN_HAZARD:
            if (in_rect_02043de4(trigger, player) != 0) {
                if (*(u16 *)(trigger + FIELD_TRIGGER_TIMER) >= *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY)) {
                    if (func_0207a6b8(trigger) != 0) {
                        *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY);
                        *(s8 *)(trigger + FIELD_TRIGGER_RANDOM_DELAY) = (*(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER) != 0) ? ((s32)rand_range_02043de4((u16)(*(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER) * 2)) - *(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER)) : 0;
                    }
                }
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) += 1;
            } else {
                *(u8 *)(trigger + FIELD_TRIGGER_ACTIVE) = 0;
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = 0;
            }
            break;

        case FIELD_TRIGGER_SPAWN_HAZARD_3:
        case FIELD_TRIGGER_SPAWN_HAZARD_4:
            if (in_rect_02043de4(trigger, player) != 0) {
                if (*(u16 *)(trigger + FIELD_TRIGGER_TIMER) >= *(s8 *)(trigger + FIELD_TRIGGER_RANDOM_DELAY) + (*(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY) + *(u16 *)(trigger + FIELD_TRIGGER_INTERVAL))) {
                    if (func_0207a6b8(trigger) != 0) {
                        *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY);
                        *(s8 *)(trigger + FIELD_TRIGGER_RANDOM_DELAY) = (*(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER) != 0) ? ((s32)rand_range_02043de4((u16)(*(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER) * 2)) - *(u8 *)(trigger + FIELD_TRIGGER_AMOUNT_OR_JITTER)) : 0;
                    }
                }
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) += 1;
            } else {
                *(u8 *)(trigger + FIELD_TRIGGER_ACTIVE) = 0;
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = 0;
            }
            break;

        case FIELD_TRIGGER_SPAWN_ONCE:
            if (in_rect_02043de4(trigger, player) != 0 && *(u16 *)(trigger + FIELD_TRIGGER_TIMER) == 0) {
                u8 *spawnedActor = func_02046f90(0x141, (u16)(*(u16 *)(trigger + FIELD_TRIGGER_ID) + 0x1770));
                *(u32 *)(spawnedActor + 0x18) = *(u32 *)(spawnedActor + 0) = *(u32 *)(trigger + FIELD_TRIGGER_SPAWN_X);
                *(u32 *)(spawnedActor + 0x20) = *(u32 *)(spawnedActor + 8) = *(u32 *)(trigger + FIELD_TRIGGER_SPAWN_Z);
                func_02052240(spawnedActor);
                *(u8 **)(spawnedActor + 0xd0) = func_0210c594(0x3c, data_02155c3c);
                *(*(u8 **)(spawnedActor + 0xd0) + 0x19) = 3;
                *(*(u8 **)(spawnedActor + 0xd0) + 0x1b) = 0x1e;
                *(u16 *)(*(u8 **)(spawnedActor + 0xd0) + 0x1c) = *(u16 *)(trigger + FIELD_TRIGGER_INITIAL_DELAY);
                *(*(u8 **)(spawnedActor + 0xd0) + 0x25) = 2;
                *(*(u8 **)(spawnedActor + 0xd0) + 1) = 1;
                *(u32 *)(spawnedActor + 0xac) |= 0x200;
                func_020477dc(spawnedActor, 2, 0);
                *(u16 *)(trigger + FIELD_TRIGGER_TIMER) = 1;
            }
            break;
        }
        trigger = *(u8 **)(trigger + FIELD_TRIGGER_NEXT);
    }
}

/* Find a rectangular field hazard trigger by its identifier. */
void *func_02044180(u16 triggerId) {
    u8 *trigger = *(u8 **)(gFieldMgr + FIELD_MANAGER_TRIGGERS);
    while (trigger != NULL) {
        if (*(u16 *)(trigger + FIELD_TRIGGER_ID) == triggerId) {
            return trigger;
        }
        trigger = *(u8 **)(trigger + FIELD_TRIGGER_NEXT);
    }
    return NULL;
}

/* Run enter and leave scripts when an actor crosses a circular switch boundary. */
void func_020441bc(void) {
 u8 *actorSwitch=*(u8 **)(gFieldMgr+0xc4);
 u8 *actor;
 if(!actorSwitch)return;
 do {
 actor=*(u8 **)(data_02160204+0xe8);
 while(actor){
 if(*(u16 *)(actor+0x8e)==*(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_FILTER) || *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_FILTER)==0){
 if(*(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_KIND)==0 && *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_ID)==0){
 if(func_0210c2f4(actorSwitch,actor)<(actorSwitch[FIELD_ACTOR_SWITCH_RADIUS]<<12)){
 u8 *scriptTask;
 func_0210eb98(data_02146438,((s32)*(u16 *)(data_02160204+0x72)-1)/20+1,*(u16 *)(data_02160204+0x72),*(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_ENTER_SCRIPT));
 scriptTask=func_020f57e8();
 if(scriptTask){
 scriptTask[0x1c1]=4;
 *(u32 *)(*(u8 **)(data_021600a8+4)+16)=3;
 func_020522d4(actor,0,0);func_020468b0(1);func_02052904(2);func_0205443c(1);
 }
 *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_KIND)=*(u16 *)(actor+0x8e);
 *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_ID)=*(u16 *)(actor+0x90);
 break;
 }
 }else if(*(u16 *)(actor+0x90)==*(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_ID)){
 if(func_0210c2f4(actorSwitch,actor)>(actorSwitch[FIELD_ACTOR_SWITCH_RADIUS]<<12)){
 u8 *scriptTask;
 func_0210eb98(data_02146460,((s32)*(u16 *)(data_02160204+0x72)-1)/20+1,*(u16 *)(data_02160204+0x72),*(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_LEAVE_SCRIPT));
 scriptTask=func_020f57e8();
 if(scriptTask){
 scriptTask[0x1c1]=4;
 *(u32 *)(*(u8 **)(data_021600a8+4)+16)=3;
 func_020522d4(actor,0,0);func_020468b0(1);func_02052904(2);func_0205443c(1);
 }
 *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_KIND)=0;
 *(u16 *)(actorSwitch+FIELD_ACTOR_SWITCH_OCCUPANT_ID)=0;
 break;
 }
 }
 }
 actor=*(u8 **)(actor+0x134);
 }
 actorSwitch=*(u8 **)(actorSwitch+FIELD_ACTOR_SWITCH_NEXT);
 }while(actorSwitch);
}

/* Test whether a position lies strictly inside any circular field region (XZ distance). */
BOOL func_020443a8(void *position) {
    u8 *region = *(u8 **)(gFieldMgr + FIELD_RADIUS_REGION_LIST);
    if (position == NULL) {
        return FALSE;
    }
    while (region != NULL) {
        s32 centerX = *(s32 *)(region + FIELD_RADIUS_REGION_X);
        s32 centerZ = *(s32 *)(region + FIELD_RADIUS_REGION_Z);
        s32 center[3];
        center[0] = centerX;
        center[1] = 0;
        center[2] = centerZ;
        if (func_0210c2f4(position, center) < (*(u8 *)(region + FIELD_RADIUS_REGION_RADIUS) << FIELD_RADIUS_REGION_FX_SHIFT)) {
            return TRUE;
        }
        region = *(u8 **)(region + FIELD_RADIUS_REGION_NEXT);
    }
    return FALSE;
}

void func_02044428(u16 actorId) {
    /* Stop field movement and suspend actor AI before entering a script. */
    u8 *player = *(u8 **)(*(u8 **)(data_021600a8 + FIELD_SCRIPT_PLAYER_CONTEXT) + FIELD_ACTION_PLAYER_CONTROL);
    func_02047820(actorId);
    *(u32 *)(*(u8 **)(data_021600a8 + FIELD_SCRIPT_PLAYER_CONTEXT) + FIELD_ACTION_PLAYER_STATE) = FIELD_SCRIPT_PLAYER_STATE;
    func_020522d4(player, 0, 0);
    func_020468b0(1);
    func_02052904(2);
    func_0205443c(1);
    if (*(u8 **)(data_021600a8 + FIELD_SCRIPT_PLAYER_CONTEXT) != NULL && *(u8 **)(*(u8 **)(data_021600a8 + FIELD_SCRIPT_PLAYER_CONTEXT) + FIELD_ACTION_PLAYER_CONTROL) != NULL) {
        u8 *controlledActor = *(u8 **)(*(u8 **)(data_021600a8 + FIELD_SCRIPT_PLAYER_CONTEXT) + FIELD_ACTION_PLAYER_CONTROL);
        *(u32 *)(controlledActor + FIELD_ACTION_CONTROL_FLAGS) &= ~FIELD_SCRIPT_PLAYER_CLEAR_FLAGS;
    }
}

extern void func_020a8810(void *, s32);
extern void func_020a994c(void *);
extern void func_020a9610(void *, void *, u32, void *, s32, s32);
extern u32 func_020a96f0(void *);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
/* Render a field message immediately and return its total glyph width. */
u32 func_020444a0(u32 messageId) {
    u32 textWidth;

    func_020a8810(*(void **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT), FIELD_MESSAGE_STYLE);
    *(s32 *)(*(u8 **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT) + FIELD_MESSAGE_DRAW_MODE) = 1;
    func_020a994c(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_PRINTER);
    func_020a9610(
        *(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_READER,
        *(void **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_RESOURCE),
        messageId,
        *(void **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT),
        0,
        0
    );
    textWidth = func_020a96f0(*(void **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_TEXT));
    func_020a98ac(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_PRINTER);
    func_020a98f4(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_PRINTER);
    *(s32 *)(*(u8 **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT) + FIELD_MESSAGE_DRAW_DEPTH) = 0x2bc000;
    *(s32 *)(*(u8 **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT) + FIELD_MESSAGE_DRAW_X) = 0x18000;
    *(s32 *)(*(u8 **)(*(u8 **)(data_021600a8 + FIELD_MESSAGE_STATE) + FIELD_MESSAGE_DRAW_CONTEXT) + FIELD_MESSAGE_DRAW_Y) = 0x2000;
    return textWidth;
}

void func_02044568(void) {
    /* Lower the model each frame, then remove its actor and finish the object action at the limit. */
    u8 *motion = func_020f0aa4();
    u8 *model = *(u8 **)motion;
    *(s32 *)(motion + 0x24) -= 0x6000;
    if (*(s32 *)(motion + 0x24) < -0x76000) {
        *(s32 *)(motion + 0x24) = -0x76000;
        *(u8 *)(*(u8 **)(data_021600a8 + 4) + FIELD_CONTROLLER_OBJECT_ACTION) = 0;
        func_02047820((u16)*(s32 *)(motion + 0x2c));
        func_02047490();
        *(u32 *)(*(u8 **)(*(u8 **)(data_021600a8 + 4) + FIELD_CONTROLLER_PLAYER) + 0xac) &= ~0x800;
        *(u16 *)(*(u8 **)(*(u8 **)(*(u8 **)(data_021600a8 + 4) + FIELD_CONTROLLER_PLAYER) + 0xb0) + 4) = 0;
        func_0210d568(0x33);
        *(u8 *)(*(u8 **)(data_021600a8 + 4) + 0x8de) = 0;
    }
    *(s32 *)(model + 0x6c) = *(s32 *)(motion + 0x20);
    *(s32 *)(model + 0x70) = *(s32 *)(motion + 0x24);
    *(s32 *)(model + 0x74) = *(s32 *)(motion + 0x28);
    *(u32 *)(model + 0xf4) = 1;
}

/* Update a field choice window, wrapping left/right and committing confirm or cancel. */
void func_02044618(void) {
 u8 *fieldState=*(u8 **)(data_021600a8+4);
 u8 *choiceWindow=*(u8 **)(fieldState+0x80);
 u8 *previousWindow=*(u8 **)(fieldState+0x7c);
 u16 pressedKeys,heldKeys;
 if(!choiceWindow)return;
 if(previousWindow && *(u32 *)(*(u8 **)(previousWindow+0x14)+8)){
 func_020447a4(previousWindow);
 *(u32 *)(*(u8 **)(data_021600a8+4)+0x10)=4;
 func_020468b0(0);
 }
 if(*(u32 *)(*(u8 **)(choiceWindow+0x14)+8)){
 func_02046794();
 *(u32 *)(*(u8 **)(data_021600a8+4)+0x80)=0;
 if(*(s8 *)(data_02160204+0x86)==data_02160204[0x87]-1){
 *(u32 *)(*(u8 **)(data_021600a8+4)+0x10)=4;func_020468b0(0);
 }
 *(s8 *)(data_02160204+0x86)=-1;
 *(s8 *)(*(u8 **)(data_021600a8+4)+0x36c)=0;
 return;
 }
 pressedKeys=data_021626a8;
 if(pressedKeys & FIELD_INPUT_A){*(s8 *)(data_02160204+0x86)=*(s8 *)(*(u8 **)(data_021600a8+4)+0x36c);return;}
 heldKeys=data_021626a6;
 if(heldKeys & FIELD_KEY_LEFT){
 --*(s8 *)(*(u8 **)(data_021600a8+4)+0x36c);
 if(*(s8 *)(*(u8 **)(data_021600a8+4)+0x36c)<0)
 *(s8 *)(*(u8 **)(data_021600a8+4)+0x36c)=data_02160204[0x87]-1;
 return;
 }
 if(heldKeys & FIELD_KEY_RIGHT){
 ++*(s8 *)(*(u8 **)(data_021600a8+4)+0x36c);
 if(*(s8 *)(*(u8 **)(data_021600a8+4)+0x36c)>data_02160204[0x87]-1)
 *(s8 *)(*(u8 **)(data_021600a8+4)+0x36c)=0;
 return;
 }
 if(pressedKeys & FIELD_KEY_B)data_02160204[0x86]=data_02160204[0x87]-1;
}

