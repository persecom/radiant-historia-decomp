/* 5 functions from 0x02087754 to 0x02087F70 (main), found by ds-decomp. */
#include "common.h"
extern u32 gLcgState[3];

extern const u16 data_02140d10[10],data_02140cfc[10],data_02140ce8[10],data_02140d24[10];
extern void func_0210d27c(s32);


typedef struct {
    u8 pad[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
    u8 pad2[8];
    void *field_58;
} G_02085f50;

extern G_02085f50 *data_0216010c;
extern u32 func_02085110(u32);
extern void *func_02021f10(u32);

extern void func_02087f70(void);
/* Report whether the selected character has enough MP for an MP-based menu skill. */
s32 func_02087754(s32 skillIndex) {
    G_02085f50 **menuState = &data_0216010c;
    void *character = func_02021f10(func_02085110(*(u8 *)((u8 *)*menuState + MAIN_MENU_PARTY_SELECTION)));
    u8 *entry = (u8 *)*menuState + (skillIndex << 6);
    if (entry[MENU_SKILL_ENTRY_KIND] == MENU_SKILL_KIND_USES_MP) {
        s16 mpCost = *(s16 *)(entry + MENU_SKILL_ENTRY_MP_COST);
        u16 currentMp = *(u16 *)((u8 *)character + PARTY_CURRENT_MP);
        return mpCost > currentMp ? MENU_SKILL_MP_UNAVAILABLE : MENU_SKILL_MP_SUFFICIENT;
    }
    return MENU_SKILL_MP_UNAVAILABLE;
}

#pragma push
#pragma opt_loop_invariants off
#pragma scheduling off
