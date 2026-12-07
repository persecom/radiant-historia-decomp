/* 15 functions from 0x020C0284 to 0x020C11F4 (main), found by ds-decomp. */
#include "common.h"
#include "battle_hit_effect.h"
#include "actor_motion.h"
#include "vblank_dispatch.h"

typedef struct {
    s16 unk[10];
} Unk20;

static inline void SetRect_020c0660(Unk20 *p, s16 x, s16 y, s16 w, s16 h, s16 dw, s16 dh) {
p->unk[1]=x;p->unk[2]=y;p->unk[3]=w;p->unk[4]=h;p->unk[8]=dw;p->unk[9]=dh;
}
extern const Unk20 data_02143dcc;
extern const Unk20 data_02143e30;
extern const Unk20 data_02143df4;
extern const Unk20 data_02143e1c;
typedef ActorPreloadRuleTable Unk64;
extern const Unk64 data_02143e4c;
extern const ActorPreloadIdTable data_02143e8c;
s32 _s32_div_f(s32,s32);
extern u8 *data_02160a6c;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *data_02160218;
extern void *func_0210c594(u32, u32);
extern s32 func_020dd9b4(void *, u32 *);
extern s32 func_02117d80();
extern s32 func_020dddfc(void *, void *, s32);
extern void func_020020f8(void *, void *, void *);
extern void update_field_objects(void);
extern void func_0210d9e4(void *);
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);

#pragma push
#pragma opt_propagation off

void func_020c0660(s16 kind, s16 x, s16 y, s16 depth, u32 value, s16 sizeStep) {
    /* Draw the selected battle result graphic, choosing its texture by value. */
    Unk20 quad = data_02143e30;
    s16 graphicWidth;
    register s16 zero=0;
    u32 polygonAttributes = 0x1f00c0;
    volatile u32 *polygonAttributeRegister = (volatile u32 *)0x40004a4;
    *polygonAttributeRegister = polygonAttributes;
    switch(kind) {
    case 0: case 1: case 2:
    if(value<=6)func_020a3bbc(0x70);
    else if(value<=12)func_020a3bbc(0x71);
    else if(value<=18)func_020a3bbc(0x72);
    else if(value<=24)func_020a3bbc(0x73);
    else func_020a3bbc(0x74);
    quad.unk[UI_QUAD_SOURCE_X]=0x97;quad.unk[UI_QUAD_SOURCE_Y]=3;quad.unk[UI_QUAD_WIDTH]=21;quad.unk[UI_QUAD_HEIGHT]=13;quad.unk[UI_QUAD_TEXTURE_WIDTH]=21;quad.unk[UI_QUAD_TEXTURE_HEIGHT]=13;
    quad.unk[UI_QUAD_X]=x;quad.unk[UI_QUAD_Y]=y;quad.unk[UI_QUAD_Z]=depth+BATTLE_NUMBER_DEPTH_BASE;
    func_021098ac(&quad);break;
    case 3: case 4: case 5:
    func_020c0284(x,y,depth,value,sizeStep);break;
    case 6: case 7:
    if(value<=6){func_020a3bbc(0x6b);graphicWidth=0x35;goto height16;}
    else if(value<=12){func_020a3bbc(0x6c);graphicWidth=0x37;height16: kind=0x10;}
    else if(value<=18){func_020a3bbc(0x6d);graphicWidth=0x67;goto height19;}
    else if(value<=24){func_020a3bbc(0x6e);graphicWidth=0x7a;height19: kind=0x13;}
    else {func_020a3bbc(0x6f);graphicWidth=0x79;kind=0x17;}
    ((volatile Unk20 *)&quad)->unk[UI_QUAD_SOURCE_X]=zero;((volatile Unk20 *)&quad)->unk[UI_QUAD_SOURCE_Y]=zero;
    ((volatile Unk20 *)&quad)->unk[UI_QUAD_WIDTH]=graphicWidth;((volatile Unk20 *)&quad)->unk[UI_QUAD_HEIGHT]=kind;((volatile Unk20 *)&quad)->unk[UI_QUAD_TEXTURE_WIDTH]=graphicWidth;((volatile Unk20 *)&quad)->unk[UI_QUAD_TEXTURE_HEIGHT]=kind;
    {
    Unk20 *quadCommand=&quad;
    quad.unk[UI_QUAD_X]=x;quad.unk[UI_QUAD_Y]=y;quad.unk[UI_QUAD_Z]=depth+BATTLE_NUMBER_DEPTH_BASE;
    func_021098ac(quadCommand);
}
    break;
    case 8:
    *polygonAttributeRegister = polygonAttributes - 0x120000;func_020a3bbc(0x75);
    quad.unk[UI_QUAD_SOURCE_X]=zero;quad.unk[UI_QUAD_SOURCE_Y]=1;quad.unk[UI_QUAD_WIDTH]=-64;quad.unk[UI_QUAD_HEIGHT]=25;quad.unk[UI_QUAD_TEXTURE_WIDTH]=64;quad.unk[UI_QUAD_TEXTURE_HEIGHT]=25;
    quad.unk[UI_QUAD_X]=x;quad.unk[UI_QUAD_Y]=y;quad.unk[UI_QUAD_Z]=BATTLE_NUMBER_DEPTH_BASE;
    func_021098ac(&quad);
    quad.unk[UI_QUAD_SOURCE_X]=zero;quad.unk[UI_QUAD_SOURCE_Y]=1;quad.unk[UI_QUAD_WIDTH]=28;quad.unk[UI_QUAD_HEIGHT]=25;quad.unk[UI_QUAD_TEXTURE_WIDTH]=196;quad.unk[UI_QUAD_TEXTURE_HEIGHT]=25;
    quad.unk[UI_QUAD_X]=x+64;quad.unk[UI_QUAD_Y]=y;quad.unk[UI_QUAD_Z]=depth+BATTLE_NUMBER_DEPTH_BASE;
    func_021098ac(&quad);
    quad.unk[UI_QUAD_SOURCE_X]=28;quad.unk[UI_QUAD_SOURCE_Y]=1;quad.unk[UI_QUAD_WIDTH]=36;quad.unk[UI_QUAD_HEIGHT]=-25;quad.unk[UI_QUAD_TEXTURE_WIDTH]=36;quad.unk[UI_QUAD_TEXTURE_HEIGHT]=25;
    quad.unk[UI_QUAD_X]=x+260;quad.unk[UI_QUAD_Y]=y;quad.unk[UI_QUAD_Z]=depth+BATTLE_NUMBER_DEPTH_BASE;
    func_021098ac(&quad);break;
}
}
#pragma pop
void *func_020c0924(void) {
    return func_0210c594(0x10, data_02155c3c);
}

