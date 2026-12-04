/* 12 functions from 0x020CDCE8 to 0x020CEC8C (main), found by ds-decomp. */
#include "common.h"
#include "file_menu_input.h"
typedef SaveMenuBaseSpriteTable SpriteTable12_020cdf18;
typedef SaveMenuRowSpriteTable SpriteTable11_020cdf18;
extern const SpriteTable12_020cdf18 data_021447c0;
extern const SpriteTable11_020cdf18 data_0214468c;
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
typedef struct { s16 field[10]; } DigitSprite;
extern const DigitSprite data_02144678;
static inline void set_digit_size(DigitSprite *s, s16 width, s16 height) {
 s->field[3]=width; s->field[4]=height;
 s->field[8]=width; s->field[9]=height;
}
extern void func_020a3bbc(void);
extern void func_021098ac(void *);


extern u8 *data_02160078;
extern u8 *func_02021f10(u32);
extern u8 data_021512f0;
extern u8 *data_02160238;
extern s16 data_02162908[4];
extern void func_020cec8c(void);
extern void *func_020cda08(u32, u16);
typedef struct { u16 v[4]; } U16x4_020ce170;
extern const U16x4_020ce170 data_02144650;
extern const U16x4_020ce170 data_02144670;
extern u8 *func_020cdc8c(u16, u32);
extern void func_020a8810(void *, s32);
extern void func_020c738c(void *, s32, s32);
void func_020ce664(s32 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4);
void func_020ceb74(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3);

typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    u32 f8;
    s32 fc;
    s32 f10;
} Unk738;
extern void func_020a994c(void *);
extern void func_020a9610(void *, s32, s32, s32, s32, s32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
#pragma push
#pragma opt_schedule on
#pragma opt_level 2

#pragma pop

void func_020cdf18(void) {
    /* Create the fixed save-menu sprites and four rows of repeated slot decorations. */
    SaveMenuBaseSpriteTable baseTemplates=data_021447c0;
    SaveMenuRowSpriteTable rowTemplates=data_0214468c;
    u8 baseIndex;
    s32 row;
    s32 rowY, rowIdOffset;
    u8 pieceIndex;
    for(baseIndex=0;baseIndex<SAVE_SPRITE_BASE_COUNT;baseIndex++) {
        u8 *sprite=func_0210c594(SAVE_SPRITE_OBJECT_SIZE,data_02155c3c);
        s16 *templateWords=baseTemplates.entries[baseIndex];
        *(s16 *)(sprite+4)=templateWords[SAVE_SPRITE_SOURCE_X];
        *(s16 *)(sprite+6)=templateWords[SAVE_SPRITE_SOURCE_Y];
        *(s16 *)(sprite+8)=templateWords[SAVE_SPRITE_SOURCE_WIDTH];
        *(s16 *)(sprite+10)=templateWords[SAVE_SPRITE_SOURCE_HEIGHT];
        *(s16 *)(sprite+16)=templateWords[SAVE_SPRITE_WIDTH];
        *(s16 *)(sprite+18)=templateWords[SAVE_SPRITE_HEIGHT];
        *(s16 *)(sprite+12)=templateWords[SAVE_SPRITE_X];
        *(s16 *)(sprite+14)=templateWords[SAVE_SPRITE_Y];
        *(s16 *)(sprite+36)=templateWords[SAVE_SPRITE_TEXTURE_INDEX]+SAVE_SPRITE_BASE_TEXTURE;
        sprite[2]=1;
        *(s16 *)sprite=templateWords[SAVE_SPRITE_ID];
        sprite[3]=templateWords[SAVE_SPRITE_DRAW_MODE];
        sprite[42]=templateWords[SAVE_SPRITE_OPTION];
        sprite[38]=31;
        if(templateWords[SAVE_SPRITE_LIST]==1)func_021167f0(data_02160238+SAVE_MENU_LIST_0,sprite);
        else if(templateWords[SAVE_SPRITE_LIST]==2)func_021167f0(data_02160238+SAVE_MENU_LIST_1,sprite);
    }
    for(row=0;row<SAVE_SPRITE_ROW_COUNT;row++) {
        rowY=row*SAVE_SPRITE_ROW_HEIGHT;
        rowIdOffset=row*SAVE_SPRITE_ROW_ID_STRIDE;
        for(pieceIndex=0;pieceIndex<SAVE_SPRITE_ROW_PIECES;pieceIndex++) {
            u8 *sprite=func_0210c594(SAVE_SPRITE_OBJECT_SIZE,data_02155c3c);
            s16 *templateWords=rowTemplates.entries[pieceIndex];
            *(s16 *)(sprite+4)=templateWords[SAVE_SPRITE_SOURCE_X];
            *(s16 *)(sprite+6)=templateWords[SAVE_SPRITE_SOURCE_Y];
            *(s16 *)(sprite+8)=templateWords[SAVE_SPRITE_SOURCE_WIDTH];
            *(s16 *)(sprite+10)=templateWords[SAVE_SPRITE_SOURCE_HEIGHT];
            *(s16 *)(sprite+16)=templateWords[SAVE_SPRITE_WIDTH];
            *(s16 *)(sprite+18)=templateWords[SAVE_SPRITE_HEIGHT];
            *(s16 *)(sprite+12)=templateWords[SAVE_SPRITE_X];
            if(row==3)*(s16 *)(sprite+14)=templateWords[SAVE_SPRITE_Y]+48;
            else *(s16 *)(sprite+14)=templateWords[SAVE_SPRITE_Y]+rowY;
            *(s16 *)(sprite+36)=templateWords[SAVE_SPRITE_TEXTURE_INDEX]+SAVE_SPRITE_ROW_TEXTURE;
            sprite[2]=1;
            *(u16 *)sprite=(u16)templateWords[SAVE_SPRITE_ID]+rowIdOffset;
            sprite[3]=templateWords[SAVE_SPRITE_DRAW_MODE];
            sprite[42]=templateWords[SAVE_SPRITE_OPTION];
            sprite[38]=31;
            if(templateWords[SAVE_SPRITE_LIST]==1)func_021167f0(data_02160238+SAVE_MENU_LIST_0,sprite);
            else if(templateWords[SAVE_SPRITE_LIST]==2)func_021167f0(data_02160238+SAVE_MENU_LIST_1,sprite);
        }
    }
}

#pragma opt_schedule off
/* Configure menu-panel widgets for save/party slot: sprites, digits, playtime, and portrait. */
void func_020ce170(s32 panel, s32 slot_index, s32 mirrored) {
    U16x4_020ce170 tbl1 = data_02144650;
    u8 *slot = data_02160238 + 0x710 + slot_index * 0x10;
    u16 base = tbl1.v[panel];
    u16 idx = 0;
    u8 occupied = 0;
    u8 *widget;
    s32 i, k;
    U16x4_020ce170 tbl2;
    u16 base2;
    u16 base3;
    u16 j;
    s32 hours, minutes, seconds;
    s16 y, x, x2;
    u8 *vobj;

    if (slot[0] != 0) {
        occupied = 1;
    }

    widget = (u8 *)func_020cda08(2, base);
    if (mirrored != 0) {
        widget[3] = 9;
    } else {
        widget[3] = 8;
    }

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    *(u16 *)(widget + 4) = 0;
    *(u16 *)(widget + 6) = 0;
    *(u16 *)(widget + 8) = 10;
    *(u16 *)(widget + 0xa) = 10;
    *(u16 *)(widget + 0x10) = 10;
    *(u16 *)(widget + 0x12) = 10;
    if (mirrored != 0) {
        widget[3] = 10;
    } else {
        widget[3] = 11;
    }
    widget[2] = occupied;

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 13;
    } else {
        widget[3] = 12;
    }
    widget[2] = occupied;

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 14;
    } else {
        widget[3] = 15;
    }
    widget[2] = occupied;

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 14;
    } else {
        widget[3] = 15;
    }
    if (slot[1] != 0 && occupied != 0) {
        widget[2] = 1;
    } else {
        widget[2] = 0;
    }

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 14;
    } else {
        widget[3] = 15;
    }
    if (slot[2] != 0 && occupied != 0) {
        widget[2] = 1;
    } else {
        widget[2] = 0;
    }

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 19;
    } else {
        widget[3] = 18;
    }
    widget[2] = occupied;

    idx++;
    widget = (u8 *)func_020cda08(2, (u16)(base + idx));
    if (mirrored != 0) {
        widget[3] = 28;
    } else {
        widget[3] = 29;
    }
    widget[2] = 0;
    if (occupied != 0 && slot[7] != 0) {
        widget[2] = 1;
    }

    idx++;
    for (i = 0; i < 3; i++) {
        widget = (u8 *)func_020cda08(2, (u16)(base + idx));
        if (slot[0] != 0 && slot[i] != 0) {
            widget[2] = 1;
            widget[3] = slot[i + 3] + 0x1d;
            widget[0x2b] = 1;
            *(u16 *)(widget + 0x28) = 0x29b0;
        } else {
            widget[2] = 0;
        }
        idx++;
    }

    tbl2 = data_02144670;
    base2 = tbl2.v[panel];
    for (j = 0; j < 5; j++) {
        widget = func_020cdc8c((u16)(base2 + j), 2);
        if (widget != NULL) {
            if (mirrored != 0) {
                *(u16 *)(widget + 0x1c) = 0x13;
            } else {
                *(u16 *)(widget + 0x1c) = 0x12;
            }
            widget[2] = occupied;
        }
    }

    k = 0;
    base3 = ((volatile u16 *)&tbl2)[panel];
    for (; k < 3; k++) {
        widget = func_020cdc8c((u16)(k + base3), 2);
        *(u32 *)(widget + 4) = slot[k];
        if (slot[0] != 0 && slot[k] != 0) {
            widget[2] = 1;
        } else {
            widget[2] = 0;
        }
    }

    func_020ceb74(&hours, &minutes, &seconds, *(s32 *)(slot + 8));
    widget = func_020cdc8c((u16)(base2 + 3), 2);
    *(s32 *)(widget + 4) = hours;
    widget = func_020cdc8c((u16)(base2 + 4), 2);
    *(s32 *)(widget + 4) = minutes;

    x = (s16)(panel * 0x30 + 0x1e);
    y = 0xf;
    if (panel == 3) {
        y = 0x19;
        x = 0x4e;
    }
    if (mirrored != 0) {
        func_020a8810(*(void **)(data_02160238 + panel * 0x64 + 0x560), 0x13);
    } else {
        func_020a8810(*(void **)(data_02160238 + panel * 0x64 + 0x560), 0x14);
    }
    {
        u8 portrait = slot[6];
        func_020ce664(panel, 5, x, y, portrait);
    }
    *(s32 *)(data_02160238 + panel * 0x64 + 0x5b8) = occupied;

    x2 = (s16)(panel * 0x30 + 0x28);
    if (panel == 3) {
        x2 = 0x58;
    }
    vobj = *(u8 **)(data_02160238 + panel * 4 + 0x6f0);
    ((void (*)(void *, s32))(*(void **)(vobj + 0x10)))(vobj, 0x19);
    ((void (*)(void *, s32))(*(void **)(vobj + 0x14)))(vobj, x2);
    ((void (*)(void *, s32))(*(void **)(vobj + 0x1c)))(vobj, 0x79);
    func_020c738c(vobj, occupied, 1);
}
/* Replace a save-slot portrait label and restart its text printer at the supplied position. */
void func_020ce664(s32 slot, s16 x, s16 y, s16 z, u8 messageId) {
    s32 slotOffset = slot * SAVE_MENU_SLOT_STRIDE;

    func_020a994c(data_02160238 + 0x164 + 0x400 + slotOffset);
    if (messageId == 0) {
        return;
    }
    *(u16 *)(data_02160238 + slotOffset + SAVE_MENU_SLOT_X) = x;
    *(u16 *)(data_02160238 + slotOffset + SAVE_MENU_SLOT_Y) = y;
    *(u16 *)(data_02160238 + slotOffset + SAVE_MENU_SLOT_Z) = z;
    func_020a9610(data_02160238 + 0x198 + 0x400 + slotOffset, *(u32 *)(data_02160238 + SAVE_MENU_SLOT_RESOURCE), messageId, *(u32 *)(data_02160238 + slotOffset + SAVE_MENU_SLOT_WINDOWS), 0, 0);
    func_020a98ac(data_02160238 + 0x164 + 0x400 + slotOffset);
    func_020a98f4(data_02160238 + 0x164 + 0x400 + slotOffset);
}

