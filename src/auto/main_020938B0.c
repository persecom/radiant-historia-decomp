/* 5 functions from 0x020938B0 to 0x020948AC (main), found by ds-decomp. */
#include "common.h"
#include "battle_bounds.h"
#include "gx_registers.h"

extern u8 *data_02160110;
extern u32 data_02155c3c;
extern void func_0210c5dc(void *);
extern s32 func_020a2c5c(s32, s32, s32, s32, s32);
extern void *func_0210c594(u32, u32);
extern u8 *func_020935ec(u8 *, s32);
void func_020938b0(u8 *arg0, s32 arg1, s32 arg2) {
    arg0[0x13] = arg1;
    if (arg0[0x13] == 1) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 2:
            *(s32 *)(p + 8) += 0x18;
            break;
        case 3:
            *(s32 *)(p + 8) += 0x30;
            break;
        case 6:
            *(s32 *)(p + 8) += 0x14;
            break;
        case 7:
            *(s32 *)(p + 8) += 0x3a;
            break;
        case 0x17:
            *(s32 *)(p + 0xc) += 6;
            *(s32 *)(p + 8) += 0x58;
            break;
        case 0x18:
            *(s32 *)(p + 0xc) += 6;
            *(s32 *)(p + 8) += 0x78;
            break;
        case 0x19:
        case 0x1a:
        case 0x1b:
        case 0x1c:
        case 0x1d:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += (arg2 - 0x19) * 0x20;
            break;
        case 0x1e:
            *(s32 *)(p + 0xc) += 4;
            *(s32 *)(p + 8) += 0x3e;
            break;
        case 0x1f:
        case 0x20:
        case 0x21:
            *(s32 *)(p + 0xc) -= 0xc;
            *(s32 *)(p + 8) += (arg2 - 0x1f) * 0x20 + 0x46;
            break;
        case 0x22:
        case 0x23:
            *(s32 *)(p + 0xc) += 4;
            *(s32 *)(p + 8) += (arg2 - 0x22) * 0x10 + 0xa6;
            break;
        case 0x2e:
        case 0x2f:
            *(s32 *)(p + 0xc) += 5;
            *(s32 *)(p + 8) += (arg2 - 0x2e) * 0x20 + 0x57;
            break;
        case 4:
            *(s32 *)(p + 8) += 0x14;
            break;
        case 5:
            *(s32 *)(p + 8) += 0x34;
            break;
        case 0xe:
            *(s32 *)(p + 8) += 0x3a;
            break;
        case 0x10:
            *(s32 *)(p + 8) += 0x49;
            break;
        case 0x11:
            *(s32 *)(p + 8) += 0x88;
            break;
        case 0x12:
            *(s32 *)(p + 8) += 0xc7;
            break;
        case 0xf:
            *(s32 *)(p + 8) += 0xa2;
            break;
        case 0x77:
            *(s32 *)(p + 8) += 0x4b;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x78:
            *(s32 *)(p + 8) += 0x6b;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x79:
            *(s32 *)(p + 8) += 0x8b;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x7a:
            *(s32 *)(p + 8) += 0xab;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x7c:
            *(s32 *)(p + 8) += 4;
            *(s32 *)(p + 0xc) += 4;
            break;
        case 0x7d:
            *(s32 *)(p + 0xc) += 4;
            break;
        case 0x7e:
            if (*(s16 *)(data_02160110 + 0xce) == *(u16 *)arg0) {
                *(s32 *)(p + 8) += 0x87;
                *(s32 *)(p + 0xc) -= 3;
            } else if (func_020935ec(arg0, 0x77) != NULL) {
                *(s32 *)(p + 8) += 0xac;
                *(s32 *)(p + 0xc) -= 2;
            } else {
                *(s32 *)(p + 8) += 0x36;
                *(s32 *)(p + 0xc) -= 2;
            }
            break;
        }
    } else if (arg0[0x13] == 3) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x32:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0xb;
            break;
        case 0x33:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0x2b;
            break;
        case 0x34:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0x46;
            break;
        case 0x35:
        case 0x36:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += (arg2 - 0x35) * 0x10 + 0x4e;
            break;
        case 0x37:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0x6e;
            break;
        case 0x38:
        case 0x39:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += (arg2 - 0x38) * 0x10 + 0x52;
            break;
        }
    } else if (arg0[0x13] == 4) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x1f:
        case 0x20:
        case 0x21:
            *(s32 *)(p + 0xc) -= 0x10;
            *(s32 *)(p + 8) += (arg2 - 0x1f) * 0x20 + 8;
            break;
        case 0x22:
        case 0x23:
            *(s32 *)(p + 8) += (arg2 - 0x22) * 0x10 + 0x68;
            break;
        case 0x3a:
        case 0x3b:
        case 0x3c:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += (arg2 - 0x3a) * 0x10 + 0x2c;
            break;
        case 0x3d:
        case 0x3e:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += (arg2 - 0x3d) * 0x10 + 0x30;
            break;
        case 0x3f:
        case 0x40:
        case 0x41:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += (arg2 - 0x3f) * 0x10 + 0x2c;
            break;
        case 0x42:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += 0x30;
            break;
        case 0x43:
        case 0x44:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += (arg2 - 0x43) * 0x20 + 0x18;
            break;
        case 0x45:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += 0x58;
            break;
        case 0x46:
        case 0x47:
        case 0x48:
        case 0x49:
            *(s32 *)(p + 0xc) += 2;
            *(s32 *)(p + 8) += (arg2 - 0x46) * 0x10 + 0x22;
            break;
        }
    } else if (arg0[0x13] == 5) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x4b:
        case 0x4c:
        case 0x4d:
            *(s32 *)(p + 8) += (arg2 - 0x4b) * 0x20 + 8;
            break;
        case 0x4e:
        case 0x4f:
            *(s32 *)(p + 8) += (arg2 - 0x4b) * 0x20 - 0xf;
            break;
        case 0x7f:
            break;
        case 0x80:
            *(s32 *)(p + 8) += 0x20;
            break;
        }
    } else if (arg0[0x13] == 6) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x1f:
        case 0x20:
        case 0x21:
            *(s32 *)(p + 0xc) -= 0x10;
            *(s32 *)(p + 8) += (arg2 - 0x1f) * 0x20 + 8;
            break;
        case 0x22:
        case 0x23:
            *(s32 *)(p + 8) += (arg2 - 0x22) * 0x10 + 0x68;
            break;
        case 0x50:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0x79;
            break;
        case 0x51:
        case 0x52:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += (arg2 - 0x51) * 0x10 + 0x81;
            break;
        }
    } else if (arg0[0x13] == 7) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x53:
        case 0x54:
        case 0x55:
            *(s32 *)(p + 8) += (arg2 - 0x53) * 0x20;
            break;
        }
    } else if (arg0[0x13] == 8) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x34:
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x35:
        case 0x36:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += (arg2 - 0x35) * 0x10 + 8;
            break;
        case 0x37:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0x28;
            break;
        case 0x56:
            *(s32 *)(p + 0xc) += 1;
            *(s32 *)(p + 8) += 0xb;
            break;
        }
    } else if (arg0[0x13] == 9) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        if (arg2 == 0x57) {
            *(s32 *)(p + 0xc) -= 8;
            *(s32 *)(p + 8) -= 8;
        }
    } else if (arg0[0x13] == 0xa) {
        func_020935ec(arg0, arg2);
    } else if (arg0[0x13] == 0xb || arg0[0x13] == 0xc || arg0[0x13] == 0xd) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x5c:
            break;
        case 0x5d:
            *(s32 *)(p + 8) += 0x20;
            break;
        case 0x5e:
            *(s32 *)(p + 8) += 0x28;
            *(s32 *)(p + 0xc) -= 6;
            break;
        }
    } else if (arg0[0x13] == 0xe) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x8:
            *(s32 *)(p + 8) = 0;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0x9:
            *(s32 *)(p + 8) += 0x40;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0xa:
            *(s32 *)(p + 8) += 0x80;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0xb:
            *(s32 *)(p + 8) += 0xc0;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0x13:
            *(s32 *)(p + 8) += 0xe0;
            break;
        case 0x14:
            *(s32 *)(p + 8) += 0xf0;
            *(s32 *)(p + 0xc) += 4;
            break;
        }
    } else if (arg0[0x13] == 0xf) {
        u8 *p = func_020935ec(arg0, arg2);
        if (p == NULL) {
            return;
        }
        switch (arg2) {
        case 0x60:
            *(s32 *)(p + 8) += 0x10;
            break;
        case 0x61:
            *(s32 *)(p + 8) += 0x10;
            *(s32 *)(p + 0xc) += 3;
            break;
        case 0x62:
            *(s32 *)(p + 8) += 0x20;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0x66:
            *(s32 *)(p + 8) += 0x1f;
            *(s32 *)(p + 0xc) -= 6;
            break;
        case 0x63:
            *(s32 *)(p + 8) += 0x5c;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0x67:
            *(s32 *)(p + 8) += 0x5b;
            *(s32 *)(p + 0xc) -= 6;
            break;
        case 0x64:
            *(s32 *)(p + 8) += 0x98;
            *(s32 *)(p + 0xc) -= 8;
            break;
        case 0x68:
            *(s32 *)(p + 8) += 0x97;
            *(s32 *)(p + 0xc) -= 6;
            break;
        case 0x65:
            *(s32 *)(p + 8) += 0xd3;
            break;
        case 0x69:
            *(s32 *)(p + 8) += 0xc2;
            *(s32 *)(p + 0xc) -= 6;
            break;
        case 0x6a:
            *(s32 *)(p + 8) += 0x5a;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x6b:
            *(s32 *)(p + 8) += 0x5a;
            *(s32 *)(p + 0xc) += 2;
            break;
        case 0x6c:
            *(s32 *)(p + 8) += 0x62;
            *(s32 *)(p + 0xc) -= 7;
            break;
        case 0x70:
            *(s32 *)(p + 8) += 0x62;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x6d:
            *(s32 *)(p + 8) += 0x82;
            *(s32 *)(p + 0xc) -= 7;
            break;
        case 0x71:
            *(s32 *)(p + 8) += 0x82;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x6e:
            *(s32 *)(p + 8) += 0xa2;
            *(s32 *)(p + 0xc) -= 7;
            break;
        case 0x72:
            *(s32 *)(p + 8) += 0xa2;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x6f:
            *(s32 *)(p + 8) += 0xc2;
            *(s32 *)(p + 0xc) += 1;
            break;
        case 0x73:
            *(s32 *)(p + 8) += 0xc2;
            *(s32 *)(p + 0xc) += 2;
            break;
        case 0x74:
            *(s32 *)(p + 8) += 0x64;
            *(s32 *)(p + 0xc) += 2;
            break;
        case 0x75:
            *(s32 *)(p + 8) += 0x84;
            *(s32 *)(p + 0xc) += 2;
            break;
        case 0x76:
            *(s32 *)(p + 8) += 0xa4;
            *(s32 *)(p + 0xc) += 2;
            break;
        case 0x7b:
            *(s32 *)(p + 8) += 0x25;
            *(s32 *)(p + 0xc) -= 7;
            break;
        }
    }
}

