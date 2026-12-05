/* 8 functions from 0x0208038C to 0x02080E00 (main), found by ds-decomp. */
#include "common.h"
#include "equipment_stats.h"

extern void func_02080e00(void);
extern void *data_02155c3c;
extern u8 *data_0216010c;
extern char data_021484f8[];
extern char data_02148510[];
extern char data_02148524[];
extern void *func_0210c594(u32, void *);
extern void func_020ec548(void *);
#pragma optimization_level 0
void func_02080c68(void);
void func_02080d30(void);
extern u16 func_0208a318(u32);
extern u8 *func_020ec294(u16, s32, s32, s32);
extern void func_020ec8cc(void *, s32, s32);
extern void func_020ec88c(void *, s32, s32);
extern void func_0208a4ac(void);
#pragma optimization_level 0
u32 func_02085110(u8);
u8 *func_02021f10(u32);
#pragma optimization_level 0
void func_02081f08(u32 *,s32);
#pragma optimization_level 0
#pragma optimization_level 0
extern void *func_021092d8(char *);
extern void func_02013878(void *, s32, u32);
extern s32 func_020f685c(void *, s32);
extern u8 func_02022068(u16);
extern void func_021093f0(void *);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
extern s32 func_02089b38(const void *, const void *);
extern void func_02015a3c(void *, s32, s32, s32 (*)(const void *, const void *));
#pragma optimization_level 0
/* Build and sort owned equipment usable by the selected character. */
void func_0208038c(u8 equipmentKind) {
    u8 *menuState = *(u8 **)(data_0216010c + 0x44);
    void *csv = 0;
    s32 statIndex;
    u16 itemId;
    s16 allowedCharacters;
    s16 characterMask;
    u8 *character = 0;

    *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) = 0;
    character = func_02021f10(func_02085110(data_0216010c[EQUIPMENT_LIST_CHARACTER]));
    characterMask = 1 << func_02085110(data_0216010c[EQUIPMENT_LIST_CHARACTER]);

    if (equipmentKind == 0) {
        csv = func_021092d8(data_021484f8);
    } else if (equipmentKind == 1) {
        csv = func_021092d8(data_02148510);
    } else {
        csv = func_021092d8(data_02148524);
    }

    func_02013878(data_0216010c + INVENTORY_LIST_ENTRIES, 0, INVENTORY_LIST_BUFFER_SIZE);

    if (csv != 0) {
        do {
            itemId = func_020f685c(csv, 0);
            if (func_02022068(itemId) >= 1 && itemId >= 1) {
                func_021093f0(csv);
                func_021093f0(csv);
                allowedCharacters = func_020f685c(csv, 0);
                if (allowedCharacters & characterMask) {
                    func_021093f0(csv);
                    func_021093f0(csv);
                    for (statIndex = 0; statIndex < EQUIPMENT_LIST_STAT_COUNT; statIndex++) {
                        ((s16 *)(data_0216010c + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + EQUIPMENT_LIST_STATS))[statIndex] = func_020f685c(csv, 0);
                    }
                    *(u16 *)(data_0216010c + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES) = itemId;
                    *(u8 *)(data_0216010c + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_QUANTITY) = func_02022068(itemId);
                    *(s16 *)(data_0216010c + *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) * INVENTORY_LIST_ENTRY_SIZE + EQUIPMENT_LIST_ORDER) = func_020f685c(csv, 0);
                    (*(s16 *)(data_0216010c + INVENTORY_LIST_COUNT))++;
                }
            }
        } while (func_02109444(csv) != 0);
        func_021093b0(csv);
    }

    if (*(s16 *)(data_0216010c + INVENTORY_LIST_COUNT) <= 6) {
        data_0216010c[INVENTORY_LIST_SCROLL_SIZE] = 0x4e;
    } else {
        data_0216010c[INVENTORY_LIST_SCROLL_SIZE] = 0x1d4 / *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT);
        if (data_0216010c[INVENTORY_LIST_SCROLL_SIZE] < 8) {
            data_0216010c[INVENTORY_LIST_SCROLL_SIZE] = 8;
        }
    }

    func_02015a3c(data_0216010c + INVENTORY_LIST_ENTRIES, *(s16 *)(data_0216010c + INVENTORY_LIST_COUNT), INVENTORY_LIST_ENTRY_SIZE, func_02089b38);
}
s16 func_020806e8(u8 statIndex,s32 equipmentSlot,u8 characterId,u8 itemIndex) {
    /* Return the selected stat change when replacing a character's equipment slot. */
u32 candidateEquipment[25];
Stats_020806e8 equippedStats;
u8 *character=NULL;
if(*(s16 *)(data_0216010c+0x50d4)==0)return 0;
character=func_02021f10(characterId);
func_02081f08((u32 *)candidateEquipment,itemIndex);
if(equipmentSlot==0)equippedStats=*(Stats_020806e8 *)(character+0x7c);
else if(equipmentSlot==1)equippedStats=*(Stats_020806e8 *)(character+0x9e);
else equippedStats=*(Stats_020806e8 *)(character+0xc0+(equipmentSlot-2)*0x22);
switch(statIndex) {
case 0:return (s16)(*(s16 *)((u8 *)candidateEquipment+68)-equippedStats.value[0]);
case 1:return (s16)(*(s16 *)((u8 *)candidateEquipment+70)-equippedStats.value[1]);
case 2:return (s16)(*(s16 *)((u8 *)candidateEquipment+72)-equippedStats.value[2]);
case 3:return (s16)(*(s16 *)((u8 *)candidateEquipment+74)-equippedStats.value[3]);
case 4:return (s16)(*(s16 *)((u8 *)candidateEquipment+76)-equippedStats.value[4]);
case 5:return (s16)(*(s16 *)((u8 *)candidateEquipment+78)-equippedStats.value[5]);
case 6:return (s16)(*(s16 *)((u8 *)candidateEquipment+80)-equippedStats.value[6]);
case 7:return (s16)(*(s16 *)((u8 *)candidateEquipment+82)-equippedStats.value[7]);
}
}
/* Sum the five equipment stat contributions and clamp current HP and MP to their adjusted maxima. */
void func_02080930(u8 partySlot) {
u8 *character=NULL;
    character=func_02021f10(func_02085110(partySlot));
    *(s16 *)(character+PARTY_BONUS_HP)=(s16)(*(s16 *)(character+260) + (*(s16 *)(character+226) + (*(s16 *)(character+192) + (*(s16 *)(character+124) + *(s16 *)(character+158)))));
    *(s16 *)(character+PARTY_BONUS_MP)=(s16)(*(s16 *)(character+262) + (*(s16 *)(character+228) + (*(s16 *)(character+194) + (*(s16 *)(character+126) + *(s16 *)(character+160)))));
    *(s16 *)(character+40)=(s16)(*(s16 *)(character+264) + (*(s16 *)(character+230) + (*(s16 *)(character+196) + (*(s16 *)(character+128) + *(s16 *)(character+162)))));
    *(s16 *)(character+44)=(s16)(*(s16 *)(character+266) + (*(s16 *)(character+232) + (*(s16 *)(character+198) + (*(s16 *)(character+130) + *(s16 *)(character+164)))));
    *(s16 *)(character+42)=(s16)(*(s16 *)(character+268) + (*(s16 *)(character+234) + (*(s16 *)(character+200) + (*(s16 *)(character+132) + *(s16 *)(character+166)))));
    *(s16 *)(character+46)=(s16)(*(s16 *)(character+270) + (*(s16 *)(character+236) + (*(s16 *)(character+202) + (*(s16 *)(character+134) + *(s16 *)(character+168)))));
    *(s16 *)(character+48)=(s16)(*(s16 *)(character+272) + (*(s16 *)(character+238) + (*(s16 *)(character+204) + (*(s16 *)(character+136) + *(s16 *)(character+170)))));
    *(s16 *)(character+50)=(s16)(*(s16 *)(character+274) + (*(s16 *)(character+240) + (*(s16 *)(character+206) + (*(s16 *)(character+138) + *(s16 *)(character+172)))));
    if(*(u16 *)(character+PARTY_CURRENT_HP) > *(u16 *)(character+PARTY_MAX_HP) + *(s16 *)(character+PARTY_BONUS_HP)) *(u16 *)(character+PARTY_CURRENT_HP)=(u16)(*(u16 *)(character+PARTY_MAX_HP) + *(s16 *)(character+PARTY_BONUS_HP));
    if(*(u16 *)(character+PARTY_CURRENT_MP) > *(u16 *)(character+PARTY_MAX_MP) + *(s16 *)(character+PARTY_BONUS_MP)) *(u16 *)(character+PARTY_CURRENT_MP)=(u16)(*(u16 *)(character+PARTY_MAX_MP) + *(s16 *)(character+PARTY_BONUS_MP));
    }

