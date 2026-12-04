/* 5 functions from 0x0209EE60 to 0x0209F684 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 data[10]; } Params_0209ee60;
typedef MenuPanelRectTable Table_0209ee60;
extern const Params_0209ee60 data_02142bdc;
extern const Table_0209ee60 data_02142d8c;
extern const Params_0209ee60 data_02142d08;
extern const Table_0209ee60 data_02142dc4;
extern const Table_0209ee60 data_02142dfc;
extern const Table_0209ee60 data_02142d54;
void func_020a3bbc(s32);
void func_021098ac(void *);

extern u8 *data_021600b0;
void func_0209ee60(s16 depth) {
    /* Draw the flipped three-piece panel with animated scale, slide, and brightness. */
    u8 *menu = data_021600b0;
    Params_0209ee60 quad = data_02142bdc;
    u16 piece;
    s16 accumulatedWidth;
    *(volatile u32 *)MENU_PANEL_POLYGON_REGISTER = MENU_PANEL_POLYGON_ATTRIBUTES;
    func_020a3bbc(MENU_PANEL_TEXTURE);
    *(volatile u32 *)MENU_PANEL_COLOR_REGISTER = (u16)(*(s16 *)(menu + MENU_PANEL_BRIGHTNESS) | (*(s16 *)(menu + MENU_PANEL_BRIGHTNESS) << 5) | (*(s16 *)(menu + MENU_PANEL_BRIGHTNESS) << 10));
    {
        MenuPanelRectTable layout = data_02142d8c;
        accumulatedWidth = 0;
        for (piece = 0; piece < MENU_PANEL_RECT_COUNT; piece++) {
            u16 offset = piece * MENU_PANEL_RECT_WORDS;
            s16 scaledWidth;
            quad.data[MENU_RECT_U] = layout.data[offset];
            quad.data[MENU_RECT_V] = layout.data[offset + 1];
            quad.data[MENU_RECT_U_SIZE] = layout.data[offset + 2];
            quad.data[MENU_RECT_V_SIZE] = layout.data[offset + 3];
            if (piece == 0) quad.data[MENU_RECT_X] = *(s16 *)(menu + MENU_PANEL_EXTRA_X) + (256 - *(s16 *)(menu + MENU_PANEL_SLIDE)) + layout.data[offset + 4];
            else if (piece == 1 || piece == 2) quad.data[MENU_RECT_X] = accumulatedWidth + (*(s16 *)(menu + MENU_PANEL_EXTRA_X) + (256 - *(s16 *)(menu + MENU_PANEL_SLIDE)));
            quad.data[MENU_RECT_Y] = *(s16 *)(menu + MENU_PANEL_LEFT_X);
            quad.data[MENU_RECT_Z] = depth;
            scaledWidth = (*(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) * layout.data[offset + 2]) / 100;
            quad.data[MENU_RECT_WIDTH] = scaledWidth;
            quad.data[MENU_RECT_HEIGHT] = *(s16 *)(menu + MENU_PANEL_RIGHT_X);
            accumulatedWidth += scaledWidth;
            func_021098ac(quad.data);
        }
    }
}

/* Draw three menu-panel pieces with animated horizontal scale, slide, and grayscale brightness. */
void func_0209f010(s16 depth) {
 u8 *menu=data_021600b0;
 Params_0209ee60 quad=data_02142d08;
 u16 piece;
 s16 accumulatedWidth;
 *(volatile u32 *)MENU_PANEL_POLYGON_REGISTER=MENU_PANEL_POLYGON_ATTRIBUTES;
 func_020a3bbc(MENU_PANEL_TEXTURE);
 *(volatile u32 *)MENU_PANEL_COLOR_REGISTER=(u16)(*(s16 *)(menu+MENU_PANEL_BRIGHTNESS)|(*(s16 *)(menu+MENU_PANEL_BRIGHTNESS)<<5)|(*(s16 *)(menu+MENU_PANEL_BRIGHTNESS)<<10));
 {
 MenuPanelRectTable layout=data_02142dc4;
 accumulatedWidth=0;
 for(piece=0;piece<MENU_PANEL_RECT_COUNT;piece++) {
 u16 offset=piece*MENU_PANEL_RECT_WORDS;
 s16 scaledWidth;
 quad.data[MENU_RECT_U]=layout.data[offset];
 quad.data[MENU_RECT_V]=layout.data[offset+1];
 quad.data[MENU_RECT_U_SIZE]=layout.data[offset+2];
 quad.data[MENU_RECT_V_SIZE]=layout.data[offset+3];
 if(piece==0) quad.data[MENU_RECT_X]=*(s16 *)(menu+MENU_PANEL_EXTRA_X)+((256-*(s16 *)(menu+MENU_PANEL_SLIDE))+layout.data[offset+4]);
 else if(piece==1||piece==2) quad.data[MENU_RECT_X]=*(s16 *)(menu+MENU_PANEL_EXTRA_X)+(accumulatedWidth+(256-*(s16 *)(menu+MENU_PANEL_SLIDE)));
 quad.data[MENU_RECT_Y]=layout.data[offset+5];
 quad.data[MENU_RECT_Z]=depth;
 scaledWidth=(*(s16 *)(menu+MENU_PANEL_SCALE_PERCENT)*layout.data[offset+2])/100;
 quad.data[MENU_RECT_WIDTH]=scaledWidth;
 quad.data[MENU_RECT_HEIGHT]=*(s16 *)(menu+MENU_PANEL_RIGHT_X);
 accumulatedWidth+=scaledWidth;
 func_021098ac(quad.data);
 }
 }
}