s32 func_02094700(void) {
    /* Load the battle UI background and allocate its zeroed scroll coordinates if needed. */
    u8 *battleUi = data_02160110;
    if (func_020a2c5c(BATTLE_UI_BG_ID, BATTLE_UI_BG_CHARACTER_BASE, 0, BATTLE_UI_BG_RESOURCE_ID, BACKGROUND_LOAD_CHARACTER | BACKGROUND_LOAD_PALETTE | BACKGROUND_LOAD_SCREEN) == 0) {
        return 0;
    }
    if (*(u8 **)(battleUi + BATTLE_UI_BG_SCROLL) == NULL) {
        u32 *scroll = (u32 *)func_0210c594(BATTLE_UI_BG_SCROLL_BYTES, data_02155c3c);
        *(u32 **)(battleUi + BATTLE_UI_BG_SCROLL) = scroll;
        scroll[0] = 0;
        (*(u32 **)(battleUi + BATTLE_UI_BG_SCROLL))[1] = 0;
    }
    return 1;
}

/* Free and clear the battle UI background scroll coordinates. */
void func_02094774(void) {
    u8 *battleUi = data_02160110;
    if (*(u8 **)(battleUi + BATTLE_UI_BG_SCROLL) != NULL) {
        func_0210c5dc(*(u8 **)(battleUi + BATTLE_UI_BG_SCROLL));
        *(u8 **)(battleUi + BATTLE_UI_BG_SCROLL) = NULL;
    }
}

