/* 8 functions from 0x0206E7A0 to 0x0206ED38 (main), found by ds-decomp. */
#include "common.h"

typedef EffectPositionWords UnkVec12;
typedef EffectSpawnParamWords UnkStruct24;

extern u8 *data_021600e8;
extern u32 data_02155c3c;

extern void *func_020675e4(u32, u16);
extern void *func_0210c594(u32, u32);
extern void func_0206b3c0(void *);
extern void func_0210c5dc(void *);
extern void func_021167f0(void *, void *);
extern void func_0206e7a0(u8, void *, void *, u16);

/* Create an effect with actor, reference or copied-position attachment data. */
void func_0206e7a0(u8 effectId, void *attachmentPtr, void *spawnParamsPtr, u16 field50) {
    u8 *attachment = (u8 *)attachmentPtr;
    u8 *spawnParams = (u8 *)spawnParamsPtr;
    u8 *effect = (u8 *)func_020675e4(effectId, *(u16 *)(data_021600e8 + 0x50));
    *(u16 *)(effect + 0x50) = field50;
    effect[0x18] = effectId;
    effect[0x40] = spawnParams[EFFECT_SPAWN_FLAGS];
    *(s16 *)(effect + 0x22) = *(s16 *)(spawnParams + EFFECT_SPAWN_PARAMETER);
    effect[0x20] = spawnParams[EFFECT_SPAWN_ATTACHMENT_MODE];
    *(EffectPositionWords *)(effect + 0xc) = *(EffectPositionWords *)spawnParams;
    *(s16 *)(effect + 0x1e) = *(s16 *)(spawnParams + EFFECT_SPAWN_FIELD_12);
    effect[0x28] = spawnParams[EFFECT_SPAWN_VARIANT];

    switch (spawnParams[EFFECT_SPAWN_ATTACHMENT_MODE]) {
    case EFFECT_ATTACH_ACTOR:
        *(void **)(effect + 0x4c) = attachment;
        *(u16 *)(effect + 0x24) = *(u16 *)(attachment + 0x90);
        if (effectId == 0x68 || effectId == 0x69 || effectId == 0x6a || effectId == 0x87) {
            effect[0x40] = (spawnParams[EFFECT_SPAWN_FLAGS] ^ 2) & 2;
        } else {
            effect[0x40] = spawnParams[EFFECT_SPAWN_FLAGS];
        }
        if (spawnParams[EFFECT_SPAWN_FLAGS] & 4) {
            effect[0x40] |= 4;
        }
        func_0206b3c0(effect);
        break;
    case EFFECT_ATTACH_REFERENCE:
        *(void **)(effect + 0x4c) = attachment;
        func_0206b3c0(effect);
        break;
    case EFFECT_ATTACH_POSITION_COPY: {
        u32 *positionCopy = (u32 *)func_0210c594(0xc, data_02155c3c);
        *(u32 **)(effect + 0x4c) = positionCopy;
        positionCopy[0] = ((u32 *)attachment)[0];
        positionCopy[1] = ((u32 *)attachment)[1];
        positionCopy[2] = ((u32 *)attachment)[2];
        func_0206b3c0(effect);
        break;
    }
    case EFFECT_ATTACH_REFERENCE_4:
        *(void **)(effect + 0x4c) = attachment;
        func_0206b3c0(effect);
        break;
    default:
        if (effect != NULL) {
            func_0210c5dc(effect);
        }
        break;
    }
}

