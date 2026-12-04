/* 10 functions from 0x0208C250 to 0x0208D080 (main), found by ds-decomp. */
#include "common.h"

typedef UiTexturedQuadWords Unk14;
extern const Unk14 data_02141328, data_02141314;
extern const Unk14 data_021410d0, data_021412d8, data_021412c4;

extern const Unk14 data_02140db0;
extern const Unk14 data_021413c8,data_021413b4,data_021413a0,data_0214138c;
extern const Unk14 data_02140d9c, data_02140d60;
typedef UiPairedQuadTemplates Unk24;
extern const Unk24 data_02140e64;
extern s8 *data_021600b0;
extern const Unk14 data_02141300;
extern const Unk14 data_02141378;
extern u8 *data_0216010c;
extern u8 *data_02160200;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);
extern void func_02092814(s32, s32, s32, s32, s32, s32, s32);
extern void func_020895a0(s32, s32, s32, s32, s32, s32, s32, s32, s32);

extern void func_020a8810(void *, s32);
extern void func_020896f4(s32, s32, s32, s32, s32, s32, s32);
extern void func_020a994c(void *);
/* Draw entry-menu side buttons and arrows, clearing one-frame highlight pulses. */
void func_0208c250(s32 showRight, s32 showLeft) {
UiTexturedQuadWords quad = data_02140db0;
s8 *menu = (s8 *)data_021600b0;
if (showLeft == 1) {
s8 flags = menu[UI_SIDE_LEFT_FLAGS];
if ((flags & UI_BUTTON_HIGHLIGHTED) || (flags & UI_BUTTON_HIGHLIGHT_PULSE)) {
if (flags & UI_BUTTON_HIGHLIGHT_PULSE) menu[UI_SIDE_LEFT_FLAGS] &= ~UI_BUTTON_HIGHLIGHT_PULSE;
func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_HIGHLIGHT);
} else {func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_NORMAL);}
quad.data[UI_QUAD_SOURCE_Y]=0;
quad.data[UI_QUAD_SOURCE_X]=0;
quad.data[UI_QUAD_WIDTH]=16;
quad.data[UI_QUAD_HEIGHT]=14;
quad.data[UI_QUAD_X]=10;
quad.data[UI_QUAD_Y]=80;
quad.data[UI_QUAD_TEXTURE_WIDTH]=16;
quad.data[UI_QUAD_TEXTURE_HEIGHT]=14;
func_021098ac(&quad);
func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_ARROW);
quad.data[UI_QUAD_SOURCE_Y]=0;
quad.data[UI_QUAD_SOURCE_X]=0;
quad.data[UI_QUAD_WIDTH]=8;
quad.data[UI_QUAD_HEIGHT]=12;
quad.data[UI_QUAD_X]=0;
quad.data[UI_QUAD_Y]=81;
quad.data[UI_QUAD_TEXTURE_WIDTH]=8;
quad.data[UI_QUAD_TEXTURE_HEIGHT]=12;
func_021098ac(&quad);
}
if (showRight == 1) {
s8 flags = menu[UI_SIDE_RIGHT_FLAGS];
if ((flags & UI_BUTTON_HIGHLIGHTED) || (flags & UI_BUTTON_HIGHLIGHT_PULSE)) {
if (flags & UI_BUTTON_HIGHLIGHT_PULSE) menu[UI_SIDE_RIGHT_FLAGS] &= ~UI_BUTTON_HIGHLIGHT_PULSE;
func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_HIGHLIGHT);
} else {func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_NORMAL);}
quad.data[UI_QUAD_SOURCE_X]=16;
quad.data[UI_QUAD_SOURCE_Y]=0;
quad.data[UI_QUAD_WIDTH]=16;
quad.data[UI_QUAD_HEIGHT]=14;
quad.data[UI_QUAD_X]=231;
quad.data[UI_QUAD_Y]=80;
quad.data[UI_QUAD_TEXTURE_WIDTH]=16;
quad.data[UI_QUAD_TEXTURE_HEIGHT]=14;
func_021098ac(&quad);
func_020a3bbc(UI_ENTRY_SIDE_TEXTURE_ARROW);
quad.data[UI_QUAD_SOURCE_X]=8;
quad.data[UI_QUAD_SOURCE_Y]=0;
quad.data[UI_QUAD_WIDTH]=8;
quad.data[UI_QUAD_HEIGHT]=12;
quad.data[UI_QUAD_X]=249;
quad.data[UI_QUAD_Y]=81;
quad.data[UI_QUAD_TEXTURE_WIDTH]=8;
quad.data[UI_QUAD_TEXTURE_HEIGHT]=12;
func_021098ac(&quad);
}
}

