/* 10 functions from 0x02046E30 to 0x0204798C (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_ai.h"
extern u8 *data_02160204;
extern void *data_02155c3c;
extern void func_02108ffc(void);
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, u32);
extern void func_02047278(u8 *);

typedef struct Obj_02046e30 {
    u8 pad_00[0xb4];
    u8 unk_b4;
    u8 pad_b5[3];
    void *unk_b8;
    u8 pad_bc[0x48];
    u8 unk_104;
    u8 pad_105[3];
    void *unk_108;
} Obj_02046e30;

typedef struct Mgr_02046e30 {
    u8 pad_00[0xa0];
    u8 unk_a0;
} Mgr_02046e30;

extern Mgr_02046e30 *gFieldMgr;

void func_021167f0(void **, void *);
void linked_list_remove(void **, void *);
void func_0210c5dc(void *);
void *func_020eca60(void);
void func_020ecd10(void *, u32, void *);
void func_020ecac8(void *, u32);
s32 func_020ed2d0(void *, u8, s32);

void func_02047490(void *);
void func_020ecaa4(void *);
void func_0210da14(void *);
void func_0210db10(void *);
void func_02046e30(void) {
    /* Remove transient actors, release actor models and nested lists, and unlink field tasks. */
    void *nestedListEntry;
    void *nullPointer=NULL;
    u8 *actorOrChildList;
    u8 *previousOrChild;
    actorOrChildList = *(u8 **)(data_02160204+FIELD_STATE_ACTORS);
    while(actorOrChildList) {
        if(*(u16 *)(actorOrChildList+FIELD_ACTOR_ID)>FIELD_ACTOR_TRANSIENT_ID_BASE && *(u16 *)(actorOrChildList+FIELD_ACTOR_ID)<=FIELD_ACTOR_TRANSIENT_ID_LAST) {
            previousOrChild=*(u8 **)(actorOrChildList+FIELD_ACTOR_PREVIOUS);
            func_02047490(actorOrChildList);
            actorOrChildList=previousOrChild;
        }
        else if(*(void **)(actorOrChildList+FIELD_ACTOR_MODEL_RESOURCE)) {
            func_020ecaa4(*(void **)(actorOrChildList+FIELD_ACTOR_MODEL_RESOURCE));
            *(void **)(actorOrChildList+FIELD_ACTOR_MODEL_RESOURCE)=NULL;
        }
        actorOrChildList=*(u8 **)(actorOrChildList+FIELD_ACTOR_NEXT);
    }
    while(*(void **)((u8 *)gFieldMgr+FIELD_MANAGER_NESTED_LISTS)) {
        nestedListEntry=*(void **)((u8 *)gFieldMgr+FIELD_MANAGER_NESTED_LISTS);
        linked_list_remove((void **)((u8 *)gFieldMgr+FIELD_MANAGER_NESTED_LISTS),nestedListEntry);
        actorOrChildList=*(u8 **)nestedListEntry;
        if(actorOrChildList) {
            while((previousOrChild=*(u8 **)actorOrChildList)!=NULL) {
                linked_list_remove((void **)actorOrChildList,previousOrChild);
                if(previousOrChild) func_0210c5dc(previousOrChild);
            }
        }
        if(*(void **)nestedListEntry) {
            func_0210c5dc(*(void **)nestedListEntry);
            *(void **)nestedListEntry=nullPointer;
        }
        if(nestedListEntry) func_0210c5dc(nestedListEntry);
    }
    while(*(void **)((u8 *)gFieldMgr+FIELD_MANAGER_LIST_B8)) {
        void *relatedEntry=*(void **)((u8 *)gFieldMgr+FIELD_MANAGER_LIST_B8);
        linked_list_remove((void **)((u8 *)gFieldMgr+FIELD_MANAGER_LIST_B8),relatedEntry);
        if(relatedEntry) func_0210c5dc(relatedEntry);
    }
    func_0210da14(gFieldMgr);
    func_0210db10((u8 *)gFieldMgr+FIELD_MANAGER_SECOND_TASK);
}

