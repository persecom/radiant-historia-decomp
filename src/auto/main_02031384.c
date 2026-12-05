/* 11 functions from 0x02030878 to 0x02031724 (main), found by ds-decomp. */
#include "common.h"
#include "battle_marker_manager.h"
#include "battle_cell_trap.h"

extern u8 **data_02160244;
extern u32 data_02155c3c;

typedef struct UnkStruct_0203157c {
    void (*unk00)(void);
    s32 unk04;
    u8 unk08[0xC];
    void (*unk14)(void);
    s32 unk18;
    u8 unk1c[0xC];
    u8 unk28[4];
    u8 unk2c[0xC];
} UnkStruct_0203157c;
extern UnkStruct_0203157c *data_0216008c;

extern void func_0202e874(u8 *);
extern void *func_0203165c(u32, u32, u32, u32, u16);
extern void *func_02031c24(u32);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, u32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_021167ac(void *, s32);
extern void func_02031724(void);
extern void func_02031658(void);

extern void func_02022fb0(void *);
extern s32 func_02031384(u8 *, u32, s32);
extern u8 *func_020314dc(void *, s32);

s32 func_02031384(u8 *cell, u32 corner, s32 markerValue) {
    /* Create or hide one of a battle cell's four corner markers. */
    extern const u32 data_0213ee94[18];
    BattleCellCornerTable cornerIds = *(const BattleCellCornerTable *)(const void *)data_0213ee94;
    u16 cornerIndex;
    s32 x, y, z;
    u8 *marker;
    u16 value;

    cornerIndex = (u16)(*cell * 4 + corner);
    if (markerValue == BATTLE_CORNER_MARKER_HIDE) {
        marker = func_02031c24((u8)cornerIds.values[cornerIndex]);
        if (marker != NULL) {
            marker[BATTLE_CORNER_MARKER_FLAGS] |= BATTLE_CORNER_MARKER_HIDDEN;
        }
        return 0;
    }
    x = *(s32 *)(cell + 4);
    y = *(s32 *)(cell + 8);
    z = *(s32 *)(cell + 0xc);
    switch (corner) {
        case 0:
            x -= 0x11000;
            z -= 0x18000;
            y += 0x10000;
            break;
        case 1:
            x += 0x11000;
            z -= 0x18000;
            y += 0x10000;
            break;
        case 2:
            x -= 0x11000;
            z += 0x18000;
            y += 0x10000;
            break;
        case 3:
            x += 0x11000;
            z += 0x18000;
            y += 0x10000;
            break;
    }
    value = (u16)markerValue;
    marker = func_0203165c((u8)cornerIds.values[cornerIndex], 0, 0, 0, value);
    marker[BATTLE_CORNER_MARKER_FLAGS] = 0;
    *(u16 *)(marker + BATTLE_CORNER_MARKER_VALUE) = value;
    *(s32 *)(marker + 0xc) = x;
    *(s32 *)(marker + 0x10) = y;
    *(s32 *)(marker + 0x14) = z;
    return 0;
}

/* Clear traps marked for removal from each of the nine player grid cells. */
void func_02031498(void) {
    s32 cellIndex;
    for (cellIndex = 0; cellIndex < CELL_TRAP_PLAYER_GRID_CELLS; cellIndex++) {
        u8 *cell = data_02160244[2 + cellIndex];
        if (cell != NULL && (cell[CELL_TRAP_FLAGS] & CELL_TRAP_CLEAR_REQUESTED) != 0) {
            func_0202e874(cell);
        }
    }
}

/* Create or update a cell's value marker 64 units above its position. */
u8 *func_020314dc(void *cell, s32 markerValue) {
    u32 x = *(u32 *)((u8 *)cell + 4);
    u32 y = *(u32 *)((u8 *)cell + 8);
    u32 z = *(u32 *)((u8 *)cell + 0xc);
    u16 value = (u16)markerValue;
    u8 *marker = func_0203165c((u8)(*(u8 *)cell + BATTLE_CELL_VALUE_MARKER_ID_BASE), 0, 0, 0, value);
    marker[BATTLE_CORNER_MARKER_FLAGS] |= 9;
    *(u16 *)(marker + BATTLE_MARKER_VALUE) = value;
    *(u32 *)(marker + BATTLE_MARKER_X) = x;
    *(u32 *)(marker + BATTLE_MARKER_Y) = y + BATTLE_CELL_VALUE_MARKER_HEIGHT_FX;
    *(u32 *)(marker + BATTLE_MARKER_Z) = z;
    return marker;
}

/* Remove and free the value marker belonging to a battle cell. */
void func_02031534(u8 *cell) {
    void *marker = func_02031c24((u8)(cell[0] + BATTLE_CELL_VALUE_MARKER_ID_BASE));
    if (marker == NULL) {
        return;
    }
    linked_list_remove((u8 *)data_0216008c + BATTLE_MARKER_MANAGER_LIST, marker);
    if (marker != NULL) {
        func_0210c5dc(marker);
    }
}

/* Allocate the battle marker manager, register its callbacks, and initialize its list once. */
void func_0203157c(void) {
    if (data_0216008c != NULL) {
        return;
    }
    data_0216008c = func_0210c594(BATTLE_MARKER_MANAGER_BYTES, data_02155c3c);
    data_0216008c->unk00 = func_02031724;
    data_0216008c->unk04 = BATTLE_MARKER_UPDATE_PRIORITY;
    func_0210d9e4(data_0216008c);
    data_0216008c->unk14 = func_02031658;
    data_0216008c->unk18 = BATTLE_MARKER_UPDATE_PRIORITY - 1;
    func_0210db70(&data_0216008c->unk14);
    func_021167ac(&data_0216008c->unk2c, 0);
}

extern void func_020316d8(void);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_021167f0(void *, void *);
/* Free all battle markers, unregister both manager callbacks, and release the manager. */
void func_0203160c(void) {
    UnkStruct_0203157c **manager = &data_0216008c;
    if (*manager == NULL) {
        return;
    }
    func_020316d8();
    func_0210da14(*manager);
    func_0210dba0(&(*manager)->unk14);
    if (*manager != NULL) {
        func_0210c5dc(*manager);
        *manager = NULL;
    }
}

void func_02031658(void) {
}

/* Return an existing battle marker or create one at the supplied whole-unit position. */
void *func_0203165c(u32 markerId, u32 x, u32 y, u32 z, u16 value) {
    u8 *marker = func_02031c24(markerId);
    if (marker != NULL) {
        return marker;
    }
    marker = func_0210c594(BATTLE_MARKER_BYTES, data_02155c3c);
    marker[BATTLE_MARKER_ID] = markerId;
    *(u16 *)(marker + BATTLE_MARKER_VALUE) = value;
    *(u32 *)(marker + BATTLE_MARKER_X) = x << BATTLE_MARKER_POSITION_SHIFT;
    *(u32 *)(marker + BATTLE_MARKER_Y) = y << BATTLE_MARKER_POSITION_SHIFT;
    *(u32 *)(marker + BATTLE_MARKER_Z) = z << BATTLE_MARKER_POSITION_SHIFT;
    func_021167f0(&data_0216008c->unk2c, marker);
    return marker;
}

void func_020316d8(void) {
    /* Unlink and free every marker owned by the battle marker manager. */
    void *marker;
    while ((marker = *(void **)&data_0216008c->unk2c) != NULL) {
        linked_list_remove(&data_0216008c->unk2c, marker);
        if (marker != NULL) {
            func_0210c5dc(marker);
        }
    }
}

