/* 43 functions from 0x020A94B8 to 0x020AA464 (main), found by ds-decomp. */
#include "common.h"
#include "object_grid_occupancy.h"
#include "fx_matrix44.h"
#include "quad_renderer.h"

extern void *data_02155c3c;
extern char data_02150098[];
extern void *func_0210c594(s32, void *);
extern void func_0210c5dc(void *);
extern void func_02005e80(char *, char *, s32);
extern void *func_02109b14(char *, s32);
extern void func_021091b4(void);
extern void func_020a9d60(void *);
extern void func_020a9b40(void *);
extern u8 *data_02162880;
extern u32 data_021601d4;
extern void func_020a9988(void);
extern void func_0210d9e4(void *);
void func_020a9a58(void);
void func_020a9abc(u8 *);
void func_020a9b28(void *);
extern void func_021167ac(void *, s32);
extern u8 *data_021600e4;
extern void func_020aa348(void *);
extern void linked_list_remove(void *, void *);
extern u16 func_02002404(s32, s32);
extern void func_020a655c(void *, void *, u16, s32, s32);
extern s32 func_020a932c(void *);
extern u32 data_021601d4;

extern void func_0210da44(void);
extern void func_020aa65c(void);
extern void func_02066b7c(s32, s32, void *);
extern void func_02066bdc(void);

extern void func_0210c5dc(void *);

extern void func_020a9aa8(void *);
/* Clear the secondary list, then unlink and free every node in the primary list. */
void func_020a9d60(void *listOwner) {
    void *node;
    func_020aa348(listOwner);
    while ((node = *(void **)listOwner) != NULL) {
        linked_list_remove(listOwner, node);
        func_020a9aa8(node);
    }
}

/* Draw the red connection strip twice with opposite perpendicular offsets. */
void func_020a9d9c(s32 startX, s32 startY, s32 endX, s32 endY) {
    s32 start[2];
    s32 end[2];
    u16 perpendicularAngle;
    start[0] = startX;
    start[1] = startY;
    end[0] = endX;
    end[1] = endY;
    func_020a655c(start, end, (u16)(func_02002404(endX - startX, endY - startY) - FX_ANGLE_90), 1, UI_CONNECTION_LINE_DEPTH);
    perpendicularAngle = func_02002404(start[0] - end[0], start[1] - end[1]);
    perpendicularAngle -= FX_ANGLE_90;
    func_020a655c(start, end, perpendicularAngle, 1, UI_CONNECTION_LINE_DEPTH);
}

/* Scale a grid point, apply its fixed bias, and translate it into display coordinates. */
void func_020a9e38(volatile s16 *x, volatile s16 *y) {
    u8 *grid = data_021600e4;
    *x = (*x * *(s32 *)(grid + OBJECT_GRID_POINT_SCALE)) / OBJECT_GRID_POINT_SCALE_ONE;
    *x -= OBJECT_GRID_POINT_BIAS_X;
    *y = (*y * *(s32 *)(grid + OBJECT_GRID_POINT_SCALE)) / OBJECT_GRID_POINT_SCALE_ONE;
    *y += OBJECT_GRID_POINT_BIAS_Y;
    *x = *(s32 *)(grid + OBJECT_GRID_POINT_TRANSLATE_X) + *x;
    *y = *(s32 *)(grid + OBJECT_GRID_POINT_TRANSLATE_Y) + *y;
}

/* Scale a coordinate pair by the grid's fixed-point display scale. */
void func_020a9ebc(s16 *x, s16 *y) {
    u8 *grid = data_021600e4;
    *x = (*x * *(s32 *)(grid + OBJECT_GRID_POINT_SCALE)) / OBJECT_GRID_POINT_SCALE_ONE;
    *y = (*y * *(s32 *)(grid + OBJECT_GRID_POINT_SCALE)) / OBJECT_GRID_POINT_SCALE_ONE;
}