void func_0208c420(s32 x,s32 y) {
    /* Draw the selected entry's banner, mirrored decoration, and optional kind-8 badge. */
UiTexturedQuadWords quad=data_02140d9c;
s8 *menu=data_021600b0;
if(!(*(s16 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_FLAGS)&MENU_ENTRY_SHOW_BANNER))return;
REG_G3_POLYGON_ATTR=0x1f00c0;
func_020a3bbc(17);
quad.data[UI_QUAD_SOURCE_X]=0;quad.data[UI_QUAD_SOURCE_Y]=0;quad.data[UI_QUAD_WIDTH]=128;quad.data[UI_QUAD_HEIGHT]=18;quad.data[UI_QUAD_X]=64;quad.data[UI_QUAD_Y]=8;quad.data[UI_QUAD_TEXTURE_WIDTH]=128;quad.data[UI_QUAD_TEXTURE_HEIGHT]=18;
func_021098ac(&quad);
REG_G3_POLYGON_ATTR=0x1f00c0;
switch(*(s8 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_KIND)) {
case 1:func_020a3bbc(28);break;
case 2:func_020a3bbc(28);break;
case 3:func_020a3bbc(29);break;
case 4:func_020a3bbc(27);break;
case 5:func_020a3bbc(26);break;
case 6:func_020a3bbc(28);break;
case 7:func_020a3bbc(28);break;
case 8:func_020a3bbc(26);break;
}
{
UiPairedQuadTemplates pairTemplates=data_02140e64;
u16 pieceIndex;
for(pieceIndex=0;pieceIndex<2;pieceIndex++) {
u16 templateOffset=pieceIndex*UI_QUAD_BODY_WORDS;
quad.data[UI_QUAD_SOURCE_X]=pairTemplates.data[templateOffset];quad.data[UI_QUAD_SOURCE_Y]=pairTemplates.data[templateOffset+1];
quad.data[UI_QUAD_WIDTH]=pairTemplates.data[templateOffset+2];quad.data[UI_QUAD_HEIGHT]=pairTemplates.data[templateOffset+3];
quad.data[UI_QUAD_X]=x+pairTemplates.data[templateOffset+4];quad.data[UI_QUAD_Y]=y+pairTemplates.data[templateOffset+5];
quad.data[UI_QUAD_Z]=pairTemplates.data[templateOffset+6];quad.data[UI_QUAD_TEXTURE_WIDTH]=pairTemplates.data[templateOffset+7];quad.data[UI_QUAD_TEXTURE_HEIGHT]=pairTemplates.data[templateOffset+8];
func_021098ac(&quad);
}
}
{
UiTexturedQuadWords extraBadge=data_02140d60;
if((*(s16 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_FLAGS)&MENU_ENTRY_SHOW_EXTRA) && *(s8 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_KIND)==8) {
func_020a3bbc(21);func_021098ac(&extraBadge);
}
}
}