/* Apply each save portrait panel's position offsets and occupied visibility flag. */
void func_020ce738(void) {
    u8 panel;
    for (panel = 0; panel < SAVE_PORTRAIT_PANEL_COUNT; panel++) {
        u8 *panelBase = data_02160238 + panel * SAVE_MENU_SLOT_STRIDE;
        s32 z = *(s16 *)(panelBase + SAVE_MENU_SLOT_Z) + SAVE_PORTRAIT_DEPTH_BIAS;
        s32 x = *(s16 *)(panelBase + SAVE_MENU_SLOT_X) + *(s32 *)(panelBase + SAVE_PORTRAIT_OFFSET_X);
        s32 y = *(s16 *)(panelBase + SAVE_MENU_SLOT_Y) + *(s32 *)(panelBase + SAVE_PORTRAIT_OFFSET_Y);
        s32 occupied = *(s32 *)(panelBase + SAVE_PORTRAIT_OCCUPIED);
        *(s32 *)(*(u8 **)(data_02160238 + panel * SAVE_MENU_SLOT_STRIDE + SAVE_MENU_SLOT_WINDOWS) + SAVE_PORTRAIT_OBJECT_Z) = z << 12;
        *(s32 *)(*(u8 **)(data_02160238 + panel * SAVE_MENU_SLOT_STRIDE + SAVE_MENU_SLOT_WINDOWS) + SAVE_PORTRAIT_OBJECT_X) = x << 12;
        *(s32 *)(*(u8 **)(data_02160238 + panel * SAVE_MENU_SLOT_STRIDE + SAVE_MENU_SLOT_WINDOWS) + SAVE_PORTRAIT_OBJECT_Y) = y << 12;
        *(s32 *)(*(u8 **)(data_02160238 + panel * SAVE_MENU_SLOT_STRIDE + SAVE_MENU_SLOT_WINDOWS) + SAVE_PORTRAIT_OBJECT_VISIBLE) = occupied;
    }
}

