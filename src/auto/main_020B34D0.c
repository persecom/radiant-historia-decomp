/* 34 functions from 0x020B34D0 to 0x020B44CC (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"
#include "equipment_stats.h"
extern u8 *func_020b3880(void);

extern u8 *func_020b3890(void);
extern u8 *func_020b3fd8(void);
extern void func_020b3a9c();
extern void func_02009008(void *, void *, s32);
extern u8 *func_020b4044(void);
extern u8 data_021601e0;
extern void func_020adfe8(s32, s32);
extern void func_02076380(void *);
extern void func_020ae004(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_020ae3f8(s32, s32, s32, s32, s32, s32);
/* Draw the framed message panel for shop submenu state 4. */
void func_020b34d0(u8 *menuResources) {
    func_020adfe8(SHOP_PANEL_OPAQUE_ALPHA, 0);
    func_02076380(*(void **)(menuResources + SHOP_SUBMENU_PANEL_TEXTURE));
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 0, 0, 8, 0x11, 0x1c, 0x4b, 8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 8, 0, 1, 0x11, 0x24, 0x4b, 0xb8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 0x18, 0, 8, 0x11, 0xdc, 0x4b, 8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_ICON, 0, 0x11, 7, 0xd, 0x24, 0x4e, 7, 0xd);
    func_020ae3f8(SHOP_SUBMENU_PANEL_TEXT_ROW, SHOP_SUBMENU_PANEL_TEXT_PALETTE, SHOP_SUBMENU_PANEL_MESSAGE, 0x30, 0x4e, 0x6c);
    func_020adfe8(SHOP_PANEL_OPAQUE_ALPHA, 0);
}

extern u8 *func_020adda8(void);
extern void func_020b0ca0(void);
extern void func_020b2aac(u8 *);
extern void func_020b33b8(u8 *);
extern void draw_shop_item_panel(u8 *,u32,u32);
extern void func_020b0e08(u8 *,u8 *);
extern void func_020b1254(u8 *);
extern void func_020b1790(u8 *,u32,u32);
extern void func_020b10f0(u8 *,u8 *);
/* Draw the active shop screen and expire its temporary button highlight. */
void func_020b35e8(void) {
 u8 *menuState=func_020b3880();
 u8 *menuResources=func_020adda8();
 func_020b3890();
 switch(*(u32 *)(menuState+SHOP_PHASE)){
 case SHOP_OPEN_MAIN:case SHOP_WAIT_MAIN:case SHOP_MAIN_INPUT:func_020b0e08(menuState,menuResources);func_020b10f0(menuState,menuResources);break;
 case SHOP_WAIT_SUBMENU:case SHOP_SUBMENU_INPUT:
 if(*(u32 *)(menuState+SHOP_MAIN_SELECTED_OPTION)==0){
 switch(menuState[SHOP_SUBMENU_STATE]){
 case 0:break;
 case 1:func_020b0ca0();draw_shop_item_panel(menuResources,*(u32 *)(menuState+SHOP_MAIN_SELECTED_OPTION),menuState[SHOP_SUBMENU_STATE]);break;
 case 2:func_020b0ca0();func_020b2aac(menuResources);draw_shop_item_panel(menuResources,*(u32 *)(menuState+SHOP_MAIN_SELECTED_OPTION),menuState[SHOP_SUBMENU_STATE]);break;
 case 3:func_020b0ca0();func_020b33b8(menuResources);break;
 case 4:func_020b0ca0();func_020b34d0(menuResources);break;
 }
 }else {
 switch(menuState[SHOP_SUBMENU_STATE]){
 case 0:break;
 case 1:
 func_020b0ca0();
 draw_shop_item_panel(menuResources,*(u32 *)(menuState+SHOP_MAIN_SELECTED_OPTION),menuState[SHOP_SUBMENU_STATE]);break;
 }
 }
 func_020b0e08(menuState,menuResources);func_020b1254(menuResources);
 func_020b1790(menuResources,*(u32 *)(menuState+SHOP_MAIN_SELECTED_OPTION),menuState[SHOP_LIST_DISPLAY_MODE]);break;
 case SHOP_FADE_OUT:
 drawMainMenu:func_020b0e08(menuState,menuResources);func_020b10f0(menuState,menuResources);break;
 case SHOP_COMPLETE:break;
 }
 if(*(s32 *)(menuResources+SHOP_HIGHLIGHT_CURRENT)!=*(s32 *)(menuResources+SHOP_HIGHLIGHT_PREVIOUS)){
 *(s32 *)(menuResources+SHOP_HIGHLIGHT_PREVIOUS)=*(s32 *)(menuResources+SHOP_HIGHLIGHT_CURRENT);*(s32 *)(menuResources+SHOP_HIGHLIGHT_TIMER)=SHOP_HIGHLIGHT_TICKS;
 }
 if(*(s32 *)(menuResources+SHOP_HIGHLIGHT_TIMER)!=0)--*(s32 *)(menuResources+SHOP_HIGHLIGHT_TIMER);
 else {*(s32 *)(menuResources+SHOP_HIGHLIGHT_TIMER)=0;*(s32 *)(menuResources+SHOP_HIGHLIGHT_PREVIOUS)=-1;*(s32 *)(menuResources+SHOP_HIGHLIGHT_CURRENT)=-1;}
}

