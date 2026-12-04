/* 8 functions from 0x02055E14 to 0x02056D10 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
extern u16 data_021626a8, data_021628f8;
extern u16 data_02162908[4];
extern u8 *data_02160204;
extern void func_020a8810(void *, s32);
extern void func_020a957c(void *);
extern void *func_020a94b8(void *);
extern void func_0210d27c(s32);
extern void func_0210c5dc(void *);
typedef HudElementInitTable Unk_02055ebc;
extern const Unk_02055ebc data_0213f344;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
typedef struct { u16 unk[10]; } Unk20;
extern const Unk20 data_0213f3b0;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern u8 *data_021600c0;
extern u8 *data_021600ac;
typedef MenuRowQuad Unk_02056460;
extern const Unk_02056460 data_0213f39c;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

void func_02055e14(u16 textureId) {
    /* Bind the HUD texture and palette registered under this ID, with white vertex color. */
    u8 *hud;
    u8 *entry;
    hud = data_021600c0;
    if (hud == NULL) return;
    entry = *(u8 **)(hud + HUD_OVERLAY_TEXTURES);
    if (entry == NULL) return;
    for (;;) {
        if (*(u16 *)(entry + TEXTURE_RESOURCE_NODE_ID) == textureId) {
            u8 *texture = *(u8 **)entry;
            *(volatile u32 *)FIELD_TEXTURE_IMAGE_PORT = (*(u32 *)(texture + TEXTURE_RESOURCE_VRAM_OFFSET) >> 3) | (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) << 26) |
                                          FIELD_TEXTURE_TRANSFORM_TEXCOORD | (*(u32 *)(texture + TEXTURE_RESOURCE_WIDTH_SHIFT) << 20) |
                                          (*(u32 *)(texture + TEXTURE_RESOURCE_HEIGHT_SHIFT) << 23) | FIELD_TEXTURE_COLOR_ZERO_TRANSPARENT;
            *(volatile u32 *)FIELD_TEXTURE_PALETTE_PORT = *(u32 *)(texture + TEXTURE_PALETTE_VRAM_OFFSET) >> (4 - (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) == FIELD_TEXTURE_FORMAT_FOUR_COLOR));
            *(volatile u32 *)FIELD_TEXTURE_COLOR_PORT = FIELD_TEXTURE_COLOR_WHITE;
            return;
        }
        entry = *(u8 **)(entry + TEXTURE_RESOURCE_NODE_NEXT);
        if (entry == NULL) return;
    }
}

/* Allocate and append the four HUD elements from their packed initialization table. */
void func_02055ebc(void) {
 HudElementInitTable initialElements = data_0213f344;
 u8 elementIndex;
 for(elementIndex=0;elementIndex<HUD_INITIAL_ELEMENT_COUNT;elementIndex++) {
  u8 *element=func_0210c594(0x34,data_02155c3c);
  s32 tableOffset=elementIndex*HUD_ELEMENT_INIT_STRIDE;
*(s16 *)(element+4)=initialElements.field[tableOffset+0];
*(s16 *)(element+6)=initialElements.field[tableOffset+1];
*(s16 *)(element+8)=initialElements.field[tableOffset+2];
*(s16 *)(element+10)=initialElements.field[tableOffset+3];
*(s16 *)(element+16)=initialElements.field[tableOffset+4];
*(s16 *)(element+18)=initialElements.field[tableOffset+5];
*(s16 *)(element+12)=initialElements.field[tableOffset+6];
*(s16 *)(element+14)=initialElements.field[tableOffset+7];
*(s16 *)(element+0x24)=initialElements.field[tableOffset+8]+101;
element[2]=0;
*(s16 *)(element)=initialElements.field[tableOffset+10];
element[3]=initialElements.field[tableOffset+9];
element[0x26]=31;
func_021167f0(data_021600c0+0x34,element);
}
}

