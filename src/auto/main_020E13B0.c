/* 12 functions from 0x020E13B0 to 0x020E1EC8 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
#include "battle_search_ui.h"

typedef SolidQuadDescriptor Unk18;

typedef struct {
    u16 unk[10];
} Unk20;

extern u32 data_02155c3c;
extern u8 *data_02160a74;
extern const Unk18 data_02144970;
extern const Unk20 data_02144998;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern void func_020a5858(void *);
extern void func_021099f8(void *);
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern u8 **data_02160244;
extern u8 *func_0202c820(u8);
extern void func_020c34c8(u32 *, u32, u32, u32, u32, u32, u32, u16);
extern void func_020c35c4(u32 *, u32, u32, u32, u32, u32, u32, u16);

/* Draw a battle-grid cell marker: shape for the occupant (mode 0) or a flat highlight (modes 1/2). */
void func_020e13b0(s32 cell, s32 mode) {
    s32 color;
    u8 *palette = *(u8 **)(data_02160a74 + 0xb8);
    s32 shape = BATTLE_GRID_SHAPE_1x1;
    u32 pos[3];

    if (mode == 0) {
        u8 *unit = func_0202c820((u8)cell);
        if (unit != NULL) {
            s8 unit_shape = *(s8 *)(*(u8 **)(*(u8 **)(unit + 0x128) + 0x54) + 1);
            if (unit_shape == BATTLE_GRID_SHAPE_1x1) {
                pos[0] = *(u32 *)(unit + 0);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(unit + 8);
            } else if (unit_shape == BATTLE_GRID_SHAPE_2H) {
                shape = BATTLE_GRID_SHAPE_2H;
                pos[0] = *(u32 *)(unit + 0);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(unit + 8);
            } else if (unit_shape == BATTLE_GRID_SHAPE_2V) {
                shape = BATTLE_GRID_SHAPE_2V;
                pos[0] = *(u32 *)(unit + 0);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(unit + 8);
            } else if (unit_shape == BATTLE_GRID_SHAPE_2x2) {
                shape = BATTLE_GRID_SHAPE_2x2;
                pos[0] = *(u32 *)(unit + 0);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(unit + 8);
            } else if (unit_shape == BATTLE_GRID_SHAPE_NONE) {
                shape = BATTLE_GRID_SHAPE_NONE;
                pos[0] = *(u32 *)(unit + 0);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(unit + 8);
            }
        }
    }

    *(u8 *)(data_02160a74 + 0x1d2) = shape;

    if (cell >= 0 && cell <= 0xb) {
        u8 *node = *(u8 **)((u8 *)data_02160244 + cell * 4 + 8);
        if (node != NULL) {
            if (shape == BATTLE_GRID_SHAPE_1x1) {
                pos[0] = *(u32 *)(node + 4);
                pos[1] = 0x24000;
                pos[2] = *(u32 *)(node + 0xc);
            }
            *(u32 *)(data_02160a74 + 0x1d4) = pos[0];
            *(u32 *)(data_02160a74 + 0x1dc) = pos[2];
            color = *(s16 *)(palette + 0x10);
            if (mode == 0) {
                u32 x = pos[0];
                u32 z = pos[2];
                if (shape == BATTLE_GRID_SHAPE_1x1) {
                    func_020a3bbc(0x1d);
                    pos[1] = 0x24000;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                } else if (shape == BATTLE_GRID_SHAPE_2H) {
                    func_020a3bbc(0x47);
                    pos[2] = z - 0x18000;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                    pos[2] = z + 0x18000;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, (u32)-0x18, 0x1f | (color << 5) | (color << 10));
                } else if (shape == BATTLE_GRID_SHAPE_2V) {
                    func_020a3bbc(0x45);
                    pos[0] = x - 0x11000;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                    pos[0] = x + 0x11000;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, (u32)-0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                } else if (shape == BATTLE_GRID_SHAPE_2x2) {
                    u32 x0, z0, x1, z1;
                    func_020a3bbc(0x46);
                    x0 = x - 0x11000;
                    z0 = z - 0x18000;
                    pos[0] = x0;
                    pos[2] = z0;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                    x1 = x + 0x11000;
                    pos[0] = x1;
                    pos[2] = z0;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, (u32)-0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                    z1 = z + 0x18000;
                    pos[0] = x0;
                    pos[2] = z1;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, 0x11, (u32)-0x18, 0x1f | (color << 5) | (color << 10));
                    pos[0] = x1;
                    pos[2] = z1;
                    func_020c34c8(pos, 0, 0, 0x3f, 0x3f, (u32)-0x11, (u32)-0x18, 0x1f | (color << 5) | (color << 10));
                }
            } else if (mode == 1) {
                pos[1] = 0x21000;
                func_020c35c4(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
            } else if (mode == 2) {
                if (func_0202c820((u8)cell) == NULL) {
                    pos[1] = 0x21000;
                    func_020c35c4(pos, 0, 0, 0x3f, 0x3f, 0x11, 0x18, 0x1f | (color << 5) | (color << 10));
                }
            }
        }
    }

    if (*(u8 *)(data_02160a74 + 0x1d2) == BATTLE_GRID_SHAPE_NONE && cell >= 0 && cell <= 8) {
        u8 *node = *(u8 **)((u8 *)data_02160244 + 0x18);
        if (node != NULL) {
            *(u32 *)(data_02160a74 + 0x1d4) = *(u32 *)(node + 4);
            *(u32 *)(data_02160a74 + 0x1dc) = *(u32 *)(node + 0xc);
        }
    }
}