/* Allocate a field actor, load its model resources, and register its list links. */
void *func_02046f90(u16 modelId, u16 instanceId) {
    u32 resourceFlags = 2;
    void *modelResource = NULL;
    u8 *actor;

    func_02108ffc();
    if (modelId > 0 && modelId < 700) {
        modelResource = func_020eca60();
        func_020ecd10(modelResource, modelId, (u8 *)gFieldMgr + 0xa0);
        resourceFlags |= 1;
    } else if (modelId > 5000 && modelId < 6000) {
        modelResource = func_020eca60();
        func_020ecac8(modelResource, modelId);
    } else if (modelId > 1000 && modelId < 5000 && modelId != 2000) {
        modelResource = func_020eca60();
        func_020ecd10(modelResource, modelId, (u8 *)gFieldMgr + 0xa0);
        resourceFlags |= 1;
    }
    func_02108ffc();
    actor = (u8 *)func_0210c594(FIELD_ACTOR_SIZE, data_02155c3c);
    func_02108ffc();

    if (modelId > 0 && modelId < 700) {
        func_021167f0((void **)((u8 *)gFieldMgr + 0x40), actor);
        func_021167f0((void **)((u8 *)gFieldMgr + 0x64), actor);
    } else if (modelId > 5000 && modelId < 6000) {
        if (modelId > 5500) {
            func_021167f0((void **)((u8 *)gFieldMgr + 0x4c), actor);
        } else {
            func_021167f0((void **)((u8 *)gFieldMgr + 0x70), actor);
        }
        func_021167f0((void **)((u8 *)gFieldMgr + 0x64), actor);
    } else if (modelId > 1000 && modelId < 5000 && modelId != 2000) {
        func_021167f0((void **)((u8 *)gFieldMgr + 0x40), actor);
        func_021167f0((void **)((u8 *)gFieldMgr + 0x64), actor);
    } else if (modelId == 2000) {
        func_021167f0((void **)((u8 *)gFieldMgr + 0x40), actor);
        resourceFlags = 0x400;
    } else if (modelId > 10000 && modelId < 11009) {
        func_021167f0((void **)((u8 *)gFieldMgr + 0x70), actor);
        resourceFlags = 0;
    }

    if (instanceId > 4000 && instanceId < 5000) {
        func_021167f0((void **)((u8 *)gFieldMgr + 0xd0), actor);
    }
    func_021167f0((void **)(data_02160204 + 0xe8), actor);

    *(u16 *)(actor + FIELD_ACTOR_MODEL_ID) = modelId;
    *(u32 *)(actor + FIELD_ACTOR_RESOURCE_FLAGS) = resourceFlags;
    *(void **)(actor + FIELD_ACTOR_MODEL_RESOURCE) = modelResource;
    actor[0x104] = 0xe7;
    *(u16 *)(actor + FIELD_ACTOR_ID) = instanceId;
    *(u32 *)(actor + 0x64) = 0;
    *(u32 *)(actor + 0xc8) = 0;
    *(u32 *)(actor + 0x118) = 0;
    *(u16 *)(actor + 0xcc) = 0;
    *(u32 *)(actor + FIELD_ACTOR_FLAGS) |= 1;
    *(u32 *)(actor + FIELD_ACTOR_BEHAVIOR_STATE) = 0;
    func_021167ac(actor + FIELD_ACTOR_CHILD_LIST, FIELD_ACTOR_CHILD_LINK);
    func_02047278(actor);
    return actor;
}

/* Allocate and load the actor's model resource according to its model-ID range. */
void func_020471b8(Obj_02046e30 *actor, u32 modelId) {
    if (modelId == FIELD_MODEL_RESOURCELESS) {
        return;
    }
    if (modelId != 0 && modelId < FIELD_MODEL_STANDARD_END) {
        void *modelResource = func_020eca60();
        func_020ecd10(modelResource, modelId, &gFieldMgr->unk_a0);
        actor->unk_108 = modelResource;
    } else if (modelId > FIELD_MODEL_SPECIAL_BASE && modelId < FIELD_MODEL_SPECIAL_END) {
        void *modelResource = func_020eca60();
        func_020ecac8(modelResource, modelId);
        actor->unk_108 = modelResource;
    } else if (modelId > FIELD_MODEL_EXTENDED_BASE && modelId < FIELD_MODEL_SPECIAL_BASE && modelId != FIELD_MODEL_RESOURCELESS) {
        void *modelResource = func_020eca60();
        func_020ecd10(modelResource, modelId, &gFieldMgr->unk_a0);
        actor->unk_108 = modelResource;
    }
}

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_02108ffc(void);
extern void *func_0210957c(s32);
extern s32 func_020f685c(void *, s32);
extern void func_0207cbfc(s32, void *);
extern void func_0205440c(void *, s32);
extern s32 func_02109444(void *);
/* Allocate actor behavior state and initialize it from the model's configuration row. */
void func_02047278(u8 *actor) {
    s32 zero = 0;
    u8 *behaviorState = (u8 *)func_0210c594(0x58, data_02155c3c);
    void *configReader;
    s32 index;

    func_02108ffc();
    for (index = zero; index < 10; index++) {
        *(u16 *)(behaviorState + 0xe + index * 2) = zero;
    }
    behaviorState[0x24] = zero;
    *(u8 **)(behaviorState + 0x2c) = actor;

    configReader = func_0210957c(1);
    if (configReader != NULL) {
        do {
            if (*(u16 *)(actor + FIELD_ACTOR_MODEL_ID) == func_020f685c(configReader, zero)) {
                s32 value = func_020f685c(configReader, zero);
                if (value != 0) {
                    *(s32 *)(behaviorState + 0) = value << 12;
                }
                value = func_020f685c(configReader, 0);
                if (value != 0) {
                    actor[0x9d] = value;
                }
                {
                    s32 behavior = func_020f685c(configReader, zero);
                    if (behavior != 0) {
                        func_0207cbfc(zero, behaviorState);
                        behaviorState[0x25] = behavior;
                    }
                }
                if (func_020f685c(configReader, 0) != 0) {
                    behaviorState[0x26] |= 1;
                    func_0207cbfc(1, behaviorState);
                }
                if (func_020f685c(configReader, zero) != 0) {
                    func_0205440c(actor, zero);
                    func_0207cbfc(3, behaviorState);
                }
                if (func_020f685c(configReader, 0) != 0) {
                    behaviorState[0x26] |= 0x40;
                    func_0207cbfc(4, behaviorState);
                }
                break;
            }
        } while (func_02109444(configReader) != 0);
    }

    if ((behaviorState[0x26] & 1) || (behaviorState[0x26] & 2)) {
        switch (*(u16 *)(actor + FIELD_ACTOR_MODEL_ID)) {
        case 0x148d:
        case 0x2712:
        case 0x2713:
        case 0x2714:
        case 0x2727:
        case 0x2728:
            *(u16 *)(behaviorState + 0x28) = 0xf;
            break;
        case 0x141f:
        case 0x1483:
        case 0x271c:
            *(u16 *)(behaviorState + 0x28) = 0xd;
            break;
        }
    }
    *(u8 **)(actor + FIELD_ACTOR_BEHAVIOR_STATE) = behaviorState;
}

