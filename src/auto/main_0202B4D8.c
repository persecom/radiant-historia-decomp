/* 20 functions from 0x0202B4D8 to 0x0202C328 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 seed, multiplier, increment; } RandomState_0202b4d8;
extern RandomState_0202b4d8 gLcgState;
static inline u16 RandomRange_0202b4d8(u16 max) {
 RandomState_0202b4d8 *state=&gLcgState;
 u32 value=state->multiplier*state->seed+state->increment;
 state->seed=value;
 if(max==0) return (u16)(value>>16);
 else return (u16)(((value>>16)*max)>>16);
}
extern u8 data_021461ec[];
extern void func_02005e80(void *,void *,...);
extern void *func_021092d8(void *);
extern s32 func_02092994(void *,s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);

extern u8 *data_02160080;
extern u8 *data_02160a6c;
extern u8 *data_02160244;
extern void func_02026fbc(void);
extern void func_02027004(void *, void *);
extern u8 *func_0203222c(void);
extern u32 data_0214618c[];
extern void *func_0210c594(s32, void *);
extern u32 data_02155c3c;
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_0202e874(void *);
typedef struct { u8 f0, f1, f2, f3; } Node0202bd60;

#pragma optimization_level 4
/* Choose and cache a random target from the selected actor list, filtering AC actors for eligibility. */
u8 *func_0202b4d8(s32 targetList) {
    u8 *selectedActor = 0;
    u16 eligibleCount = 0;
    switch (targetList) {
    case BATTLE_RANDOM_TARGET_LIST_B8: {
        u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
        u16 randomIndex;
        while (actor) {
            eligibleCount++;
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
        }
        if (eligibleCount) {
            randomIndex = 0;
            if (eligibleCount >= 2) {
                randomIndex = RandomRange_0202b4d8(eligibleCount);
            }
            actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
            eligibleCount = 0;
            while (actor) {
                if (eligibleCount == randomIndex) break;
                eligibleCount++;
                actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
            }
            *(u8 **)(data_02160080 + BATTLE_RANDOM_TARGET_CACHE_B8) = actor;
            return actor;
        }
        selectedActor = 0;
        break;
    }
    case BATTLE_RANDOM_TARGET_LIST_AC: {
        u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC);
        u16 randomIndex;
        while (actor) {
            if (*(u32 *)(*(u8 **)(actor + BATTLE_RANDOM_TARGET_ACTOR_DATA) + BATTLE_UNIT_TARGET_ELIGIBILITY)) eligibleCount++;
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
        }
        if (eligibleCount) {
            randomIndex = 0;
            if (eligibleCount >= 2) {
                randomIndex = RandomRange_0202b4d8(eligibleCount);
            }
            actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_AC);
            eligibleCount = 0;
            while (actor) {
                if (*(u32 *)(*(u8 **)(actor + BATTLE_RANDOM_TARGET_ACTOR_DATA) + BATTLE_UNIT_TARGET_ELIGIBILITY)) {
                    if (eligibleCount == randomIndex) break;
                    eligibleCount++;
                }
                actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_AC);
            }
            *(u8 **)(data_02160080 + BATTLE_RANDOM_TARGET_CACHE_AC) = actor;
            return actor;
        }
        selectedActor = 0;
        break;
    }
    }
    return selectedActor;
}
/* Evaluate pending enemy actions, processing at most eleven list entries. */
void func_0202b694(void) {
    u8 *action;
    s32 visitedCount;
    visitedCount = 0;
    action = func_0203222c();
    while (action != NULL) {
        u8 *actor = *(u8 **)(action + 0);
        if (*(u8 *)(*(u8 **)(actor + 0x118)) == 1) {
            if ((*(u16 *)(action + 0xe) & 0x100) == 0) {
                func_02027004(actor, action);
            }
        }
        visitedCount++;
        if (visitedCount > 10) {
            return;
        }
        action = *(u8 **)(action + 0x1c);
    }
}

/* Clear queued-action flag 0x100 and bit zero of each B8 actor's script flags. */
void func_0202b6ec(void) {
    u8 *actionNode = func_0203222c();
    while (actionNode != NULL) {
        *(u16 *)(actionNode + BATTLE_QUEUE_FLAGS) &= 0xfeff;
        actionNode = *(u8 **)(actionNode + 0x1c);
    }
    {
        u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
        if (actor == NULL) {
            return;
        }
        do {
            u8 *script = *(u8 **)(actor + BATTLE_ACTOR_SCRIPT);
            *(u32 *)(script + 0x10) &= ~1;
            actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
        } while (actor != NULL);
    }
}