void func_02056460(void);
void func_0205654c(s32,s32);
/* Drive the 4-slot HUD choice menu: open, slide in, poll D-pad/A/B/touch, slide out, write selection. */
void func_02055fb8(void) {
    u8 i;
    s32 stride = 0x50;
    u8 *menu = *(u8 **)(data_021600ac + 0x3a8);
    if (!menu) return;
    switch (menu[1]) {
    case 0:
        for (i = 0; i < 4; i++) {
            *(s32 *)(menu + i * 4 + 8) = 0x100000;
            if (i == menu[2])
                func_020a8810(*(void **)(data_021600ac + i * stride + 0xb4), 19);
            else
                func_020a8810(*(void **)(data_021600ac + i * stride + 0xb4), 20);
            *(s32 *)(*(u8 **)(data_021600ac + i * stride + 0xb4) + 0x40) = 1;
        }
        if (*(void **)(data_021600ac + 0xac))
            func_020a957c(data_021600ac + 0xac);
        *(void **)(data_021600ac + 0xac) = func_020a94b8(menu + 0x18);
        menu[1] = 1;
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            if (*(u16 *)(menu + 0x98) > i * 3) {
                *(s32 *)(menu + i * 4 + 8) -= *(s32 *)(menu + i * 4 + 8) / 7;
                if (*(s32 *)(menu + i * 4 + 8) <= 0x78000)
                    *(s32 *)(menu + i * 4 + 8) = 0x78000;
            }
            func_0205654c(i, *(s32 *)(menu + i * 4 + 8) + 0xa000);
        }
        if (*(s32 *)(menu + 0x14) == 0x78000)
            menu[1] = 2;
        func_02056460();
        break;
    case 2:
        if (data_021626a8 & 0x40) {
            do {
                if (menu[2] == 0)
                    menu[2] = 3;
                else
                    menu[2]--;
            } while (menu[3 + menu[2]] == 0);
            func_0210d27c(2);
        }
        if (data_021626a8 & 0x80) {
            do {
                menu[2]++;
                menu[2] = (s32)menu[2] % 4;
            } while (menu[3 + menu[2]] == 0);
            func_0210d27c(2);
        }
        if (data_021626a8 & 1) {
            *(u16 *)(menu + 0x98) = 0;
            menu[1] = 3;
            func_0210d27c(3);
        }
        if ((data_021626a8 & 2) && menu[1] != 3) {
            for (i = 0; i < 4; i++)
                if (menu[3 + i] == 2) {
                    menu[2] = i;
                    *(u16 *)(menu + 0x98) = 0;
                    menu[1] = 3;
                    func_0210d27c(5);
                    break;
                }
        }
        if (menu[1] != 3) {
            for (i = 0; i < 4; i++) {
                s32 y = 192 - (4 - i) * 24;
                s32 bottom = y + 22;
                s32 touch_y;
                s32 touch_x;
                s32 inside;
                if (!menu[3 + i])
                    continue;
                touch_y = data_02162908[1];
                touch_x = data_02162908[0];
                if (touch_x >= 120 && touch_x <= 256 && touch_y >= y && touch_y <= bottom)
                    inside = 1;
                else
                    inside = 0;
                if (inside && data_021628f8) {
                    if (menu[2] == i) {
                        *(u16 *)(menu + 0x98) = 0;
                        menu[1] = 3;
                        func_0210d27c(11);
                    } else {
                        menu[2] = i;
                        func_0210d27c(2);
                    }
                }
            }
        }
        for (i = 0; i < 4; i++)
            if (i == menu[2])
                func_020a8810(*(void **)(data_021600ac + i * stride + 0xb4), 19);
            else
                func_020a8810(*(void **)(data_021600ac + i * stride + 0xb4), 20);
        func_02056460();
        break;
    case 3:
        for (i = 0; i < 4; i++) {
            if (*(u16 *)(menu + 0x98) > i * 3) {
                *(s32 *)(menu + i * 4 + 8) += *(s32 *)(menu + i * 4 + 8) / 6;
                if (*(s32 *)(menu + i * 4 + 8) >= 0x100000)
                    *(s32 *)(menu + i * 4 + 8) = 0x100000;
            }
            func_0205654c(i, *(s32 *)(menu + i * 4 + 8) + 0xa000);
        }
        if (*(s32 *)(menu + 0x14) == 0x100000) {
            menu[1] = 4;
            data_02160204[0x86] = menu[2];
            for (i = 0; i < 4; i++)
                *(s32 *)(*(u8 **)(data_021600ac + i * stride + 0xb4) + 0x40) = 0;
            func_020a957c(data_021600ac + 0xac);
            if (menu)
                func_0210c5dc(menu);
            *(void **)(data_021600ac + 0x3a8) = 0;
            return;
        }
        func_02056460();
        break;
    case 4:
        *(s8 *)(data_02160204 + 0x86) = -1;
        func_020a957c(data_021600ac + 0xac);
        if (menu)
            func_0210c5dc(menu);
        *(void **)(data_021600ac + 0x3a8) = 0;
        return;
    }
    (*(u16 *)(menu + 0x98))++;
}