/* Unlink a field actor from its manager lists and release its scripts, attachments, and owned storage. */
void func_02047490(void *actorObject) {
    extern void func_02047778(Obj_02046e30 *);
    extern void func_020ecaa4(void *);
    extern void *func_02044180(u16);
    extern void *func_020ea0b8(u16);
    extern void func_020ea164(void *);
    extern void func_0207cc20(u32);
    extern BOOL func_020f5364(void *, void *);
    extern u8 *data_02160a80;
    extern void *data_021600b8;
    u8 *actor = actorObject;
    void *nullPointer = NULL;
    u32 actorId;
    u32 eventTypeBase = 5000;
    u8 *relatedNode;
    u8 *pendingNode;

    if (actor == NULL) return;
    if (*(void **)(actor + 0x108) != NULL) {
        func_020ecaa4(*(void **)(actor + 0x108));
        *(void **)(actor + 0x108) = nullPointer;
    }
    actorId = *(u16 *)(actor + 0x8e);
    if (actorId != 0 && actorId < 700) {
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x40), actor);
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x64), actor);
    } else if (actorId > eventTypeBase && actorId < eventTypeBase + 1000) {
        if (actorId > eventTypeBase + 500) {
            linked_list_remove((void **)((u8 *)gFieldMgr + 0x4c), actor);
        } else {
            linked_list_remove((void **)((u8 *)gFieldMgr + 0x70), actor);
        }
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x64), actor);
        if (*(u16 *)(actor + 0x8e) == 5081) {
            relatedNode = func_02044180(*(u16 *)(*(u8 **)(actor + FIELD_ACTOR_AI) + 4));
            if (relatedNode != NULL) {
                linked_list_remove((void **)((u8 *)gFieldMgr + 0xb8), relatedNode);
                if (relatedNode != NULL) func_0210c5dc(relatedNode);
            }
        }
    } else if (actorId > 1000 && actorId < eventTypeBase && actorId != 2000) {
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x40), actor);
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x64), actor);
    } else if (actorId == 2000) {
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x40), actor);
    } else if (actorId > 10000 && actorId < 11009) {
        linked_list_remove((void **)((u8 *)gFieldMgr + 0x70), actor);
    }
    actorId = *(u16 *)(actor + FIELD_ACTOR_ID);
    if (actorId > 4000 && actorId < eventTypeBase) {
        linked_list_remove((void **)((u8 *)gFieldMgr + 0xd0), actor);
    }
    linked_list_remove((void **)(data_02160204 + 0xe8), actor);
    if (*(u8 **)(actor + FIELD_ACTOR_AI) != NULL && (pendingNode = *(u8 **)(*(u8 **)(actor + FIELD_ACTOR_AI) + 0x30)) != NULL) {
        do {
            relatedNode = *(u8 **)(pendingNode + 0x14);
            linked_list_remove((void **)(*(u8 **)(actor + FIELD_ACTOR_AI) + 0x30), pendingNode);
            if (pendingNode != NULL) func_0210c5dc(pendingNode);
            pendingNode = relatedNode;
        } while (relatedNode != NULL);
    }
    if (*(u16 *)(actor + 0x8e) != 2000) {
        relatedNode = func_020ea0b8((u16)(*(u16 *)(actor + FIELD_ACTOR_ID) + 0xb9 + 0xb00));
        if (relatedNode != NULL) {
            linked_list_remove((void **)(data_02160a80 + 0x3c), relatedNode);
            linked_list_remove((void **)(data_02160a80 + 0x48), relatedNode);
            func_020ea164((void **)relatedNode);
        }
    }
    if (*(u32 *)(actor + 0x80) & 1) {
        if (*(void **)(actor + 0x118) != NULL) {
            func_0210c5dc(*(void **)(actor + 0x118));
            *(void **)(actor + 0x118) = nullPointer;
        }
        if (*(void **)(actor + 0x128) != NULL) {
            func_0210c5dc(*(void **)(actor + 0x128));
            *(void **)(actor + 0x128) = nullPointer;
        }
    }
    if (*(void **)(actor + 0xb0) != NULL) {
        func_0207cc20((u32)*(void **)(actor + 0xb0));
        if (*(void **)(actor + 0xb0) != NULL) {
            func_0210c5dc(*(void **)(actor + 0xb0));
            *(void **)(actor + 0xb0) = nullPointer;
        }
    }
    if (*(void **)(actor + 0xc4) != NULL) {
        func_020f5364(data_021600b8, *(void **)(actor + 0xc4));
    }
    if (*(void **)(actor + FIELD_ACTOR_AI) != NULL) {
        func_0210c5dc(*(void **)(actor + FIELD_ACTOR_AI));
        *(void **)(actor + FIELD_ACTOR_AI) = nullPointer;
    }
    func_02047778((Obj_02046e30 *)actor);
    if (actor != NULL) func_0210c5dc(actor);
}

