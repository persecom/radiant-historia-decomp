/* 22 functions from 0x02021C48 to 0x02022A48 (main), found by ds-decomp. */
#include "common.h"
extern u8 **data_02160244;
extern u8 *data_02160a74, *data_02160a6c, *data_02160110, *data_02160090, *data_02160260;
extern void func_020d0a40(s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *func_020c2d80(void);
extern void func_020e26f0(s32, s32, s32);
extern void func_020d91bc(s32);

typedef union {
    u32 w;
    u8 b;
} Byte021f54;

extern u32 data_02160078;
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_02005e80(char *, const char *, ...);
extern const char data_02145fdc[];
extern u32 func_021092d8(char *);
extern u32 func_02092994(u32, u32);
extern void func_02022088(s32, s32, ...);
extern void *func_02021f54(s32);
extern s32 func_02109444(void *);
extern void func_0210c970(void *);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);

void func_02021e78(void) {
    /* Load initial inventory quantities from Prm/Init/item.csv. */
    char filePath[0x14];
    void *readerContext;
    u32 csvReader, itemId, quantity;
    func_02005e80(filePath, data_02145fdc);
    readerContext = func_0210c594(0x60, data_02155c3c);
    csvReader = func_021092d8(filePath);
    *(u32 *)readerContext = csvReader;
    if (csvReader == 0) return;
    do {
        itemId = func_02092994(*(u32 *)readerContext, 0);
        quantity = func_02092994(*(u32 *)readerContext, 0);
        func_02022088(itemId, quantity);
    } while (func_02109444(*(void **)readerContext) != 0);
    func_0210c970(readerContext);
}

/* Return a saved party member's body, or NULL for an invalid member index. */
void *func_02021f10(s32 memberIndex) {
    if (memberIndex == PARTY_SAVE_INVALID_INDEX) goto fail;
    if (memberIndex < 0) goto fail;
    if (memberIndex > PARTY_SAVE_LAST_INDEX) goto fail;
    return (void *)((u8 *)data_02160078 + PARTY_SAVE_BODY_OFFSET + memberIndex * PARTY_SAVE_RECORD_BYTES);
fail:
    return NULL;
}

#pragma optimization_level 0
void *func_02021f54(s32 itemId) {
    /* Locate the persistent inventory entry for an item ID in one of the supported ranges. */
    u8 *entry;
    s32 rangeIndex;
    if (itemId >= 1 && itemId <= SAVED_INVENTORY_ITEMS_LAST_ID)
        entry = (u8 *)data_02160078 + SAVED_INVENTORY_ITEMS + itemId * SAVED_INVENTORY_ITEM_STRIDE;
    else if (itemId >= SAVED_INVENTORY_EQUIPMENT_FIRST_ID && itemId <= SAVED_INVENTORY_EQUIPMENT_LAST_ID) {
        rangeIndex = itemId - SAVED_INVENTORY_EQUIPMENT_FIRST_ID;
        entry = (u8 *)data_02160078 + SAVED_INVENTORY_EQUIPMENT + rangeIndex * SAVED_INVENTORY_ITEM_STRIDE;
    } else if (itemId >= SAVED_INVENTORY_ACCESSORY_FIRST_ID && itemId <= SAVED_INVENTORY_ACCESSORY_LAST_ID) {
        rangeIndex = itemId - SAVED_INVENTORY_ACCESSORY_FIRST_ID;
        entry = (u8 *)data_02160078 + SAVED_INVENTORY_ACCESSORIES + rangeIndex * SAVED_INVENTORY_ACCESSORY_STRIDE;
    } else if (itemId >= SAVED_INVENTORY_SPECIAL_FIRST_ID && itemId <= SAVED_INVENTORY_SPECIAL_LAST_ID) {
        rangeIndex = itemId - SAVED_INVENTORY_SPECIAL_FIRST_ID;
        entry = (u8 *)data_02160078 + SAVED_INVENTORY_SPECIAL_ITEMS + rangeIndex * SAVED_INVENTORY_ACCESSORY_STRIDE;
    } else if (itemId == 0)
        entry = (u8 *)data_02160078 + SAVED_INVENTORY_ITEMS;
    return entry;
}
#pragma optimization_level 4
/* Return the item's saved inventory quantity. */
s32 func_02022068(s32 itemId, ...) {
    return *(u8 *)func_02021f54(((s32 *)&itemId)[0]);
}

