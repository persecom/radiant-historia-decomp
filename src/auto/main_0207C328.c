/* 16 functions from 0x0207C328 to 0x0207CDD4 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160204;
extern s32 data_02155c3c;
void *func_0210c594(s32,s32);
void func_0207ae48(s32,s32);
void *func_020f0aa4(u32);
void func_020f09d4(void *);

typedef EffectPositionWords S_0207c328;

extern void *data_021600f0;
extern void *data_021600ac;
extern S_0207c328 data_021600f4;
extern S_0207c328 data_02160100;
extern s32 func_0210c2f4(void *, void *);
extern void func_0207c528(void);
extern u8 *data_02160200;
extern void func_021167f0(void *, void *);
extern void *func_02021f10(u32);
extern void func_0206e8f0(u32, void *, u32);
extern void func_02057f5c(void);
extern void func_0210d27c(s32);
extern void linked_list_remove(void *, void *);
extern void linked_list_remove(void *, void *);
extern void *func_02047820(u16);
extern u8 *data_02155984;
extern void func_0210d46c(void);
extern void func_0207c9bc(u8 *);
extern void func_02047490(void *);
typedef struct {
    s32 x, y, z;
} Vec3_0207c640;
extern void func_0210c5dc(void *);
typedef void (*Fn_0207cc20)(u32);

/* Start the field MP ability, spend one MP, and remember the player's position. */
void func_0207c328(void) {
    u32 zero = 0;
    u8 *ability = *(u8 **)((u8 *)data_021600f0 + FIELD_MP_ABILITY_STATE);
    u8 *partyMember = func_02021f10((u32)zero);
    u8 *player = *(u8 **)((u8 *)data_021600ac + FIELD_MP_ABILITY_PLAYER);
    if (*ability == 1) return;
    *ability = 1;
    *(u16 *)(ability + FIELD_MP_ABILITY_TIMER) = (u16)zero;
    {
        s32 mp = *(u16 *)(partyMember + PARTY_CURRENT_MP);
        if (mp >= 1) {
            mp--;
            *(u16 *)(partyMember + PARTY_CURRENT_MP) = (u16)mp;
            func_0206e8f0(0x11, player, 1);
            func_02057f5c();
            func_0210d27c(0x7d);
            data_021600f4 = *(EffectPositionWords *)player;
            return;
        }
    }
    func_0210d27c(6);
}

void func_0207c3bc(void) {
    u32 zero = 0;
    u8 *ability = *(u8 **)((u8 *)data_021600f0 + FIELD_MP_ABILITY_STATE);
    u8 *player = *(u8 **)((u8 *)data_021600ac + FIELD_MP_ABILITY_PLAYER);
    u8 *party_member = func_02021f10(zero);
    /* Drain MP for distance travelled while the field ability is active, then play its ending effects. */
    if (*ability == 0 || player == NULL) return;
    if (*(u16 *)(party_member + PARTY_CURRENT_MP) < 1) goto ending_effects;
    (*(u16 *)(ability + FIELD_MP_ABILITY_TIMER))++;
    if (*(u16 *)(ability + FIELD_MP_ABILITY_TIMER) % FIELD_MP_ABILITY_PULSE_PERIOD != FIELD_MP_ABILITY_PULSE_FRAME) goto check_distance;
    func_0206e8f0(0x11, player, 1);
    *(u16 *)(ability + FIELD_MP_ABILITY_TIMER) = 0;
check_distance:
    if (func_0210c2f4(player, &data_021600f4) <= FIELD_MP_ABILITY_STEP_DISTANCE) return;
    {
        u16 mp_left = *(u16 *)(party_member + PARTY_CURRENT_MP);
        if (mp_left == 0) {
            func_0210d27c(6);
            *(u16 *)(ability + FIELD_MP_ABILITY_TIMER) = 0;
            return;
        }
        *(u16 *)(party_member + PARTY_CURRENT_MP) = mp_left - 1;
        func_02057f5c();
        data_021600f4 = *(S_0207c328 *)player;
        return;
    }
ending_effects:
    data_02160100 = *(S_0207c328 *)player;
    *(u32 *)((u8 *)&data_021600f0 + 0x10) = *(u32 *)player + 0x6000;
    *(u32 *)((u8 *)&data_021600f0 + 0x18) = *(u32 *)(player + 8) - 0x8000;
    switch (*(u16 *)(ability + FIELD_MP_ABILITY_TIMER)) {
    case 0:
        func_0206e8f0(0x83, &data_02160100, 1);
        break;
    case FIELD_MP_ABILITY_END_EFFECT_FRAME:
        func_0206e8f0(0x84, &data_02160100, 1);
        break;
    case FIELD_MP_ABILITY_STOP_FRAME:
        func_0207c528();
        break;
    }
    (*(u16 *)(ability + FIELD_MP_ABILITY_TIMER))++;
}