/* Create the selected character's paired equipment-menu sprites and start their slide-in. */
void func_02080b58(u32 characterId) {
    u8 *portrait = NULL;
    func_02080d30();
    portrait = func_020ec294(func_0208a318(characterId), 1, 0x4000, 0);
    func_020ec8cc(portrait, 1, 0);
    func_020ec88c(portrait, 0, 0);
    *(u32 *)(portrait + 0x1c) = 0xaf000;
    *(u32 *)(portrait + 0x18) = 0;
    *(void **)(data_0216010c + EQUIPMENT_PORTRAIT_LEFT) = portrait;
    *(u8 *)(data_0216010c + EQUIPMENT_PORTRAIT_SLIDE_TICKS) = 0xa;
    portrait = func_020ec294(func_0208a318(characterId) + 1, 1, 0x2000, 0x4000);
    func_020ec8cc(portrait, 1, 0);
    func_020ec88c(portrait, 0, 0);
    *(u32 *)(portrait + 0x1c) = 0xaf000;
    *(u32 *)(portrait + 0x18) = 0x60000;
    *(void **)(data_0216010c + EQUIPMENT_PORTRAIT_RIGHT) = portrait;
    func_02080c68();
    func_0208a4ac();
    *(s8 *)(data_0216010c + EQUIPMENT_PORTRAIT_CHARACTER) = (s8)characterId;
}

