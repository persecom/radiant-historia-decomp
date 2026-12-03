/* 13 functions from 0x020DAA60 to 0x020DB864 (main), found by ds-decomp. */
#include "common.h"

extern void func_020321cc(s32);
extern void func_020951b4(void);
extern s32 func_020deaf0(void *, s32, s32);
extern s32 func_0202e548(u8);
extern void func_02030878(void *, void *, s32, s32, s32, s32);
extern void func_020db35c(void *, s32);
extern void func_020de0a8(void *);
extern u8 *data_02160a6c;

extern u32 gLcgState[3];
extern u8 *data_02160244;
extern void func_0205b710(void *, s32);
extern void *func_02022558(void *, s32);
extern s32 func_020da4f0(void *, s32);
extern s32 func_020d3160(s32, s32, s32, s32);
extern void func_0206e7a0(u8, void *, void *, u16);
extern void func_0210d27c(s32);
extern void func_020bfd78(s32, s32, u32, s32, s32, void *, u16, s32);
extern void func_0206e990(s32, u16);

extern void func_020da574(void *, void *, void *, void *, s32);
extern void func_02025f84(void *, s32);
extern void func_020daa60(void *, void *, void *, void *, u8);
extern void func_02023148(void *, void *, void *, s32);
extern void func_020da8c0(void *, s32);
typedef struct {
    u8 *p;
    s32 mode;
} DaefcArgs;
/* Apply a skill's damage and linked effects to one target using the requested hit mode. */
void func_020daefc(void *attacker, void *defender, u8 *skill, s32 unused3, void *hitDamage, s32 unused5, s32 requestedHitMode) {
    u8 hitFlags;
    u8 *damageBytes = hitDamage;
    s32 hitMode = requestedHitMode;
    if (skill == NULL) {
        return;
    }
    switch (skill[BATTLE_SKILL_CATEGORY]) {
    case 1:
    case 3:
        switch (*((s8 *)(skill + BATTLE_SKILL_DAMAGE_KIND))) {
        case 0:
        case 2:
            if ((*((u32 *)(damageBytes + 8))) == 0) {
                func_020da574(attacker, defender, skill, damageBytes, 0);
            }
            if (((*((u16 *)(damageBytes + 4))) & 0x10) == 0) {
                hitFlags = BATTLE_HIT_LATER;
            } else {
                hitFlags = BATTLE_HIT_FIRST;
            }
            if (hitMode == 1) {
                hitFlags = BATTLE_HIT_LATER;
            } else if (hitMode == 2) {
                hitFlags = BATTLE_HIT_FIRST;
            }
            if (hitMode == 3) {
                hitFlags = BATTLE_HIT_FIRST | BATTLE_HIT_ACCUMULATE;
            }
            if (hitMode == 4) {
                hitFlags = BATTLE_HIT_FIRST | BATTLE_HIT_APPLY_TOTAL;
            }
            if (hitMode != 3) {
                func_02025f84(defender, 0x89);
                func_0205b710(attacker, 0x9f);
            }
            func_020daa60(attacker, defender, skill, damageBytes, (u8)(hitFlags | BATTLE_HIT_PHYSICAL));
            if ((hitMode != 3) && ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL)) {
                func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
            }
            func_020da8c0(defender, 9);
            break;

        case 1:
        case 3:
            if ((*((u32 *)(damageBytes + 8))) == 0) {
                func_020da574(attacker, defender, skill, damageBytes, 1);
            }
            if (((*((u16 *)(damageBytes + 4))) & 0x10) == 0) {
                hitFlags = BATTLE_HIT_LATER;
            } else {
                hitFlags = BATTLE_HIT_FIRST;
            }
            if (hitMode == 1) {
                hitFlags = BATTLE_HIT_LATER;
            } else if (hitMode == 2) {
                hitFlags = BATTLE_HIT_FIRST;
            }
            if (hitMode == 3) {
                hitFlags = BATTLE_HIT_FIRST | BATTLE_HIT_ACCUMULATE;
            }
            if (hitMode == 4) {
                hitFlags = BATTLE_HIT_FIRST | BATTLE_HIT_APPLY_TOTAL;
            }
            if (hitMode != 3) {
                func_02025f84(defender, 0x89);
                func_0205b710(attacker, 0xa0);
            }
            func_020daa60(attacker, defender, skill, damageBytes, (u8)(hitFlags | BATTLE_HIT_MAGICAL));
            if ((hitMode != 3) && ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL)) {
                func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
            }
            func_020da8c0(defender, 9);
            break;
        }
        if (skill[0] == 5) {
            func_0205b710(attacker, 0xa1);
        }
        break;

    case 2:
    case 4:
    case 7:
        if (skill[0] == 5) {
            func_0205b710(attacker, 0xa1);
        }
        if ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL) {
            func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
        }
        break;

    case 5:
        if (skill[0] == 5) {
            func_0205b710(attacker, 0xa1);
        }
        if ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL) {
            func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
        }
        break;

    case 6:
    case 11:
        if (skill[0] == 5) {
            func_0205b710(attacker, 0xa1);
        }
        if ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL) {
            func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
        }
        break;

    case 9:
        if (skill[0] == 5) {
            func_0205b710(attacker, 0xa1);
        }
        if ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL) {
            func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
        }
        break;

    case 10:
        if ((*((void **)(skill + BATTLE_SKILL_EFFECTS))) != NULL) {
            func_02023148(*((void **)(skill + BATTLE_SKILL_EFFECTS)), attacker, defender, 0);
        }
        break;

    case 0:
    case 8:
    default:
        break;
    }
}
