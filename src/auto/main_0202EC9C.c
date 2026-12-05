/* 14 functions from 0x0202EC9C to 0x0202FB50 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02160084;
extern void *data_02160088;
extern void *data_02155c3c;

void *func_020224cc(void);
void func_02022508(void *);
void func_02030574(void *);

typedef BattleDepthRankNode Node_0202f5fc;

void *func_0210c594(u32, void *);
void func_0210c5dc(void *);
void func_021167ac(void *, u32);
void func_021167f0(void *, void *);
void linked_list_remove(void *, void *);
void func_0202f4d8(void *);

extern u8 *data_02160244;
/* Reserve a footprint one step toward its destination along the requested axis. */
s32 battle_grid_try_shift(s8 *unit, s32 axis, s32 stepCells) {
    u8 *gridState = data_02160244;
    s32 sourceRow;
    s32 rowStep;
    s32 sourceColumn;
    s32 destinationRow;
    s32 destinationColumn;
    s32 columnStep;
    s32 candidateCell;

    rowStep = 0;
    columnStep = 0;
    sourceRow = unit[BATTLE_GRID_SOURCE_CELL] / 3;
    sourceColumn = unit[BATTLE_GRID_SOURCE_CELL] % 3;
    destinationRow = unit[BATTLE_GRID_DESTINATION_CELL] / 3;
    destinationColumn = unit[BATTLE_GRID_DESTINATION_CELL] % 3;

    switch (axis) {
        case BATTLE_GRID_MOVE_ROWS: {
            s32 difference = destinationRow - sourceRow;
            s32 distance;
            if (difference == 0) {
                return 0;
            }
            distance = difference;
            if (difference < 0) {
                distance = -difference;
            }
            if (distance >= stepCells) {
                if (difference < 0) {
                    rowStep = -stepCells;
                } else {
                    rowStep = stepCells;
                }
            } else {
                return 0;
            }
            break;
        }
        case BATTLE_GRID_MOVE_COLUMNS: {
            s32 difference = destinationColumn - sourceColumn;
            s32 distance;
            if (difference == 0) {
                return 0;
            }
            distance = difference;
            if (difference < 0) {
                distance = -difference;
            }
            if (distance >= stepCells) {
                if (difference < 0) {
                    columnStep = -stepCells;
                } else {
                    columnStep = stepCells;
                }
            } else {
                return 0;
            }
            break;
        }
        case BATTLE_GRID_MOVE_DIAGONAL: {
            s32 rowDistance;
            s32 columnDistance;
            rowStep = destinationRow - sourceRow;
            columnStep = destinationColumn - sourceColumn;
            if (rowStep == 0 || columnStep == 0) {
                return 0;
            }
            rowDistance = rowStep;
            if (rowStep < 0) {
                rowDistance = -rowStep;
            }
            columnDistance = columnStep;
            if (columnStep < 0) {
                columnDistance = -columnStep;
            }
            if (rowDistance < stepCells && columnDistance < stepCells) {
                return 0;
            }
            if (rowDistance >= stepCells) {
                if (rowStep < 0) {
                    rowStep = -stepCells;
                } else {
                    rowStep = stepCells;
                }
            }
            if (columnDistance >= stepCells) {
                if (columnStep < 0) {
                    columnStep = -stepCells;
                } else {
                    columnStep = stepCells;
                }
            }
            break;
        }
    }

    candidateCell = (sourceRow + rowStep) * 3 + (sourceColumn + columnStep);
    switch (unit[BATTLE_GRID_UNIT_SHAPE]) {
        case BATTLE_GRID_SHAPE_1x1:
            if (candidateCell >= 0 && candidateCell <= 8 && ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] == BATTLE_GRID_FREE) {
                ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] = 1;
                unit[BATTLE_GRID_DESTINATION_CELL] = candidateCell;
                unit[BATTLE_GRID_PLACEMENT_STATUS] = BATTLE_GRID_PLACED;
                return 1;
            }
            break;
        case BATTLE_GRID_SHAPE_2H:
            if (candidateCell >= 0 && candidateCell <= 8 && candidateCell != 2 && candidateCell != 5 && candidateCell != 8) {
                if (((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell + 1] == BATTLE_GRID_FREE) {
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] = 1;
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell + 1] = 1;
                    unit[BATTLE_GRID_DESTINATION_CELL] = candidateCell;
                    unit[BATTLE_GRID_PLACEMENT_STATUS] = BATTLE_GRID_PLACED;
                    return 1;
                }
            }
            break;
        case BATTLE_GRID_SHAPE_2V:
            if (candidateCell >= 0 && candidateCell <= 8 && candidateCell >= 3 && candidateCell <= 8) {
                if (((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 3] == BATTLE_GRID_FREE) {
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] = 1;
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 3] = 1;
                    unit[BATTLE_GRID_DESTINATION_CELL] = candidateCell;
                    unit[BATTLE_GRID_PLACEMENT_STATUS] = BATTLE_GRID_PLACED;
                    return 1;
                }
            }
            break;
        case BATTLE_GRID_SHAPE_2x2:
            if (candidateCell == 3 || candidateCell == 4 || candidateCell == 6 || candidateCell == 7) {
                if (((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 3] == BATTLE_GRID_FREE &&
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 2] == BATTLE_GRID_FREE && ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell + 1] == BATTLE_GRID_FREE) {
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell] = 1;
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 3] = 1;
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell - 2] = 1;
                    ((s8 *)(gridState + BATTLE_GRID_RESERVATIONS))[candidateCell + 1] = 1;
                    unit[BATTLE_GRID_DESTINATION_CELL] = candidateCell;
                    unit[BATTLE_GRID_PLACEMENT_STATUS] = BATTLE_GRID_PLACED;
                    return 1;
                }
            }
            break;
    }

    return 0;
}

