/* 14 functions from 0x020BC394 to 0x020BD38C (main), found by ds-decomp. */
#include "common.h"
#include "item_lookup.h"
#include "field_save_snapshot.h"
extern char data_02151064[], data_0215107c[];
extern void *func_021092d8(void *);
extern s32 func_020f685c(void *, s32);
extern s32 func_021093f0(void *);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);

typedef struct UnkStruct_02160134 {
    void *unk00;
    void *unk04;
} UnkStruct_02160134;


extern UnkStruct_02160134 data_021601f8;
extern void func_0210c5dc(void *);
extern u8 *data_02160078;
extern u32 data_02155c3c;
extern u8 data_021510fc[];
extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, u32);
extern void func_021091b4(void);
extern void *func_02109b14(void *, void *);
/* Load weapon and armor CSV bonuses into equipped party slots and add them to the effective stats. */
void func_020bc394(void) {
    void *equipmentCsv=0;
    s16 tableKind;
    s32 equipmentId;
    s16 hpBonus,mpBonus,attackBonus,magicBonus,defenseBonus,magicDefenseBonus,speedBonus;
    s16 partySlot;
    s16 luckBonus;
    for(tableKind=0;tableKind<2;tableKind++){
        if(tableKind==EQUIPMENT_TABLE_WEAPON)equipmentCsv=func_021092d8(data_02151064);
        else if(tableKind==EQUIPMENT_TABLE_ARMOR)equipmentCsv=func_021092d8(data_0215107c);
        do {
            equipmentId=(u16)func_020f685c(equipmentCsv,0);
            func_021093f0(equipmentCsv);
            func_021093f0(equipmentCsv);
            func_021093f0(equipmentCsv);
            func_021093f0(equipmentCsv);
            func_021093f0(equipmentCsv);
            hpBonus=(s16)func_020f685c(equipmentCsv,0);
            mpBonus=(s16)func_020f685c(equipmentCsv,0);
            attackBonus=(s16)func_020f685c(equipmentCsv,0);
            magicBonus=(s16)func_020f685c(equipmentCsv,0);
            defenseBonus=(s16)func_020f685c(equipmentCsv,0);
            magicDefenseBonus=(s16)func_020f685c(equipmentCsv,0);
            speedBonus=(s16)func_020f685c(equipmentCsv,0);
            luckBonus=(s16)func_020f685c(equipmentCsv,0);
            for(partySlot=0;partySlot<PARTY_EQUIPMENT_SLOT_COUNT;partySlot++){
                if(tableKind==EQUIPMENT_TABLE_WEAPON){
                    if(equipmentId==*(u16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_WEAPON_ID_OFFSET)){
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_WEAPON_BONUS_OFFSET)=hpBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+182)=mpBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+184)=attackBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+186)=magicBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+188)=defenseBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+190)=magicDefenseBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+192)=speedBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+194)=luckBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+92)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_WEAPON_BONUS_OFFSET);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+94)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+182);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+96)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+184);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+100)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+186);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+98)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+188);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+102)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+190);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+104)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+192);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+106)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+194);
                    }
                }
                else if(tableKind==EQUIPMENT_TABLE_ARMOR){
                    if(equipmentId==*(u16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_ARMOR_ID_OFFSET)){
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_ARMOR_BONUS_OFFSET)=hpBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+216)=mpBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+218)=attackBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+220)=magicBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+222)=defenseBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+224)=magicDefenseBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+226)=speedBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+228)=luckBonus;
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+92)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+PARTY_ARMOR_BONUS_OFFSET);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+94)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+216);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+96)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+218);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+100)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+220);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+98)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+222);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+102)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+224);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+104)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+226);
                        *(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+106)+=*(s16 *)(data_02160078+partySlot*PARTY_EQUIPMENT_SLOT_STRIDE+228);
                    }
                }
            }
        }
        while(func_02109444(equipmentCsv));
        func_021093b0(equipmentCsv);
    }
}

/* Allocate the item database and initialize its master list and seven category lists. */
void func_020bc794(void) {
    data_021601f8.unk00 = func_0210c594(ITEM_DATABASE_ALLOCATION_SIZE, data_02155c3c);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_DATABASE_ALL_ITEMS, ITEM_DATABASE_ALL_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_001_051, ITEM_DATABASE_FIRST_CATEGORY_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_101_200, ITEM_DATABASE_EQUIPMENT_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_201_271, ITEM_DATABASE_COMPACT_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_301_425, ITEM_DATABASE_EQUIPMENT_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_520_620, ITEM_DATABASE_EQUIPMENT_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_701_798, ITEM_DATABASE_EQUIPMENT_LINK);
    func_021167ac((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_801_900, ITEM_DATABASE_COMPACT_LINK);
    func_021091b4();
}

