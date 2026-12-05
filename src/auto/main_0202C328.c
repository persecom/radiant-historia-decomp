/* 14 functions from 0x0202C328 to 0x0202CD5C (main), found by ds-decomp. */
#include "common.h"

extern u8 **data_02160244;
extern void *func_0205bad4(void *);
extern void func_02032b98(void *, void *, s32);

extern void func_0202be58(u8 *, u8);
extern u8 *func_0202bdf0(u8 *, u8, s32);
extern void func_020020f8(s32 *, s32 *, s32 *);
void func_0202c328(u8 *actor, u8 cellIndex) {
    /* Move all occupied grid cells and recompute the footprint center from its anchor cells. */
    u8 *actorState = *(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE);
    u8 *footprint = *(u8 **)(actorState + BATTLE_FOOTPRINT_STATE);
    s32 positionSum[3];
    u8 *cell;
    s8 shape;

    if (actor == NULL) {
        return;
    }

    shape = *(s8 *)(footprint + BATTLE_FOOTPRINT_SHAPE);
    if (shape == BATTLE_FOOTPRINT_SINGLE) {
        func_0202be58(actor, *(s8 *)footprint);
        cell = func_0202bdf0(actor, cellIndex, 0);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_X) = *(s32 *)(cell + 4);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Y) = *(s32 *)(cell + 8);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Z) = *(s32 *)(cell + 0xc);
    } else if (shape == BATTLE_FOOTPRINT_WIDE) {
        func_0202be58(actor, *(s8 *)footprint);
        func_0202be58(actor, *(s8 *)footprint + 1);
        cell = func_0202bdf0(actor, cellIndex, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, cellIndex + 1, 2);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_X) = positionSum[0] / 2;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Y) = positionSum[1] / 2;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Z) = positionSum[2] / 2;
    } else if (shape == BATTLE_FOOTPRINT_TALL) {
        func_0202be58(actor, *(s8 *)footprint);
        func_0202be58(actor, *(s8 *)footprint - 3);
        cell = func_0202bdf0(actor, cellIndex, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, cellIndex - 3, 1);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_X) = positionSum[0] / 2;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Y) = positionSum[1] / 2;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Z) = positionSum[2] / 2;
    } else if (shape == BATTLE_FOOTPRINT_SQUARE) {
        func_0202be58(actor, *(s8 *)footprint);
        func_0202be58(actor, *(s8 *)footprint + 1);
        func_0202be58(actor, *(s8 *)footprint - 3);
        func_0202be58(actor, *(s8 *)footprint - 2);
        cell = func_0202bdf0(actor, cellIndex, 0);
        positionSum[0] = *(s32 *)(cell + 4);
        positionSum[1] = *(s32 *)(cell + 8);
        positionSum[2] = *(s32 *)(cell + 0xc);
        cell = func_0202bdf0(actor, cellIndex - 3, 1);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        cell = func_0202bdf0(actor, cellIndex + 1, 2);
        func_020020f8(positionSum, (s32 *)(cell + 4), positionSum);
        func_0202bdf0(actor, cellIndex - 2, 3);
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_X) = positionSum[0] / 3;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Y) = positionSum[1] / 3;
        *(s32 *)(footprint + BATTLE_FOOTPRINT_CENTER_Z) = positionSum[2] / 3;
    }

    *(s8 *)footprint = cellIndex;
}

u8 *func_0202c5a0(u8 *actor) {
    /* Return the footprint center for battle unit kinds zero and one. */
    u8 *actorState = *(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE);
    u8 *footprint = *(u8 **)(actorState + BATTLE_FOOTPRINT_STATE);
    u8 *unitData;
    u8 unitKind;
    if (actor != NULL) {
        unitData = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
        unitKind = *unitData;
        if (unitKind == 0) return footprint + BATTLE_FOOTPRINT_CENTER_X;
        if (unitKind == 1) return footprint + BATTLE_FOOTPRINT_CENTER_X;
    }
    return NULL;
}

s32 func_0202c5d8(u8 *actor) {
    u8 *unitData;
    u8 unitKind;
    u8 *actorState;
    s8 *cellIndexPtr;
    s8 cellIndex;
    u8 *occupantLink;
    u8 occupantIndex;
    u8 *occupant;
    /* Return the actor's index in its cell's occupant list; kind zero uses index one. */
    if (actor == NULL) goto fail;
    unitData = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
    unitKind = *unitData;
    if (unitKind == 0) return 1;
    if (unitKind != 1) goto fail;
    actorState = *(u8 **)(actor + BATTLE_FOOTPRINT_ACTOR_STATE);
    cellIndexPtr = *(s8 **)(actorState + BATTLE_FOOTPRINT_STATE);
    cellIndex = *cellIndexPtr;
    occupantIndex = 0;
    occupantLink = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_GRID_CELL_TABLE);
    occupantLink = *(u8 **)(occupantLink + BATTLE_CELL_OCCUPANT_LIST);
    while (occupantLink != NULL) {
        occupant = *(u8 **)occupantLink;
        if (occupant == actor) return occupantIndex;
        occupantLink = *(u8 **)(occupantLink + BATTLE_OCCUPANT_NEXT);
        occupantIndex++;
    }
fail:
    return -1;
}

s8 func_0202c658(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x128);
    s8 *q = *(s8 **)(p + 0x54);
    return *q;
}