void func_020b3744(u8 arg0) {
    data_021601e0 = arg0;
}

u8 func_020b3754(void) {
    return data_021601e0;
}

void func_020b3764(void) {
    data_021601e0 = 0;
}

extern u32 data_02162870,data_02162884,data_02162814;
extern u8 *data_02160204;
extern u16 data_021626a8;
extern void func_020b4564(void);
extern void func_020addb8(void);
extern void func_020b3cfc(void);
extern void func_020b3fec(void);
extern void func_020bc794(void);
extern void func_020bcf78(s32);
extern void func_020bd250(void);
extern void func_020a2dd0(void);
extern void func_020a2e8c(void);
extern void func_020b3dd0(u8);
extern void func_02108ffc(void);
extern void func_0210968c(s32,s32,s32);
extern void func_02109790(s32);
extern void func_0210dc88(void);
extern void func_020b45b0(void);
/* Initialize shop resources, run its frame loop through completion, then fade out and release them. */
s32 func_020b3778(void) {
    data_02162870 = 1;
    func_020b4564();
    func_020addb8();
    func_020b3cfc();
    func_020b3fec();
    func_020bc794();
    func_020bcf78(127);
    func_020bd250();
    func_020a2dd0();
    func_020a2e8c();
    func_020b3dd0(func_020b3754());
    func_02108ffc();
    func_0210968c(SHOP_BOTH_SCREENS, 0, SHOP_FADE_IN_FRAMES);
    func_02109790(SHOP_BOTH_SCREENS);
    for (;;) {
        if (*(u32 *)(*((u8 **)&data_021601e0 + 1) + SHOP_FINISHED) == 1) break;
        if (data_021626a8 & SHOP_SELECT_BUTTON) data_02160204[SHOP_SHARED_TOGGLE] ^= 1;
        func_0210dc88();
    }
    data_02162870 = 1;
    data_02162884 = 0;
    data_02162814 = 0;
    func_0210968c(SHOP_BOTH_SCREENS, SHOP_BLACK_BRIGHTNESS, SHOP_FADE_OUT_FRAMES);
    func_02109790(SHOP_BOTH_SCREENS);
    func_020b3764();
    func_020b45b0();
    func_0210dc88();
    func_02108ffc();
    return SHOP_SESSION_RETURN;
}

extern u8 *func_02021f10(u8);
u8 *func_020b3880(void) {
    return ((u8 **)&data_021601e0)[1];
}

u8 *func_020b3890(void) {
    return func_020b3880() + 0x708;
}

u8 *func_020b38a4(s32 arg0) {
    return func_02021f10((func_020b3890() + arg0)[0x25c]);
}

/* Refresh equipment bonuses and copy the selected character into both shop comparison snapshots. */
void func_020b38c0(s32 partyIndex) {
    u8 *snapshots = func_020b3890();
    u8 *characterData = func_020b38a4(partyIndex);
    func_020b3a9c();
    func_02009008(characterData, snapshots, SHOP_PREVIEW_CHARACTER_BYTES);
    func_02009008(characterData, snapshots + SHOP_PREVIEW_CHARACTER_BYTES, SHOP_PREVIEW_CHARACTER_BYTES);
}

u8 *func_020b3908(void) {
    return func_020b3890();
}

u8 *func_020b3914(void) {
    return func_020b3890() + 0x128;
}

