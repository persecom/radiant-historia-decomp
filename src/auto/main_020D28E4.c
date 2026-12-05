/* 13 functions from 0x020D28E4 to 0x020D3160 (main), found by ds-decomp. */
#include "common.h"
#include "battle_search_ui.h"
#include "actor_motion.h"
typedef struct { u16 unk[10]; } Unk20;
extern const Unk20 data_02144920;
extern u8 *data_02160260;
extern u8 *data_02160a74;
extern u8 *data_02160204;
extern void func_020a5138(void);
extern void func_020bb508(void *);
extern void func_020bb528(void *);
extern void func_020d3160(int,int,int,int);
extern void func_020c0454(void *,int);
extern void func_020c0588(void);
extern void func_020a3bbc(int);
extern void func_021098ac(void *);

#include "textured_quad.h"
#include "field_actor_ai.h"
typedef BattleHudFadeQuad Unk14;

typedef struct {
    u8 unk0;
    s8 unk1;
    s16 unk2;
} Unk3;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0xc];
    s32 unk18;
    s32 unk1c;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2c;
    u8 pad2[0x62];
    u16 unk92;
} UnkA;

typedef struct {
    u8 pad[0x1a8];
    s32 unk1a8;
    s32 unk1ac;
    s32 unk1b0;
} UnkB;

extern const Unk14 data_02144910;
typedef struct {
    u8 pad[0xfc];
    u8 *ptrFc;
    u8 *ptr100;
} UnkC;

extern UnkC *data_02160244;

typedef struct {
    u8 pad[0x64];
    s32 unk64;
} UnkD;

typedef struct {
    u8 pad[0x68];
    s32 unk68;
    u8 pad2[4];
    u16 unk70;
} UnkE;

extern UnkD *data_02160a6c;
extern UnkE *data_02160110[3];
extern void func_020d2f44();
extern const s16 gSinCosTable[];
extern void func_021099f8(void *);
extern s16 func_020ddcb0(void *, void *);
extern void func_020ddd8c(void *);
extern void func_02026578(void *);

void func_020d2ac4(Unk3 *);
void func_020d28e4(void) {
    /* Draw battle HUD elements, actor HP, and the pending status indicator. */
    UnkC *battleUi = data_02160244;
    Unk20 statusQuad;
    func_020a5138();
    func_020bb508(*(void **)(data_02160260 + 0x4c));
    func_020bb528(*(void **)(data_02160260 + 0x4c));
    func_020d2ac4((Unk3 *)battleUi->ptrFc);
    func_020d2ac4((Unk3 *)battleUi->ptr100);
    func_020d3160(3, 0, 0, 0);
    if (battleUi && !(*(u32 *)(data_02160a74 + 0x58) & 0x4000) && !*(u16 *)(data_02160a74 + 0x1e0) && !data_02160a74[0x1e2]) {
        void *actor = *(void **)((u8 *)battleUi + 0xec);
        if (actor) func_020c0454(actor, 1);
    }
    func_020c0588();
    if (data_02160204[0x121] & 1) {
        statusQuad = data_02144920;
        if (!(data_02160204[0x121] & 2)) func_020a3bbc(0x67); else func_020a3bbc(0x68);
        statusQuad.unk[1] = 0; statusQuad.unk[2] = 0; statusQuad.unk[3] = 40; statusQuad.unk[4] = 14;
        statusQuad.unk[7] = 700; statusQuad.unk[8] = 40; statusQuad.unk[9] = 14; statusQuad.unk[5] = 216; statusQuad.unk[6] = 4;
        func_021098ac(&statusQuad);
        data_02160204[0x121] = 0;
    }
}

/* Draw a full-screen battle HUD fade with the requested alpha, color, and depth. */
void func_020d2a44(s8 alpha, u8 colorSelection, s16 depth) {
    BattleHudFadeQuad quad = data_02144910;
    if (colorSelection == 0) {
        quad.unk[HUD_FADE_QUAD_COLOR] = HUD_FADE_WHITE;
    } else if (colorSelection == 1) {
        quad.unk[HUD_FADE_QUAD_COLOR] = HUD_FADE_BLACK;
    }
    *(volatile u32 *)0x040004A4 = (alpha << 16) | 0xc0;
    quad.unk[HUD_FADE_QUAD_DEPTH] = depth;
    func_021099f8(&quad);
}

