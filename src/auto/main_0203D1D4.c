/* 9 functions from 0x0203C998 to 0x0203D970 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_02160098[2];
extern u32 data_02155c3c;

extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020020f8(void *, void *, void *);
extern void func_020f4668(void *);

extern u8 *data_02160a74;
extern u8 *data_02160110;
extern u8 *data_02160258;
extern BOOL func_020df03c(s32);
extern void func_020a5ce4(void *);
extern void func_020df38c(s32, s32);
extern void func_020de078(void);
extern void func_020df3f4(s32, s32);
extern void func_020e25fc(s32, s32, s32);
extern void func_020e26f0(s32, s32, s32);
extern void func_020d91bc(s32);
extern void func_020da0c8(s32);
extern void func_020e86c0(s32);
extern void func_020df0c0(void);

/* Collapse the Change picker, restore party display and return to command selection. */
void func_0203d1d4(void) {
    register u8 **uiStateAddress asm("r5") = &data_02160a74;
    register void *changePanel asm("r4") = *(void **)(data_02160a74 + BATTLE_CHANGE_PICKER_PANEL);
    if (func_020df03c(1) != 0) {
        func_020a5ce4(changePanel);
        changePanel = NULL;
        func_020df38c((s32)changePanel, (s32)changePanel);
        func_020de078();
        *(u32 *)(*uiStateAddress + BATTLE_UI_FLAGS) &= ~0x80000;
        *(u32 *)(*uiStateAddress + BATTLE_UI_FLAGS) &= ~0x2000;
        func_020df3f4((s32)changePanel, (s32)changePanel);
        (*uiStateAddress)[BATTLE_CHANGE_PICKER_FLAGS] &= 0xfb;
        data_02160110[0xdc] |= 4;
        *(u32 *)(*uiStateAddress + BATTLE_UI_FLAGS) &= ~0x100000;
        func_020e25fc(8, (s32)changePanel, (s32)changePanel);
        func_020e26f0(7, (s32)changePanel, 999);
        *(u32 *)(*uiStateAddress + BATTLE_UI_FLAGS) &= ~4;
        func_020d91bc(3);
        func_020da0c8(*(u16 *)(data_02160258 + 0x90));
        func_020e86c0(2);
    }
    func_020df0c0();
}

extern u8 *data_0216011c;
extern void *data_02160090;
extern u8 *func_02032254(u16);
extern void func_020960dc(void);
extern void func_02096670(s32, s32, s32);
extern void func_020d0a40(s32);
extern void func_0209353c(u32, s32, s32);
extern void func_020c30f8(s32);
extern void func_02096740(u8 *, s32);
extern void func_02096ad4(s32, s32);
extern void func_0203312c(u32, u32);
extern void func_02095f68(void *);
extern void func_0209625c(void);
extern void func_021167f0(void *, void *);
extern void func_02116844(void *, void *);
extern void func_02116894(void *, void *, void *);
#pragma push
#pragma optimization_level 4
