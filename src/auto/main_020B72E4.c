/* 5 functions from 0x020B72E4 to 0x020B77D4 (main), found by ds-decomp. */
#include "common.h"
#include "ui_slide_animation.h"
typedef UiSlideEntry AnimEntry_020b748c;
typedef UiSlideTable6 AnimTable_020b748c;
typedef UiSlideTable5 AnimTable_020b7624;
typedef UiSlideWidget AnimObj_020b748c;
extern AnimTable_020b748c data_02143a1c;
extern AnimTable_020b7624 data_021439d4;

extern u16 data_02151024;
extern void *data_021601ec;
extern void func_0210968c(u32, u32, u32);
extern u32 func_020b77d4(void);
extern void func_0210dc88(void);
extern void func_020b8718(u32);

typedef struct {
    u8 pad[0x3c];
    u8 field_3c;
    u32 field_40;
} Unk_020b72e4;

/* Run the battle command menu until it closes, returning its selected command. */
s32 func_020b72e4(s32 fallbackSelection) {
    u8 selectedCommand;
    u16 initialSelection;
    func_0210968c(3, 0, 0);
    if (func_020b77d4() != 0) return fallbackSelection;
    initialSelection = data_02151024;
    ((Unk_020b72e4 *)data_021601ec)->field_3c = initialSelection;
    for (;;) {
        if (((Unk_020b72e4 *)data_021601ec)->field_40 == 7) break;
        func_0210dc88();
    }
    selectedCommand = ((Unk_020b72e4 *)data_021601ec)->field_3c;
    battle_command_menu_destroy(((Unk_020b72e4 *)data_021601ec)->field_40);
    return selectedCommand;
}

void func_020b7350(u16 arg0) {
    data_02151024 = arg0;
}

extern void *ui_child_list_get(void *,u32);
extern void func_020c738c(void *,s32,s32);
extern void func_020b748c(void);
/* Reset widget flags and start the first menu slide animation. */
void func_020b7360(void) {
    u16 firstPhaseWidgetIds[6] = {1,9,2,3,5,8};
    u16 secondPhaseWidgetIds[5] = {4,10,6,7,11};
    u16 widgetIndex;
    for (widgetIndex=0;widgetIndex<6;widgetIndex++)
        func_020c738c(ui_child_list_get(*(void **)((u8 *)data_021601ec+UI_SLIDE_WIDGETS),firstPhaseWidgetIds[widgetIndex]),0,1);
    for (widgetIndex=0;widgetIndex<5;widgetIndex++)
        func_020c738c(ui_child_list_get(*(void **)((u8 *)data_021601ec+UI_SLIDE_WIDGETS),secondPhaseWidgetIds[widgetIndex]),1,1);
    *((u8 *)data_021601ec+UI_SLIDE_PHASE)=1;
    *(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME)=0;
    *(u32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)=0x50000;
    func_020b748c();
}

/* Slide the first six menu widgets into place, then start the second animation phase. */
void func_020b748c(void) {
 s32 anyWidgetMoving = 0;
 UiSlideTable6 table;
 u16 widgetIndex;
 UiSlideWidget *widget;
 s32 frame;
 s32 nextFrame;
 UiSlideEntry *entry;
 if (((u8 *)data_021601ec)[UI_SLIDE_PHASE] != 1) return;
 frame = *(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME);
 table = data_02143a1c;
 *(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X) = (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)*30)/100;
 nextFrame = frame+1;
 for (widgetIndex=0;widgetIndex<6;widgetIndex++) {
  entry = &table.entries[widgetIndex];
  widget = ui_child_list_get(*(void **)((u8 *)data_021601ec+UI_SLIDE_WIDGETS),entry->id);
  if (frame < entry->end) {
   s16 x = entry->x + frame*entry->dx;
   if (entry->flag == UI_SLIDE_AXIS_X && entry->end > nextFrame)
    x += (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)<<4)>>16;
   widget->setX(widget,x);
   widget->setY(widget,(s16)(entry->y + frame*entry->dy));
   anyWidgetMoving = 1;
  }
 }
 if (anyWidgetMoving) { ++*(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME); }
 else {
 *(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)=0xb5000;
 *(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_Y)=0x3c000;
 *(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME)=0;
 ((u8 *)data_021601ec)[UI_SLIDE_PHASE]=2;
 }
}

/* Advance the second widget slide phase with decaying horizontal and vertical offsets. */
void func_020b7624(void) {
 UiSlideTable5 table;
 u16 widgetIndex;
 UiSlideWidget *widget;
 UiSlideEntry *entry;
 s32 frame;
 s32 nextFrame;
 if (((u8 *)data_021601ec)[UI_SLIDE_PHASE] != 2) return;
 frame = *(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME);
 table = data_021439d4;
 *(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X) = (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)*65)/100;
 *(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_Y) = (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_Y)*65)/100;
 nextFrame = frame+1;
 for (widgetIndex=0;widgetIndex<5;widgetIndex++) {
  entry = &table.entries[widgetIndex];
  widget = ui_child_list_get(*(void **)((u8 *)data_021601ec+UI_SLIDE_WIDGETS),entry->id);
  if (frame < entry->end) {
   s16 x = entry->x + frame*entry->dx;
   s16 y = entry->y + frame*entry->dy;
   if (entry->flag == UI_SLIDE_AXIS_X) {
    if (entry->end > nextFrame) x += (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_X)<<4)>>16;
   } else if (entry->flag == UI_SLIDE_AXIS_Y) {
    if (entry->end > nextFrame) y += (*(s32 *)((u8 *)data_021601ec+UI_SLIDE_OFFSET_Y)<<4)>>16;
   }
   widget->setX(widget,x);
   widget->setY(widget,y);
   func_020c738c(widget,0,1);
  }
 }
 if (*(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME)<50) ++*(u16 *)((u8 *)data_021601ec+UI_SLIDE_FRAME);
}