extern s32 func_0202c658(void *);
/* Run formation scripts for the B8 actor list and collect their flagged grid cells. */
void func_0202b754(void) {
    u8 *actor;
    if (data_02160a6c == 0) return;
    *(u32 *)(data_02160244 + 0xf0) = 0;
    *(u16 *)(data_02160244 + 0xf6) = 0;
    *(u16 *)(data_02160244 + 0xf8) = 0;
    *(u16 *)data_02160080 &= 0xfffe;
    *(u16 *)data_02160080 |= 2;
    actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor) {
        func_02027004(actor, 0);
        if ((*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_SCRIPT) + 0x10) & 2) && actor) {
            s32 gridCell = func_0202c658(actor);
            *(u32 *)(data_02160244 + 0xf0) |= 1 << gridCell;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
    *(u16 *)data_02160080 &= 0xfffd;
    *(u16 *)data_02160080 |= 1;
    if (*(u32 *)(data_02160244 + 0xf0) == 0) data_02160244[0x10a] = 0;
}

extern s32 func_020329a0(void);
extern u8 *func_02032254(u16);
/* Reevaluate enemy action scripts in follow-up mode, then restore normal script mode. */
void func_0202b864(void) {
    u16 actionIndex;
    s32 actionCount;
    if (data_02160a6c == 0) return;
    *(u16 *)data_02160080 &= 0xfffe;
    *(u16 *)data_02160080 |= 4;
    actionCount = func_020329a0();
    for (actionIndex = 0; actionIndex < actionCount; actionIndex++) {
        u8 *actionNode = func_02032254(actionIndex);
        u8 *actor = *(u8 **)actionNode;
        if (**(u8 **)(actor + BATTLE_ACTOR_UNIT) == 1)
            func_02027004(actor, actionNode);
    }
    *(u16 *)data_02160080 &= 0xfffb;
    *(u16 *)data_02160080 |= 1;
}

void func_0202b928(void) {
    /* Enable action evaluation, advance enemy script counters, and evaluate queued enemy actions. */
    *(u16 *)data_02160080 |= BATTLE_AI_ACTION;
    func_02026fbc();
    func_0202b694();
}

/* Evaluate an actor's formation script in preview mode with fresh selection scratch state. */
void func_0202b950(u32 actor) {
    u16 clearActionMask = BATTLE_AI_CLEAR_ACTION;
    s32 zero = 0;
    *(u16 *)data_02160080 &= clearActionMask;
    *(u16 *)data_02160080 |= BATTLE_AI_FORMATION;
    *(u16 *)data_02160080 |= BATTLE_AI_FORMATION_PREVIEW;
    *(u16 *)(data_02160244 + BATTLE_FORMATION_REMAINING_MATCHES) = zero;
    *(u16 *)(data_02160244 + BATTLE_FORMATION_SELECTED_ID) = zero;
    func_02027004(actor, zero);
    *(u16 *)(data_02160244 + BATTLE_FORMATION_REMAINING_MATCHES) = zero;
    *(u16 *)(data_02160244 + BATTLE_FORMATION_SELECTED_ID) = zero;
    *(u16 *)data_02160080 &= clearActionMask - 1;
    *(u16 *)data_02160080 &= clearActionMask - 7;
    *(u16 *)data_02160080 |= BATTLE_AI_ACTION;
}

void func_0202ba04(u32 actor) {
    /* Evaluate the actor's battle AI with temporary mode flags and cleared scratch fields. */
    u16 clearPrimaryModeMask = 0xfffe;
    s32 zero = 0;
    *(u16 *)data_02160080 &= clearPrimaryModeMask;
    *(u16 *)data_02160080 |= 2;
    *(u16 *)data_02160080 |= 0x10;
    *(u16 *)(data_02160244 + BATTLE_IDLE_RESET_FIELD_F8) = zero;
    *(u16 *)(data_02160244 + 0xf6) = zero;
    func_02027004(actor, zero);
    *(u16 *)(data_02160244 + BATTLE_IDLE_RESET_FIELD_F8) = zero;
    *(u16 *)(data_02160244 + 0xf6) = zero;
    *(u16 *)data_02160080 &= clearPrimaryModeMask - 1;
    *(u16 *)data_02160080 &= clearPrimaryModeMask - 0xf;
    *(u16 *)data_02160080 |= 1;
}

