/* 25 functions from 0x020BD38C to 0x020BE330 (main), found by ds-decomp. */
#include "common.h"
#include "field_save_snapshot.h"
extern u8 data_0215111c[], data_02151134[], data_02151144[];
extern u8 data_02151118[];
extern u8 *data_021600e4;
extern s32 func_020be1b0(void);
extern void func_020be330(void *);
extern void func_020be3a8(void *);
extern void func_020a9e38(s16 *, s16 *);

extern u8 *data_02160204;
extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, u32);
extern void func_021167f0(void *, void *);
extern void *func_020bd450(u8);

extern u8 *data_02160204;
extern u8 *data_02160078;
extern u8 *data_02160200;
extern void func_02008e68(s32, void *, s32);
extern u8 *func_020bd438(u8);
extern void func_020bd3b8(u8, u16, u8, u8);

void *func_020bd38c(void) {
    /* Allocate an empty runtime party-slot list. */
    void *partySlots = func_0210c594(PARTY_SLOT_LIST_BYTES, data_02155c3c);
    func_021167ac(partySlots, PARTY_SLOT_NODE_LINK_OFFSET);
    return partySlots;
}

/* Add a runtime party slot with initial flags and character identities if absent. */
void func_020bd3b8(u8 slotIndex, u16 flags, u8 characterIndex, u8 overrideCharacterId) {
    u8 *partySlots = *(u8 **)(data_02160204 + 0x90);
    if (func_020bd438(slotIndex) != NULL) {
        return;
    }
    u8 *slot = func_0210c594(PARTY_SLOT_RECORD_SIZE, data_02155c3c);
    u8 *node = func_0210c594(0x10, data_02155c3c);
    *(u16 *)(slot + 0) |= flags;
    *(u8 *)(slot + PARTY_SLOT_CHARACTER_INDEX) = characterIndex;
    *(u8 *)(slot + PARTY_SLOT_OVERRIDE_CHARACTER_ID) = overrideCharacterId;
    *(void **)(node + 0) = slot;
    *(u8 *)(node + 4) = slotIndex;
    func_021167f0(partySlots, node);
}

u8 *func_020bd438(u8 arg0) {
    void *p = func_020bd450(arg0);
    if (p != NULL) {
        return *(u8 **)p;
    }
    return NULL;
}

/* Find the runtime party-list node for the requested slot index. */
void *func_020bd450(u8 slotIndex) {
    u8 *slotNode = *(u8 **)(*(u8 **)(data_02160204 + 0x90));
    while (slotNode != NULL) {
        if (slotNode[4] == slotIndex) {
            return slotNode;
        }
        slotNode = *(u8 **)(slotNode + 0xc);
    }
    return NULL;
}

extern u8 *func_02021f10(u8);
/* Query a party slot's flags or character identity, or set its persistent flag 0x04. */
u16 func_020bd490(u32 query, u8 slotIndex) {
    u8 *slot = func_020bd438(slotIndex);
    if (slot == NULL) {
        return 0;
    }
    switch (query) {
        case PARTY_SLOT_QUERY_ACTIVE:
            if (slot == NULL) {
                return 0;
            }
            return (*(u16 *)slot & PARTY_SLOT_ACTIVE) ? 1 : 0;
        case PARTY_SLOT_QUERY_CHARACTER_ID:
            if (*(u16 *)slot & PARTY_SLOT_OVERRIDE_ID) {
                return slot[PARTY_SLOT_OVERRIDE_CHARACTER_ID];
            }
            return func_02021f10(slot[PARTY_SLOT_CHARACTER_INDEX])[PARTY_BODY_CHARACTER_ID];
        case PARTY_SLOT_QUERY_OVERRIDE:
            return (*(u16 *)slot & PARTY_SLOT_OVERRIDE_ID) ? 1 : 0;
        case PARTY_SLOT_QUERY_CHARACTER_INDEX:
            if (slot == NULL) {
                break;
            }
            return slot[PARTY_SLOT_CHARACTER_INDEX];
        case PARTY_SLOT_QUERY_FLAG_04:
            return (*(u16 *)slot & PARTY_SLOT_FLAG_04) ? 1 : 0;
        case PARTY_SLOT_SET_FLAG_04:
            *(u16 *)slot |= PARTY_SLOT_FLAG_04;
            break;
    }
    return 0;
}

