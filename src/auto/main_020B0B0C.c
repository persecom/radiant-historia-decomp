/* 7 functions from 0x020B0B0C to 0x020B1790 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"
extern u8 *func_020b4044(void);
extern s32 func_02022068(void);
void func_020ae004(s32, s32, s32, s32, s32, s16, s16, s32, s32);

typedef struct {
    u16 unk[7];
} Unk14;

extern const Unk14 data_021438c8;
extern void func_021099f8(void *);
extern u8 *func_020b3890(void);
extern void func_020ae3f8(s32, s32, s32, s32, s32, s32);

/* Print the selected character's shop heading and the accompanying fixed label. */
void func_020b0b0c(u8 *unused0, u32 unused1) {
    u8 *shopSelection = func_020b3890();
    u8 characterId = ((u8 *)(*(u32 *)(shopSelection + 0x250) + (u32)func_020b3890()))[0x25c];
    func_020ae3f8(3, 0x18, characterId + 1, 0x80, 0x25, 0x6b);
    func_020ae3f8(0, 0x18, 6, 0xc6, 0x25, 0x6b);
}

/* Draw a stretched menu strip, its icon, and the attached text label. */
void func_020b0b78(u8 *menuResources) {
    func_020adfe8(MENU_POLYGON_OPAQUE,0);
    func_02076380(*(void **)(menuResources+MENU_STRIP_TEXTURE));
    func_020ae004(MENU_STRIP_DEPTH,0,0,8,0x11,3,0x53,8,0x11);
    func_020ae004(MENU_STRIP_DEPTH,8,0,1,0x11,0xb,0x53,0xb7,0x11);
    func_020ae004(MENU_STRIP_DEPTH,0x18,0,8,0x11,0xc2,0x53,8,0x11);
    func_020ae004(MENU_STRIP_LABEL_DEPTH,0,0x11,7,0xd,0xa,0x55,7,0xd);
    func_020ae3f8(MENU_STRIP_LABEL_SLOT,MENU_STRIP_LABEL_STYLE,1,0x18,0x56,MENU_STRIP_LABEL_DEPTH);
    func_020adfe8(MENU_POLYGON_OPAQUE,0);
}

/* Dim the shop screen with a full-screen black quad behind the panels. */
void func_020b0ca0(void) {
    Unk14 screenShade = data_021438c8;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = SHOP_SCREEN_SHADE_POLYGON_ATTR;
    func_021099f8(&screenShade);
}

extern u8 *func_020b3880(void);
extern u8 *func_020adda8(void);
/* Draw the shop frame, item details, and the active equipment comparison panels. */
void func_020b0cfc(void) {
    u8 *menu = func_020b3880();
    u8 *assets = func_020adda8();
    func_020b3fd8();
    switch (*(u32 *)(menu + MENU_FRAME_PHASE)) {
    case 0: case 1: case 2:
        func_020aedc0(menu, assets); func_020af170(assets); func_020aeab0(menu, assets, 1); break;
    case 3: case 4:
        func_020aedc0(menu, assets); func_020af170(assets); func_020aeab0(menu, assets, 0);
        if (func_020b3d88()) {
            if (*(u32 *)(assets + 0x6c8)) func_020af2dc(assets);
            if (func_020b3890()[0x263] == 1) {
                func_020b0ca0();
                func_020b0b78(assets);
            }
            func_020b0b0c(assets, *(u32 *)(menu + MENU_FRAME_MODE));
        } break;
    case 5:
        func_020aedc0(menu, assets); func_020af170(assets); func_020aeab0(menu, assets, 1); break;
    case 6: break;
    }
}

extern u8 *func_020ade60(s32);
extern void func_020ae0f0(s32, s32, s32, s32, s32, s32);
/* Draw the menu frame, mode-dependent bottom tab, numeric counter, and corner icon. */
void func_020b0e08(u8 *menuState, u8 *menuResources) {
    u8 *panelPosition = func_020ade60(0);
    s32 displayValue;

    func_02076380(*(void **)(menuResources + 0xe8));
    func_020ae004(0x64, 1, 1, 1, 1, 0, 0, 0x100, 0xc0);

    func_02076380(*(void **)(menuResources + 0x78));
    func_020ae004(0x6a, 1, 1, 1, 1, 0, 0, 0x100, 2);

    func_02076380(*(void **)(menuResources + 0x78));
    func_020ae004(0x6a, 1, 1, 1, 1, 0, 0xad, 0x100, 0x13);

    func_02076380(*(void **)(menuResources + 0x18));
    if (*(s32 *)(menuState + 0x3434) != 4) {
        func_020ae004(0x6b, 0, 0, 0x35, 0x13, (s16)*(s32 *)(panelPosition + 0), 0xad, 0x35, 0x13);
    } else if (*(s32 *)(menuState + 0x3438) == 0) {
        func_020ae004(0x6b, 0, 0x13, 0x2b, 0x13, (s16)*(s32 *)(panelPosition + 0), 0xad, 0x2b, 0x13);
    } else if (*(s32 *)(menuState + 0x3438) == 1) {
        func_020ae004(0x6b, 0, 0x26, 0x2b, 0x10, (s16)*(s32 *)(panelPosition + 0), 0xad, 0x2b, 0x10);
    }

    func_02076380(*(void **)(menuResources + 0x9c));
    func_020ae004(0x6a, 0, 0, 0xc, 0x10, 0x91, 6, 0xc, 0x10);
    func_020ae004(0x6a, 0xd, 0, 1, 0x10, 0x9d, 6, 0x4d, 0x10);

    displayValue = *(s32 *)(func_020b3890() + 0x258);
    func_02076380(*(void **)(menuResources + 0x70));
    func_020ae0f0(displayValue, 0x6b, 0xd8, 8, 8, 0xa);
    func_020ae004(0x6b, 0x50, 0, 8, 0xa, 0xe0, 8, 8, 0xa);

    func_02076380(*(void **)(menuResources + 0xa0));
    func_020ae004(0x6b, 0, 0, 0xa, 0xb, 0x9b, 9, 0xa, 0xb);

    if (*(s32 *)(menuResources + 0x6bc) == 2) {
        func_02076380(*(void **)(menuResources + 0x20));
    } else {
        func_02076380(*(void **)(menuResources + 0x1c));
    }
    func_020ae004(0x6a, 0, 0, 0x12, 0x12, 0xea, 3, 0x12, 0x12);
    func_020adfe8(0x1f, 0);
}

