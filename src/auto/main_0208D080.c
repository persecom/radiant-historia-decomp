/* 9 functions from 0x0208D080 to 0x0208E000 (main), found by ds-decomp. */
#include "common.h"

typedef BattleUiSpriteQuad Unk10;
extern const Unk10 data_0214124c, data_02141238, data_02141080;
extern u8 *func_02021f10(s32);
extern f32 func_0201f8cc(u32),func_0201f884(s32);
extern f32 func_02020888(f32,f32),func_020201f4(f32,f32);
extern s32 func_0201ff0c(f32);

extern const Unk10 data_021412b0, data_0214129c, data_02141288, data_02141274, data_02141260;
extern u8 *data_02160204;
extern s32 func_02085158(s32);
extern const Unk10 data_02141184;
extern u8 *data_0216010c;
extern void func_0209250c(s32,s32,s32,s16,s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern const Unk10 data_021411e8;
extern const Unk10 data_021411d4;
extern const Unk10 data_021411c0;
extern const Unk10 data_021411ac;
extern const Unk10 data_02141170, data_0214115c;
extern void func_020922bc(s16,s16,s16,s32,s32,s32,s32,s32);
extern const Unk10 data_02141210;
extern const Unk10 data_021411fc;
extern const Unk10 data_02141198;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

void func_0208d84c(s16,s16,s16,s16);
void func_0208db04(s16,s32,s16,s16,s16,s16,u8,s16);
void func_0208d900(s32,s32,s32,s32);
void func_0208d080(s32 id, s16 x, s16 y, s32 mode) {
    /* Draw a party member's portrait, level, HP/MP bars, and EXP bar. */
    Unk10 portrait = data_021412b0, label = data_0214129c, hp_fill = data_02141288, mp_fill = data_02141274, exp_fill = data_02141260;
    u8 *ch = func_02021f10(id);
    u8 level;
    s16 hp, mp;
    level = ch[0x43];
    hp = *(s16 *)(ch + 0x10);
    mp = *(s16 *)(ch + 0x14);
    f32 value, ratio;
    s32 exp, total;
    portrait.x = x + 2;
    portrait.y = y + 2;
    switch (id) {
    case -1:
        break;
    case 0:
        func_020a3bbc(0x22);
        break;
    case 1:
        func_020a3bbc(0x24);
        break;
    case 2:
        func_020a3bbc(0x28);
        break;
    case 3:
        func_020a3bbc(0x25);
        break;
    case 4:
        func_020a3bbc(0x26);
        break;
    case 6:
        func_020a3bbc(0x23);
        break;
    case 7:
        func_020a3bbc(0x29);
        break;
    }
    func_021098ac(&portrait);
    label.x = x + 0x2a;
    label.y = y + 2;
    func_020a3bbc(0x2a);
    func_021098ac(&label);
    func_0208db04(0x2c, level, x + 0x45, y + 2, 6, 8, 5, 0x8f);
    label.textureX = 12;
    label.x = x + 0x2a;
    label.y = y + 11;
    func_020a3bbc(0x2a);
    func_021098ac(&label);
    func_0208db04(0x2c, hp, x + 0x45, y + 11, 6, 8, 5, 0x8f);
    value = func_0201f8cc(*(u16 *)(ch + 0x10));
    ratio = func_02020888(value, func_0201f884(*(u16 *)(ch + 0x12) + *(s16 *)(ch + 0x24)));
    func_0208d84c(x + 0x2a, y + 0x13, 0x22, 0x8f);
    hp_fill.x = x + 0x2b;
    hp_fill.y = y + 0x14;
    hp_fill.width = func_0201ff0c(func_020201f4(func_0201f884(hp_fill.width), ratio));
    func_020a3bbc(0x2b);
    func_021098ac(&hp_fill);
    label.textureY = 8;
    label.textureX = 0;
    label.x = x + 0x2a;
    label.y = y + 0x18;
    func_020a3bbc(0x2a);
    func_021098ac(&label);
    func_0208db04(0x2c, mp, x + 0x45, y + 0x18, 6, 8, 5, 0x8f);
    value = func_0201f8cc(*(u16 *)(ch + 0x14));
    ratio = func_02020888(value, func_0201f884(*(u16 *)(ch + 0x16) + *(s16 *)(ch + 0x26)));
    func_0208d84c(x + 0x2a, y + 0x20, 0x22, 0x8f);
    if (ratio > 0.0f) {
        mp_fill.x = x + 0x2b;
        mp_fill.y = y + 0x21;
        mp_fill.width = func_0201ff0c(func_020201f4(func_0201f884(mp_fill.width), ratio));
        func_020a3bbc(0x2b);
        func_021098ac(&mp_fill);
    }
    if (mode == 1)
        return;
    if (data_02160204[0x11c] == 1)
        func_0208d900((s16)(x + 0x2a), (s16)(y + 0x25), 0x8f, *(u16 *)(ch + 0x34));
    label.textureX = 12;
    label.textureY = 9;
    label.x = x + 2;
    label.y = y + 0x2b;
    label.width = 17;
    label.textureWidth = 17;
    label.height = 7;
    label.textureHeight = 7;
    func_020a3bbc(0x2a);
    func_021098ac(&label);
    func_0208d84c(x + 0x14, y + 0x2d, 0x39, 0x8f);
    exp = *(s32 *)(ch + 4) - *(s32 *)(data_0216010c + 0x53d4 + (ch[0x43] - 1) * 4);
    total = func_02085158(id);
    level = ch[0x43];
    value = func_0201f884(exp);
    ratio = func_02020888(value, func_0201f884(total - *(s32 *)(data_0216010c + 0x53d4 + (level - 1) * 4)));
    if (level == 99)
        ratio = 1.0f;
    if (ratio > 0.0f) {
        exp_fill.x = x + 0x15;
        exp_fill.y = y + 0x2e;
        exp_fill.width = func_0201ff0c(func_020201f4(func_0201f884(exp_fill.width), ratio));
        func_020a3bbc(0x2b);
        func_021098ac(&exp_fill);
    }
}

/* Draw HP and MP values and bars for the selected party member. */
void func_0208d5c0(s32 partyMemberId,s16 x,s16 y,s16 z) {
Unk10 label=data_0214124c;
Unk10 hpFill=data_02141238;
Unk10 mpFill=data_02141080;
u8 *partyMember=func_02021f10(partyMemberId);
s16 mp,hp;
hp=*(s16 *)(partyMember+0x10);
mp=*(s16 *)(partyMember+0x14);
f32 value,ratio;
label.textureX=12;label.x=x+0x36;label.y=y;label.z=z;
func_020a3bbc(0x2a);func_021098ac(&label);
func_0208db04(0x2c,hp,x+0x51,y,6,8,5,z);
value=func_0201f8cc(*(u16 *)(partyMember+0x10));
ratio=func_02020888(value,func_0201f884(*(u16 *)(partyMember+0x12)+*(s16 *)(partyMember+0x24)));
func_0208d84c(x+0x36,y+8,0x22,z);
hpFill.x=x+0x37;hpFill.y=y+9;
hpFill.width=func_0201ff0c(func_020201f4(func_0201f884(hpFill.width),ratio));
hpFill.z=z+1;func_020a3bbc(0x2b);func_021098ac(&hpFill);
label.textureY=8;label.textureX=0;label.x=x+0x5a;label.y=y;
func_020a3bbc(0x2a);func_021098ac(&label);
func_0208db04(0x2c,mp,x+0x75,y,6,8,5,z);
value=func_0201f8cc(*(u16 *)(partyMember+0x14));
ratio=func_02020888(value,func_0201f884(*(u16 *)(partyMember+0x16)+*(s16 *)(partyMember+0x26)));
func_0208d84c(x+0x5a,y+8,0x22,z);
if(ratio>0.0f){
mpFill.x=x+0x5b;mpFill.y=y+9;
mpFill.width=func_0201ff0c(func_020201f4(func_0201f884(mpFill.width),ratio));
mpFill.z=z+1;func_020a3bbc(0x2b);func_021098ac(&mpFill);
}
}

/* Draw the outer and inset strips of a party status bar background. */
void func_0208d84c(s16 x, s16 y, s16 width, s16 depth) {
    BattleUiSpriteQuad outerStrip = data_02141210;
    BattleUiSpriteQuad insetStrip = data_021411fc;
    func_020a3bbc(0x2a);
    outerStrip.x = x;
    outerStrip.y = y;
    outerStrip.width = width;
    outerStrip.z = depth;
    func_021098ac(&outerStrip);
    insetStrip.x = x + 1;
    insetStrip.y = y;
    insetStrip.width = width - 2;
    insetStrip.z = depth + 1;
    func_021098ac(&insetStrip);
}

void func_0208d900(s32 x, s32 y, s32 z, s32 experiencePercent) {
    /* Draw the EXP gauge frame and its eleven empty or filled segments. */
    BattleUiSpriteQuad frame = data_021411e8;
    BattleUiSpriteQuad emptySegment = data_021411d4;
    BattleUiSpriteQuad filledSegment = data_021411c0;
    s16 segmentIndex;
    s32 firstSegmentX;
    s32 filledSegmentCount;
    s32 segmentY;
    s32 emptySegmentZ;
    s32 filledSegmentZ;

    func_020a3bbc(42);
    frame.x = x;
    frame.y = y;
    frame.z = z;
    func_021098ac(&frame);

    firstSegmentX = x + 1;
    segmentY = y + 1;
    emptySegmentZ = z + 1;
    filledSegmentZ = z + 2;
    filledSegmentCount = (experiencePercent % 100) / 9;
    for (segmentIndex = 0; segmentIndex < 11; segmentIndex++) {
        func_020a3bbc(42);
        emptySegment.x = firstSegmentX + segmentIndex * 3;
        emptySegment.y = segmentY;
        emptySegment.z = emptySegmentZ;
        func_021098ac(&emptySegment);
        if (experiencePercent == 100) {
            func_020a3bbc(43);
            filledSegment.x = firstSegmentX + segmentIndex * 3;
            filledSegment.y = segmentY;
            filledSegment.z = filledSegmentZ;
            func_021098ac(&filledSegment);
        } else if (segmentIndex < filledSegmentCount) {
            func_020a3bbc(43);
            filledSegment.x = firstSegmentX + segmentIndex * 3;
            filledSegment.y = segmentY;
            filledSegment.z = filledSegmentZ;
            func_021098ac(&filledSegment);
        }
    }
}

/* Draw one frame from a horizontal sprite strip at the requested position and size. */
void func_0208da7c(s16 textureId, s32 frameIndex, s16 x, s16 y, s16 width, s16 height, s16 depth) {
    BattleUiSpriteQuad quad;
    s32 textureX;
    quad = data_021411ac;
    func_020a3bbc(textureId);
    textureX = width * frameIndex;
    quad.textureX = textureX;
    quad.textureY = 0;
    quad.width = width;
    quad.textureWidth = width;
    quad.height = height;
    quad.textureHeight = height;
    quad.x = x;
    quad.y = y;
    quad.z = depth;
    func_021098ac(&quad);
}

/* Draw a nonnegative decimal number right-aligned at x using fixed-width digit sprites. */
void func_0208db04(s16 textureId, s32 value, s16 x, s16 y, s16 digitWidth, s16 digitHeight, u8 spacing, s16 depth) {
    s32 powerOfTen = 1;
    u8 digitIndex = 0;
    s32 finished = 0;

    if (value < 0) {
        value = 0;
    }

    func_0208da7c(textureId, (u8)(value % 10), x, y, digitWidth, digitHeight, depth);

    do {
        s32 roundedValue;
        powerOfTen *= 10;
        roundedValue = value - (value % powerOfTen);
        digitIndex++;
        if (powerOfTen > value) {
            finished = 1;
        } else {
            s32 remainingDigits = roundedValue / powerOfTen;
            func_0208da7c(textureId, (u8)(remainingDigits % 10), x - spacing * digitIndex, y, digitWidth, digitHeight, depth);
        }
    } while (finished != 1);
}

void func_0208dc14(s16 categoryId, s16 x, s16 y, s16 depth, s32 selected) {
    /* Draw a menu category icon using its normal or selected atlas. */
    BattleUiSpriteQuad icon;
    icon = data_02141198;
    if (selected == 1) {
        func_020a3bbc(MENU_CATEGORY_ICON_SELECTED_TEXTURE);
    } else {
        func_020a3bbc(MENU_CATEGORY_ICON_TEXTURE);
    }
    icon.textureX = (categoryId % MENU_CATEGORY_ICON_COLUMNS) * MENU_CATEGORY_ICON_WIDTH;
    icon.textureY = (categoryId / MENU_CATEGORY_ICON_COLUMNS) * MENU_CATEGORY_ICON_HEIGHT;
    icon.x = x;
    icon.y = y;
    icon.z = depth;
    func_021098ac(&icon);
}

void func_0208dcc8(s16 x, s16 y, s16 height, s32 unused, u8 scrollIndex) {
    /* Draw the scrollbar thumb and both arrows, preserving the thumb position for input. */
    BattleUiSpriteQuad arrow = data_02141184;
    u8 *menu = data_0216010c;
    s16 fraction = (height * 100) / (*(s16 *)(menu + MENU_SCROLL_ITEM_COUNT) - 1) * scrollIndex;
    s32 thumbY;
    if (*(s16 *)(menu + MENU_SCROLL_THUMB_FLAGS) & MENU_SCROLL_PRESSED) {
        thumbY = y + 15 + fraction / 100;
        func_0209250c(MENU_SCROLL_THUMB_PRESSED_TEXTURE, 1, x, (s16)thumbY, 14, menu[MENU_SCROLL_THUMB_HEIGHT], 14, 16, 4, 4, 4, 4, 177);
    } else {
        thumbY = y + 15 + fraction / 100;
        func_0209250c(MENU_SCROLL_THUMB_TEXTURE, 1, x, (s16)thumbY, 14, menu[MENU_SCROLL_THUMB_HEIGHT], 14, 16, 4, 4, 4, 4, 177);
    }
    *(s16 *)(data_0216010c + MENU_SCROLL_THUMB_Y) = thumbY;
    if (*(s16 *)(data_0216010c + MENU_SCROLL_UP_FLAGS) & MENU_SCROLL_PRESSED) func_020a3bbc(MENU_SCROLL_ARROW_PRESSED_TEXTURE);
    else func_020a3bbc(MENU_SCROLL_ARROW_TEXTURE);
    arrow.textureX = 0; arrow.textureY = 16; arrow.x = x; arrow.y = y;
    func_021098ac(&arrow);
    if (*(s16 *)(data_0216010c + MENU_SCROLL_DOWN_FLAGS) & MENU_SCROLL_PRESSED) func_020a3bbc(MENU_SCROLL_ARROW_PRESSED_TEXTURE);
    else func_020a3bbc(MENU_SCROLL_ARROW_TEXTURE);
    arrow.textureX = 16; arrow.textureY = 16; arrow.x = x; arrow.y = y + height + 18;
    func_021098ac(&arrow);
}

/* Draw a button prompt's icon, label, and background using the selected texture bank. */
void func_0208dea4(u32 labelId,s32 iconMode,s16 x,s16 y,s16 z,u8 textureBank) {
 BattleUiSpriteQuad icon=data_02141170;
 BattleUiSpriteQuad label=data_0214115c;
 func_020a3bbc(textureBank+UI_PROMPT_ICON_TEXTURE);
 switch(iconMode) {
 case 1:icon.textureX=UI_PROMPT_ICON_COLUMN_WIDTH;break;
 case 2:icon.textureY=UI_PROMPT_LABEL_HEIGHT;break;
 case 3:icon.textureX=UI_PROMPT_ICON_COLUMN_WIDTH;icon.textureY=UI_PROMPT_LABEL_HEIGHT;break;
 }
 icon.x=x+3; icon.y=y+2; icon.z=z+1;
 func_021098ac(&icon);
 func_020a3bbc(textureBank+UI_PROMPT_LABEL_TEXTURE);
 if(labelId>=UI_PROMPT_LABELS_PER_COLUMN) {
  label.textureX=UI_PROMPT_LABEL_COLUMN_WIDTH;
  label.textureY=(labelId-UI_PROMPT_LABELS_PER_COLUMN)*UI_PROMPT_LABEL_HEIGHT;
 } else {
  label.textureY=labelId*UI_PROMPT_LABEL_HEIGHT;
 }
 label.x=x+16;label.y=y+2;label.z=z+1;
 func_021098ac(&label);
 func_020922bc(textureBank+UI_PROMPT_FRAME_TEXTURE,x,y,0x34,0x10,0x20,0x10,0x8e);
}