void func_020aa0f0(void);
void func_020aa2b0(void);
void *func_020aa318(void);
s32 func_020aa1f4(u8 *);
void func_020a9ac8(void *);
u8 *func_020aa4d0(u16);
void func_021167f0(void *,void *);
/* Rebuild cell occupancy and collect unblocked cells covered by active objects. */
void func_020a9f08(void) {
u8 *grid=data_021600e4;
s16 row,column;
for(row=0;row<OBJECT_GRID_ROWS;row++) {
for(column=0;column<OBJECT_GRID_COLUMNS;column++) {
u8 *cell=grid+OBJECT_GRID_CELLS+row*OBJECT_GRID_ROW_STRIDE+column*OBJECT_GRID_CELL_SIZE;
*(u16 *)(cell+OBJECT_GRID_CELL_FLAGS)=0;
func_020a9ac8(cell);func_020aa348(cell);
}
}
{
u8 *object=*(u8 **)(grid+OBJECT_GRID_OBJECTS);
while(object) {
u16 flags=func_020aa1f4(object);
u8 *coverage=func_020aa4d0(*(u16 *)object);
if(coverage) {
u8 *coordinate=*(u8 **)(coverage+8);
while(coordinate) {
u8 *cell=grid+OBJECT_GRID_CELLS+*(s16 *)(coordinate+8)*OBJECT_GRID_ROW_STRIDE+*(s16 *)(coordinate+10)*OBJECT_GRID_CELL_SIZE;
*(u16 *)(cell+OBJECT_GRID_CELL_FLAGS)|=flags;
if(flags&2) {
u8 *link=func_020aa318();
*(u8 **)link=object;
func_021167f0(cell+12,link);
}
coordinate=*(u8 **)(coordinate+4);
}
}
object=*(u8 **)(object+OBJECT_GRID_OBJECT_NEXT);
}
}
func_020aa0f0();
{
u8 *object=*(u8 **)(grid+OBJECT_GRID_OBJECTS);
while(object) {
u8 *coverage=func_020aa4d0(*(u16 *)object);
if(coverage) {
u8 *coordinate=*(u8 **)(coverage+8);
while(coordinate) {
s32 notQueued=1;
u8 *cell=grid+OBJECT_GRID_CELLS+*(s16 *)(coordinate+8)*OBJECT_GRID_ROW_STRIDE+*(s16 *)(coordinate+10)*OBJECT_GRID_CELL_SIZE;
u16 flags=*(u16 *)(cell+OBJECT_GRID_CELL_FLAGS);
if(flags&8)notQueued=0;
if(notQueued && !(flags&4) && (flags&2)) {
u8 *link=func_0210c594(12,data_02155c3c);
*(u8 **)link=cell;
*(u16 *)(cell+OBJECT_GRID_CELL_FLAGS)|=8;
func_021167f0(grid+OBJECT_GRID_PENDING_CELLS,link);
}
coordinate=*(u8 **)(coordinate+4);
}
}
object=*(u8 **)(object+OBJECT_GRID_OBJECT_NEXT);
}
}
func_020aa2b0();
}

/* Unlink and free every pending-cell reference in the grid's queue. */
void func_020aa0f0(void) {
    u8 *grid = data_021600e4;
    u8 *cellReference = *(u8 **)(grid + OBJECT_GRID_PENDING_CELLS);
    if (cellReference == NULL) {
        return;
    }
    while (cellReference != NULL) {
        u8 *nextReference = *(u8 **)(cellReference + OBJECT_GRID_SELECTION_NEXT);
        linked_list_remove(grid + OBJECT_GRID_PENDING_CELLS, cellReference);
        if (cellReference != NULL) {
            func_0210c5dc(cellReference);
        }
        cellReference = nextReference;
    }
}

/* Clear registered references and start movement to the first node's negated coordinates. */
s32 func_020aa144(void) {
    u8 *node = *(u8 **)(data_021600e4 + 0x13c8);
    u8 *positionData;
    if (node == NULL) {
        return 0;
    }
    func_020aa65c();
    positionData = *(u8 **)(*(u8 **)(*(u8 **)node + 0xc));
    func_02066b7c(-*(s16 *)(positionData + 6), -*(s16 *)(positionData + 8), func_02066bdc);
    return 1;
}

extern u8 *data_021600e4;
extern s32 func_020a9194(void *);
extern s32 func_020a916c(s32);
extern s32 func_020a932c(void *);
extern u32 data_021601d4;
u32 func_020aa19c(void) {
    return *(u32 *)(data_021600e4 + 0x13c8);
}