/* Spawn an effect using a copied position or a borrowed attachment. */
void func_0206e8f0(u32 effectId, EffectPositionWords *attachment, u8 attachmentMode) {
    u8 *effect = func_020675e4(effectId, *(u16 *)(data_021600e8 + FX_MANAGER_SPAWN_GROUP));
    *(u8 *)(effect + FX_EFFECT_ATTACHMENT_KIND) = attachmentMode;
    if (attachmentMode == EFFECT_ATTACH_POSITION_COPY || attachmentMode == 3) {
        EffectPositionWords *positionCopy = func_0210c594(0xc, data_02155c3c);
        u32 x = attachment->x;
        *(EffectPositionWords **)(effect + FX_EFFECT_ATTACHMENT) = positionCopy;
        positionCopy->x = x;
        {
            u32 y = *(volatile u32 *)&attachment->y;
            u32 z = attachment->z;
            *(volatile u32 *)&positionCopy->y = y;
            positionCopy->z = z;
        }
        func_0206b3c0(effect);
    } else if (attachmentMode == EFFECT_ATTACH_REFERENCE || attachmentMode == EFFECT_ATTACH_REFERENCE_4) {
        *(EffectPositionWords **)(effect + FX_EFFECT_ATTACHMENT) = attachment;
        func_0206b3c0(effect);
    } else {
        if (effect != NULL) {
            func_0210c5dc(effect);
        }
    }
}

extern u8 *func_020ddb90(u16);
/* Spawn an actor-attached effect, deriving its facing from the actor's render parts. */
void func_0206e990(u32 effectId, u16 actorId) {
    u8 *effect = func_020675e4(effectId, *(u16 *)(data_021600e8 + FX_MANAGER_SPAWN_GROUP));
    u8 *actor = func_020ddb90(actorId);

    *(u8 *)(effect + FX_EFFECT_ATTACHMENT_KIND) = EFFECT_ATTACH_ACTOR;
    *(u16 *)(effect + FX_EFFECT_ACTOR_ID) = actorId;
    if (actor != NULL) {
        *(u8 **)(effect + FX_EFFECT_ATTACHMENT) = actor;
        if (**(u8 **)(actor + FX_ACTOR_UNIT) == 0) {
            if (((u32)(*(u8 *)(*(u8 **)(*(u8 **)(actor + FX_ACTOR_RENDER_RESOURCE) + 8) + FX_RENDER_PART_FLAGS)) << 30) >> 31) {
                *(u8 *)(effect + FX_EFFECT_FLAGS) |= FX_EFFECT_FACING;
            }
        } else {
            *(u8 *)(effect + FX_EFFECT_FLAGS) |= FX_EFFECT_FACING;
            if (((u32)(*(u8 *)(*(u8 **)(*(u8 **)(actor + FX_ACTOR_RENDER_RESOURCE) + 0) + FX_RENDER_PART_FLAGS)) << 30) >> 31) {
                *(u8 *)(effect + FX_EFFECT_FLAGS) &= FX_EFFECT_CLEAR_FACING;
            }
        }
        if (effectId == 0x68 || effectId == 0x69 || effectId == 0x6a || effectId == 0x87) {
            *(u8 *)(effect + FX_EFFECT_FLAGS) = (*(u8 *)(effect + FX_EFFECT_FLAGS) ^ FX_EFFECT_FACING) & FX_EFFECT_FACING;
        }
    } else {
        if (effect != NULL) {
            func_0210c5dc(effect);
            effect = NULL;
        }
    }
    if (effect != NULL) {
        func_0206b3c0(effect);
    }
}

/* Create an actor-attached effect and derive its facing flag from the actor. */
void func_0206ea84(u32 effectId, u16 actorId, u16 effectParameter) {
    u8 *effect = func_020675e4(effectId, *(u16 *)(data_021600e8 + 0x50));
    u8 *actor = func_020ddb90(actorId);

    *(u8 *)(effect + 0x20) = 0;
    *(u16 *)(effect + 0x24) = actorId;
    *(u16 *)(effect + 0x22) = effectParameter;
    if (actor != NULL) {
        *(u8 **)(effect + 0x4c) = actor;
        if (**(u8 **)(actor + 0x118) == 0) {
            if (((u32)(*(u8 *)(*(u8 **)(*(u8 **)(actor + 0x108) + 8) + 0x70)) << 30) >> 31) {
                *(u8 *)(effect + 0x40) |= 2;
            }
        } else {
            *(u8 *)(effect + 0x40) |= 2;
            if (((u32)(*(u8 *)(*(u8 **)(*(u8 **)(actor + 0x108) + 0) + 0x70)) << 30) >> 31) {
                *(u8 *)(effect + 0x40) &= 0xfd;
            }
        }
        if (effectId == 0x68 || effectId == 0x69 || effectId == 0x6a || effectId == 0x87) {
            *(u8 *)(effect + 0x40) = (*(u8 *)(effect + 0x40) ^ 2) & 2;
        }
    } else {
        if (effect != NULL) {
            func_0210c5dc(effect);
            effect = NULL;
        }
    }
    if (effect != NULL) {
        func_0206b3c0(effect);
    }
}

