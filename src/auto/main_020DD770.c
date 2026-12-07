/* 45 functions from 0x020DD770 to 0x020DE56C (main), found by ds-decomp. */
#include "common.h"
extern char data_02151510[];
extern void *func_021092d8(void *);

typedef struct UnkStruct_02160a68 {
    u8 unk00[4];
    u8 *unk04;
} UnkStruct_02160a68;

#include "actor_animation_flags.h"
#include "actor_owned_resources.h"
#include "field_actor_ai.h"

extern UnkStruct_02160a68 data_02160a68;
extern void *data_02160a70;
extern const s16 gSinCosTable[];
extern void func_020de4ec(void);
extern s32 _s32_div_f(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern void func_021167f0(void *, void *);
void *func_020de33c(void *arg0, u16 arg1, u8 arg2);
extern s32 func_02002404(s32, s32);
extern void linked_list_remove(void *, void *);
extern void func_020ec548(void *);
extern void func_0210c5dc(void *);

extern void func_0210c2f4(void);

static inline s32 fx_mul_12(s32 a, s32 b) {
    return (s32)(((s64)a * b + 0x800) >> 12);
}
typedef union {
    s64 q;
    struct {
        u32 lo;
        u32 hi;
    } w;
} SqUnion;
extern s32 data_02162440[];
extern s32 data_0216242c[];
/* Release an actor's animation resource and owned nodes, then unlink and free it. */
void func_020dd770(ActorOwnedResources *actor) {
    if (actor->animationResource != NULL) {
        func_020ec548(actor->animationResource);
    }
    if (actor->ownsNodes != 0 && actor->nodes != NULL) {
        while (actor->nodes != NULL) {
            void *node = actor->nodes;
            linked_list_remove(&actor->nodes, node);
            if (node != NULL) {
                func_0210c5dc(node);
            }
        }
    }
    linked_list_remove(data_02160a68.unk04 + ACTOR_MANAGER_RESOURCE_LIST, actor);
    if (actor != NULL) {
        func_0210c5dc(actor);
    }
}

void *func_020dd7f0(void) {
    return *(void **)(data_02160a68.unk04 + 0x70);
}

void func_020dd804(void) {
}

void func_020dd808(void) {
}

void func_020dd80c(void) {
}

extern void *func_020ddc08(u16);
extern s32 func_020ebd5c(void *, s32);
extern s32 func_020f402c(void *, s32);
void actor_set_anim_state(void *actorPtr, s32 animationState, s32 updateMode) {
    /* Synchronize companion parts and select the actor's animation backend. */
    u8 *actor = (u8 *)actorPtr;

    if (actor == NULL) {
        return;
    }
    switch (*(u16 *)(actor + ACTOR_ANIMATION_KIND)) {
    case 801:
        actor_set_anim_state(func_020ddc08(802), animationState, 0);
        actor_set_anim_state(func_020ddc08(803), animationState, 0);
        break;
    case 811:
        actor_set_anim_state(func_020ddc08(813), animationState, 0);
        break;
    case 821:
        actor_set_anim_state(func_020ddc08(823), animationState, 0);
        break;
    case 831:
        actor_set_anim_state(func_020ddc08(832), animationState, 0);
        actor_set_anim_state(func_020ddc08(833), animationState, 0);
        break;
    case 841:
        actor_set_anim_state(func_020ddc08(843), animationState, 0);
        break;
    case 851:
        actor_set_anim_state(func_020ddc08(852), animationState, 0);
        actor_set_anim_state(func_020ddc08(853), animationState, 0);
        break;
    case 861:
        actor_set_anim_state(func_020ddc08(863), animationState, 0);
        break;
    }
    if (*(u8 **)(actor + BATTLE_ACTOR_UNIT) != NULL && *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + ACTOR_ANIMATION_UNIT_ENABLED) == 0) {
        return;
    }
    if (actor[ACTOR_ANIMATION_STATE] == animationState) {
        return;
    }
    if (updateMode == 0) {
        updateMode = 1;
    }
    if (updateMode == 0) {
        return;
    }
    {
        u16 actorKind = *(u16 *)(actor + ACTOR_ANIMATION_KIND);
        if (actorKind <= 99 || (actorKind >= 5000 && actorKind <= 5099)) {
            if (func_020ebd5c(*(void **)(actor + ACTOR_ANIMATION_CONTROLLER), animationState) != 0) {
                actor[ACTOR_ANIMATION_STATE] = animationState;
            }
            return;
        }
        if (actorKind >= 900 && actorKind <= 999) {
            return;
        }
        if (func_020f402c(*(void **)(actor + ACTOR_ANIMATION_CONTROLLER), animationState) != 0) {
            actor[ACTOR_ANIMATION_STATE] = animationState;
        }
    }
}

