#ifndef UI_SLIDE_ANIMATION_H
#define UI_SLIDE_ANIMATION_H
#include "common.h"
/* Per-widget linear motion plus a decaying offset on the chosen axis. */
typedef struct { u16 id; s16 end, x, dx, y, dy, flag; } UiSlideEntry;
typedef struct { UiSlideEntry entries[6]; } UiSlideTable6;
typedef struct { UiSlideEntry entries[5]; } UiSlideTable5;
typedef struct UiSlideWidget {
    u8 pad[16];
    void (*setX)(struct UiSlideWidget *, s32);
    void (*setY)(struct UiSlideWidget *, s32);
} UiSlideWidget;
enum UiSlideConstants {
    UI_SLIDE_AXIS_X = 1, UI_SLIDE_AXIS_Y = 2,
    UI_SLIDE_SECOND_PHASE = 2, UI_SLIDE_SECOND_PHASE_LIMIT = 50,
    UI_SLIDE_WIDGETS = 0x48, UI_SLIDE_PHASE = 0x50,
    UI_SLIDE_SECOND_WIDGET_LIST = 0x4c,
    UI_SLIDE_RESOURCE_COUNT = 5, UI_SLIDE_FIRST_RESOURCES = 0x60,
    UI_SLIDE_SECOND_RESOURCES = 0x74, UI_SLIDE_EXTRA_RESOURCE = 0x88,
    UI_SLIDE_FRAME = 0x52, UI_SLIDE_OFFSET_X = 0x54, UI_SLIDE_OFFSET_Y = 0x58
};
/* States dispatched by the battle command/item menu's per-frame task. */
/* Item-reward list pointer in the shared game context. */
enum BattleRewardContextOffset { BATTLE_ITEM_REWARD_LIST = 0x10c };
enum BattleCommandMenuState {
    BATTLE_COMMAND_MENU_SELECT = 0,
    BATTLE_COMMAND_MENU_ENTER_ITEMS = 1,
    BATTLE_COMMAND_MENU_SELECT_ITEM = 2,
    BATTLE_COMMAND_MENU_LEAVE_ITEMS = 3,
    BATTLE_COMMAND_MENU_CONFIRM_ITEM = 4,
    BATTLE_COMMAND_MENU_LEAVE_DETAIL = 5,
    BATTLE_COMMAND_MENU_MESSAGE = 6
};
#endif