#pragma optimization_level 0
/* Set the item's saved quantity, truncating it to one byte. */
void func_02022088(s32 itemId, s32 quantity, ...) {
    *(u8 *)func_02021f54(((s32 *)&itemId)[0]) = ((s32 *)&itemId)[1];
}
/* Add to an item's saved quantity, clamping the result to 0 through 99. */
void func_020220b0(s32 itemId, s32 quantityDelta, ...)
{
    u8 *entry = func_02021f54(((s32 *)&itemId)[0]);
    s32 quantity = entry[0];

    quantity += ((s32 *)&itemId)[1];

    if (quantity > 99) {
        quantity = 99;
    } else if (quantity < 0) {
        quantity = 0;
    }

    entry[0] = quantity & 0xff;
}
#pragma optimization_level 4
/* Apply a signed money change, clamping overflow to the cap and underflow to zero. */
void func_02022100(s32 moneyDelta) {
    u32 *saveData = (u32 *)data_02160078;
    *(u32 *)((u8 *)saveData + SAVED_MONEY_OFFSET) += moneyDelta;
    saveData = (u32 *)data_02160078;
    if (moneyDelta > 0) {
        if (*(u32 *)((u8 *)saveData + SAVED_MONEY_OFFSET) > SAVED_MONEY_MAX) {
            *(u32 *)((u8 *)saveData + SAVED_MONEY_OFFSET) = SAVED_MONEY_MAX;
        }
    } else {
        if (*(u32 *)((u8 *)saveData + SAVED_MONEY_OFFSET) > SAVED_MONEY_MAX) {
            *(u32 *)((u8 *)saveData + SAVED_MONEY_OFFSET) = 0;
        }
    }
}

void *func_0202214c(void) {
    return *(void **)((u8 *)data_02160078 + 0x28);
}

void func_02022160(u32 money) {
    /* Set the saved money balance, clamping it to the game's currency cap. */
    *(u32 *)((u8 *)data_02160078 + SAVED_MONEY_OFFSET) = money;
    if (*(u32 *)((u8 *)data_02160078 + SAVED_MONEY_OFFSET) > SAVED_MONEY_MAX) {
        *(u32 *)((u8 *)data_02160078 + SAVED_MONEY_OFFSET) = SAVED_MONEY_MAX;
    }
}

