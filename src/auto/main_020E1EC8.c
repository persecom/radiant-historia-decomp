/* 11 functions from 0x020E1EC8 to 0x020E2BE4 (main), found by ds-decomp. */
#include "common.h"
#include "battle_ui_text_panel.h"

extern u32 data_02160a74[];
extern void func_020a5ce4(void *);
extern void func_020a994c(void *);
extern void func_020a9610(void *, u32, u32, u32, u32, u32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void func_020e24bc(u32, u32, u32, u32, u32);
extern void func_020b52f4(u32);

extern void func_0203bc34(void *, void *, void *, s32, s32, s32);
extern void func_0203bcf8(void *, void *, void *, s32, s32, s32, s32, s32);
extern void func_020a899c(void *);
extern u32 gStrTrickname[];
extern u32 gStrItem[];
extern u32 gStrEname[];
extern u32 gStrBtlTutorialMessA[];
extern u32 gStrTrickexplain[];
extern u32 gStrBtlTutorialMess[];
extern u32 gStrBtlTutorialMess2[];
extern u32 gStrBtlTutorialMess3[];
extern u32 gStrBtlTutorialMess4[];
extern u32 gStrBtlTutorialMess5[];
extern u32 gStrItemEx[];
extern u32 gStrBtlComadHelp[];
extern u32 gStrBtlTutorialMessB[];
extern u32 gStrBtlTutorialMess2B[];
extern u32 gStrBtlTutorialMess3B[];
extern u32 gStrBtlTutorialMess4B[];
extern u32 gStrBtlTutorialMess5B[];
extern u32 gStrBtlSearchHelp[];
extern void *func_020a84b8(u32, u32);
extern void func_020a8810(void *, u32);
extern void *func_020a94b8(void *);
extern void func_020a9830(void *, void *, u32, u32, u32, u32);
/* Configure a battle UI panel: load text resource and layout for the given display mode. */
void battle_ui_setup_panel(u8 *panel, u32 mode) {
    u32 dark = 0x2d0000;
    u32 zero = 0;
    u8 *self = panel;
    u32 m = mode;
    switch (m) {
    case 0:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(4, 1);
        }
        func_020a8810(*(u8 **)(self + 4), 20);
        *(u8 **)self = func_020a94b8(gStrTrickname);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = 0x2bc000;
        return;
    case 1:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(4, 1);
        }
        func_020a8810(*(u8 **)(self + 4), 1);
        *(u8 **)self = func_020a94b8(gStrItem);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = 0x2bc000;
        return;
    case 2:
        *(u8 **)(self + 4) = func_020a84b8(4, 1);
        func_020a8810(*(u8 **)(self + 4), 0x12);
        *(u8 **)self = func_020a94b8(gStrEname);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        return;
    case 3:
        *(u8 **)(self + 4) = func_020a84b8(4, 1);
        func_020a8810(*(u8 **)(self + 4), 0x16);
        *(u8 **)self = func_020a94b8(gStrBtlTutorialMessA);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        return;
    case 4:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(5, 2);
        }
        func_020a8810(*(u8 **)(self + 4), 0x16);
        *(u8 **)self = func_020a94b8(gStrTrickexplain);
        if ((*(u16 *)(self + 0x5c) & 0x10) == 0) {
            func_020a9830(self + 0xc, self + 0x40, 0xf0, 0x20, zero, zero);
            func_020a9610(self + 0x40, *(u32 *)self, 0x3e9, *(u32 *)(self + 4), zero, zero);
            func_020a994c(self + 0xc);
            *(u16 *)(self + 0x5c) |= 0x10;
        }
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = 0x9000;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = 0x9e000;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        *(u16 *)(self + 0x5c) |= 1;
        return;
    case 5: case 6: case 7: case 8: case 9:
        *(u8 **)(self + 4) = func_020a84b8(5, 2);
        func_020a8810(*(u8 **)(self + 4), 0x16);
        if (m == 5) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess);
        } else if (m == 6) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess2);
        } else if (m == 7) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess3);
        } else if (m == 8) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess4);
        } else if (m == 9) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess5);
        }
        func_020a9830(self + 0xc, self + 0x40, 0xf0, 0x20, zero, zero);
        func_020a9610(self + 0x40, *(u32 *)self, 0x3e9, *(u32 *)(self + 4), zero, zero);
        func_020a994c(self + 0xc);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = 0x17000;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = 0x43000;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = 0x2d4000;
        *(u16 *)(self + 0x5c) |= 1;
        return;
    case 10:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(5, 2);
        }
        func_020a8810(*(u8 **)(self + 4), 0x16);
        *(u8 **)self = func_020a94b8(gStrItemEx);
        if ((*(u16 *)(self + 0x5c) & 0x10) == 0) {
            func_020a9830(self + 0xc, self + 0x40, 0xf0, 0x20, zero, zero);
            func_020a9610(self + 0x40, *(u32 *)self, 1, *(u32 *)(self + 4), zero, zero);
            func_020a994c(self + 0xc);
            *(u16 *)(self + 0x5c) |= 0x10;
        }
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = 0x9000;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = 0x9e000;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        *(u16 *)(self + 0x5c) |= 1;
        return;
    case 11:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(5, 2);
        }
        func_020a8810(*(u8 **)(self + 4), 0x16);
        *(u8 **)self = func_020a94b8(gStrBtlComadHelp);
        if ((*(u16 *)(self + 0x5c) & 0x10) == 0) {
            func_020a9830(self + 0xc, self + 0x40, 0xf0, 0x20, zero, zero);
            func_020a9610(self + 0x40, *(u32 *)self, 1, *(u32 *)(self + 4), zero, zero);
            func_020a994c(self + 0xc);
            *(u16 *)(self + 0x5c) |= 0x10;
        }
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = 0x9000;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = 0x9e000;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        *(u16 *)(self + 0x5c) |= 1;
        return;
    case 12:
    case 13:
    case 15:
    case 16:
    case 17:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(5, 2);
        }
        func_020a8810(*(u8 **)(self + 4), 0x16);
        if (m == 12) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMessB);
        } else if (m == 13) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess2B);
        } else if (m == 15) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess3B);
        } else if (m == 16) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess4B);
        } else if (m == 17) {
            *(u8 **)self = func_020a94b8(gStrBtlTutorialMess5B);
        }
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        return;
    case 14:
        if (*(u8 **)(self + 4) == NULL) {
            *(u8 **)(self + 4) = func_020a84b8(5, 2);
        }
        func_020a8810(*(u8 **)(self + 4), 0x16);
        *(u8 **)self = func_020a94b8(gStrBtlSearchHelp);
        *(u32 *)(*(u8 **)(self + 4) + 0x44) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x48) = zero;
        *(u32 *)(*(u8 **)(self + 4) + 0x4c) = dark;
        return;
    }
}