extern void linked_list_remove(void *, void *);
/* Unlink and free every loaded item record, then release the item list manager. */
void func_020bc844(void) {
    u8 *item;
    u8 *nextItem;

    if (data_021601f8.unk00 == NULL) {
        return;
    }
    item = *(u8 **)((u8 *)data_021601f8.unk00 + 4);
    while (item != NULL) {
        nextItem = *(u8 **)(item + 0x10);
        switch (item[ITEM_RECORD_CATEGORY]) {
        case ITEM_CATEGORY_IDS_001_051:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_001_051, item);
            break;
        case ITEM_CATEGORY_IDS_101_200:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_101_200, item);
            break;
        case ITEM_CATEGORY_IDS_201_271:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_201_271, item);
            break;
        case ITEM_CATEGORY_IDS_301_425:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_301_425, item);
            break;
        case ITEM_CATEGORY_IDS_520_620:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_520_620, item);
            break;
        case ITEM_CATEGORY_IDS_701_798:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_701_798, item);
            break;
        case ITEM_CATEGORY_IDS_801_900:
            linked_list_remove((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_801_900, item);
            break;
        }
        linked_list_remove((u8 *)data_021601f8.unk00 + 4, item);
        if (item != NULL) {
            func_0210c5dc(item);
        }
        item = nextItem;
    }
    if (data_021601f8.unk00 != NULL) {
        func_0210c5dc(data_021601f8.unk00);
        data_021601f8.unk00 = NULL;
    }
}

u32 func_020bc954(u32 itemId) {
    /* Map the seven supported item ID ranges to their database category indices. */
    if (itemId >= 1 && itemId <= 51) return ITEM_CATEGORY_IDS_001_051;
    if (itemId >= 101 && itemId <= 200) return ITEM_CATEGORY_IDS_101_200;
    if (itemId >= 201 && itemId <= 271) return ITEM_CATEGORY_IDS_201_271;
    if (itemId >= 301 && itemId <= 425) return ITEM_CATEGORY_IDS_301_425;
    if (itemId >= 520 && itemId <= 620) return ITEM_CATEGORY_IDS_520_620;
    if (itemId >= 701 && itemId <= 798) return ITEM_CATEGORY_IDS_701_798;
    if (itemId >= 801 && itemId <= 900) return ITEM_CATEGORY_IDS_801_900;
    return ITEM_CATEGORY_INVALID;
}

extern s32 func_02092994(void *, s32);
/* Read eight equipment bonuses and up to three optional kind/value pairs from CSV. */
void func_020bca10(u8 *equipmentPayload, void *csv) {
    s32 extraIndex;
    *(u16 *)(equipmentPayload + 0x0) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0x2) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0x4) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0x6) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0x8) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0xa) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0xc) = func_02092994(csv, 0);
    *(u16 *)(equipmentPayload + 0xe) = func_02092994(csv, 0);
    for (extraIndex = 0; extraIndex < ITEM_EQUIPMENT_EXTRA_COUNT; extraIndex++) {
        equipmentPayload[ITEM_EQUIPMENT_EXTRA_KINDS + extraIndex] = func_02092994(csv, 0);
        if (equipmentPayload[ITEM_EQUIPMENT_EXTRA_KINDS + extraIndex] == 0) {
            return;
        }
        *(u16 *)(equipmentPayload + ITEM_EQUIPMENT_EXTRA_VALUES + extraIndex * 2) = func_02092994(csv, 0);
    }
}

void func_020bcae4(u8 *payload, void *csv) {
    /* Read the item's eight halfword fields and eight byte fields from CSV. */
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0x0) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0x2) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0x4) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0x6) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0x8) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0xa) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0xc) = func_02092994(csv, 0);
    *(u16 *)(payload + ITEM_CSV_PAYLOAD_HALFWORDS + 0xe) = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 0] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 1] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 2] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 3] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 4] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 5] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 6] = func_02092994(csv, 0);
    payload[ITEM_CSV_PAYLOAD_BYTES + 7] = func_02092994(csv, 0);
}