/* Draw the optional battle HUD fade only when its signed alpha is in the visible range. */
void func_020d2ac4(Unk3 *fade) {
    if (fade == NULL) return;
    if (fade->unk1 < 1 || fade->unk1 > 0x1f) return;
    func_020d2a44(fade->unk1, fade->unk0, fade->unk2);
}

/* Step a battle HUD polygon's alpha and clamp it after crossing the requested limit. */
s32 func_020d2af4(s32 fadeIndex, s32 alphaStep, s8 alphaLimit, u8 colorSelection, s16 depth) {
    u8 *fade = NULL;
    s8 alpha;
    if (fadeIndex == BATTLE_HUD_FADE_FIRST) {
        fade = data_02160244->ptrFc;
    } else if (fadeIndex == BATTLE_HUD_FADE_SECOND) {
        fade = data_02160244->ptr100;
    }
    fade[BATTLE_HUD_FADE_COLOR] = colorSelection;
    *(s16 *)(fade + BATTLE_HUD_FADE_DEPTH) = depth;
    alpha = (s8)fade[BATTLE_HUD_FADE_ALPHA];
    fade[BATTLE_HUD_FADE_ALPHA] = alpha + (s8)alphaStep;
    alpha = *(volatile s8 *)(fade + BATTLE_HUD_FADE_ALPHA);
    if (alphaStep > 0) {
        if (alpha > alphaLimit) {
            fade[BATTLE_HUD_FADE_ALPHA] = alphaLimit;
            return 1;
        }
    } else {
        if (alpha < alphaLimit) {
            fade[BATTLE_HUD_FADE_ALPHA] = alphaLimit;
            return 1;
        }
    }
    return 0;
}

void func_020d2b78(BattleActorRadialMotion *actor, BattleActorFormationAnchor *anchor, s32 angle, s32 radius) {
    /* Save the movement start and aim at a radial offset from the formation anchor. */
    s32 angleIndex = angle >> 4;
    actor->startX = actor->x;
    actor->startY = actor->y;
    actor->startZ = actor->z;
    actor->destinationX = anchor->x + radius * gSinCosTable[angleIndex * 2 + 1];
    actor->destinationY = anchor->y;
    actor->destinationZ = anchor->z + radius * gSinCosTable[angleIndex * 2];
    actor->heading = func_020ddcb0(actor, &actor->destinationX);
    func_020ddd8c(actor);
}

void func_020d2bf0(BattleActorRadialMotion *actor, ActorMotionVec3 *center, s32 angle, s32 radius) {
    /* Set a radial destination and update the actor's heading and horizontal velocity. */
    s32 angleIndex = angle >> 4;
    actor->destinationX = center->x + radius * gSinCosTable[angleIndex * 2 + 1];
    actor->destinationY = center->y;
    actor->destinationZ = center->z + radius * gSinCosTable[angleIndex * 2];
    actor->heading = func_020ddcb0(actor, &actor->destinationX);
    func_020ddd8c(actor);
}

/* Set the actor's destination, then aim and update its horizontal velocity. */
void func_020d2c54(BattleActorRadialMotion *actor, ActorMotionVec3 *destination) {
    actor->destinationX = destination->x;
    actor->destinationY = destination->y;
    actor->destinationZ = destination->z;
    actor->heading = func_020ddcb0(actor, &actor->destinationX);
    func_020ddd8c(actor);
}