void func_0208c680(s32 headingText, s32 subheadingText, s32 bodyText, s32 extraLineCount, u16 extraText) {
    /* Render two headings and a description, positioning an optional extra block by its line count. */
    func_020a8810(*(void **)(data_0216010c + ENTRY_DETAIL_HEADING_OBJECT), ENTRY_DETAIL_PALETTE);
    func_020896f4(ENTRY_DETAIL_HEADING_SLOT, ENTRY_DETAIL_CENTER_X, ENTRY_DETAIL_HEADING_Y, ENTRY_DETAIL_HEADING_Z, ENTRY_DETAIL_HEADING_FONT, headingText, ENTRY_DETAIL_CENTER_ALIGN);
    func_020a8810(*(void **)(data_0216010c + ENTRY_DETAIL_SUBHEADING_OBJECT), ENTRY_DETAIL_PALETTE);
    func_020896f4(ENTRY_DETAIL_SUBHEADING_SLOT, ENTRY_DETAIL_CENTER_X, ENTRY_DETAIL_SUBHEADING_Y, ENTRY_DETAIL_HEADING_Z, ENTRY_DETAIL_SUBHEADING_FONT, subheadingText, ENTRY_DETAIL_CENTER_ALIGN);
    func_020896f4(ENTRY_DETAIL_BODY_SLOT, ENTRY_DETAIL_BODY_X, ENTRY_DETAIL_BODY_Y, ENTRY_DETAIL_BODY_Z, ENTRY_DETAIL_BODY_FONT, bodyText, ENTRY_DETAIL_WRAP_ALIGN);
    if (extraText != 0) {
        func_020896f4(ENTRY_DETAIL_EXTRA_SLOT, ENTRY_DETAIL_BODY_X, ENTRY_DETAIL_EXTRA_BOTTOM - extraLineCount * ENTRY_DETAIL_LINE_HEIGHT, ENTRY_DETAIL_BODY_Z, ENTRY_DETAIL_BODY_FONT, extraText, ENTRY_DETAIL_WRAP_ALIGN);
    } else {
        func_020a994c(data_0216010c + ENTRY_DETAIL_EXTRA_TEXT);
    }
}

extern char data_02148734[];
extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *, s32);
extern s32 func_02109444(void *);
extern void func_021093b0(void *);
/* Read the eleventh character-setup column for a level and accumulate preceding rows. */
void func_0208c788(s32 characterId, s32 level, s32 *levelValue, s32 *previousTotal) {
    char path[0x20];
    void *csv;
    u16 rowIndex;
    s32 targetRow;
    func_02005e80(path, data_02148734, characterId);
    csv = func_021092d8(path);
    if (csv == NULL) return;
    targetRow = level - 1;
    for (rowIndex = 0; rowIndex <= targetRow; rowIndex++) {
        s32 value;
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        func_02092994(csv, 0);
        value = func_02092994(csv, 0);
        if (rowIndex < targetRow) {
            *previousTotal += value;
        }
        if (rowIndex == targetRow) {
            *levelValue = value;
        }
        if (func_02109444(csv) == 0) break;
    }
    if (csv != NULL) {
        func_021093b0(csv);
    }
}

