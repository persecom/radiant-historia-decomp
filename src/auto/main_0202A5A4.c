/* 9 functions from 0x0202A5A4 to 0x0202B4D8 (main), found by ds-decomp. */
#include "common.h"
#include "battle_turn_conditions.h"
extern char data_02146170[];
extern u16 *data_02160080;
extern u8 *data_02160a6c;

typedef struct {
    u8 pad[0x70];
    u32 field_70;
} Unk_02160244;

typedef struct {
    u8 pad[0x74];
    u8 field_74;
} Unk_0202B3D4_74;

typedef struct {
    u8 pad[0x128];
    Unk_0202B3D4_74 *ptr_128;
} Unk_0202B3D4;

extern Unk_02160244 *data_02160244;

extern u8 *func_0202e548(u8);
extern void func_02005e80(char *,const char *,...);
extern void *func_021092d8(char *);
extern u16 func_02092994(void *,int);
extern int func_0202bf4c(u16,u8);
extern int func_0202c658(void *);
extern int func_02109444(void *);
extern void func_021093b0(void *);
/* Evaluate battle-script "cr" conditions: status, HP/MP%, species, and dead-enemy counts over party/enemies. */
s32 func_0202a5a4(u32 kind, s32 arg_a, s32 arg_b, u8 *actor) {
    s32 special_status = 0;
    u32 status_mask = 0;
    u8 *ctx = *(u8 **)(actor + 0x12c);
    u8 *unit;

    switch (kind) {
    case BATTLE_CR_PARTY_HAS_STATUS:
    case BATTLE_CR_ENEMY_HAS_STATUS:
    case BATTLE_CR_SELF_HAS_STATUS:
    case BATTLE_CR_PARTY_LACKS_STATUS:
    case BATTLE_CR_ENEMY_LACKS_STATUS:
    case BATTLE_CR_SELF_LACKS_STATUS:
        if (arg_a == BATTLE_CR_SPECIAL_STATUS_INDEX) {
            special_status = 1;
        } else {
            status_mask |= 1 << arg_a;
        }
        switch (kind) {
        case BATTLE_CR_PARTY_HAS_STATUS:
            for (unit = *(u8 **)(data_02160a6c + 0xb8); unit != NULL; unit = *(u8 **)(unit + 0x174)) {
                u8 *stats = *(u8 **)(unit + 0x118);
                if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) != 0) {
                    *(u8 **)(ctx + 0x14) = unit;
                    return 1;
                }
            }
            break;
        case BATTLE_CR_ENEMY_HAS_STATUS:
            if (special_status == 0) {
                for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
                    u8 *stats = *(u8 **)(unit + 0x118);
                    if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) != 0) {
                        *(u8 **)(ctx + 0x14) = unit;
                        return 1;
                    }
                }
            } else {
                for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
                    if (*(s32 *)(*(u8 **)(unit + 0x118) + 0x70) != 0 && (*(u32 *)(unit + 0x80) & BATTLE_ACTOR_FLAG_SPECIAL_STATUS) != 0) {
                        *(u8 **)(ctx + 0x14) = unit;
                        return 1;
                    }
                }
            }
            break;
        case BATTLE_CR_SELF_HAS_STATUS: {
            u8 *stats = *(u8 **)(actor + 0x118);
            if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) != 0) {
                *(u8 **)(ctx + 0x14) = actor;
                return 1;
            }
            break;
        }
        case BATTLE_CR_PARTY_LACKS_STATUS:
            for (unit = *(u8 **)(data_02160a6c + 0xb8); unit != NULL; unit = *(u8 **)(unit + 0x174)) {
                u8 *stats = *(u8 **)(unit + 0x118);
                if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) == 0) {
                    *(u8 **)(ctx + 0x14) = unit;
                    return 1;
                }
            }
            *(u8 **)(ctx + 0x14) = NULL;
            break;
        case BATTLE_CR_ENEMY_LACKS_STATUS:
            if (special_status == 0) {
                for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
                    u8 *stats = *(u8 **)(unit + 0x118);
                    if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) == 0) {
                        *(u8 **)(ctx + 0x14) = unit;
                        return 1;
                    }
                }
            } else {
                for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
                    if (*(s32 *)(*(u8 **)(unit + 0x118) + 0x70) != 0 && (*(u32 *)(unit + 0x80) & BATTLE_ACTOR_FLAG_SPECIAL_STATUS) != 0) {
                        *(u8 **)(ctx + 0x14) = unit;
                        return 1;
                    }
                }
            }
            break;
        case BATTLE_CR_SELF_LACKS_STATUS: {
            u8 *stats = *(u8 **)(actor + 0x118);
            if (*(s32 *)(stats + 0x70) != 0 && (*(u32 *)(stats + 0x78) & status_mask) == 0) {
                *(u8 **)(ctx + 0x14) = actor;
                return 1;
            }
            break;
        }
        }
        break;
    case BATTLE_CR_PARTY_HP_PCT:
    case BATTLE_CR_ENEMY_HP_PCT_STUB:
        if (kind == BATTLE_CR_PARTY_HP_PCT) {
            *(u8 **)(ctx + 0x14) = NULL;
            for (unit = *(u8 **)(data_02160a6c + 0xb8); unit != NULL; unit = *(u8 **)(unit + 0x174)) {
                u8 *stats = *(u8 **)(unit + 0x118);
                if (*(s32 *)(stats + 0x70) != 0) {
                    s32 hp_pct = (*(s32 *)(stats + 4) * 100) / *(s32 *)(stats + 8);
                    if (arg_a <= hp_pct && hp_pct <= arg_b) {
                        *(u8 **)(ctx + 0x14) = unit;
                        return 1;
                    }
                }
            }
        } else if (kind == BATTLE_CR_ENEMY_HP_PCT_STUB) {
            for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
            }
        } else if (kind == 12) {
            for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
            }
        }
        break;
    case BATTLE_CR_NO_PARTY_SPECIES:
        for (unit = *(u8 **)(data_02160a6c + 0xb8); unit != NULL; unit = *(u8 **)(unit + 0x174)) {
            if (*(s32 *)(*(u8 **)(unit + 0x118) + 0x70) != 0) {
                if (*(u16 *)(unit + 0x8c) == arg_a) {
                    return 0;
                }
            }
        }
        return 1;
    case BATTLE_CR_DEAD_ENEMY_COUNT: {
        u16 dead_count = 0;
        for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
            if (*(s32 *)(*(u8 **)(unit + 0x118) + 0x70) == 0) {
                dead_count++;
            }
        }
        if (dead_count == arg_a) {
            return 1;
        }
        break;
    }
    case BATTLE_CR_SELF_HP_PCT: {
        u8 *stats = *(u8 **)(actor + 0x118);
        s32 hp_pct = (*(s32 *)(stats + 4) * 100) / *(s32 *)(stats + 8);
        if (arg_a <= hp_pct && hp_pct <= arg_b) {
            return 1;
        }
        break;
    }
    case BATTLE_CR_ENEMY_MP_PCT:
        *(u8 **)(ctx + 0x14) = NULL;
        for (unit = *(u8 **)(data_02160a6c + 0xac); unit != NULL; unit = *(u8 **)(unit + 0x16c)) {
            u8 *stats = *(u8 **)(unit + 0x118);
            if (*(s32 *)(stats + 0x70) != 0) {
                s32 mp_pct = (*(s16 *)(stats + 0xc) * 100) / *(s16 *)(stats + 0xe);
                if (arg_a <= mp_pct && mp_pct <= arg_b) {
                    *(u8 **)(ctx + 0x14) = unit;
                    return 1;
                }
            }
        }
        break;
    case BATTLE_CR_PARTY_HAS_SPECIES:
        for (unit = *(u8 **)(data_02160a6c + 0xb8); unit != NULL; unit = *(u8 **)(unit + 0x174)) {
            if (*(s32 *)(*(u8 **)(unit + 0x118) + 0x70) != 0) {
                if (*(u16 *)(unit + 0x8c) == arg_a) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

/* Match the live battle grid against a BtlBrain formation CSV (Fom/_NNN.csv). */
int func_0202aa68(int mode, int form_id, int unused, u8 *actor) {
    void *file;
    u16 col;
    u16 i;
    s16 match_count;
    u16 row = 0;
    int found;
    char path[32];
    u16 values[11] = {0};
    u8 *state = *(u8 **)(actor + 0x12c);

    func_02005e80(path, data_02146170, form_id);
    file = func_021092d8(path);
    found = 0;
    do {
        match_count = 0;
        col = 0;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        col++;
        values[col] = func_02092994(file, match_count);
        if (row % 2 == 0) {
            for (i = 0; i < 9; i++) {
                if (func_0202bf4c(values[i + 2], (u8)i)) {
                    match_count++;
                }
            }
            if (data_02160080[0] & 16) {
                for (i = 0; i < 9; i++) {
                    data_02160080[i + 18] = values[i + 2];
                }
                break;
            }
            if (match_count == values[1] && match_count != 0) {
                if (mode == 0) {
                    int slot = func_0202c658(actor);
                    u16 unit_id = *(u16 *)(actor + 0x8c);
                    for (i = 0; i < 9; i++) {
                        if (unit_id == values[i + 2] && slot == i) {
                            if (*(s16 *)((u8 *)data_02160244 + 0xf8) == 0 && *(u16 *)((u8 *)data_02160244 + 0xf6) == 0) {
                                *(u16 *)((u8 *)data_02160244 + 0xf6) = values[0];
                                *(s16 *)((u8 *)data_02160244 + 0xf8) = match_count - 1;
                                found = 1;
                            } else if (*(u16 *)((u8 *)data_02160244 + 0xf6) == values[0]) {
                                if (*(s16 *)((u8 *)data_02160244 + 0xf8) - 1 >= 0) {
                                    (*(s16 *)((u8 *)data_02160244 + 0xf8))--;
                                    found = 1;
                                }
                            }
                            break;
                        }
                    }
                } else {
                    found = 1;
                    break;
                }
            }
        } else if (row % 2 == 1 && found) {
            if (data_02160080[0] & 8) {
                for (i = 0; i < 9; i++) {
                    data_02160080[i + 1] = values[i + 2];
                }
            }
            break;
        }
        if (func_02109444(file) == 0) {
            break;
        }
        row++;
    } while (1);
    if (file) {
        func_021093b0(file);
    }
    switch (mode) {
    case 0:
        *(u32 *)(state + 16) &= ~2;
        if (found) {
            *(u32 *)(state + 16) |= 2;
            return 1;
        }
        break;
    case 1:
        *(u32 *)(state + 16) &= ~2;
        if (found) {
            *(u32 *)(state + 16) |= 2;
            return 1;
        }
        break;
    case 2:
        *(u32 *)(state + 16) &= ~2;
        if (found) {
            *(u32 *)(state + 16) |= 2;
            return 0;
        }
        return 1;
    case 3:
        return 0;
    }
    return 0;
}

/* Test the current action's presence, kind, or turn-slot state for an "ac" script condition. */
s32 func_0202aec4(s32 condition, s32 unusedArgA, s32 unusedArgB, u8 *actor) {
    u8 *scriptContext = *(u8 **)(actor + 0x12c);
    u8 *action = *(u8 **)(scriptContext + 0x18);
    switch (condition) {
    case BATTLE_AC_PRESENT:
        if (action != NULL) {
            return 1;
        }
        break;
    case BATTLE_AC_KIND1:
        if (action != NULL && action[0] == 1) {
            return 1;
        }
        break;
    case BATTLE_AC_KIND7:
        if (action != NULL && action[0] == 7) {
            return 1;
        }
        break;
    case BATTLE_AC_KIND8:
        if (action != NULL && action[0] == 8) {
            return 1;
        }
        break;
    case BATTLE_AC_FIELD7_IS8_SLOT_FIELD1C_CLEAR:
        if (action != NULL && action[7] == 8) {
            u8 *slotInfo = func_0202e548(*(u8 *)(*(u8 **)(scriptContext + 0x1c) + 0x43));
            if (slotInfo[0x1c] == 0) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* Test battle-script conditions against adjacent turn-order runs, script counters and the battle flag. */
s32 func_0202af90(s32 condition, s32 requiredCount, s32 unusedArg, u8 *actor) {
    u8 *scriptContext = *(u8 **)(actor + 0x12c);
    u8 *turnNode, *turnActor, *battleStats, *adjacentNode;
    s16 matchingTurns;
    s32 foundSide0Run;

    switch (condition) {
    case BATTLE_TURN_PREV_SIDE1_BEFORE_SELF:
        turnNode = *(u8 **)(scriptContext + 0x1c);
        matchingTurns = 0;
        if (turnNode != NULL) turnNode = *(u8 **)(turnNode + 0x18);
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] != 1) break;
            if (turnActor == actor) break;
            matchingTurns++;
            turnNode = *(u8 **)(turnNode + 0x18);
        }
        if (requiredCount > matchingTurns) break;
        return 1;
    case BATTLE_TURN_PREV_SIDE1_COUNT:
        turnNode = *(u8 **)(scriptContext + 0x1c);
        matchingTurns = 0;
        if (turnNode != NULL) turnNode = *(u8 **)(turnNode + 0x18);
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] != 1) break;
            matchingTurns++;
            turnNode = *(u8 **)(turnNode + 0x18);
        }
        if (requiredCount > matchingTurns) break;
        return 1;
    case BATTLE_TURN_NEXT_SIDE0_RUN_COUNT:
        turnNode = *(u8 **)(scriptContext + 0x1c);
        matchingTurns = 0;
        foundSide0Run = 0;
        if (turnNode != NULL) turnNode = *(u8 **)(turnNode + 0x1c);
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] == 0) {
                matchingTurns++;
                foundSide0Run = 1;
            } else if (foundSide0Run == 1) {
                break;
            }
            turnNode = *(u8 **)(turnNode + 0x1c);
        }
        if (requiredCount > matchingTurns) break;
        return 1;
    case BATTLE_TURN_NEXT_SIDE1_BEFORE_SELF:
        turnNode = *(u8 **)(scriptContext + 0x1c);
        matchingTurns = 0;
        if (turnNode != NULL) turnNode = *(u8 **)(turnNode + 0x1c);
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] != 1) break;
            if (turnActor == actor) break;
            matchingTurns++;
            turnNode = *(u8 **)(turnNode + 0x1c);
        }
        if (requiredCount > matchingTurns) break;
        return 1;
    case BATTLE_TURN_NEXT_SIDE1_COUNT:
        turnNode = *(u8 **)(*(u8 **)(scriptContext + 0x1c) + 0x1c);
        matchingTurns = 0;
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] != 1) break;
            matchingTurns++;
            turnNode = *(u8 **)(turnNode + 0x1c);
        }
        if (requiredCount > matchingTurns) break;
        return 1;
    case BATTLE_TURN_PREV_EMPTY_OR_SIDE0:
        adjacentNode = *(u8 **)(scriptContext + 0x1c);
        if (adjacentNode == NULL) break;
        adjacentNode = *(u8 **)(adjacentNode + 0x18);
        if (adjacentNode == NULL) return 1;
        turnActor = *(u8 **)(adjacentNode + 0);
        if (*(u8 *)(*(u8 **)(turnActor + 0x118)) != 0) break;
        return 1;
    case BATTLE_TURN_NEXT_EMPTY_OR_SIDE0:
        adjacentNode = *(u8 **)(scriptContext + 0x1c);
        if (adjacentNode == NULL) break;
        adjacentNode = *(u8 **)(adjacentNode + 0x1c);
        if (adjacentNode == NULL) return 1;
        turnActor = *(u8 **)(adjacentNode + 0);
        if (*(u8 *)(*(u8 **)(turnActor + 0x118)) != 0) break;
        return 1;
    case BATTLE_TURN_COUNTER20_MULTIPLE:
        if ((*(u16 *)(scriptContext + 0x20) + 1) % requiredCount != 0) break;
        return 1;
    case BATTLE_TURN_COUNTER20_EQUALS:
        if (*(u16 *)(scriptContext + 0x20) + 1 == requiredCount) return 1;
        break;
    case BATTLE_TURN_SELF_IN_NEXT_SIDE1_RUN:
        adjacentNode = *(u8 **)(scriptContext + 0x1c);
        if (adjacentNode == NULL) break;
        turnNode = *(u8 **)(adjacentNode + 0x1c);
        if (turnNode == NULL) return 0;
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            if (turnActor == actor) return 1;
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] == 0) break;
            turnNode = *(u8 **)(turnNode + 0x1c);
        }
        return 0;
    case BATTLE_TURN_SELF_OUTSIDE_NEXT_SIDE1_RUN:
        adjacentNode = *(u8 **)(scriptContext + 0x1c);
        if (adjacentNode == NULL) break;
        turnNode = *(u8 **)(adjacentNode + 0x1c);
        if (turnNode == NULL) return 1;
        while (turnNode != NULL) {
            turnActor = *(u8 **)(turnNode + 0);
            if (turnActor == actor) return 0;
            battleStats = *(u8 **)(turnActor + 0x118);
            if (battleStats[0] == 0) break;
            turnNode = *(u8 **)(turnNode + 0x1c);
        }
        return 1;
    case BATTLE_TURN_FLAG40_SET:
        if (((u8 *)data_02160080)[0x40] == 1) return 1;
        break;
    case BATTLE_TURN_FLAG40_CLEAR:
        if (((u8 *)data_02160080)[0x40] == 0) return 1;
        break;
    case BATTLE_TURN_COUNTER24_EQUALS:
        if (*(u16 *)(scriptContext + 0x24) + 1 == requiredCount) return 1;
        break;
    case BATTLE_TURN_COUNTER24_AT_LEAST:
        if (*(u16 *)(scriptContext + 0x24) + 1 >= requiredCount) return 1;
        break;
    }
    return 0;
}