/* End the field MP ability, clear the player's ability flag, and play its stop sound. */
void func_0207c528(void) {
    u8 *ability = *(u8 **)((u8 *)data_021600f0 + FIELD_MP_ABILITY_STATE);
    u8 *player = *(u8 **)((u8 *)data_021600ac + FIELD_MP_ABILITY_PLAYER);
    if (*ability == 0) return;
    *(u32 *)(player + FIELD_ACTOR_FLAGS) &= ~0x40000;
    *ability = 0;
    func_0210d27c(0x88);
}

/* Test whether the field MP ability is active, enabled by flag 0x20, and still has MP. */
u32 func_0207c578(void) {
    u16 zero = 0;
    u8 *ability = *(u8 **)((u8 *)data_021600f0 + FIELD_MP_ABILITY_STATE);
    u8 *partyMember = func_02021f10(zero);
    if (*(u16 *)(partyMember + PARTY_CURRENT_MP) == 0) return zero;
    if (*(u32 *)(data_02160200 + 0x34) & 0x20) {
        if (*ability == 1) return 1;
    }
    return zero;
}

void func_0207c5d8(void) {
    /* Emit a visual pulse every 24 frames while the field explosive is active. */
    u8 *explosiveState = *(u8 **)((u8 *)data_021600f0 + 8);
    u8 *explosiveActor = func_02047820(*(u16 *)(explosiveState + 0x14));
    if (explosiveActor == NULL) { *explosiveState = 0; return; }
    if (*explosiveState == 0) return;
    if (*(u16 *)(explosiveState + 2) == 0) {
        *(u16 *)(explosiveState + 2) = 0x18;
        func_0206e8f0(0x11, explosiveActor, EFFECT_ATTACH_POSITION_COPY);
    }
    (*(u16 *)(explosiveState + 2))--;
}

/* Detonate the active field explosive, remove it, and reset the player's movement origin. */
s32 func_0207c640(void) {
    u8 *explosiveState = *(u8 **)((u8 *)data_021600f0 + 8);
    u8 *explosiveActor = (u8 *)func_02047820(*(u16 *)(explosiveState + 0x14));
    u8 *playerState;
    u8 *player;
    if (explosiveActor == NULL) {
        *explosiveState = 0;
        return 0;
    }
    if (*explosiveState == 0) {
        return 0;
    }
    func_0210d46c();
    func_0210d27c(0x3f);
    func_0206e8f0(0x12, explosiveActor, 2);
    func_0207c9bc(explosiveActor);
    func_02047490(explosiveActor);
    ((u8 *)data_02155984)[0xc8] = 5;
    ((u8 *)data_02155984)[0xc9] = 4;
    *explosiveState = 0;
    *(u16 *)(explosiveState + 2) = 0;
    *(u16 *)(explosiveState + 0x14) = 0;
    ((u8 *)data_021600ac)[0x879] = 1;
    playerState = data_021600ac;
    player = *(u8 **)(playerState + 0x68);
    *(Vec3_0207c640 *)(player + 0x24) = *(Vec3_0207c640 *)player;
    *(u32 *)(playerState + 0x888) = 1;
    return 1;
}

