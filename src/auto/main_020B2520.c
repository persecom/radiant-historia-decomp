/* 3 functions from 0x020B2520 to 0x020B34D0 (main), found by ds-decomp. */
#include "common.h"
#include "shop_ui.h"

extern s32 func_020b3fd8(void);
extern s32 func_020b4044(void);
extern void func_020adfe8(s32, s32);
extern void func_02076380(void *);
extern void func_020ae004(s16, s16, s16, s16, s16, s16, s16, s16, s16);
extern void func_020ae0f0(s32, s16, s32, s16, s16, s16);
extern void func_020ae3f8(s32, s32, s32, s32, s32, s32);
extern void func_020a30d4(u16);
extern void func_020a3128(void);
extern s32 func_020b3f14(u16);
extern u8 *func_020b3880(void);

/* Draw the shop item detail panel (frame, icon, price, gold, optional buy UI). */
void draw_shop_item_panel(u8 *ui, s32 mode, s32 detail) {
    s32 zero = 0;
    s32 price=0;
    s32 menu = func_020b3fd8();
    s32 item = func_020b4044();
    s32 row_y, r4, r11;

    func_020adfe8(0x1f, zero);
    func_02076380(*(void **)(ui + 0x94));
    func_020ae004(0x6a, 0, 0, 8, 0x11, 0, 0x1e, 8, 0x11);
    func_020ae004(0x6a, 8, 0, 1, 0x11, 8, 0x1e, 0xb8, 0x11);
    func_020ae004(0x6a, 0x18, 0, 8, 0x11, 0xc0, 0x1e, 8, 0x11);
    func_020ae004(0x6b, 0, 0x11, 7, 0xd, 8, 0x20, 7, 0xd);

    if (detail == 1) {
        row_y = 0x3a;
        func_020ae004(0x6a, 0, 0, 8, 0x11, 0x18, row_y, 8, 0x11);
        func_020ae004(0x6a, 8, 0, 1, 0x11, 0x20, row_y, 0xe0, 0x11);
        func_020ae004(0x6a, 0, 0, 8, 0x11, 0x7c, 0x4e, 8, 0x11);
        func_020ae004(0x6a, 8, 0, 1, 0x11, 0x84, 0x4e, 0x7c, 0x11);

    func_02076380(*(void **)(ui + 0x2c));
    func_020ae004(0x6b, 0, 0, 6, 0xe, 0xa9, 0x4f, 6, 0xe);
    func_020ae004(0x6b, 6, 0, 1, 0xe, 0xaf, 0x4f, 0x35, 0xe);
    func_020ae004(0x6b, row_y, 0, 6, 0xe, 0xe4, 0x4f, 6, 0xe);

    func_02076380(*(void **)(ui + 0xa4));
    func_020ae004(0x6b, 0x21, 0, 0x1b, 0xb, 0x86, 0x51, 0x1b, 0xb);

    func_02076380(*(void **)(ui + 0x6c));
    func_020ae004(0x6b, 0x58, 0, 8, 0xa, 0xec, 0x51, 8, 0xa);

    price = *(s32 *)(item + 0) * *(s32 *)(menu + 0x2000 + 0xaac);
    func_020ae0f0(price, 0x6c, 0xdf, 0x51, 8, 0xa);
    func_020a30d4(*(u16 *)(item + 4));
    func_020a3128();
    func_020ae004(0x6b, 0, 0, 0x10, 0x10, 0x1e, row_y, 0x10, 0x10);
    func_020ae3f8(7, 0x18, *(u16 *)(item + 4), 0x31, 0x3c, 0x6c);

    if (mode == 1 || (mode == 0 && func_020b3f14(*(u16 *)(item + 4)) == 0)) {
        if (*(u32 *)(ui+0x6bc)==0x18) func_02076380(*(void **)(ui+0x80)); else func_02076380(*(void **)(ui+0x7c));
        func_020ae004(0x6c, 0x10, 0, 0xe, 0xe, 0xe4, 0x3b, 0xe, 0xe);

        if (*(u32 *)(ui+0x6bc)==0x19) func_02076380(*(void **)(ui+0x80)); else func_02076380(*(void **)(ui+0x7c));
        r11 = 0;
        func_020ae004(0x6c, 0, 0, 0xe, 0xe, 0xa5, 0x3b, 0xe, 0xe);
        func_02076380(*(void **)(ui + 0x2c));
        func_020ae004(0x6c, 0, 0, 6, 0xe, 0xb5, 0x3b, 6, 0xe);
        func_020ae004(0x6c, 6, 0, 1, 0xe, 0xbb, 0x3b, 0x21, 0xe);
        func_020ae004(0x6c, 0x3a, 0, 6, 0xe, 0xdc, 0x3b, 6, 0xe);
        func_02076380(*(void **)(ui + 0xc0));
        func_020ae004(0x6d, 0x46, 0, 7, 8, 0xbd, 0x3f, 7, 8);
        func_02076380(*(void **)(ui + 0x6c));
        price = *(s32 *)(menu + 0x2000 + 0xaac);
        func_020ae0f0(price, 0x6d, 0xcf, 0x3d, 8, 0xa);
    }
    }
    if (mode == 0) {
        if (func_020b3880()[0x3442] == 1) price=1;
        else if (func_020b3880()[0x3442] == 2) price=11;
    } else price=7;
    func_020ae3f8(6,0x1e,price,0x14,0x20,0x6d);
    func_020adfe8(0x1f,0);
}