/* Load four triples and two scalar battle-grid parameters from _Grid.csv. */
void func_0202bab8(void) { void *csv; u16 *gridParameters; u32 defaultValue; u8 path[32]; gridParameters=func_0210c594(0x40,(void *)data_02155c3c); func_02005e80(path,data_021461ec); csv=func_021092d8(path); defaultValue=0;
gridParameters[0]=func_02092994(csv,defaultValue);
gridParameters[1]=func_02092994(csv,defaultValue);
gridParameters[2]=func_02092994(csv,defaultValue);
func_02109444(csv);
gridParameters[3]=func_02092994(csv,defaultValue);
gridParameters[4]=func_02092994(csv,defaultValue);
gridParameters[5]=func_02092994(csv,defaultValue);
func_02109444(csv);
gridParameters[6]=func_02092994(csv,defaultValue);
gridParameters[7]=func_02092994(csv,defaultValue);
gridParameters[8]=func_02092994(csv,defaultValue);
func_02109444(csv);
gridParameters[9]=func_02092994(csv,defaultValue);
gridParameters[10]=func_02092994(csv,defaultValue);
gridParameters[11]=func_02092994(csv,defaultValue);
func_02109444(csv);
*(u16 *)(data_02160244+0x140)=func_02092994(csv,defaultValue); func_02109444(csv); *(u16 *)(data_02160244+0x142)=func_02092994(csv,defaultValue); func_02109444(csv); if(csv) func_021093b0(csv); *(void **)(data_02160244+0x13c)=gridParameters; }

/* Allocate a grid cell, initialize its world position, and create its occupant list. */
u8 *func_0202bc44(s32 cellIndex) {
    u8 *cell;
    s16 coordinateIndex = cellIndex * 2;
    cell = func_0210c594(BATTLE_GRID_CELL_BYTES, data_02155c3c);
    cell[BATTLE_GRID_CELL_INDEX] = cellIndex;
    cell[BATTLE_GRID_CELL_COLUMN] = 0;
    if ((u32)cellIndex <= 8) cell[BATTLE_GRID_CELL_COLUMN] = cellIndex / 3 + 1;
    {
        s32 x = data_0214618c[coordinateIndex], z = ((volatile s32 *)data_0214618c)[coordinateIndex + 1];
        *(u32 *)(cell + BATTLE_GRID_CELL_X) = x << 12;
        *(u32 *)(cell + BATTLE_GRID_CELL_Y) = BATTLE_GRID_CELL_HEIGHT;
        *(u32 *)(cell + BATTLE_GRID_CELL_Z) = z << 12;
    }
    func_021167ac(cell + BATTLE_GRID_CELL_OCCUPANTS, BATTLE_GRID_CELL_LIST_LINK);
    return cell;
}

#pragma opt_propagation off
/* Write a battle grid cell's fixed-point world position. */
void func_0202bcd4(u32 *__restrict position, s32 cellIndex) {
    s16 coordinateIndex = cellIndex * 2;
    u32 z = data_0214618c[coordinateIndex + 1] << 12;
    u32 x = data_0214618c[coordinateIndex] << 12;
    position[0] = x;
    position[2] = z;
    position[1] = BATTLE_GRID_CELL_HEIGHT;
}
#pragma opt_propagation on
/* Free all occupant nodes, clear the cell's trap, and release the grid cell. */
void func_0202bd08(u8 *cell) {
    u8 *occupant = *(u8 **)(cell + BATTLE_GRID_CELL_OCCUPANTS);
    while (occupant != NULL) {
        linked_list_remove(cell + BATTLE_GRID_CELL_OCCUPANTS, occupant);
        if (occupant != NULL) {
            func_0210c5dc(occupant);
        }
        occupant = *(u8 **)(cell + BATTLE_GRID_CELL_OCCUPANTS);
    }
    func_0202e874(cell);
    if (cell != NULL) {
        func_0210c5dc(cell);
    }
}

/* Allocate and register a battle footprint with its initial cell and shape. */
s8 *func_0202bd60(s32 cellIndex, s32 footprintShape) {
    s8 *footprint = func_0210c594(BATTLE_FOOTPRINT_BYTES, data_02155c3c);
    footprint[BATTLE_FOOTPRINT_CELL] = cellIndex;
    footprint[BATTLE_FOOTPRINT_SHAPE] = footprintShape;
    footprint[BATTLE_FOOTPRINT_UNK3] = 0;
    footprint[BATTLE_FOOTPRINT_UNK2] = -1;
    func_021167f0(data_02160244 + BATTLE_FOOTPRINT_LIST, footprint);
    return footprint;
}