/* Clear and render a battle panel message, then upload it and set its screen position. */
void func_020e24bc(u32 panelAddress, u32 x, u32 y, u32 messageId, u32 alignment) {
    u8 *panel = (u8 *)panelAddress;
    u8 *textObject = *(u8 **)(panel + BATTLE_TEXT_OBJECT);
    u8 *messageResource = *(u8 **)(panel + BATTLE_TEXT_RESOURCE);

    ((void (*)(void *))*(void **)(textObject + BATTLE_TEXT_CLEAR_CALLBACK))(textObject);

    if (alignment == 0) {
        func_0203bc34(messageResource, textObject, (void *)messageId, 0, 0, 0);
    } else if (alignment == 1) {
        func_0203bc34(messageResource, textObject, (void *)messageId, 0x80, 0, 1);
    } else if (alignment == 2) {
        func_0203bc34(messageResource, textObject, (void *)messageId, 0x70, 0, 2);
    } else if (alignment == 3) {
        func_0203bcf8(messageResource, textObject, (void *)messageId, 0, 0, 0x100, 0x40, 0xe);
    }

    func_020a899c(textObject);
    *(u32 *)(textObject + BATTLE_TEXT_X) = x << 12;
    *(u32 *)(textObject + BATTLE_TEXT_Y) = y << 12;
    *(u32 *)(textObject + BATTLE_TEXT_Z) = BATTLE_TEXT_DEPTH_FX;
}

/* Update each allocated battle text panel and upload its dirty texture rows. */
void func_020e25c4(void) {
    s32 panelIndex;
    for (panelIndex = 0; panelIndex < BATTLE_UI_TEXT_PANEL_SLOT_COUNT; panelIndex++) {
        void **battleUi = (void **)data_02160a74[0];
        void *panel = battleUi[panelIndex + BATTLE_TEXT_PANEL_TABLE_WORD];
        if (panel != NULL) {
            func_020a5ce4(panel);
        }
    }
}

