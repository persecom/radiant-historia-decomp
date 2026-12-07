#ifndef TEXTURED_QUAD_H
#define TEXTURED_QUAD_H
#include "common.h"
/* Signed halfword command consumed by the 3D textured-quad renderer.
 * Source coordinates select an atlas rectangle; X/Y/Z place it on screen.
 * With flag bit 0 set, WIDTH/HEIGHT scale it independently of the source size.
 */
typedef struct { s16 data[10]; } TexturedQuadCommand;
/* Some quad templates are copied as five pairs of consecutive halfwords. */
typedef struct TexturedQuadHalfwordPair {
    u16 first;
    u16 second;
} TexturedQuadHalfwordPair;
enum { QUAD_TEMPLATE_PAIR_COUNT = 5, MENU_BANNER_PANEL_DEPTH = 10, MENU_PANEL_FULL_BRIGHTNESS = 31 };
/* Rounded panels may omit either vertical cap; the cap atlas cell is eight pixels. */
enum UiPanelCapLayout {
    UI_PANEL_RIGHT_CAP_ONLY = 0, UI_PANEL_LEFT_CAP_ONLY = 2,
    UI_PANEL_CAP_SIZE = 8, UI_PANEL_CAPS_HEIGHT = 16
};
/* Atlas panels use three records of nine halfwords, omitting the command flags. */
enum AtlasPanelLayout { ATLAS_PANEL_COUNT = 3, ATLAS_PANEL_RECORD_WORDS = 9 };
/* This two-part ornament reuses its top atlas cell with a vertically flipped bottom. */
enum UiMirroredPairLayout {
    UI_MIRRORED_PAIR_TEXTURE = 0x4e, UI_MIRRORED_PAIR_HEIGHT = 24
};
/* Battle corner indicator switches between adjacent atlas variants. */
enum BattleCornerIndicatorLayout {
    BATTLE_CORNER_TEXTURE = 0x29, BATTLE_CORNER_ALTERNATE_TEXTURE = 0x2a,
    BATTLE_CORNER_WIDTH = 45, BATTLE_CORNER_HEIGHT = 14,
    BATTLE_CORNER_X = 207, BATTLE_CORNER_Y = 4,
    BATTLE_CORNER_VARIANT_FLAG = 0x4000
};
/* Seven-halfword uniform-color quad used by battle HUD fades. */
typedef struct BattleHudFadeQuad { u16 unk[7]; } BattleHudFadeQuad;
enum BattleHudFadeQuadField {
    HUD_FADE_QUAD_DEPTH = 3, HUD_FADE_QUAD_COLOR = 6,
    HUD_FADE_WHITE = 0x7fff, HUD_FADE_BLACK = 0
};
enum TexturedQuadField {
    QUAD_FLAGS, QUAD_SOURCE_X, QUAD_SOURCE_Y, QUAD_SOURCE_WIDTH,
    QUAD_SOURCE_HEIGHT, QUAD_X, QUAD_Y, QUAD_Z, QUAD_WIDTH, QUAD_HEIGHT
};
/* Battle command rows use 17-pixel atlas cells and a 4-pixel screen inset. */
enum BattleCommandRowLayout {
    BATTLE_COMMAND_ROW_HEIGHT = 17,
    BATTLE_COMMAND_ROW_WIDTH = 79,
    BATTLE_COMMAND_ROW_INSET = 4
};
/* Inventory category entries are 0x40-byte records in the menu state. */
enum InventoryCategoryPanelLayout {
    INVENTORY_CATEGORY_RECORD_SIZE = 0x40,
    INVENTORY_CATEGORY_QUANTITY = 0x4890,
    INVENTORY_CATEGORY_ICON = 0x489c
};
/* Square sprite culling extends 100 pixels beyond the 256 by 192 viewport. */
enum UiSquareSpriteLayout {
    UI_SQUARE_SPRITE_SIZE = 68, UI_SQUARE_SPRITE_CULL_MARGIN = 100,
    UI_SQUARE_SPRITE_CULL_RIGHT = 356, UI_SQUARE_SPRITE_CULL_BOTTOM = 292
};
/* Three halfword coordinates passed by value when drawing the scrolling menu grid. */
typedef struct MenuGridDrawPosition {
    u16 x, y, z;
} MenuGridDrawPosition;
enum {
    MENU_GRID_DRAW_SELECTION = 0x1ea,
    MENU_GRID_DRAW_STATE_5 = 5, MENU_GRID_DRAW_STATE_6 = 6
};
/* Default horizontal panel uses five-pixel borders and a center slice starting at X=5. */
enum { UI_PANEL_DEFAULT_BORDER_WIDTH = 5, UI_PANEL_DEFAULT_CENTER_SOURCE_X = 5 };
#endif
#ifndef TEXTURED_QUAD_H
#define TEXTURED_QUAD_H
/* Halfword fields submitted to the scaled textured-quad renderer. */
enum TexturedQuadField {
    QUAD_FLAGS = 0, QUAD_X = 1, QUAD_Y = 2,
    QUAD_WIDTH = 3, QUAD_HEIGHT = 4,
    QUAD_TRANSLATE_X = 5, QUAD_TRANSLATE_Y = 6, QUAD_TRANSLATE_Z = 7,
    QUAD_SCALE_X = 8, QUAD_SCALE_Y = 9
};
#endif