s32 func_02065c44(void *);
s32 func_02065840(s32,s32);
void func_020e26f0(s32,s32,s32);
void func_020d2c8c(u8 *turn,s32 count) {
/* Collect actors affected by the pending turns and update their battle UI states. */
u8 *action; s32 turnIndex; u32 actorMask=0; turnIndex=0; s32 one=1;
for(;turnIndex<count;turnIndex++,turn=*(u8 **)(turn+BATTLE_FLOW_TURN_NODE_NEXT)) {
u8 *actor, *actorStats; action=*(u8 **)(turn+8);actor=*(u8 **)turn;
s32 actionKind=func_02065c44(action);
actorStats=*(u8 **)(actor+0x118);
if(actorStats[0]==0) {
if(actionKind==0) {
u8 *targetNode=*(u8 **)(turn+0x28);
while(targetNode) {u8 *targetActor=*(u8 **)targetNode;targetNode=*(u8 **)(targetNode+0x18);if(targetActor) actorMask|=one<<*(u16 *)(targetActor+BATTLE_ACTOR_ID_OFFSET);}
if(func_02065840(0,action[0])) {u8 *targetActor=*(u8 **)(turn+4);if(targetActor)actorMask|=one<<*(u16 *)(targetActor+BATTLE_ACTOR_ID_OFFSET);}
}
} else if(actorStats[0]==1 && actionKind==1 && !(*(u32 *)(actorStats+0x78)&0x30) && !(*(u16 *)(turn+0xe)&0x200)) {
u8 *targetNode=*(u8 **)(turn+0x28);
while(targetNode) {u8 *targetActor=*(u8 **)targetNode;targetNode=*(u8 **)(targetNode+0x18);if(targetActor)actorMask|=one<<*(u16 *)(targetActor+BATTLE_ACTOR_ID_OFFSET);}
if(func_02065840(0,action[0])) {
if(action[6]!=7) {u8 *targetActor=*(u8 **)(turn+4);if(targetActor)actorMask|=one<<*(u16 *)(targetActor+BATTLE_ACTOR_ID_OFFSET);}
else if(action[6]==7) {u8 *targetActor=*(u8 **)(turn+4);if(targetActor)actorMask|=1;if(targetActor)actorMask|=2;if(targetActor)actorMask|=4;}
}
}
}
func_020e26f0(7,1,999);
{u16 extraActorMask=*(u16 *)(data_02160a74+BATTLE_SEARCH_UI_EXTRA_ACTOR_MASK);if(extraActorMask)actorMask|=extraActorMask;}
if(actorMask)func_020e26f0(actorMask,0,999);
}

/* Test controller flags or update the secondary flag word. */
s32 func_020d2e14(s32 operation, s32 flags) {
    UnkE *controller = data_02160110[0];
    switch (operation) {
    case BATTLE_CONTROLLER_TEST_FLAGS_68:
        if (controller->unk68 & flags) return 1;
        break;
    case BATTLE_CONTROLLER_CLEAR_FLAGS_70: {
        u16 keepMask = ~flags;
        controller->unk70 &= keepMask;
        break;
    }
    case BATTLE_CONTROLLER_SET_FLAGS_70:
        controller->unk70 |= (u16)flags;
        break;
    case BATTLE_CONTROLLER_TEST_FLAGS_70:
        if (controller->unk70 & flags) return 1;
        break;
    }
    return 0;
}

