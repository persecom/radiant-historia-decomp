/* 9 functions from 0x02089BB0 to 0x0208A678 (main), found by ds-decomp. */
#include "common.h"
extern u8 data_021486a4[];
extern u8 data_021486bc[];
extern u8 data_021486d0[];
extern void *func_021092d8(void *);
extern u32 func_02022068(s32);
extern void func_021093f0(void *);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern int func_02089b38(const void *, const void *);
extern void func_02015a3c(void *, u32, u32, int (*)(const void *, const void *));

extern u8 *data_021600b0;
extern u8 *data_0216010c;
extern s32 func_02092ab0();
extern u32 func_02092994(void *, s32);
extern void func_020a3b84(void);
extern void func_020a0da8(void);
extern void func_020a0dc8(void *);
extern void func_0210c5dc(void *);
extern void func_020a9544(void *);
extern void *data_02155c3c;
extern u8 data_021486e4[28];
extern u8 data_02148700[28];
extern u8 data_0214871c[24];
extern void *func_0210c594(s32, void *);
extern void *func_020a94b8(void *);
extern void func_020a994c(void *);
extern void func_02108ffc(void);
extern void func_02013878(void *, s32, u32);
extern u8 data_0214860c[];
extern u8 data_02148628[];
extern u8 data_02148630[];
extern u8 data_02148638[];
extern u8 data_02148650[];
extern u8 data_0214865c[];
extern u8 data_0214866c[];
extern u8 data_02148674[];
extern u8 data_02148680[];
extern u8 data_02148688[];
extern u8 data_02148694[];
extern u8 data_0214869c[];
extern void func_021091b4(void);
s32 func_02089f94(u8 *, s32, s32, u32 *);
void func_0208a168(u8 *, s32, s32, u32 *);
void func_0208a1a0(s32);
/* Rebuild the owned-item list and scrollbar for the selected inventory category. */
void func_02089bb0(s32 category, s32 reloadMessages) {
    u16 itemId;
    void *csv;

    *(u16 *)(data_0216010c + INVENTORY_LIST_COUNT) = 0;
    data_0216010c[INVENTORY_LIST_SELECTION] = 0;
    data_0216010c[INVENTORY_LIST_TOP] = data_0216010c[INVENTORY_LIST_SELECTION];

    if (reloadMessages == 1) {
        void **messageFile = *(void ***)(data_0216010c + 0x48);
        if (messageFile != NULL && *messageFile != NULL) func_020a9544(messageFile);
        messageFile = *(void ***)(data_0216010c + 0x4c);
        if (messageFile != NULL && *messageFile != NULL) func_020a9544(messageFile);
    }

    func_02108ffc();
    func_02013878(data_0216010c + INVENTORY_LIST_ENTRIES, 0, INVENTORY_LIST_BUFFER_SIZE);

    switch (category) {
    case INVENTORY_LIST_ITEMS:
        csv = func_021092d8(data_0214860c);
        for (itemId = 1; itemId < 0x33; itemId++) {
            if (func_02022068(itemId) != 0) {
                u8 *menuState = data_0216010c;
                *(u16 *)(menuState + *(s16 *)(menuState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES) = itemId;
                {
                    u8 *quantityState = data_0216010c;
                    u32 quantity = func_02022068(itemId);
                    *(u8 *)(quantityState + *(s16 *)(quantityState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_QUANTITY) = quantity;
                }
                func_02089f94(data_0216010c + INVENTORY_LIST_ITEM_DATA + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE, itemId, 5, csv);
                (*(s16 *)(data_0216010c + INVENTORY_LIST_COUNT))++;
            }
        }
        if (csv != 0) func_021093b0(csv);
        func_02015a3c(data_0216010c + INVENTORY_LIST_ENTRIES, *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT), INVENTORY_LIST_ENTRY_SIZE, func_02089b38);
        if (reloadMessages == 1) {
            *(void **)(data_0216010c + 0x48) = func_020a94b8(data_02148628);
            *(void **)(data_0216010c + 0x4c) = func_020a94b8(data_02148630);
        }
        break;
    case INVENTORY_LIST_VALUABLES:
        csv = func_021092d8(data_02148638);
        for (itemId = 0xc9; itemId < 0x10f; itemId++) {
            if (func_02022068(itemId) != 0) {
                u8 *menuState = data_0216010c;
                *(u16 *)(menuState + *(s16 *)(menuState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES) = itemId;
                {
                    u8 *quantityState = data_0216010c;
                    u32 quantity = func_02022068(itemId);
                    *(u8 *)(quantityState + *(s16 *)(quantityState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_QUANTITY) = quantity;
                }
                func_0208a168(data_0216010c + INVENTORY_LIST_ITEM_DATA + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE, itemId, 5, csv);
                (*(s16 *)(data_0216010c + INVENTORY_LIST_COUNT))++;
            }
        }
        if (csv != 0) func_021093b0(csv);
        func_02015a3c(data_0216010c + INVENTORY_LIST_ENTRIES, *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT), INVENTORY_LIST_ENTRY_SIZE, func_02089b38);
        if (reloadMessages == 1) {
            *(void **)(data_0216010c + 0x48) = func_020a94b8(data_02148650);
            *(void **)(data_0216010c + 0x4c) = func_020a94b8(data_0214865c);
        }
        break;
    case INVENTORY_LIST_WEAPONS:
        func_0208a1a0(0);
        if (reloadMessages == 1) {
            *(void **)(data_0216010c + 0x48) = func_020a94b8(data_0214866c);
            *(void **)(data_0216010c + 0x4c) = func_020a94b8(data_02148674);
        }
        break;
    case INVENTORY_LIST_ARMOR:
        func_0208a1a0(1);
        if (reloadMessages == 1) {
            *(void **)(data_0216010c + 0x48) = func_020a94b8(data_02148680);
            *(void **)(data_0216010c + 0x4c) = func_020a94b8(data_02148688);
        }
        break;
    case INVENTORY_LIST_ACCESSORIES:
        func_0208a1a0(2);
        if (reloadMessages == 1) {
            *(void **)(data_0216010c + 0x48) = func_020a94b8(data_02148694);
            *(void **)(data_0216010c + 0x4c) = func_020a94b8(data_0214869c);
        }
        break;
    default:
        break;
    }

    if (*(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) <= 6) {
        data_0216010c[INVENTORY_LIST_SCROLL_SIZE] = 0x4e;
    } else {
        data_0216010c[INVENTORY_LIST_SCROLL_SIZE] = 0x1d4 / *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT);
        {
            u8 *menuState = data_0216010c;
            menuState += 0x5000;
            if (menuState[0xd8] < 8) menuState[0xd8] = 8;
        }
    }

    func_02108ffc();
}

s32 func_02089f94(u8 *record, s32 category, s32 itemId, u32 *csv) {
    /* Find the requested category/item row, load its numeric columns, and clear transient fields. */
    s32 foundCategory, foundItemId;
    csv[CSV_CURSOR_WORD]=csv[CSV_BUFFER_WORD];
    foundCategory=func_02092ab0(csv);
    if(foundCategory!=-1) {
    foundItemId=func_02092994(csv,0);
    while(foundItemId!=itemId) {
    func_02109444(csv);
    foundCategory=func_02092ab0(csv,category);
    if(foundCategory==-1) break;
    foundItemId=(u16)func_02092994(csv,0);
}
}
    if(foundCategory!=category || foundItemId!=itemId) return 0;
    func_021091b4();
    *(u8 *)(record+0)=func_02092994(csv,0);
    *(u16 *)(record+2)=func_02092994(csv,0);
    *(u16 *)(record+4)=func_02092994(csv,0);
    *(u8 *)(record+6)=func_02092994(csv,0);
    *(u8 *)(record+7)=func_02092994(csv,0);
    *(u16 *)(record+22)=func_02092994(csv,0);
    *(u16 *)(record+24)=func_02092994(csv,0);
    *(u8 *)(record+26)=func_02092994(csv,0);
    *(u16 *)(record+28)=func_02092994(csv,0);
    *(u8 *)(record+20)=func_02092994(csv,0);
    *(u32 *)(record+8)=func_02092994(csv,0);
    *(u16 *)(record+4)=func_02092994(csv,0);
    *(u16 *)(record+2)=func_02092994(csv,0);
    *(u8 *)(record+30)=func_02092994(csv,0);
    *(u8 *)(record+36)=func_02092994(csv,0);
    *(u16 *)(record+32)=func_02092994(csv,0);
    *(u16 *)(record+34)=func_02092994(csv,0);
    {u32 lastColumn=func_02092994(csv,0); record[INVENTORY_CSV_CATEGORY]=category; *(u16 *)(record+38)=lastColumn;} *(u16 *)(record+INVENTORY_CSV_RESET_HALFWORD)=0; record[INVENTORY_CSV_RESET_BYTE]=0;
}

/* Load a valuable item's first CSV value into its inventory record. */
void func_0208a168(u8 *record, s32 itemId, s32 unusedCategory, u32 *csv) {
    csv[CSV_CURSOR_WORD] = csv[CSV_BUFFER_WORD];
    if (func_02092ab0(csv, itemId) == -1) {
        return;
    }
    *(u16 *)(record + 0x26) = func_02092994(csv, 0);
}

void func_0208a1a0(s32 equipmentCategory) {
    /* Load owned equipment from its category CSV and sort the inventory entries. */
    void *csv;
    if (equipmentCategory == 0) csv = func_021092d8(data_021486a4);
    else if (equipmentCategory == 1) csv = func_021092d8(data_021486bc);
    else csv = func_021092d8(data_021486d0);
    do {
        s16 skippedColumn = 0;
        s16 itemId = (u16)func_02092994(csv, 0);
        if (func_02022068(itemId) >= 1 && itemId > 0) {
            func_021093f0(csv); func_021093f0(csv); func_021093f0(csv);
            func_021093f0(csv); func_021093f0(csv);
            do {
                func_021093f0(csv);
                skippedColumn++;
            } while (skippedColumn < 15);
            *(s16 *)(data_0216010c + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES) = itemId;
            {
                u8 *menuState = data_0216010c;
                u32 quantity = func_02022068(itemId);
                *(u8 *)(menuState + *(s16 *)(menuState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_QUANTITY) = quantity;
            }
            {
                u8 *menuState = data_0216010c;
                u16 sortKey = func_02092994(csv, 0);
                *(u16 *)(menuState + *(s16 *)(menuState + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_SORT_KEY) = sortKey;
            }
            *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) += 1;
        }
    } while (func_02109444(csv) != 0);
    func_021093b0(csv);
    func_02015a3c(data_0216010c + INVENTORY_LIST_ENTRIES, *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT), INVENTORY_LIST_ENTRY_SIZE, func_02089b38);
}

/* Return the first resource of the character's paired equipment-menu portrait. */
s32 func_0208a318(s32 characterId) {
    switch (characterId) {
    case 1: return EQUIPMENT_PORTRAIT_CHARACTER_1;
    case 2: return EQUIPMENT_PORTRAIT_CHARACTER_2;
    case 3: return EQUIPMENT_PORTRAIT_CHARACTER_3;
    case 4: return EQUIPMENT_PORTRAIT_CHARACTER_4;
    case 5: return EQUIPMENT_PORTRAIT_CHARACTER_5;
    case 7: return EQUIPMENT_PORTRAIT_CHARACTER_7;
    case 8: return EQUIPMENT_PORTRAIT_CHARACTER_8;
    default: return 0;
    }
}

void func_020a8810(void *, s32);
void func_020895a0(s32,s32,s32,s32,s32,u16,s32,s32,s32);
void func_0208a3a4(u16 characterId) {
    /* Draw the equipment character's name and advance its ten-frame slide into place. */
    if ((s8)data_0216010c[EQUIPMENT_PORTRAIT_CHARACTER] == -1) {
        func_020a994c(data_0216010c + ENTRY_DETAIL_SUBHEADING_OBJECT + 4); return;
    }
    func_020a8810(*(void **)(data_0216010c + ENTRY_DETAIL_SUBHEADING_OBJECT), ENTRY_DETAIL_PALETTE);
    func_020895a0(EQUIPMENT_NAME_SLOT, *(s16 *)(data_0216010c + EQUIPMENT_NAME_X) << 12, EQUIPMENT_NAME_Y_FX, EQUIPMENT_NAME_DEPTH, EQUIPMENT_NAME_MESSAGE_BANK, (u16)(characterId + 1), 0, 0, 0);
    if (*(s16 *)(data_0216010c + EQUIPMENT_NAME_FLAGS) & EQUIPMENT_NAME_SLIDING) {
        *(s16 *)(data_0216010c + EQUIPMENT_NAME_X) = EQUIPMENT_NAME_START_X + (*(s16 *)(data_0216010c + EQUIPMENT_NAME_SLIDE_TICK) * EQUIPMENT_NAME_SLIDE_DELTA) / EQUIPMENT_NAME_SLIDE_FRAMES;
        *(s16 *)(data_0216010c + EQUIPMENT_NAME_SLIDE_TICK) += 1;
        if (*(s16 *)(data_0216010c + EQUIPMENT_NAME_SLIDE_TICK) > EQUIPMENT_NAME_SLIDE_FRAMES) *(s16 *)(data_0216010c + EQUIPMENT_NAME_FLAGS) &= ~EQUIPMENT_NAME_SLIDING;
    }
}

void func_0208a4ac(void) {
    /* Start the equipment name slide from the right edge of the screen. */
    *(s16 *)(data_0216010c + EQUIPMENT_NAME_X) = 0x100;
    *(s16 *)(data_0216010c + EQUIPMENT_NAME_SLIDE_TICK) = 0;
    *(s16 *)(data_0216010c + EQUIPMENT_NAME_FLAGS) = 0;
    *(s16 *)(data_0216010c + EQUIPMENT_NAME_FLAGS) |= EQUIPMENT_NAME_SLIDING;
}

/* Reload the TimeMove page's title messages and reset its twelve text printers. */
void func_0208a4f8(void) {
    s16 slot;
    data_021600b0 = (u8 *)func_0210c594(0x4a1c, data_02155c3c);
    for (slot = 0; slot < 3; slot++) {
        void **messageFile = *(void ***)(data_0216010c + 0x64 + slot * 4);
        if (messageFile != NULL && *messageFile != NULL) {
            func_020a9544(messageFile);
            *(void **)(data_0216010c + 0x64 + slot * 4) = NULL;
        }
    }
    *(void **)(data_0216010c + 0x64) = func_020a94b8(data_021486e4);
    *(void **)(data_0216010c + 0x68) = func_020a94b8(data_02148700);
    *(void **)(data_0216010c + 0x6c) = func_020a94b8(data_0214871c);
    for (slot = 0; slot < 12; slot++) {
        func_020a994c(data_0216010c + 0x74 + slot * 0x50);
    }
}

void func_0208a5e0(void) {
    /* Release the TimeMove page's transient list, state and message files. */
    s16 messageIndex;
    func_020a3b84();
    func_020a0da8();
    func_020a0dc8(data_021600b0 + TIMEMOVE_TRANSIENT_LIST);
    if (data_021600b0 != NULL) {
        func_0210c5dc(data_021600b0);
    }
    data_021600b0 = NULL;
    data_0216010c[TIMEMOVE_MENU_STATE] = TIMEMOVE_MENU_CLOSED;
    for (messageIndex = 0; messageIndex < TIMEMOVE_MESSAGE_FILE_COUNT; messageIndex++) {
        void **messageFile = *(void ***)(data_0216010c + TIMEMOVE_MESSAGE_FILES + messageIndex * 4);
        if (messageFile != NULL && *messageFile != NULL) {
            func_020a9544(messageFile);
            *(void **)(data_0216010c + TIMEMOVE_MESSAGE_FILES + messageIndex * 4) = NULL;
        }
    }
}