/* Retain an effect request and spawn it immediately, copying owned position attachments. */
void func_0206eb80(u16 requestId, u8 field20, u8 effectId, EffectPositionWords *attachment, EffectSpawnParamWords *spawnParams) {
    u8 *request = func_0210c594(EFFECT_REQUEST_SIZE, data_02155c3c);
    *(u8 *)(request + EFFECT_REQUEST_EFFECT_ID) = effectId;
    *(u16 *)(request + EFFECT_REQUEST_ID) = requestId;
    *(u8 *)(request + EFFECT_REQUEST_FIELD_20) = field20;
    if (*(u8 *)((u8 *)spawnParams + EFFECT_SPAWN_ATTACHMENT_MODE) == EFFECT_ATTACH_POSITION_COPY) {
        EffectPositionWords *positionCopy = func_0210c594(0xc, data_02155c3c);
        *(EffectPositionWords **)(request + EFFECT_REQUEST_ATTACHMENT) = positionCopy;
        positionCopy->x = attachment->x;
        positionCopy->y = attachment->y;
        positionCopy->z = attachment->z;
    } else {
        *(EffectPositionWords **)(request + EFFECT_REQUEST_ATTACHMENT) = attachment;
    }
    *(EffectSpawnParamWords *)(request + EFFECT_REQUEST_PARAMS) = *spawnParams;
    func_021167f0(data_021600e8 + EFFECT_MANAGER_REQUEST_LIST, request);
    func_0206e7a0(effectId, attachment, spawnParams, requestId);
}

/* Find a retained effect request by its request ID. */
void *func_0206ec3c(u16 requestId) {
    u8 *request;
    if (data_021600e8 == NULL) {
        return NULL;
    }
    request = *(u8 **)(data_021600e8 + EFFECT_MANAGER_REQUEST_LIST);
    while (request != NULL) {
        if (*(u16 *)request == requestId) {
            return request;
        }
        request = *(u8 **)(request + EFFECT_REQUEST_NEXT);
    }
    return NULL;
}

extern void linked_list_remove(void *, void *);
/* Remove a retained effect request and free its copied position attachment. */
void func_0206ec84(u16 requestId) {
    u8 *manager = data_021600e8;
    u8 *request = *(u8 **)(manager + EFFECT_MANAGER_REQUEST_LIST);
    while (request != NULL) {
        if (*(u16 *)request == requestId) {
            linked_list_remove(manager + EFFECT_MANAGER_REQUEST_LIST, request);
            if (*(u8 *)(request + EFFECT_REQUEST_PARAMS + EFFECT_SPAWN_ATTACHMENT_MODE) == EFFECT_ATTACH_POSITION_COPY) {
                if (*(void **)(request + EFFECT_REQUEST_ATTACHMENT) != NULL) {
                    func_0210c5dc(*(void **)(request + EFFECT_REQUEST_ATTACHMENT));
                    *(void **)(request + EFFECT_REQUEST_ATTACHMENT) = NULL;
                }
            }
            if (request != NULL) {
                func_0210c5dc(request);
            }
            return;
        }
        request = *(u8 **)(request + 0x28);
    }
}

void func_0206ed00(u16 requestId) {
    /* Hide every live effect spawned with the given request ID. */
    u8 *effect = *(u8 **)(data_021600e8 + FX_MANAGER_EFFECTS);
    while (effect != NULL) {
        if (*(u16 *)(effect + FX_EFFECT_REQUEST_ID) == requestId) {
            *(u32 *)(effect + FX_EFFECT_DRAW_ENABLED) = 0;
        }
        effect = *(u8 **)(effect + FX_EFFECT_NEXT);
    }
}