void func_0207c70c(void) {
    /* Process expired destruction requests and propagate nearby field explosions. */
    u8 *destructionState = *(u8 **)((u8 *)data_021600f0 + 8);
    u8 *pending = *(u8 **)(destructionState + FIELD_DESTRUCTION_LIST);

    while (pending != NULL) {
        u8 *nextPending = *(u8 **)(pending + FIELD_DESTRUCTION_NEXT);
        if (*(u8 *)(pending + FIELD_DESTRUCTION_DELAY) != 0) {
            (*(u8 *)(pending + FIELD_DESTRUCTION_DELAY))--;
        } else {
            u8 *actor = (u8 *)func_02047820((u16)*(u32 *)(pending + FIELD_DESTRUCTION_ACTOR_ID));
            if (actor != NULL) {
                u32 actorKind = *(u32 *)pending;
                if (actorKind == 0x13c5) {
                    goto explode_actor;
                }
                if (actorKind == 0x14bf) {
                    u8 chainCount;
                    u8 *candidateNode;
                    u8 *nextActor;
                    u8 *nearbyActor;
                    if (!(*(u32 *)(actor + 0xac) & 1)) {
                        goto remove_pending;
                    }
                explode_actor:
                    candidateNode = *(u8 **)(destructionState + 4);
                    chainCount = 0;
                    while (candidateNode != NULL) {
                        u8 *candidateActor = *(u8 **)(candidateNode + 0x2c);
                        if (*(u32 *)(pending + FIELD_DESTRUCTION_ACTOR_ID) != *(u16 *)(candidateActor + 0x90)) {
                            if (func_0210c2f4(actor, candidateActor) < FIELD_EXPLOSION_RADIUS) {
                                u8 *chainEntry = (u8 *)func_0210c594(0x14, data_02155c3c);
                                *(u32 *)(chainEntry + 0) = *(u16 *)(candidateActor + 0x8e);
                                *(u32 *)(chainEntry + 4) = *(u16 *)(candidateActor + 0x90);
                                *(u8 *)(chainEntry + FIELD_DESTRUCTION_DELAY) = FIELD_EXPLOSION_CHAIN_DELAY;
                                func_021167f0(destructionState + FIELD_DESTRUCTION_LIST, chainEntry);
                                chainCount++;
                            }
                        }
                        candidateNode = *(u8 **)(candidateNode + 0x44);
                    }
                    func_0206e8f0(0x12, actor, 2);
                    *(u8 *)(data_02155984 + 0xc8) = chainCount + 4;
                    *(u8 *)(data_02155984 + 0xc9) = 4;
                    if (func_0210c2f4(actor, *(u8 **)((u8 *)data_021600ac + 0x68)) < FIELD_EXPLOSION_RADIUS) {
                        func_0207ae48(0, 0x1e);
                    }
                    nearbyActor = *(u8 **)(data_02160204 + 0xe8);
                    while (nearbyActor != NULL) {
                        nextActor = *(u8 **)(nearbyActor + 0x134);
                        if (func_0210c2f4(nearbyActor, actor) < FIELD_EXPLOSION_RADIUS) {
                            u16 nearbyKind = *(u16 *)(nearbyActor + 0x8e);
                            if (nearbyKind > 0x64 && nearbyKind < 0x2bc && nearbyKind != 0x1ff) {
                                func_0206e8f0(0xf, nearbyActor, 2);
                                func_02047490(nearbyActor);
                            }
                        }
                        nearbyActor = nextActor;
                    }
                }
                if ((*(u32 *)(data_02160200 + 0x34) & 8) && (*(u8 *)(*(u8 **)(actor + 0xb0) + 0x26) & 1)) {
                    void *relatedRecord = func_020f0aa4(*(u16 *)(actor + 0x90));
                    u16 effectId = *(u16 *)(*(u8 **)(actor + 0xb0) + 0x28);
                    if (effectId != 0) {
                        func_0206e8f0((u8)effectId, actor, 2);
                    }
                    if (*(u16 *)(actor + 0x90) == *(u16 *)(destructionState + 0x14)) {
                        *destructionState = 0;
                        *(u16 *)(destructionState + 0x14) = 0;
                    }
                    func_02047490(actor);
                    if (relatedRecord != NULL) {
                        func_020f09d4(relatedRecord);
                    }
                } else if (*(u32 *)pending > 0x64 && *(u32 *)pending < 0x2bc) {
                    func_02047490(actor);
                }
            }
        remove_pending:
            linked_list_remove(destructionState + FIELD_DESTRUCTION_LIST, pending);
            if (pending != NULL) {
                func_0210c5dc(pending);
            }
        }
        pending = nextPending;
    }
}

