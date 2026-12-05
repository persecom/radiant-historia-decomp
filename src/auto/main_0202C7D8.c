/* 14 functions from 0x0202C328 to 0x0202CD5C (main), found by ds-decomp. */
#include "common.h"

extern u8 **data_02160244;
extern void *func_0205bad4(void *);
extern u8 *func_02032b98(void *, void *, s32);
extern u8 *data_02160a6c;
extern u32 func_0202ea28(u8, s16);
static inline void mark_first_c950(u8 *node) {
 if(node) {
  u8 *p;
  *(u16 *)(node+4)|=0x20;
  p=*(u8 **)(*(u8 **)node+0x118);
  if(*(u32 *)(p+0x8c)&8) *(u32 *)(p+0x8c)|=0x800;
 }
}

/* Return the first cell occupant's actor only for its primary footprint part. */
u8 *func_0202c7d8(s32 cellIndex) {
    u8 *occupant = NULL;
    if (cellIndex >= 0) {
        if (cellIndex <= BATTLE_GRID_LAST_CELL) {
            u8 *cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
            occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
        }
    }
    if (occupant != NULL && *(u8 *)(occupant + BATTLE_OCCUPANT_PART) == 0) {
        return *(u8 **)occupant;
    }
    return NULL;
}

/* Return the first actor occupying one of the nine regular battle cells. */
u8 *func_0202c820(u32 cellIndex) {
    u8 *occupant = NULL;
    if (cellIndex <= BATTLE_GRID_LAST_CELL) {
        u8 *cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
        occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
    }
    return occupant ? *(u8 **)occupant : NULL;
}

/* Return the cell's first actor only when bit 1 of its unit field 0x64 is set. */
u8 *func_0202c850(u32 cellIndex) {
    u8 *occupant = NULL;
    if (cellIndex <= BATTLE_GRID_LAST_CELL) {
        u8 *cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
        occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
    }
    if (occupant != NULL && *(u8 **)occupant != NULL &&
        (*(u8 *)(*(u8 **)(*(u8 **)occupant + BATTLE_ACTOR_UNIT) + 0x64) & 2)) {
        return *(u8 **)occupant;
    }
    return NULL;
}

/* Find a cell occupant absent from the action's targets, excluding one actor. */
u32 func_0202c898(u32 gridCell, void *actionState, u32 excludedActor) {
    u32 zero = 0;
    u8 *cell;
    u8 *occupant;
    u8 *target;
    u32 actor;
    if (gridCell > BATTLE_GRID_LAST_CELL) goto fail;
    cell = *(u8 **)((u8 *)data_02160244 + gridCell * 4 + BATTLE_GRID_CELL_TABLE);
    occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
    if (occupant == NULL) goto fail;
    do {
        actor = *(u32 *)(occupant + 0);
        target = func_0205bad4(actionState);
        while (target != NULL) {
            if (actor == *(u32 *)(target + BATTLE_TARGET_ACTOR)) {
                actor = zero;
            }
            target = *(u8 **)(target + BATTLE_TARGET_NEXT);
        }
        if (actor != 0 && actor != excludedActor) {
            return actor;
        }
        occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
    } while (occupant != NULL);
fail:
    return 0;
}

/* Return the first actor occupying a battle cell, including cells 9 through 11. */
u8 *func_0202c920(u32 cellIndex) {
    u8 *occupant = NULL;
    if (cellIndex <= 0xb) {
        u8 *cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
        occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
    }
    return occupant ? *(u8 **)occupant : NULL;
}