/* Clear action scratch state and motion parameters for status-enabled battle actors. */
void func_020d2e98(void) {
    u8 *actor = *(u8 **)((u8 *)data_02160a6c + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        if (*(u32 *)(*(u8 **)(actor + ACTOR_RESOURCE_118) + BATTLE_UNIT_STATUS_ENABLED) != 0) {
            u8 *actionState = *(u8 **)(actor + BATTLE_IDLE_AUX_STATE);
            if (actionState != NULL) {
                *(u8 *)(actionState + 0x50) = 0;
                *(u32 *)(actionState + BATTLE_IDLE_AUX_FLAGS) &= ~1;
                *(u16 *)(actionState + 0x10) = 0;
                *(u16 *)(actionState + 0x1c) = 0;
                *(u16 *)(actionState + 0x28) = 0;
                *(u16 *)(actionState + 0x1e) = 0;
                *(u32 *)(actionState + 0x30) = 0;
                *(u32 *)(actionState + 0x34) = 0;
                *(u32 *)(actionState + 0x38) = 0;
                *(u32 *)(actionState + 0x3c) = 0;
                *(u16 *)(actionState + 0xaa) = 0;
                *(u16 *)(actionState + 0x40) = 0;
                *(u8 *)(actionState + 0x20) = 0;
                *(u32 *)(actionState + 0x44) = 0;
                *(u32 *)(actionState + 0x48) = 0;
                *(u32 *)(actionState + 0x4c) = 0;
            }
            func_02026578(*(void **)(actor + ACTOR_RESOURCE_124));
            *(u32 *)(*(u8 **)(actor + ACTOR_RESOURCE_118) + 0x8c) &= ~0x800;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

extern u8 *data_02160080;
extern void linked_list_remove(void *, void *);
extern void func_0202fad8(void *);
extern void func_020d4184(void *);
extern void func_02064c18(void *);
extern void func_02026c00(void *);
extern void func_02026564(void *);
extern void func_02026e64(void *);
extern void func_02093224(void *);
extern void func_020c0940(void *);
extern void func_020de17c(void *);
extern void func_020bffb8(void *);
extern void func_02067708(void *);
extern void func_020dd51c(void *);
/* Release owned resources, clear external actor references, and destroy the actor. */
void func_020d2f44(u8 *actor) {
    if ((*(u32 *)(actor + ACTOR_FLAGS_OFFSET) & 1) != 0) {
        if (**(u8 **)(actor + ACTOR_RESOURCE_118) == 0) {
            linked_list_remove((u8 *)data_02160a6c + 0xac, actor);
        }
        if (**(u8 **)(actor + ACTOR_RESOURCE_118) == 1) {
            linked_list_remove((u8 *)data_02160a6c + 0xb8, actor);
        }
    }
    if (*(void **)(actor + ACTOR_RESOURCE_118) != NULL) {
        func_0202fad8(*(void **)(actor + ACTOR_RESOURCE_118));
        *(void **)(actor + ACTOR_RESOURCE_118) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_128) != NULL) {
        func_020d4184(*(void **)(actor + ACTOR_RESOURCE_128));
        *(void **)(actor + ACTOR_RESOURCE_128) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_11C) != NULL) {
        func_02064c18(*(void **)(actor + ACTOR_RESOURCE_11C));
        *(void **)(actor + ACTOR_RESOURCE_11C) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_120) != NULL) {
        func_02026c00(*(void **)(actor + ACTOR_RESOURCE_120));
        *(void **)(actor + ACTOR_RESOURCE_120) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_124) != NULL) {
        func_02026564(*(void **)(actor + ACTOR_RESOURCE_124));
        *(void **)(actor + ACTOR_RESOURCE_124) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_12C) != NULL) {
        func_02026e64(*(void **)(actor + ACTOR_RESOURCE_12C));
        *(void **)(actor + ACTOR_RESOURCE_12C) = NULL;
    }
    func_02093224(actor);
    if (data_02160080 != NULL) {
        if (*(u8 **)(data_02160080 + 0x38) == actor) {
            *(void **)(data_02160080 + 0x38) = NULL;
        }
        if (*(u8 **)(data_02160080 + 0x3c) == actor) {
            *(void **)(data_02160080 + 0x3c) = NULL;
        }
    }
    if (*(void **)(actor + ACTOR_RESOURCE_19C) != NULL) {
        func_020c0940(*(void **)(actor + ACTOR_RESOURCE_19C));
        *(void **)(actor + ACTOR_RESOURCE_19C) = NULL;
    }
    if (*(void **)(actor + ACTOR_RESOURCE_1A4) != NULL) {
        func_020de17c(*(void **)(actor + ACTOR_RESOURCE_1A4));
        *(void **)(actor + ACTOR_RESOURCE_1A4) = NULL;
    }
    func_020bffb8(actor);
    func_02067708(actor);
    func_020dd51c(actor);
}

void func_020d30a0(void) {
    /* Destroy actors from the manager list until none remain. */
    while (*(s32 *)((u8 *)data_02160a6c + FIELD_MANAGER_ACTORS) != 0) {
        func_020d2f44((u8 *)*(s32 *)((u8 *)data_02160a6c + FIELD_MANAGER_ACTORS));
    }
}

extern void func_020c3020(void *);
extern void func_02026578(void *);
/* Clean up actors marked for removal, accumulating their two battle totals and removing their turns. */
void func_020d30d4(void) {
    u8 *actor;
    u8 *nextActor;

    if (data_02160a6c == NULL) {
        return;
    }
    actor = (u8 *)data_02160a6c->unk64;
    while (actor != NULL) {
        nextActor = *(u8 **)(actor + 0x134);
        if (*(u8 *)(actor + 0xa5) == 1) {
            if (*(u32 *)(actor + ACTOR_FLAGS_OFFSET) & 1) {
                *(u32 *)((u8 *)data_02160a6c + 0x124) += *(u32 *)(*(u8 **)(actor + ACTOR_RESOURCE_118) + 0x50);
                *(u32 *)((u8 *)data_02160a6c + 0x128) += *(u32 *)(*(u8 **)(actor + ACTOR_RESOURCE_118) + 0x80);
            }
            ((void (*)(void *))func_020d2f44)(actor);
            func_020c3020(actor);
        }
        actor = nextActor;
    }
}

