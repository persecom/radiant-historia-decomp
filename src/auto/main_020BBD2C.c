/* 6 functions from 0x020BB558 to 0x020BC394 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 data[10]; } Unk_020bbb1c_10;
typedef struct { s16 data[18]; } Unk_020bbb1c_18;
extern const Unk_020bbb1c_10 data_02143c90;
extern const Unk_020bbb1c_18 data_02143cec;
extern const Unk_020bbb1c_10 data_02143c68;
extern const Unk_020bbb1c_18 data_02143d34;

/* Reset a party save body, clearing stats, equipment, and learned skill lists. */
void func_020bbd2c(u8 *member) {
    u16 index;
    register u8 defaultValue asm("r1");
    defaultValue = 1;
    member[PARTY_BODY_CHARACTER_ID] = 0;
    *(u16 *)(member + PARTY_BODY_HP) = 0;
    *(u16 *)(member + PARTY_BODY_MAX_HP) = 0;
    *(u16 *)(member + PARTY_BODY_MP) = 0;
    *(u16 *)(member + PARTY_BODY_MAX_MP) = 0;
    *(u16 *)(member + PARTY_BODY_ATK) = 0;
    *(u16 *)(member + PARTY_BODY_DEF) = 0;
    *(u16 *)(member + PARTY_BODY_MAG) = 0;
    *(u16 *)(member + PARTY_BODY_MDF) = 0;
    *(u16 *)(member + PARTY_BODY_SPD) = 0;
    *(u16 *)(member + PARTY_BODY_LUK) = 0;
    member[PARTY_BODY_LEVEL] = 0;
    member[PARTY_BODY_UNK_45] = 0;
    for (index = 0; index < PARTY_EQUIPMENT_COUNT; index++) {
        u8 *equipmentSlot = member + index;
        equipmentSlot[PARTY_BODY_EQUIPMENT] = 0;
    }
    *(u16 *)(member + PARTY_BODY_UNK_28) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_2A) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_2C) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_2E) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_34) = 0;
    member[PARTY_BODY_UNK_44] = defaultValue;
    *(u32 *)(member + PARTY_BODY_UNK_00) = 0;
    *(u32 *)(member + PARTY_BODY_UNK_04) = 0;
    *(u32 *)(member + PARTY_BODY_UNK_08) = 0;
    *(u16 *)(member + PARTY_BODY_NAME_ID) = 0;
    *(u16 *)(member + PARTY_BODY_PORTRAIT_ID) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_30) = 0;
    *(u16 *)(member + PARTY_BODY_UNK_32) = 0;
    for (index = 0; index < 3; index++) {
        u8 *unknownWord = member + index * 2;
        *(u16 *)(unknownWord + PARTY_BODY_UNK_3C) = 0;
    }
    for (index = 0; index < PARTY_SKILL_COUNT; index++) {
        u8 *skillSlot = member + index;
        skillSlot[PARTY_BODY_SKILLS] = 0;
    }
    for (index = 0; index < PARTY_MANA_SKILL_COUNT; index++) {
        u8 *manaSkillSlot = member + index;
        manaSkillSlot[PARTY_BODY_MANA_SKILLS] = 0;
    }
}

