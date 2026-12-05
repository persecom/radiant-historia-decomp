/* 13 functions from 0x02065E78 to 0x02066D84 (main), found by ds-decomp. */
#include "common.h"
typedef struct {s32 x,y,z;} Vec_6662c;
extern const s16 gSinCosTable[];
extern void func_020c55bc(void),func_02066d84(void),func_020c627c(void);
extern s32 func_0210c2f4(void *,void *);
extern s32 func_02002404(s32,s32);
extern void func_020a6ed0(s32),func_020669e0(s32);
extern void func_020a779c(void),func_020a7834(void),func_02066ce8(void),func_020aa8e8(void);

typedef TexturedQuadParameters Params_02066868;
extern const Params_02066868 data_0213fc60;

extern u32 data_02155c3c;
extern u8 *data_02160204;
extern u32 data_02162834[],data_0216bf84,data_02162830,data_0216281c,data_02162820[];
extern u8 *data_021600e0[];
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020a3b84(void);
extern void func_020e9f44(void);
extern void func_020a7494(void *);
extern void func_020a62d8(void *);
extern void func_020a5ed4(void *);
extern void func_020665e0(void);
extern void func_020a5858(void *);
extern void func_020aa464(void);
extern void func_020aa0f0(void);
extern void func_020aa76c(void *);
extern void func_02066c8c(void);
extern void func_020a78f0(void);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_02066594(void);
extern void func_020a6e90(void *);
extern void func_020f4a24(void);
extern void func_0210f138(void);
extern void *func_02003454(void);
extern void func_02008e68(s32, void *, s32);
extern void *func_020031bc(void);
void *func_0210c594(u32,u32);
void func_0206662c(void);
void func_02066868(void);
void func_02066c28(void);
u8 *func_020a5f14(void *,u16);
void *func_020a583c(void);

void func_0206643c(void) {
    /* Release the grid view, its resource lists, and sub-screen backgrounds. */
    if (*(void **)data_021600e0[1] != NULL) {
        func_0210c5dc(*(void **)data_021600e0[1]);
        *(void **)data_021600e0[1] = NULL;
    }
    func_020a3b84();
    func_020e9f44();
    func_020a7494(data_021600e0[1] + UI_GRID_TILE_LIST);
    func_020a62d8(data_021600e0[1] + UI_GRID_GROUP_LIST);
    func_020a5ed4(data_021600e0[1] + UI_GRID_PATH_LIST);
    func_020665e0();
    func_020a5858(*(void **)(data_021600e0[1] + UI_GRID_SECONDARY_RESOURCE));
    func_020a5858(*(void **)(data_021600e0[1] + UI_GRID_TERTIARY_RESOURCE));
    func_020aa464();
    func_020aa0f0();
    if (*(void **)(data_021600e0[1] + UI_GRID_OWNED_LIST) != NULL) {
        func_020aa76c(*(void **)(data_021600e0[1] + UI_GRID_OWNED_LIST));
        *(void **)(data_021600e0[1] + UI_GRID_OWNED_LIST) = NULL;
    }
    func_02066c8c();
    if (data_021600e0[1] != NULL) {
        func_020a78f0();
        func_0210da14(data_021600e0[1] + 8);
        func_0210dba0(data_021600e0[1] + 0x1c);
        func_020a5858(*(void **)(data_021600e0[1] + UI_GRID_PRIMARY_RESOURCE));
        func_02066594();
        func_020a6e90(data_021600e0[1] + UI_GRID_BACKGROUND_LIST);
        func_020a6e90(data_021600e0[1] + UI_GRID_OVERLAY_LIST);
        if (data_021600e0[1] != NULL) {
            func_0210c5dc(data_021600e0[1]);
            data_021600e0[1] = NULL;
        }
    }
    func_020f4a24();
    func_0210f138();
    func_02008e68(0, func_02003454(), 0x8000);
    func_02008e68(0, func_020031bc(), 0x4000);
}