void func_0202b398(void) {
    data_02160244->field_70 = 0;
}

s32 func_0202b3b0(s32 cell) {
    /* Return whether the battle grid cell is unoccupied. */
    if (((BattleGridOccupancy *)data_02160244)->occupiedCells & (1 << cell)) {
        return 0;
    }
    return 1;
}

void func_0202b3d4(Unk_0202B3D4 *actor, u8 cell) {
    /* Assign the actor's grid cell and mark that cell occupied. */
    ((BattleGridActor *)actor)->work->cell = cell;
    ((BattleGridOccupancy *)data_02160244)->occupiedCells |= 1 << cell;
}

/* Mark the specified battle grid cell occupied. */
void func_0202b3fc(u8 cell) {
    ((BattleGridOccupancy *)data_02160244)->occupiedCells |= 1 << cell;
}

extern u8 *func_0202c7d8(s32);
extern u8 *data_02160a6c;
/* Mark every grid cell covered by an enemy, including multi-cell footprints. */
void func_0202b41c(void) {
    s32 cell;
    if (data_02160a6c == NULL) {
        return;
    }
    for (cell = 0; cell < BATTLE_GRID_CELL_COUNT; cell++) {
        u8 *enemy = func_0202c7d8((s8)(u8)cell);
        if (enemy != NULL) {
            switch (*(u8 *)(*(u8 **)(enemy + BATTLE_GRID_ACTOR_STATS) + BATTLE_GRID_STATS_FOOTPRINT)) {
            case BATTLE_FOOTPRINT_SINGLE:
                func_0202b3fc(cell);
                break;
            case BATTLE_FOOTPRINT_WIDE:
                func_0202b3fc(cell);
                func_0202b3fc(cell + 1);
                break;
            case BATTLE_FOOTPRINT_TALL:
                func_0202b3fc(cell);
                func_0202b3fc(cell - 3);
                break;
            case BATTLE_FOOTPRINT_SQUARE:
                func_0202b3fc(cell);
                func_0202b3fc(cell - 3);
                func_0202b3fc(cell + 1);
                func_0202b3fc(cell - 2);
                break;
            }
        }
    }
}