/* Stop the panel's current text and optionally print the selected message. */
s32 func_020e25fc(u32 panelIndex, u32 messageId, u32 show) {
    u8 *manager = (u8 *)data_02160a74[0];
    u8 *panel = *(u8 **)(manager + (panelIndex << 2) + BATTLE_TEXT_PANEL_TABLE);
    u8 *printer = panel + BATTLE_TEXT_PANEL_PRINTER;
    if (show != 0) {
        func_020a994c(printer);
        func_020a9610(panel + BATTLE_TEXT_PANEL_PRINT_REQUEST, *(u32 *)(panel + BATTLE_TEXT_PANEL_RESOURCE), messageId, *(u32 *)(panel + BATTLE_TEXT_PANEL_WINDOW), 0, 0);
        func_020a98ac(printer);
        func_020a98f4(printer);
        *(u32 *)(panel + BATTLE_TEXT_PANEL_VISIBLE) = 1;
        return 1;
    }
    func_020a994c(printer);
    *(u32 *)(panel + BATTLE_TEXT_PANEL_VISIBLE) = 0;
    return 0;
}

/* Set the panel window's position, converting integer coordinates to 20.12 fixed point. */
void func_020e267c(void *panel, u32 x, u32 y, u32 z) {
    u8 *window = *(u8 **)((u8 *)panel + BATTLE_TEXT_PANEL_WINDOW);
    *(u32 *)(window + BATTLE_TEXT_POSITION_X) = x << BATTLE_TEXT_POSITION_SHIFT;
    *(u32 *)(window + BATTLE_TEXT_POSITION_Y) = y << BATTLE_TEXT_POSITION_SHIFT;
    *(u32 *)(window + BATTLE_TEXT_POSITION_Z) = z << BATTLE_TEXT_POSITION_SHIFT;
}

/* Show an action's item or skill name, unless its default message suppresses the panel. */
void func_020e269c(u32 panelAddress, u8 *action, u32 messageOverride) {
    if (messageOverride == 0) {
        u16 messageId = *(u16 *)(action + BATTLE_ACTION_NAME_MESSAGE);
        if (messageId == BATTLE_ACTION_NAME_HIDDEN_MESSAGE) {
            func_020b52f4(0);
        } else {
            func_020e24bc(panelAddress, 0, BATTLE_ACTION_NAME_Y, messageId, BATTLE_ACTION_NAME_CENTERED);
        }
    } else {
        func_020e24bc(panelAddress, 0, BATTLE_ACTION_NAME_Y, messageOverride, BATTLE_ACTION_NAME_CENTERED);
    }
}

/* Set matching party portraits' display mode and shake timer, preserving fields passed as 999. */
void func_020e26f0(u32 partyMask, s32 mode, s32 shakeFrames) {
    u8 *partyNode = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_PARTY_STRIP_NODES);
    while (partyNode != NULL) {
        if (*(u8 *)(partyNode + BATTLE_PARTY_NODE_MASK) & partyMask) {
            if (mode != BATTLE_PARTY_KEEP_VALUE) {
                *(s32 *)partyNode = mode;
                if (mode != BATTLE_PARTY_MODE_RAISED && mode != BATTLE_PARTY_MODE_SELECTED) {
                    *(s32 *)(*(u8 **)(partyNode + BATTLE_PARTY_NODE_SPRITE) + BATTLE_PARTY_SPRITE_SELECTED) = 0;
                } else if (mode == BATTLE_PARTY_MODE_RAISED) {
                    *(s32 *)(*(u8 **)(partyNode + BATTLE_PARTY_NODE_SPRITE) + BATTLE_PARTY_SPRITE_SELECTED) = 1;
                } else if (mode == BATTLE_PARTY_MODE_SELECTED) {
                    *(s32 *)(*(u8 **)(partyNode + BATTLE_PARTY_NODE_SPRITE) + BATTLE_PARTY_SPRITE_SELECTED) = 1;
                }
            }
            if (shakeFrames != BATTLE_PARTY_KEEP_VALUE) {
                *(s16 *)(partyNode + BATTLE_PARTY_NODE_SHAKE_TIMER) = (s16)shakeFrames;
            }
        }
        partyNode = *(u8 **)(partyNode + BATTLE_PARTY_NODE_NEXT);
    }
}