/* Restore the seven runtime party slots from the persistent save record. */
void func_020bd574(void) {
    u8 slotIndex;
    for (slotIndex = 0; slotIndex < PARTY_SLOT_COUNT; slotIndex++) {
        u8 *slot = func_020bd438(slotIndex);
        if (slot == NULL) {
            func_020bd3b8(
                slotIndex,
                *(u16 *)(data_02160078 + PARTY_SLOT_SAVE_FLAGS + slotIndex * PARTY_SLOT_RECORD_SIZE),
                *(u8 *)(data_02160078 + PARTY_SLOT_SAVE_CHARACTER_INDEX + slotIndex * PARTY_SLOT_RECORD_SIZE),
                *(u8 *)(data_02160078 + PARTY_SLOT_SAVE_OVERRIDE_CHARACTER_ID + slotIndex * PARTY_SLOT_RECORD_SIZE)
            );
        } else {
            *(u16 *)(slot + 0) = *(u16 *)(data_02160078 + PARTY_SLOT_SAVE_FLAGS + slotIndex * PARTY_SLOT_RECORD_SIZE);
            *(u8 *)(slot + PARTY_SLOT_CHARACTER_INDEX) = *(u8 *)(data_02160078 + PARTY_SLOT_SAVE_CHARACTER_INDEX + slotIndex * PARTY_SLOT_RECORD_SIZE);
            *(u8 *)(slot + PARTY_SLOT_OVERRIDE_CHARACTER_ID) = *(u8 *)(data_02160078 + PARTY_SLOT_SAVE_OVERRIDE_CHARACTER_ID + slotIndex * PARTY_SLOT_RECORD_SIZE);
        }
    }
}

/* Apply pending frontline activation changes and clear temporary character overrides. */
void func_020bd608(void) {
    u8 slotIndex;
    for (slotIndex = 0; slotIndex < PARTY_SLOT_FRONTLINE_COUNT; slotIndex++) {
        u8 *slot = func_020bd438(slotIndex);
        if (*(u16 *)slot & PARTY_SLOT_ACTIVATE_PENDING) {
            *(u16 *)slot |= PARTY_SLOT_ACTIVE;
            *(u16 *)slot &= (u16)~PARTY_SLOT_ACTIVATE_PENDING;
        }
        if (*(u16 *)slot & PARTY_SLOT_OVERRIDE_ID) {
            *(u16 *)slot &= (u16)~PARTY_SLOT_OVERRIDE_ID;
            slot[PARTY_SLOT_OVERRIDE_CHARACTER_ID] = 0;
        }
        if (*(u16 *)slot & PARTY_SLOT_DEACTIVATE_PENDING) {
            *(u16 *)slot &= (u16)~PARTY_SLOT_ACTIVE;
            *(u16 *)slot &= (u16)~PARTY_SLOT_DEACTIVATE_PENDING;
        }
    }
}

s32 func_020bdf24(volatile s32, ...);
void func_020bd690(void) {
    /* Restore runtime field flags and player position from the saved configuration. */
    u8 entryIndex,groupByte;
    if(data_02160200 == NULL) data_02160200=func_0210c594(0x1a0,data_02155c3c);
    for(entryIndex=0;entryIndex<FIELD_SAVE_WORD_COUNT;entryIndex++) *(u32*)(data_02160200+entryIndex*4)=*(u32*)(data_02160078+entryIndex*4 + FIELD_SAVE_WORDS_OFFSET);
    for(entryIndex=0;entryIndex<4;entryIndex++) data_02160200[entryIndex+0x16c]=data_02160078[entryIndex+0x1674];
    for(entryIndex=0;entryIndex<FIELD_SAVE_GROUP_COUNT;entryIndex++) {
        *(FieldSaveHalfwordPair*)(data_02160200+entryIndex*4+0x170)=*(FieldSaveHalfwordPair*)(data_02160078+entryIndex*4+0x1668);
        *(u16*)(data_02160200+entryIndex*2+0x17c)=*(u16*)(data_02160078+entryIndex*2+0x167a);
        *(u32*)(data_02160200+entryIndex*4+0x184)=*(u32*)(data_02160078+entryIndex*4+0x165c);
        for(groupByte=0;groupByte<FIELD_SAVE_GROUP_BYTES;groupByte++) *(s8*)((u8*)(entryIndex*5)+(u32)data_02160200+groupByte+0x190)=*(s8*)((u8*)(entryIndex*5)+(u32)data_02160078+groupByte+0x1681);
    }
    data_02160204[0x110]=data_02160078[0x32];
    data_02160204[0x113]=*(s8*)(data_02160078+0x34);
    data_02160204[0x114]=data_02160078[0x35];
    data_02160204[0x11c]=data_02160078[0x36];
    *(u16*)(data_02160204+0x148)=*(u16*)(data_02160078+0x22);
    *(u16*)(data_02160204 + FIELD_RUNTIME_AREA_TYPE)=*(u16*)(data_02160078 + FIELD_SAVE_AREA_TYPE);
    *(FieldSaveHalfwordPair*)(data_02160204+0x74)=*(FieldSaveHalfwordPair*)(data_02160078 + FIELD_SAVE_PLAYER_X);
    *(u16*)(data_02160204+0x78)=*(u16*)(data_02160078 + FIELD_SAVE_PLAYER_DIRECTION);
    func_020bdf24((s32)data_0215111c);
    func_020bdf24((s32)data_02151134,*(s16*)(data_02160204+0xf6));
    func_020bdf24((s32)data_02151144,*(u16*)(data_02160204 + FIELD_RUNTIME_AREA_TYPE));
}