void func_0208c8b8(s32 iconIndex) {
    /* Draw the framed icon panel and select its label and icon from texture strips. */
UiTexturedQuadWords leftPiece=data_021413c8,rightPiece=data_021413b4,label=data_021413a0,iconFrame=data_0214138c;
REG_G3_POLYGON_ATTR=0x1f00c0;
func_020a3bbc(2);func_021098ac(&leftPiece);
rightPiece.data[UI_QUAD_X]=(s16)leftPiece.data[UI_QUAD_X]+8;func_021098ac(&rightPiece);
label.data[UI_QUAD_SOURCE_Y]=iconIndex*13;
if(iconIndex==2)label.data[UI_QUAD_SOURCE_Y]=(iconIndex+1)*13;
if(iconIndex==3)label.data[UI_QUAD_SOURCE_Y]=(iconIndex-1)*13;
if(iconIndex==5)label.data[UI_QUAD_SOURCE_Y]=(iconIndex+1)*13;
func_020a3bbc(3);func_021098ac(&label);
leftPiece.data[UI_QUAD_HEIGHT]=leftPiece.data[UI_QUAD_TEXTURE_HEIGHT]=8;
leftPiece.data[UI_QUAD_X]=52;leftPiece.data[UI_QUAD_Y]=29;
func_020a3bbc(4);func_021098ac(&leftPiece);
rightPiece.data[UI_QUAD_X]=(s16)leftPiece.data[UI_QUAD_X]+8;rightPiece.data[UI_QUAD_Y]=29;
rightPiece.data[UI_QUAD_HEIGHT]=rightPiece.data[UI_QUAD_TEXTURE_HEIGHT]=8;
func_021098ac(&rightPiece);
func_020a3bbc(5);
leftPiece.data[UI_QUAD_SOURCE_X]=0;leftPiece.data[UI_QUAD_SOURCE_Y]=0;
leftPiece.data[UI_QUAD_WIDTH]=leftPiece.data[UI_QUAD_TEXTURE_WIDTH]=16;
leftPiece.data[UI_QUAD_HEIGHT]=leftPiece.data[UI_QUAD_TEXTURE_HEIGHT]=14;leftPiece.data[UI_QUAD_X]=75;leftPiece.data[UI_QUAD_Y]=34;
func_021098ac(&leftPiece);
rightPiece.data[UI_QUAD_SOURCE_X]=10;rightPiece.data[UI_QUAD_SOURCE_Y]=0;rightPiece.data[UI_QUAD_WIDTH]=6;rightPiece.data[UI_QUAD_HEIGHT]=rightPiece.data[UI_QUAD_TEXTURE_HEIGHT]=14;rightPiece.data[UI_QUAD_X]=91;rightPiece.data[UI_QUAD_Y]=34;rightPiece.data[UI_QUAD_TEXTURE_WIDTH]=200;
func_021098ac(&rightPiece);
func_020a3bbc(9);func_021098ac(&iconFrame);
func_020a3bbc(iconIndex+10);
rightPiece.data[UI_QUAD_X]=5;rightPiece.data[UI_QUAD_Y]=4;rightPiece.data[UI_QUAD_SOURCE_X]=0;rightPiece.data[UI_QUAD_SOURCE_Y]=0;
rightPiece.data[UI_QUAD_WIDTH]=rightPiece.data[UI_QUAD_TEXTURE_WIDTH]=32;rightPiece.data[UI_QUAD_HEIGHT]=rightPiece.data[UI_QUAD_TEXTURE_HEIGHT]=32;rightPiece.data[UI_QUAD_Z]=144;
func_021098ac(&rightPiece);
}

void func_0208cb1c(void) {
    /* Draw the menu description panel, its current message, and its marker quad. */
    UiTexturedQuadWords markerQuad = data_02141378;
    func_02092814(6, 0, 0, 0x38, 0xef, 0x2d, 0x8d);
    func_020895a0(0xa, 0x15000, 0x3a000, 0x14, 6, *(u8 *)(data_02160200 + 0x16c), 0, 0, 0);
    func_020a3bbc(0x50);
    func_021098ac(&markerQuad);
}