void func_020b3924(void) {
    /* Apply the matching character's equipment preview and clamp HP/MP to its new totals. */
    u8 *preview = func_020b3890();
    s32 characterIndex;
    for (characterIndex = 0; characterIndex < *(s32 *)(preview + SHOP_PREVIEW_CHARACTER_COUNT); characterIndex++) {
        u8 *character = func_020b38a4((u8)characterIndex);
        if (character[SHOP_PREVIEW_CHARACTER_ID] == func_020b3908()[SHOP_PREVIEW_CHARACTER_ID]) {
            void *backup = func_020b3914();
            func_02009008(backup, func_020b3908(), SHOP_PREVIEW_CHARACTER_BYTES);
            func_02009008(func_020b3908(), character, SHOP_PREVIEW_CHARACTER_BYTES);
            func_020b3a9c(character);
            if (*(u16 *)(character + SHOP_PREVIEW_CURRENT_HP) > *(u16 *)(character + SHOP_PREVIEW_BASE_HP) + *(s16 *)(character + SHOP_PREVIEW_HP_BONUS)) {
                *(u16 *)(character + SHOP_PREVIEW_CURRENT_HP) = *(u16 *)(character + SHOP_PREVIEW_BASE_HP) + *(s16 *)(character + SHOP_PREVIEW_HP_BONUS);
            }
            if (*(u16 *)(character + SHOP_PREVIEW_CURRENT_MP) > *(u16 *)(character + SHOP_PREVIEW_BASE_MP) + *(s16 *)(character + SHOP_PREVIEW_MP_BONUS)) {
                *(u16 *)(character + SHOP_PREVIEW_CURRENT_MP) = *(u16 *)(character + SHOP_PREVIEW_BASE_MP) + *(s16 *)(character + SHOP_PREVIEW_MP_BONUS);
            }
            func_02009008(character, func_020b3908(), SHOP_PREVIEW_CHARACTER_BYTES);
            return;
        }
    }
}

/* Return the equipped item ID for a slot, or zero for an invalid slot. */
u16 func_020b39f4(u8 *character, u32 slot) {
    u16 itemId = 0;
    if (slot < EQUIPMENT_SLOT_COUNT) {
        if (slot == EQUIPMENT_SLOT_WEAPON) {
            itemId = *(u16 *)(character + SHOP_PREVIEW_WEAPON_ID);
        } else if (slot == EQUIPMENT_SLOT_ARMOR) {
            itemId = *(u16 *)(character + SHOP_PREVIEW_ARMOR_ID);
        } else {
            itemId = *(u16 *)(character + SHOP_PREVIEW_ACCESSORY_IDS + (slot - EQUIPMENT_SLOT_ACCESSORY_FIRST) * 2);
        }
    }
    return itemId;
}

s32 func_020b3a28(void)
{
    /* Allow the selected buy item for categories 0/1, or category 2 in submenu state 2. */
    int requiredSubmenu;
    u8 *menuState = func_020b3880();
    u8 *itemList = func_020b3fd8();
    if ((((*(s32 *)(menuState + SHOP_MAIN_SELECTED_OPTION) == 0) &&
          (*(u32 *)(itemList + SHOP_LIST_CATEGORY_FILTER) <= 2))) &&
        (*(u16 *)(func_020b4044() + SHOP_ITEM_ID) != 0))
    {
        requiredSubmenu = 2;
        if (*(s32 *)(itemList + SHOP_LIST_CATEGORY_FILTER) != 2)
        {
            return 1;
        }
        if (*(u8 *)(menuState + SHOP_SUBMENU_STATE) == requiredSubmenu)
        {
            return 1;
        }
    }
    return 0;
}

