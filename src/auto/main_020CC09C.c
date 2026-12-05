/* 7 functions from 0x020CC09C to 0x020CCD34 (main), found by ds-decomp. */
#include "common.h"
#include "file_menu_input.h"
extern u8 *data_02160204,*data_02160078;
extern u8 data_021512f0[8];
extern s32 func_02064b84(s32,s32,s32,s32);
extern void func_020cda64(s32,s32,s32,s32,s32,s32,s32,s32,s32);
extern void func_020cec18(void);
extern void func_020cc5a8(void);
extern void func_020cc814(void);
extern void func_020cc988(void);
extern void func_02021c28(s32);
extern s32 func_0210723c(void);
extern void func_020cecfc(void);
extern s32 func_02021a50(void);
extern void func_020cf110(void);
extern void func_020cea74(void *);
extern u32 func_0210e600(void);
extern void func_020cf3b4(void);
extern void func_02021a28(void);
extern void func_020ce8d4(void);
extern void func_020ce738(void);
extern const u16 data_02144668[4];
extern void func_020ced5c(void);
extern void func_020ccc30(s32);
extern void func_020ccb10(void);
extern u16 data_021626a8, data_021628f8;
extern void func_0210d27c(s32);
extern s32 func_020ce9c0(s32);
extern void func_020cef00(void);

extern u8 *data_02160238;
extern void func_020ce170(u32, u32, u32);
extern u8 *func_020cda08(u32, u32);
extern void func_020a8810(void *, s32);

