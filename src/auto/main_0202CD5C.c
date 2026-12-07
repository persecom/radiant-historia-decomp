/* 7 functions from 0x0202CD5C to 0x0202DD04 (main), found by ds-decomp. */
#include "common.h"
#include "battle_grid_placement.h"

extern s8 func_0202c658(void *);
extern s32 func_0202c820(u8);
extern s32 func_0202c898(u8, s32, void *);
extern s32 func_02030808(u8);
extern s32 func_0202c850(u8);
extern void func_0202c328(void *, u8);
/* Move an actor's grid footprint in the action's direction, checking occupants and traps. */
s32 func_0202cd5c(u8 *actor, u8 *action, s32 actionState) {
    u8 *footprint = *(u8 **)(*(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE) + BATTLE_FOOTPRINT_STATE);
    s8 originalCell = func_0202c658(actor);
    s8 cellIndex = originalCell;
    u32 directions = 0;
    s16 remainingSteps;
    s8 previousCell;

    if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_DOWN) {
        directions |= BATTLE_GRID_STEP_DOWN;
    } else if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_UP) {
        directions |= BATTLE_GRID_STEP_UP;
    } else if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_RIGHT) {
        directions |= BATTLE_GRID_STEP_RIGHT;
    } else if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_LEFT) {
        directions |= BATTLE_GRID_STEP_LEFT;
    } else if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_CENTER) {
        switch (originalCell) {
            case 0: directions |= 0x6; break;
            case 1: directions |= BATTLE_GRID_STEP_DOWN; break;
            case 2: directions |= 0xa; break;
            case 3: directions |= BATTLE_GRID_STEP_RIGHT; break;
            case 4: break;
            case 5: directions |= BATTLE_GRID_STEP_LEFT; break;
            case 6: directions |= 0x5; break;
            case 7: directions |= BATTLE_GRID_STEP_UP; break;
            case 8: directions |= 0x9; break;
        }
    }
    if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_EXCLUDE_TARGETS) {
        directions |= BATTLE_GRID_STEP_EXCLUDE_TARGETS;
    }
    if (directions != 0) {
        remainingSteps = 1;
        do {
            remainingSteps--;
            previousCell = cellIndex;
            switch ((s8)footprint[BATTLE_FOOTPRINT_SHAPE]) {
                case 0:
                    if (directions & BATTLE_GRID_STEP_DOWN) {
                        if (cellIndex <= 5) cellIndex += 3;
                    }
                    if (directions & BATTLE_GRID_STEP_UP) {
                        if (cellIndex >= 3) cellIndex -= 3;
                    }
                    if (directions & BATTLE_GRID_STEP_RIGHT) {
                        if (cellIndex % 3 <= 1) cellIndex += 1;
                    }
                    if (directions & BATTLE_GRID_STEP_LEFT) {
                        if (cellIndex % 3 >= 1) cellIndex -= 1;
                    }
                    break;
                case 1:
                    if (directions & BATTLE_GRID_STEP_DOWN) {
                        if (cellIndex <= 4) cellIndex += 3;
                    }
                    if (directions & BATTLE_GRID_STEP_UP) {
                        if (cellIndex >= 3) cellIndex -= 3;
                    }
                    if (directions & BATTLE_GRID_STEP_RIGHT) {
                        if (cellIndex % 3 == 0) cellIndex += 1;
                    }
                    if (directions & BATTLE_GRID_STEP_LEFT) {
                        if (cellIndex % 3 == 1) cellIndex -= 1;
                    }
                    break;
                case 2:
                    if (directions & BATTLE_GRID_STEP_DOWN) {
                        if (cellIndex <= 5) cellIndex += 3;
                    }
                    if (directions & BATTLE_GRID_STEP_UP) {
                        if (cellIndex >= 6) cellIndex -= 3;
                    }
                    if (directions & BATTLE_GRID_STEP_RIGHT) {
                        if (cellIndex % 3 <= 1) cellIndex += 1;
                    }
                    if (directions & BATTLE_GRID_STEP_LEFT) {
                        if (cellIndex % 3 >= 1) cellIndex -= 1;
                    }
                    break;
                case 3:
                    if (directions & BATTLE_GRID_STEP_DOWN) {
                        if (cellIndex <= 4) cellIndex += 3;
                    }
                    if (directions & BATTLE_GRID_STEP_UP) {
                        if (cellIndex >= 6) cellIndex -= 3;
                    }
                    if (directions & BATTLE_GRID_STEP_RIGHT) {
                        if (cellIndex % 3 == 0) cellIndex += 1;
                    }
                    if (directions & BATTLE_GRID_STEP_LEFT) {
                        if (cellIndex % 3 == 1) cellIndex -= 1;
                    }
                    break;
                case 4:
                    break;
            }
            if (*(u32 *)(action + BATTLE_GRID_ACTION_MOVE_FLAGS) & BATTLE_GRID_ACTION_CENTER) {
                cellIndex = 4;
            }
            if (previousCell == cellIndex) {
                break;
            }
            if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                if (func_0202c820((u8)cellIndex) != 0) {
                    break;
                }
            } else {
                if (func_0202c898((u8)cellIndex, actionState, actor) != 0) {
                    break;
                }
            }
            if (func_02030808((u8)cellIndex) != 0) {
                break;
            }
            if (func_0202c850((u8)cellIndex) != 0) {
                break;
            }
            {
                u8 occupiedCells = 0;
                switch ((s8)footprint[BATTLE_FOOTPRINT_SHAPE]) {
                    case 0:
                        break;
                    case 1:
                        if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                            if (func_0202c820((u8)(cellIndex + 1)) != 0) occupiedCells++;
                        } else {
                            if (func_0202c898((u8)(cellIndex + 1), actionState, actor) != 0) occupiedCells++;
                        }
                        if (func_02030808((u8)(cellIndex + 1)) != 0) occupiedCells++;
                        break;
                    case 2:
                        if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                            if (func_0202c820((u8)(cellIndex - 3)) != 0) occupiedCells++;
                        } else {
                            if (func_0202c898((u8)(cellIndex - 3), actionState, actor) != 0) occupiedCells++;
                        }
                        if (func_02030808((u8)(cellIndex - 3)) != 0) occupiedCells++;
                        break;
                    case 3:
                        if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                            if (func_0202c820((u8)(cellIndex + 1)) != 0) occupiedCells++;
                        } else {
                            if (func_0202c898((u8)(cellIndex + 1), actionState, actor) != 0) occupiedCells++;
                        }
                        if (func_02030808((u8)(cellIndex + 1)) != 0) occupiedCells++;
                        if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                            if (func_0202c820((u8)(cellIndex - 3)) != 0) occupiedCells++;
                        } else {
                            if (func_0202c898((u8)(cellIndex - 3), actionState, actor) != 0) occupiedCells++;
                        }
                        if (func_02030808((u8)(cellIndex - 3)) != 0) occupiedCells++;
                        if (!(directions & BATTLE_GRID_STEP_EXCLUDE_TARGETS)) {
                            if (func_0202c820((u8)(cellIndex - 2)) != 0) occupiedCells++;
                        } else {
                            if (func_0202c898((u8)(cellIndex - 2), actionState, actor) != 0) occupiedCells++;
                        }
                        if (func_02030808((u8)(cellIndex - 2)) != 0) occupiedCells++;
                        break;
                    case 4:
                        break;
                }
                if (occupiedCells != 0) {
                    break;
                }
            }
        } while (remainingSteps >= 0);

        if (directions & BATTLE_GRID_STEP_DOWN) {
            if (originalCell != cellIndex) {
                func_0202c328(actor, (u8)cellIndex);
                return 1;
            }
        } else if (directions & BATTLE_GRID_STEP_UP) {
            func_0202c328(actor, (u8)cellIndex);
            return 1;
        } else if (directions & BATTLE_GRID_STEP_RIGHT) {
            if (originalCell != cellIndex) {
                func_0202c328(actor, (u8)cellIndex);
                return 1;
            }
        } else if (directions & BATTLE_GRID_STEP_LEFT) {
            if (originalCell != cellIndex) {
                func_0202c328(actor, (u8)cellIndex);
                return 1;
            }
        }
    }
    return 0;
}