void func_020e2788(u32 partySlotMask, s32 flashEnabled) {
    /* Reset or enable portrait flashing for the selected party slots. */
    u8 *partyNode = *(u8 **)((u8 *)data_02160a74[0] + BATTLE_PARTY_STRIP_NODES);
    while (partyNode != NULL) {
        if (*(u8 *)(partyNode + BATTLE_PARTY_NODE_MASK) & partySlotMask) {
            u8 *portrait = *(u8 **)(partyNode + BATTLE_PARTY_NODE_SPRITE);
            if (flashEnabled == 0) {
                *(u8 *)(portrait + BATTLE_PARTY_SPRITE_FLASH_FRAME) = 0;
                *(u8 *)(portrait + BATTLE_PARTY_SPRITE_FLASH_ENABLED) = 0;
            } else if (flashEnabled == 1) {
                *(u8 *)(portrait + BATTLE_PARTY_SPRITE_FLASH_FRAME) = 0;
                *(u8 *)(portrait + BATTLE_PARTY_SPRITE_FLASH_ENABLED) = 1;
            }
        }
        partyNode = *(u8 **)(partyNode + BATTLE_PARTY_NODE_NEXT);
    }
}

s32 func_020e27ec(void) {
    /* Check whether any party portrait is in its normal display mode. */
    u8 *battleUi = (u8 *)data_02160a74[0];
    u8 *partyNode;
    if (battleUi == NULL) {
        return 0;
    }
    partyNode = *(u8 **)(battleUi + BATTLE_PARTY_STRIP_NODES);
    while (partyNode != NULL) {
        if (*(s32 *)partyNode == 0) {
            return 1;
        }
        partyNode = *(u8 **)(partyNode + BATTLE_PARTY_NODE_NEXT);
    }
    return 0;
}

extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
/* Allocate a hidden party-strip portrait and link it to its battle actor and party slot. */
void func_020e2834(u8 *actor, u32 partyMemberIndex, u32 partySlot) {
    u8 *partyNode;
    u8 *portrait;
    if (actor == NULL) {
        return;
    }
    partyNode = func_0210c594(BATTLE_PARTY_RECORD_BYTES, data_02155c3c);
    portrait = func_0210c594(BATTLE_PARTY_RECORD_BYTES, data_02155c3c);
    *(u32 *)(partyNode + BATTLE_PARTY_NODE_MODE) = 1;
    *(s32 *)(partyNode + BATTLE_PARTY_NODE_ACTOR_INDEX) = *(u16 *)(actor + BATTLE_PARTY_ACTOR_INDEX) - 1;
    *(u8 **)(partyNode + BATTLE_PARTY_NODE_ACTOR) = actor;
    *(u32 *)(portrait + 0x0) = partySlot + BATTLE_PARTY_PORTRAIT_BASE;
    *(u32 *)(portrait + 0x4) = 0;
    *(u32 *)(portrait + 0x8) = 4;
    *(u32 *)(portrait + 0xc) = 0x23;
    *(u32 *)(portrait + 0x10) = 0x24;
    *(u32 *)(portrait + 0x14) = partyMemberIndex;
    *(u16 *)(portrait + 0x18) = 0;
    *(u16 *)(portrait + 0x1a) = 0;
    *(u16 *)(portrait + 0x1c) = 0;
    *(u32 *)(portrait + 0x20) = 0;
    *(u32 *)(portrait + 0x24) = 0x1f;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_OFFSET_X) = 0;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_OFFSET_Y) = 0;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_OFFSET_Z) = 0;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_X) = partySlot * BATTLE_PARTY_SLOT_SPACING + BATTLE_PARTY_FIRST_X;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_Y) = BATTLE_PARTY_Y_HIDDEN;
    *(u16 *)(partyNode + BATTLE_PARTY_NODE_Z) = 0;
    *(u8 **)(partyNode + BATTLE_PARTY_NODE_SPRITE) = portrait;
    *(u8 *)(partyNode + BATTLE_PARTY_NODE_MASK) = 1 << partySlot;
    func_021167f0((u8 *)data_02160a74[0] + BATTLE_PARTY_STRIP_NODES, partyNode);
}