extern void func_020cefe4(void);
void func_020ccadc(void);
void func_020a994c(void *);
void func_020cc09c(void) {
    /* Drive the 3-slot file menu state machine each frame. */
    u8 *menu = data_02160238;
    s32 three = 3;
    s32 zero = 0;
    s16 i;
    if (data_02160204[0x14c] >= 1) {
        for (i = 0; i < 8; i++) {
            *(s32 *)(*(u8 **)(data_02160238 + i * 0x50 + 0x60) + 0x40) = zero;
            if (i < 4)
                *(s32 *)(*(u8 **)(data_02160238 + i * 0x64 + 0x560) + 0x40) = zero;
        }
        if (data_02160204[0x14c] & 1) {
        } else if (data_02160204[0x14c] & 16) {
        } else if (data_02160204[0x14c] & 2) {
            if ((data_021626a8 & 1) || func_02064b84(0, 0, 256, 196)) {
                data_02160204[0x14c] &= 0xfd;
                for (i = 0; i < 4; i++)
                    *(s32 *)(*(u8 **)(data_02160238 + i * (s16)0x50 + 0x60) + 0x40) = zero;
            }
        } else if (data_02160204[0x14c] & 4) {
            if ((data_021626a8 & 1) || func_02064b84(0, 0, 256, 196)) {
                data_02160204[0x14c] &= 0xfb;
                for (i = 0; i < 4; i++)
                    *(s32 *)(*(u8 **)(data_02160238 + i * (s16)0x50 + 0x60) + 0x40) = zero;
            }
        }
        if (data_02160204[0x14c])
            return;
        for (i = 0; i < 4; i++)
            func_020a994c(data_02160238 + 0x64 + i * (s16)0x50);
        switch (data_021512f0[0]) {
        case 0:
            func_020cda64(3, 0x10000, 0x5000, 6, zero, 8, zero, zero, zero);
            break;
        case 1:
            func_020cda64(3, 0x10000, 0x5000, 6, zero, 7, zero, zero, zero);
            break;
        }
        func_020a8810(*(void **)(data_02160238 + 0x150), 22);
        *(s32 *)(*(u8 **)(data_02160238 + 0x150) + 0x40) = 1;
        return;
    }
    func_020cec18();
    switch (menu[0]) {
    case 0:
        func_020cc5a8();
        break;
    case 1:
        func_020cc814();
        break;
    case 3:
        func_02021c28(menu[0x708]);
        {
            u8 *slot = data_02160238 + 0x710 + menu[0x708] * 16;
            slot[0] = zero;
            *(s32 *)(slot + 8) = zero;
        }
        func_020ce170(three, menu[0x708], 1);
        menu[0] = 2;
        menu[0x70b] = 2;
        menu[0x70c] = zero;
        func_020cda64(zero, 0x12000, 0x2d000, 30, zero, 6, zero, zero, zero);
        break;
    case 7:
        if (func_0210723c())
            menu[0] = three;
        else {
            data_02160204[0x14c] |= 16;
            data_02160204[0x14c] |= 8;
            menu[0] = 8;
        }
        break;
    case 5:
        func_020cecfc();
        if (func_02021a50() != 1) {
            func_020cf110();
            menu[0x70b] = 6;
            menu[0x70c] = zero;
            menu[0] = 2;
            func_020cda64(zero, 0x12000, 0x2d000, 30, zero, 10, zero, zero, zero);
            func_0210d27c(14);
        }
        break;
    case 6:
        func_020cc988();
        break;
    case 4:
        func_020cecfc();
        if (func_02021a50() != 1) {
            func_020cda64(zero, 0x12000, 0x2d000, 30, zero, three, zero, zero, zero);
            menu[0x70b] = 5;
            menu[0x70c] = zero;
            func_020cea74(data_02160238 + 0x710 + menu[0x708] * 16);
            func_020ce170(three, menu[0x708], 1);
            menu[0] = 2;
            func_0210d27c(14);
        }
        break;
    case 2:
        if (menu[0x70b] == 4) {
            *(u32 *)(data_02160078 + 0x24) = func_0210e600();
            data_02160204[0x7f] = menu[0x708];
            if (*(u16 *)(menu + 0x776) < 65535)
                (*(u16 *)(menu + 0x776))++;
            *(u16 *)(data_02160204 + 0x14a) = *(u16 *)(menu + 0x776);
            func_020cf3b4();
            func_02021a28();
            menu[0] = 4;
        } else if (menu[0x70b] == 5) {
            if (menu[0x70c] >= 32) {
                func_020ccc30(zero);
                menu[0] = zero;
                menu[0x70b] = zero;
                menu[0x70c] = zero;
            }
        } else if (menu[0x70b] == 2) {
            if (menu[0x70c] >= 24) {
                func_020ccc30(zero);
                menu[0] = zero;
                menu[0x70b] = zero;
                menu[0x70c] = zero;
            }
        } else if (menu[0x70b] == 6) {
            if (menu[0x70c] >= 32) {
                menu[0x771] = 1;
                data_02160204[0xd6] = *(u32 *)(data_02160078 + 0x2c);
                *(s32 *)(data_021512f0 + 4) = 4;
            }
        }
        menu[0x70c]++;
        break;
    case 8:
        break;
    }
    func_020ce8d4();
    func_020ce738();
}

