/* 16 functions from 0x0202DD04 to 0x0202EC9C (main), found by ds-decomp. */
#include "common.h"
#include "battle_cell_trap.h"

static inline u8 *list_end_dd04(u8 *node) {
 u8 *p;
 if(node==NULL) return NULL;
 p=node;
 do { p=*(u8 **)(p+0xc); } while(p);
 return p;
}

extern u8 *data_02160a6c;
extern u8 **data_02160244;
extern u8 *func_0202c5a0(u8 *);
extern u32 func_0202e98c(u32, u32);

extern s32 battle_grid_cell_conflict(s32,u8);
extern s32 battle_grid_try_nudge(void *,s32,s32);
extern s32 battle_grid_try_shift(void *,s32,s32);
extern void battle_grid_place_on_axes(void *,void *,s32);
extern void linked_list_remove(void *,void *);
s32 battle_grid_resolve_moves(void) {
    /* Place pending units on the 3x3 battle grid; return 1 if any stay unplaced. */
    u8 *base = (u8 *)data_02160244;
    u8 *node = *(u8 **)(base + 0x44);
    s32 result = 0;
    s32 taken = BATTLE_GRID_TAKEN;
    s32 free_slot = BATTLE_GRID_FREE;

    while (node) {
        s8 cell;
        u8 *slot;
        s32 old = *(s8 *)(node + 2);
        cell = *(s8 *)node;
        if (cell == old && *(s8 *)(base + 0x38 + old) == free_slot) {
            base[0x38 + old] = taken;
            *(s8 *)(node + 3) = free_slot;
        } else if (*(s8 *)((slot = base + cell) + 0x38) == free_slot) {
            switch (*(s8 *)(node + 1)) {
            case BATTLE_GRID_SHAPE_1x1:
                if (!battle_grid_cell_conflict(cell, (u8)*(s16 *)(node + 0x24))) {
                    slot[0x38] = taken;
                    node[2] = cell;
                    *(s8 *)(node + 3) = free_slot;
                }
                break;
            case BATTLE_GRID_SHAPE_2H: {
                s8 right = cell + 1;
                if (cell % 3 <= 1 && *(s8 *)(slot + 0x39) == free_slot &&
                    !battle_grid_cell_conflict(cell, (u8)*(s16 *)(node + 0x24)) &&
                    !battle_grid_cell_conflict(right, (u8)*(s16 *)(node + 0x24))) {
                    base[0x38 + *(s8 *)node] = taken;
                    base[0x38 + right] = taken;
                    node[2] = *(s8 *)node;
                    *(s8 *)(node + 3) = free_slot;
                }
                break;
            }
            case BATTLE_GRID_SHAPE_2V: {
                s8 above = cell - 3;
                u8 *above_slot;
                if (cell / 3 >= 1 && *(s8 *)((above_slot = base + above) + 0x38) == free_slot &&
                    !battle_grid_cell_conflict(cell, (u8)*(s16 *)(node + 0x24)) &&
                    !battle_grid_cell_conflict(above, (u8)*(s16 *)(node + 0x24))) {
                    base[0x38 + *(s8 *)node] = taken;
                    above_slot[0x38] = taken;
                    node[2] = *(s8 *)node;
                    *(s8 *)(node + 3) = free_slot;
                }
                break;
            }
            case BATTLE_GRID_SHAPE_2x2: {
                s8 above = cell - 3, diag = cell - 2, right = cell + 1;
                u8 *above_slot, *diag_slot, *right_slot;
                if (cell / 3 >= 1 && cell % 3 <= 1 &&
                    *(s8 *)((above_slot = base + above) + 0x38) == free_slot &&
                    *(s8 *)((diag_slot = base + diag) + 0x38) == free_slot &&
                    *(s8 *)((right_slot = base + right) + 0x38) == free_slot &&
                    !battle_grid_cell_conflict(cell, (u8)*(s16 *)(node + 0x24)) &&
                    !battle_grid_cell_conflict(above, (u8)*(s16 *)(node + 0x24)) &&
                    !battle_grid_cell_conflict(diag, (u8)*(s16 *)(node + 0x24)) &&
                    !battle_grid_cell_conflict(right, (u8)*(s16 *)(node + 0x24))) {
                    base[0x38 + *(s8 *)node] = taken;
                    above_slot[0x38] = taken;
                    diag_slot[0x38] = taken;
                    right_slot[0x38] = taken;
                    node[2] = *(s8 *)node;
                    *(s8 *)(node + 3) = free_slot;
                }
                break;
            }
            case BATTLE_GRID_SHAPE_NONE:
                break;
            }
        }
        node = *(u8 **)(node + 0xc);
    }

    {
        u8 *p;
        node = *(u8 **)(base + 0x44);
        if (node && (p = node)) {
            do {
                p = *(u8 **)(p + 0xc);
            } while (p);
        }
        while (node) {
            if (*(s8 *)(node + 3) != BATTLE_GRID_PLACED &&
                !battle_grid_try_nudge(node, 255, 0) &&
                !battle_grid_try_nudge(node, 0, 1) &&
                !battle_grid_try_nudge(node, 1, 1) &&
                !battle_grid_try_nudge(node, 2, 1) &&
                !battle_grid_try_nudge(node, 0, 2) &&
                !battle_grid_try_nudge(node, 1, 2) &&
                !battle_grid_try_nudge(node, 2, 2))
                node[3] = BATTLE_GRID_BLOCKED;
            node = *(u8 **)(node + 0xc);
        }
        node = *(u8 **)(base + 0x44);
        if (node && (p = node)) {
            do {
                p = *(u8 **)(p + 0xc);
            } while (p);
        }
        while (node) {
            if (*(s8 *)(node + 3) == BATTLE_GRID_BLOCKED &&
                !battle_grid_try_shift(node, 255, 0) &&
                !battle_grid_try_shift(node, 0, 1) &&
                !battle_grid_try_shift(node, 1, 1) &&
                !battle_grid_try_shift(node, 2, 1) &&
                !battle_grid_try_shift(node, 0, 2) &&
                !battle_grid_try_shift(node, 1, 2))
                battle_grid_try_shift(node, 2, 2);
            node = *(u8 **)(node + 0xc);
        }
    }

    node = *(u8 **)(base + 0x44);
    while (node) {
        if (*(s8 *)(node + 3) != BATTLE_GRID_PLACED)
            battle_grid_place_on_axes(base, node, *(s8 *)node);
        node = *(u8 **)(node + 0xc);
    }

    node = *(u8 **)(base + 0x44);
    while (node) {
        if (*(s8 *)(node + 3) != BATTLE_GRID_PLACED)
            result = 1;
        node = *(u8 **)(node + 0xc);
    }

    node = *(u8 **)(base + 0x44);
    while (node) {
        u8 *next = *(u8 **)(node + 0xc);
        func_021168f8((u8 *)data_02160244 + 0x44, node);
        node = next;
    }

    node = *(u8 **)(base + 0x44);
    while (node)
        node = *(u8 **)(node + 0xc);
    return result;
}