extern u32 gLcgState[3];
/* Slide and shake battle party sprites while advancing their shared flash animation. */
void func_020e291c(void) {
    u8 *battleUi = (u8 *)data_02160a74[0];
    u8 *node = *(u8 **)(battleUi + BATTLE_PARTY_STRIP_NODES);
    s32 advanceFlash = 1;

    while (node != NULL) {
        if (*(*(u8 **)(node + BATTLE_PARTY_NODE_SPRITE) + 0x29) == 1) {
            advanceFlash = 1;
        }
        node = *(u8 **)(node + BATTLE_PARTY_NODE_NEXT);
    }

    if (advanceFlash != 0) {
        *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_TIMER) += 1;
        if (*(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_TIMER) < 0x5a) {
            *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME) += 1;
            *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME) = *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME) % 4;
        } else {
            *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_TIMER) = 0;
            *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME) = 0;
            for (node = *(u8 **)(battleUi + BATTLE_PARTY_STRIP_NODES); node != NULL; node = *(u8 **)(node + BATTLE_PARTY_NODE_NEXT)) {
                *(*(u8 **)(node + BATTLE_PARTY_NODE_SPRITE) + 0x29) = 0;
            }
        }
    } else {
        *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME) = 0;
        *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_TIMER) = 0;
    }

    for (node = *(u8 **)(battleUi + BATTLE_PARTY_STRIP_NODES); node != NULL; node = *(u8 **)(node + BATTLE_PARTY_NODE_NEXT)) {
        u8 *sprite = *(u8 **)(node + BATTLE_PARTY_NODE_SPRITE);
        s32 mode = *(s32 *)(node + 0);
        if (mode == 0) {
            if (*(s16 *)(node + 0xc) != BATTLE_PARTY_Y_NORMAL) {
                if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_NORMAL) {
                    *(s16 *)(node + 0xc) -= 10;
                    if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_NORMAL) {
                        *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_NORMAL;
                    }
                } else if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_NORMAL) {
                    *(s16 *)(node + 0xc) += 10;
                    if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_NORMAL) {
                        *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_NORMAL;
                    }
                }
            }
        } else if (mode == 1) {
            if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_HIDDEN) {
                *(s16 *)(node + 0xc) += 10;
                if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_HIDDEN) {
                    *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_HIDDEN;
                }
            }
        } else if (mode == 2) {
            if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_RAISED) {
                *(s16 *)(node + 0xc) -= 10;
                if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_RAISED) {
                    *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_RAISED;
                }
            }
        } else if (mode == 3) {
            if (*(s16 *)(node + 0xc) != BATTLE_PARTY_Y_NORMAL) {
                if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_NORMAL) {
                    *(s16 *)(node + 0xc) -= 10;
                    if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_NORMAL) {
                        *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_NORMAL;
                    }
                } else if (*(s16 *)(node + 0xc) < BATTLE_PARTY_Y_NORMAL) {
                    *(s16 *)(node + 0xc) += 10;
                    if (*(s16 *)(node + 0xc) > BATTLE_PARTY_Y_NORMAL) {
                        *(s16 *)(node + 0xc) = BATTLE_PARTY_Y_NORMAL;
                    }
                }
            }
        }
        *(s16 *)(node + 0x10) = 0;
        *(s16 *)(node + 0x12) = 0;
        if (*(s16 *)(node + BATTLE_PARTY_NODE_SHAKE_TIMER) != 0) {
            u32 seed;
            *(s16 *)(node + BATTLE_PARTY_NODE_SHAKE_TIMER) -= 1;
            seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
            gLcgState[0] = seed;
            *(s16 *)(node + 0x10) += (s16)((u16)(((seed >> 16) * 8) >> 16) - 4);
            seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
            gLcgState[0] = seed;
            *(s16 *)(node + 0x12) += (s16)((u16)(((seed >> 16) * 8) >> 16) - 4);
        }
        *(s16 *)(node + 0xe) = 0x2bd;
        *(s16 *)(sprite + 0x18) = *(s16 *)(node + 0xa) + *(s16 *)(node + 0x10);
        *(s16 *)(sprite + 0x1a) = *(s16 *)(node + 0xc) + *(s16 *)(node + 0x12);
        *(s16 *)(sprite + 0x1c) = *(s16 *)(node + 0xe) + *(s16 *)(node + 0x14);
        if (*(u8 *)(sprite + BATTLE_PARTY_SPRITE_FLASH_ENABLED) == 1) {
            *(s8 *)(sprite + BATTLE_PARTY_SPRITE_FLASH_FRAME) = *(s8 *)(battleUi + BATTLE_PARTY_STRIP_FLASH_FRAME);
        } else {
            *(s8 *)(sprite + BATTLE_PARTY_SPRITE_FLASH_FRAME) = 0;
        }
    }
}