/* Handle file-slot selection, confirmation, copying and cancellation by touch or buttons. */
void func_020cc5a8(void) {
    s32 one=1;
    u8 *menu=data_02160238;
    s32 two=2;
    u16 *slotHitboxes;
    s32 selectionChanged=0;
    if(menu[FILE_MENU_CANCEL_STATE]||menu[FILE_MENU_COPY_STATE]||menu[FILE_MENU_TRANSITION_STATE])return;
    if(data_021628f8) {
        u8 previousSlot=menu[FILE_MENU_SELECTED_SLOT];
        u16 slotHitboxIds[4]={
            data_02144668[0],data_02144668[1],data_02144668[2],data_02144668[3]
        }
        ;
        u16 slotIndex;
        s32 touchHandled=0;
        slotHitboxes=slotHitboxIds;
        for(slotIndex=0;slotIndex<3;slotIndex++){
            u16 hitboxId=slotHitboxes[slotIndex];
            func_020cda08(two,hitboxId);
            if(func_020ce9c0(hitboxId)){
                menu[FILE_MENU_SELECTED_SLOT]=slotIndex;
                touchHandled=one;
            }
        }
        if(touchHandled){
            if(previousSlot!=menu[FILE_MENU_SELECTED_SLOT]){
                menu[FILE_MENU_PREVIOUS_SLOT]=previousSlot;
                selectionChanged=1;
                func_0210d27c(2);
            }
            else{
                func_020ced5c();
                return;
            }
        }
        if(!touchHandled&&func_020ce9c0(2)){
            menu[FILE_MENU_COPY_STATE]=4;
            if((menu+menu[FILE_MENU_SELECTED_SLOT]*16)[FILE_MENU_SLOT_PRESENT])func_0210d27c(11);
            else func_0210d27c(7);
            touchHandled=1;
        }
        if(!touchHandled&&func_020ce9c0(1)){
            menu[FILE_MENU_CANCEL_STATE]=4;
            func_0210d27c(5);
        }
    }
    else{
        if(data_021626a8&FILE_MENU_KEY_UP){
            menu[FILE_MENU_PREVIOUS_SLOT]=menu[FILE_MENU_SELECTED_SLOT];
            if(menu[FILE_MENU_SELECTED_SLOT])menu[FILE_MENU_SELECTED_SLOT]--;
            else menu[FILE_MENU_SELECTED_SLOT]=two;
            selectionChanged=1;
            func_0210d27c(2);
        }
        else if(data_021626a8&FILE_MENU_KEY_DOWN){
            menu[FILE_MENU_PREVIOUS_SLOT]=menu[FILE_MENU_SELECTED_SLOT];
            menu[FILE_MENU_SELECTED_SLOT]++;
            menu[FILE_MENU_SELECTED_SLOT]=(s32)menu[FILE_MENU_SELECTED_SLOT]%3;
            selectionChanged=one;
            func_0210d27c(two);
        }
        else if(data_021626a8&2){
            menu[FILE_MENU_CANCEL_STATE]=4;
            func_0210d27c(5);
        }
        else if(data_021626a8&FILE_MENU_KEY_X){
            menu[FILE_MENU_COPY_STATE]=4;
            if((menu+menu[FILE_MENU_SELECTED_SLOT]*16)[FILE_MENU_SLOT_PRESENT])func_0210d27c(11);
            else func_0210d27c(7);
        }
        else if(data_021626a8&1){
            func_020ced5c();
            return;
        }
    }
    if(selectionChanged)func_020ccadc();
}

void func_020cc814(void) {
    /* Handle buttons and touch input for the save-file confirmation choices. */
    s32 selectionChanged = 0;
    u8 *menu = data_02160238;
    u8 previousSelection;
    s32 one = 1;
    if (menu[FILE_MENU_CANCEL_STATE]) return;
    if (data_021626a8 & FILE_MENU_KEY_UP) {
        if (menu[FILE_MENU_CONFIRM_SELECTION]) menu[FILE_MENU_CONFIRM_SELECTION]--;
        else menu[FILE_MENU_CONFIRM_SELECTION] = one;
        selectionChanged = 1;
        func_0210d27c(FILE_MENU_SOUND_CURSOR);
    }
    if (data_021626a8 & FILE_MENU_KEY_DOWN) {
        selectionChanged = 1;
        menu[FILE_MENU_CONFIRM_SELECTION]++;
        menu[FILE_MENU_CONFIRM_SELECTION] = menu[FILE_MENU_CONFIRM_SELECTION] % 2;
        func_0210d27c(FILE_MENU_SOUND_CURSOR);
    }
    if (data_021628f8) {
        previousSelection = menu[FILE_MENU_CONFIRM_SELECTION];
        if (func_020ce9c0(FILE_MENU_CONFIRM_YES_TARGET)) {
            menu[FILE_MENU_CONFIRM_SELECTION] = 0;
            selectionChanged = 1;
        }
        if (func_020ce9c0(FILE_MENU_CONFIRM_NO_TARGET)) {
            selectionChanged = 1;
            menu[FILE_MENU_CONFIRM_SELECTION] = selectionChanged;
        }
        if (selectionChanged) {
            if (menu[FILE_MENU_CONFIRM_SELECTION] == previousSelection) func_020cef00();
            else func_0210d27c(FILE_MENU_SOUND_CURSOR);
        }
        if (func_020ce9c0(FILE_MENU_CANCEL_TARGET) && !menu[FILE_MENU_CANCEL_STATE]) {
            menu[FILE_MENU_CANCEL_STATE] = FILE_MENU_CANCEL_BEGIN;
            func_0210d27c(FILE_MENU_SOUND_CANCEL);
        }
    }
    if ((data_021626a8 & FILE_MENU_KEY_B) && !menu[FILE_MENU_CANCEL_STATE]) {
        menu[FILE_MENU_CANCEL_STATE] = FILE_MENU_CANCEL_BEGIN;
        func_0210d27c(FILE_MENU_SOUND_CANCEL);
    }
    if (data_021626a8 & FILE_MENU_KEY_A) func_020cef00();
    if (selectionChanged) func_020ccb10();
}