extern const Unk14 data_02141364;
extern const Unk14 data_02141350;
extern const Unk14 data_0214133c;
extern void func_0209250c(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_0208cbcc(void) {
    /* Draw the menu's three-piece horizontal strip and the framed panel below it. */
    UiTexturedQuadWords leftCap = data_02141364;
    UiTexturedQuadWords centerStrip = data_02141350;
    UiTexturedQuadWords rightCap = data_0214133c;
    func_020a3bbc(7);
    func_021098ac(&leftCap);
    func_021098ac(&centerStrip);
    func_021098ac(&rightCap);
    func_0209250c(0x10, 0, 9, 0x94, 0xee, 0x23, 8, 8, 4, 2, 4, 2, 0xb1);
}

/* Draw a main-menu button, its label and icon, highlighting the selected grid slot. */
void func_0208ccc4(u32 buttonId, s16 x, s16 y) {
 UiTexturedQuadWords labelQuad=data_02141328;
 UiTexturedQuadWords iconQuad=data_02141314;
 u8 *menu=data_0216010c;
 s32 selected=0;
 if(buttonId==5 && !(*(u32 *)(data_02160200+0x15c)&0x10000000))return;
 if(buttonId==((s8 *)menu)[MAIN_MENU_CURSOR_COLUMN]+((s8 *)menu)[MAIN_MENU_CURSOR_ROW]*2)selected=1;
 func_0209250c((s16)(selected+17),1,x,y,36,36,8,8,4,2,4,2,141);
 func_020a3bbc(selected+19);
 labelQuad.data[UI_QUAD_SOURCE_Y]=buttonId*19; labelQuad.data[UI_QUAD_X]=x+17; labelQuad.data[UI_QUAD_Y]=y+17;
 func_021098ac(&labelQuad);
 if(buttonId>=4) {
 func_020a3bbc(selected+23);
 iconQuad.data[UI_QUAD_SOURCE_X]=(buttonId-4)*24;
 } else {
 func_020a3bbc(selected+21);
 switch(buttonId) {
 case 1:iconQuad.data[UI_QUAD_SOURCE_Y]=24;break;
 case 2:iconQuad.data[UI_QUAD_SOURCE_X]=24;break;
 case 3:iconQuad.data[UI_QUAD_SOURCE_X]=24;iconQuad.data[UI_QUAD_SOURCE_Y]=24;break;
 }
 }
 iconQuad.data[UI_QUAD_X]=x+1;iconQuad.data[UI_QUAD_Y]=y+1;
 func_021098ac(&iconQuad);
}

void func_0208ce74(void) {
    /* Draw the top-right cancel button and consume its one-frame activation highlight. */
    UiTexturedQuadWords cancelButton = data_02141300;
    if (*(s16 *)(data_0216010c + 0x51ae) & MENU_WIDGET_ACTIVATED) {
        func_020a3bbc(0x1a);
        *(s16 *)(data_0216010c + 0x51ae) &= ~MENU_WIDGET_ACTIVATED;
    } else {
        func_020a3bbc(0x19);
    }
    func_021098ac(&cancelButton);
}

void func_0208cef8(s32 value) {
 /* Draw frameQuad framed numeric value right-aligned, followed by its unit glyph. */
 UiTexturedQuadWords frameQuad=data_021410d0;
 UiTexturedQuadWords labelQuad=data_021412d8;
 UiTexturedQuadWords digitQuad=data_021412c4;
 s16 digitIndex=0;
 func_020a3bbc(5);
 frameQuad.data[UI_QUAD_SOURCE_X]=0; frameQuad.data[UI_QUAD_SOURCE_Y]=0; frameQuad.data[UI_QUAD_WIDTH]=frameQuad.data[UI_QUAD_TEXTURE_WIDTH]=16; frameQuad.data[UI_QUAD_HEIGHT]=frameQuad.data[UI_QUAD_TEXTURE_HEIGHT]=14;
 func_021098ac(&frameQuad);
 frameQuad.data[UI_QUAD_SOURCE_X]=10; frameQuad.data[UI_QUAD_SOURCE_Y]=0; frameQuad.data[UI_QUAD_WIDTH]=6; frameQuad.data[UI_QUAD_HEIGHT]=frameQuad.data[UI_QUAD_TEXTURE_HEIGHT]=14; frameQuad.data[UI_QUAD_X]=(s16)frameQuad.data[UI_QUAD_X]+16; frameQuad.data[UI_QUAD_TEXTURE_WIDTH]=90;
 func_021098ac(&frameQuad);
 func_020a3bbc(27);
 func_021098ac(&labelQuad);
 func_020a3bbc(28);
 do {
 digitQuad.data[UI_QUAD_SOURCE_X]=(value%10)*8;
 digitQuad.data[UI_QUAD_X]=237-digitIndex*8;
 func_021098ac(&digitQuad);
 value/=10;
 digitIndex++;
 } while(value!=0);
 digitQuad.data[UI_QUAD_SOURCE_X]=80; digitQuad.data[UI_QUAD_X]=245;
 func_021098ac(&digitQuad);
}