void func_020b10f0(u8 *menuState,u8 *menuResources) {
 /* Draw three selection rows, highlighting the current row, then draw their labels. */
 s32 row;
 for(row=0;row<3;row++) {
 if(row!=*(s32 *)(menuState+0x3438)) func_02076380(*(u32 *)(menuResources+0x30));
 else func_02076380(*(u32 *)(menuResources+0x34));
 s32 rowY=111+row*20;
 func_020ae004(101,0,0,8,18,148,rowY,8,18);
 func_020ae004(101,8,0,1,18,156,rowY,100,18);
 }
 func_02076380(*(u32 *)(menuResources+0x90));
 func_020ae004(102,34,44,27,11,168,114,27,11);
 func_020ae004(102,35,11,26,11,168,134,26,11);
 func_020ae004(102,34,33,29,11,168,154,29,11);
 func_020adfe8(31,0);
}

void func_020b1254(u8 *ui) {
    /* Draw the shop/menu window chrome: frames, button, and money digit. */
    u8 *fade;
    s32 fade_on = 0, fade_step = 0;
    s32 money;
    fade = func_020ade60(2);
    if (fade[13] == 1)
        fade_on = 1;
    if (fade_on) {
        func_020adfe8(fade[12], 0);
        fade_step++;
    }
    func_02076380(*(void **)(ui + 0x24));
    func_020ae004(101, 0, 0, 6, 6, 10, 25, 6, 6);
    func_020ae004(101, 26, 0, 6, 6, 240, 25, 6, 6);
    func_020ae004(101, 0, 26, 6, 6, 10, 147, 6, 6);
    func_020ae004(101, 26, 26, 6, 6, 240, 147, 6, 6);
    func_020ae004(101, 0, 6, 1, 6, 16, 25, 224, 6);
    func_020ae004(101, 0, 6, 1, 6, 16, 147, 224, 6);
    func_020ae004(101, 0, 6, 1, 1, 10, 31, 236, 116);
    if (fade_on) {
        func_020adfe8(fade[12], fade_step);
        fade_step++;
    }
    func_02076380(*(void **)(ui + 0x28));
    func_020ae004(102, 0, 0, 6, 6, 12, 48, 6, 6);
    func_020ae004(102, 26, 0, 6, 6, 238, 48, 6, 6);
    func_020ae004(102, 0, 26, 6, 6, 12, 145, 6, 6);
    func_020ae004(102, 26, 26, 6, 6, 238, 145, 6, 6);
    func_020ae004(102, 0, 6, 1, 6, 18, 48, 220, 6);
    func_020ae004(102, 0, 6, 1, 6, 18, 145, 220, 6);
    func_020ae004(102, 0, 6, 1, 1, 12, 54, 232, 91);
    if (*(s32 *)(ui + 0x6bc) == 18)
        func_02076380(*(void **)(ui + 0x44));
    else
        func_02076380(*(void **)(ui + 0x40));
    func_020ae004(106, 0, 0, 52, 16, 194, 156, 52, 16);
    if (fade_on) {
        func_020adfe8(fade[12], fade_step);
        fade_step++;
    }
    if (*(s32 *)(ui + 0x6bc) == 18)
        func_02076380(*(void **)(ui + 0x4c));
    else
        func_02076380(*(void **)(ui + 0x48));
    func_020ae004(107, 0, 0, 12, 12, 196, 158, 12, 11);
    func_02076380(*(void **)(ui + 0x90));
    func_020ae004(107, 0, 11, 27, 11, 210, 158, 27, 11);
    func_02076380(*(void **)(ui + 0xa4));
    func_020ae004(102, 1, 0, 31, 11, 175, 35, 31, 11);
    func_02076380(*(void **)(ui + 0x2c));
    func_020ae004(102, 0, 0, 6, 14, 209, 32, 6, 14);
    func_020ae004(102, 6, 0, 1, 14, 215, 32, 18, 14);
    func_020ae004(102, 58, 0, 6, 14, 233, 32, 6, 14);
    if (fade_on)
        func_020adfe8(fade[12], fade_step);
    func_02076380(*(void **)(ui + 0x74));
    money = 0;
    func_020ae004(103, 80, 0, 8, 10, 211, 34, 8, 10);
    if (*(u16 *)(func_020b4044() + 4) != 0)
        money = func_02022068();
    func_020ae0f0(money, 103, 227, 34, 8, 10);
    func_020adfe8(31, 0);
}