/* Handle buttons and touch selection for the file-menu confirmation prompt. */
void func_020cc988(void) {
    s32 selectionChanged = 0;
    u8 *menu = data_02160238;
    if (data_021626a8 & FILE_MENU_KEY_B) {
        func_020ccc30(0);
        menu[0] = 0;
        func_0210d27c(FILE_MENU_SOUND_CANCEL);
        return;
    }
    if (data_021626a8 & FILE_MENU_KEY_A) {
        func_020cefe4();
        return;
    }
    if (data_021626a8 & FILE_MENU_KEY_UP) {
        if (menu[FILE_MENU_CONFIRM_SELECTION])
            menu[FILE_MENU_CONFIRM_SELECTION]--;
        else
            menu[FILE_MENU_CONFIRM_SELECTION] = 1;
        selectionChanged = 1;
        func_0210d27c(FILE_MENU_SOUND_CURSOR);
    }
    if (data_021626a8 & FILE_MENU_KEY_DOWN) {
        menu[FILE_MENU_CONFIRM_SELECTION]++;
        menu[FILE_MENU_CONFIRM_SELECTION] = (s32)menu[FILE_MENU_CONFIRM_SELECTION] % 2;
        selectionChanged = 1;
        func_0210d27c(FILE_MENU_SOUND_CURSOR);
    }
    if (data_021628f8) {
        u8 previousSelection = menu[FILE_MENU_CONFIRM_SELECTION];
        if (func_020ce9c0(FILE_MENU_CONFIRM_YES_TARGET)) {
            menu[FILE_MENU_CONFIRM_SELECTION] = 0;
            selectionChanged = 1;
        }
        if (func_020ce9c0(FILE_MENU_CONFIRM_NO_TARGET)) {
            menu[FILE_MENU_CONFIRM_SELECTION] = 1;
            selectionChanged = 1;
        }
        if (selectionChanged) {
            if (menu[FILE_MENU_CONFIRM_SELECTION] == previousSelection)
                func_020cefe4();
            else
                func_0210d27c(FILE_MENU_SOUND_CURSOR);
        }
        if (func_020ce9c0(FILE_MENU_CANCEL_TARGET) && !menu[FILE_MENU_CANCEL_STATE]) {
            menu[FILE_MENU_CANCEL_STATE] = FILE_MENU_CANCEL_BEGIN;
            func_0210d27c(FILE_MENU_SOUND_CANCEL);
        }
    }
    if (selectionChanged)
        func_020ccb10();
}

void func_020ccadc(void) {
    /* Refresh the selected and previous file-slot panels with opposite orientations. */
    u8 *menu = data_02160238;
    u32 slotIndex;
    slotIndex = menu[0x708];
    func_020ce170(slotIndex, slotIndex, 1);
    slotIndex = menu[0x709];
    func_020ce170(slotIndex, slotIndex, 0);
}