/* Damage the nearby party and destroy or queue destruction of actors within the blast radius. */
void func_0207c9bc(u8 *blastCenter)
{
    u8 *manager = *(u8 **)((u8 *)data_021600f0 + 8);
    u8 *destructibleNode = *(u8 **)(manager + 4);
    u8 *actor;
    u8 *relatedObject;
    u8 *nextActor;
    u32 *destructionRequest;
    u16 actorKind;

    if (func_0210c2f4(blastCenter, *(u8 **)((u8 *)data_021600ac + 0x68)) < FIELD_EXPLOSION_RADIUS) {
        func_0207ae48(0, 0x1e);
        func_0210d27c(0x2b);
    }

    if (destructibleNode != NULL) {
        s32 specialKind = 0x14bf - 0xfa;
        u32 destructionKind = 4;

        do {
            actor = *(u8 **)(destructibleNode + 0x2c);
            destructibleNode = *(u8 **)(destructibleNode + 0x44);

            actorKind = *(u16 *)(actor + 0x8e);

            if (actorKind == specialKind) {
                if (func_0210c2f4(blastCenter, actor) < FIELD_EXPLOSION_RADIUS) {
                    destructionRequest = (u32 *)func_0210c594(0x14, data_02155c3c);
                    destructionRequest[0] = *(u16 *)(actor + 0x8e);
                    destructionRequest[1] = *(u16 *)(actor + 0x90);
                    ((u8 *)destructionRequest)[8] = destructionKind;
                    func_021167f0(manager + 0x18, destructionRequest);
                }
            } else if (actorKind == 0x14bf) {
                if (func_0210c2f4(blastCenter, actor) < FIELD_EXPLOSION_RADIUS) {
                    destructionRequest = (u32 *)func_0210c594(0x14, data_02155c3c);
                    destructionRequest[0] = *(u16 *)(actor + 0x8e);
                    destructionRequest[1] = *(u16 *)(actor + 0x90);
                    ((u8 *)destructionRequest)[8] = 4;
                    func_021167f0(manager + 0x18, destructionRequest);
                }
            } else {
                if (func_0210c2f4(blastCenter, actor) < FIELD_EXPLOSION_RADIUS) {
                    u16 effect;

                    relatedObject = (u8 *)func_020f0aa4(*(u16 *)(actor + 0x90));
                    effect = *(u16 *)(*(u8 **)(actor + 0xb0) + 0x28);

                    if (effect != 0) {
                        func_0206e8f0((u8)effect, actor, 2);
                    }

                    func_02047490(actor);

                    if (relatedObject != NULL) {
                        func_020f09d4(relatedObject);
                    }
                }
            }
        } while (destructibleNode != NULL);
    }

    actor = *(u8 **)((u8 *)data_02160204 + 0xe8);

    if (actor != NULL) {
        u32 excludedKind = 0x1ff;
        u32 effect = 0xf;
        u32 mode = 2;

        do {
            nextActor = *(u8 **)(actor + 0x134);

            if (func_0210c2f4(actor, blastCenter) < FIELD_EXPLOSION_RADIUS) {
                u32 actorKind = *(u16 *)(actor + 0x8e);

                if (actorKind > 0x64 && actorKind < 0x2bc && actorKind != excludedKind) {
                    func_0206e8f0(effect, actor, mode);
                    func_02047490(actor);
                }
            }

            actor = nextActor;
        } while (nextActor != NULL);
    }
}

/* Unlink and free all pending field destruction requests. */
void func_0207cbac(void) {
    u8 *manager = *(u8 **)((u8 *)data_021600f0 + 8);
    u8 *request = *(u8 **)(manager + FIELD_DESTRUCTION_LIST);
    if (request == NULL) return;
    while (request != NULL) {
        u8 *next = *(u8 **)(request + FIELD_DESTRUCTION_NEXT);
        linked_list_remove(manager + FIELD_DESTRUCTION_LIST, request);
        if (request != NULL) {
            func_0210c5dc(request);
        }
        request = next;
    }
}