extern u8 *data_021600ac;
extern u8 data_02151154[], data_0215116c[], data_0215117c[];
/* Save runtime field state to configuration, including player position when requested. */
void func_020bd8c8(void) {
    u8 entryIndex, groupByte;
    if (data_02160200 == NULL) {
        return;
    }
    for (entryIndex = 0; entryIndex < FIELD_SAVE_WORD_COUNT; entryIndex++) {
        *(u32 *)(data_02160078 + entryIndex * 4 + FIELD_SAVE_WORDS_OFFSET) = *(u32 *)(data_02160200 + entryIndex * 4);
    }
    for (entryIndex = 0; entryIndex < 4; entryIndex++) {
        data_02160078[entryIndex + 0x1674] = data_02160200[entryIndex + 0x16c];
    }
    for (entryIndex = 0; entryIndex < FIELD_SAVE_GROUP_COUNT; entryIndex++) {
        *(FieldSaveHalfwordPair *)(data_02160078 + entryIndex * 4 + 0x1668) = *(FieldSaveHalfwordPair *)(data_02160200 + entryIndex * 4 + 0x170);
        *(u16 *)(data_02160078 + entryIndex * 2 + 0x167a) = *(u16 *)(data_02160200 + entryIndex * 2 + 0x17c);
        *(u32 *)(data_02160078 + entryIndex * 4 + 0x165c) = *(u32 *)(data_02160200 + entryIndex * 4 + 0x184);
        for (groupByte = 0; groupByte < FIELD_SAVE_GROUP_BYTES; groupByte++) {
            *(s8 *)((u8 *)(entryIndex * 5) + (u32)data_02160078 + groupByte + 0x1681) = *(s8 *)((u8 *)(entryIndex * 5) + (u32)data_02160200 + groupByte + 0x190);
        }
    }
    data_02160078[0x32] = data_02160204[0x110];
    data_02160078[0x34] = *(s8 *)(data_02160204 + 0x113);
    data_02160078[0x35] = data_02160204[0x114];
    data_02160078[0x36] = data_02160204[0x11c];
    *(u16 *)(data_02160078 + 0x22) = *(u16 *)(data_02160204 + 0x148);
    if (*(u32 *)(data_02160200 + FIELD_RUNTIME_FLAGS) & FIELD_RUNTIME_SAVE_POSITION) {
        *(u16 *)(data_02160078 + FIELD_SAVE_AREA_TYPE) = *(u16 *)(data_02160204 + FIELD_RUNTIME_AREA_TYPE);
        if (data_021600ac != NULL && *(u8 **)(data_021600ac + 0x68) != NULL) {
            u8 *player = *(u8 **)(data_021600ac + 0x68);
            if (data_021600ac != NULL && player != NULL) {
                *(u16 *)(data_02160078 + FIELD_SAVE_PLAYER_X) = *(s32 *)(player + 0x0) >> 12;
                *(u16 *)(data_02160078 + FIELD_SAVE_PLAYER_Z) = *(s32 *)(player + 0x8) >> 12;
                *(u16 *)(data_02160078 + FIELD_SAVE_PLAYER_DIRECTION) = *(u16 *)(player + 0x92);
            }
        }
    }
    func_020bdf24((s32)data_02151154);
    func_020bdf24((s32)data_0215116c, *(s16 *)(data_02160204 + 0xf6));
    func_020bdf24((s32)data_0215117c, *(u16 *)(data_02160204 + FIELD_RUNTIME_AREA_TYPE));
}