/* Count surviving combatants and select victory, defeat, or the next battle action. */
void func_0202218c(void) {
 u8 *battleFlow=*data_02160244;
 s32 survivorMode;
 s32 zero=0;
 u8 *actor, *unit;
 s32 partyCount,enemyCount;
 *(s32 *)(data_02160a74+0xc4)=zero;
 if(data_02160a74[0x1c0]&1) *(s32 *)(data_02160a74+0xc4)=1;
 partyCount=0;
 actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_AC);
 while(actor) { unit=*(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET); if(*(s32 *)(unit+4)>=1 && !(*(u32 *)(unit+0x78)&32)) partyCount++; actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_AC); }
 enemyCount=0;
 actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_B8);
 while(actor) {
 if(*(u32 *)(actor+0x80)&0x10000) {enemyCount++; *(u16 *)(data_02160110+0x72)|=0x800;}
 else {unit=*(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET); if(*(s32 *)(unit+0x70)==0 || !(*(u32 *)(unit+0x78)&32)) {if(*(s32 *)(unit+0x70)!=0) enemyCount++; else actor[0xa5]=1;}}
 actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_B8);
 }
 data_02160090[0x7d]=partyCount+enemyCount;
 if(partyCount!=0 && enemyCount!=0) survivorMode=BATTLE_SURVIVORS_BOTH; else if(partyCount==0) survivorMode=BATTLE_SURVIVORS_NO_PARTY; else if(enemyCount==0) survivorMode=BATTLE_SURVIVORS_PARTY_ONLY;
 *(s32 *)(battleFlow+4)=zero;
 switch(survivorMode) {
 case BATTLE_SURVIVORS_PARTY_ONLY: func_020d0a40(11); break;
 case BATTLE_SURVIVORS_NO_PARTY:
 if(*(u32 *)(data_02160260+0x60)&8) return;
 *(u32 *)(data_02160260+0x60)|=8;
 actor=*(u8 **)(data_02160a6c+BATTLE_SCENE_ACTORS_AC);
 while(actor) {unit=*(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET); if(*(s32 *)(unit+4)<=0 && !(*(u32 *)(unit+0x78)&32)) actor_set_anim_state(actor,6,zero); actor=*(u8 **)(actor+BATTLE_ACTOR_NEXT_AC);}
 break;
 case BATTLE_SURVIVORS_BOTH:
 actor=func_020c2d80(); actor=*(u8 **)(actor+4); unit=*(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET);
 if(unit[0]==0) {if(*(s32 *)(data_02160a74+0xc4)==0) {func_020e26f0(7,zero,999);func_020d91bc(3);}func_020d0a40(10);}
 else if(unit[0]==1) func_020d0a40(10);
 break;
 }
}

/* Append a target object and its ID to the battle action target queue. */
void func_020223bc(u8 *actionContext, void *targetObject, u16 targetId) {
    u8 *targetNode = func_0210c594(BATTLE_ACTION_TARGET_NODE_BYTES, data_02155c3c);
    *(u16 *)targetNode = targetId;
    *(void **)(targetNode + BATTLE_ACTION_TARGET_NODE_OBJECT) = targetObject;
    func_021167f0(actionContext + BATTLE_ACTION_TARGET_QUEUE, targetNode);
}

/* Remove and free the action target queue entry at the requested index. */
void func_020223f8(u8 *actionContext, u16 targetIndex) {
    u8 *targetNode = *(u8 **)(actionContext + BATTLE_ACTION_TARGET_QUEUE);
    u16 index = 0;
    while (targetNode != NULL) {
        if (targetIndex == index) {
            break;
        }
        index++;
        targetNode = *(u8 **)(targetNode + BATTLE_ACTION_TARGET_QUEUE_NEXT);
    }
    if (targetNode != NULL) {
        linked_list_remove(actionContext + BATTLE_ACTION_TARGET_QUEUE, targetNode);
        if (targetNode != NULL) {
            func_0210c5dc(targetNode);
        }
    }
}

/* Unlink and free every queued target from the battle action context. */
void func_02022454(u8 *actionContext) {
    void *targetNode;
    while ((targetNode = *(void **)(actionContext + BATTLE_ACTION_TARGET_QUEUE)) != NULL) {
        linked_list_remove(actionContext + BATTLE_ACTION_TARGET_QUEUE, targetNode);
        if (targetNode != NULL) {
            func_0210c5dc(targetNode);
        }
    }
}

/* Return the queued battle action target at an index, or NULL if absent. */
void *func_02022494(u8 *actionContext, u16 targetIndex) {
    u8 *targetNode = *(u8 **)(actionContext + BATTLE_ACTION_TARGET_QUEUE);
    u16 index = 0;
    if (targetNode != NULL) {
        do {
            if (index == targetIndex) {
                return targetNode;
            }
            targetNode = *(u8 **)(targetNode + BATTLE_ACTION_TARGET_QUEUE_NEXT);
            index++;
        } while (targetNode != NULL);
    }
    return NULL;
}

