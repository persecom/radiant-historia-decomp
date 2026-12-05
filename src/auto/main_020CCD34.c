/* 7 functions from 0x020CCD34 to 0x020CDCE8 (main), found by ds-decomp. */
#include "common.h"
typedef SavePanelIdTable Table_ccd34;
extern const Table_ccd34 data_02144660, data_02144658;
void func_020c738c(void *, s32, s32);
void func_020ce170(u8, u8, s32);

extern u8 *data_02160238;

void *func_020cda08(u32, u16);
void *func_020cdc8c(u16, u32);
#pragma push
#pragma opt_reorder off
/* Switch save-slot widgets between the three-panel list and the enlarged selected panel. */
void func_020ccd34(s32 showSelectedOnly) {
    SavePanelIdTable spriteIds = data_02144660, numberIds = data_02144658;
    u8 *saveUi = data_02160238;
    u16 panelIndex, widgetId, spriteId;
    if (showSelectedOnly) {
        for (panelIndex = 0; panelIndex < 3; panelIndex++) {
            for (spriteId = spriteIds.v[panelIndex]; spriteId < spriteIds.v[panelIndex] + 11; spriteId++) ((u8 *)func_020cda08(2, spriteId))[2] = 0;
            for (widgetId = numberIds.v[panelIndex]; widgetId < numberIds.v[panelIndex] + 5; widgetId++) { u8 *numberWidget = func_020cdc8c(widgetId, 2); if (numberWidget) numberWidget[2] = 0; }
            func_020c738c(*(void **)(data_02160238 + SAVE_PANEL_LABELS + panelIndex * 4), 1, 1);
        }
        for (panelIndex = 0; panelIndex < 3; panelIndex++) *(s32 *)(saveUi + SAVE_PANEL_OCCUPIED + panelIndex * SAVE_PANEL_STRIDE) = 0;
        for (widgetId = spriteIds.v[3]; widgetId < spriteIds.v[3] + 11; widgetId++) ((u8 *)func_020cda08(2, widgetId))[2] = 1;
        for (widgetId = numberIds.v[3]; widgetId < numberIds.v[3] + 5; widgetId++) { u8 *numberWidget = func_020cdc8c(widgetId, 2); if (numberWidget) numberWidget[2] = 1; }
        *(s32 *)(saveUi + SAVE_PANEL_LARGE_VISIBLE) = 1;
        func_020ce170(3, saveUi[SAVE_PANEL_SELECTED_SLOT], 1);
    } else {
        for (panelIndex = 0; panelIndex < 3; panelIndex++) {
            for (spriteId = spriteIds.v[panelIndex]; spriteId < spriteIds.v[panelIndex] + 11; spriteId++) {
                ((u8 *)func_020cda08(2, spriteId))[2] = 1;
                for (widgetId = numberIds.v[panelIndex]; widgetId < numberIds.v[panelIndex] + 5; widgetId++) { u8 *numberWidget = func_020cdc8c(widgetId, 2); if (numberWidget) numberWidget[2] = 1; }
            }
            *(s32 *)(saveUi + SAVE_PANEL_OCCUPIED + panelIndex * SAVE_PANEL_STRIDE) = 1;
            func_020ce170((u8)panelIndex, (u8)panelIndex, saveUi[SAVE_PANEL_SELECTED_SLOT] == panelIndex);
        }
        func_020c738c(*(void **)(data_02160238 + 0x6fc), 1, 1);
        for (widgetId = spriteIds.v[3]; widgetId < spriteIds.v[3] + 11; widgetId++) ((u8 *)func_020cda08(2, widgetId))[2] = 0;
        for (widgetId = numberIds.v[3]; widgetId < numberIds.v[3] + 5; widgetId++) { u8 *numberWidget = func_020cdc8c(widgetId, 2); if (numberWidget) numberWidget[2] = 0; }
        *(s32 *)(saveUi + SAVE_PANEL_LARGE_VISIBLE) = 0;
    }
}
#pragma pop
void func_020cd0ac(void) {
}