void *func_020dd9b4(u8 *actor, void **pendingAnimation) {
    /* Return the model animation object and its pending animation resource. */
    u16 actorKind;
    *pendingAnimation = NULL;
    actorKind = *(u16 *)(actor + ACTOR_ANIMATION_KIND);
    if (actorKind <= ACTOR_ANIM_SPECIAL_KIND_LAST || (actorKind >= ACTOR_ANIM_SPECIAL_KIND_BASE && actorKind <= ACTOR_ANIM_SPECIAL_KIND_BASE + ACTOR_ANIM_SPECIAL_KIND_LAST)) {
        u8 *resource = *(u8 **)(actor + 0x108);
        void *animation = *(void **)(resource + ACTOR_ANIM_RESOURCE_SPECIAL_MODEL);
        *pendingAnimation = *(void **)(resource + ACTOR_ANIM_RESOURCE_SPECIAL_PENDING);
        return animation;
    } else if (actorKind < ACTOR_ANIM_NO_MODEL_FIRST || actorKind > ACTOR_ANIM_NO_MODEL_LAST) {
        u8 *resource = *(u8 **)(actor + 0x108);
        void *animation = *(void **)(resource + ACTOR_ANIM_RESOURCE_MODEL);
        *pendingAnimation = *(void **)(resource + ACTOR_ANIM_RESOURCE_PENDING);
        return animation;
    }
    return NULL;
}

/* Find an actor by instance ID in the battle list, requiring enabled unit state. */
void *func_020dda2c(u16 instanceId) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        if (*(void **)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_STATUS_ENABLED) != NULL) {
            if (*(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) == instanceId) {
                return actor;
            }
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
    return NULL;
}

/* Find a battle-list actor by instance ID without filtering unit state. */
void *func_020dda78(u16 instanceId) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        if (*(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) == instanceId) {
            return actor;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
    return NULL;
}

void *func_020ddab4(u8 side) {
    /* Find the first actor on the requested side with an enabled battle unit. */
    u8 *actor = *(u8 **)(data_02160a68.unk04 + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        u8 *battleUnit = *(u8 **)(actor + ACTOR_BATTLE_STATS);
        if (*(void **)(battleUnit + BATTLE_UNIT_STATUS_ENABLED) != NULL && *battleUnit == side) {
            return actor;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
    return NULL;
}

/* Find the first eligible battle actor on the requested side with a positive field_04. */
void *func_020ddb00(u8 side) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + ACTOR_MANAGER_BATTLE_LIST);
    while (actor != NULL) {
        u8 *battleStats = *(u8 **)(actor + ACTOR_BATTLE_STATS);
        if (*(s32 *)(battleStats + ACTOR_BATTLE_FIELD_04) >= 1 && (*(u32 *)(battleStats + ACTOR_BATTLE_STATUS_FLAGS) & ACTOR_BATTLE_LOOKUP_EXCLUDED) == 0 && *(u8 *)(battleStats + ACTOR_BATTLE_SIDE) == side) {
            return actor;
        }
        actor = *(u8 **)(actor + ACTOR_BATTLE_NEXT);
    }
    return NULL;
}

/* Find the first field actor using the requested model ID. */
void *func_020ddb54(u16 modelId) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + FIELD_MANAGER_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_MODEL_ID) == modelId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
    }
    return NULL;
}

void *func_020ddb90(u16 instanceId) {
    /* Find the field actor with the requested instance ID. */
    u8 *actor = *(u8 **)(data_02160a68.unk04 + FIELD_MANAGER_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_ID) == instanceId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
    }
    return NULL;
}

void *func_020ddbcc(u16 unitId) {
    /* Find the first field actor with the requested unit ID. */
    u8 *actor = *(u8 **)(data_02160a68.unk04 + FIELD_MANAGER_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_UNIT_ID) == unitId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
    }
    return NULL;
}

/* Find the first field actor using the requested model ID. */
void *func_020ddc08(u16 modelId) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + FIELD_MANAGER_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_MODEL_ID) == modelId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
    }
    return NULL;
}