extern s32 battle_grid_cell_conflict(s8, u8);
/* Reserve a step toward the unit's target when its full footprint fits, recording placement conflicts. */
s32 battle_grid_try_nudge(s8 *unit, s32 axis, s32 stepCells) {
    u8 *gridState = data_02160244;
    s32 rowStep;
    s32 sourceRow;
    s32 sourceColumn;
    s32 targetRow;
    s32 targetColumn;
    s32 columnStep;
    s32 candidateCell;

    rowStep = 0;
    columnStep = 0;
    sourceRow = unit[0] / 3;
    sourceColumn = unit[0] % 3;
    targetRow = unit[2] / 3;
    targetColumn = unit[2] % 3;

    switch (axis) {
        case BATTLE_GRID_MOVE_ROWS: {
            s32 axisDistance = targetRow - sourceRow;
            s32 absoluteDistance;
            if (axisDistance == 0) {
                return 0;
            }
            absoluteDistance = axisDistance;
            if (axisDistance < 0) {
                absoluteDistance = -axisDistance;
            }
            if (absoluteDistance >= stepCells) {
                if (axisDistance < 0) {
                    rowStep = -stepCells;
                } else {
                    rowStep = stepCells;
                }
            } else {
                return 0;
            }
            break;
        }
        case BATTLE_GRID_MOVE_COLUMNS: {
            s32 axisDistance = targetColumn - sourceColumn;
            s32 absoluteDistance;
            if (axisDistance == 0) {
                return 0;
            }
            absoluteDistance = axisDistance;
            if (axisDistance < 0) {
                absoluteDistance = -axisDistance;
            }
            if (absoluteDistance >= stepCells) {
                if (axisDistance < 0) {
                    columnStep = -stepCells;
                } else {
                    columnStep = stepCells;
                }
            } else {
                return 0;
            }
            break;
        }
        case BATTLE_GRID_MOVE_DIAGONAL: {
            s32 absoluteRowDistance;
            s32 absoluteColumnDistance;
            rowStep = targetRow - sourceRow;
            columnStep = targetColumn - sourceColumn;
            if (rowStep == 0 || columnStep == 0) {
                return 0;
            }
            absoluteRowDistance = rowStep;
            if (rowStep < 0) {
                absoluteRowDistance = -rowStep;
            }
            absoluteColumnDistance = columnStep;
            if (columnStep < 0) {
                absoluteColumnDistance = -columnStep;
            }
            if (absoluteRowDistance < stepCells && absoluteColumnDistance < stepCells) {
                return 0;
            }
            if (absoluteRowDistance >= stepCells) {
                if (rowStep < 0) {
                    rowStep = -stepCells;
                } else {
                    rowStep = stepCells;
                }
            }
            if (absoluteColumnDistance >= stepCells) {
                if (columnStep < 0) {
                    columnStep = -stepCells;
                } else {
                    columnStep = stepCells;
                }
            }
            break;
        }
    }

    candidateCell = (sourceRow + rowStep) * 3 + (sourceColumn + columnStep);
    switch (unit[1]) {
        case BATTLE_GRID_SHAPE_1x1:
            if (candidateCell >= 0 && candidateCell <= 8 && ((s8 *)(gridState + 0x38))[candidateCell] == BATTLE_GRID_FREE) {
                if (battle_grid_cell_conflict((s8)candidateCell, *(s16 *)(unit + 0x24) & 0xff) == 0) {
                    ((s8 *)(gridState + 0x38))[candidateCell] = BATTLE_GRID_TAKEN;
                    unit[2] = candidateCell;
                    unit[3] = BATTLE_GRID_PLACED;
                    return 1;
                } else {
                    unit[3] = BATTLE_GRID_BLOCKED;
                    return 1;
                }
            }
            break;
        case BATTLE_GRID_SHAPE_2H:
            if (candidateCell >= 0 && candidateCell <= 8 && candidateCell != 2 && candidateCell != 5 && candidateCell != 8) {
                if (((s8 *)(gridState + 0x38))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + 0x38))[candidateCell + 1] == BATTLE_GRID_FREE) {
                    if (battle_grid_cell_conflict((s8)candidateCell, *(s16 *)(unit + 0x24) & 0xff) == 0 &&
                        battle_grid_cell_conflict((s8)(candidateCell + 1), *(s16 *)(unit + 0x24) & 0xff) == 0) {
                        ((s8 *)(gridState + 0x38))[candidateCell] = BATTLE_GRID_TAKEN;
                        ((s8 *)(gridState + 0x38))[candidateCell + 1] = BATTLE_GRID_TAKEN;
                        unit[2] = candidateCell;
                        unit[3] = BATTLE_GRID_PLACED;
                        return 1;
                    } else {
                        unit[3] = BATTLE_GRID_BLOCKED;
                        return 1;
                    }
                }
            }
            break;
        case BATTLE_GRID_SHAPE_2V:
            if (candidateCell >= 0 && candidateCell <= 8 && candidateCell >= 3 && candidateCell <= 8) {
                if (((s8 *)(gridState + 0x38))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + 0x38))[candidateCell - 3] == BATTLE_GRID_FREE) {
                    if (battle_grid_cell_conflict((s8)candidateCell, *(s16 *)(unit + 0x24) & 0xff) == 0 &&
                        battle_grid_cell_conflict((s8)(candidateCell - 3), *(s16 *)(unit + 0x24) & 0xff) == 0) {
                        ((s8 *)(gridState + 0x38))[candidateCell] = BATTLE_GRID_TAKEN;
                        ((s8 *)(gridState + 0x38))[candidateCell - 3] = BATTLE_GRID_TAKEN;
                        unit[2] = candidateCell;
                        unit[3] = BATTLE_GRID_PLACED;
                        return 1;
                    } else {
                        unit[3] = BATTLE_GRID_BLOCKED;
                        return 1;
                    }
                }
            }
            break;
        case BATTLE_GRID_SHAPE_2x2:
            if (candidateCell == 3 || candidateCell == 4 || candidateCell == 6 || candidateCell == 7) {
                if (((s8 *)(gridState + 0x38))[candidateCell] == BATTLE_GRID_FREE && ((s8 *)(gridState + 0x38))[candidateCell - 3] == BATTLE_GRID_FREE &&
                    ((s8 *)(gridState + 0x38))[candidateCell - 2] == BATTLE_GRID_FREE && ((s8 *)(gridState + 0x38))[candidateCell + 1] == BATTLE_GRID_FREE) {
                    if (battle_grid_cell_conflict((s8)candidateCell, *(s16 *)(unit + 0x24) & 0xff) == 0 &&
                        battle_grid_cell_conflict((s8)(candidateCell + 1), *(s16 *)(unit + 0x24) & 0xff) == 0 &&
                        battle_grid_cell_conflict((s8)(candidateCell - 3), *(s16 *)(unit + 0x24) & 0xff) == 0 &&
                        battle_grid_cell_conflict((s8)(candidateCell - 2), *(s16 *)(unit + 0x24) & 0xff) == 0) {
                        ((s8 *)(gridState + 0x38))[candidateCell] = BATTLE_GRID_TAKEN;
                        ((s8 *)(gridState + 0x38))[candidateCell - 3] = BATTLE_GRID_TAKEN;
                        ((s8 *)(gridState + 0x38))[candidateCell - 2] = BATTLE_GRID_TAKEN;
                        ((s8 *)(gridState + 0x38))[candidateCell + 1] = BATTLE_GRID_TAKEN;
                        unit[2] = candidateCell;
                        unit[3] = BATTLE_GRID_PLACED;
                        return 1;
                    } else {
                        unit[3] = BATTLE_GRID_BLOCKED;
                        return 1;
                    }
                }
            }
            break;
    }

    return 0;
}