/* Find the first actor with an enabled unit on the selected battle side. */
s32 func_0202e260(u32 side) {
    u8 *occupant;
    u32 cellIndex;
    u32 firstCell;
    u32 endCell;
    if (side == 0) {
        firstCell = 0;
        endCell = 9;
    } else if (side == 1) {
        firstCell = 9;
        endCell = 12;
    }
    for (cellIndex = firstCell; cellIndex < endCell; cellIndex++) {
        u8 *cell = data_02160244[2 + cellIndex];
        occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
        while (occupant != NULL) {
            u8 *actor = *(u8 **)(occupant + 0);
            if (actor != NULL && *(u8 **)(actor + BATTLE_ACTOR_UNIT) != NULL) {
                if (*(u8 **)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_STATUS_ENABLED) != NULL) {
                    return (s32)actor;
                }
            }
            occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
        }
    }
    return 0;
}

u8 *func_0202e2e8(void) {
    /* Select the eligible living actor with least HP, preferring earlier grid rows. */
    {
        u8 *node;
        u8 *target = NULL;
        s32 lowestHp = 999999999;
        u32 cellIndex;
        for (cellIndex = 0; cellIndex < 3; cellIndex++) {
            node = *(u8 **)(data_02160244[2+cellIndex]+BATTLE_CELL_OCCUPANT_LIST);
            while(node != NULL) {
                u8 *actor = *(u8 **)node;
                if(actor != NULL && *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET) != NULL) {
                    u8 *unit = *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET);
                    s32 hp = *(s32 *)(unit+BATTLE_UNIT_HP);
                    if(hp <= lowestHp && hp >= 1 && *(u32 *)(unit+BATTLE_UNIT_TARGET_ELIGIBILITY) != 0) { lowestHp=hp; target=actor; }
                }
                node = *(u8 **)(node+0xc);
            }
        }
        if(target != NULL) return target;
    }
    {
        u8 *node;
        u8 *target = NULL;
        s32 lowestHp = 999999999;
        u32 cellIndex;
        for (cellIndex = 3; cellIndex < 6; cellIndex++) {
            node = *(u8 **)(data_02160244[2+cellIndex]+BATTLE_CELL_OCCUPANT_LIST);
            while(node != NULL) {
                u8 *actor = *(u8 **)node;
                if(actor != NULL && *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET) != NULL) {
                    u8 *unit = *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET);
                    s32 hp = *(s32 *)(unit+BATTLE_UNIT_HP);
                    if(hp <= lowestHp && hp >= 1 && *(u32 *)(unit+BATTLE_UNIT_TARGET_ELIGIBILITY) != 0) { lowestHp=hp; target=actor; }
                }
                node = *(u8 **)(node+0xc);
            }
        }
        if(target != NULL) return target;
    }
    {
        u8 *node;
        u8 *target = NULL;
        s32 lowestHp = 999999999;
        u32 cellIndex;
        for (cellIndex = 6; cellIndex < 9; cellIndex++) {
            node = *(u8 **)(data_02160244[2+cellIndex]+BATTLE_CELL_OCCUPANT_LIST);
            while(node != NULL) {
                u8 *actor = *(u8 **)node;
                if(actor != NULL && *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET) != NULL) {
                    u8 *unit = *(u8 **)(actor+BATTLE_ACTOR_UNIT_OFFSET);
                    s32 hp = *(s32 *)(unit+BATTLE_UNIT_HP);
                    if(hp <= lowestHp && hp >= 1 && *(u32 *)(unit+BATTLE_UNIT_TARGET_ELIGIBILITY) != 0) { lowestHp=hp; target=actor; }
                }
                node = *(u8 **)(node+0xc);
            }
        }
        if(target != NULL) return target;
    }
    return NULL;
}