void func_0202c950(u32 requestedCells, void *targetList, s32 actorFilter) {
    /* Expand occupied grid footprints and append matching actors to the target list. */
    u8 *occupant;
    u8 *battleActor=*(u8 **)(data_02160a6c+0xb8);
    u32 coveredCells;
    u32 sourceCell,targetCell;
    s32 zero=0;
    while(battleActor) {
        if(battleActor && *(u8 **)(battleActor+0x118)) {
            u8 *actorState=*(u8 **)(battleActor+0x118);
            *(u32 *)(actorState+0x8c)&=~0x800;
        }
        battleActor=*(u8 **)(battleActor+0x174);
    }
    coveredCells=0;
    for(sourceCell=0;sourceCell<9;sourceCell++) {
        if(requestedCells&(1<<sourceCell)) {
            occupant=*(u8 **)(data_02160244[sourceCell+2]+BATTLE_CELL_OCCUPANT_LIST);
            while(occupant) {
                u8 *actor=*(u8 **)occupant;
                if(actor) {
                    if(occupant[BATTLE_OCCUPANT_PART]==0) coveredCells|=func_0202ea28((*(u8 **)(actor+0x118))[0x54],(s16)sourceCell);
                    else if(occupant[BATTLE_OCCUPANT_PART]==1) coveredCells|=func_0202ea28((*(u8 **)(actor+0x118))[0x54],(s16)(sourceCell+3));
                    else if(occupant[BATTLE_OCCUPANT_PART]==2) coveredCells|=func_0202ea28((*(u8 **)(actor+0x118))[0x54],(s16)(sourceCell-1));
                    else if(occupant[BATTLE_OCCUPANT_PART]==3) coveredCells|=func_0202ea28((*(u8 **)(actor+0x118))[0x54],(s16)(sourceCell+2));
                    else if(occupant[BATTLE_OCCUPANT_PART]==4) coveredCells|=BATTLE_GRID_ALL_CELLS_MASK;
                }
                occupant=*(u8 **)(occupant+BATTLE_OCCUPANT_NEXT);
            }
        }
    }
    for(targetCell=0;targetCell<9;targetCell++) {
        u8 *firstTarget;
        s32 targetCount=0;
        firstTarget=NULL;
        if(coveredCells&(1<<targetCell)) {
            occupant=*(u8 **)(data_02160244[targetCell+2]+BATTLE_CELL_OCCUPANT_LIST);
            while(occupant) {
                u8 *actor=*(u8 **)occupant;
                u8 *actorInfo=*(u8 **)(actor+0x124);
                if(actorFilter==BATTLE_TARGET_FILTER_ANY) {
                    if(actor) {
                        if(targetCount==0) firstTarget=func_02032b98(targetList,actor,zero);
                        else {
                            mark_first_c950(firstTarget);
                            func_02032b98(targetList,actor,1);
                        }
                        targetCount++;
                    }
                }
                else {
                    if(actor && *(s16 *)(actorInfo+2)==actorFilter) {
                        if(targetCount==0) firstTarget=func_02032b98(targetList,actor,zero);
                        else {
                            mark_first_c950(firstTarget);
                            func_02032b98(targetList,actor,1);
                        }
                        targetCount++;
                    }
                }
                occupant=*(u8 **)(occupant+BATTLE_OCCUPANT_NEXT);
            }
        }
    }
}

void func_0202cbf8(u32 requestedCells, void *targetList) {
    /* Append actors with a nonzero state field at 0x70 from selected cells 9 through 11. */
    u8 *occupant;
    u32 cellIndex;
    u32 zero = 0;
    u32 one = 1;
    for (cellIndex = 9; cellIndex <= 0xb; cellIndex++) {
        if (requestedCells & (one << cellIndex)) {
            occupant = *(u8 **)(data_02160244[cellIndex + 2] + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                u8 *actor = *(u8 **)(occupant + 0);
                if (actor != NULL && *(void **)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + 0x70) != NULL) {
                    func_02032b98(targetList, actor, zero);
                }
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
}

u32 func_0202cc74(u32 selectedCells) {
    /* Return bits for cells 9 through 11 containing an actor with nonzero unit field 0x70. */
    u8 *occupant;
    u32 cellIndex;
    u32 occupiedCells = 0;
    for (cellIndex = 9; cellIndex <= 11; cellIndex++) {
        if (selectedCells & (1 << cellIndex)) {
            occupant = *(u8 **)(data_02160244[2 + cellIndex] + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                u8 *actor = *(u8 **)occupant;
                if (actor != NULL) {
                    u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
                    if (*(u32 *)(unit + 0x70) != 0) {
                        occupiedCells |= (u16)(1 << (cellIndex - 9));
                    }
                }
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
    return occupiedCells;
}

/* Append every occupant of the selected off-grid cells 9 through 11 to the action targets. */
void func_0202ccec(u32 requestedCells, void *action) {
    u8 *occupant;
    u32 cellIndex;
    for (cellIndex = 9; cellIndex <= 11; cellIndex++) {
        if (requestedCells & (1 << cellIndex)) {
            occupant = *(u8 **)(data_02160244[2 + cellIndex] + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                void *actor = *(void **)occupant;
                if (actor != NULL) {
                    func_02032b98(action, actor, 0);
                }
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
}