/* Find an actor by ID in the manager's ID lookup list. */
void *func_020ddc44(u16 actorId) {
    u8 *actor = data_02160a68.unk04;
    if (actor == NULL) {
        return NULL;
    }
    actor = *(u8 **)(actor + ACTOR_MANAGER_ID_LIST);
    while (actor != NULL) {
        if (*(u16 *)(actor + ACTOR_LOOKUP_ID) == actorId) {
            return actor;
        }
        actor = *(u8 **)(actor + ACTOR_ID_LIST_NEXT);
    }
    return NULL;
}

/* Return the heading from the origin to the target in the world X/Z plane. */
s32 func_020ddc8c(u32 *originPosition, u32 *targetPosition) {
    s32 deltaX = (s32)targetPosition[FIELD_POSITION_X_WORD] - (s32)originPosition[FIELD_POSITION_X_WORD];
    s32 deltaZ = (s32)targetPosition[FIELD_POSITION_Z_WORD] - (s32)originPosition[FIELD_POSITION_Z_WORD];
    return func_02002404(deltaX, deltaZ);
}

/* Compute the heading from the source position to the destination on the X/Z plane. */
s32 func_020ddcb0(u32 *sourcePosition, u32 *destinationPosition) {
    s32 deltaZ = (s32)destinationPosition[FIELD_POSITION_Z_WORD] - (s32)sourcePosition[FIELD_POSITION_Z_WORD];
    s32 deltaX = (s32)destinationPosition[FIELD_POSITION_X_WORD] - (s32)sourcePosition[FIELD_POSITION_X_WORD];
    return func_02002404(deltaZ, deltaX);
}

/* Convert scaled movement speed and heading into the actor's X/Z velocity. */
void func_020ddcd4(u8 *actor) {
    s32 movementScale = *(s32 *)data_02160a68.unk00;
    s32 speed = *(s32 *)(actor + 0x78);
    s32 scaledSpeed = (s32)(((s64)movementScale * (speed << 12) + 0x800) >> 12);
    s32 headingIndex = *(u16 *)(actor + 0x92) >> 4;
    s32 tableIndex = headingIndex * 2;
    s32 sine = gSinCosTable[tableIndex];
    s32 cosine = gSinCosTable[tableIndex + 1];
    s32 velocityX = (s32)(((s64)sine * scaledSpeed + 0x800) >> 12);
    s32 velocityZ = (s32)(((s64)cosine * scaledSpeed + 0x800) >> 12);
    *(s32 *)(actor + 0x30) = velocityX;
    *(s32 *)(actor + 0x38) = velocityZ;
}

/* Apply the global movement scale to the actor's speed in 20.12 fixed point. */
void func_020ddd5c(u8 *actor) {
    s32 movementScale = *(s32 *)data_02160a68.unk00;
    s32 speedFixed = *(s32 *)(actor + FIELD_ACTOR_MOVE_SCALE) << 12;
    *(s32 *)(actor + ACTOR_HORIZONTAL_SPEED) = (s32)(((s64)movementScale * speedFixed + 0x800) >> 12);
}

#pragma push
#pragma optimization_level 2
void func_020ddd8c(u8 *actor) {
    s32 tableIndex = (*(u16 *)(actor + ACTOR_HORIZONTAL_HEADING) >> 4) * 2;
    s32 cosine = gSinCosTable[tableIndex + 1];
    s32 sine = gSinCosTable[tableIndex];
    /* Convert heading and scaled speed into rounded 20.12 horizontal velocity. */
    *(s32 *)(actor + ACTOR_HORIZONTAL_VELOCITY_X) = (s32)(((s64)cosine * *(s32 *)(actor + ACTOR_HORIZONTAL_SPEED) + 0x800) >> 12);
    *(s32 *)(actor + ACTOR_HORIZONTAL_VELOCITY_Z) = (s32)(((s64)sine * *(s32 *)(actor + ACTOR_HORIZONTAL_SPEED) + 0x800) >> 12);
}
#pragma pop
void func_020dddf0(void) {
    func_0210c2f4();
}

/* Test whether a position lies inside the inclusive X/Z square around a center. */
s32 func_020dddfc(s32 *center, s32 *position, s32 halfExtent) {
    s32 minX = center[0] - halfExtent;
    s32 minZ = center[2] - halfExtent;
    s32 maxX = center[0] + halfExtent;
    s32 maxZ = center[2] + halfExtent;
    s32 x = position[0];
    s32 z = position[2];
    if (x >= minX && x <= maxX && z >= minZ && z <= maxZ) {
        return 1;
    }
    return 0;
}