void func_020b2aac(u8 * arg0)
{
    u8 *info;
    s32 offset = 0;
    s32 row;
    s32 selected = 0;
    s32 extended = 0;
    u8 *kind;
    s32 slot = 2;
    info = (u8 *)func_020b3908();
    kind = (u8 *)func_020ade60(4);
    func_020adfe8(0x1f, offset);
    if (kind[0xd] == 2) extended = 1;
    {
        s32 zero = 0;
        s32 six = 6;
        s32 edge = 0x9a;
        if (extended) {
            func_020adfe8(kind[0xc], 2);
            slot++;
        }
        func_02076380(*(void **)(arg0 + 0x24));
        func_020ae004(0x6a, 0x1a, zero, six, six, edge, 0x37, six, six);
        func_020ae004(0x6a, 0x1a, 0x1a, six, six, edge, 0x9d, six, six);
        func_020ae004(0x6a, six, zero, 1, six, zero, 0x37, edge, six);
        func_020ae004(0x6a, six, zero, 1, six, zero, 0x9d, edge, six);
        func_020ae004(0x6a, six, six, 1, 1, zero, 0x3d, 0xa0, 0x60);
    }
    {
        s32 six = 6;
        s32 two = 2;
        if (extended) {
            func_020adfe8(kind[0xc], slot);
            slot++;
        }
        func_02076380(*(void **)(arg0 + 0x28));
        func_020ae004(0x6b, 0, 0, six, six, two, 0x39, six, six);
        func_020ae004(0x6b, 0, 0x1a, six, six, two, 0x5c, six, six);
        func_020ae004(0x6b, 0x1a, 0, six, six, 0x97, 0x39, six, six);
        func_020ae004(0x6b, 0x1a, 0x1a, six, six, 0x97, 0x5c, six, six);
        func_020ae004(0x6b, six, 0, 1, six, 8, 0x39, 0x8f, six);
        func_020ae004(0x6b, six, 0, 1, six, 8, 0x5c, 0x8f, six);
        func_020ae004(0x6b, six, six, 1, 1, two, 0x3f, 0x9b, 0x1d);
    }
    {
        s32 six = 6;
        s32 two = 2;
        if (extended) {
            func_020adfe8(kind[0xc], slot);
            slot++;
        }
        func_02076380(*(void **)(arg0 + 0x28));
        func_020ae004(0x6b, 0, 0, six, six, two, 0x64, six, six);
        func_020ae004(0x6b, 0, 0x1a, six, six, two, 0x9b, six, six);
        func_020ae004(0x6b, 0x1a, 0, six, six, 0x97, 0x64, six, six);
        func_020ae004(0x6b, 0x1a, 0x1a, six, six, 0x97, 0x9b, six, six);
        func_020ae004(0x6b, six, 0, 1, six, 8, 0x64, 0x8f, six);
        func_020ae004(0x6b, six, 0, 1, six, 8, 0x9b, 0x8f, six);
        func_020ae004(0x6b, six, six, 1, 1, two, 0x6a, 0x9b, 0x31);
    }
    if (extended) func_020adfe8(kind[0xc], slot);
    {
        s32 four = 4;
        s32 one = 1;
        s32 panel = 0x6c;
        s32 stride, y0, y1, y2;
        u16 ready;
        func_020aea50();
        for (row = 0; row < 5; row++) {
            if (row == 2) offset = 3;
            if (row == *(s32 *)((u8 *)func_020b3fd8() + 0x2aa8)) selected = one;
            if (selected) func_02076380(*(void **)(arg0 + 0x3c));
            else func_02076380(*(void **)(arg0 + 0x38));
            stride = row * 0x14;
            y0 = offset + (stride + 0x3b);
            func_020ae004(panel, 0, 0, four, four, 0x18, (s16)y0, four, four);
            func_020ae004(panel, 0x1c, 0, four, four, 0x96, (s16)y0, four, four);
            y1 = offset + (stride + 0x49);
            func_020ae004(panel, 0, 0xb, four, four, 0x18, (s16)y1, four, four);
            func_020ae004(panel, 0x1c, 0xb, four, four, 0x96, (s16)y1, four, four);
            func_020ae004(panel, four, 0, one, four, 0x1c, (s16)y0, 0x7a, four);
            func_020ae004(panel, four, 0xb, one, four, 0x1c, (s16)y1, 0x7a, four);
            y2 = offset + (stride + 0x3f);
            func_020ae004(panel, 0, four, four, one, 0x18, (s16)y2, four, 0xa);
            func_020ae004(panel, 0x1c, four, four, one, 0x96, (s16)y2, four, 0xa);
            func_020ae004(panel, four, four, one, one, 0x1c, (s16)y2, 0x7a, 0xa);
            if (selected) func_02076380(*(void **)(arg0 + 0x5c));
            else func_02076380(*(void **)(arg0 + 0x58));
            if (row == 0) {
                func_020ae004(0x6c, 0x12, 0, 0x12, 0x12, four, (s16)y0, 0x12, 0x12);
            }
            else if (row == 1) {
                func_020ae004(0x6c, 0x24, 0, 0x12, 0x12, four, (s16)y0, 0x12, 0x12);
            }
            else {
                func_020ae004(0x6c, 0, 0x13, 0x12, 0x12, four, (s16)y0, 0x12, 0x12);
            }
            if (row == 0) {
                ready = *(u16 *)(info + 0x38);
                if (ready != 0) {
                    func_020a30d4(ready);
                    func_020a3128();
                    func_020ae004(0x6d, 0, 0, 0x10, 0x10, 0x19, (s16)y0, 0x10, 0x10);
                    if (!extended) {
                        if (selected) func_020ae7e0(row, 0x13, one);
                        else func_020ae7e0(row, 0x14, one);
                    } else {
                        func_020ae9cc(row, one);
                    }
                }
            }
            else if (row == 1) {
                ready = *(u16 *)(info + 0x3a);
                if (ready != 0) {
                    func_020a30d4(ready);
                    func_020a3128();
                    func_020ae004(0x6d, 0, 0, 0x10, 0x10, 0x19, (s16)y0, 0x10, 0x10);
                    if (!extended) {
                        if (selected) func_020ae7e0(row, 0x13, one);
                        else func_020ae7e0(row, 0x14, one);
                    } else {
                        func_020ae9cc(row, one);
                    }
                }
            }
            else {
                ready = *(u16 *)(info + 0x38 + row * 2);
                if (ready != 0) {
                    func_020a30d4(ready);
                    func_020a3128();
                    func_020ae004(0x6d, 0, 0, 0x10, 0x10, 0x19, (s16)y0, 0x10, 0x10);
                    if (!extended) {
                        if (selected) func_020ae7e0(row, 0x13, one);
                        else func_020ae7e0(row, 0x14, one);
                    } else {
                        func_020ae9cc(row, one);
                    }
                }
            }
            next_row:
            selected = 0;
        }
    }
    func_020adfe8(0x1f, selected);
}

/* Draw the framed message panel for shop submenu state 3. */
void func_020b33b8(u8 *menuResources) {
    func_020adfe8(SHOP_PANEL_OPAQUE_ALPHA, 0);
    func_02076380(*(void **)(menuResources + SHOP_SUBMENU_PANEL_TEXTURE));
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 0, 0, 8, 0x11, 0x1c, 0x4b, 8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 8, 0, 1, 0x11, 0x24, 0x4b, 0xb8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_FRAME, 0x18, 0, 8, 0x11, 0xdc, 0x4b, 8, 0x11);
    func_020ae004(SHOP_SUBMENU_PANEL_ICON, 0, 0x11, 7, 0xd, 0x24, 0x4e, 7, 0xd);
    func_020ae3f8(SHOP_SUBMENU_PANEL_TEXT_ROW, SHOP_SUBMENU_PANEL_TEXT_PALETTE, SHOP_SUBMENU_STATE3_MESSAGE, 0x30, 0x4e, 0x6c);
    func_020adfe8(SHOP_PANEL_OPAQUE_ALPHA, 0);
}