BOOL func_020bdb30(s32 flagIndex, s32 enabled) {
    /* Set or clear a field-state flag; report whether field state is available. */
    if (data_02160200 != NULL) {
        if (enabled != 0) {
            ((u32 *)data_02160200)[(u32)flagIndex >> FIELD_STATE_WORD_SHIFT] |= 1 << (flagIndex % FIELD_STATE_BITS_PER_WORD);
        } else {
            ((u32 *)data_02160200)[(u32)flagIndex >> FIELD_STATE_WORD_SHIFT] &= ~(1 << (flagIndex % FIELD_STATE_BITS_PER_WORD));
        }
        return 1;
    }
    return 0;
}

/* Test a transient field-state bit, returning -1 when field state is unavailable. */
s8 func_020bdba0(s32 flagIndex) {
    if (data_02160200 != NULL) {
        return (((u32 *)data_02160200)[(u32)flagIndex >> 5] & (1 << (flagIndex % 32))) != 0;
    }
    return -1;
}

/* Save a field return slot and clear the runtime transition coordinates. */
void func_020bdbe8(s32 slot, volatile s32 x, s32 unused, volatile s32 z, ...)
{
    u16 *savedZ;
    s32 returnZ = z;
    u8 flagWordIndex = data_02151118[2];
    u32 flags;
    u8 bitIndex;
    for (bitIndex = 0; bitIndex < 32; bitIndex++)
    {
        flags = ((u32 *)data_02160200)[flagWordIndex];
        if (!data_02160200)
        {
        }
        if (flags & (1 << bitIndex))
        {
            break;
        }
    }
    *((u16 *)((data_02160200 + (slot * 2)) + FIELD_RETURN_AREA)) = *((u16 *)(data_02160204 + FIELD_RUNTIME_AREA_TYPE));
    *((u16 *)((data_02160200 + (slot * 4)) + FIELD_RETURN_POSITION_X)) = x >> 12;
    savedZ = (u16 *)((data_02160200 + (slot * 4)) + FIELD_RETURN_POSITION_Z);
    *savedZ = returnZ >> 12;
    *((u16 *)(data_02160204 + FIELD_RUNTIME_PLAYER_X)) = 0;
    *((u16 *)(data_02160204 + FIELD_RUNTIME_PLAYER_Z)) = 0;
    (data_02160200 + (slot + 1))[FIELD_RETURN_MODES] = data_02160200[FIELD_RETURN_MODES];
    *((u32 *)((data_02160200 + (slot * 4)) + FIELD_RETURN_FLAGS)) = ((u32 *)data_02160200)[flagWordIndex];
}

/* Restore a valid return slot's area, X/Z coordinates, and saved field mode. */
s32 func_020bdcc0(s32 slotIndex) {
    u16 area = *(u16 *)(data_02160200 + slotIndex * 2 + FIELD_RETURN_AREA);
    if (area == 0 || *(void **)(data_02160200 + slotIndex * 4 + FIELD_RETURN_FLAGS) == NULL) {
        return 0;
    }
    *(u16 *)(data_02160204 + FIELD_RUNTIME_AREA_TYPE) = area;
    *(FieldSaveHalfwordPair *)(data_02160204 + FIELD_RUNTIME_PLAYER_X) = *(FieldSaveHalfwordPair *)(data_02160200 + slotIndex * 4 + FIELD_RETURN_POSITION_X);
    s32 modeIndex = slotIndex + 1;
    data_02160200[FIELD_RETURN_MODES] = *(u8 *)(data_02160200 + modeIndex + FIELD_RETURN_MODES);
    return 1;
}

