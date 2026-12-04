/* 13 functions from 0x020DAA60 to 0x020DB864 (main), found by ds-decomp. */
#include "common.h"
#include "battle_cell_trap.h"
extern u8 *data_02160260;
extern void func_020da8c0(void *,s32);
extern void actor_set_anim_state(void *,s32,s32);
extern void func_0202bec8(void *);
extern void func_020db4ac(void *);
extern void func_020c3020(void *);
extern void func_02030748(s32);

extern void func_020321cc(s32);
extern void func_020951b4(void);
extern s32 func_020deaf0(void *, s32, s32);
extern s32 func_0202e548(u8);
extern void func_02030878(void *, void *, s32, s32, s32, s32);
extern void func_020db35c(void *, s32);
extern void func_020de0a8(void *);
extern u8 *data_02160a6c;

s32 func_020db1f4(void *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    register void *a0 asm("r9") = arg0;
    register u8 *a1 asm("r8") = arg1;
    register s32 a3 asm("r7") = arg3;
    register s32 one asm("r4") = 1;
    register s32 mask asm("r5");
    register s32 bit asm("r6");
    register u16 i asm("r10");
    if (a1[7] == 8) {
        bit = one << arg2;
        mask = func_020deaf0(a1, arg2, one);
        for (i = 0; i < 9; i++) {
            if ((mask & (one << i)) != 0 && (a3 & (one << i)) != 0) {
                func_02030878(a0, a1, func_0202e548(i), mask, bit, one);
            }
        }
        return mask;
    }
    return 0;
}

/* Install a trap skill on eligible cells with no trap effect and return its area mask. */
s32 func_020db298(void *owner, u8 *skill, s32 targetCell, s32 eligibleCells) {
    if (skill[BATTLE_SKILL_CATEGORY] == CELL_TRAP_SKILL_CATEGORY) {
        s32 areaMask;
        s32 targetBit;
        u16 cellIndex;
        u16 installedCount;
        targetBit = 1 << targetCell;
        areaMask = func_020deaf0(skill, targetCell, 1);
        installedCount = 0;
        for (cellIndex = 0; cellIndex < CELL_TRAP_PLAYER_GRID_CELLS; cellIndex++) {
            if ((areaMask & (1 << cellIndex)) != 0 && (eligibleCells & (1 << cellIndex)) != 0) {
                u8 *cell = (u8 *)func_0202e548((u8)cellIndex);
                if (*(u16 *)(cell + CELL_TRAP_EFFECT_ID) == 0) {
                    func_02030878(owner, skill, cell, areaMask, targetBit, 1);
                    installedCount++;
                }
            }
        }
        if (installedCount != 0) {
            return areaMask;
        }
    }
    return -1;
}

/* Handle zero-health actors, preserving special survivors and clearing combat references. */
void func_020db35c(void *actorPtr, s32 forceDefeat) {
    u8 *actor = actorPtr;
    u8 *actionContext = *(u8 **)(actor + BATTLE_DEFEAT_ACTION_CONTEXT);
    s32 zero = 0;
    if (!actor) return;
    if ((u16)(*(u16 *)(actor + BATTLE_DEFEAT_ACTOR_KIND) + 0x159b) <= 2) {
        u8 *unit = *(u8 **)(actor + BATTLE_DEFEAT_UNIT);
        if (*(s32 *)(unit + BATTLE_DEFEAT_UNIT_HP) <= 0) {
            *(s32 *)(unit + BATTLE_DEFEAT_UNIT_HP) = 1; *(u32 *)(actor + BATTLE_DEFEAT_ACTOR_FLAGS) |= 0x10000;
        }
    }
    if (*(s32 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_HP) < 0) *(s32 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_HP) = zero;
    if (forceDefeat == 1) *(s32 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_HP) = zero;
    if ((*(u32 *)(actor + BATTLE_DEFEAT_ACTOR_FLAGS) & 0x800) || *(s32 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_HP) != 0) return;
    if (**(u8 **)(actor + BATTLE_DEFEAT_UNIT) == 1) func_020da8c0(actor, 9);
    if (**(u8 **)(actor + BATTLE_DEFEAT_UNIT) == 0 && (*(u32 *)(actor + BATTLE_DEFEAT_ACTOR_FLAGS) & 0x20000)) {
        *(u32 *)(actor + BATTLE_DEFEAT_ACTOR_FLAGS) &= ~0x20000;
        *(u32 *)(actionContext + 0x18) &= ~2;
        *(u16 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_FIELD_BC) = zero;
    }
    if (**(u8 **)(actor + BATTLE_DEFEAT_UNIT) == 0 && !(data_02160260[0x8c] == 1 && *(u16 *)(actor + BATTLE_DEFEAT_ACTOR_KIND) == 1)) {
        actor_set_anim_state(actor, 6, 0);
    }
    *(s32 *)(*(u8 **)(actor + BATTLE_DEFEAT_UNIT) + BATTLE_DEFEAT_UNIT_GRID_MASK) = zero;
    actor[0x9c] = zero;
    actor[0xa2] |= 1;
    func_0202bec8(actor); func_020db4ac(actor); func_020c3020(actor); func_02030748(1);
}