void *func_020dde4c(u16 instanceId) {
    /* Find an effect actor by instance ID in the effect actor list. */
    u8 *actor = *(u8 **)(data_02160a68.unk04 + FIELD_MANAGER_EFFECT_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_ID) == instanceId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_EFFECT_NEXT);
    }
    return NULL;
}

void func_020dde88(u8 *actor) {
    /* Attenuate the actor's factor using horizontal distance plus half its vertical distance. */
    s32 horizontalDistance = ((s32 (*)(void *, void *))func_0210c2f4)(data_02162440, actor);
    s32 heightDifference = data_0216242c[6] - *(s32 *)(actor + ACTOR_POSITION_Y);
    s64 heightSquared = (s64)heightDifference * heightDifference;
    s32 distanceUnits, factor;
    volatile u16 *sqrtControl = (volatile u16 *)DS_SQRT_CONTROL;
    *sqrtControl = DS_SQRT_MODE_64;
    *(volatile u64 *)(sqrtControl + 4) = heightSquared;
    while (*sqrtControl & DS_SQRT_BUSY) {}
    distanceUnits = (horizontalDistance + (*(volatile s32 *)DS_SQRT_RESULT + 1 >> 1)) >> 12;
    factor = ((ACTOR_DISTANCE_RANGE - distanceUnits) << 13) / ACTOR_DISTANCE_RANGE;
    if (factor < ACTOR_DISTANCE_FACTOR_MIN) factor = ACTOR_DISTANCE_FACTOR_MIN;
    if (factor > ACTOR_DISTANCE_FACTOR_MAX) factor = ACTOR_DISTANCE_FACTOR_MAX;
    *(s32 *)(actor + ACTOR_DISTANCE_FACTOR) = factor - ACTOR_DISTANCE_FACTOR_BIAS;
}

void func_020ddf2c(u8 *actor) {
    /* Apply distance attenuation with the lower minimum factor. */
    s32 horizontalDistance = ((s32 (*)(void *, void *))func_0210c2f4)(data_02162440, actor);
    s32 heightDifference = data_0216242c[6] - *(s32 *)(actor + ACTOR_POSITION_Y);
    s64 heightSquared = (s64)heightDifference * heightDifference;
    s32 distanceUnits;
    s32 factor;
    *(volatile u16 *)DS_SQRT_CONTROL = DS_SQRT_MODE_64;
    *(volatile u64 *)0x40002b8 = heightSquared;
    while (*(volatile u16 *)DS_SQRT_CONTROL & DS_SQRT_BUSY) {}
    distanceUnits = (horizontalDistance + (*(volatile s32 *)DS_SQRT_RESULT + 1 >> 1)) >> 12;
    factor = (ACTOR_DISTANCE_RANGE - distanceUnits) << 13;
    factor = factor / ACTOR_DISTANCE_RANGE;
    if (factor < ACTOR_DISTANCE_FACTOR_LOW_MIN) factor = ACTOR_DISTANCE_FACTOR_LOW_MIN;
    if (factor > ACTOR_DISTANCE_FACTOR_MAX) factor = ACTOR_DISTANCE_FACTOR_MAX;
    *(s32 *)(actor + ACTOR_DISTANCE_FACTOR) = factor - ACTOR_DISTANCE_FACTOR_BIAS;
}

/* Set animation-backend flag 1 for the actor kinds supported by this wrapper. */
void func_020ddfd0(u8 *actor, s32 flagValue) {
    u16 actorKind = *(u16 *)(actor + ACTOR_ANIMATION_KIND);
    if (actorKind <= 0x63) {
        UnkStruct_020ddfd0 *animation = *(UnkStruct_020ddfd0 **)(*(u8 **)(actor + ACTOR_ANIMATION_CONTROLLER) + 0x8);
        animation->unk70_1 = (u8)flagValue;
    } else if (actorKind >= 0x64 && actorKind <= 0x31f) {
        UnkStruct_020ddfd0 *animation = *(UnkStruct_020ddfd0 **)(*(u8 **)(actor + ACTOR_ANIMATION_CONTROLLER) + 0x0);
        animation->unk70_1 = (u8)flagValue;
    } else if (actorKind >= 0x3e8 && actorKind <= 0x1003) {
        UnkStruct_020ddfd0 *animation = *(UnkStruct_020ddfd0 **)(*(u8 **)(actor + ACTOR_ANIMATION_CONTROLLER) + 0x0);
        animation->unk70_1 = (u8)flagValue;
    }
}

