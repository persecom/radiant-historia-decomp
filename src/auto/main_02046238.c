/* 17 functions from 0x02045E60 to 0x02046E30 (main), found by ds-decomp. */
#include "common.h"
#include "field_save_snapshot.h"
#include "quad_renderer.h"
#include "section_file.h"
extern u8 *data_0216020c, *data_02160aec;
extern u16 data_02162908[];
extern u32 data_0216281c;
extern u8 *func_020becfc(void);
extern u8 *func_02044f70(void);
extern u8 *func_020f0aa4(s32);
extern void func_020581b8(void), func_02058a08(void), func_02059128(void), func_02058e08(void), func_02059700(void);
extern s32 func_02059abc(void), func_0205a464(void);
extern void func_020bdcc0(s32),func_020bdd84(s32),func_02108eec(s32,s32),func_020a18f8(void);


extern u32 data_02155c3c;
extern u8 *data_021600b8;
extern void *func_0210c594(s32, u32);
extern void func_021167ac(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_02046760(u8 *);
extern void func_020f58c0(void *);
typedef struct {
    u16 unk[7];
} Unk14;
extern const Unk14 data_0213f2e4;
typedef struct {
    u16 unk[10];
} Unk20;
extern const Unk20 data_0213f308;
extern u8 *data_02160204;
extern u8 data_021464f8[36];
extern u8 *data_021600ac;
extern void func_0210eb98(void *, u16, u16);
extern u16 func_020f57e8(void);
extern void func_021167f0(void *, void *);
extern void func_021098ac(void *);
extern u8 *gFieldMgr;
extern void func_0204798c(void);
extern void func_02051ef4(void);
extern void func_0210d9e4(void *);
extern void func_0210dae0(void *);

extern u8 *data_021600b0;
extern const Unk20 data_0213f2f4;
extern void func_0209dfdc(void);
extern void func_020a3bbc(s32);
extern void func_020a2574(void);
extern void func_021099f8(void *);
extern void func_020469ac(void);
extern void func_0204690c(u32, s32);
extern void func_020a2534(void);
#pragma optimization_level 3

/* Animate the field letterbox bars, then update and draw the screen fade. */
void func_02046238(void) {
    if (data_021600ac[FIELD_LETTERBOX_ENABLED] == 1 || data_021600ac[FIELD_LETTERBOX_STEP] != 0) {
        Unk14 bar = data_0213f2e4;
        if (data_021600ac[FIELD_LETTERBOX_ENABLED] != 0) {
            data_021600ac[FIELD_LETTERBOX_STEP]++;
            if (data_021600ac[FIELD_LETTERBOX_STEP] > 8) {
                data_021600ac[FIELD_LETTERBOX_STEP] = 8;
            }
        } else {
            data_021600ac[FIELD_LETTERBOX_STEP]--;
        }
        *(volatile u32 *)QUAD_GX_POLYGON_ATTR = FIELD_LETTERBOX_POLYGON_ATTR;
        bar.unk[SOLID_QUAD_WIDTH] = 0x100;
        bar.unk[SOLID_QUAD_COLOR] = 0;
        bar.unk[SOLID_QUAD_X] = 0;
        bar.unk[SOLID_QUAD_HEIGHT] = 0x10;
        bar.unk[SOLID_QUAD_Y] = data_021600ac[FIELD_LETTERBOX_STEP] * 2 - 0x10;
        func_021099f8(&bar);
        bar.unk[SOLID_QUAD_X] = 0;
        bar.unk[SOLID_QUAD_Y] = 0xc0 - data_021600ac[FIELD_LETTERBOX_STEP] * 2;
        func_021099f8(&bar);
    }
    func_020469ac();
    func_0204690c(*(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA), data_021600b8[FIELD_OVERLAY_FADE_ENABLED]);
    func_020a2534();
}

/* Update field menus and draw a pending status indicator before clearing its request. */
void func_02046370(void)
{
    Unk20 indicator;
    u32 indicatorFlags;

    if (*(u32 *)(data_021600b0 + 0xa0) & 1) {
        func_0209dfdc();
    }
    indicator = data_0213f2f4;
    indicatorFlags = *(u8 *)(data_02160204 + 0x121);
    if (indicatorFlags & 1) {
        if ((indicatorFlags & 2) == 0) {
            func_020a3bbc(0xa);
        } else {
            func_020a3bbc(0xb);
        }
        indicator.unk[QUAD_DESC_TEXTURE_X] = 0;
        indicator.unk[QUAD_DESC_TEXTURE_Y] = 0;
        indicator.unk[QUAD_DESC_TEXTURE_WIDTH] = 0x28;
        indicator.unk[QUAD_DESC_TEXTURE_HEIGHT] = 0xe;
        indicator.unk[QUAD_DESC_POSITION_Z] = 0x2bc;
        indicator.unk[QUAD_DESC_DISPLAY_WIDTH] = 0x28;
        indicator.unk[QUAD_DESC_DISPLAY_HEIGHT] = 0xe;
        indicator.unk[QUAD_DESC_POSITION_X] = 0xd8;
        indicator.unk[QUAD_DESC_POSITION_Y] = 4;
        func_021098ac(&indicator);
        *(u8 *)(data_02160204 + 0x121) = 0;
    }
    func_020a2574();
}

extern u8 data_021464ac[];
extern u8 data_021464b4[];
extern u8 data_021464bc[];
extern u8 data_021464c4[];
extern u8 data_021464d0[];
extern u8 data_021464d8[];
extern u8 data_021464e4[];
extern u8 data_021464ec[];
extern u16 func_0204680c(s32, u16);
extern void func_020bdf24(void *);
/* Start the entry event script selected by the current TMS area and previous field mode. */
void func_02046448(void) {
    u8 *fieldState;

    *(u32 *)(data_021600ac + 0x10) = 3;
    fieldState = data_02160204;
    switch (fieldState[FIELD_RUNTIME_TMS_AREA]) {
    case 1:
        switch (fieldState[FIELD_RUNTIME_PREVIOUS_MODE]) {
        case 2:
        case 7:
            if (*(u16 *)(fieldState + FIELD_RUNTIME_EVENT_SCRIPT_ID) != 0 && *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_GROUP) != 0) {
                ((u8 *)(u32)func_0204680c((s32)data_021464ac, *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_SCRIPT_ID)))[FIELD_ENTRY_SCRIPT_STATE] = 3;
            }
            break;
        case 0x13:
        case 0x1d:
            *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_GROUP) = 0xc8;
            ((u8 *)(u32)func_0204680c((s32)data_021464b4, 0x64))[FIELD_ENTRY_SCRIPT_STATE] = 3;
            break;
        case 0x12:
            ((u8 *)(u32)func_0204680c((s32)data_021464bc, *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_SCRIPT_ID)))[FIELD_ENTRY_SCRIPT_STATE] = 3;
            break;
        }
        func_020bdf24(data_021464c4);
        break;
    case 0:
        *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_GROUP) = 0xc8;
        ((u8 *)(u32)func_0204680c((s32)data_021464d0, 0x65))[FIELD_ENTRY_SCRIPT_STATE] = 3;
        func_020bdf24(data_021464d8);
        break;
    case 2:
        *(u16 *)(fieldState + FIELD_RUNTIME_EVENT_GROUP) = 0xc8;
        ((u8 *)(u32)func_0204680c((s32)data_021464e4, 0x67))[FIELD_ENTRY_SCRIPT_STATE] = 3;
        func_020bdf24(data_021464ec);
        break;
    }
}