/* Free the actor's child entries and reset its child count. */
void func_02047778(Obj_02046e30 *actor) {
    while (actor->unk_b8 != NULL) {
        void *child = actor->unk_b8;
        linked_list_remove(&actor->unk_b8, child);
        if (child != NULL) {
            func_0210c5dc(child);
        }
    }
    actor->unk_b4 = 0;
}

void func_020477c0(Obj_02046e30 *obj, void *arg1) {
    obj->unk_b4++;
    func_021167f0(&obj->unk_b8, arg1);
}

/* Start a different sprite action and remember it only when the controller accepts it. */
void func_020477dc(Obj_02046e30 *actor, u8 actionIndex, s32 updateMode) {
    void *spriteLink = actor->unk_108;
    if (spriteLink == NULL || actor->unk_104 == actionIndex) {
        return;
    }
    if (updateMode == 0) {
        updateMode = 1;
    }
    if (updateMode != 0 && func_020ed2d0(spriteLink, actionIndex, updateMode) != 0) {
        actor->unk_104 = actionIndex;
    }
}

extern u8 *data_02160204;
void *func_02047820(u16 actorId) {
    /* Find a field actor by its identifier. */
    u8 *actor = *(u8 **)(data_02160204 + FIELD_STATE_ACTORS);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_ACTOR_ID) == actorId) {
            return actor;
        }
        actor = *(u8 **)(actor + FIELD_ACTOR_NEXT);
    }
    return NULL;
}

/* Find an object by ID in the field-manager list selected by its type range. */
void *func_0204785c(u32 objectType, u32 objectId) {
    u8 *object = NULL;
    if (objectType != 0 && objectType < 700) object = *(u8 **)((u8 *)gFieldMgr + FIELD_MANAGER_LIST_40);
    else if (objectType > 5000 && objectType < 6000) {
        if (objectType > 5500) object = *(u8 **)((u8 *)gFieldMgr + FIELD_MANAGER_LIST_4C);
        else object = *(u8 **)((u8 *)gFieldMgr + FIELD_MANAGER_LIST_70);
    } else if (objectType > 1000 && objectType < 5000) object = *(u8 **)((u8 *)gFieldMgr + FIELD_MANAGER_LIST_40);
    else if (objectType > 10000 && objectType < 11000) object = *(u8 **)((u8 *)gFieldMgr + FIELD_MANAGER_LIST_70);
    while (object) {
        if (*(u16 *)(object + FIELD_ACTOR_ID) == objectId) return object;
        if (objectType != 0 && objectType < 700) object = *(u8 **)(object + 0x13c);
        else if (objectType > 5000 && objectType < 6000) {
            if (objectType > 5500) object = *(u8 **)(object + 0x14c);
            else object = *(u8 **)(object + 0x17c);
        } else if (objectType > 1000 && objectType < 5000) object = *(u8 **)(object + 0x13c);
        else if (objectType > 10000 && objectType < 11000) object = *(u8 **)(object + 0x17c);
    }
    return NULL;
}