/* Draw enabled sliding menu rows with textures reflecting selection and confirmation. */
void func_02056460(void) {
    u8 row;
    MenuRowQuad quad = data_0213f39c;
    u8 *menu = *(u8 **)(data_021600ac + MENU_ROW_STATE_PTR);
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = MENU_ROW_POLYGON_ATTR;
    for (row = 0; row < MENU_ROW_COUNT; row++) {
        if (menu[MENU_ROW_ENABLED + row] != 0) {
            if (menu[MENU_ROW_SELECTED] == row) {
                if (menu[MENU_ROW_PHASE] == MENU_ROW_CONFIRMING) func_020a3bbc(MENU_ROW_TEXTURE_CONFIRMED);
                else func_020a3bbc(MENU_ROW_TEXTURE_SELECTED);
            } else func_020a3bbc(MENU_ROW_TEXTURE_NORMAL);
            quad.field[QUAD_DESC_POSITION_X] = *(s32 *)(menu + MENU_ROW_X + row * 4) >> 12;
            quad.field[QUAD_DESC_POSITION_Y] = MENU_ROW_BOTTOM - (MENU_ROW_COUNT - row) * MENU_ROW_SPACING;
            func_021098ac(&quad);
        }
    }
}

extern u8 *data_021600ac;
extern void func_020a994c(void *);
extern void func_020a9610(void *,s32,s32,void *,s32,s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
/* Rebuild one menu label and place it at its sliding X and fixed row Y. */
void func_0205654c(s32 rowIndex, s32 x) {
    s32 rowOffset = rowIndex * MENU_ROW_TEXT_STRIDE;
    func_020a994c(data_021600ac + MENU_ROW_TEXT_PRINTER + rowOffset);
    func_020a9610(data_021600ac + MENU_ROW_TEXT_CURSOR + rowOffset, *(s32 *)(data_021600ac + MENU_ROW_TEXT_RESOURCE), rowIndex + 1, *(void **)(data_021600ac + rowOffset + MENU_ROW_TEXT_DRAWABLE), 0, 0);
    func_020a98ac(data_021600ac + MENU_ROW_TEXT_PRINTER + rowOffset);
    func_020a98f4(data_021600ac + MENU_ROW_TEXT_PRINTER + rowOffset);
    *(s32 *)(*(u8 **)(data_021600ac + rowOffset + MENU_ROW_TEXT_DRAWABLE) + MENU_ROW_TEXT_Z) = MENU_ROW_TEXT_DEPTH;
    *(s32 *)(*(u8 **)(data_021600ac + rowOffset + MENU_ROW_TEXT_DRAWABLE) + MENU_ROW_TEXT_X) = x;
    *(s32 *)(*(u8 **)(data_021600ac + rowOffset + MENU_ROW_TEXT_DRAWABLE) + MENU_ROW_TEXT_Y) = (MENU_ROW_TEXT_BOTTOM - (MENU_ROW_COUNT - rowIndex) * MENU_ROW_SPACING) << 12;
}

extern void func_02056bb4(s32, s32, s32, s32, s32, u8);
extern void func_020468b0(s32);
extern void func_0205443c(s32);
/* Advance menu/HUD panel slide animations and dismiss overlays in data_021600ac. */
void func_02056618(void) {
    u8 i;
    u8 *panel;

    panel = NULL;
    for (i = 0; i < 7; i++) {
        if (data_021600ac[0x3ac] & (1 << i)) {
            s32 off = i * 0xa4;
            if (data_021600ac[0x3b0 + off] == 0) {
                data_021600ac[0x3b0 + off] = 1;
                *(u16 *)(data_021600ac + 0x3b0 + off + 0x8a) = 0;
            }
        }
    }

    if (data_021600ac[0x4f8] != 0) {
        panel = data_021600ac + 0x4f8;
        switch (data_021600ac[0x4f8]) {
        case 1:
            *(s16 *)(panel + 0x94) = 0;
            *(s16 *)(panel + 0x96) = 0;
            *(s16 *)(panel + 0x98) = 0x8c;
            *(s16 *)(panel + 0x9a) = 0x16;
            *(s32 *)(panel + 0x8c) = 0x8a000;
            *(s32 *)(panel + 0x90) = 0;
            *(s32 *)(panel + 0x9c) = -(*(s16 *)(panel + 0x98) - *(s16 *)(panel + 0x96)) << 12;
            *(s32 *)(panel + 0xa0) = 0x43000;
            panel[8] = 1;
            panel[0] = 2;
            break;
        case 2:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) - *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xf) {
                panel[0] = 3;
            }
            break;
        case 3:
            if (!(data_021600ac[0x3ac] & 4)) {
                panel[0] = 4;
                *(s32 *)(panel + 0x8c) = 0x8a000;
                *(s32 *)(panel + 0x90) = -0x8a000;
            }
            break;
        case 4:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) + *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xf) {
                panel[0] = 0;
            }
            break;
        }
    }

    if (data_021600ac[0x59c] != 0) {
        panel = data_021600ac + 0x59c;
        switch (data_021600ac[0x59c]) {
        case 1:
            *(s16 *)(panel + 0x94) = 0;
            *(s16 *)(panel + 0x96) = 0;
            *(s16 *)(panel + 0x98) = 0x8c;
            *(s16 *)(panel + 0x9a) = 0x16;
            *(s32 *)(panel + 0x8c) = 0x5a000;
            *(s32 *)(panel + 0x90) = -0x32000;
            *(s32 *)(panel + 0x9c) = -(*(s16 *)(panel + 0x98) - *(s16 *)(panel + 0x96)) << 12;
            *(s32 *)(panel + 0xa0) = 0x2a000;
            panel[8] = 1;
            panel[0] = 2;
            break;
        case 2:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) - *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xf) {
                panel[0] = 3;
            }
            break;
        case 3:
            if (!(data_021600ac[0x3ac] & 8)) {
                panel[0] = 4;
                *(s32 *)(panel + 0x8c) = 0x5a000;
                *(s32 *)(panel + 0x90) = -0x8c000;
            }
            break;
        case 4:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) + *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xf) {
                panel[0] = 0;
            }
            break;
        }
        if (panel[0] != 0) {
            func_02056bb4(0, *(s32 *)(panel + 0x9c) + 0x73000, *(s32 *)(panel + 0xa0) + 0x5000, 3, *(u16 *)(data_02160204 + 0x72), 2);
        }
    }

    if (data_021600ac[0x640] != 0) {
        panel = data_021600ac + 0x640;
        switch (data_021600ac[0x640]) {
        case 1:
            panel[0] = 2;
            func_020a8810(*(void **)(data_021600ac + 0x1f4), 0x10);
            func_02056bb4(4, 0x80000, 0x52000, 5, *(s32 *)(panel + 4), 2);
            break;
        case 2:
            if (data_021626a8 & 1) {
                *(u32 *)(*(u8 **)(data_021600ac + 0x68) + 0xac) &= ~0x800;
                func_020468b0(0);
                func_0205443c(0);
                func_020a994c(data_021600ac + 0x1f8);
                func_020a957c(data_021600ac + 0xb0);
                panel[0] = 0;
                data_021600ac[0x3ac] &= 0xef;
            }
            break;
        }
    }

    if (data_021600ac[0x6e4] != 0) {
        panel = data_021600ac + 0x6e4;
        switch (data_021600ac[0x6e4]) {
        case 1:
            *(s16 *)(panel + 0x94) = 0;
            *(s16 *)(panel + 0x96) = 0;
            *(s16 *)(panel + 0x98) = 0x2e;
            *(s16 *)(panel + 0x9a) = 0xd;
            *(s32 *)(panel + 0x8c) = 0x2e000;
            *(s32 *)(panel + 0x90) = 0;
            *(s32 *)(panel + 0x9c) = -0x2e000;
            *(s32 *)(panel + 0xa0) = 0xb3000;
            panel[8] = 5;
            panel[0] = 2;
            break;
        case 2:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) - *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xc0) {
                *(s32 *)(panel + 0x9c) = 0;
                panel[0] = 3;
            }
            break;
        case 3:
            if (!(data_021600ac[0x3ac] & 0x20)) {
                panel[0] = 4;
                *(s32 *)(panel + 0x8c) = 0x2e000;
                *(s32 *)(panel + 0x90) = -0x2e000;
            }
            break;
        case 4:
            *(s32 *)(panel + 0x8c) -= *(s32 *)(panel + 0x8c) / 3;
            *(s32 *)(panel + 0x9c) = *(s32 *)(panel + 0x90) + *(s32 *)(panel + 0x8c);
            if (*(s32 *)(panel + 0x8c) < 0xf) {
                panel[0] = 0;
            }
            break;
        }
    }

    if (panel != NULL) {
        (*(u16 *)(panel + 0x8a))++;
    }
}