/* Allocate the field overlay manager, initialize its three lists, and reset fade state. */
void func_02046594(void) {
    data_021600b8 = func_0210c594(FIELD_OVERLAY_MANAGER_SIZE, data_02155c3c);
    func_021167ac(data_021600b8, FIELD_OVERLAY_FIRST_WIDGET_LINK);
    func_021167ac(data_021600b8 + FIELD_OVERLAY_SECOND_WIDGET_LIST, FIELD_OVERLAY_SECOND_WIDGET_LINK);
    func_021167ac(data_021600b8 + FIELD_OVERLAY_OTHER_LIST, FIELD_OVERLAY_OTHER_LINK);
    *(u8 *)(data_021600b8 + FIELD_OVERLAY_FADE_ENABLED) = 0;
    *(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA) = 0;
    *(u16 *)(data_021600b8 + 0x1c) = 0;
}

extern void func_020466f4(void);
extern void func_0210c5dc(void *);
/* Destroy both field overlay widget lists, clear remaining overlays, and free their manager. */
void func_02046600(void) {
    u8 *widget;
    if (data_021600b8 == NULL) {
        return;
    }
    while ((widget = *(u8 **)data_021600b8) != NULL) {
        if (*(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_RESOURCE) != 0) {
            *(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_REQUEST) += 1;
            func_020a994c(widget + FIELD_OVERLAY_WIDGET_PRINTER);
            func_020a98a0(widget + FIELD_OVERLAY_WIDGET_PRINTER);
        }
        linked_list_remove(data_021600b8, widget);
        func_020f58c0(widget);
    }
    while ((widget = *(u8 **)(data_021600b8 + FIELD_OVERLAY_SECOND_WIDGET_LIST)) != NULL) {
        if (*(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_RESOURCE) != 0) {
            *(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_REQUEST) += 1;
            func_020a994c(widget + FIELD_OVERLAY_WIDGET_PRINTER);
            func_020a98a0(widget + FIELD_OVERLAY_WIDGET_PRINTER);
        }
        linked_list_remove(data_021600b8 + FIELD_OVERLAY_SECOND_WIDGET_LIST, widget);
        func_020f58c0(widget);
    }
    func_020466f4();
    if (data_021600b8 != NULL) {
        func_0210c5dc(data_021600b8);
        data_021600b8 = NULL;
    }
}