extern u8 *data_02160204;
extern u8 *func_02116984(void *, s32);
extern void func_021099f8(void *);
extern void func_020a3bbc(u8);
extern void func_020a49a4(u8, s16, s16, s16, s16, s16, s16, s16, s16);
extern void func_021098ac(void *);
extern void func_0209250c(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_020cda64(int, int, int, int, u8, void *, u8, int, int);
extern void func_020a8810(void *, s32);
extern void func_020cdce8(u32, s16, s16, s16, s8, u16, u8, u8);
void func_020cd0b0(void) {
    s16 buf2[10];
    if (data_02160204[0x14c] >= 1) {
        u8 *node = func_02116984(data_02160238 + 0x74c, 1);
        if (node[2] != 0 && node[0x26] != 0) {
            *(volatile u32 *)0x40004a4 = (node[0x26] << 16) | 0xc0;
            if (node[0x27] != 0) {
                *(volatile u32 *)0x4000480 = *(u16 *)(node + 0x28);
            }
            if (node[0x2b] != 0) {
                s16 buf1[7];
                buf1[0] = 0;
                buf1[1] = *(s16 *)(node + 0xc);
                buf1[2] = *(s16 *)(node + 0xe);
                buf1[3] = *(s16 *)(node + 0x24) - 1;
                buf1[4] = *(s16 *)(node + 0x10);
                buf1[5] = *(s16 *)(node + 0x12);
                buf1[6] = *(u16 *)(node + 0x28);
                *(volatile u32 *)0x40004a8 = 0x60030000;
                func_021099f8(buf1);
            }
            func_020a3bbc(node[3]);
            if (node[0x2a] == 1) {
                func_020a49a4(
                    (u8)*(s16 *)(node + 0x24),
                    *(s16 *)(node + 4),
                    *(s16 *)(node + 6),
                    *(s16 *)(node + 8),
                    *(s16 *)(node + 0xa),
                    (s16)(*(s16 *)(node + 0xc) + (*(s32 *)(node + 0x14) >> 12)),
                    (s16)(*(s16 *)(node + 0xe) + (*(s32 *)(node + 0x18) >> 12)),
                    (s16)(*(s16 *)(node + 0x10) + (*(s32 *)(node + 0x1c) >> 12)),
                    (s16)(*(s16 *)(node + 0x12) + (*(s32 *)(node + 0x20) >> 12))
                );
            } else {
                buf2[0] = 1;
                buf2[1] = *(s16 *)(node + 4);
                buf2[2] = *(s16 *)(node + 6);
                buf2[3] = *(s16 *)(node + 8);
                buf2[4] = *(s16 *)(node + 0xa);
                buf2[5] = *(s16 *)(node + 0xc) + (*(s32 *)(node + 0x14) >> 12);
                buf2[6] = *(s16 *)(node + 0xe) + (*(s32 *)(node + 0x18) >> 12);
                buf2[7] = *(s16 *)(node + 0x24);
                buf2[8] = *(s16 *)(node + 0x10) + (*(s32 *)(node + 0x1c) >> 12);
                buf2[9] = *(s16 *)(node + 0x12) + (*(s32 *)(node + 0x20) >> 12);
                func_021098ac(buf2);
            }
        }
        func_0209250c(0x26, 1, 0x20, 0x30, 0xc2, 0x38, 8, 0x10, 2, 2, 2, 2, 0x66);
        if (data_02160204[0x14c] & 1) {
            func_020cda64(0, 0x28000, 0x38000, 0x67, 0, (void *)0xe, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x60) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x60), 0x16);

            func_020cda64(1, 0x63000, 0x38000, 0x67, 0, (void *)0xf, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0xb0) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0xb0), 0x16);

            func_020cda64(2, 0x28000, 0x46000, 0x67, 0, (void *)0x11, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x100) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x100), 0x16);

            func_020cda64(3, 0x28000, 0x54000, 0x67, 0, (void *)0x12, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x150) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x150), 0x16);
        } else if (data_02160204[0x14c] & 0x10) {
            func_020cda64(0, 0x28000, 0x38000, 0x67, 0, (void *)0xe, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x60) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x60), 0x16);

            func_020cda64(1, 0x63000, 0x38000, 0x67, 0, (void *)0x10, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0xb0) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0xb0), 0x16);

            func_020cda64(2, 0x28000, 0x46000, 0x67, 0, (void *)0x11, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x100) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x100), 0x16);

            func_020cda64(3, 0x28000, 0x54000, 0x67, 0, (void *)0x12, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x150) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x150), 0x16);
        } else if (data_02160204[0x14c] & 2) {
            func_020cda64(3, 0x28000, 0x38000, 0x67, 0, (void *)0x13, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x150) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x150), 0x16);

            func_020cda64(0, 0x28000, 0x46000, 0x67, 0, (void *)0x14, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x60) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x60), 0x16);

            func_020cda64(1, 0x74000, 0x46000, 0x67, 0, (void *)0x15, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0xb0) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0xb0), 0x16);

            func_020cda64(2, 0x28000, 0x54000, 0x67, 0, (void *)0x16, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x100) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x100), 0x16);
        } else if (data_02160204[0x14c] & 4) {
            func_020cda64(3, 0x28000, 0x38000, 0x67, 0, (void *)0x13, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x150) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x150), 0x16);

            func_020cda64(0, 0x28000, 0x46000, 0x67, 0, (void *)0x17, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0x60) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0x60), 0x16);

            func_020cda64(1, 0x69000, 0x46000, 0x67, 0, (void *)0x18, 0, 0, 0);
            *(s32 *)(*(u8 **)(data_02160238 + 0xb0) + 0x40) = 1;
            func_020a8810(*(void **)(data_02160238 + 0xb0), 0x16);
        }
    } else {
        u8 i;
        u8 *node = *(u8 **)(data_02160238 + 0x74c);
        while (node != NULL) {
            if (node[2] != 0 && node[0x26] != 0) {
                *(volatile u32 *)0x40004a4 = (node[0x26] << 16) | 0xc0;
                if (node[0x27] != 0) {
                    *(volatile u32 *)0x4000480 = *(u16 *)(node + 0x28);
                }
                if (node[0x2b] != 0) {
                    s16 buf1[7];
                    buf1[0] = 0;
                    buf1[1] = *(s16 *)(node + 0xc);
                    buf1[2] = *(s16 *)(node + 0xe);
                    buf1[3] = *(s16 *)(node + 0x24) - 1;
                    buf1[4] = *(s16 *)(node + 0x10);
                    buf1[5] = *(s16 *)(node + 0x12);
                    buf1[6] = *(u16 *)(node + 0x28);
                    *(volatile u32 *)0x40004a8 = 0x60030000;
                    func_021099f8(buf1);
                }
                func_020a3bbc(node[3]);
                if (node[0x2a] == 1) {
                    func_020a49a4(
                        (u8)*(s16 *)(node + 0x24),
                        *(s16 *)(node + 4),
                        *(s16 *)(node + 6),
                        *(s16 *)(node + 8),
                        *(s16 *)(node + 0xa),
                        (s16)(*(s16 *)(node + 0xc) + (*(s32 *)(node + 0x14) >> 12)),
                        (s16)(*(s16 *)(node + 0xe) + (*(s32 *)(node + 0x18) >> 12)),
                        (s16)(*(s16 *)(node + 0x10) + (*(s32 *)(node + 0x1c) >> 12)),
                        (s16)(*(s16 *)(node + 0x12) + (*(s32 *)(node + 0x20) >> 12))
                    );
                } else {
                    buf2[0] = 1;
                    buf2[1] = *(s16 *)(node + 4);
                    buf2[2] = *(s16 *)(node + 6);
                    buf2[3] = *(s16 *)(node + 8);
                    buf2[4] = *(s16 *)(node + 0xa);
                    buf2[5] = *(s16 *)(node + 0xc) + (*(s32 *)(node + 0x14) >> 12);
                    buf2[6] = *(s16 *)(node + 0xe) + (*(s32 *)(node + 0x18) >> 12);
                    buf2[7] = *(s16 *)(node + 0x24);
                    buf2[8] = *(s16 *)(node + 0x10) + (*(s32 *)(node + 0x1c) >> 12);
                    buf2[9] = *(s16 *)(node + 0x12) + (*(s32 *)(node + 0x20) >> 12);
                    func_021098ac(buf2);
                }
            }
            node = *(u8 **)(node + 0x30);
        }
        for (i = 0; i < 4; i++) {
            u8 *p = *(u8 **)(data_02160238 + 0x6f0 + i * 4);
            ((void (*)(u8 *))(*(void **)(p + 8)))(p);
        }
        node = *(u8 **)(data_02160238 + 0x764);
        while (node != NULL) {
            if (node[2] != 0 && node[3] != 0) {
                *(volatile u32 *)0x40004a4 = (node[3] << 16) | 0xc0;
                func_020cdce8(
                    *(u32 *)(node + 4),
                    (s16)(*(s16 *)(node + 8) + (*(s32 *)(node + 0x10) >> 12)),
                    (s16)(*(s16 *)(node + 0xa) + (*(s32 *)(node + 0x14) >> 12)),
                    (s16)(*(s16 *)(node + 0xc) + (*(s32 *)(node + 0x18) >> 12)),
                    *(s8 *)(node + 0xe),
                    *(u16 *)(node + 0x1c),
                    node[0x1e],
                    node[0x1f]
                );
            }
            node = *(u8 **)(node + 0x24);
        }
    }
}