/* Draw the active field-menu panels with their animated screen positions. */
void func_02056ac0(void) {
    Unk20 quad = data_0213f3b0;
    u8 panelIndex;
    *(volatile u32 *)MENU_PANEL_POLYGON_REGISTER = MENU_PANEL_POLYGON_ATTRIBUTES;
    for (panelIndex = 0; panelIndex < FIELD_MENU_PANEL_COUNT; panelIndex++) {
        u8 *panel = data_021600ac + FIELD_MENU_PANELS + panelIndex * FIELD_MENU_PANEL_BYTES;
        if (!panel[0]) continue;
        func_020a3bbc(panel[FIELD_MENU_PANEL_TEXTURE]);
        quad.unk[UI_QUAD_SOURCE_X] = *(s16 *)(panel + FIELD_MENU_PANEL_U);
        quad.unk[UI_QUAD_SOURCE_Y] = *(s16 *)(panel + FIELD_MENU_PANEL_V);
        quad.unk[UI_QUAD_WIDTH] = *(s16 *)(panel + FIELD_MENU_PANEL_U_END) - *(s16 *)(panel + FIELD_MENU_PANEL_U);
        quad.unk[UI_QUAD_TEXTURE_WIDTH] = *(volatile s16 *)&quad.unk[UI_QUAD_WIDTH];
        quad.unk[UI_QUAD_HEIGHT] = *(s16 *)(panel + FIELD_MENU_PANEL_V_END) - *(s16 *)(panel + FIELD_MENU_PANEL_V);
        quad.unk[UI_QUAD_TEXTURE_HEIGHT] = *(volatile s16 *)&quad.unk[UI_QUAD_HEIGHT];
        quad.unk[UI_QUAD_X] = *(s32 *)(panel + FIELD_MENU_PANEL_X) >> 12;
        quad.unk[UI_QUAD_Y] = *(s32 *)(panel + FIELD_MENU_PANEL_Y) >> 12;
        func_021098ac(&quad);
    }
}

