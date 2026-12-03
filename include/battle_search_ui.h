#ifndef BATTLE_SEARCH_UI_H
#define BATTLE_SEARCH_UI_H

/* Battle turn-order search UI fields; accesses retain the original storage widths. */
enum BattleSearchUiOffset {
    BATTLE_SEARCH_UI_FLAGS = 0x58,
    BATTLE_SEARCH_UI_TITLE_PANEL = 0x7c,
    BATTLE_SEARCH_UI_HELP_PANEL = 0x80,
    BATTLE_SEARCH_UI_PROMPT_PANEL = 0x94,
    BATTLE_SEARCH_UI_TURN = 0xa0,
    BATTLE_SEARCH_UI_LABEL_INFO = 0xc0,
    BATTLE_SEARCH_UI_LABEL_X = 0x140,
    BATTLE_SEARCH_UI_LABEL_Y = 0x142,
    BATTLE_SEARCH_UI_DISABLED = 0x1c3,
    BATTLE_SEARCH_UI_MODE = 0x1cd
};
enum BattleSearchPanelMode {
    BATTLE_PANEL_COMMAND_HELP = 11,
    BATTLE_PANEL_SEARCH_HELP = 14
};
#endif