/* Move both equipment portraits toward their final X coordinate and advance the slide timer. */
void func_02080c68(void) {
    void *portrait = NULL;
    if (*(void **)(data_0216010c + EQUIP_SLIDE_LEFT_PORTRAIT)) {
        portrait = *(void **)(data_0216010c + EQUIP_SLIDE_LEFT_PORTRAIT);
        *(u32 *)((u8 *)portrait + EQUIP_SLIDE_SPRITE_X) = (EQUIP_SLIDE_PIXELS_PER_TICK * *(u8 *)(data_0216010c + EQUIP_SLIDE_TICKS) + EQUIP_SLIDE_FINAL_X) << EQUIP_SLIDE_FRACTION_BITS;
        portrait = *(void **)(data_0216010c + EQUIP_SLIDE_RIGHT_PORTRAIT);
        *(u32 *)((u8 *)portrait + EQUIP_SLIDE_SPRITE_X) = (EQUIP_SLIDE_PIXELS_PER_TICK * *(u8 *)(data_0216010c + EQUIP_SLIDE_TICKS) + EQUIP_SLIDE_FINAL_X) << EQUIP_SLIDE_FRACTION_BITS;
        if (*(u8 *)(data_0216010c + EQUIP_SLIDE_TICKS) != 0) {
            (*(u8 *)(data_0216010c + EQUIP_SLIDE_TICKS))--;
        }
    }
}

/* Destroy both equipment-menu portraits and clear the displayed character. */
void func_02080d30(void) {
    if (*(void **)(data_0216010c + EQUIPMENT_PORTRAIT_LEFT)) {
        func_020ec548(*(void **)(data_0216010c + EQUIPMENT_PORTRAIT_LEFT));
        *(void **)(data_0216010c + EQUIPMENT_PORTRAIT_LEFT) = NULL;
        func_020ec548(*(void **)(data_0216010c + EQUIPMENT_PORTRAIT_RIGHT));
        *(void **)(data_0216010c + EQUIPMENT_PORTRAIT_RIGHT) = NULL;
    }
    *(s8 *)(data_0216010c + EQUIPMENT_PORTRAIT_CHARACTER) = -1;
}
#pragma optimization_level 4
void func_02080db8(void) {
    func_02080e00();
}

void func_02080dc4(void) {
    /* Allocate the equipment menu's working state and clear its byte at offset 2. */
    *(void **)(data_0216010c + EQUIPMENT_MENU_WORK) = func_0210c594(EQUIPMENT_MENU_WORK_SIZE, data_02155c3c);
    *(u8 *)(*(void **)(data_0216010c + EQUIPMENT_MENU_WORK) + EQUIPMENT_MENU_WORK_UNK_02) = 0;
}