/* Recalculate eight equipment bonuses from the weapon, armor and three accessory slots. */
void func_020b3a9c(u8 *characterData) {
    ((CharacterEquipmentBonuses *)characterData)->hpBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_HP] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_HP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_HP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_HP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_HP];
    ((CharacterEquipmentBonuses *)characterData)->mpBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_MP] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_MP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_MP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_MP] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_MP];
    ((CharacterEquipmentBonuses *)characterData)->attackBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_ATTACK] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_ATTACK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_ATTACK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_ATTACK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_ATTACK];
    ((CharacterEquipmentBonuses *)characterData)->magicBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_MAGIC] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_MAGIC] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_MAGIC] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_MAGIC] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_MAGIC];
    ((CharacterEquipmentBonuses *)characterData)->defenseBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_DEFENSE];
    ((CharacterEquipmentBonuses *)characterData)->magicDefenseBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_MAGIC_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_MAGIC_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_MAGIC_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_MAGIC_DEFENSE] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_MAGIC_DEFENSE];
    ((CharacterEquipmentBonuses *)characterData)->speedBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_SPEED] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_SPEED] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_SPEED] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_SPEED] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_SPEED];
    ((CharacterEquipmentBonuses *)characterData)->luckBonus =
        ((CharacterEquipmentBonuses *)characterData)->weapon.value[EQUIPMENT_BONUS_LUCK] +
        ((CharacterEquipmentBonuses *)characterData)->armor.value[EQUIPMENT_BONUS_LUCK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory1.value[EQUIPMENT_BONUS_LUCK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory2.value[EQUIPMENT_BONUS_LUCK] +
        ((CharacterEquipmentBonuses *)characterData)->accessory3.value[EQUIPMENT_BONUS_LUCK];
}

extern s32 func_020b3f14(u32);
extern s32 func_020b3ef4(s32);
extern u8 *func_020bd058(u32);
s32 func_020b3be8(u32 itemId, u32 accessorySlot) {
    /* Copy the selected character and preview compatible equipment with recalculated bonuses. */
    u8 *preview;
    s32 result = SHOP_PREVIEW_NOT_EQUIPMENT;
    preview = func_020b3914();
    s32 equipmentKind = func_020b3f14(itemId);
    func_02009008(func_020b3908(), preview, SHOP_PREVIEW_CHARACTER_BYTES);
    if (equipmentKind != -1 && func_020b3ef4(itemId)) {
        u8 *item;
        result = SHOP_PREVIEW_INCOMPATIBLE;
        item = func_020bd058(itemId);
        u8 *selection = func_020b3890();
        u8 *characterIds = func_020b3890();
        if (item[SHOP_EQUIPMENT_CHARACTER_MASK] & (1 << ((u8 *)(*(u32 *)(selection + SHOP_PREVIEW_CHARACTER_INDEX) + (u32)characterIds))[SHOP_PREVIEW_CHARACTER_IDS])) {
            if (equipmentKind == EQUIPMENT_KIND_WEAPON) {
                u8 *equipment = func_020bd058(itemId);
                *(u16 *)(preview + SHOP_PREVIEW_WEAPON_ID) = itemId;
                func_02009008(equipment + SHOP_EQUIPMENT_BONUSES, preview + SHOP_PREVIEW_WEAPON_BONUSES, SHOP_EQUIPMENT_BONUS_BYTES);
            } else if (equipmentKind == EQUIPMENT_KIND_ARMOR) {
                u8 *equipment = func_020bd058(itemId);
                *(u16 *)(preview + SHOP_PREVIEW_ARMOR_ID) = itemId;
                func_02009008(equipment + SHOP_EQUIPMENT_BONUSES, preview + SHOP_PREVIEW_ARMOR_BONUSES, SHOP_EQUIPMENT_BONUS_BYTES);
            } else if (equipmentKind == EQUIPMENT_KIND_ACCESSORY && accessorySlot <= 2) {
                u8 *equipment = func_020bd058(itemId);
                *(u16 *)(preview + SHOP_PREVIEW_ACCESSORY_IDS + accessorySlot * 2) = itemId;
                func_02009008(equipment + SHOP_EQUIPMENT_BONUSES, preview + SHOP_PREVIEW_ACCESSORY_BONUSES + accessorySlot * SHOP_EQUIPMENT_BONUS_BYTES, SHOP_EQUIPMENT_BONUS_BYTES);
            }
            func_020b3a9c(preview);
            result = SHOP_PREVIEW_COMPATIBLE;
        }
    }
    return result;
}

/* Build the shop preview's active-character list and initialize the first comparison. */
void func_020b3cfc(void) {
    s32 characterCount = 0;
    u8 *preview = func_020b3890();
    func_02008f74(preview, 0, SHOP_PREVIEW_STATE_BYTES);
    {
        u8 partySlot;
        for (partySlot = 0; partySlot < SHOP_PREVIEW_PARTY_SLOT_COUNT; partySlot++) {
            u8 *partyEntry = func_020bd438(partySlot);
            if (partyEntry != NULL && (*(u16 *)partyEntry & 1) != 0) {
                if (func_02021f10(partyEntry[2]) != NULL) {
                    preview[SHOP_PREVIEW_CHARACTER_IDS + characterCount] = partyEntry[2];
                    characterCount++;
                }
            }
        }
    }
    *(u32 *)(preview + SHOP_PREVIEW_CHARACTER_COUNT) = characterCount;
    *(u32 *)(preview + SHOP_PREVIEW_CHARACTER_INDEX) = 0;
    *(u32 *)(preview + SHOP_PREVIEW_PARTY_STATE) = (u32)func_0202214c();
    func_020b38c0(*(u32 *)(preview + SHOP_PREVIEW_CHARACTER_INDEX) & 0xff);
}

/* Enable character comparison for buying in list display modes outside category 3. */
s32 func_020b3d88(void) {
    s32 comparisonEnabled = 0;
    u8 *menuState = func_020b3880();
    func_020b3890();
    u8 *stock = func_020b3fd8();
    if (*(u32 *)(menuState + SHOP_MAIN_SELECTED_OPTION) == 0) {
        if (*(u8 *)(menuState + SHOP_LIST_DISPLAY_MODE) != 0) {
            if (*(u32 *)(stock + SHOP_LIST_CATEGORY_FILTER) != 3) {
                comparisonEnabled = 1;
            }
        }
    }
    return comparisonEnabled;
}

extern char data_02150c9c[];
extern char data_02150cb4[];
extern u8 *func_020b3880(void);
extern void *func_021092d8(const char *);
extern u32 func_020f685c(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern void func_02005e80(char *, const char *, ...);
void func_020b3dd0(u8 shopId) {
    /* Load the shop's display mode and available stock IDs from its CSV tables. */
    char csvPath[SHOP_STOCK_PATH_SIZE];
    u8 *stock;
    s32 itemCount = 0;
    u8 *menuState = func_020b3880();
    void *csv;
    u16 itemId;
    u8 *itemInfo;

    stock = func_020b3fd8();
    csv = func_021092d8(data_02150c9c);
    do {
        u8 rowShopId = func_020f685c(csv, 0);
        if (rowShopId == shopId) {
            menuState[SHOP_LIST_DISPLAY_MODE] = (u8)func_020f685c(csv, 0);
            menuState[SHOP_STOCK_SHOP_ID] = shopId;
            break;
        }
    } while (func_02109444(csv) != 0);
    if (csv != NULL) {
        func_021093b0(csv);
    }

    func_02005e80(csvPath, data_02150cb4, shopId);
    csv = func_021092d8(csvPath);
    do {
        itemId = (u16)func_020f685c(csv, 0);
        if (itemId != 0) {
            itemInfo = func_020bd058(itemId);
            if (itemInfo != NULL && itemInfo[SHOP_STOCK_ITEM_AVAILABILITY] == SHOP_STOCK_ITEM_AVAILABLE) {
                *(u16 *)(stock + SHOP_STOCK_ITEM_IDS + itemCount * 2) = itemId;
                itemCount++;
            }
        }
    } while (func_02109444(csv) != 0);
    *(s32 *)(stock + SHOP_STOCK_COUNT) = itemCount;
    if (csv != NULL) {
        func_021093b0(csv);
    }
}

/* Return whether the item belongs to a weapon, armor or accessory category. */
s32 func_020b3ef4(s32 itemId) {
    s32 isEquipment = 0;
    if ((u32)(func_020b3f14(itemId) - EQUIPMENT_KIND_WEAPON) <= EQUIPMENT_KIND_ACCESSORY - EQUIPMENT_KIND_WEAPON) {
        isEquipment = 1;
    }
    return isEquipment;
}

s32 func_020b3f14(u32 itemId) {
    /* Classify a shop item by its ID range, rejecting unused gaps. */
    s32 itemKind = SHOP_ITEM_KIND_INVALID;
    if (itemId != 0 && itemId < SHOP_ITEM_ID_LIMIT) {
        if (itemId >= SHOP_CONSUMABLE_FIRST && itemId < SHOP_CONSUMABLE_END) {
            itemKind = SHOP_ITEM_KIND_CONSUMABLE;
        } else if (itemId >= SHOP_OTHER_FIRST && itemId < SHOP_OTHER_END) {
            itemKind = SHOP_ITEM_KIND_OTHER;
        } else if (itemId >= SHOP_WEAPON_FIRST && itemId < SHOP_WEAPON_END) {
            itemKind = EQUIPMENT_KIND_WEAPON;
        } else if (itemId >= SHOP_ARMOR_FIRST && itemId < SHOP_ARMOR_END) {
            itemKind = EQUIPMENT_KIND_ARMOR;
        } else if (itemId >= SHOP_ACCESSORY_FIRST && itemId < SHOP_ACCESSORY_END) {
            itemKind = EQUIPMENT_KIND_ACCESSORY;
        }
    }
    return itemKind;
}

/* Select the half-open shop category range from its endpoint mask bits. */
void func_020b3fb4(u32 categoryMask, s32 *categoryEnd, s32 *categoryStart) {
    if (categoryMask & SHOP_CATEGORY_FIRST_ENABLED) {
        *categoryStart = SHOP_CATEGORY_FIRST;
    } else {
        *categoryStart = SHOP_CATEGORY_LAST;
    }
    if (categoryMask & SHOP_CATEGORY_LAST_ENABLED) {
        *categoryEnd = SHOP_CATEGORY_RANGE_END;
    } else {
        *categoryEnd = SHOP_CATEGORY_LAST;
    }
}


extern void func_02009008(void *, void *, s32);
extern u8 *func_020b4044(void);