/* Stop active text printers and destroy every widget in the pending overlay list. */
void func_020466f4(void) {
    if (data_021600b8 == NULL) {
        return;
    }
    while (*(u8 **)(data_021600b8 + 0x20) != NULL) {
        u8 *widget = *(u8 **)(data_021600b8 + 0x20);
        if (*(void **)(widget + FIELD_OVERLAY_WIDGET_TEXT_RESOURCE) != NULL) {
            *(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_REQUEST) += 1;
            func_020a994c(widget + FIELD_OVERLAY_WIDGET_PRINTER);
            func_020a98a0(widget + FIELD_OVERLAY_WIDGET_PRINTER);
        }
        func_02046760(widget);
        func_020f58c0(widget);
    }
}

/* Unregister a pending field script runner and clear its registered flag. */
void func_02046760(u8 *scriptRunner) {
    if (data_021600b8 != NULL) {
        linked_list_remove(data_021600b8 + FIELD_OVERLAY_OTHER_LIST, scriptRunner);
        *(u8 *)(scriptRunner + SCRIPT_RUNNER_REGISTERED) = 0;
    }
}

/* Stop active text printers and destroy every widget in the second overlay list. */
void func_02046794(void) {
    u8 *widget;
    while ((widget = *(u8 **)(data_021600b8 + FIELD_OVERLAY_SECOND_WIDGET_LIST)) != NULL) {
        if (*(u8 **)(widget + FIELD_OVERLAY_WIDGET_TEXT_RESOURCE) != NULL && *(u32 *)*(u8 **)(widget + FIELD_OVERLAY_WIDGET_TEXT_RESOURCE) != 0) {
            *(u32 *)(widget + FIELD_OVERLAY_WIDGET_TEXT_REQUEST) += 1;
            func_020a994c(widget + FIELD_OVERLAY_WIDGET_PRINTER);
            func_020a98a0(widget + FIELD_OVERLAY_WIDGET_PRINTER);
        }
        linked_list_remove(data_021600b8 + FIELD_OVERLAY_SECOND_WIDGET_LIST, widget);
        func_020f58c0(widget);
    }
}