extern u8 *data_02160244;
extern void func_021167f0(void *, void *);
extern void func_02116844(void *, void *);
extern void func_02116894(void *, void *, void *);
void func_0202d3ac(u8 *reservation) {
    /* Insert a movement reservation in ascending priority order and mark it queued. */
    u8 *nextReservation = *(u8 **)(data_02160244 + BATTLE_GRID_MOVE_LIST);
    u8 *gridState;
    while (nextReservation != NULL) {
        if ((s8)nextReservation[BATTLE_GRID_MOVE_PRIORITY] > (s8)reservation[BATTLE_GRID_MOVE_PRIORITY]) {
            break;
        }
        nextReservation = *(u8 **)(nextReservation + BATTLE_GRID_MOVE_NEXT);
    }
    if (nextReservation == reservation) {
        return;
    }
    reservation[BATTLE_GRID_MOVE_FLAGS] |= BATTLE_GRID_MOVE_QUEUED;
    gridState = data_02160244;
    if (nextReservation == NULL) {
        func_021167f0(gridState + BATTLE_GRID_MOVE_LIST, reservation);
    } else if (nextReservation == *(u8 **)(gridState + BATTLE_GRID_MOVE_LIST)) {
        func_02116844(gridState + BATTLE_GRID_MOVE_LIST, reservation);
    } else {
        func_02116894(gridState + BATTLE_GRID_MOVE_LIST, nextReservation, reservation);
    }
}