/* Open the confirmation prompt for an occupied save slot, initially selecting No. */
void func_020ce7d8(void) {
u8 *menu = data_02160238;
s32 zero;
s32 one;
if((menu + menu[FILE_MENU_SELECTED_SLOT]*FILE_MENU_SLOT_STRIDE)[FILE_MENU_SLOT_PRESENT]==0) return;
one=1;
func_020ccc30(one);
menu[FILE_MENU_CONFIRM_SELECTION]=one;
func_020ccb10();
zero=0;
func_020cda64(0,0x12000,0x2d000,0x1e,zero,4,zero,zero,zero);
func_020cda64(one,0x92000,0x86000,0x1e,zero,0x65,zero,zero,zero);
func_020cda64(2,0x92000,0x9a000,0x1e,zero,0x66,zero,zero,zero);
*(s32 *)(*(u8 **)(data_02160238+0x60)+SAVE_CONFIRM_OBJECT_ACTIVE)=one;
*(s32 *)(*(u8 **)(data_02160238+FILE_MENU_CONFIRM_YES_OBJECT)+SAVE_CONFIRM_OBJECT_ACTIVE)=one;
*(s32 *)(*(u8 **)(data_02160238+FILE_MENU_CONFIRM_NO_OBJECT)+SAVE_CONFIRM_OBJECT_ACTIVE)=one;
menu[SAVE_CONFIRM_STATE]=6;
menu[SAVE_CONFIRM_ACTION]=zero;
}