void func_0202f388(void) {
    /* Lazily allocate the intrusive list of deferred battle effects. */
    void **effectList = &data_02160084;
    if (*effectList != NULL) {
        return;
    }
    *effectList = func_0210c594(BATTLE_DEFERRED_EFFECT_LIST_BYTES, data_02155c3c);
    func_021167ac(*effectList, BATTLE_DEFERRED_EFFECT_LINK_OFFSET);
}

/* Free all deferred battle effects and their owning list. */
void func_0202f3c4(void) {
    void **listPointer = &data_02160084;
    if (*listPointer == NULL) {
        return;
    }
    while (*(void **)*listPointer != NULL) {
        func_0202f4d8(*(void **)*listPointer);
    }
    if (*listPointer != NULL) {
        func_0210c5dc(*listPointer);
        data_02160084 = NULL;
    }
}

void func_0202f41c(s32 effectActor, s32 sourceActor, s32 targetData, s32 actionData, s32 targetNode, u8 mode, u8 specialHit) {
    /* Append the actor and hit parameters for a deferred battle effect. */
    u8 *effectRecord = func_0210c594(BATTLE_DEFERRED_EFFECT_SIZE, data_02155c3c);
    *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_ACTOR) = effectActor;
    *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_SOURCE) = sourceActor;
    *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_TARGET) = targetData;
    *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_ACTION) = actionData;
    *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_TARGET_NODE) = targetNode;
    *(u8 *)(effectRecord + BATTLE_DEFERRED_EFFECT_MODE) = mode;
    *(u8 *)(effectRecord + BATTLE_DEFERRED_EFFECT_SPECIAL_HIT) = specialHit;
    func_021167f0(data_02160084, effectRecord);
}

