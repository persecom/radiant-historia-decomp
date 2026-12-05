/* 5 functions from 0x020A1234 to 0x020A18F8 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_021600ac;
extern u8 *data_02160204;
extern void func_0209f3a0(int);
extern void func_020a25c8(void);
extern void func_020f1dfc(int,int);
extern void func_0209ed00(void);
extern void func_020ec98c(int);
extern void func_02046448(void);

extern u8 *data_021600b0;
extern void func_020a1750(u32 arg0);

typedef UiButtonQuad UnkSprite_020A1564;

extern const UnkSprite_020A1564 data_02142c54;
extern const UnkSprite_020A1564 data_02142cf4;
extern void func_020a3bbc(s32);
extern void func_021098ac(UnkSprite_020A1564 *);

void func_020a1234(s32 buttonIndex,s32 hiddenX,s32 visibleX,s32 y) {
/* Animate a menu button horizontally and draw its frame, icon, and label with highlight textures. */
UiButtonQuad quad=data_02142cf4;
u8 *menu=data_021600b0;
s16 x;
*(s8*)(menu+UI_BUTTON_FLAGS+buttonIndex*UI_BUTTON_STRIDE)&=~UI_BUTTON_SLIDE_COMPLETE;
x=hiddenX+(visibleX-hiddenX)* *(s16*)(menu+UI_BUTTON_FRAME+buttonIndex*UI_BUTTON_STRIDE)/UI_BUTTON_SLIDE_FRAMES;
if(*(s32*)(menu+UI_BUTTON_DIRECTION+buttonIndex*UI_BUTTON_STRIDE)==1) {
if(*(s16*)(menu+UI_BUTTON_FRAME+buttonIndex*UI_BUTTON_STRIDE)<UI_BUTTON_SLIDE_FRAMES) ++*(s16*)(menu+UI_BUTTON_FRAME+buttonIndex*UI_BUTTON_STRIDE);
else *(s8*)(menu+UI_BUTTON_FLAGS+buttonIndex*UI_BUTTON_STRIDE)|=UI_BUTTON_SLIDE_COMPLETE;
} else if(*(s32*)(menu+UI_BUTTON_DIRECTION+buttonIndex*UI_BUTTON_STRIDE)==0) {
if(*(s16*)(menu+UI_BUTTON_FRAME+buttonIndex*UI_BUTTON_STRIDE)>0) --*(s16*)(menu+UI_BUTTON_FRAME+buttonIndex*UI_BUTTON_STRIDE);
}
s8 *flags=(s8*)(menu+UI_BUTTON_FLAGS);
if((flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE))func_020a3bbc(24);else func_020a3bbc(23);
quad.textureX=0;quad.textureY=0;quad.textureWidth=4;quad.textureHeight=16;quad.x=x;quad.y=y;quad.z=115;quad.width=4;quad.height=16;
func_021098ac(&quad);
if((flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE))func_020a3bbc(24);else func_020a3bbc(23);
quad.textureX=4;quad.textureY=0;quad.textureWidth=41;quad.textureHeight=16;quad.x=x+4;quad.y=y;quad.z=115;quad.width=73;quad.height=16;
func_021098ac(&quad);
if((flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE))func_020a3bbc(24);else func_020a3bbc(23);
quad.textureX=46;quad.textureY=0;quad.textureWidth=6;quad.textureHeight=16;quad.x=x+77;quad.y=y;quad.z=115;quad.width=6;quad.height=16;
func_021098ac(&quad);
if((flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE))func_020a3bbc(26);else func_020a3bbc(25);
if(buttonIndex==0){quad.textureY=0;quad.textureX=0;}else if(buttonIndex==1){quad.textureX=12;quad.textureY=11;}
quad.textureWidth=12;quad.textureHeight=11;quad.x=x+2;s32 contentY=y+2;quad.y=contentY;quad.z=116;quad.width=12;quad.height=11;
func_021098ac(&quad);
if((flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHTED)||(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE))func_020a3bbc(28);else func_020a3bbc(27);
if(buttonIndex==0){quad.textureX=58;quad.textureWidth=57;quad.x=x+20;quad.width=57;}
else if(buttonIndex==1){quad.textureX=8;quad.textureWidth=45;quad.x=x+18;quad.width=45;}
quad.textureY=12;quad.textureHeight=12;quad.y=contentY;quad.z=116;quad.height=12;
func_021098ac(&quad);
if(flags[buttonIndex*UI_BUTTON_STRIDE]&UI_BUTTON_HIGHLIGHT_PULSE)flags[buttonIndex*UI_BUTTON_STRIDE]&=~UI_BUTTON_HIGHLIGHT_PULSE;
}