/* Return the first set selection bit in field state, or -1 when none is set. */
s8 func_020bdd40(void) {
    u8 bitIndex;
    u32 selectionMask = *(u32 *)(data_02160200 + FIELD_STATE_SELECTION_MASK);
    for (bitIndex = 0; bitIndex < FIELD_STATE_BITS_PER_WORD; bitIndex++) {
        if (selectionMask & (1 << bitIndex)) {
            return bitIndex;
        }
    }
    return -1;
}

void func_020bdd80(void) {
}

void func_020bdd84(void) {
}

void func_020bdd88(void) {
    /* Clear the field state buffer when it has been allocated. */
    if (data_02160200 != NULL) {
        func_02008e68(0, data_02160200, FIELD_STATE_BUFFER_BYTES);
    }
}

void func_020bddb0(u8 *arg0) {
    u32 zero = 0;
    u16 one = 1;
    *(u32 *)(arg0 + 0) = zero;
    *(u16 *)(arg0 + 4) = one;
}

void func_020bddc4(void) {
    /* Allocate zeroed persistent field state and establish its nonzero defaults. */
        s32 entryIndex;
    data_02160204=func_0210c594(0x150,data_02155c3c);
    *(u8 *)(data_02160204+0)=1;
    *(u16 *)(data_02160204+114)=41;
    *(u16 *)(data_02160204+116)=0;
    *(u16 *)(data_02160204+118)=0;
    *(u8 *)(data_02160204+126)=0;
    *(u8 *)(data_02160204+127)=0;
    *(u16 *)(data_02160204+124)=0;
    *(s8 *)(data_02160204+275)=-1;
    *(u8 *)(data_02160204+276)=0;
    *(u32 *)(data_02160204+128)=0;
    *(u8 *)(data_02160204+132)=9;
    *(u8 *)(data_02160204+133)=0;
    *(s8 *)(data_02160204+134)=-1;
    *(u8 *)(data_02160204+136)=0;
    *(u16 *)(data_02160204+112)=1;
    for(entryIndex=0;entryIndex<32;entryIndex++) *(u16 *)(data_02160204+0x94+entryIndex*2)=1;
    *(u16 *)(data_02160204+212)=1;
    *(u8 *)(data_02160204+215)=0;
    *(u8 *)(data_02160204+224)=0;
    *(s16 *)(data_02160204+244)=-1;
    *(s16 *)(data_02160204+246)=-1;
    *(u8 *)(data_02160204+277)=0;
    *(u8 *)(data_02160204+298)=0;
    *(u8 *)(data_02160204+284)=1;
    *(u8 *)(data_02160204+303)=0;
    *(u16 *)(data_02160204+306)=0;
    *(u16 *)(data_02160204+304)=0;
    *(u8 *)(data_02160204+308)=0;
    *(u8 *)(data_02160204+311)=0;
    *(u8 *)(data_02160204+309)=0;
    *(u8 *)(data_02160204+310)=0;
    *(u16 *)(data_02160204+328)=0;
    }

s32 func_020bdf24(volatile s32 arg0, ...) {
    arg0 = 0;
    return 0;
}

/* Dispatch game modes and preserve the previous mode and transition flags. */
void func_020bdf38(void){
s32 mode=35;
s32 clearedRequest=0,clearedTransitionFlags=0,fieldMode=2,initialMode=35;
for(;;){
u8 requestedMode=data_02160204[FIELD_RUNTIME_REQUESTED_MODE];
if(requestedMode){mode=requestedMode;data_02160204[FIELD_RUNTIME_REQUESTED_MODE]=clearedRequest;func_020212fc();}
data_02160204[FIELD_RUNTIME_PREVIOUS_MODE]=data_02160204[FIELD_RUNTIME_CURRENT_MODE];
data_02160204[FIELD_RUNTIME_CURRENT_MODE]=mode;
*(u16*)(data_02160204+FIELD_RUNTIME_PREVIOUS_TRANSITION_FLAGS)=*(u16*)(data_02160204+FIELD_RUNTIME_TRANSITION_FLAGS);
*(u16*)(data_02160204+FIELD_RUNTIME_TRANSITION_FLAGS)=clearedTransitionFlags;
switch(mode){
case 1:mode=func_020dbd0c();break;
case 2:mode=func_0203fd08();break;
case 4:mode=func_02065cc8();break;
case 9:mode=func_020988e8();break;
case 11:mode=func_020824e0();break;
case 12:mode=func_020cf464();break;
case 13:mode=func_020cf284();break;
case 14:mode=func_020b3778();break;
case 15:mode=func_0203c3bc();break;
case 35:mode=func_020a80dc();break;
case 36:mode=func_020a79a4();break;
case 18:mode=func_02045034();break;
case 30:mode=func_020b72e4(fieldMode);break;
case 31:mode=func_020764f4(initialMode);break;
case 37:mode=func_020bac80();break;
case 38:mode=func_020c9c3c();break;
case 29:mode=func_020cbfa8();break;
case 39:mode=func_02139fc4();break;
}
}
}

