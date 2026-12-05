/* 7 functions from 0x020A033C to 0x020A1234 (main), found by ds-decomp. */
#include "common.h"
typedef UiSignedTexturedQuadWords Unk14;
typedef UiPairedQuadTemplates Unk24;
extern const Unk14 data_02142c04, data_02142c2c;
extern const Unk24 data_02142d30;
extern s8 *data_021600b0;
void func_020a3bbc(s32);
void func_021098ac(void *);

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern s16 *func_02116984(void *, u16);

extern void *func_021092d8(const char *);
extern s32 func_02109444(void *);
extern s32 func_0210cd20(void *, s32);
extern s32 func_0210cdfc(void *, s32);
extern u8 *data_02160200;
extern u8 *data_02160204;
extern const char data_021489f8[28];
extern const u8 data_02148a14[4];
#pragma optimization_level 0

#pragma optimization_level 4

void func_020a0da8(void) {
}

void *func_020a0dac(void) {
    return func_0210c594(0xc, data_02155c3c);
}

/* Unlink and free every object in the list, leaving its header empty. */
void func_020a0dc8(void **list) {
    void *object;
    while ((object = *list) != NULL) {
        linked_list_remove(list, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

s32 func_020a0e08(void *entries, s32 key) {
    /* Return the signed value paired with a key in the entry list, or zero if absent. */
    s32 entryIndex = 0;
    do {
        s16 *entry = func_02116984(entries, (u16)entryIndex);
        if (entry[0] == key) return entry[1];
        entryIndex++;
    } while (func_02116984(entries, (u16)entryIndex) != NULL);
    return 0;
}

extern s32 func_020123f0(const char *, const char *);
extern char data_02148a18[];
extern char data_02148a24[];
extern char data_02148a2c[];
extern char data_02148a34[];
extern char data_02148a40[];
extern char data_02148a48[];
extern char data_02148a54[];
extern char data_02148a60[];
extern char data_02148a6c[];
extern char data_02148a78[];
extern char data_02148a84[];
extern char data_02148a90[];
extern char data_02148a9c[];
s32 func_020a0e5c(const char *tagName) {
    /* Decode a timeline menu entry tag, returning zero for an unrecognized name. */
    if (func_020123f0(data_02148a18, tagName) == 0) {
        return TIMELINE_TAG_TIME_MOVE;
    }
    if (func_020123f0(data_02148a24, tagName) == 0) {
        return TIMELINE_TAG_CHAPTER;
    }
    if (func_020123f0(data_02148a2c, tagName) == 0) {
        return TIMELINE_TAG_EVENT;
    }
    if (func_020123f0(data_02148a34, tagName) == 0) {
        return TIMELINE_TAG_PARALLEL;
    }
    if (func_020123f0(data_02148a40, tagName) == 0) {
        return TIMELINE_TAG_QUEST;
    }
    if (func_020123f0(data_02148a48, tagName) == 0) {
        return TIMELINE_TAG_NO_TIME_MOVE;
    }
    if (func_020123f0(data_02148a54, tagName) == 0) {
        return TIMELINE_TAG_NO_CHAPTER;
    }
    if (func_020123f0(data_02148a60, tagName) == 0) {
        return TIMELINE_TAG_CLEAR_QUEST;
    }
    if (func_020123f0(data_02148a6c, tagName) == 0) {
        return TIMELINE_TAG_CORNER_DR;
    }
    if (func_020123f0(data_02148a78, tagName) == 0) {
        return TIMELINE_TAG_CORNER_LU;
    }
    if (func_020123f0(data_02148a84, tagName) == 0) {
        return TIMELINE_TAG_CORNER_LD;
    }
    if (func_020123f0(data_02148a90, tagName) == 0) {
        return TIMELINE_TAG_CORNER_UR;
    }
    if (func_020123f0(data_02148a9c, tagName) != 0) {
        return TIMELINE_TAG_UNKNOWN;
    }
    return TIMELINE_TAG_CORNER_LR;
}

void func_020a0fd4(s32 x,s32 y) {
    /* Draw the selected entry's banner, mirrored decoration, and optional kind-8 badge. */
UiSignedTexturedQuadWords quad=data_02142c04;
s8 *menu=data_021600b0;
if(!(*(s16 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_FLAGS)&MENU_ENTRY_SHOW_BANNER))return;
REG_G3_POLYGON_ATTR=0x1f00c0;
func_020a3bbc(21);
quad.data[UI_QUAD_SOURCE_X]=0;quad.data[UI_QUAD_SOURCE_Y]=0;quad.data[UI_QUAD_WIDTH]=128;quad.data[UI_QUAD_HEIGHT]=18;quad.data[UI_QUAD_X]=64;quad.data[UI_QUAD_Y]=8;quad.data[UI_QUAD_TEXTURE_WIDTH]=128;quad.data[UI_QUAD_TEXTURE_HEIGHT]=18;
func_021098ac(&quad);
REG_G3_POLYGON_ATTR=0x1f00c0;
switch(*(s8 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_KIND)) {
case 1:func_020a3bbc(36);break;
case 2:func_020a3bbc(36);break;
case 3:func_020a3bbc(5);break;
case 4:func_020a3bbc(35);break;
case 5:func_020a3bbc(34);break;
case 6:func_020a3bbc(36);break;
case 7:func_020a3bbc(36);break;
case 8:func_020a3bbc(34);break;
}
{
UiPairedQuadTemplates pairTemplates=data_02142d30;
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
UiSignedTexturedQuadWords extraBadge=data_02142c2c;
if((*(s16 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_FLAGS)&MENU_ENTRY_SHOW_EXTRA) && *(s8 *)(menu+*(s16 *)(menu+MENU_SELECTED_ENTRY)*MENU_ENTRY_STRIDE+MENU_ENTRY_KIND)==8) {
func_020a3bbc(29);func_021098ac(&extraBadge);
}
}
}

