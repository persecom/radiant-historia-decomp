/* 5 functions from 0x0208A678 to 0x0208B398 (main), found by ds-decomp. */
#include "common.h"
#include "textured_quad.h"

extern u8 *data_021600b0;
extern void func_0208c420(s32, s32);

typedef MenuGridDrawPosition UnkVec3_0208b144;

extern void func_0208b398(UnkVec3_0208b144, s16);
void func_0208b198(void);
void func_0208b298(void);

typedef struct {
    s16 data[10];
} UnkBuf10_0208b198;

typedef struct {
    s16 data[27];
} UnkBuf27_0208b198;

extern UnkBuf10_0208b198 data_02140d4c;
extern UnkBuf27_0208b198 data_02140ec0;

extern void func_020a3bbc(u16);
extern void func_021098ac(void *);

extern u8 *data_0216010c;
extern u16 data_02162908[4];
extern u16 data_021626a8;
extern u8 data_021626b0[6];
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_020a3b84(void);
extern void func_02108ffc(void);
extern void func_020a31c8(s32);
extern void func_021167ac(void *, s32);
extern void func_020a033c(void *);
extern s32 func_020a2754(s32, s32, s32, s32);
extern void func_0210d27c(s32);
extern s32 func_020a2664(s32, s32, s32);
extern s32 func_0210c28c();
extern void func_020a994c(void *);
extern void func_02064b84(s32, s32, s32, s32);
extern void func_0208a5e0(void);
extern u32 func_020a1734(u32);
extern void func_0208c680(s32, s32, s32, s32, u16);
#pragma push
#pragma optimization_level 4
#pragma scheduling off

#pragma pop

void func_0208b110(void) {
    /* Draw the selected-entry banner and atlas panels during the menu's visible states. */
    u16 menuState = *(u16 *)(data_021600b0 + MENU_TRANSITION_STATE);
    if (menuState != MENU_GRID_DRAW_STATE_5 && menuState != MENU_GRID_DRAW_STATE_6) {
        return;
    }
    func_0208c420(0, 0);
    func_0208b198();
}

void func_0208b144(void) {
    /* Draw the menu grid panels and entries during its two visible states. */
    u8 *menu = data_021600b0;
    u16 state = *(u16 *)(menu + MENU_TRANSITION_STATE);
    if (state != MENU_GRID_DRAW_STATE_5 && state != MENU_GRID_DRAW_STATE_6) {
        return;
    }
    func_0208b298();
    func_0208b398(*(MenuGridDrawPosition *)(menu + MENU_EDGE_SCROLL_OFFSET), *(s16 *)(menu + MENU_GRID_DRAW_SELECTION));
}

void func_0208b198(void) {
    /* Draw three atlas panels, retaining the shared command's flags and depth. */
    UnkBuf10_0208b198 quad;
    UnkBuf27_0208b198 panelRecords;
    u16 panel;
    quad = data_02140d4c;
    panelRecords = data_02140ec0;
    *(volatile u32 *)0x040004a4 = 0x1f00c0;
    func_020a3bbc(0x1e);
    for (panel = 0; panel < ATLAS_PANEL_COUNT; panel++) {
        u16 recordOffset = panel * ATLAS_PANEL_RECORD_WORDS;
        quad.data[QUAD_SOURCE_X] = panelRecords.data[recordOffset + 0];
        quad.data[QUAD_SOURCE_Y] = panelRecords.data[recordOffset + 1];
        quad.data[QUAD_SOURCE_WIDTH] = panelRecords.data[recordOffset + 2];
        quad.data[QUAD_SOURCE_HEIGHT] = panelRecords.data[recordOffset + 3];
        quad.data[QUAD_X] = panelRecords.data[recordOffset + 4];
        quad.data[QUAD_Y] = panelRecords.data[recordOffset + 5];
        quad.data[QUAD_WIDTH] = panelRecords.data[recordOffset + 7];
        quad.data[QUAD_HEIGHT] = panelRecords.data[recordOffset + 8];
        func_021098ac(quad.data);
    }
}

extern UnkBuf10_0208b198 data_02140e50;
extern UnkBuf27_0208b198 data_02140e88;
void func_0208b298(void) {
    /* Draw three atlas panels using the shared command's depth and flags. */
    UnkBuf10_0208b198 quad;
    UnkBuf27_0208b198 panelRecords;
    u16 panel;

    quad = data_02140e50;
    panelRecords = data_02140e88;
    *(volatile u32 *)0x040004a4 = 0x1f00c0;
    func_020a3bbc(0x1e);
    for (panel = 0; panel < ATLAS_PANEL_COUNT; panel++) {
        u16 recordOffset = panel * ATLAS_PANEL_RECORD_WORDS;
        quad.data[QUAD_SOURCE_X] = panelRecords.data[recordOffset + 0];
        quad.data[QUAD_SOURCE_Y] = panelRecords.data[recordOffset + 1];
        quad.data[QUAD_SOURCE_WIDTH] = panelRecords.data[recordOffset + 2];
        quad.data[QUAD_SOURCE_HEIGHT] = panelRecords.data[recordOffset + 3];
        quad.data[QUAD_X] = panelRecords.data[recordOffset + 4];
        quad.data[QUAD_Y] = panelRecords.data[recordOffset + 5];
        quad.data[QUAD_WIDTH] = panelRecords.data[recordOffset + 7];
        quad.data[QUAD_HEIGHT] = panelRecords.data[recordOffset + 8];
        func_021098ac(quad.data);
    }
}

