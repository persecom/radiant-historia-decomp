/* 22 functions from 0x02021C48 to 0x02022A48 (main), found by ds-decomp. */
#include "common.h"

extern u32 data_02160078;
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_02005e80(char *, const char *, ...);
extern const char data_02145fdc[];
extern u32 func_021092d8(char *);
extern u32 func_02092994(u32, u32);
extern void func_02022088(u32, u32);
extern s32 func_02109444(void *);
extern void func_0210c970(void *);
/* Allocate the active save record and clear its halfword at offset 0x22. */
u8 *func_02021c48(void) {
    u8 *saveRecord = func_0210c594(SAVE_SLOT_RECORD_SIZE, data_02155c3c);
    data_02160078 = (u32)saveRecord;
    *(u16 *)(saveRecord + 0x22) = 0;
    return saveRecord;
}

extern void func_02008e68(s32, void *, s32);
extern u8 *func_02021f10(s32);
extern void func_020bbd2c(void);
extern void func_020bbe20(s32, s32);
extern void func_020bc394(void);
extern void func_020bd2fc(s32, s32, s32, s32);
extern void func_020bd574(void);
extern void func_02021e78(void);
extern void func_020bddb0(void *);
extern void func_0210e620(s32);
void func_02021c7c(void) {
    /* Initialize a new save record, party defaults, equipment bonuses, and field state. */
    u8 *partyMember;
    s32 partyIndex;
    s32 skillIndex;
    s32 fieldWordIndex;

    func_02008e68(0, (void *)data_02160078, SAVE_SLOT_RECORD_SIZE);
    *(u8 *)(data_02160078 + 0x10) &= ~7;
    *(u8 *)(data_02160078 + 0x11) |= 0x40;
    *(u8 *)(data_02160078 + 0x10) = (*(u8 *)(data_02160078 + 0x10) & ~0x38) | 0x10;

    for (partyIndex = 0; partyIndex < NEW_GAME_PARTY_COUNT; partyIndex++) {
        partyMember = func_02021f10(partyIndex);
        func_020bbd2c();
        for (skillIndex = 0; skillIndex < NEW_GAME_SKILL_COUNT; skillIndex++) {
            partyMember[NEW_GAME_SKILLS_OFFSET + skillIndex] = 0;
        }
        for (skillIndex = 0; skillIndex < 0xf; skillIndex++) {
            partyMember[NEW_GAME_MANA_SKILLS_OFFSET + skillIndex] = 0;
        }
    }

    func_020bbe20(0, 1);
    func_020bbe20(1, 2);
    func_020bbe20(2, 3);
    func_020bbe20(3, 4);
    func_020bbe20(4, 5);
    func_020bbe20(5, 6);
    func_020bbe20(6, 7);
    func_020bbe20(7, 8);
    func_020bc394();
    func_020bd2fc(0, 1, 0, 0);
    func_020bd2fc(1, 0, 0, 0);
    func_020bd2fc(2, 0, 0, 0);
    func_020bd574();
    func_02021e78();
    func_020bddb0((u8 *)data_02160078 + 0x14ec);
    for (fieldWordIndex = 0; fieldWordIndex < NEW_GAME_CLEARED_FIELD_WORDS; fieldWordIndex++) {
        *(u32 *)(data_02160078 + NEW_GAME_FIELD_WORDS_OFFSET + fieldWordIndex * 4) = 0;
    }
    *(u32 *)(data_02160078 + 0x28) = 0;
    func_0210e620(0);
    *(s8 *)(data_02160078 + 0x34) = -1;
    *(u8 *)(data_02160078 + 0x35) = 0;
    *(u32 *)(data_02160078 + 0x00) = SAVE_SLOT_RECORD_MAGIC;
    *(u32 *)(data_02160078 + 0x04) = 0;
    *(u16 *)(data_02160078 + 0x0c) = 0;
    *(u16 *)(data_02160078 + 0x0e) = SAVE_SLOT_RECORD_SIZE;
}