/* Update copy-button visibility and flashing styles, opening confirmation when the timer expires. */
void func_020ce8d4(void) {
    u8 *menu = data_02160238;
    s32 flashing = 0;
    s32 visible = 1;
    u8 *widget;
    if (menu[FILE_MENU_COPY_BUTTONS_ACTIVE] == 0) return;
    if (menu[FILE_MENU_COPY_STATE] != 0) {
        menu[FILE_MENU_COPY_STATE]--;
        flashing = 1;
        if (menu[FILE_MENU_COPY_STATE] == 0) func_020ce7d8();
    }
    if (menu[FILE_MENU_PHASE] == 1 || menu[FILE_MENU_PHASE] == 2 || (u8)(menu[FILE_MENU_PHASE] + 252) <= 2) visible = 0;
    {
        u8 styles[2] = { FILE_MENU_COPY_STYLE_NORMAL, FILE_MENU_COPY_STYLE_FLASH };
        widget = func_020cda08(FILE_MENU_BUTTON_LIST, FILE_MENU_COPY_BUTTON);
        widget[FILE_MENU_WIDGET_STYLE] = styles[flashing];
        widget[FILE_MENU_WIDGET_VISIBLE] = visible;
        widget = func_020cda08(FILE_MENU_BUTTON_LIST, FILE_MENU_COPY_LABEL);
        widget[FILE_MENU_WIDGET_VISIBLE] = visible;
    }
    {
        u8 styles[2] = { FILE_MENU_COPY_SECOND_STYLE_NORMAL, FILE_MENU_COPY_SECOND_STYLE_FLASH };
        widget = func_020cda08(FILE_MENU_BUTTON_LIST, FILE_MENU_COPY_SECOND_BUTTON);
        widget[FILE_MENU_WIDGET_STYLE] = styles[flashing];
        widget[FILE_MENU_WIDGET_VISIBLE] = visible;
    }
}

u8 func_020ce9c0(u16 buttonId) {
    /* Test the current valid touch against the button's animated inclusive bounds. */
    u8 *button = func_020cda08(FILE_MENU_BUTTON_LIST, buttonId);
    s32 touchX, offsetY, touchY, left, top, right, bottom;
    if (!button) return 0;
    if ((u16)data_02162908[FILE_MENU_TOUCH_VALID] == 0) return 0;
    left = *(s16 *)(button + FILE_MENU_BUTTON_X) + (*(s32 *)(button + FILE_MENU_BUTTON_OFFSET_X) >> 12);
    offsetY = *(s32 *)(button + FILE_MENU_BUTTON_OFFSET_Y) >> 12;
    right = left + *(s16 *)(button + FILE_MENU_BUTTON_WIDTH) + (*(s32 *)(button + FILE_MENU_BUTTON_WIDTH_OFFSET) >> 12);
    top = *(s16 *)(button + FILE_MENU_BUTTON_Y) + offsetY;
    bottom = top + *(s16 *)(button + FILE_MENU_BUTTON_HEIGHT) + (*(s32 *)(button + FILE_MENU_BUTTON_HEIGHT_OFFSET) >> 12);
    touchX = data_02162908[FILE_MENU_TOUCH_X]; touchY = data_02162908[FILE_MENU_TOUCH_Y];
    return touchX >= left && touchX <= right && touchY >= top && touchY <= bottom ? 1 : 0;
}

void func_020cea64(u8 arg0) {
    data_021512f0 = arg0;
}