void func_0209f1c4(s32 mode, s16 depth, s16 x, s16 y, s16 *rect, s16 brightness) {
    /* Draw the selected three-piece menu panel at the given position and depth. */
    *(volatile u32 *)MENU_PANEL_POLYGON_REGISTER = MENU_PANEL_POLYGON_ATTRIBUTES;
    func_020a3bbc(MENU_PANEL_TEXTURE);
    *(volatile u32 *)MENU_PANEL_COLOR_REGISTER = (u16)(brightness | (brightness << 5) | (brightness << 10));
    if (mode == MENU_PANEL_FLIPPED) {
        MenuPanelRectTable layout = data_02142dfc;
        u16 piece;
        for (piece = 0; piece < MENU_PANEL_RECT_COUNT; piece++) {
            u16 offset = piece * MENU_PANEL_RECT_WORDS;
            rect[MENU_RECT_U] = layout.data[offset];
            rect[MENU_RECT_V] = layout.data[offset + 1];
            rect[MENU_RECT_U_SIZE] = layout.data[offset + 2];
            rect[MENU_RECT_V_SIZE] = layout.data[offset + 3];
            rect[MENU_RECT_X] = x + layout.data[offset + 4];
            rect[MENU_RECT_Y] = y + layout.data[offset + 5];
            rect[MENU_RECT_Z] = depth;
            rect[MENU_RECT_WIDTH] = layout.data[offset + 7];
            rect[MENU_RECT_HEIGHT] = layout.data[offset + 8];
            func_021098ac(rect);
        }
    } else if (mode == MENU_PANEL_NORMAL) {
        MenuPanelRectTable layout = data_02142d54;
        u16 piece;
        for (piece = 0; piece < MENU_PANEL_RECT_COUNT; piece++) {
            u16 offset = piece * MENU_PANEL_RECT_WORDS;
            rect[MENU_RECT_U] = layout.data[offset];
            rect[MENU_RECT_V] = layout.data[offset + 1];
            rect[MENU_RECT_U_SIZE] = layout.data[offset + 2];
            rect[MENU_RECT_V_SIZE] = layout.data[offset + 3];
            rect[MENU_RECT_X] = x + layout.data[offset + 4];
            rect[MENU_RECT_Y] = y + layout.data[offset + 5];
            rect[MENU_RECT_Z] = depth;
            rect[MENU_RECT_WIDTH] = layout.data[offset + 7];
            rect[MENU_RECT_HEIGHT] = layout.data[offset + 8];
            func_021098ac(rect);
        }
    }
}

void func_0209f3a0(s32 endpoint) {
    /* Set the menu panel animation to its hidden or fully visible endpoint. */
    u8 *menu = data_021600b0;
    if (endpoint == 0) {
        *(u16 *)(menu + MENU_PANEL_SCALE_PERCENT) = 1;
        *(u16 *)(menu + MENU_PANEL_SLIDE) = 0;
        *(u16 *)(menu + MENU_PANEL_FRAME) = 0;
        *(u16 *)(menu + MENU_PANEL_BRIGHTNESS) = 0;
        *(u16 *)(menu + MENU_PANEL_RIGHT_X) = 0;
        *(u16 *)(menu + MENU_PANEL_LEFT_X) = 0;
        *(u16 *)(menu + MENU_PANEL_EXTRA_X) = 0;
    } else if (endpoint == 1) {
        *(u16 *)(menu + MENU_PANEL_SCALE_PERCENT) = 100;
        *(u16 *)(menu + MENU_PANEL_SLIDE) = 0x100;
        *(u16 *)(menu + MENU_PANEL_FRAME) = MENU_PANEL_ANIMATION_FRAMES;
        *(u16 *)(menu + MENU_PANEL_BRIGHTNESS) = 0x1f;
        *(u16 *)(menu + MENU_PANEL_RIGHT_X) = 0xc0;
        *(u16 *)(menu + MENU_PANEL_LEFT_X) = 0;
        *(u16 *)(menu + MENU_PANEL_EXTRA_X) = 0;
    }
}