/* Unlink a battle footprint from the registry and free its storage. */
void func_0202bdbc(void *footprint) {
    linked_list_remove(data_02160244 + BATTLE_FOOTPRINT_LIST, footprint);
    if (footprint != NULL) {
        func_0210c5dc(footprint);
    }
}

/* Add an actor and its footprint part to a battle-grid cell's occupant list. */
void *func_0202bdf0(void *actor, u32 cellIndex, u8 footprintPart) {
    u8 *cell = NULL;
    if (cellIndex <= 0xb) {
        u8 *occupant;
        cell = *(u8 **)(data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
        *(u8 *)(cell + BATTLE_GRID_CELL_OCCUPANT_COUNT) += 1;
        occupant = func_0210c594(0x10, (void *)data_02155c3c);
        *(void **)(occupant + BATTLE_GRID_OCCUPANT_ACTOR) = actor;
        *(u8 *)(occupant + 4) = footprintPart;
        func_021167f0(cell + BATTLE_GRID_CELL_OCCUPANTS, occupant);
    }
    return cell;
}

/* Remove an actor's occupant node from the specified battle-grid cell. */
void func_0202be58(void *actor, u32 cellIndex) {
    u8 *cell;
    u8 *occupant;
    if (cellIndex > 0xb) {
        return;
    }
    cell = *(u8 **)(data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
    *(u8 *)(cell + BATTLE_GRID_CELL_OCCUPANT_COUNT) -= 1;
    occupant = *(u8 **)(cell + BATTLE_GRID_CELL_OCCUPANTS);
    while (occupant != NULL) {
        if (*(void **)(occupant + BATTLE_GRID_OCCUPANT_ACTOR) == actor) {
            break;
        }
        occupant = *(u8 **)(occupant + BATTLE_GRID_OCCUPANT_NEXT);
    }
    linked_list_remove(cell + BATTLE_GRID_CELL_OCCUPANTS, occupant);
    if (occupant != NULL) {
        func_0210c5dc(occupant);
    }
}

extern void func_021167f0(void *, void *);
/* Remove an actor from every battle-grid cell it occupies. */
void func_0202bec8(void *actor) {
    u8 cellIndex;
    for (cellIndex = 0; cellIndex < BATTLE_GRID_OCCUPANCY_SLOT_COUNT; cellIndex++) {
        if (func_0202bf08(actor, cellIndex)) {
            func_0202be58(actor, cellIndex);
        }
    }
}

/* Test whether the selected battle-grid cell contains the actor. */
s32 func_0202bf08(void *actor, u32 cellIndex) {
    u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
    u8 *occupant = *(u8 **)(cell + BATTLE_GRID_CELL_OCCUPANTS);
    while (occupant != NULL) {
        if (*(void **)(occupant + BATTLE_GRID_OCCUPANT_ACTOR) == actor) {
            return 1;
        }
        occupant = *(u8 **)(occupant + BATTLE_GRID_OCCUPANT_NEXT);
    }
    return 0;
}

/* Test whether a cell contains the requested unit with neither status bit 0x10 nor 0x20 set. */
s32 func_0202bf4c(u16 unitId, u32 cellIndex) {
    u8 *cell = *(u8 **)(data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
    u8 *occupant = *(u8 **)(cell + BATTLE_GRID_CELL_OCCUPANTS);
    while (occupant != NULL) {
        u8 *actor = *(u8 **)(occupant + BATTLE_GRID_OCCUPANT_ACTOR);
        if (actor != NULL) {
            u32 statusFlags = *(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_SETUP_UNIT_STATUS);
            if ((statusFlags & 0x30) == 0 && *(u16 *)(actor + BATTLE_ACTOR_UNIT_ID) == unitId) {
                return 1;
            }
        }
        occupant = *(u8 **)(occupant + BATTLE_GRID_OCCUPANT_NEXT);
    }
    return 0;
}

extern void func_020020f8(s32 *, s32 *, s32 *);
/* Register the actor in its footprint cells and position it at their center, retaining the three-cell average for 2x2 footprints. */
void func_0202bfa8(u8 *actor, s32 anchorCell) {
    u8 *battleAction = *(u8 **)(actor + 0x128);
    u8 *gridPlacement = *(u8 **)(battleAction + 0x54);
    s32 positionSum[3];
    u8 *cell;
    u8 cellIndex;

    if (actor == NULL) {
        return;
    }

    switch (*(s8 *)(gridPlacement + 1)) {
    case BATTLE_GRID_SHAPE_1x1:
        cell = func_0202bdf0(actor, anchorCell, 0);
        *(s32 *)(actor + 0) = *(s32 *)(cell + 4);
        *(s32 *)(actor + 4) = *(s32 *)(cell + 8);
        *(s32 *)(actor + 8) = *(s32 *)(cell + 0xc);
        *(s32 *)(gridPlacement + 0x18) = *(s32 *)(cell + 4);
        *(s32 *)(gridPlacement + 0x1c) = *(s32 *)(cell + 8);
        *(s32 *)(gridPlacement + 0x20) = *(s32 *)(cell + 0xc);
        break;
    case BATTLE_GRID_SHAPE_2H:
        if ((anchorCell % BATTLE_GRID_WIDTH) + 1 > 2) {
            return;
        }
        cell = func_0202bdf0(actor, anchorCell, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, (u8)(anchorCell + 1), 2);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        *(s32 *)(actor + 0) = positionSum[0] / 2;
        *(s32 *)(actor + 4) = positionSum[1] / 2;
        *(s32 *)(actor + 8) = positionSum[2] / 2;
        *(s32 *)(gridPlacement + 0x18) = *(s32 *)(actor + 0);
        *(s32 *)(gridPlacement + 0x1c) = *(s32 *)(actor + 4);
        *(s32 *)(gridPlacement + 0x20) = *(s32 *)(actor + 8);
        break;
    case BATTLE_GRID_SHAPE_2V:
        if ((anchorCell / BATTLE_GRID_WIDTH) - 1 < 0) {
            return;
        }
        cell = func_0202bdf0(actor, anchorCell, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, (u8)(anchorCell - 3), 1);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        *(s32 *)(actor + 0) = positionSum[0] / 2;
        *(s32 *)(actor + 4) = positionSum[1] / 2;
        *(s32 *)(actor + 8) = positionSum[2] / 2;
        *(s32 *)(gridPlacement + 0x18) = *(s32 *)(actor + 0);
        *(s32 *)(gridPlacement + 0x1c) = *(s32 *)(actor + 4);
        *(s32 *)(gridPlacement + 0x20) = *(s32 *)(actor + 8);
        break;
    case BATTLE_GRID_SHAPE_2x2:
        if ((anchorCell / BATTLE_GRID_WIDTH) - 1 < 0) {
            return;
        }
        if ((anchorCell % BATTLE_GRID_WIDTH) + 1 > 2) {
            return;
        }
        cell = func_0202bdf0(actor, anchorCell, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, (u8)(anchorCell - 3), 1);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        cell = func_0202bdf0(actor, (u8)(anchorCell + 1), 2);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        func_0202bdf0(actor, (u8)(anchorCell - 2), 3);
        *(s32 *)(actor + 0) = positionSum[0] / 3;
        *(s32 *)(actor + 4) = positionSum[1] / 3;
        *(s32 *)(actor + 8) = positionSum[2] / 3;
        *(s32 *)(gridPlacement + 0x18) = *(s32 *)(actor + 0);
        *(s32 *)(gridPlacement + 0x1c) = *(s32 *)(actor + 4);
        *(s32 *)(gridPlacement + 0x20) = *(s32 *)(actor + 8);
        break;
    case BATTLE_GRID_SHAPE_NONE:
        cell = func_0202bdf0(actor, anchorCell, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        *(s32 *)(actor + 0) = positionSum[0];
        *(s32 *)(actor + 4) = positionSum[1];
        *(s32 *)(actor + 8) = positionSum[2];
        *(s32 *)(gridPlacement + 0x18) = *(s32 *)(actor + 0);
        *(s32 *)(gridPlacement + 0x1c) = *(s32 *)(actor + 4);
        *(s32 *)(gridPlacement + 0x20) = *(s32 *)(actor + 8);
        for (cellIndex = 0; cellIndex < 9; cellIndex++) {
            if (anchorCell != cellIndex) {
                func_0202bdf0(actor, cellIndex, 4);
            }
        }
        break;
    }
}