u16 func_0204680c(s32 unused, u16 eventScriptId) {
    /* Load and queue a field event, record its request, and clear player action flags. */
    u16 scriptHandle;
    func_0210eb98(data_021464f8, *(u16 *)(data_02160204 + FIELD_RUNTIME_EVENT_GROUP), eventScriptId);
    scriptHandle = func_020f57e8();
    *(u16 *)(data_02160204 + FIELD_EVENT_REQUEST_BASE + FIELD_EVENT_REQUEST_GROUP) = *(u16 *)(data_02160204 + FIELD_RUNTIME_EVENT_GROUP);
    *(u16 *)(data_02160204 + FIELD_EVENT_REQUEST_BASE + FIELD_EVENT_REQUEST_SCRIPT) = eventScriptId;
    if (scriptHandle == 0) {
        return 0;
    }
    func_021167f0(data_021600b8, (void *)scriptHandle);
    *(u16 *)(data_02160204 + FIELD_RUNTIME_EVENT_SCRIPT_ID) = eventScriptId;
    {
        u8 *fieldController = data_021600ac;
        if (fieldController != NULL) {
            u8 *player = *(u8 **)(fieldController + FIELD_CONTROLLER_PLAYER);
            if (player != NULL) {
                *(u32 *)(player + FIELD_ACTOR_FLAGS) &= 0xfffffbb5;
            }
        }
    }
    return scriptHandle;
}

/* Set the end-of-file flag on every queued field script parser. */
void func_020468b0(u32 reachedEnd) {
    u8 *runner = *(u8 **)data_021600b8;
    while (runner != NULL) {
        *(u32 *)(*(u8 **)(runner + SCRIPT_RUNNER_INTERPRETER) + SECTION_FILE_REACHED_END) = reachedEnd;
        runner = *(u8 **)(runner + SCRIPT_RUNNER_NEXT);
    }
}

/* Store field 0x1e8 on every queued field script runner. */
void func_020468e0(u8 unk_1e8) {
    u8 *runner = *(u8 **)data_021600b8;
    while (runner != NULL) {
        *(u8 *)(runner + SCRIPT_RUNNER_UNK_1E8) = unk_1e8;
        runner = *(u8 **)(runner + SCRIPT_RUNNER_NEXT);
    }
}

/* Draw the enabled full-screen fade using the requested polygon alpha. */
void func_0204690c(u32 alpha, s32 enabled) {
    Unk20 fadeQuad;
    if (enabled == 0) {
        return;
    }
    fadeQuad = data_0213f308;
    *(volatile u32 *)QUAD_GX_POLYGON_ATTR = FIELD_FADE_POLYGON_ATTR | (alpha << 16);
    *(volatile u32 *)QUAD_GX_COLOR = QUAD_COLOR_WHITE;
    fadeQuad.unk[QUAD_DESC_TEXTURE_X] = 0;
    fadeQuad.unk[QUAD_DESC_TEXTURE_Y] = 0;
    fadeQuad.unk[QUAD_DESC_TEXTURE_WIDTH] = FIELD_SCREEN_WIDTH;
    fadeQuad.unk[QUAD_DESC_TEXTURE_HEIGHT] = FIELD_SCREEN_HEIGHT;
    fadeQuad.unk[QUAD_DESC_DISPLAY_WIDTH] = FIELD_SCREEN_WIDTH;
    fadeQuad.unk[QUAD_DESC_DISPLAY_HEIGHT] = FIELD_SCREEN_HEIGHT;
    fadeQuad.unk[QUAD_DESC_POSITION_X] = 0;
    fadeQuad.unk[QUAD_DESC_POSITION_Y] = 0;
    *(volatile u32 *)QUAD_GX_TEXIMAGE_PARAM = 0;
    func_021098ac(&fadeQuad);
}

/* Step the field fade alpha toward its target and disable the fade at zero. */
void func_020469ac(void) {
    u16 currentAlpha = *(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA);
    u16 targetAlpha = *(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_TARGET_ALPHA);
    if (targetAlpha < currentAlpha) {
        *(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA) = currentAlpha - 1;
    } else if (targetAlpha > currentAlpha) {
        *(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA) = currentAlpha + 1;
    }
    if (*(u16 *)(data_021600b8 + FIELD_OVERLAY_FADE_ALPHA) == 0) {
        *(u8 *)(data_021600b8 + FIELD_OVERLAY_FADE_ENABLED) = 0;
    }
}

