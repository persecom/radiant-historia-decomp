/* 4 functions from 0x0205DF48 to 0x0205EE3C (main), found by ds-decomp. */
#include "common.h"
extern s8 func_0202c658(void *);
extern u8 *func_0202c7d8(s32);
extern u8 *func_0202e2e8(void);
extern u8 *func_0202e260(u32);
extern int func_0202e468(void);
extern int func_02065c44(void *);
extern void func_0202c950(u32,void *,s32);
extern void func_0202ccec(u32,void *);
extern void func_0202bcd4(u32 *,s32);

extern u8 *data_02160a74;
extern u8 *func_0205bad4(void);
extern void func_020d3c98(void *);
extern void func_020e24bc(void *, s32, s32, s32, s32);
extern void func_020d9dc8(void *, s32, s32, s32);
extern u8 **data_02160244;
extern void func_020d9da8(s32);
extern void func_020d9ea8(s32, s32);
extern void func_0206e990(s32, u32);
extern void func_0210d27c(s32);
extern void func_020d0884(void);
extern void func_020d3160(s32, s32, s32, s32);
/* Start the actor effect and restore the camera, then hand off to battle script 299. */
void func_0205ebb0(u8 *actor) {
    u8 *action = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 state;
    (*data_02160244)[0x6c] = 2;
    state = *(s16 *)(action + BATTLE_ACTION_PHASE);
    if (state == 0) {
        func_020d9da8(0x20);
        func_020d9ea8(8, 0x30);
        *(s16 *)(action + BATTLE_ACTION_PHASE) = 1;
        func_0206e990(7, *(u16 *)(actor + BATTLE_ACTION_SOUND_ID));
        func_0210d27c(0x6a);
    } else if (state == 1) {
        func_020d0884();
        func_020d3160(7, 0, 0, 0);
        func_020d3160(0, 0, 0, 0);
        *(u32 *)(action + BATTLE_ACTION_FLAGS) |= 2;
        *(u32 *)(action + BATTLE_ACTION_FLAGS) &= ~0x10;
        *(u16 *)(action + 0x1e) |= 0x100;
        *(s32 *)(action + BATTLE_ACTION_NEXT_STATE) = 0x12b;
    }
}

extern void func_020d3e9c(s32,u16);
void func_0205ec78(u8 *actor) {
    /* Show the actor's battle message, then hand off its script after 30 ticks. */
    u8 *scriptWork = *(u8 **)(actor + 0x128);
    s32 state;
    (*data_02160244)[0x6c] = 2;
    state = *(s16 *)(scriptWork + 0x1c);
    if (state == 0) {
        s32 zero = 0;
        u32 actorFlags;
        *(s16 *)(scriptWork + 0x1c) = 1;
        *(s32 *)(scriptWork + 0x14) = zero;
        ((u8 *)data_02160244)[0x144] = zero;
        func_020d3160(7, zero, zero, zero);
        func_020d3160(zero, zero, zero, zero);
        actorFlags = *(u32 *)(*(u8 **)(actor + 0x118) + 0x78);
        if (actorFlags & 0x20) func_020d3e9c(zero, (u16)(*(u16 *)(actor + 0x8c) + 30));
        else if (actorFlags & 0x10) func_020d3e9c(zero, (u16)(*(u16 *)(actor + 0x8c) + 20));
        else if (actorFlags & 4) func_020d3e9c(zero, 12);
    } else if (state == 1) {
        if (++*(s32 *)(scriptWork + 0x14) > 30) {
            s32 one = 1;
            func_020d3e9c(one, 0);
            *(u16 *)(scriptWork + 0x1e) |= 0x100;
            *(s32 *)(scriptWork + 0x24) = 300 - one;
        }
    }
}

/* Select the first enemy in the actor list and display its battle message. */
void func_0205ed94(void) {
    u8 *actorNode = func_0205bad4();
    while (actorNode != NULL) {
        u8 *actor = *(u8 **)actorNode;
        if (**(u8 **)(actor + BATTLE_ACTOR_UNIT) == 1) {
            func_020d3c98(actor);
            *(u16 *)(data_02160a74 + 0x1e0) = 0;
            func_020e24bc(*(void **)(data_02160a74 + 0x78), 5, 0xaa, *(u16 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x74), 0);
            *(u32 *)(*(u8 **)(*(u8 **)(data_02160a74 + 0x78) + BATTLE_TEXT_OBJECT) + BATTLE_TEXT_Z) = 0x28a000;
            func_020d9dc8(actor + 0x1a8, *(u16 *)(actor + BATTLE_ACTOR_ID_OFFSET), -4, 0);
            return;
        }
        actorNode = *(u8 **)(actorNode + 0x18);
    }
}