/* Find the first deferred effect associated with the selected actor role. */
void *func_0202f484(s32 actorRole, s32 actor) {
    u8 *effectRecord = *(u8 **)data_02160084;
    while (effectRecord != NULL) {
        if (actorRole == 0 && *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_ACTOR) == actor) {
            return effectRecord;
        }
        if (actorRole == 1 && *(s32 *)(effectRecord + BATTLE_DEFERRED_EFFECT_SOURCE) == actor) {
            return effectRecord;
        }
        effectRecord = *(u8 **)(effectRecord + 0x18);
    }
    return NULL;
}

/* Unlink a battle effect record from the active list and free it. */
void func_0202f4d8(void *effectRecord) {
    void **effectList = &data_02160084;
    linked_list_remove(*effectList, effectRecord);
    if (effectRecord != NULL) {
        func_0210c5dc(effectRecord);
    }
}

void func_0202f508(void) {
    /* Allocate the reusable list of depth-ranking nodes once. */
    u16 nodeIndex;
    if (data_02160088 != NULL) {
        return;
    }
    data_02160088 = func_0210c594(BATTLE_DEPTH_POOL_SIZE, data_02155c3c);
    func_021167ac(data_02160088, 0);
    for (nodeIndex = 0; nodeIndex < BATTLE_DEPTH_POOL_CAPACITY; nodeIndex++) {
        u8 *depthNode = func_0210c594(BATTLE_DEPTH_NODE_SIZE, data_02155c3c);
        *(u32 *)(depthNode + BATTLE_DEPTH_NODE_DEPTH) = 0;
        *(u32 *)(depthNode + BATTLE_DEPTH_NODE_OBJECT) = 0;
        *(u8 *)(depthNode + BATTLE_DEPTH_NODE_RANK) = 0;
        func_021167f0(data_02160088, depthNode);
    }
    *(u16 *)((u8 *)data_02160088 + BATTLE_DEPTH_POOL_ACTIVE_COUNT) = 0;
}