void func_020ccb10(void) {
    /* Apply the selected and normal styles to the file-menu yes/no choices. */
    u8 *choiceWidget;

    switch (data_02160238[FILE_MENU_CONFIRM_SELECTION]) {
    case 0:
        choiceWidget = func_020cda08(2, FILE_MENU_CONFIRM_YES_TARGET);
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_STYLE] = FILE_MENU_CONFIRM_STYLE_SELECTED;
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_DIRTY] = 0;
        choiceWidget = func_020cda08(2, FILE_MENU_CONFIRM_NO_TARGET);
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_STYLE] = FILE_MENU_CONFIRM_STYLE_NORMAL;
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_DIRTY] = 0;
        func_020a8810(*(void **)(data_02160238 + FILE_MENU_CONFIRM_YES_OBJECT), FILE_MENU_CONFIRM_RESOURCE_SELECTED);
        func_020a8810(*(void **)(data_02160238 + FILE_MENU_CONFIRM_NO_OBJECT), FILE_MENU_CONFIRM_RESOURCE_NORMAL);
        *(u32 *)(*(u8 **)(data_02160238 + FILE_MENU_CONFIRM_YES_OBJECT) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        *(u32 *)(*(u8 **)(data_02160238 + FILE_MENU_CONFIRM_NO_OBJECT) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        break;
    case 1:
        choiceWidget = func_020cda08(2, FILE_MENU_CONFIRM_YES_TARGET);
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_STYLE] = FILE_MENU_CONFIRM_STYLE_NORMAL;
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_DIRTY] = 0;
        choiceWidget = func_020cda08(2, FILE_MENU_CONFIRM_NO_TARGET);
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_STYLE] = FILE_MENU_CONFIRM_STYLE_SELECTED;
        choiceWidget[FILE_MENU_CONFIRM_WIDGET_DIRTY] = 0;
        func_020a8810(*(void **)(data_02160238 + FILE_MENU_CONFIRM_YES_OBJECT), FILE_MENU_CONFIRM_RESOURCE_NORMAL);
        func_020a8810(*(void **)(data_02160238 + FILE_MENU_CONFIRM_NO_OBJECT), FILE_MENU_CONFIRM_RESOURCE_SELECTED);
        *(u32 *)(*(u8 **)(data_02160238 + FILE_MENU_CONFIRM_YES_OBJECT) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        *(u32 *)(*(u8 **)(data_02160238 + FILE_MENU_CONFIRM_NO_OBJECT) + SAVE_CONFIRM_OBJECT_ACTIVE) = 1;
        break;
    case 2:
    case 3:
        break;
    }
}

extern u8 *func_020cda08(u32, u32);
extern void func_020ccb10(void);
extern void func_020ccd34(s32);
extern void func_020a994c(void *);
/* Toggle confirmation widgets and switch between the selected file and all save slots. */
void func_020ccc30(s32 enabled) {
    u8 *menu = data_02160238;
    u8 textIndex;
    if (enabled) {
        func_020cda08(2, 0)[FILE_MENU_WIDGET_VISIBLE] = 1;
        func_020cda08(2, 6)[FILE_MENU_WIDGET_VISIBLE] = 1;
        func_020cda08(2, FILE_MENU_CONFIRM_YES_TARGET)[FILE_MENU_WIDGET_VISIBLE] = 1;
        func_020cda08(2, FILE_MENU_CONFIRM_NO_TARGET)[FILE_MENU_WIDGET_VISIBLE] = 1;
        func_020cda08(2, 9)[FILE_MENU_WIDGET_VISIBLE] = 1;
        menu[FILE_MENU_CONFIRM_SELECTION] = 0;
        func_020ccb10();
    } else {
        func_020cda08(2, 0)[FILE_MENU_WIDGET_VISIBLE] = 0;
        func_020cda08(2, 6)[FILE_MENU_WIDGET_VISIBLE] = 0;
        func_020cda08(2, FILE_MENU_CONFIRM_YES_TARGET)[FILE_MENU_WIDGET_VISIBLE] = 0;
        func_020cda08(2, FILE_MENU_CONFIRM_NO_TARGET)[FILE_MENU_WIDGET_VISIBLE] = 0;
        func_020cda08(2, 9)[FILE_MENU_WIDGET_VISIBLE] = 0;
        for (textIndex = 0; textIndex < FILE_MENU_SLOT_COUNT; textIndex++) func_020a994c(menu + FILE_MENU_TEXT_TASKS + textIndex * FILE_MENU_TEXT_TASK_STRIDE);
    }
    func_020ccd34(enabled);
}