extern void linked_list_remove(void *, void *);
void func_0202d444(u8 *cell) {
    /* Rank units in a battle cell by move distance and enqueue them for placement. */
    u8 *info;
    u8 *node = *(u8 **)(cell + 0x10);
    s32 cur_row, dest_row, cur_col, dest_col, d_row, cur_cell, dest_cell;
    s8 old_prio;
    u8 flags;
    if (!node) return;
    do {
        u8 *unit = *(u8 **)node;
        if (!unit) goto next;
        info = *(u8 **)(*(u8 **)(unit + 0x128) + 0x54);
        *(u16 *)(info + 0x24) = *(u16 *)(unit + 0x90);
        if ((s8)info[1] == 4) goto next;
        old_prio = (s8)info[3]; flags = info[4];
        if (flags & 1) goto next;
        cur_cell = (s8)info[0]; dest_cell = (s8)info[2];
        if (dest_cell == cur_cell) {
            if (flags & 2) { info[4] = flags & 0xfd; linked_list_remove(data_02160244 + 0x44, info); } info[3] = 1;
            func_0202d3ac(info); goto next;
        } else if (dest_cell != cur_cell) {
            cur_row = cur_cell / 3; cur_col = cur_cell % 3; dest_row = dest_cell / 3; dest_col = dest_cell % 3; d_row = dest_row - cur_row;
            if ((d_row >= 0 ? d_row : -d_row) <= 1 && dest_col == cur_col) {
                if (old_prio != 0 && old_prio < 5) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 5; break;
                case 1: info[3] = 4; break;
                case 2: info[3] = 3; break;
                case 3: info[3] = 2; break;
                }
                func_0202d3ac(info); goto next;
            }
            else if (dest_row == cur_row && ((dest_col - cur_col) >= 0 ? (dest_col - cur_col) : -(dest_col - cur_col)) <= 1) {
                if (old_prio != 0 && old_prio < 9) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 9; break;
                case 1: info[3] = 8; break;
                case 2: info[3] = 7; break;
                case 3: info[3] = 6; break;
                }
                func_0202d3ac(info); goto next;
            }
            else if ((d_row >= 0 ? d_row : -d_row) <= 1 && ((dest_col - cur_col) >= 0 ? (dest_col - cur_col) : -(dest_col - cur_col)) <= 1) {
                if (old_prio != 0 && old_prio < 13) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 13; break;
                case 1: info[3] = 12; break;
                case 2: info[3] = 11; break;
                case 3: info[3] = 10; break;
                }
                func_0202d3ac(info); goto next;
            }
            else if ((d_row >= 0 ? d_row : -d_row) <= 1 && ((dest_col - cur_col) >= 0 ? (dest_col - cur_col) : -(dest_col - cur_col)) == 2) {
                if (old_prio != 0 && old_prio < 17) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 17; break;
                case 1: info[3] = 16; break;
                case 2: info[3] = 15; break;
                case 3: info[3] = 14; break;
                }
                func_0202d3ac(info); goto next;
            }
            else if ((d_row >= 0 ? d_row : -d_row) == 2 && ((dest_col - cur_col) >= 0 ? (dest_col - cur_col) : -(dest_col - cur_col)) <= 1) {
                if (old_prio != 0 && old_prio < 21) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 21; break;
                case 1: info[3] = 20; break;
                case 2: info[3] = 19; break;
                case 3: info[3] = 18; break;
                }
                func_0202d3ac(info); goto next;
            }
            else {
                if (old_prio != 0 && old_prio < 25) goto next;
                if (flags & 2) { info[4] &= 0xfd; linked_list_remove(data_02160244 + 0x44, info); }
                switch ((s8)info[1]) {
                case 0: info[3] = 25; break;
                case 1: info[3] = 24; break;
                case 2: info[3] = 23; break;
                case 3: info[3] = 22; break;
                }
            }
        } else goto next;
        func_0202d3ac(info);
    next: node = *(u8 **)(node + 12);
    } while (node);
}