s32 func_0202e468(void) {
    /* Return the first living actor occupying the enemy grid, or zero if none remain. */
    u8 *occupant;
    u32 cellIndex;
    for (cellIndex = 0; cellIndex < 9; cellIndex++) {
        u8 *cell = data_02160244[2 + cellIndex];
        occupant = *(u8 **)(cell + BATTLE_CELL_OCCUPANT_LIST);
        while (occupant != NULL) {
            u8 *actor = *(u8 **)occupant;
            if (actor != NULL && *(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) != NULL) {
                if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) + BATTLE_UNIT_HP) >= 1) return (s32)actor;
            }
            occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
        }
    }
    return 0;
}

void func_0202e4cc(void) {
    /* Restore each battle actor's position from its battle-state position. */
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        u8 *savedPosition = func_0202c5a0(actor);
        *(u32 *)(actor + 0) = *(u32 *)(savedPosition + 0);
        *(u32 *)(actor + 4) = *(u32 *)(savedPosition + 4);
        *(u32 *)(actor + 8) = *(u32 *)(savedPosition + 8);
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
}

extern void func_0202bcd4();
extern void func_0202eac4(u32, u16);
/* Set an enemy actor's footprint center to the selected grid cell's position. */
void func_0202e518(u8 *actor, s32 cellIndex) {
    u8 *footprint = *(u8 **)(*(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE) + BATTLE_FOOTPRINT_STATE);
    if (actor != NULL && **(u8 **)(actor + BATTLE_ACTOR_UNIT) == 0) {
        func_0202bcd4(footprint + BATTLE_FOOTPRINT_CENTER_X, cellIndex);
    }
}

/* Return the battle cell record for a valid enemy-grid or party cell index. */
u8 *func_0202e548(u32 cellIndex) {
    return (cellIndex <= BATTLE_GRID_OCCUPANCY_SLOT_COUNT - 1) ? *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE) : NULL;
}