void func_020947a0(void) {
    /* Apply the battle UI scroll coordinates to sub-engine BG2. */
    u8 *battleUi = data_02160110;
    if (battleUi != NULL) {
        u32 *scroll = *(u32 **)(battleUi + BATTLE_UI_BG_SCROLL);
        *(volatile u32 *)GXS_REG_BG2_OFFSET = (scroll[0] & GX_BG_SCROLL_MASK) | ((scroll[1] << GX_BG_SCROLL_Y_SHIFT) & GX_BG_SCROLL_Y_MASK);
    }
}

extern void *func_020a8844(s32, s32, s32, s32);
extern void *func_020a94b8(void *);
extern u8 data_0214888c[12];
extern u8 data_02148898[12];
extern u8 data_021488a4[12];
/* Allocate the battle text surfaces and load their associated text assets. */
void func_020947e8(void) {
    u8 *battleUi = data_02160110;
    u16 index;
    *(void **)(battleUi + BATTLE_TEXT_SURFACES) = func_020a8844(BATTLE_TEXT_ROW_WIDTH, 0x1c0, BATTLE_TEXT_COLUMNS, BATTLE_TEXT_ROWS);
    *(void **)(battleUi + BATTLE_TEXT_ASSETS) = func_020a94b8(data_0214888c);
    for (index = 1; index < BATTLE_TEXT_LIST_END; index++) {
        *(void **)(battleUi + BATTLE_TEXT_SURFACES + index * 4) = func_020a8844(BATTLE_TEXT_ROW_WIDTH, ((index - 1) << 6) + 0x10, BATTLE_TEXT_COLUMNS, BATTLE_TEXT_ROWS);
        *(void **)(battleUi + BATTLE_TEXT_ASSETS + index * 4) = func_020a94b8(data_02148898);
    }
    *(void **)(battleUi + BATTLE_TEXT_LAST_SURFACE) = func_020a8844(BATTLE_TEXT_ROW_WIDTH, 0x180, BATTLE_TEXT_COLUMNS, BATTLE_TEXT_ROWS);
    *(void **)(battleUi + BATTLE_TEXT_LAST_ASSET) = func_020a94b8(data_021488a4);
}