/* Test whether another actor's active destination footprint covers the requested cell. */
s32 battle_grid_cell_conflict(s8 cell, s16 ignoredActorId) {
    u8 *reservation = *(u8 **)(data_02160244 + BATTLE_GRID_MOVE_LIST);

    while (reservation != NULL) {
        if (*(s16 *)(reservation + BATTLE_GRID_MOVE_ACTOR_ID) != ignoredActorId) {
            switch (*(s8 *)(reservation + BATTLE_GRID_UNIT_SHAPE)) {
                case BATTLE_GRID_SHAPE_1x1:
                    if (*(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell && *(s8 *)(reservation + BATTLE_GRID_PLACEMENT_STATUS) != BATTLE_PLACEMENT_EMPTY) {
                        return 1;
                    }
                    break;
                case BATTLE_GRID_SHAPE_2H:
                    if ((*(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell || *(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell - 1) && *(s8 *)(reservation + BATTLE_GRID_PLACEMENT_STATUS) != BATTLE_PLACEMENT_EMPTY) {
                        return 1;
                    }
                    break;
                case BATTLE_GRID_SHAPE_2V:
                    if ((*(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell || *(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell + BATTLE_GRID_WIDTH) && *(s8 *)(reservation + BATTLE_GRID_PLACEMENT_STATUS) != BATTLE_PLACEMENT_EMPTY) {
                        return 1;
                    }
                    break;
                case BATTLE_GRID_SHAPE_2x2:
                    if ((*(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell || *(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell - 1 || *(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell + BATTLE_GRID_WIDTH || *(s8 *)(reservation + BATTLE_GRID_DESTINATION_CELL) == cell + 2) && *(s8 *)(reservation + BATTLE_GRID_PLACEMENT_STATUS) != BATTLE_PLACEMENT_EMPTY) {
                        return 1;
                    }
                    break;
            }
        }
        reservation = *(u8 **)(reservation + BATTLE_GRID_MOVE_NEXT);
    }
    return 0;
}

/* Reserve an empty footprint and record its anchor cell on the unit. */
void func_0202d998(void *gridState, void *unitPlacement, u16 cell) {
    BattlePlacementGrid *placement = gridState;
    u8 *unit = (u8 *)unitPlacement;

    if (placement->grid[cell] != BATTLE_PLACEMENT_EMPTY) {
        return;
    }
    switch (*(s8 *)(unit + 1)) {
        case BATTLE_PLACEMENT_SINGLE:
            placement->grid[cell] = 1;
            *(s8 *)(unit + 2) = cell;
            *(s8 *)(unit + 3) = -1;
            break;
        case BATTLE_PLACEMENT_HORIZONTAL:
            if (cell == 2 || cell == 5 || cell == 8) {
                return;
            }
            if (placement->grid[cell + 1] != BATTLE_PLACEMENT_EMPTY) {
                return;
            }
            placement->grid[cell + 1] = 1;
            placement->grid[cell] = 1;
            *(s8 *)(unit + 2) = cell;
            *(s8 *)(unit + 3) = -1;
            break;
        case BATTLE_PLACEMENT_VERTICAL:
            if (cell < 3 || cell > 8) {
                return;
            }
            if (placement->grid[cell - 3] != BATTLE_PLACEMENT_EMPTY) {
                return;
            }
            placement->grid[cell - 3] = 1;
            placement->grid[cell] = 1;
            *(s8 *)(unit + 2) = cell;
            *(s8 *)(unit + 3) = -1;
            break;
        case BATTLE_PLACEMENT_SQUARE:
            if (cell == 3 || cell == 4 || cell == 6 || cell == 7) {
                if (placement->grid[cell + 1] != BATTLE_PLACEMENT_EMPTY ||
                    placement->grid[cell - 3] != BATTLE_PLACEMENT_EMPTY ||
                    placement->grid[cell - 2] != BATTLE_PLACEMENT_EMPTY) {
                    return;
                }
                placement->grid[cell - 3] = 1;
                placement->grid[cell - 2] = 1;
                placement->grid[cell + 1] = 1;
                placement->grid[cell] = 1;
                *(s8 *)(unit + 2) = cell;
                *(s8 *)(unit + 3) = -1;
            }
            break;
        case BATTLE_PLACEMENT_NONE:
            break;
    }
}

extern void func_0202d998(void *, void *, u16);
/* Search adjacent grid cells until the unit is placed, visiting each cell once. */
void func_0202dacc(void *gridState, u8 *unitPlacement, u16 cell, s32 *visited) {
    s32 column;
    s32 row;
    if ((s8)unitPlacement[BATTLE_GRID_PLACEMENT_STATUS] == -1) {
        return;
    }
    if (cell > 8) {
        return;
    }
    if (visited[cell] != 0) {
        return;
    }
    func_0202d998(gridState, unitPlacement, cell);
    column = cell % BATTLE_GRID_WIDTH;
    visited[cell] = 1;
    if (column < 2) {
        func_0202dacc(gridState, unitPlacement, cell + 1, visited);
    }
    if (column > 0) {
        func_0202dacc(gridState, unitPlacement, cell - 1, visited);
    }
    row = cell / BATTLE_GRID_WIDTH;
    if (row > 0) {
        func_0202dacc(gridState, unitPlacement, cell - 3, visited);
    }
    if (row < 2) {
        func_0202dacc(gridState, unitPlacement, cell + 3, visited);
    }
}

/* Try cells along a shared row or column, then search neighboring cells if placement remains unresolved. */
void battle_grid_place_on_axes(void *grid,u8 *move,u16 searchCell) {
    s32 column=(s8)move[BATTLE_GRID_SOURCE_CELL]%BATTLE_GRID_WIDTH;
    s32 row;
    s32 visited[9];
    s32 cellIndex;
    if(column==(s8)move[BATTLE_GRID_DESTINATION_CELL]%BATTLE_GRID_WIDTH){
        func_0202d998(grid,move,(u16)column);
        func_0202d998(grid,move,(u16)(column+3));
        func_0202d998(grid,move,(u16)(column+6));
    }
    row=(s8)move[BATTLE_GRID_SOURCE_CELL]/BATTLE_GRID_WIDTH;
    if(row==(s8)move[BATTLE_GRID_DESTINATION_CELL]/BATTLE_GRID_WIDTH) {
        s32 rowStart=row*BATTLE_GRID_WIDTH;
        func_0202d998(grid,move,(u16)rowStart);
        func_0202d998(grid,move,(u16)(rowStart+1));
        func_0202d998(grid,move,(u16)(rowStart+2));
    }
    if((s8)move[BATTLE_GRID_PLACEMENT_STATUS]==-1) return;
    for(cellIndex=0;cellIndex<9;cellIndex++) visited[cellIndex]=0;
    func_0202dacc(grid,move,searchCell,visited);
}