/* Draw enabled left and right menu buttons, consuming their highlight pulses. */
void func_020a1564(s32 showRight, s32 showLeft) {
    UiButtonQuad quad = data_02142c54;
    s8 *menu = (s8 *)data_021600b0;

    if (showLeft == 1) {
        s8 flags = menu[UI_SIDE_LEFT_FLAGS];
        if ((flags & UI_BUTTON_HIGHLIGHTED) || (flags & UI_BUTTON_HIGHLIGHT_PULSE)) {
            if (flags & UI_BUTTON_HIGHLIGHT_PULSE) {
                menu[UI_SIDE_LEFT_FLAGS] &= ~UI_BUTTON_HIGHLIGHT_PULSE;
            }
            func_020a3bbc(UI_SIDE_TEXTURE_HIGHLIGHT);
        } else {
            func_020a3bbc(UI_SIDE_TEXTURE_NORMAL);
        }
        quad.textureY = 0;
        quad.textureX = 0;
        quad.textureWidth = 0x10;
        quad.textureHeight = 0xe;
        quad.x = 0xa;
        quad.y = 0x50;
        quad.width = 0x10;
        quad.height = 0xe;
        func_021098ac(&quad);
        func_020a3bbc(UI_SIDE_TEXTURE_ARROW);
        quad.textureY = 0;
        quad.textureX = 0;
        quad.textureWidth = 8;
        quad.textureHeight = 0xc;
        quad.x = 0;
        quad.y = 0x51;
        quad.width = 8;
        quad.height = 0xc;
        func_021098ac(&quad);
    }

    if (showRight == 1) {
        s8 flags = menu[UI_SIDE_RIGHT_FLAGS];
        if ((flags & UI_BUTTON_HIGHLIGHTED) || (flags & UI_BUTTON_HIGHLIGHT_PULSE)) {
            if (flags & UI_BUTTON_HIGHLIGHT_PULSE) {
                menu[UI_SIDE_RIGHT_FLAGS] &= ~UI_BUTTON_HIGHLIGHT_PULSE;
            }
            func_020a3bbc(UI_SIDE_TEXTURE_HIGHLIGHT);
        } else {
            func_020a3bbc(UI_SIDE_TEXTURE_NORMAL);
        }
        quad.textureX = 0x10;
        quad.textureY = 0;
        quad.textureWidth = 0x10;
        quad.textureHeight = 0xe;
        quad.x = 0xe7;
        quad.y = 0x50;
        quad.width = 0x10;
        quad.height = 0xe;
        func_021098ac(&quad);
        func_020a3bbc(UI_SIDE_TEXTURE_ARROW);
        quad.textureX = 8;
        quad.textureY = 0;
        quad.textureWidth = 8;
        quad.textureHeight = 0xc;
        quad.x = 0xf9;
        quad.y = 0x51;
        quad.width = 8;
        quad.height = 0xc;
        func_021098ac(&quad);
    }
}

u32 func_020a1734(u32 arg0) {
    return (arg0 >= 1 && arg0 <= 8) ? 1 : 0;
}

void func_020a1750(u32 state) {
    /* Apply menu state entry actions, including panel animation and scene visibility. */
    u8 *menu = data_021600b0;
    switch (state) {
    case 0: *(u16 *)(menu + MENU_TRANSITION_FLAGS) = 0; break;
    case 2:
        *(u16 *)(menu + MENU_TRANSITION_COUNTER_0) = 0; *(u16 *)(menu + MENU_TRANSITION_COUNTER_1) = 0; *(u16 *)(menu + MENU_TRANSITION_COUNTER_2) = 0;
        *(u16 *)(menu + MENU_TRANSITION_COUNTER_3) = 0; *(u16 *)(menu + MENU_TRANSITION_COUNTER_4) = 0; *(u16 *)(menu + MENU_TRANSITION_COUNTER_5) = 0;
        *(u16 *)(menu + MENU_TRANSITION_FLAGS) |= 1;
        func_0209f3a0(MENU_PANEL_OPEN);
        *(int *)(data_021600ac + 0x10) = 11; break;
    case 3: {
        s32 entryIndex;
        menu[0x1bc] = 2;
        entryIndex = *(s16 *)(menu + MENU_GRID_ROW) * MENU_GRID_COLUMNS + *(s16 *)(menu + MENU_GRID_COLUMN);
        *(s16 *)(menu + MENU_ENTRY_FLAGS + entryIndex * MENU_ENTRY_STRIDE) &= ~0x100;
        state = 4; break;
    }
    case 5: {
        u8 savedSceneMode;
        func_020a25c8();
        func_020f1dfc(0x3e5, 1);
        *(u16 *)(menu + MENU_TRANSITION_FLAGS) = (*(u16 *)(menu + MENU_TRANSITION_FLAGS) | 1) & 0xfffd;
        func_0209ed00();
        func_0209f3a0(MENU_PANEL_CLOSE);
        func_020ec98c(0);
        savedSceneMode = data_02160204[0xd6];
        data_02160204[0xd6] = 19;
        func_02046448();
        data_02160204[0xd6] = savedSceneMode; break;
    }
    case 4:
        func_020f1dfc(0x3e5, 0);
        func_020ec98c(1);
        *(u16 *)(menu + MENU_TRANSITION_FLAGS) = (*(u16 *)(menu + MENU_TRANSITION_FLAGS) | 2) & 0xfffe;
        menu[0x1bc] = 0; menu[0x1c4] = 0; break;
    }
    *(u16 *)(menu + MENU_TRANSITION_STATE) = state;
}

/* Schedule a menu state change after the transition delay. */
void func_020a18c8(u16 nextState) {
    u8 *menu = data_021600b0;
    func_020a1750(MENU_DELAYED_TRANSITION_STATE);
    *(u16 *)(menu + MENU_DELAYED_FRAME_COUNT) = 0;
    *(u16 *)(menu + MENU_DELAYED_NEXT_STATE) = nextState;
}

