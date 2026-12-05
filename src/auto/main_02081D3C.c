/* 9 functions from 0x02081D3C to 0x02082C70 (main), found by ds-decomp. */
#include "common.h"
void func_02082958(void);
void func_02082584(void);
extern u32 data_02162858;
extern u32 data_02162854;

typedef struct Block_02081f08 {
    u32 w0, w1, w2, w3;
} Block_02081f08;

typedef struct Data_02081f08 {
    Block_02081f08 b[6];
    u32 last;
} Data_02081f08;

extern u8 data_02148538[];
extern u8 data_02148570[], data_0214857c[];
void func_02081f08(u32 *,s32);
void func_0210d27c(s32);
void *func_020a94b8(void *);
void func_020a994c(void *);
extern u32 data_02162870;
extern u8 *data_0216010c;
extern u8 *data_02160204;
extern void func_0210968c(u32, u32, u32);
extern void func_02109790(u32);

void func_02081d3c(void) {
    /* Open target selection for an HP/MP recovery item, selecting the whole party when required. */
    Data_02081f08 selectedItem, copiedItem;
    u8 *pageState=*(u8 **)(data_0216010c+MAIN_MENU_PAGE_STATE);
    void **namePanel;
    if(pageState[2]!=0) return;
    if(*(s16 *)(data_0216010c+INVENTORY_LIST_COUNT)==0) return;
    func_02081f08((u32 *)&copiedItem,data_0216010c[INVENTORY_LIST_TOP]);
    selectedItem=copiedItem;
    if(*(s16 *)((u8 *)&selectedItem+8)!=INVENTORY_HEAL_HP && *(s16 *)((u8 *)&selectedItem+8)!=INVENTORY_HEAL_MP) {
        func_0210d27c(7);
        return;
    }
    data_0216010c[0x50de]=0;
    if(((u8 *)&selectedItem)[10]==INVENTORY_HEAL_PARTY) *(s8 *)(data_0216010c+0x50de)=-1;
    else data_0216010c[0x50de]=0;
    pageState[0]=2;
    namePanel=*(void ***)(data_0216010c+0x58);
    if(namePanel!=NULL && *namePanel!=NULL) func_020a9544(namePanel);
    *(void **)(data_0216010c+0x58)=func_020a94b8(data_02148538);
    func_0210d27c(11);
    func_020a994c(data_0216010c+0x2a4);
    *(s16 *)(data_0216010c+0x5382)|=4;
}

/* Release the inventory page state and text resources and clear their active printers. */
void func_02081e78(void) {
    u8 **menuForPage = &data_0216010c;
    u16 resourceIndex;
    u8 **menuForText;
    void *nullResource;
    if (*(void **)(*menuForPage + MAIN_MENU_PAGE_STATE) != NULL) {
        func_0210c5dc(*(void **)(*menuForPage + MAIN_MENU_PAGE_STATE));
        *(void **)(*menuForPage + MAIN_MENU_PAGE_STATE) = 0;
    }
    menuForText = &data_0216010c;
    resourceIndex = 0;
    *(void **)(*menuForText + MAIN_MENU_PAGE_STATE) = resourceIndex;
    (*menuForText)[MAIN_MENU_PAGE] = resourceIndex;
    func_02089a98();
    nullResource = resourceIndex;
    for (; resourceIndex < 2; resourceIndex++) {
        void **resource = *(void ***)(*menuForText + 0x48 + resourceIndex * 4);
        if (resource != NULL && *resource != NULL) {
            func_020a9544(resource);
            *(void **)(*menuForText + 0x48 + resourceIndex * 4) = nullResource;
        }
    }
}

/* Copy one complete inventory list record to the caller's buffer. */
void func_02081f08(u32 *destination, s32 itemIndex) {
    InventoryRecordCopy *sourceRecord = (InventoryRecordCopy *)(data_0216010c + itemIndex * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES);
    InventoryRecordCopy *destinationRecord = (InventoryRecordCopy *)destination;
    *destinationRecord = *sourceRecord;
}