void func_020c0940(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Return the actor animation frame, or mark its pending-resource transition and return -1. */
s16 func_020c0954(u8 *actor) {
    u32 pendingAnimation;
    s32 animation = func_020dd9b4(actor, &pendingAnimation);
    if (*(s32 *)(*(u8 **)(actor + ACTOR_RENDER_RESOURCE) + ACTOR_RENDER_PENDING_ANIMATION) != 0) {
        *(u32 *)(actor + ACTOR_FLAGS_OFFSET) &= ~2;
        *(s32 *)(actor + 0xf8) = 1;
        actor[0xa5] = 1;
        return -1;
    }
    return func_02117d80(animation);
}

s32 func_020c09b0(u8 *actor, s32 horizontalTolerance, s32 heightTolerance) {
    /* Stop motion axes near the destination and otherwise advance by the current velocity. */
    u16 stoppedAxes = 0;
    s32 heightDistance;
    if (func_020dddfc(actor, actor + ACTOR_DESTINATION, horizontalTolerance << 12) != 0) {
        *(s32 *)(actor + ACTOR_VELOCITY_X) = 0;
        *(s32 *)(actor + ACTOR_VELOCITY_Z) = 0;
        stoppedAxes++;
        if (*(s32 *)(actor + ACTOR_VELOCITY_Y) == 0) {
            stoppedAxes++;
        }
    }
    heightDistance = (*(s32 *)(actor + ACTOR_DESTINATION_Y) - *(s32 *)(actor + ACTOR_POSITION_Y)) >> 12;
    if (heightDistance < 0) {
        heightDistance = -heightDistance;
    }
    if (heightDistance < heightTolerance) {
        *(s32 *)(actor + ACTOR_POSITION_Y) = *(s32 *)(actor + ACTOR_DESTINATION_Y);
        *(s32 *)(actor + ACTOR_VELOCITY_Y) = 0;
        stoppedAxes++;
    }
    if (stoppedAxes >= 2) {
        return 1;
    }
    func_020020f8(actor, actor + ACTOR_VELOCITY_X, actor);
    return 0;
}

extern void *func_0202f484(s32, void *);
extern void func_020daefc(void *, void *, u32, s32, void *, s32, s32);
extern void func_02030b7c(void *, s32, s32);
extern void func_0206e8f0(s32, void *, s32);
extern void func_0206e990(s32, u16);
extern void func_020d9da8(s32);
extern void func_020d9ea8(s32, s32);
extern void func_0206e7a0(u8, void *, void *, s32);
extern void func_0202f4d8(void *);
/* Apply a queued battle hit, trigger traps, and spawn the configured hit effects. */
void func_020c0a58(u8 *actionActor) {
    s32 zero = 0;
    u8 *hitEvent = (u8 *)func_0202f484(zero, actionActor);
    u8 *defender;
    u8 *hitDamage = *(u8 **)(hitEvent + 0x10);
    u8 *attacker;
    u8 *attackData;
    s32 effectPosition[3];
    u8 *effectConfig;

    if (hitEvent == NULL) {
        return;
    }
    attacker = *(u8 **)(hitEvent + 4);
    attackData = *(u8 **)(*(u8 **)(attacker + 0x128) + 0xc);
    defender = *(u8 **)(hitEvent + 8);
    if (*(u8 *)(hitEvent + 0x1c) == 0) {
        if (*(u8 *)(hitEvent + 0x1d) == 0) {
            *(u16 *)(hitDamage + 4) &= 0xffef;
        } else {
            *(u16 *)(hitDamage + 4) |= 0x10;
        }
        func_020daefc(*(u8 **)(hitEvent + 4), *(u8 **)(hitEvent + 8), *(u32 *)(attackData + 8), 0, *(u8 **)(hitEvent + 0x10), 0, 0);
    } else {
        func_020daefc(attacker, defender, *(u32 *)(hitEvent + 0xc), zero, hitDamage, zero, zero);
    }
    if ((*(u16 *)(hitDamage + 4) & 0x10) && *(u8 *)(*(u8 **)(defender + 0x128) + 0x7c) == 0) {
        func_02030b7c(defender, 1, 0x1ff);
        *(u8 *)(*(u8 **)(defender + 0x128) + 0x7c) = 1;
    }
    if (*(u16 *)(defender + 0x8e) == BATTLE_HIT_RAISED_EFFECT_ACTOR) {
        effectPosition[0] = *(s32 *)(defender + 0);
        effectPosition[1] = *(s32 *)(defender + 4) + BATTLE_HIT_EFFECT_HEIGHT;
        effectPosition[2] = *(s32 *)(defender + 8);
        func_0206e8f0(1, effectPosition, 2);
    } else {
        func_0206e990(1, *(u16 *)(defender + 0x90));
    }
    func_020d9da8(0x20);
    func_020d9ea8(8, zero);
    effectConfig = *(u8 **)(actionActor + 0x19c);
    if (effectConfig != NULL && (*(u16 *)(effectConfig + 2) & 2)) {
        BattleHitEffectParams effectParams;
        effectParams.attachmentMode = zero;
        effectParams.unk0e = zero;
        effectParams.flags = zero;
        effectParams.unk14 = zero;
        effectParams.offsetX = zero;
        effectParams.offsetY = zero;
        effectParams.offsetZ = zero;
        effectParams.unk12 = 0x100;
        if (*(s16 *)(effectConfig + 6) == 0) {
            effectParams.flags = zero;
            func_0206e7a0((u8)*(s16 *)(effectConfig + 4), actionActor, &effectParams, zero);
        } else if (*(s16 *)(effectConfig + 6) == 1 && defender != NULL) {
            effectParams.flags = 2;
            if (*(u16 *)(defender + 0x8e) == BATTLE_HIT_RAISED_EFFECT_ACTOR) {
                effectParams.attachmentMode = BATTLE_EFFECT_COPY_POSITION;
                effectPosition[0] = *(s32 *)(defender + 0);
                effectPosition[1] = *(s32 *)(defender + 4) + BATTLE_HIT_EFFECT_HEIGHT;
                effectPosition[2] = *(s32 *)(defender + 8);
                func_0206e7a0((u8)*(s16 *)(effectConfig + 4), effectPosition, &effectParams, zero);
            } else {
                func_0206e7a0((u8)*(s16 *)(effectConfig + 4), defender, &effectParams, zero);
            }
        }
        if (*(s16 *)(effectConfig + 8) > -1) {
            if (*(s16 *)(effectConfig + 0xa) == 0) {
                effectParams.flags = 0;
                func_0206e7a0((u8)*(s16 *)(effectConfig + 8), actionActor, &effectParams, 0);
            } else if (*(s16 *)(effectConfig + 0xa) == 1 && defender != NULL) {
                effectParams.flags = 2;
                if (*(u16 *)(defender + 0x8e) == BATTLE_HIT_RAISED_EFFECT_ACTOR) {
                    effectParams.attachmentMode = BATTLE_EFFECT_COPY_POSITION;
                    effectPosition[0] = *(s32 *)(defender + 0);
                    effectPosition[1] = *(s32 *)(defender + 4) + BATTLE_HIT_EFFECT_HEIGHT;
                    effectPosition[2] = *(s32 *)(defender + 8);
                    func_0206e7a0((u8)*(s16 *)(effectConfig + 8), effectPosition, &effectParams, 0);
                } else {
                    func_0206e7a0((u8)*(s16 *)(effectConfig + 8), defender, &effectParams, 0);
                }
            }
        }
    }
    func_0202f4d8(hitEvent);
}

/* Allocate and schedule the field-object update callback. */
void func_020c0d1c(void) {
    data_02160218 = func_0210c594(FRAME_TASK_BYTES, data_02155c3c);
    *(void (**)(void))data_02160218 = update_field_objects;
    *(u32 *)((u8 *)data_02160218 + FRAME_TASK_PRIORITY) = FIELD_ACTOR_UPDATE_PRIORITY;
    func_0210d9e4(data_02160218);
}

extern void func_0210da14(void *);
extern void *func_020dce1c(u16, s32, s32);
extern void func_020dde88(void *);
extern void actor_set_anim_state(void *, s32, s32);
extern void func_020ddb54(u16);
extern void func_020dd51c(void);
extern void linked_list_remove(void *, void *);
/* Unregister and free the field actor update task, then clear its pointer. */
void func_020c0d68(void) {
    func_0210da14(data_02160218);
    if (data_02160218 != NULL) {
        func_0210c5dc(data_02160218);
        data_02160218 = NULL;
    }
}

/* Instantiate the queued actors at the origin and initialize their distance factor and animation. */
void func_020c0d98(void) {
    u8 *actorQueue = *(u8 **)((u8 *)&data_02160218 + 4);
    u8 *entry = *(u8 **)(actorQueue + 4);
    while (entry != NULL) {
        u8 *actor = func_020dce1c(*(u16 *)entry, 0, 0);
        *(u16 *)(actor + 0x90) = 0x100;
        *(u16 *)(actor + 0x92) = 0;
        *(u32 *)(actor + ACTOR_POSITION_X) = 0;
        *(u32 *)(actor + ACTOR_POSITION_Z) = 0;
        *(u32 *)(actor + ACTOR_POSITION_Y) = 0;
        func_020dde88(actor);
        actor_set_anim_state(actor, 0, 0);
        entry = *(u8 **)(entry + 8);
    }
}

void func_020c0e08(void) {
    /* Destroy every actor referenced by the tracked actor list and release its tracking node. */
    u8 *manager = (u8 *)&data_02160218;
    u8 *entry = *(u8 **)(*(u8 **)(manager + 4) + 4);
    while (entry != NULL) {
        u8 *nextEntry = *(u8 **)(entry + 8);
        func_020ddb54(*(u16 *)entry);
        func_020dd51c();
        linked_list_remove(*(u8 **)(manager + 4) + 4, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
        entry = nextEntry;
    }
}

void func_020c0e64(void) {
    /* Preload each distinct mapped actor ID needed by the current source actor list. */
    ActorPreloadIdTable mapping = data_02143e8c;
    s32 mappingIndex;
    u8 *manager = (u8 *)func_0210c594(ACTOR_PRELOAD_MANAGER_BYTES, data_02155c3c);

    ((u8 **)&data_02160218)[1] = manager;
    func_021167ac(manager + ACTOR_PRELOAD_LIST, 4);
    data_02160a6c[ACTOR_PRELOAD_COUNT] = 0;
    *(u32 *)(((u8 **)&data_02160218)[1]) = 0;

    for (mappingIndex = 0; mappingIndex < ACTOR_PRELOAD_MAPPING_COUNT; mappingIndex++) {
        u8 *sourceActor = *(u8 **)(data_02160a6c + ACTOR_PRELOAD_SOURCE_LIST);
        while (sourceActor != NULL) {
            if (*(u16 *)(sourceActor + ACTOR_PRELOAD_SOURCE_ID) == mapping.data[mappingIndex * ACTOR_PRELOAD_PAIR_WORDS]) {
                u8 *idList = ((u8 **)&data_02160218)[1];
                if (*(u32 *)idList == 0) {
                    u8 *idNode = (u8 *)func_0210c594(ACTOR_PRELOAD_ITEM_BYTES, data_02155c3c);
                    *(u16 *)idNode = mapping.data[mappingIndex * ACTOR_PRELOAD_PAIR_WORDS + 1];
                    func_021167f0(((u8 **)&data_02160218)[1] + ACTOR_PRELOAD_LIST, idNode);
                    *(u32 *)(((u8 **)&data_02160218)[1]) += 1;
                } else {
                    u8 *existing = *(u8 **)(idList + ACTOR_PRELOAD_LIST);
                    s32 needsInsert = 1;
                    while (existing != NULL) {
                        if (*(u16 *)existing == mapping.data[mappingIndex * ACTOR_PRELOAD_PAIR_WORDS + 1]) {
                            needsInsert = 0;
                        }
                        existing = *(u8 **)(existing + ACTOR_PRELOAD_ITEM_NEXT);
                    }
                    if (needsInsert != 0) {
                        u8 *idNode = (u8 *)func_0210c594(ACTOR_PRELOAD_ITEM_BYTES, data_02155c3c);
                        *(u16 *)idNode = mapping.data[mappingIndex * ACTOR_PRELOAD_PAIR_WORDS + 1];
                        func_021167f0(((u8 **)&data_02160218)[1] + ACTOR_PRELOAD_LIST, idNode);
                        *(u32 *)(((u8 **)&data_02160218)[1]) += 1;
                    }
                }
                break;
            }
            sourceActor = *(u8 **)(sourceActor + ACTOR_PRELOAD_SOURCE_NEXT);
        }
    }

    data_02160a6c[ACTOR_PRELOAD_COUNT] = *(u32 *)(((u8 **)&data_02160218)[1]);
    func_020c0d98();
    func_020c0e08();
    if (((u8 **)&data_02160218)[1] != NULL) {
        func_0210c5dc(((u8 **)&data_02160218)[1]);
        ((u8 **)&data_02160218)[1] = NULL;
    }
}

extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
/* Build a deduplicated preload list from active actors, instantiate it, then release it. */
void func_020c1038(void) {
    ActorPreloadRuleTable rules = data_02143e4c;
    s32 ruleIndex;
    u8 *preloadManager = (u8 *)func_0210c594(0x10, data_02155c3c);

    ((u8 **)&data_02160218)[1] = preloadManager;
    func_021167ac(preloadManager + 4, 4);
    data_02160a6c[ACTOR_PRELOAD_RESULT_COUNT] = 0;
    *(u32 *)(((u8 **)&data_02160218)[1]) = 0;

    for (ruleIndex = 0; ruleIndex < ACTOR_PRELOAD_RULE_COUNT; ruleIndex++) {
        u8 *sourceActor = *(u8 **)(data_02160a6c + ACTOR_PRELOAD_SOURCE_HEAD);
        while (sourceActor != NULL) {
            if (*(u16 *)(sourceActor + ACTOR_PRELOAD_SOURCE_ID) == rules.data[ruleIndex * 2] || rules.data[ruleIndex * 2] == ACTOR_PRELOAD_RULE_ANY) {
                u8 *listManager = ((u8 **)&data_02160218)[1];
                if (*(u32 *)listManager == 0) {
                    u8 *preloadItem = (u8 *)func_0210c594(0xc, data_02155c3c);
                    *(u16 *)preloadItem = rules.data[ruleIndex * 2 + 1];
                    func_021167f0(((u8 **)&data_02160218)[1] + 4, preloadItem);
                    *(u32 *)(((u8 **)&data_02160218)[1]) += 1;
                } else {
                    u8 *existingItem = *(u8 **)(listManager + 4);
                    s32 shouldAdd = 1;
                    while (existingItem != NULL) {
                        if (*(u16 *)existingItem == rules.data[ruleIndex * 2 + 1]) {
                            shouldAdd = 0;
                        }
                        existingItem = *(u8 **)(existingItem + 8);
                    }
                    if (shouldAdd != 0) {
                        u8 *preloadItem = (u8 *)func_0210c594(0xc, data_02155c3c);
                        *(u16 *)preloadItem = rules.data[ruleIndex * 2 + 1];
                        func_021167f0(((u8 **)&data_02160218)[1] + 4, preloadItem);
                        *(u32 *)(((u8 **)&data_02160218)[1]) += 1;
                    }
                }
            }
            sourceActor = *(u8 **)(sourceActor + ACTOR_PRELOAD_RULE_SOURCE_NEXT);
        }
    }

    data_02160a6c[ACTOR_PRELOAD_RESULT_COUNT] = *(u32 *)(((u8 **)&data_02160218)[1]);
    func_020c0d98();
    func_020c0e08();
    if (((u8 **)&data_02160218)[1] != NULL) {
        func_0210c5dc(((u8 **)&data_02160218)[1]);
        ((u8 **)&data_02160218)[1] = NULL;
    }
}