void func_020e1850(void) {
    BattleUiRecordTable *ui = (BattleUiRecordTable *)data_02160a74;
    u16 recordIndex;
    /* Clear all six stored fields in each of the ten battle UI records. */
    for (recordIndex = 0; recordIndex < BATTLE_UI_RECORD_COUNT; recordIndex++) {
        ui->records[recordIndex]->unk_00 = 0;
        ui->records[recordIndex]->unk_02 = 0;
        ui->records[recordIndex]->unk_04 = 0;
        ui->records[recordIndex]->unk_06 = 0;
        ui->records[recordIndex]->unk_08 = 0;
        ui->records[recordIndex]->unk_0c = 0;
    }
}

extern void func_020c33d8(u32 *, u32, u32, u32, u32, u32, u32);
/* Draw a textured highlight over each marked battle-grid cell unless highlights are hidden. */
void func_020e18b4(void) {
    u16 cellIndex;
    if (data_02160244 == NULL) {
        return;
    }
    if (*(u8 *)((u8 *)data_02160244 + BATTLE_CELL_HIGHLIGHTS_HIDDEN) != 0) {
        return;
    }
    if (*(u32 *)((u8 *)data_02160244 + BATTLE_CELL_HIGHLIGHT_MASK) == 0) {
        return;
    }
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = BATTLE_CELL_POLYGON_ATTR;
    func_020a3bbc(BATTLE_CELL_HIGHLIGHT_TEXTURE);
    for (cellIndex = 0; cellIndex < BATTLE_GRID_ICON_CELL_COUNT; cellIndex++) {
        if (*(u32 *)((u8 *)data_02160244 + BATTLE_CELL_HIGHLIGHT_MASK) & (1 << cellIndex)) {
            u8 *cell = *(u8 **)((u8 *)data_02160244 + cellIndex * 4 + BATTLE_CELL_POINTERS);
            if (cell != NULL) {
                u32 position[3];
                position[0] = *(u32 *)(cell + BATTLE_GRID_ICON_X);
                position[1] = BATTLE_CELL_HIGHLIGHT_HEIGHT;
                position[2] = *(u32 *)(cell + BATTLE_GRID_ICON_Z);
                func_020c33d8(position, 0, 0, BATTLE_CELL_HIGHLIGHT_TEXTURE_SIZE, BATTLE_CELL_HIGHLIGHT_TEXTURE_SIZE, BATTLE_CELL_HALF_WIDTH, BATTLE_CELL_HALF_DEPTH);
            }
        }
    }
}