void func_020469f4(void) {
    /* Allocate the field manager and initialize its intrusive object lists and defaults. */
    if (gFieldMgr != NULL) {
        return;
    }
    gFieldMgr = func_0210c594(FIELD_MANAGER_SIZE, data_02155c3c);
    func_021167ac(data_02160204 + 0xe8, 0x130);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_4C, 0x148);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_40, 0x138);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_58, 0x150);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_70, 0x178);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_64, 0x160);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_88, 0x24);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_94, 0x14);
    func_021167ac(gFieldMgr + FIELD_MANAGER_NESTED_LISTS, 0x4);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_AC, 0x14);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_B8, 0x2c);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_C4, 0x18);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_D0, 0x188);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_DC, 0xc);
    func_021167ac(gFieldMgr + FIELD_MANAGER_LIST_7C, 0x2c);
    if (data_02160204[0x7e] == 0) {
        gFieldMgr[0x28] = 0;
    } else {
        gFieldMgr[0x28] = 1;
    }
    gFieldMgr[0x29] = 1;
    *(u16 *)(gFieldMgr + 0x2a) = 0;
    gFieldMgr[0x2c] = 0xf0;
}

void func_02046b6c(void) {
    /* Register the field actor update and shadow drawing tasks. */
    *(void **)gFieldMgr = (void *)func_0204798c;
    *(u32 *)(gFieldMgr + FIELD_MANAGER_TASK_PRIORITY) = FIELD_ACTOR_UPDATE_PRIORITY;
    func_0210d9e4(gFieldMgr);
    *(void **)(gFieldMgr + FIELD_MANAGER_SECOND_TASK) = (void *)func_02051ef4;
    *(u32 *)(gFieldMgr + FIELD_MANAGER_SHADOW_PRIORITY) = FIELD_SHADOW_DRAW_PRIORITY;
    func_0210dae0(gFieldMgr + FIELD_MANAGER_SECOND_TASK);
}

void func_02046bcc(void) {
    /* Remove field tasks and free the manager's actors, owned lists, and list entries. */
    u8 *entry; u8 *listOwner; u8 *ownedList; u8 *ownedEntry;
    if (!gFieldMgr) return;
    while (*(u32 *)(data_02160204 + FIELD_STATE_ACTORS)) func_02047490();
    if (!data_02160204[FIELD_STATE_KEEP_TASKS]) {
        func_0210da14(gFieldMgr); func_0210db10(gFieldMgr + FIELD_MANAGER_SECOND_TASK);
    }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_88)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_88, entry); if (entry) func_0210c5dc(entry); }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_94)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_94, entry); if (entry) func_0210c5dc(entry); }
    while ((listOwner = *(u8 **)(gFieldMgr + FIELD_MANAGER_NESTED_LISTS)) != 0) {
        linked_list_remove(gFieldMgr + FIELD_MANAGER_NESTED_LISTS, listOwner);
        ownedList = *(u8 **)listOwner;
        if (ownedList) {
            while ((ownedEntry = *(u8 **)ownedList) != 0) {
                linked_list_remove(ownedList, ownedEntry); if (ownedEntry) func_0210c5dc(ownedEntry);
            }
        }
        if (*(u8 **)listOwner) { func_0210c5dc(*(u8 **)listOwner); *(u8 **)listOwner = 0; }
        if (listOwner) func_0210c5dc(listOwner);
    }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_AC)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_AC, entry); if (entry) func_0210c5dc(entry); }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_B8)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_B8, entry); if (entry) func_0210c5dc(entry); }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_C4)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_C4, entry); if (entry) func_0210c5dc(entry); }
    while ((entry = *(u8 **)(gFieldMgr + FIELD_MANAGER_LIST_DC)) != 0) { linked_list_remove(gFieldMgr + FIELD_MANAGER_LIST_DC, entry); if (entry) func_0210c5dc(entry); }
    func_020789ec();
    if (gFieldMgr) { func_0210c5dc(gFieldMgr); gFieldMgr = 0; }
}