extern void *func_021092d8(void *);
extern void func_021167f0(void *, void *);
extern int func_02109444(void *);
extern void func_0210c970(void *);
/* Load the requested item ID range from CSV into the common and category lists. */
void func_020bcbf8(void *path, s32 firstItemId, s32 lastItemId) {
    u32 category;
    void **csvReader;
    u8 *item;
    u32 itemId,field7,field8,field9,field10;
    s32 csvValue;
    csvReader=func_0210c594(0x60,data_02155c3c);
    csvReader[0]=func_021092d8(path);
    do {
        item=0;
        itemId=(u16)func_02092994(csvReader[0],0);
        if((u32)firstItemId<=itemId && itemId<=(u32)lastItemId) {
            category=func_020bc954(itemId);
            csvValue=func_02092994(csvReader[0],0);
            field7=(u8)func_02092994(csvReader[0],0);
            field8=(u8)func_02092994(csvReader[0],0);
            field9=(u8)func_02092994(csvReader[0],0);
            field10=(u8)func_02092994(csvReader[0],0);
            func_021091b4();
            switch(category) {
                case ITEM_CATEGORY_IDS_001_051:
                item=func_0210c594(32,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                item[0x14]=func_02092994(csvReader[0],0);
                item[0x15]=func_02092994(csvReader[0],0);
                func_021167f0((u8*)data_021601f8.unk00+16,item);
                break;
                case ITEM_CATEGORY_IDS_101_200:
                item=func_0210c594(64,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_020bca10(item+ITEM_RECORD_PAYLOAD,csvReader[0]);
                func_021167f0((u8*)data_021601f8.unk00+28,item);
                break;
                case ITEM_CATEGORY_IDS_201_271:
                item=func_0210c594(28,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_021167f0((u8*)data_021601f8.unk00+40,item);
                break;
                case ITEM_CATEGORY_IDS_301_425:
                item=func_0210c594(64,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_020bcae4(item+ITEM_RECORD_PAYLOAD,csvReader[0]);
                func_021167f0((u8*)data_021601f8.unk00+52,item);
                break;
                case ITEM_CATEGORY_IDS_520_620:
                item=func_0210c594(64,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_020bcae4(item+ITEM_RECORD_PAYLOAD,csvReader[0]);
                func_021167f0((u8*)data_021601f8.unk00+64,item);
                break;
                case ITEM_CATEGORY_IDS_701_798:
                item=func_0210c594(64,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_020bcae4(item+ITEM_RECORD_PAYLOAD,csvReader[0]);
                func_021167f0((u8*)data_021601f8.unk00+76,item);
                break;
                case ITEM_CATEGORY_IDS_801_900:
                item=func_0210c594(28,data_02155c3c);
                *(u16*)(item+ITEM_RECORD_ID)=itemId;
                item[ITEM_RECORD_CATEGORY]=category;
                *(s32*)item=csvValue;
                item[7]=field7;
                item[8]=field8;
                item[9]=field9;
                item[10]=field10;
                func_021167f0((u8*)data_021601f8.unk00+88,item);
                break;
            }
        }
        if(item) func_021167f0((u8*)data_021601f8.unk00+ITEM_DATABASE_ALL_ITEMS,item);
        if((u32)lastItemId<=itemId) break;
    }
    while(func_02109444(csvReader[0]));
    func_0210c970(csvReader);
}

extern u8 data_02151090[];
extern u8 data_021510a4[];
extern u8 data_021510bc[];
extern u8 data_021510d4[];
extern u8 data_021510e8[];
extern void func_020bcbf8(void *, s32, s32);
void func_020bcf78(u8 requestedCategories) {
    /* Load CSV records only for item categories that were not already loaded. */
    u8 *database = *(u8 **)&data_021601f8;
    u8 loadedCategories = *database;
    *database |= requestedCategories;
    if ((requestedCategories & ~loadedCategories) & ITEM_LOAD_CONSUMABLES) {
        func_020bcbf8(data_02151090, 1, 0x33);
    }
    if ((requestedCategories & ITEM_LOAD_VALUABLES) && !(loadedCategories & ITEM_LOAD_VALUABLES)) {
        func_020bcbf8(data_021510a4, 0xc9, 0x10f);
    }
    if ((requestedCategories & ITEM_LOAD_WEAPONS) && !(loadedCategories & ITEM_LOAD_WEAPONS)) {
        func_020bcbf8(data_021510bc, 0x12d, 0x1a9);
    }
    if ((requestedCategories & ITEM_LOAD_ARMOR) && !(loadedCategories & ITEM_LOAD_ARMOR)) {
        func_020bcbf8(data_021510d4, 0x208, 0x26c);
    }
    if ((requestedCategories & ITEM_LOAD_ACCESSORIES) && !(loadedCategories & ITEM_LOAD_ACCESSORIES)) {
        func_020bcbf8(data_021510e8, 0x2bd, 0x31e);
    }
}

/* Find a loaded item by ID in its category list, or return NULL. */
void *func_020bd058(u32 itemId) {
    u8 *foundItem = NULL;
    if (itemId >= 0x1 && itemId <= 0x33) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_001_051);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_SMALL_RECORD_NEXT);
        }
    } else if (itemId >= 0x65 && itemId <= 0xc8) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_101_200);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_EQUIPMENT_RECORD_NEXT);
        }
    } else if (itemId >= 0xc9 && itemId <= 0x10f) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_201_271);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_COMPACT_RECORD_NEXT);
        }
    } else if (itemId >= 0x12d && itemId <= 0x1a9) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_301_425);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_EQUIPMENT_RECORD_NEXT);
        }
    } else if (itemId >= 0x208 && itemId <= 0x26c) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_520_620);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_EQUIPMENT_RECORD_NEXT);
        }
    } else if (itemId >= 0x2bd && itemId <= 0x31e) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_701_798);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_EQUIPMENT_RECORD_NEXT);
        }
    } else if (itemId >= 0x321 && itemId <= 0x384) {
        u8 *item = *(u8 **)((u8 *)data_021601f8.unk00 + ITEM_LIST_IDS_801_900);
        while (item != NULL) {
            if (*(u16 *)(item + ITEM_RECORD_ID) == itemId) {
                foundItem = item;
                break;
            }
            item = *(u8 **)(item + ITEM_COMPACT_RECORD_NEXT);
        }
    }
    return foundItem;
}