extern const u16 data_02140c50[];
extern const u16 data_02140c5e[];
s32 func_02085110(u8);
u8 *func_02021f10(s32);
void func_02022088(u16, u8);
void func_02089bb0(s32, s32);
s32 func_02082328(s32);
/* Restore HP or MP to the selected target or party and consume one item if effective. */
s32 func_02081f4c(s32 itemIndex) {
    u8 *menuState = ((struct InventoryHealingMenu *)data_0216010c)->state;
    s32 allFull = 1;

    if (((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].effect == INVENTORY_HEAL_HP) {
        if (((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].target == INVENTORY_HEAL_PARTY) {
            s16 partyIndex;
            for (partyIndex = 0; partyIndex < ((struct InventoryHealingMenu *)data_0216010c)->partyCount; partyIndex++) {
                struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110((u8)partyIndex));
                if (character->hp != character->maxHp + character->bonusHp) {
                    allFull = 0;
                }
            }
            if (allFull == 1) {
                return 0;
            }
            for (partyIndex = 0; partyIndex < ((struct InventoryHealingMenu *)data_0216010c)->partyCount; partyIndex++) {
                struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110((u8)partyIndex));
                character->hp += data_02140c50[((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].recoveryIndex - 1];
                if (character->hp > character->maxHp + character->bonusHp) {
                    character->hp = character->maxHp + character->bonusHp;
                }
            }
        } else {
            struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110(((struct InventoryHealingMenu *)data_0216010c)->targetIndex));
            if (character->hp == character->maxHp + character->bonusHp) {
                return 0;
            }
            character->hp += data_02140c50[((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].recoveryIndex - 1];
            if (character->hp > character->maxHp + character->bonusHp) {
                character->hp = character->maxHp + character->bonusHp;
            }
        }
    } else if (((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].effect == INVENTORY_HEAL_MP) {
        if (((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].target == INVENTORY_HEAL_PARTY) {
            s16 partyIndex;
            for (partyIndex = 0; partyIndex < ((struct InventoryHealingMenu *)data_0216010c)->partyCount; partyIndex++) {
                struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110((u8)partyIndex));
                if (character->mp != character->maxMp + character->bonusMp) {
                    allFull = 0;
                }
            }
            if (allFull == 1) {
                return 0;
            }
            for (partyIndex = 0; partyIndex < ((struct InventoryHealingMenu *)data_0216010c)->partyCount; partyIndex++) {
                struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110((u8)partyIndex));
                character->mp += data_02140c5e[((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].recoveryIndex - 1];
                if (character->mp > character->maxMp + character->bonusMp) {
                    character->mp = character->maxMp + character->bonusMp;
                }
            }
        } else {
            struct InventoryHealingCharacter *character = (struct InventoryHealingCharacter *)func_02021f10(func_02085110(((struct InventoryHealingMenu *)data_0216010c)->targetIndex));
            if (character->mp == character->maxMp + character->bonusMp) {
                return 0;
            }
            character->mp += data_02140c5e[((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].recoveryIndex - 1];
            if (character->mp > character->maxMp + character->bonusMp) {
                character->mp = character->maxMp + character->bonusMp;
            }
        }
    } else {
        return 0;
    }

    func_0210d27c(0x10);
    if (((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].count == 1) {
        func_02022088(((struct InventoryHealingMenu *)data_0216010c)->items[itemIndex].id, 0);
        func_02089bb0(0, 1);
        menuState[0x36] = 1;
    } else {
        s32 entryOffset;
        menuState[0x36] = menuState[0];
        entryOffset = itemIndex * 0x64;
        ((u8 *)((u32)data_0216010c + 0x5572))[entryOffset]--;
        func_02022088(*(u16 *)((u32)data_0216010c + entryOffset + 0x5570), *(u8 *)((u32)data_0216010c + entryOffset + 0x5572));
        if (func_02082328(((struct InventoryHealingMenu *)data_0216010c)->selectedItem) == 1) {
            ((struct InventoryHealingMenu *)data_0216010c)->flags |= 1;
        } else {
            ((struct InventoryHealingMenu *)data_0216010c)->flags &= ~1;
        }
    }
    return 1;
}

extern s32 func_02085110(u8);
extern u8 *func_02021f10(s32);
/* Allow a healing item when at least one selected character is below the affected stat's maximum. */
s32 func_02082328(s32 itemIndex) {
    u8 item[0x64];
    s32 zero = 0;
    s16 partySlot;
    s32 allFull = 1;
    u8 *character;
    s16 effectKind;

    func_02081f08((u32 *)item, (u8)itemIndex);
    effectKind = *(s16 *)(item + 8);
    if (effectKind == INVENTORY_HEAL_HP) {
        if (item[0xa] == INVENTORY_HEAL_PARTY) {
            for (partySlot = 0; partySlot < data_0216010c[0x614]; partySlot++) {
                character = func_02021f10(func_02085110((u8)partySlot));
                if (*(u16 *)(character + PARTY_CURRENT_HP) != *(u16 *)(character + PARTY_MAX_HP) + *(s16 *)(character + PARTY_BONUS_HP)) {
                    allFull = zero;
                }
            }
            if (allFull == 1) {
                return 0;
            } else {
                return 1;
            }
        }
        character = func_02021f10(func_02085110(data_0216010c[0x50de]));
        if (*(u16 *)(character + PARTY_CURRENT_HP) == *(u16 *)(character + PARTY_MAX_HP) + *(s16 *)(character + PARTY_BONUS_HP)) {
            allFull = zero;
        }
        return allFull;
    }
    if (effectKind == INVENTORY_HEAL_MP) {
        if (item[0xa] == INVENTORY_HEAL_PARTY) {
            for (partySlot = 0; partySlot < data_0216010c[0x614]; partySlot++) {
                character = func_02021f10(func_02085110((u8)partySlot));
                if (*(u16 *)(character + PARTY_CURRENT_MP) != *(u16 *)(character + PARTY_MAX_MP) + *(s16 *)(character + PARTY_BONUS_MP)) {
                    allFull = zero;
                }
            }
            if (allFull == 1) {
                return 0;
            } else {
                return 1;
            }
        }
        character = func_02021f10(func_02085110(data_0216010c[0x50de]));
        if (*(u16 *)(character + PARTY_CURRENT_MP) == *(u16 *)(character + PARTY_MAX_MP) + *(s16 *)(character + PARTY_BONUS_MP)) {
            allFull = zero;
        }
        return allFull;
    }
    return zero;
}

u16 func_020824e0(void) {
    /* Run the inventory menu through fade-in, exit selection, fade-out and cleanup. */
    data_02162870 = 1;
    func_02082584();
    data_02162870 = 0;
    func_0210968c(INVENTORY_MENU_DISPLAY_MASK, INVENTORY_MENU_BRIGHTNESS_NORMAL, INVENTORY_MENU_FADE_FRAMES);
    func_02109790(INVENTORY_MENU_DISPLAY_MASK);
    for (;;) {
        if (*(u8 *)(data_0216010c + INVENTORY_MENU_EXIT_REGION + INVENTORY_MENU_EXIT_FLAG) != 0) {
            break;
        }
        func_0210dc88();
    }
    data_02162870 = 1;
    func_0210968c(INVENTORY_MENU_DISPLAY_MASK, INVENTORY_MENU_BRIGHTNESS_BLACK, INVENTORY_MENU_FADE_FRAMES);
    func_02109790(INVENTORY_MENU_DISPLAY_MASK);
    func_02082958();
    func_0210dc88();
    return *(u16 *)(data_02160204 + INVENTORY_MENU_RETURN_REGION + INVENTORY_MENU_RETURN_VALUE);
}

extern u32 data_02155c3c;
extern s32 data_02162868;
extern u8 data_02148540[];
extern u8 data_02148548[];
extern u8 data_02148554[];
extern u8 *data_02160200;
extern const char data_02148560[];
extern void func_020a2c20(void);
extern void func_021070c4(void);
extern u8 *func_0210c594(u32, u32);
extern void func_0210f6d4(void);
extern void func_02089550(void);
extern void func_02089578(void);
extern void func_02082b34(void);
extern void func_0210d9e4(void *);
extern void func_02083078(void);
extern void func_0210db70(void *);
extern void func_02083580(void);
extern void func_0210dbd0(void *);
extern void func_02108ffc(void);
extern void func_020a31c8(s32);
extern void func_020a2dd0(void);
extern void func_020a2e8c(void);
extern void func_021167ac(void *, s32);
extern void func_02084d70(void);
extern void func_02084828(void);
extern void func_02088e90(void);
extern void func_020eb180(s32, s32);
extern void func_020ec12c(void);
extern void *func_020a8604(s32, s32);
extern void *func_020a84b8(s32, s32);
extern void func_020a8810(void *, s32);
extern void func_020a9830(void *, void *, s32, s32, s32, s32);
extern void func_020a9610(void *, void *, s32, void *, s32, s32);
extern void func_02005e80(char *, const char *, s32);
extern void func_020220b0(s32, s32);
/* Allocate the camp inventory menu, register its tasks, and load party, item, and text resources. */
void func_02082584(void)
{
    s16 index;
    char messageName[0x20];

    func_020a2c20();
    func_021070c4();
    data_0216010c = func_0210c594(INVENTORY_MENU_STATE_SIZE, data_02155c3c);
    func_0210f6d4();
    data_02162858 = (u32)func_02089550;
    data_02162854 = (u32)func_02089578;
    *(void (**)(void))(data_0216010c + 0) = func_02082b34;
    *(s32 *)(data_0216010c + 4) = 0x3f3;
    func_0210d9e4(data_0216010c);
    *(void (**)(void))(data_0216010c + 0x14) = func_02083078;
    *(s32 *)(data_0216010c + 0x18) = 0x3e8;
    func_0210db70(data_0216010c + 0x14);
    *(void (**)(void))(data_0216010c + 0x28) = func_02083580;
    *(s32 *)(data_0216010c + 0x2c) = 0x3e8;
    func_0210dbd0(data_0216010c + 0x28);
    func_02108ffc();
    func_020a31c8(4);
    func_020a2dd0();
    func_020a2e8c();
    func_021167ac(data_0216010c + 0x5f0, 0x2c);
    func_021167ac(data_0216010c + 0x5fc, 0x2c);
    func_021167ac(data_0216010c + 0x608, 8);
    func_02084d70();
    func_02108ffc();
    func_02084828();
    func_02088e90();
    func_020eb180(3, 1);
    func_020ec12c();
    data_02162868 = 1;
    data_0216010c[0x3f] = 0;
    *(void **)(data_0216010c + 0x48) = func_020a94b8(data_02148540);
    *(void **)(data_0216010c + 0x68) = func_020a94b8(data_02148548);
    *(void **)(data_0216010c + 0x6c) = func_020a94b8(data_02148554);

    for (index = 0; index < INVENTORY_MENU_TEXT_SLOTS; index++) {
        if (index < 8) {
            *(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE) = func_020a8604(4, 1);
        } else if (index == 8) {
            *(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE) = func_020a84b8(5, 3);
        } else if (index == 10) {
            *(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE) = func_020a84b8(5, 3);
        } else {
            *(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE) = func_020a84b8(4, 2);
        }
        func_020a8810(*(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE), 0x16);
        func_020a9830(data_0216010c + INVENTORY_MENU_TEXT_ANIMATIONS + index * INVENTORY_MENU_TEXT_STRIDE, data_0216010c + INVENTORY_MENU_TEXT_RUNS + index * INVENTORY_MENU_TEXT_STRIDE, 0xf0, 0x10, 0, 0);
        func_020a9610(data_0216010c + INVENTORY_MENU_TEXT_RUNS + index * INVENTORY_MENU_TEXT_STRIDE, *(void **)(data_0216010c + 0x48), 1, *(void **)(data_0216010c + INVENTORY_MENU_TEXT_OBJECTS + index * INVENTORY_MENU_TEXT_STRIDE), 0, 0);
    }

    for (index = 0; index < 0x20; index++) {
        if (*(u32 *)(data_02160200 + 0x1c) & (1 << index)) {
            break;
        }
    }
    if (index == 0x20) {
        index = 0;
    }
    func_02005e80(messageName, data_02148560, index + 1);
    *(void **)(data_0216010c + 0x60) = func_020a94b8(messageName);

    if (*(u32 *)(data_02160200 + 0x160) & 0x200) {
        for (index = 1; index < 0x33; index++) {
            func_020220b0(index, 1);
        }
        for (index = 0xc9; index < 0x10f; index++) {
            func_020220b0(index, 1);
        }
        for (index = 0x12d; index < 0x1a9; index++) {
            func_020220b0(index, 1);
        }
        for (index = 0x208; index < 0x26c; index++) {
            func_020220b0(index, 1);
        }
        for (index = 0x2bd; index < 0x31e; index++) {
            func_020220b0(index, 1);
        }
    }
}

extern void linked_list_remove(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a957c(void *);
extern void func_020a3b84(void);
extern void func_02107104(void);
extern void func_020a2e24(void);
extern void func_020ec218(void);
extern void func_020eb344(s32, s32);
extern void func_0210e290(s32);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210f138(void);
extern u32 data_02162858;
extern u32 data_02162854;
void func_02082958(void) {
    /* Destroy menu lists, text resources, graphics systems, and scheduled tasks. */
    u8 *node;
    u8 *next;
    u8 resourceIndex;

    node = *(u8 **)(data_0216010c + MENU_OWNED_LIST_5F0);
    while (node != NULL) {
        next = *(u8 **)(node + MENU_OWNED_NODE_NEXT_30);
        linked_list_remove(data_0216010c + MENU_OWNED_LIST_5F0, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
        node = next;
    }

    {
        u8 *secondNext;
        u8 *secondNode = *(u8 **)(data_0216010c + MENU_OWNED_LIST_5FC);
        while (secondNode != NULL) {
            secondNext = *(u8 **)(secondNode + MENU_OWNED_NODE_NEXT_30);
            linked_list_remove(data_0216010c + MENU_OWNED_LIST_5FC, secondNode);
            if (secondNode != NULL) {
                func_0210c5dc(secondNode);
            }
            secondNode = secondNext;
        }
    }

    node = *(u8 **)(data_0216010c + MENU_OWNED_LIST_608);
    while (node != NULL) {
        next = *(u8 **)(node + MENU_OWNED_NODE_NEXT_0C);
        linked_list_remove(data_0216010c + MENU_OWNED_LIST_608, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
        node = next;
    }

    for (resourceIndex = 0; resourceIndex < MENU_OWNED_TEXT_COUNT; resourceIndex++) {
        func_020a994c(data_0216010c + MENU_OWNED_TEXT_PRINTERS + resourceIndex * MENU_OWNED_TEXT_STRIDE);
        func_020a98a0(data_0216010c + MENU_OWNED_TEXT_PRINTERS + resourceIndex * MENU_OWNED_TEXT_STRIDE);
        {
            u8 *widget = *(u8 **)(data_0216010c + resourceIndex * MENU_OWNED_TEXT_STRIDE + MENU_OWNED_TEXT_WIDGETS);
            ((void (*)(void *))(*(void **)(widget + MENU_OWNED_WIDGET_DESTROY)))(widget);
        }
    }

    for (resourceIndex = 0; resourceIndex < MENU_OWNED_MESSAGE_COUNT; resourceIndex++) {
        if (*(void **)(data_0216010c + resourceIndex * 4 + MENU_OWNED_MESSAGES) != NULL) {
            func_020a957c(data_0216010c + MENU_OWNED_MESSAGES + resourceIndex * 4);
        }
    }

    func_020a3b84();
    func_02107104();
    func_020a2e24();
    func_020ec218();
    func_020eb344(3, 1);
    func_0210e290(0);
    data_02162858 = 0;
    data_02162854 = 0;
    if (data_0216010c != NULL) {
        func_0210da14(data_0216010c);
        func_0210dba0(data_0216010c + MENU_OWNED_UPDATE_TASK);
        func_0210dbe8(data_0216010c + MENU_OWNED_RENDER_TASK);
        if (data_0216010c != NULL) {
            func_0210c5dc(data_0216010c);
            data_0216010c = NULL;
        }
    }
    func_0210f138();
}

void func_02082b34(void) {
    /* Dispatch camp-menu pages and rebuild the shared help panels and sprite lists on return. */
    u8 **menu=&data_0216010c;
    s32 spriteLinkOffset;
    switch((*menu)[MAIN_MENU_PAGE]) {
    case 0: if((*menu)[MAIN_MENU_CATEGORY_INPUT_DISABLED] != 1) func_02082c70(); break;
    case 1: func_02080db8(); break;
    case 3: func_02085f44(); break;
    case 2: func_0207d3cc(); break;
    case 4: func_02085234(); break;
    case 5: func_02087e84(); break;
    case 6: func_0208a678(); break;
    case 7: case 8: case 9: (*menu)[MAIN_MENU_PAGE]++; break;
    case 10:
        *(void **)(*menu+MAIN_MENU_HELP_PANEL)=func_020a94b8(data_02148570);
        *(void **)(*menu+MAIN_MENU_EXTENDED_HELP_PANEL)=func_020a94b8(data_0214857c);
        (*menu)[MAIN_MENU_PAGE]++; break;
    case 11:
        func_020a31c8(4);
        spriteLinkOffset=MAIN_MENU_SPRITE_LINK_OFFSET;
        func_021167ac(*menu+MENU_OWNED_LIST_5F0,spriteLinkOffset);
        func_021167ac(*menu+MENU_OWNED_LIST_5FC,spriteLinkOffset);
        (*menu)[MAIN_MENU_PAGE]++; break;
    case 12: func_02084828(); (*menu)[MAIN_MENU_PAGE]=0; break;
    }
}

