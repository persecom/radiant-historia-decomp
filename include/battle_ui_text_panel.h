#ifndef BATTLE_UI_TEXT_PANEL_H
#define BATTLE_UI_TEXT_PANEL_H
/* Byte offsets in a battle text panel and its owning manager. */
enum BattleUiTextPanelLayout {
    BATTLE_TEXT_PANEL_TABLE = 0x60,
    BATTLE_TEXT_PANEL_TABLE_WORD = 0x18,
    BATTLE_UI_TEXT_PANEL_SLOT_COUNT = 14,
    BATTLE_TEXT_SEARCH_HELP_PANEL = 0x94,
    BATTLE_TEXT_PANEL_RESOURCE = 0,
    BATTLE_TEXT_PANEL_WINDOW = 4,
    BATTLE_TEXT_PANEL_PRINTER = 0xc,
    BATTLE_TEXT_PANEL_PRINT_REQUEST = 0x40,
    BATTLE_TEXT_PANEL_VISIBLE = 0x7c
};
/* Action records store the item or skill name's message ID at this offset. */
enum BattleActionNameLayout {
    BATTLE_ACTION_NAME_MESSAGE = 0x20,
    BATTLE_ACTION_NAME_HIDDEN_MESSAGE = 5,
    BATTLE_ACTION_NAME_Y = 7,
    BATTLE_ACTION_NAME_CENTERED = 1
};
#endif