/* Load ItemSortTable.tbl once; return whether a load was attempted. */
s32 func_020bd250(void) {
    u8 *itemResources = (u8 *)&data_021601f8;
    volatile u32 fileSize;
    s32 loadAttempted = 0;
    if (*(void **)(itemResources + ITEM_RESOURCE_SORT_TABLE) == NULL) {
        *(void **)(itemResources + ITEM_RESOURCE_SORT_TABLE) = func_02109b14(data_021510fc, (void *)&fileSize);
        loadAttempted = 1;
    }
    return loadAttempted;
}

/* Return an item's validated sort order, or -1 when no matching entry exists. */
s32 func_020bd294(u32 itemId) {
    s32 sortOrder = -1;
    u16 storedItemId;
    if (itemId >= ITEM_SORT_TABLE_ENTRY_COUNT) goto done;
    storedItemId = *(u16 *)((u8 *)data_021601f8.unk04 + itemId * ITEM_SORT_TABLE_ENTRY_BYTES);
    if (storedItemId == itemId) {
        sortOrder = *(s16 *)((u8 *)data_021601f8.unk04 + itemId * ITEM_SORT_TABLE_ENTRY_BYTES + ITEM_SORT_TABLE_ORDER_OFFSET);
    }
done:
    return sortOrder;
}

/* Free the loaded item sort table and clear its resource pointer. */
void func_020bd2cc(void) {
    if (data_021601f8.unk04 == NULL) {
        return;
    }
    if (data_021601f8.unk04 != NULL) {
        func_0210c5dc(data_021601f8.unk04);
    }
    data_021601f8.unk04 = NULL;
}

/* Replace a saved party slot's flags, character index and optional character ID override. */
void func_020bd2fc(u32 slotIndex, u16 flags, u8 characterIndex, u8 overrideCharacterId)
{
  *((u16 *) ((data_02160078 + PARTY_SLOT_SAVE_FLAGS) + ((slotIndex & 0xFFFFFFFFFFFFFFFFu) * PARTY_SLOT_RECORD_SIZE))) = 0;
  *((u16 *) ((data_02160078 + PARTY_SLOT_SAVE_FLAGS) + (slotIndex * PARTY_SLOT_RECORD_SIZE))) |= flags;
  *((u8 *) (((data_02160078 + PARTY_SLOT_SAVE_FLAGS) + (slotIndex * PARTY_SLOT_RECORD_SIZE)) + PARTY_SLOT_CHARACTER_INDEX)) = characterIndex;
  *((u8 *) (((data_02160078 + PARTY_SLOT_SAVE_FLAGS) + (slotIndex * PARTY_SLOT_RECORD_SIZE)) + PARTY_SLOT_OVERRIDE_CHARACTER_ID)) = overrideCharacterId;
}

/* Clear the selected flags in a saved party slot. */
void func_020bd35c(u32 slotIndex, u16 flags) {
    *(u16 *)(data_02160078 + PARTY_SLOT_SAVE_FLAGS + slotIndex * PARTY_SLOT_RECORD_SIZE) &= (u16)~flags;
}