void func_0202f594(void) {
    /* Free the reusable depth-ranking nodes and their owning list. */
    if (data_02160088 == NULL) {
        return;
    }
    while (*(void **)data_02160088 != NULL) {
        void *depthNode = *(void **)data_02160088;
        linked_list_remove(data_02160088, depthNode);
        if (depthNode != NULL) {
            func_0210c5dc(depthNode);
        }
    }
    if (data_02160088 == NULL) {
        return;
    }
    func_0210c5dc(data_02160088);
    data_02160088 = NULL;
}

/* Find an unused depth-ranking node for lookup mode zero. */
void *func_0202f5fc(u32 lookupMode) {
    void **poolPointer = &data_02160088;
    BattleDepthRankNode *pool = *(BattleDepthRankNode **)poolPointer;
    BattleDepthRankNode *node = *(BattleDepthRankNode **)pool;
    while (node != NULL) {
        if (lookupMode == 0 && node->object == NULL) {
            return node;
        }
        node = node->next;
    }
    return NULL;
}

/* Update pairwise depth ranks when an actor or effect joins the active set. */
void func_0202f63c(BattleDepthRankNode *addedNode) {
    void **poolPointer = &data_02160088;
    BattleDepthRankNode *pool = *(BattleDepthRankNode **)poolPointer;
    BattleDepthRankNode *node = *(BattleDepthRankNode **)pool;
    while (node != NULL) {
        if (node->object != NULL && node != addedNode) {
            if (addedNode->depth <= node->depth) {
                addedNode->rank++;
            } else {
                node->rank++;
            }
        }
        node = node->next;
    }
}