void func_020cea74(u8 *preview) {
    /* Build a save-slot preview containing party levels, character IDs, and progress. */
    s32 partyIndex = 1;
    u8 *save = data_02160078;
    s32 memberCount = 0;
    u8 *partyEntries;
    u8 *character;
    preview[0] = 0; preview[1] = 0; preview[2] = 0;
    preview[memberCount] = save[SAVE_PREVIEW_LEADER_LEVEL];
    preview[memberCount + SAVE_PREVIEW_CHARACTERS] = 1;
    memberCount++;
    *(u32 *)(preview + SAVE_PREVIEW_WORD_8) = *(u32 *)(save + 0x24);
    for (; partyIndex < 7; partyIndex++) {
        partyEntries = save + SAVE_PREVIEW_PARTY_ENTRIES;
        if (*(u16 *)(partyEntries + partyIndex * 4) & 1) {
            character = func_02021f10(partyEntries[partyIndex * 4 + 2]);
            if (character != NULL) {
                preview[memberCount] = character[SAVE_PREVIEW_CHARACTER_LEVEL];
                preview[memberCount + SAVE_PREVIEW_CHARACTERS] = character[SAVE_PREVIEW_CHARACTER_ID];
                memberCount++;
                if (memberCount == SAVE_PREVIEW_PARTY_SIZE) break;
            }
        }
    }
    preview[SAVE_PREVIEW_PROGRESS] = 1;
    for (partyIndex = 0; partyIndex < SAVE_PREVIEW_PROGRESS_BITS; partyIndex++) {
        u32 progressBit = partyIndex + SAVE_PREVIEW_PROGRESS_FIRST_BIT;
        if ((*(u32 *)(save + SAVE_PREVIEW_EVENT_WORDS + (progressBit >> 5) * 4)) & (1u << (progressBit & 31))) {
            preview[SAVE_PREVIEW_PROGRESS] = partyIndex + 1;
            break;
        }
    }
    preview[SAVE_PREVIEW_FLAG] = (*(u32 *)(save + SAVE_PREVIEW_FLAGS_WORD) & 0x40000000) != 0;
    *(u32 *)(preview + SAVE_PREVIEW_WORD_C) = *(u16 *)(save + 0x20);
}

void func_020ceb74(s32 *hours, s32 *minutes, s32 *seconds, s32 frames) {
    /* Convert saved frame time to hours, minutes and seconds, capped at 999:59:59. */
    s32 totalSeconds = frames / FILE_MENU_FRAMES_PER_SECOND;
    *hours = totalSeconds / FILE_MENU_SECONDS_PER_HOUR;
    *minutes = (totalSeconds % FILE_MENU_SECONDS_PER_HOUR) / FILE_MENU_SECONDS_PER_MINUTE;
    *seconds = totalSeconds % FILE_MENU_SECONDS_PER_MINUTE;
    if (*hours > FILE_MENU_MAX_HOURS) {
        *hours = FILE_MENU_MAX_HOURS;
        *minutes = FILE_MENU_MAX_MINUTES;
        *seconds = FILE_MENU_MAX_SECONDS;
    }
}

/* Advance the cancel countdown and show the cancel button's active or normal style. */
void func_020cec18(void) {
    u8 *menu = data_02160238;
    s32 cancelPending = 0;
    u8 *cancelButton = NULL;

    if (menu == NULL) {
        return;
    }
    if (*(u8 *)(menu + FILE_MENU_CANCEL_STATE) != 0) {
        (*(u8 *)(menu + FILE_MENU_CANCEL_STATE))--;
        cancelPending = 1;
        if (*(u8 *)(menu + FILE_MENU_CANCEL_STATE) == 0) {
            func_020cec8c();
            cancelPending = 0;
        }
    }
    cancelButton = func_020cda08(FILE_MENU_BUTTON_LIST, FILE_MENU_CANCEL_TARGET);
    if (cancelButton == NULL) {
        return;
    }
    if (cancelPending != 0) {
        *(u8 *)(cancelButton + FILE_MENU_WIDGET_STYLE) = 5;
    } else {
        *(u8 *)(cancelButton + FILE_MENU_WIDGET_STYLE) = 4;
    }
}