/* Clear field 0x192 for every actor in the battle actor list. */
void func_020de078(void) {
    u8 *actor = *(u8 **)(data_02160a68.unk04 + BATTLE_SCENE_ACTORS_70);
    while (actor != NULL) {
        *(u8 *)(actor + 0x192) = 0;
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_70);
    }
}

void func_020de0a8(u8 *actor) {
    /* Select the ally's low-HP or alternate idle stance before falling back to normal idle. */
    u8 *auxState = *(u8 **)(actor + BATTLE_IDLE_AUX_STATE);
    u8 *unit;
    s16 hpPercent;
    if (actor == NULL || (unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT)) == NULL) {
        return;
    }
    hpPercent = (s16)_s32_div_f(*(s32 *)(unit + BATTLE_UNIT_HP) * 100, *(s32 *)(unit + BATTLE_UNIT_MAX_HP));
    if (*(s32 *)(unit + ACTOR_ANIMATION_UNIT_ENABLED) == 0) {
        return;
    }
    if ((*(u32 *)(unit + BATTLE_IDLE_UNIT_FLAGS) & BATTLE_IDLE_SUPPRESS_MASK) != 0) {
        return;
    }
    if (hpPercent <= BATTLE_IDLE_LOW_HP_PERCENT && *(u8 *)(unit + BATTLE_IDLE_UNIT_SIDE) == 0) {
        actor_set_anim_state(actor, BATTLE_IDLE_LOW_HP_ANIMATION, 0);
        return;
    }
    if ((*(u32 *)(auxState + BATTLE_IDLE_AUX_FLAGS) & BATTLE_IDLE_ALTERNATE_STANCE) != 0 && *(u8 *)(unit + BATTLE_IDLE_UNIT_SIDE) == 0) {
        actor_set_anim_state(actor, BATTLE_IDLE_ALTERNATE_ANIMATION, 0);
        return;
    }
    actor_set_anim_state(actor, BATTLE_IDLE_ANIMATION, 0);
    *(s32 *)(actor + BATTLE_IDLE_RESET_FIELD_F8) = 0;
}

extern u32 data_02155c3c;
extern void *func_0210c594(s32, u32);
void *func_020de160(void) {
    return func_0210c594(0x24, data_02155c3c);
}

extern void func_0210c5dc(void *);
void func_020de17c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Load the actor's battle-offset record, converting its final three values to 20.12 fixed point. */
void func_020de190(s32 *offsetRecord, s32 actorType) {
    void *csv = func_021092d8(data_02151510);
    if (func_02092ab0(csv, actorType) != -1) {
        s32 defaultValue = 0;
        offsetRecord[0] = func_02092994(csv, defaultValue);
        offsetRecord[1] = func_02092994(csv, defaultValue);
        offsetRecord[2] = func_02092994(csv, defaultValue);
        offsetRecord[3] = func_02092994(csv, defaultValue);
        offsetRecord[4] = func_02092994(csv, defaultValue);
        offsetRecord[5] = func_02092994(csv, defaultValue);
        offsetRecord[6] = func_02092994(csv, defaultValue) << 12;
        offsetRecord[7] = func_02092994(csv, defaultValue) << 12;
        offsetRecord[8] = func_02092994(csv, defaultValue) << 12;
    }
    if (csv != NULL) func_021093b0(csv);
}

extern void func_021167ac(void *, s32);
extern const s16 gSinCosTable[];
void *func_020de270(void) {
    /* Allocate an empty item reward list with a zeroed distinct-item count. */
    void *rewards = func_0210c594(ITEM_REWARD_LIST_SIZE, data_02155c3c);
    func_021167ac(rewards, ITEM_REWARD_LINK_OFFSET);
    return rewards;
}

extern void func_020de404();
void func_020de29c(void) {
    func_020de404();
}