extern const char data_0215104c[];
extern u8 *data_02160078;
extern u8 *data_02160204;
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(const char *);
extern s32 func_02092ab0(void *, u32);
extern s32 func_02092994(void *, s32);
extern void func_021093b0(void *);
/* Load one party slot's battle stats from Prm/BtlStat/_User.csv by character id. */
void func_020bbe20(u32 slot, u32 char_id) {
    char path[0x20];
    void *csv;
    u16 i;
    u16 skill_count;
    u16 mana_count;

    func_02005e80(path, data_0215104c);
    csv = func_021092d8(path);
    if (func_02092ab0(csv, char_id) != 0xff) {
        ((PartySaveSlot *)data_02160078)[slot].char_id = char_id;
        ((PartySaveSlot *)data_02160078)[slot].level = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].hp = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].hp_max = ((PartySaveSlot *)data_02160078)[slot].hp;
        ((PartySaveSlot *)data_02160078)[slot].mp = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].mp_max = ((PartySaveSlot *)data_02160078)[slot].mp;
        ((PartySaveSlot *)data_02160078)[slot].atk = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].def = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].mag = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].mdf = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].spd = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].luk = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].unk_7d = func_02092994(csv, 0);
        for (i = 0; i < 8; i++) {
            ((PartySaveSlot *)data_02160078)[slot].equipment[i] = func_02092994(csv, 0);
        }
        ((PartySaveSlot *)data_02160078)[slot].skill_mask = func_02092994(csv, 0);
        ((PartySaveSlot *)data_02160078)[slot].unk_60 = 0;
        ((PartySaveSlot *)data_02160078)[slot].unk_64 = 0;
        ((PartySaveSlot *)data_02160078)[slot].unk_62 = 0;
        ((PartySaveSlot *)data_02160078)[slot].unk_66 = 0;
        ((PartySaveSlot *)data_02160078)[slot].unk_68 = 0;
        ((PartySaveSlot *)data_02160078)[slot].unk_6a = 0;
        ((PartySaveSlot *)data_02160078)[slot].mana_mask = 0;
        ((PartySaveSlot *)data_02160078)[slot].skills[0] = 0xb;

        if (data_02160204[0x135] == 1) {
            switch (char_id) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 7:
                case 8:
                    skill_count = 0;
                    mana_count = 0;
                    for (i = 0; i < 30; i++) {
                        ((PartySaveSlot *)data_02160078)[slot].skills[skill_count] = i + 11;
                        skill_count++;
                    }
                    for (i = 0; i < 15; i++) {
                        ((PartySaveSlot *)data_02160078)[slot].mana_skills[mana_count] = i + 101;
                        mana_count++;
                    }
                    break;
            }
        } else if (data_02160204[0x135] == 0) {
            u32 mask = ((PartySaveSlot *)data_02160078)[slot].skill_mask;
            skill_count = 0;
            for (i = 0; i < 30; i++) {
                if (mask & (1 << i)) {
                    ((PartySaveSlot *)data_02160078)[slot].skills[skill_count] = i + 11;
                    skill_count++;
                }
            }
            i = 0;
            mask = ((PartySaveSlot *)data_02160078)[slot].mana_mask;
            for (mana_count = 0; mana_count < 15; mana_count++) {
                if (mask & (1 << mana_count)) {
                    ((PartySaveSlot *)data_02160078)[slot].mana_skills[i] = mana_count + 101;
                    i++;
                }
            }
        }

        switch (char_id) {
            case 1:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x12d;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x231;
                break;
            case 2:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x141;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x209;
                break;
            case 3:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x155;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x21d;
                break;
            case 4:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x169;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x231;
                break;
            case 5:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x17d;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x245;
                break;
            case 7:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x196;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x231;
                break;
            case 8:
                ((PartySaveSlot *)data_02160078)[slot].name_id = 0x191;
                ((PartySaveSlot *)data_02160078)[slot].portrait_id = 0x231;
                break;
        }
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
}

/* Add a skill to the first free learned-skill slot, ignoring duplicates and full lists. */
void func_020bc2c4(u8 *member, u8 skillId) {
    u8 slot;
    u8 found = 0;
    if (skillId <= 100) {
        for (slot = 0; slot < PARTY_SKILL_COUNT; slot++) {
            u8 *skillSlot = member + slot;
            if (skillId == skillSlot[PARTY_BODY_SKILLS]) {
                found = 1;
            }
        }
        if (found) return;
        for (slot = 0; slot < PARTY_SKILL_COUNT; slot++) {
            u8 *skillSlot = member + slot;
            if (skillSlot[PARTY_BODY_SKILLS] == 0) {
                skillSlot[PARTY_BODY_SKILLS] = skillId;
                return;
            }
        }
        return;
    }
    if (skillId >= 101) {
        for (slot = 0; slot < PARTY_MANA_SKILL_COUNT; slot++) {
            u8 *skillSlot = member + slot;
            if (skillId == skillSlot[PARTY_BODY_MANA_SKILLS]) {
                found = 1;
            }
        }
        if (found) return;
        for (slot = 0; slot < PARTY_MANA_SKILL_COUNT; slot++) {
            u8 *skillSlot = member + slot;
            if (skillSlot[PARTY_BODY_MANA_SKILLS] == 0) {
                skillSlot[PARTY_BODY_MANA_SKILLS] = skillId;
                return;
            }
        }
    }
}
