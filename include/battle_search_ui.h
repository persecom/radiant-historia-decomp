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
    BATTLE_SEARCH_UI_MODE = 0x1cd,
    BATTLE_SEARCH_UI_ACTOR_FILTER = 0x1ca,
    BATTLE_SEARCH_UI_EXTRA_ACTOR_MASK = 0x1e0
};
enum BattleSearchPanelMode {
    BATTLE_PANEL_SKILL_NAME = 0,
    BATTLE_PANEL_ENEMY_NAME = 2,
    BATTLE_PANEL_SKILL_DESCRIPTION = 4,
    BATTLE_PANEL_COMMAND_HELP = 11,
    BATTLE_PANEL_SEARCH_HELP = 14
};
/* First three words of the action selected through the current timeline entry. */
enum BattleSelectedActionWord {
    BATTLE_SELECTED_ACTOR = 0, BATTLE_SELECTED_TARGET = 1, BATTLE_SELECTED_SKILL = 2
};
/* Timeline entries surround the current turn and the selected change destination. */
enum BattleSearchSelectionLayout {
    BATTLE_SEARCH_CURRENT_TURN_INDEX = 0xb6,
    BATTLE_SEARCH_DESTINATION_INDEX = 0xde,
    BATTLE_SEARCH_ACTOR_UNIT = 0x118,
    BATTLE_SEARCH_PROMPT_SPRITE = 4,
    BATTLE_SEARCH_MODE_ENEMY = 0, BATTLE_SEARCH_MODE_PARTY = 1,
    BATTLE_SEARCH_UNIT_PARTY = 0, BATTLE_SEARCH_UNIT_ENEMY = 1,
    BATTLE_SEARCH_PROMPT_ENABLED = 0x14,
    BATTLE_SEARCH_PROMPT_DISABLED = 0x17
};
/* Ten UI records are reset together; individual field meanings remain unidentified. */
enum { BATTLE_UI_RECORD_COUNT = 10 };
typedef struct BattleUiRecord {
    u16 unk_00, unk_02, unk_04, unk_06;
    u32 unk_08, unk_0c;
} BattleUiRecord;
typedef struct BattleUiRecordTable {
    u8 unk_000[0x110];
    BattleUiRecord *records[BATTLE_UI_RECORD_COUNT];
} BattleUiRecordTable;
/* Fourteen panel handles begin at 0x60; some are configured lazily. */
enum BattleUiPanelArray {
    BATTLE_UI_PANEL_COUNT = 14, BATTLE_UI_PANELS = 0x60
};
/* Halfword fields interpolated while the battle menu opens or closes. */
enum BattleUiTransitionLayout {
    BATTLE_UI_TRANSITION_VALUE_A4 = 0xa4,
    BATTLE_UI_TRANSITION_VALUE_A6 = 0xa6,
    BATTLE_UI_TRANSITION_VALUE_AA = 0xaa,
    BATTLE_UI_TRANSITION_VALUE_AC = 0xac,
    BATTLE_UI_TRANSITION_PROGRESS = 0xae,
    BATTLE_UI_TRANSITION_DURATION = 30,
    BATTLE_UI_TRANSITION_STEP = 16,
    BATTLE_UI_TRANSITION_OPEN = 0, BATTLE_UI_TRANSITION_CLOSE = 1,
    BATTLE_UI_TRANSITION_FLAG_2 = 2, BATTLE_UI_TRANSITION_FLAG_800 = 0x800
};
#endif