void func_02066594(void) {
    /* Remove and free every node owned by the grid view's node list. */
    void *entry;
    while ((entry = *(void **)(data_021600e0[1] + UI_GRID_NODE_LIST)) != NULL) {
        linked_list_remove(data_021600e0[1] + UI_GRID_NODE_LIST, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

void func_020665e0(void) {
    /* Unlink and free all auxiliary nodes owned by the grid view. */
    void *auxNode;
    while ((auxNode = *(void **)(data_021600e0[1] + UI_GRID_AUX_NODE_LIST)) != NULL) {
        linked_list_remove(data_021600e0[1] + UI_GRID_AUX_NODE_LIST, auxNode);
        if (auxNode != NULL) {
            func_0210c5dc(auxNode);
        }
    }
}

void func_0206662c(void) {
    /* Update grid scrolling, follow the target, and refresh the UI sprites. */
    u8 *gridState=data_021600e0[1];
    UiGridVector targetPosition,viewPosition;
    s32 angle,sine,cosine;
    *(s32 *)(gridState + UI_GRID_INTEGER_ZOOM)=*(s32 *)(gridState + UI_GRID_ZOOM)/UI_GRID_FIXED_ONE;
    func_020c55bc();
    if(!(*(u32 *)(gridState+0x3c)&2) && *(s8 *)(gridState+0x68)==1) {
        if(*(s32 *)(gridState+0x88)) {
            *(s32 *)(gridState+0xc0)=*(s32 *)(gridState + UI_GRID_SCROLL_X)-*(s32 *)(gridState+0x9c)/2;
            *(s32 *)(gridState+0xc4)=*(s32 *)(gridState + UI_GRID_SCROLL_Y)-*(s32 *)(gridState+0xa0)/2;
        }
        *(u32 *)(gridState+0x88)&=~16;
        *(u32 *)(gridState+0x88)&=~32;
        if(*(s32 *)(gridState + UI_GRID_SCROLL_X)>-64)*(s32 *)(gridState + UI_GRID_SCROLL_X)=-64;
        if(*(s32 *)(gridState + UI_GRID_SCROLL_X)<-432)*(s32 *)(gridState + UI_GRID_SCROLL_X)=-432;
        if(*(s32 *)(gridState + UI_GRID_SCROLL_Y)>-52)*(s32 *)(gridState + UI_GRID_SCROLL_Y)=-52;
        if(*(s32 *)(gridState + UI_GRID_SCROLL_Y)<-432)*(s32 *)(gridState + UI_GRID_SCROLL_Y)=-432;
        *(u32 *)(gridState+0x88)&=~64;
    }
    func_02066d84();
    if(*(s32 *)(gridState+0x40)) {
        if(!*(s32 *)(gridState+0x38)) {
            *(s32 *)(gridState+0x34)=1;*(s32 *)(gridState+0x38)=1;
        }
    }
    func_020c627c();
    targetPosition=*(UiGridVector *)(data_021600e0[1] + UI_GRID_TARGET_POSITION);
    viewPosition.x=-*(s32 *)(data_021600e0[1] + UI_GRID_VIEW_X);
    viewPosition.z=-*(s32 *)(data_021600e0[1] + UI_GRID_VIEW_Z);
    func_0210c2f4(&viewPosition,&targetPosition);
    if(func_0210c2f4(&viewPosition,&targetPosition)>UI_GRID_FOLLOW_THRESHOLD) {
        angle=func_02002404(viewPosition.x-targetPosition.x,viewPosition.z-targetPosition.z);
        angle=(angle%65536)>>4;
        sine=gSinCosTable[angle*2];
        cosine=gSinCosTable[angle*2+1];
        *(s32 *)((*(u8 *volatile *)&data_021600e0[1]) + UI_GRID_VIEW_X)+=sine*2;
        *(s32 *)((*(u8 *volatile *)&data_021600e0[1]) + UI_GRID_VIEW_Z)+=cosine*2;
        {u8 *currentState=*(u8 *volatile *)&data_021600e0[1];*(s32 *)(currentState + UI_GRID_SCROLL_X)=*(s32 *)(currentState + UI_GRID_VIEW_X)>>12;}
        {u8 *currentState=*(u8 *volatile *)&data_021600e0[1];*(s32 *)(currentState + UI_GRID_SCROLL_Y)=*(s32 *)(currentState + UI_GRID_VIEW_Z)>>12;}
    }
    func_020a6ed0(UI_GRID_UPDATE);func_020669e0(1);
    {
        s32 *backgroundScroll=*(s32 **)gridState;
        *(volatile u32 *)0x4001010=(backgroundScroll[0]&0x1ff)|((backgroundScroll[1]<<16)&0x1ff0000);
    }
    func_020a779c();func_020a7834();func_02066ce8();func_020aa8e8();
}

void func_020a3bbc(s32);
void func_021098ac(void *);
void func_020a7194(void *);
void func_020a72b8(void *);
void func_020be0ec(void);
void func_020aa94c(void);
void func_020a638c(void *,s32,void *,s32);
void func_020a6020(void);
void func_02066868(void) {
    /* Draw four zoomed background tiles, sprite layers, and connecting paths for the grid view. */
    u8 *gridState = data_021600e0[1];
    s32 tileIndex;
    TexturedQuadParameters quad = data_0213fc60;

    *(volatile u32 *)0x40004a4 = 0x1f0080;
    *(volatile u32 *)0x4000480 = 0x7fff;
    quad.v[TEXTURED_QUAD_SOURCE_X] = 0;
    quad.v[TEXTURED_QUAD_SOURCE_Y] = 0;
    quad.v[TEXTURED_QUAD_WIDTH] = 256;
    quad.v[TEXTURED_QUAD_HEIGHT] = 256;
    {
        u8 *currentGridState = *(u8 *volatile *)&data_021600e0[1];
        quad.v[TEXTURED_QUAD_SCALED_WIDTH] = (*(s32 *)(currentGridState + UI_GRID_ZOOM) * 256) / 4096;
        quad.v[TEXTURED_QUAD_SCALED_HEIGHT] = (*(s32 *)(currentGridState + UI_GRID_ZOOM) * 256) / 4096;
    }
    for (tileIndex = 0; tileIndex < 4; tileIndex++) {
        s32 x, y, scale, tileY;
        func_020a3bbc(tileIndex);
        x = ((tileIndex % 2) << 8) - ((tileIndex % 2) << 3);
        scale = *(s32 *)(data_021600e0[1] + UI_GRID_ZOOM);
        y = tileIndex / 2;
        x = (x * scale) / 4096;
        tileY = (y << 8) - (y << 3);
        y = (tileY * scale) / 4096;
        quad.v[TEXTURED_QUAD_X] = *(s32 *)(data_021600e0[1] + UI_GRID_ORIGIN_X) + (x - 32);
        quad.v[TEXTURED_QUAD_Y] = *(s32 *)(data_021600e0[1] + UI_GRID_ORIGIN_Y) + (y + 8);
        func_021098ac(&quad);
    }
    func_020a7194(gridState + UI_GRID_BACKGROUND_LIST);
    func_020a72b8(gridState + UI_GRID_OVERLAY_LIST);
    func_020be0ec();
    func_020aa94c();
    func_020a638c(gridState + 0x118, *(s32 *)(gridState + UI_GRID_ZOOM), gridState + UI_GRID_ORIGIN_X, 0);
    func_020a6020();
}

void func_020ea5d4(void *, s32);
/* Position both marker sprites at the current map zoom and update their visibility. */
void func_020669e0(s32 enable) {
 u8 *marker;
 s32 x,y;
 if (!enable || !(marker=*(u8 **)((*(u8 *volatile *)&data_021600e0[1])+MAP_MARKER_LIST))) return;
 do {
 u8 *view=(*(u8 *volatile *)&data_021600e0[1]);
 u8 *sprite;
 s32 scale;
 x=*(s32 *)(marker+8)>>12;
 y=*(s32 *)(marker+12)>>12;
 scale=*(s32 *)(view+MAP_VIEW_SCALE);
 x=(x*scale)/MAP_MARKER_UNIT_SCALE;
 y=(y*scale)/MAP_MARKER_UNIT_SCALE;
 sprite=*(u8 **)marker;
 *(s32 *)(sprite+MAP_MARKER_SPRITE_X)=(*(s32 *)(view+MAP_VIEW_X)+(x-32))<<12;
 *(s32 *)(sprite+MAP_MARKER_SPRITE_Y)=(*(s32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_Y)+(y+8))<<12;
 *(u32 *)(sprite+MAP_MARKER_SPRITE_FLAGS)|=1;
 if (*(u32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_FLAGS)&2) *(u32 *)(sprite+MAP_MARKER_SPRITE_FLAGS)&=~1;
 if (*(s32 *)(sprite+4)==MAP_MARKER_SPRITE_RESOURCE) {
 if (*(s32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_SCALE)<MAP_MARKER_UNIT_SCALE) func_020ea5d4(sprite,1);
 else { s32 id=*(s32 *)(sprite+8); if(id==101||id==102||id==103||id==105||id==107) func_020ea5d4(sprite,0); else func_020ea5d4(sprite,1); }
 }
 sprite=*(u8 **)(marker+4);
 *(s32 *)(sprite+MAP_MARKER_SPRITE_X)=(*(s32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_X)+(x-32))<<12;
 *(s32 *)(sprite+MAP_MARKER_SPRITE_Y)=(*(s32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_Y)+(y+8))<<12;
 *(u32 *)(sprite+MAP_MARKER_SPRITE_FLAGS)|=1;
 if (*(u32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_FLAGS)&2) *(u32 *)(sprite+MAP_MARKER_SPRITE_FLAGS)&=~1;
 if (*(s32 *)(sprite+4)==MAP_MARKER_SPRITE_RESOURCE && *(s32 *)((*(u8 *volatile *)&data_021600e0[1])+MAP_VIEW_SCALE)<MAP_MARKER_UNIT_SCALE) *(u32 *)(sprite+MAP_MARKER_SPRITE_FLAGS)&=~1;
 marker=*(u8 **)(marker+MAP_MARKER_NEXT);
 } while(marker);
}

void func_02066b7c(u32 targetX, u32 targetY, u32 arrivalCallback) {
    /* Begin moving the grid view from its current position to the target. */
    u8 *gridView = data_021600e0[1];
    gridView[SCREEN_VIEW_MODE] = SCREEN_VIEW_MOVING_MODE_3;
    *(u32 *)(gridView + SCREEN_VIEW_TARGET) = targetX;
    *(u32 *)(gridView + SCREEN_VIEW_TARGET + 4) = 0;
    *(u32 *)(gridView + SCREEN_VIEW_TARGET + 8) = targetY;
    *(u32 *)(gridView + SCREEN_VIEW_MOTION_POSITION) = *(u32 *)(gridView + SCREEN_VIEW_POSITION);
    *(u32 *)(gridView + SCREEN_VIEW_MOTION_POSITION + 8) = *(u32 *)(gridView + SCREEN_VIEW_POSITION + 4);
    *(u32 *)(gridView + SCREEN_VIEW_ARRIVAL_CALLBACK) = arrivalCallback;
    *(u16 *)(gridView + 0x19c) = 0;
}

s32 func_02066bc4(void) {
    data_021600e0[1][0xe0] = 0;
    return 0;
}

extern void *func_020aa19c(void);
extern void func_020a6ca0(u16);
extern void func_020a9af0(void *, s16, s16);
extern void func_020a9d60(void *);
extern void func_020aa1b4(void);
extern s32 func_020aa144(void);
s32 func_02066bdc(void) {
    /* Look up each current-group node, then begin fading the group. */
    u8 *gridView = data_021600e0[1];
    u8 *groupNode = *(u8 **)(*(u8 **)func_020aa19c() + 0xc);
    while (groupNode != NULL) {
        func_020a6ca0(*(u16 *)(*(u8 **)groupNode + 4));
        groupNode = *(u8 **)(groupNode + 8);
    }
    gridView[0xe0] = 4;
    return 0;
}

/* Initialize every cell in the 12-by-11 object grid with its row and column. */
void func_02066c28(void) {
    u8 *grid = data_021600e0[1];
    s16 row, column;
    for (row = 0; row < OBJECT_GRID_ROWS; row++) {
        for (column = 0; column < OBJECT_GRID_COLUMNS; column++) {
            func_020a9af0(grid + OBJECT_GRID_CELLS + row * OBJECT_GRID_ROW_STRIDE + column * OBJECT_GRID_CELL_SIZE, row, column);
        }
    }
}

/* Release the object and auxiliary lists in every spatial grid cell. */
void func_02066c8c(void) {
    u8 *grid = data_021600e0[1];
    s16 row, column;
    for (row = 0; row < OBJECT_GRID_ROWS; row++) {
        for (column = 0; column < OBJECT_GRID_COLUMNS; column++) {
            func_020a9d60(grid + OBJECT_GRID_CELLS + row * OBJECT_GRID_ROW_STRIDE + column * OBJECT_GRID_CELL_SIZE);
        }
    }
}

void func_02066ce8(void) {
    /* Fade one current-group entry at a time, then advance or restore the grid view. */
    u8 *gridView = data_021600e0[1];
    u8 *entry;
    s32 fadedEntry;
    if (gridView[0xe0] != 4) {
        return;
    }
    entry = *(u8 **)(*(u8 **)func_020aa19c());
    fadedEntry = 0;
    while (entry != NULL) {
        if (*(s8 *)(entry + 8) > 0) {
            *(s8 *)(entry + 8) -= 7;
            fadedEntry = 1;
            if (*(s8 *)(entry + 8) < 0) {
                *(s8 *)(entry + 8) = 0;
            }
            break;
        }
        entry = *(u8 **)(entry + 0x10);
    }
    if (fadedEntry == 0) {
        func_020aa1b4();
        if (func_020aa144() == 0) {
            func_02066b7c(*(u32 *)(gridView + 0x50), *(u32 *)(gridView + 0x54), (u32)func_02066bc4);
        }
    }
}