void func_020e1998(void) {
/* Draw each visible battle-grid cell icon at its world position. */
u8 *cellNode;
u16 cellIndex;
if (data_02160244 == NULL || *((u8 *)data_02160244 + BATTLE_GRID_ICONS_HIDDEN) == 1) return;
*(volatile u32 *)0x040004a4 = 0x1f00c0;
func_020a3bbc(0x7a);
for (cellIndex=0;cellIndex<BATTLE_GRID_ICON_CELL_COUNT;cellIndex++) {
cellNode = data_02160244[cellIndex+2];
if (cellNode != NULL && cellNode[BATTLE_GRID_ICON_KIND] != 0) {
u32 position[3];
switch(cellNode[BATTLE_GRID_ICON_KIND]) {
case 1: func_020a3bbc(122); break;
case 2: func_020a3bbc(125); break;
case 3: func_020a3bbc(127); break;
case 4: func_020a3bbc(126); break;
case 5: func_020a3bbc(129); break;
case 6: func_020a3bbc(131); break;
case 7: func_020a3bbc(130); break;
case 8: func_020a3bbc(128); break;
case 9: func_020a3bbc(124); break;
case 10: func_020a3bbc(132); break;
case 11: func_020a3bbc(123); break;
case 12: func_020a3bbc(133); break;
}
position[0]=*(u32 *)(cellNode+BATTLE_GRID_ICON_X); position[1]=BATTLE_GRID_ICON_HEIGHT; position[2]=*(u32 *)(cellNode+BATTLE_GRID_ICON_Z);
func_020c33d8(position,0,0,0x1f,0x1f,0x11,0x18);
}
}
}

extern u8 **data_02160244;
/* Draw a textured base overlay at every existing battle-grid cell. */
void func_020e1b00(void) {
    u16 cell;
    if (data_02160244 == NULL) {
        return;
    }
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = BATTLE_CELL_POLYGON_ATTR;
    func_020a3bbc(BATTLE_CELL_BASE_TEXTURE);
    for (cell = 0; cell < BATTLE_CELL_COUNT; cell++) {
        u8 *node = *(u8 **)((u8 *)data_02160244 + cell * 4 + BATTLE_CELL_POINTERS);
        if (node != NULL) {
            u32 translation[3];
            translation[0] = *(u32 *)(node + BATTLE_CELL_NODE_X);
            translation[1] = BATTLE_CELL_BASE_HEIGHT;
            translation[2] = *(u32 *)(node + BATTLE_CELL_NODE_Z);
            func_020c34c8(translation, 0, 0, BATTLE_CELL_HIGHLIGHT_TEXTURE_SIZE, BATTLE_CELL_HIGHLIGHT_TEXTURE_SIZE, BATTLE_CELL_HALF_WIDTH, BATTLE_CELL_HALF_DEPTH, BATTLE_CELL_BASE_COLOR);
        }
    }
}

void func_020e1bc4(u16 depth, s32 strongerShade) {
    /* Draw the black screen rectangle at the requested depth and shade strength. */
    SolidQuadDescriptor shade = data_02144970;
    if (strongerShade == 0) {
        *(volatile u32 *)QUAD_GX_POLYGON_ATTR = BATTLE_SCREEN_SHADE_ALPHA_20;
    } else {
        *(volatile u32 *)QUAD_GX_POLYGON_ATTR = BATTLE_SCREEN_SHADE_ALPHA_24;
    }
    shade.unk[SOLID_QUAD_Z] = depth;
    shade.unk[SOLID_QUAD_COLOR] = BATTLE_SCREEN_SHADE_COLOR;
    func_021099f8(&shade);
}