extern u8 *data_02160a6c;
extern u8 *data_0216008c;
extern u8 *data_02155984;
extern s32 func_0210c2f4(void *, void *);
void func_0202f698(void) {
    /* Rank actors and effects by depth, assign display order, then clear the ranking nodes. */
    u8 *actor = *(u8 **)(data_02160a6c + 0x70);
    u8 *effect;
    u8 *node;

    while (actor != NULL) {
        *(s32 *)(actor + 0x74) = 600 - (*(s32 *)(actor + 8) >> 12);
        switch (*(u16 *)(actor + 0x8e)) {
            case 0xfb:
            case 0xfc:
            case 0xfd:
            case 0x1a5:
            case 0x1a6:
            case 0x1a7:
            case 0x1a8:
            case 0x1a9:
            case 0x1aa:
                break;
            case 0x1d7:
            case 0x1e1:
                *(s32 *)(actor + 0x74) -= 2;
                break;
            case 0x1c3:
            case 0x1c4:
            case 0x1c5:
            case 0x1c6:
                *(s32 *)(actor + 0x74) -= 2;
                break;
            case 0x1cd:
            case 0x1ce:
            case 0x1cf:
            case 0x1d0:
                *(s32 *)(actor + 0x74) -= 2;
                break;
            case 0x1e2:
            case 0x1eb:
            case 0x1f5:
                break;
            case 0x1ff:
            case 0x200:
                *(s32 *)(actor + 0x74) -= 2;
                break;
        }
        node = (u8 *)func_0202f5fc(0);
        if (node != NULL) {
            (*(u16 *)((u8 *)data_02160088 + 0xc))++;
            *(s32 *)(node + 8) = *(s32 *)(actor + 0x74);
            *(void **)(node + 0x10) = actor;
            *(u8 *)(node + 0xc) = 1;
            *(u8 *)(node + 0x14) = BATTLE_DEPTH_ACTOR;
            func_0202f63c((Node_0202f5fc *)node);
        }
        actor = *(u8 **)(actor + 0x13c);
    }

    effect = *(u8 **)(data_0216008c + 0x2c);
    while (effect != NULL) {
        s32 distance = func_0210c2f4(data_02155984 + 0x14, effect + 0xc);
        *(s32 *)(effect + 0x1c) = 500 - ((distance >> 12) / 10);
        node = (u8 *)func_0202f5fc(0);
        if (node != NULL) {
            (*(u16 *)((u8 *)data_02160088 + 0xc))++;
            *(s32 *)(node + 8) = *(s32 *)(effect + 0x1c);
            *(void **)(node + 0x10) = effect;
            *(u8 *)(node + 0xc) = 1;
            *(u8 *)(node + 0x14) = BATTLE_DEPTH_EFFECT;
            func_0202f63c((Node_0202f5fc *)node);
        }
        effect = *(u8 **)(effect + 4);
    }

    node = *(u8 **)data_02160088;
    while (node != NULL) {
        u8 *object = *(u8 **)(node + 0x10);
        if (object != NULL) {
            u8 objectKind = *(u8 *)(node + 0x14);
            if (objectKind == BATTLE_DEPTH_ACTOR) {
                u8 *renderState = *(u8 **)(object + 0x128);
                if (object != NULL && renderState != NULL) {
                    *(u8 *)(renderState + 0xa8) = *(u16 *)((u8 *)data_02160088 + 0xc) - *(u8 *)(node + 0xc);
                }
                if (*(u16 *)((u8 *)data_02160088 + 0xc) > 6) {
                    *(s32 *)(object + 0x74) = ((*(u16 *)((u8 *)data_02160088 + 0xc) - *(u8 *)(node + 0xc)) * 16) + 0x4c;
                } else {
                    *(s32 *)(object + 0x74) = ((*(u16 *)((u8 *)data_02160088 + 0xc) - *(u8 *)(node + 0xc)) * 40) + 0x4c;
                }
            } else if (objectKind == BATTLE_DEPTH_EFFECT) {
                *(s32 *)(object + 0x1c) = ((*(u16 *)((u8 *)data_02160088 + 0xc) - *(u8 *)(node + 0xc)) * 12) + 0x4c;
            }
            *(s32 *)(node + 8) = 0;
            *(void **)(node + 0x10) = NULL;
            *(u8 *)(node + 0xc) = 0;
            *(u8 *)(node + 0x14) = 0;
        }
        node = *(u8 **)(node + 4);
    }
    *(u16 *)((u8 *)data_02160088 + 0xc) = 0;
}