void func_0207cbfc(u32 groupIndex, u32 objectAddress) {
    /* Append an object to the selected field-ability group's intrusive list. */
    u8 *group = *(u8 **)((u8 *)data_021600f0 + groupIndex * 4 + FIELD_OBJECT_GROUP_0);
    func_021167f0(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
}

void func_0207cc20(u32 objectAddress) {
    /* Ask each of the five field-ability managers to remove the object. */
    u8 abilityIndex;
    if (data_021600f0 == NULL) return;
    for (abilityIndex = 0; abilityIndex < 5; abilityIndex++) {
        Fn_0207cc20 removeObject = *(Fn_0207cc20 *)(*(u8 **)((u8 *)data_021600f0 + abilityIndex * 4 + 4) + 0x10);
        removeObject(objectAddress);
    }
}

/* Remove an object from field-ability group zero if it is registered there. */
void func_0207cc6c(u32 objectAddress) {
    u8 *group = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_0);
    u8 *object = *(u8 **)(group + FIELD_OBJECT_GROUP_LIST);
    while (object != NULL) {
        if ((u8 *)objectAddress == object) {
            linked_list_remove(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
            return;
        }
        object = *(u8 **)(object + FIELD_OBJECT_GROUP_0_LINK + INTRUSIVE_LINK_NEXT);
    }
}

/* Remove an object from field-ability group one if it is registered there. */
void func_0207ccb4(s32 objectAddress) {
    u8 *group = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_1);
    u8 *object = *(u8 **)(group + FIELD_OBJECT_GROUP_LIST);
    if (object == NULL) {
        return;
    }
check:
    if ((s32)objectAddress != (s32)object) {
        goto advance;
    }
    linked_list_remove(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
    return;
advance:
    object = *(u8 **)(object + FIELD_OBJECT_GROUP_1_LINK + INTRUSIVE_LINK_NEXT);
    if (object != NULL) {
        goto check;
    }
    return;
}

/* Remove an object from field-ability group two if it is registered there. */
void func_0207ccfc(s32 objectAddress) {
    u8 *group = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_2);
    u8 *object = *(u8 **)(group + FIELD_OBJECT_GROUP_LIST);
    if (object == NULL) {
        return;
    }
check:
    if ((s32)objectAddress != (s32)object) {
        goto advance;
    }
    linked_list_remove(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
    return;
advance:
    object = *(u8 **)(object + FIELD_OBJECT_GROUP_2_LINK + INTRUSIVE_LINK_NEXT);
    if (object != NULL) {
        goto check;
    }
    return;
}

/* Remove an object from field-ability group three if it is registered there. */
void func_0207cd44(s32 objectAddress) {
    u8 *group = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_3);
    u8 *object = *(u8 **)(group + FIELD_OBJECT_GROUP_LIST);
    if (object == NULL) {
        return;
    }
check:
    if ((s32)objectAddress != (s32)object) {
        goto advance;
    }
    linked_list_remove(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
    return;
advance:
    object = *(u8 **)(object + FIELD_OBJECT_GROUP_3_LINK + INTRUSIVE_LINK_NEXT);
    if (object != NULL) {
        goto check;
    }
    return;
}

/* Remove an object from field-ability group four if it is registered there. */
void func_0207cd8c(s32 objectAddress) {
    u8 *group = *(u8 **)((u8 *)data_021600f0 + FIELD_OBJECT_GROUP_4);
    u8 *object = *(u8 **)(group + FIELD_OBJECT_GROUP_LIST);
    if (object == NULL) {
        return;
    }
check:
    if ((s32)objectAddress != (s32)object) {
        goto advance;
    }
    linked_list_remove(group + FIELD_OBJECT_GROUP_LIST, (void *)objectAddress);
    return;
advance:
    object = *(u8 **)(object + FIELD_OBJECT_GROUP_4_LINK + INTRUSIVE_LINK_NEXT);
    if (object != NULL) {
        goto check;
    }
    return;
}