void func_020e1c3c(void) {
    /* Remove and free every entry in the battle UI's list at 0x1a4. */
    void *entry;
    while ((entry = *(void **)(data_02160a74 + BATTLE_UI_LIST_1A4)) != NULL) {
        linked_list_remove(data_02160a74 + BATTLE_UI_LIST_1A4, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
}

/* Allocate an entry holding the supplied object and append it to the battle UI list. */
void *func_020e1c88(void *object) {
    void **entry = func_0210c594(0x14, data_02155c3c);
    *entry = object;
    func_021167f0(data_02160a74 + 0x1a4, entry);
    return entry;
}

/* Find the battle UI list entry that references the supplied object. */
void *func_020e1ccc(u32 object) {
    u8 *battleUi = data_02160a74;
    u8 *entry = *(u8 **)(battleUi + BATTLE_UI_LIST_1A4);
    while (entry != NULL) {
        if (*(u32 *)(entry + 0x0) == object) {
            return entry;
        }
        entry = *(u8 **)(entry + 0x10);
    }
    return NULL;
}

void func_020e1d08(u16 yOffset) {
    /* Draw the twelve-pixel battle marker at a caller-selected vertical offset. */
    Unk20 marker = data_02144998;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = BATTLE_SMALL_MARKER_POLYGON_ATTR;
    func_020a3bbc(BATTLE_SMALL_MARKER_TEXTURE);
    marker.unk[QUAD_DESC_TEXTURE_X] = 0;
    marker.unk[QUAD_DESC_TEXTURE_Y] = 0;
    marker.unk[QUAD_DESC_TEXTURE_WIDTH] = BATTLE_SMALL_MARKER_SIZE;
    marker.unk[QUAD_DESC_TEXTURE_HEIGHT] = BATTLE_SMALL_MARKER_SIZE;
    marker.unk[QUAD_DESC_DISPLAY_WIDTH] = BATTLE_SMALL_MARKER_SIZE;
    marker.unk[QUAD_DESC_DISPLAY_HEIGHT] = BATTLE_SMALL_MARKER_SIZE;
    marker.unk[QUAD_DESC_POSITION_Z] = BATTLE_SMALL_MARKER_Z;
    marker.unk[QUAD_DESC_POSITION_X] = BATTLE_SMALL_MARKER_X;
    marker.unk[QUAD_DESC_POSITION_Y] = yOffset + BATTLE_SMALL_MARKER_Y_OFFSET;
    func_021098ac(&marker);
}

extern u32 func_020a583c(void);
extern void battle_ui_setup_panel(void *, s32);
void func_020e1da0(void) {
    /* Allocate battle text panels and configure skill, enemy and search-help text. */
    u16 panelIndex;
    for (panelIndex = 0; panelIndex < BATTLE_UI_PANEL_COUNT; panelIndex++) {
        *(u32 *)(data_02160a74 + panelIndex * 4 + BATTLE_UI_PANELS) = func_020a583c();
    }
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x60), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x64), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x68), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x6c), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x70), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x74), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + 0x78), BATTLE_PANEL_ENEMY_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + BATTLE_SEARCH_UI_TITLE_PANEL), BATTLE_PANEL_SKILL_NAME);
    battle_ui_setup_panel(*(void **)(data_02160a74 + BATTLE_SEARCH_UI_HELP_PANEL), BATTLE_PANEL_SKILL_DESCRIPTION);
    battle_ui_setup_panel(*(void **)(data_02160a74 + BATTLE_SEARCH_UI_PROMPT_PANEL), BATTLE_PANEL_SEARCH_HELP);
}

void func_020e1e80(void) {
    /* Destroy and clear every text panel owned by the battle UI. */
    u16 panelIndex;
    for (panelIndex = 0; panelIndex < BATTLE_UI_PANEL_COUNT; panelIndex++) {
        func_020a5858(*(void **)(data_02160a74 + panelIndex * 4 + BATTLE_UI_PANELS));
        *(u32 *)(data_02160a74 + panelIndex * 4 + BATTLE_UI_PANELS) = 0;
    }
}