void func_0202e568(u32 cellMask) {
    /* Set bit 12 on actors in selected enemy-grid cells and their companion parts. */
    u8 *occupant;
    u32 cellIndex;
    for (cellIndex = 0; cellIndex < 9; cellIndex++) {
        if (cellMask & (1 << cellIndex)) {
            occupant = *(u8 **)(data_02160244[2 + cellIndex] + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                u8 *actor = *(u8 **)(occupant + 0);
                *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
                func_0202eac4(0, *(u16 *)(actor + ACTOR_LINKED_PART_KIND));
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
}

extern void func_0202fad8(u32);
extern void func_0210c5dc(void *);
extern void func_02064c80(u32);
extern void func_02031534(u8 *);
extern void func_02030b7c(void *, s32, s32);
void func_0202e5d8(u32 cellMask) {
    /* Clear field 0x192 and set actor flag 0x1000 in selected party cells (9 through 11). */
    u8 *occupant;
    u32 cellIndex;
    for (cellIndex = 9; cellIndex < 12; cellIndex++) {
        if (cellMask & (1 << cellIndex)) {
            occupant = *(u8 **)(data_02160244[2 + cellIndex] + BATTLE_CELL_OCCUPANT_LIST);
            while (occupant != NULL) {
                u8 *actor = *(u8 **)(occupant + 0);
                *(u8 *)(actor + 0x192) = 0;
                *(u32 *)(actor + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
                occupant = *(u8 **)(occupant + BATTLE_OCCUPANT_NEXT);
            }
        }
    }
}

extern s32 func_0202b3b0(u8);
/* Check whether an actor's footprint fits at a cell, discounting its current cells. */
s32 func_0202e63c(u8 *actor, u32 targetCell) {
    u8 *footprint = *(u8 **)(*(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE) + BATTLE_FOOTPRINT_STATE);
    u8 freeCellCount;
    u32 occupiedCells;

    if (actor == NULL) {
        return 0;
    }
    switch (*(s8 *)(footprint + 1)) {
    case BATTLE_FOOTPRINT_SINGLE:
        return func_0202b3b0((u8)targetCell);
    case BATTLE_FOOTPRINT_WIDE:
        occupiedCells = *(u32 *)((u8 *)data_02160244 + 0x70);
        freeCellCount = 0;
        occupiedCells &= ~(1 << *(s8 *)(footprint + 0));
        occupiedCells &= ~(1 << (*(s8 *)(footprint + 0) + 1));
        if (!(occupiedCells & (1 << targetCell))) {
            freeCellCount++;
        }
        if ((targetCell % BATTLE_GRID_WIDTH) <= 1) {
            if (!(occupiedCells & (1 << (targetCell + 1)))) {
                freeCellCount++;
            }
        }
        if (freeCellCount == 2) {
            return 1;
        }
        break;
    case BATTLE_FOOTPRINT_TALL:
        occupiedCells = *(u32 *)((u8 *)data_02160244 + 0x70);
        freeCellCount = 0;
        occupiedCells &= ~(1 << *(s8 *)(footprint + 0));
        occupiedCells &= ~(1 << (*(s8 *)(footprint + 0) - 3));
        if (!(occupiedCells & (1 << targetCell))) {
            freeCellCount++;
        }
        if ((targetCell / BATTLE_GRID_WIDTH) >= 1) {
            if (!(occupiedCells & (1 << (targetCell - 3)))) {
                freeCellCount++;
            }
        }
        if (freeCellCount == 2) {
            return 1;
        }
        break;
    case BATTLE_FOOTPRINT_SQUARE:
        occupiedCells = *(u32 *)((u8 *)data_02160244 + 0x70);
        freeCellCount = 0;
        occupiedCells &= ~(1 << *(s8 *)(footprint + 0));
        occupiedCells &= ~(1 << (*(s8 *)(footprint + 0) - 3));
        occupiedCells &= ~(1 << (*(s8 *)(footprint + 0) + 1));
        occupiedCells &= ~(1 << (*(s8 *)(footprint + 0) - 2));
        if (!(occupiedCells & (1 << targetCell))) {
            freeCellCount++;
        }
        if ((targetCell % BATTLE_GRID_WIDTH) <= 1) {
            if (!(occupiedCells & (1 << (targetCell + 1)))) {
                freeCellCount++;
            }
        }
        if ((targetCell / BATTLE_GRID_WIDTH) >= 1) {
            if (!(occupiedCells & (1 << (targetCell - 3)))) {
                freeCellCount++;
            }
        }
        if ((targetCell / BATTLE_GRID_WIDTH) >= 1 && (targetCell % BATTLE_GRID_WIDTH) <= 1) {
            if (!(occupiedCells & (1 << (targetCell - 2)))) {
                freeCellCount++;
            }
        }
        if (freeCellCount == 4) {
            return 1;
        }
        break;
    case 4:
        return 0;
    }
    return 0;
}

/* Return the cells covered by the actor's current battle-grid footprint. */
s32 func_0202e84c(u8 *actor) {
    u8 *footprint = *(u8 **)(*(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE) + BATTLE_FOOTPRINT_STATE);
    if (actor == NULL) {
        return 0;
    }
    return func_0202e98c(*(s8 *)(footprint + 1), *(s8 *)(footprint + 0));
}

/* Release a cell trap's owned resources, clear it, and refresh the affected units' trap effects. */
void func_0202e874(u8 *trap) {
    u8 *affectedNode;
    u8 *owner;
    u32 refreshMode;
    if (trap == NULL) {
        return;
    }
    if (trap[CELL_TRAP_OWNERSHIP] & 1) {
        trap[CELL_TRAP_OWNERSHIP] &= 0xfe;
        owner = *(u8 **)(trap + CELL_TRAP_OWNER);
        func_0202fad8(*(u32 *)(owner + CELL_TRAP_OWNER_STATE));
        if (owner != NULL) {
            func_0210c5dc(owner);
        }
    }
    if (trap[CELL_TRAP_OWNERSHIP] & 2) {
        trap[CELL_TRAP_OWNERSHIP] &= 0xfd;
        func_02064c80(*(u32 *)(trap + CELL_TRAP_SKILL));
    }
    func_02031534(trap);
    *(u16 *)(trap + CELL_TRAP_EFFECT_ID) = 0;
    *(u16 *)(trap + CELL_TRAP_DURATION) = 0;
    *(u8 *)(trap + CELL_TRAP_FLAGS) = 0;
    *(u32 *)(trap + CELL_TRAP_TARGET_MASK) = 0;
    *(u32 *)(trap + CELL_TRAP_OWNER) = 0;
    *(u32 *)(trap + CELL_TRAP_SKILL) = 0;
    *(u32 *)(trap + CELL_TRAP_VISUAL) = 0;
    *(u8 *)(trap + CELL_TRAP_FIELD_38) = 0;
    affectedNode = *(u8 **)(trap + CELL_TRAP_AFFECTED_UNITS);
    if (affectedNode == NULL) {
        return;
    }
    refreshMode = 1;
    while (affectedNode != NULL) {
        u32 unit = *(u32 *)(affectedNode + 0);
        if (unit != 0) {
            func_02030b7c((void *)unit, refreshMode, trap[0]);
        }
        affectedNode = *(u8 **)(affectedNode + CELL_TRAP_AFFECTED_NEXT);
    }
}

s32 func_0202e930(void) {
    /* Combine occupied battle-grid cells for actors whose unit has positive HP. */
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    s32 occupiedCells = 0;
    while (actor != NULL) {
        if (actor != NULL && *(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) != NULL && *(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) + 4) >= 1) {
            occupiedCells |= func_0202e84c(actor);
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
    return occupiedCells;
}

/* Build the occupied-cell mask for a footprint anchored on the 3x3 battle grid. */
u32 func_0202e98c(u32 shape, u32 anchorCell) {
    switch (shape) {
    case BATTLE_GRID_SHAPE_1x1: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        return mask;
    }
    case BATTLE_GRID_SHAPE_2H: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell + 1);
        return mask;
    }
    case BATTLE_GRID_SHAPE_2V: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell - 3);
        return mask;
    }
    case BATTLE_GRID_SHAPE_2x2: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell + 1);
        mask |= 1 << (anchorCell - 3);
        mask |= 1 << (anchorCell - 2);
        return mask;
    }
    case BATTLE_GRID_SHAPE_NONE:
        return BATTLE_GRID_ALL_CELLS_MASK;
    default:
        return 0;
    }
}