void func_020be30c(s16 *, s16 *);
/* Draw objects in visible grid cells and optionally outline each cell. */
void func_020be0ec(void) {
    u8 **visibleCells;
    s16 cellIndex;
    s32 visibleCount;
    u8 *screen = data_021600e4;
    visibleCount = func_020be1b0();
    s16 screenX, screenY;
    cellIndex = 0;
    if (visibleCount <= 0) return;
    visibleCells = (u8 **)(screen + OBJECT_GRID_VISIBLE_CELLS);
    do {
        func_020be330(visibleCells[cellIndex]);
        screenX = *(s16 *)(visibleCells[cellIndex] + OBJECT_GRID_CELL_ROW);
        screenY = *(s16 *)(visibleCells[cellIndex] + OBJECT_GRID_CELL_COLUMN);
        func_020be30c(&screenX, &screenY);
        func_020a9e38(&screenX, &screenY);
        screenY /= 8;
        screenX /= 4;
        if (screen[OBJECT_GRID_DEBUG_FLAGS] & OBJECT_GRID_DEBUG_DRAW_CELLS)
            func_020be3a8(visibleCells[cellIndex]);
        cellIndex++;
    } while (cellIndex < visibleCount);
}

void func_020be2d8(s16 *, s16 *);
/* Collect grid cells within the view's expanded screen bounds for drawing. */
s32 func_020be1b0(void) {
    u8 *screen = data_021600e4;
    s16 firstRow, firstColumn, screenX, screenY;
    u8 *rowCells;
    s16 column, visibleCount, row;
    s16 viewLeft = -(*(s32 *)(screen + OBJECT_GRID_VIEW_X) + OBJECT_GRID_VIEW_HALF_WIDTH);
    s16 viewTop = -(*(s32 *)(screen + OBJECT_GRID_VIEW_Y) + OBJECT_GRID_VIEW_HALF_HEIGHT);
    firstRow = viewLeft - OBJECT_GRID_TILE_PIXELS; firstColumn = viewTop - OBJECT_GRID_TILE_PIXELS;
    func_020be2d8(&firstRow, &firstColumn);
    visibleCount = 0;
    for (row = firstRow; row < OBJECT_GRID_ROWS; row++) {
        column = firstColumn;
        if (column >= OBJECT_GRID_COLUMNS) continue;
        rowCells = screen + OBJECT_GRID_CELLS + row * OBJECT_GRID_ROW_STRIDE;
        do {
            if (row < 0) break;
            screenX = row; screenY = column;
            func_020be30c(&screenX, &screenY);
            func_020a9e38(&screenX, &screenY);
            if (screenX < OBJECT_GRID_CLIP_LEFT || screenX > OBJECT_GRID_CLIP_RIGHT || screenY > OBJECT_GRID_CLIP_BOTTOM) break;
            *(u8 **)(screen + OBJECT_GRID_VISIBLE_CELLS + 4 * visibleCount) = rowCells + column * OBJECT_GRID_CELL_SIZE;
            visibleCount++;
            column++;
        } while (column < OBJECT_GRID_COLUMNS);
    }
    return visibleCount;
}

/* Convert biased screen coordinates to object-grid row and column indices. */
void func_020be2d8(s16 *row, s16 *column) {
    *row = (*row - 0x38) / OBJECT_GRID_TILE_PIXELS;
    *column = (*column - 0x28) / OBJECT_GRID_TILE_PIXELS;
}

/* Convert object-grid indices to screen coordinates using 32-pixel cells and a (56, 40) origin. */
void func_020be30c(s16 *rowX, s16 *columnY) {
    *rowX = (*rowX << 5) + 0x38;
    *columnY = (*columnY << 5) + 0x28;
}