s32 func_0209f424(s32 mode) {
    /* Advance or snap the menu panel's eight-frame slide, scale, and brightness animation. */
    u8 *menu = data_021600b0;
    if (mode == MENU_PANEL_OPEN) {
        *(s16 *)(menu + MENU_PANEL_FRAME) += 1;
        *(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 100) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_SLIDE) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 256) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_BRIGHTNESS) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 10) / MENU_PANEL_ANIMATION_FRAMES + 21;
        *(s16 *)(menu + MENU_PANEL_RIGHT_X) = 232 - (*(s16 *)(menu + MENU_PANEL_FRAME) * 40) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_LEFT_X) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 40) / MENU_PANEL_ANIMATION_FRAMES - 40;
        *(s16 *)(menu + MENU_PANEL_EXTRA_X) = 100 - (*(s16 *)(menu + MENU_PANEL_FRAME) * 100) / MENU_PANEL_ANIMATION_FRAMES;
        if (*(s16 *)(menu + MENU_PANEL_FRAME) > MENU_PANEL_ANIMATION_FRAMES) {
            *(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) = 100;
            *(s16 *)(menu + MENU_PANEL_SLIDE) = 256;
            *(s16 *)(menu + MENU_PANEL_FRAME) = MENU_PANEL_ANIMATION_FRAMES;
            *(s16 *)(menu + MENU_PANEL_BRIGHTNESS) = 31;
            *(s16 *)(menu + MENU_PANEL_RIGHT_X) = 192;
            *(s16 *)(menu + MENU_PANEL_LEFT_X) = 0;
            *(s16 *)(menu + MENU_PANEL_EXTRA_X) = 0;
            return 1;
        }
    } else if (mode == MENU_PANEL_CLOSE) {
        *(s16 *)(menu + MENU_PANEL_FRAME) -= 1;
        *(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 100) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_SLIDE) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 256) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_BRIGHTNESS) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 10) / MENU_PANEL_ANIMATION_FRAMES + 21;
        *(s16 *)(menu + MENU_PANEL_RIGHT_X) = 232 - (*(s16 *)(menu + MENU_PANEL_FRAME) * 40) / MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_LEFT_X) = (*(s16 *)(menu + MENU_PANEL_FRAME) * 40) / MENU_PANEL_ANIMATION_FRAMES - 40;
        *(s16 *)(menu + MENU_PANEL_EXTRA_X) = 100 - (*(s16 *)(menu + MENU_PANEL_FRAME) * 100) / MENU_PANEL_ANIMATION_FRAMES;
        if (*(s16 *)(menu + MENU_PANEL_FRAME) < 0) {
            *(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) = 1;
            *(s16 *)(menu + MENU_PANEL_SLIDE) = 0;
            *(s16 *)(menu + MENU_PANEL_FRAME) = 0;
            *(s16 *)(menu + MENU_PANEL_BRIGHTNESS) = 0;
            *(s16 *)(menu + MENU_PANEL_RIGHT_X) = 0;
            *(s16 *)(menu + MENU_PANEL_LEFT_X) = 0;
            *(s16 *)(menu + MENU_PANEL_EXTRA_X) = 0;
            return 1;
        }
    } else if (mode == MENU_PANEL_SHOW) {
        *(s16 *)(menu + MENU_PANEL_SCALE_PERCENT) = 100;
        *(s16 *)(menu + MENU_PANEL_SLIDE) = 256;
        *(s16 *)(menu + MENU_PANEL_FRAME) = MENU_PANEL_ANIMATION_FRAMES;
        *(s16 *)(menu + MENU_PANEL_BRIGHTNESS) = 31;
        *(s16 *)(menu + MENU_PANEL_RIGHT_X) = 192;
        *(s16 *)(menu + MENU_PANEL_LEFT_X) = 0;
        *(s16 *)(menu + MENU_PANEL_EXTRA_X) = 0;
        return 1;
    }
    return 0;
}