u32 func_0202ea28(u32 shape, u32 anchorCell) {
    /* Return the shape's occupied cells; shape NONE covers the entire battle grid. */
    switch (shape) {
    case BATTLE_GRID_SHAPE_1x1: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        return mask;
    }
    case BATTLE_GRID_SHAPE_2H: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell + 1);
        return mask;
    }
    case BATTLE_GRID_SHAPE_2V: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell - 3);
        return mask;
    }
    case BATTLE_GRID_SHAPE_2x2: {
        u32 mask = 0;
        mask |= 1 << anchorCell;
        mask |= 1 << (anchorCell + 1);
        mask |= 1 << (anchorCell - 3);
        mask |= 1 << (anchorCell - 2);
        return mask;
    }
    case BATTLE_GRID_SHAPE_NONE:
        return BATTLE_GRID_ALL_CELLS_MASK;
    default:
        return 0;
    }
}

extern u8 *func_020ddc08(s32);
void func_0202eac4(u32 clearFlag, u16 actorId) {
    /* Set or clear bit 12 on the companion parts of these multipart actors. */
    u8 *part;
    switch (actorId) {
    case 801:
        part = func_020ddc08(802);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        part = func_020ddc08(803);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 811:
        part = func_020ddc08(813);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 821:
        part = func_020ddc08(823);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 831:
        part = func_020ddc08(832);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        part = func_020ddc08(833);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 841:
        part = func_020ddc08(843);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 851:
        part = func_020ddc08(852);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        part = func_020ddc08(853);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    case 861:
        part = func_020ddc08(863);
        if (clearFlag == 0) *(u32 *)(part + ACTOR_FLAGS_OFFSET) |= ACTOR_FLAG_1000;
        else *(u32 *)(part + ACTOR_FLAGS_OFFSET) &= ~ACTOR_FLAG_1000;
        break;
    }
}