extern void func_021167ac(void *, u32);
void *func_020224cc(void) {
    /* Allocate an empty battle status list with links at byte 0x10 in each entry. */
    u16 *statusList = func_0210c594(BATTLE_STATUS_LIST_BYTES, data_02155c3c);
    func_021167ac((u8 *)statusList + BATTLE_STATUS_LIST_LINKS, BATTLE_STATUS_ENTRY_LINK_OFFSET);
    *statusList = 0;
    return statusList;
}

/* Free every battle status entry, then free its owning list. */
void func_02022508(u8 *statusList) {
    u8 *statusEntry = *(u8 **)(statusList + BATTLE_STATUS_LIST_LINKS);
    while (statusEntry != NULL) {
        linked_list_remove(statusList + BATTLE_STATUS_LIST_LINKS, statusEntry);
        if (statusEntry != NULL) {
            func_0210c5dc(statusEntry);
        }
        statusEntry = *(u8 **)(statusList + BATTLE_STATUS_LIST_LINKS);
    }
    if (statusList != NULL) {
        func_0210c5dc(statusList);
    }
}

void *func_02022558(u8 *statusList, u16 statusId) {
    /* Find the first battle status entry with the requested ID. */
    u8 *statusEntry = *(u8 **)(statusList + BATTLE_STATUS_LIST_LINKS);
    while (statusEntry != NULL) {
        if (*(u16 *)statusEntry == statusId) {
            return statusEntry;
        }
        statusEntry = *(u8 **)(statusEntry + BATTLE_STATUS_ENTRY_NEXT);
    }
    return NULL;
}

void func_02022584(u8 *statusList, u16 statusId, u8 kind, s16 effectArg0, s16 effectArg1, s16 effectArg2, s16 duration) {
    /* Append a battle status entry and initialize its finite or indefinite duration. */
    s8 *entry = func_0210c594(BATTLE_STATUS_ENTRY_SIZE, data_02155c3c);
    *(u16 *)entry = statusId;
    entry[BATTLE_STATUS_ENTRY_KIND] = kind;
    *(s16 *)(entry + BATTLE_STATUS_ENTRY_ARG0) = effectArg0;
    *(s16 *)(entry + BATTLE_STATUS_ENTRY_ARG1) = effectArg1;
    *(s16 *)(entry + BATTLE_STATUS_ENTRY_ARG2) = effectArg2;
    entry[BATTLE_STATUS_ENTRY_DURATION] = 0;
    switch (statusId) {
    case 140: case 141: case 142: case 143: case 144:
    case 145: case 146: case 147: case 148: case 149:
    case 150: case 151: case 152: case 153: case 154:
    case 155: case 156: case 157: case 158:
    case 162: case 163: case 164: case 165:
    case 167: case 168: case 169: case 173: case 174:
        if (duration != BATTLE_STATUS_INDEFINITE_DURATION)
            entry[BATTLE_STATUS_ENTRY_DURATION] = duration;
        else {
            entry[BATTLE_STATUS_ENTRY_DURATION] = BATTLE_STATUS_INDEFINITE_DURATION;
            ((u8 *)entry)[BATTLE_STATUS_ENTRY_FLAGS] |= BATTLE_STATUS_ENTRY_INDEFINITE;
        }
        break;
    case 159: case 160: case 161:
        if (duration != BATTLE_STATUS_INDEFINITE_DURATION)
            entry[BATTLE_STATUS_ENTRY_DURATION] = *(s16 *)(entry + BATTLE_STATUS_ENTRY_ARG2);
        else {
            entry[BATTLE_STATUS_ENTRY_DURATION] = BATTLE_STATUS_INDEFINITE_DURATION;
            ((u8 *)entry)[BATTLE_STATUS_ENTRY_FLAGS] |= BATTLE_STATUS_ENTRY_INDEFINITE;
        }
        break;
    }
    ++*(u16 *)statusList;
    func_021167f0(statusList + BATTLE_STATUS_LIST_LINKS, entry);
}