void *func_020cda08(u32 listMode, u16 spriteId) {
    /* Find a save-menu sprite by ID in the selected sprite list. */
    u8 *sprite;
    if (listMode == SAVE_SPRITE_LIST_MODE_0) {
        sprite = *(u8 **)(data_02160238 + SAVE_MENU_LIST_0);
    } else if (listMode == SAVE_SPRITE_LIST_MODE_1) {
        sprite = *(u8 **)(data_02160238 + SAVE_MENU_LIST_1);
    } else {
        return NULL;
    }
    while (sprite != NULL) {
        if (*(u16 *)sprite == spriteId) {
            return sprite;
        }
        sprite = *(u8 **)(sprite + SAVE_SPRITE_NODE_NEXT);
    }
    return NULL;
}

extern void func_020a994c(void *);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_0203bc34(void *, void *, void *, int, int, int);
extern void func_020a9610(void *, void *, void *, void *, int, int);
void func_020cda64(int panelIndex, int x, int y, int depth, u8 fontSlot, void *text, u8 alignment, int textX, int textY) {
    /* Replace a save-panel label, drawing aligned text immediately or running its text task. */
    u32 panelOffset = panelIndex * 0x50;
    func_020a994c(data_02160238 + 0x64 + panelOffset);
    if (!text) return;
    *(int *)(*(u8 **)(data_02160238 + panelOffset + 0x60) + 0x4c) = (depth + 101) << 12;
    *(int *)(*(u8 **)(data_02160238 + panelOffset + 0x60) + 0x44) = x;
    *(int *)(*(u8 **)(data_02160238 + panelOffset + 0x60) + 0x48) = y;
    switch (alignment) {
    case 2: func_0203bc34(*(void **)(data_02160238+0x40+fontSlot*4), *(void **)(data_02160238+panelOffset+0x60),text,textX,textY,2); break;
    case 1: func_0203bc34(*(void **)(data_02160238+0x40+fontSlot*4), *(void **)(data_02160238+panelOffset+0x60),text,textX,textY,1); break;
    default:
        func_020a9610(data_02160238+0x98+panelOffset,*(void **)(data_02160238+0x40+fontSlot*4),text,*(void **)(data_02160238+panelOffset+0x60),0,0);
        func_020a98ac(data_02160238+0x64+panelOffset);
        func_020a98f4(data_02160238+0x64+panelOffset);
    }
}

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void func_021167f0(void *, void *);
/* Allocate a visible numeric display node and append it to the requested save-screen list. */
u8 *func_020cdbc4(u16 widgetId, u32 value, u16 x, u16 y, s16 z, s8 spacing, u16 font, u8 alignment, u8 mode) {
    u8 *number = func_0210c594(SAVE_NUMBER_BYTES, data_02155c3c);
    number[SAVE_NUMBER_VISIBLE] = 1;
    *(u16 *)(number + SAVE_NUMBER_ID) = widgetId;
    *(u32 *)(number + SAVE_NUMBER_VALUE) = value;
    *(u16 *)(number + SAVE_NUMBER_X) = x;
    *(u16 *)(number + SAVE_NUMBER_Y) = y;
    *(s16 *)(number + SAVE_NUMBER_Z) = z;
    number[SAVE_NUMBER_SPACING] = spacing;
    *(u16 *)(number + SAVE_NUMBER_FONT) = font;
    number[SAVE_NUMBER_ALIGNMENT] = alignment;
    *(u32 *)(number + SAVE_NUMBER_OFFSET_X) = 0;
    *(u32 *)(number + SAVE_NUMBER_OFFSET_Y) = 0;
    *(u32 *)(number + SAVE_NUMBER_OFFSET_Z) = 0;
    number[SAVE_NUMBER_ALPHA] = SAVE_NUMBER_ALPHA_OPAQUE;
    if (mode == SAVE_NUMBER_MODE_1) {
        func_021167f0((u8 *)data_02160238 + SAVE_NUMBER_LIST_1, number);
    } else if (mode == SAVE_NUMBER_MODE_2) {
        func_021167f0((u8 *)data_02160238 + SAVE_NUMBER_LIST_2, number);
    }
    return number;
}

void *func_020cdc8c(u16 widgetId, u32 listMode) {
    /* Find a numeric save-menu widget by ID in the selected rendering list. */
    u8 *numberWidget = NULL;
    switch (listMode) {
    case SAVE_NUMBER_MODE_1:
        numberWidget = *(u8 **)(data_02160238 + SAVE_NUMBER_LIST_1);
        break;
    case SAVE_NUMBER_MODE_2:
        numberWidget = *(u8 **)(data_02160238 + SAVE_NUMBER_LIST_2);
        break;
    }
    while (numberWidget != NULL) {
        if (*(u16 *)numberWidget == widgetId) {
            return numberWidget;
        }
        numberWidget = *(u8 **)(numberWidget + 0x24);
    }
    return NULL;
}