extern s32 func_020a9738(void *,u16);
void func_02056bb4(s32 slotIndex, s32 x, s32 y, s32 bankIndex, s32 textId, u8 alignment) {
    /* Render a field-menu text slot and position it with the requested horizontal alignment. */
    s32 slotOffset = slotIndex * FIELD_MENU_TEXT_STRIDE;
    func_020a994c(data_021600ac + FIELD_MENU_TEXT_TASKS + slotOffset);
    func_020a9610(data_021600ac + FIELD_MENU_TEXT_READERS + slotOffset, *(s32 *)(data_021600ac + bankIndex * 4 + FIELD_MENU_TEXT_BANKS), textId, *(void **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS), 0, 0);
    func_020a98ac(data_021600ac + FIELD_MENU_TEXT_TASKS + slotOffset);
    func_020a98f4(data_021600ac + FIELD_MENU_TEXT_TASKS + slotOffset);
    *(s32 *)(*(u8 **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS) + 0x4c) = FIELD_MENU_TEXT_DEPTH;
    switch (alignment) {
    case FIELD_MENU_TEXT_LEFT:
        *(s32 *)(*(u8 **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS) + 0x44) = x;
        break;
    case FIELD_MENU_TEXT_RIGHT: {
        s32 textWidth = func_020a9738(**(void ***)(data_021600ac + slotOffset + FIELD_MENU_TEXT_READERS), (u16)textId);
        *(s32 *)(*(u8 **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS) + 0x44) = x - (textWidth << 12);
        break;
    }
    case FIELD_MENU_TEXT_CENTER: {
        s32 textWidth = func_020a9738(**(void ***)(data_021600ac + slotOffset + FIELD_MENU_TEXT_READERS), (u16)textId);
        *(s32 *)(*(u8 **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS) + 0x44) = x - ((textWidth / 2) << 12);
        break;
    }
    }
    *(s32 *)(*(u8 **)(data_021600ac + slotOffset + FIELD_MENU_TEXT_WINDOWS) + 0x48) = y;
}