/* Add one item reward, saturating its quantity and the distinct-item count at 99. */
void *func_020de2a8(u8 *rewards, u16 itemId, u8 kind) {
    u8 *node = func_020de33c(rewards, itemId, kind);
    if (node != NULL) {
        *(volatile u16 *)(node + ITEM_REWARD_COUNT) = *(volatile u16 *)(node + ITEM_REWARD_COUNT) + 1;
        if (*(volatile u16 *)(node + ITEM_REWARD_COUNT) >= ITEM_REWARD_COUNT_MAX) {
            *(volatile u16 *)(node + ITEM_REWARD_COUNT) = ITEM_REWARD_COUNT_MAX;
        }
    } else {
        node = func_0210c594(ITEM_REWARD_NODE_SIZE, data_02155c3c);
        *(u16 *)(node + ITEM_REWARD_ID) = itemId;
        *(u8 *)(node + ITEM_REWARD_KIND) = kind;
        *(u16 *)(node + ITEM_REWARD_COUNT) = 1;
        func_021167f0(rewards, node);
        *(volatile u16 *)(rewards + ITEM_REWARD_DISTINCT_COUNT) = *(volatile u16 *)(rewards + ITEM_REWARD_DISTINCT_COUNT) + 1;
        if (*(volatile u16 *)(rewards + ITEM_REWARD_DISTINCT_COUNT) >= ITEM_REWARD_COUNT_MAX) {
            *(volatile u16 *)(rewards + ITEM_REWARD_DISTINCT_COUNT) = ITEM_REWARD_COUNT_MAX;
        }
    }
    return node;
}

/* Find the reward entry with the requested item ID and kind. */
void *func_020de33c(void *rewards, u16 itemId, u8 kind) {
    u8 *node = *(u8 **)rewards;
    while (node != NULL) {
        if (itemId == *(u16 *)(node + ITEM_REWARD_ID) && *(u8 *)(node + ITEM_REWARD_KIND) == kind) {
            return node;
        }
        node = *(u8 **)(node + 0x4);
    }
    return NULL;
}

/* Unlink an object and free it through the current resource heap. */
void func_020de374(void *list, void *object) {
    linked_list_remove(list, object);
    if (object != NULL) {
        func_0210c5dc(object);
    }
}

/* Unlink and free the list node at the requested zero-based index. */
void func_020de394(void *list, u16 nodeIndex) {
    u8 *node = *(u8 **)list;
    u16 currentIndex = 0;
    while (node != NULL) {
        if (currentIndex == nodeIndex) {
            func_020de374(list, node);
            return;
        }
        currentIndex++;
        node = *(u8 **)(node + INTRUSIVE_LINK_NEXT);
    }
}

/* Count nodes in a list whose links begin at offset zero. */
u16 func_020de3d8(u8 *list) {
    u16 count = 0;
    u8 *node = *(u8 **)list;
    if (node == NULL) {
        return 0;
    }
    do {
        count++;
        node = *(u8 **)(node + INTRUSIVE_LINK_NEXT);
    } while (node != NULL);
    return count;
}

/* Free every owned node in the list, then free the list header. */
void func_020de404(void **list) {
    void *node;
    if (list == NULL) {
        return;
    }
    while ((node = *list) != NULL) {
        linked_list_remove(list, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

/* Allocate and initialize the actor pointer registry. */
void func_020de458(void) {
    void *registry = func_0210c594(ACTOR_REGISTRY_HEADER_BYTES, data_02155c3c);
    data_02160a70 = registry;
    func_021167ac(registry, ACTOR_REGISTRY_LINK_OFFSET);
}

/* Destroy the actor pointer registry and clear its global pointer. */
void func_020de488(void) {
    func_020de4ec();
    if (data_02160a70 != NULL) {
        func_0210c5dc(data_02160a70);
        data_02160a70 = NULL;
    }
}

/* Append an actor pointer to the registry in a newly allocated list node. */
void func_020de4b4(void *actor) {
    void **registryNode = func_0210c594(ACTOR_REGISTRY_NODE_BYTES, data_02155c3c);
    *registryNode = actor;
    func_021167f0(data_02160a70, registryNode);
}

/* Remove and free every pointer registry node, retaining the list header. */
void func_020de4ec(void) {
    void *registryNode;
    while ((registryNode = *(void **)data_02160a70) != NULL) {
        linked_list_remove(data_02160a70, registryNode);
        if (registryNode != NULL) {
            func_0210c5dc(registryNode);
        }
    }
}

/* Return the actor if its pointer is present in the registry, or zero otherwise. */
u32 func_020de534(u32 actor) {
    ActorRegistryNode *node = *(ActorRegistryNode **)data_02160a70;
    while (node != NULL) {
        if ((u32)node->actor == actor) {
            return actor;
        }
        node = node->next;
    }
    return 0;
}