void func_020226c0(u8 *statusList, void *statusEntry) {
    /* Decrement the status count, unlink the entry, and release its memory. */
    (*(u16 *)statusList)--;
    linked_list_remove(statusList + BATTLE_STATUS_LIST_LINKS, statusEntry);
    if (statusEntry != NULL) {
        func_0210c5dc(statusEntry);
    }
}

extern void func_020305e4(u16 *, s32);
extern void *func_020ddb90(u16);
extern void func_020d2f44(void);
extern void func_020c3020(void *);
extern void func_020c17bc(u8 *, s32, u16, s32, s32);
/* Select the status icon and replace the actor's visible status effect overlay. */
void func_020226ec(u8 *actor, u32 statusFlag) {
    u16 *statusIcons = *(u16 **)(*(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) + BATTLE_UNIT_STATUS_ICONS_OFFSET);
    s32 effectId = 0;

    switch (statusFlag) {
    case 0x1:
        statusIcons[0] = 0;
        statusIcons[1] = 0x53;
        func_020305e4(statusIcons, 0x53);
        effectId = 0xbba;
        break;
    case 0x2:
        statusIcons[0] = 0;
        statusIcons[1] = 0x54;
        func_020305e4(statusIcons, 0x54);
        effectId = 0xbbb;
        break;
    case 0x4:
        statusIcons[0] = 0;
        statusIcons[1] = 0x55;
        func_020305e4(statusIcons, 0x55);
        effectId = 0xbbc;
        break;
    case 0x8:
        statusIcons[0] = 0;
        statusIcons[1] = 0x56;
        func_020305e4(statusIcons, 0x56);
        effectId = 0xbbd;
        break;
    case 0x10:
        statusIcons[0] = 0;
        statusIcons[1] = 0x57;
        func_020305e4(statusIcons, 0x57);
        effectId = 0xbbe;
        break;
    case 0x20:
        statusIcons[0] = 0;
        statusIcons[1] = 0x58;
        func_020305e4(statusIcons, 0x58);
        effectId = 0xbbf;
        break;
    case 0x80:
    case 0x200:
    case 0x800:
    case 0x2000:
    case 0x8000:
    case 0x20000:
    case 0x80000:
    case 0x100000:
    case 0x200000:
    case 0x800000:
    case 0x1000000:
    case 0x2000000:
    case 0x20000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x59;
        func_020305e4(statusIcons, 0x59);
        effectId = 0xbc1;
        break;
    case 0x40:
    case 0x100:
    case 0x400:
    case 0x1000:
    case 0x4000:
    case 0x10000:
    case 0x40000:
    case 0x400000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x5a;
        func_020305e4(statusIcons, 0x5a);
        effectId = 0xbc2;
        break;
    case 0x4000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x5b;
        func_020305e4(statusIcons, 0x5b);
        effectId = 0xbc3;
        break;
    case 0x8000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x5c;
        func_020305e4(statusIcons, 0x5c);
        effectId = 0xbc4;
        break;
    case 0x10000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x5d;
        func_020305e4(statusIcons, 0x5d);
        effectId = 0xbc5;
        break;
    case 0x40000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x59;
        func_020305e4(statusIcons, 0x59);
        effectId = 0xbc1;
        break;
    case 0x80000000:
        statusIcons[0] = 0;
        statusIcons[1] = 0x59;
        func_020305e4(statusIcons, 0x59);
        effectId = 0xbc1;
        break;
    }

    if (effectId != 0) {
        u16 overlayId;
        u8 side = **(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET);
        if (side == 0) {
            overlayId = *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) + BATTLE_STATUS_OVERLAY_ALLY_BASE;
        } else if (side == 1) {
            overlayId = *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET) + BATTLE_STATUS_OVERLAY_ENEMY_BASE;
        }
        {
            void *previousOverlay = func_020ddb90(overlayId);
            if (previousOverlay != 0) {
                func_020d2f44();
                func_020c3020(previousOverlay);
            }
        }
        func_020c17bc(actor, effectId, overlayId, 0, 0);
    }
}