extern void func_020aa334(void *);
extern u32 func_020aa19c(void);
extern void *func_020aa724(void);
extern volatile char func_020a795c(u32, u32 *, u32 *);
extern BOOL func_020bdb30(s32, s32);
void func_020aa1b4(void) {
    /* Remove and free the first pending cell entry from the object grid. */
    u8 *grid = data_021600e4;
    void *pendingCell = (void *)func_020aa19c();
    if (pendingCell == NULL) {
        return;
    }
    linked_list_remove(grid + OBJECT_GRID_PENDING_CELLS, pendingCell);
    if (pendingCell != NULL) {
        func_0210c5dc(pendingCell);
    }
}

/* Classify an object's grid occupancy as blocked, selected, or unselected. */
s32 func_020aa1f4(u8 *object) {
    s32 blocked = (s8) *(u32 *)(object + OBJECT_GRID_OBJECT_BLOCKED);
    u8 *selectionNode;
    u32 firstSelection, secondSelection;
    if (blocked != 0) {
        return OBJECT_GRID_BLOCKED;
    }
    selectionNode = (u8 *)func_020aa724();
    while (selectionNode != NULL) {
        firstSelection = 0;
        secondSelection = 0;
        func_020a795c(*(u32 *)selectionNode, &firstSelection, &secondSelection);
        if (firstSelection != 0 && *(u16 *)(firstSelection + OBJECT_GRID_SELECTION_OBJECT_ID) == *(u16 *)object) {
            return OBJECT_GRID_SELECTED;
        }
        if (secondSelection != 0 && *(u16 *)(secondSelection + OBJECT_GRID_SELECTION_OBJECT_ID) == *(u16 *)object) {
            return OBJECT_GRID_SELECTED;
        }
        selectionNode = *(u8 **)(selectionNode + OBJECT_GRID_SELECTION_NEXT);
    }
    return blocked ? 0 : OBJECT_GRID_UNSELECTED;
}

/* Set the field-state flag for every object in the grid's tracked-object list. */
void func_020aa2b0(void) {
    u8 *objectEntry = (u8 *)func_020aa724();
    u32 objectValueA = 0, objectValueB = 0;
    while (objectEntry != NULL) {
        func_020a795c(*(u32 *)objectEntry, &objectValueA, &objectValueB);
        func_020bdb30((u16) *(u32 *)objectEntry, 1);
        objectEntry = *(u8 **)(objectEntry + 8);
    }
}

void *func_020aa318(void) {
    return func_0210c594(0xc, data_02155c3c);
}

void func_020aa334(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Unlink and free every node in the owner's secondary list. */
void func_020aa348(void *listOwner) {
    void *node;
    while ((node = *(void **)((u8 *)listOwner + 0xc)) != NULL) {
        linked_list_remove((u8 *)listOwner + 0xc, node);
        func_020aa334(node);
    }
}

void *func_020aa380(void) {
    return func_0210c594(0xc, data_02155c3c);
}

void func_020aa39c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Allocate a zeroed world fog group and initialize its entry list. */
void *func_020aa3b0(void) {
    u8 *fogGroup = (u8 *)func_0210c594(WORLD_FOG_GROUP_BYTES, data_02155c3c);
    func_021167ac(fogGroup + WORLD_FOG_GROUP_ENTRIES, 0);
    return fogGroup;
}

extern void func_020aa39c(void *);
/* Unlink and free every world fog entry, then free its owning group. */
void func_020aa3e0(u8 *fogGroup) {
    u8 *fogEntry;
    if (fogGroup == NULL) {
        return;
    }
    fogEntry = *(u8 **)(fogGroup + WORLD_FOG_GROUP_ENTRIES);
    while (fogEntry != NULL) {
        u8 *nextEntry = *(u8 **)(fogEntry + INTRUSIVE_LINK_NEXT);
        linked_list_remove(fogGroup + WORLD_FOG_GROUP_ENTRIES, fogEntry);
        func_020aa39c(fogEntry);
        fogEntry = nextEntry;
    }
    if (fogGroup != NULL) {
        func_0210c5dc(fogGroup);
    }
}

extern void *data_021601d8;
extern void func_020aa464(void);
extern void func_020aa65c(void);
extern void func_02066b7c(s32, s32, void *);
extern void func_02066bdc(void);
/* Replace the fog-group list with an empty list whose node links begin at offset zero. */
void func_020aa430(void) {
    void *fogGroups;
    func_020aa464();
    fogGroups = func_0210c594(0xc, data_02155c3c);
    data_021601d8 = fogGroups;
    func_021167ac(fogGroups, 0);
}

