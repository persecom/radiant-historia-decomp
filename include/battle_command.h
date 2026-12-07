#ifndef BATTLE_COMMAND_H
#define BATTLE_COMMAND_H

/* Touch rectangles are stored as four words: x, y, width and height. */
enum BattleTouchRectLayout {
    BATTLE_GRID_TOUCH_COUNT = 9, BATTLE_TOUCH_RECT_COUNT = 12,
    BATTLE_TOUCH_RECT_WORDS = 4,
    BATTLE_TOUCH_RECT_X = 0, BATTLE_TOUCH_RECT_Y = 1,
    BATTLE_TOUCH_RECT_WIDTH = 2, BATTLE_TOUCH_RECT_HEIGHT = 3
};
/* Battle target cursor coordinates map the enemy grid and party row to cell IDs. */
enum BattleTargetCursorLayout {
    BATTLE_TARGET_CURSOR = 0xb8,
    BATTLE_TARGET_CURSOR_X = 2,
    BATTLE_TARGET_CURSOR_Y = 3,
    BATTLE_TARGET_CURSOR_MODE = 9,
    BATTLE_TARGET_CURSOR_PULSE = 0x10,
    BATTLE_TARGET_CURSOR_PULSE_DIRECTION = 0x12,
    BATTLE_TARGET_CURSOR_PULSE_MAX = 31,
    BATTLE_TARGET_CURSOR_DISABLED = 1
};

/* Selected skill fields used to draw its affected battle cells. */
enum BattleSelectedSkillLayout {
    BATTLE_UI_SELECTED_SKILL = 0xc0,
    BATTLE_SKILL_TARGET_PATTERN = 6,
    BATTLE_SKILL_TARGET_CELL_MASK = 0x38,
    BATTLE_TARGET_PATTERN_SINGLE = 1
};

/* Cursor position and allowed row interval for the selected target side. */
typedef struct BattleTargetCursorBounds {
    u8 flags;
    u8 unk1;
    s8 row;
    s8 column;
    u8 firstRow;
    u8 lastRow;
    u8 unk6[3];
    u8 side;
} BattleTargetCursorBounds;

/* Byte offsets used while filtering the active combatant's command menu. */
enum BattleCommandOffset {
    BATTLE_COMMAND_ENABLED_MASK = 0x1b0,
    BATTLE_COMMAND_CONFIGURED_MASK = 0x1b6,
    BATTLE_COMMAND_ACTOR_ID = 0x90,
    BATTLE_COMMAND_ACTOR_DATA = 0x118,
    BATTLE_COMMAND_STATUS_FLAGS = 0x78,
    BATTLE_COMMAND_SELECTABLE_MASK = 0x1b8,
    BATTLE_COMMAND_SELECTION_INDEX = 0xb2, BATTLE_COMMAND_SELECTION_KIND = 0xbc,
    BATTLE_COMMAND_SKILL_SCROLL_OFFSET = 0xce,
    BATTLE_COMMAND_ACTOR_MP = 12, BATTLE_COMMAND_ACTOR_GAUGE = 0x5a,
    BATTLE_COMMAND_SKILL_MP_COST = 28
};
/* Selected action pointer in the command UI and its target-cell bit mask. */
enum BattleSelectedActionLayout {
    BATTLE_COMMAND_SELECTED_ACTION = 0xc0,
    BATTLE_SELECTED_ACTION_TARGET_MASK = 0x38
};

/* Signed MP adjustment stored in a selected action, applied when undoing it. */
enum { BATTLE_SELECTED_ACTION_MP_ADJUSTMENT = 0x1c };
/* Skill target kind 1 is mirrored in bit 1 of the action's halfword flags. */
enum BattleSkillActionLayout {
    BATTLE_SKILL_TARGET_KIND = 0x14,
    BATTLE_SKILL_TARGET_KIND_1 = 1,
    BATTLE_SKILL_ACTION_FLAGS = 0xe,
    BATTLE_SKILL_ACTION_TARGET_KIND_1 = 2
};
/* Persistent party-slot flags use one bit for each of the three party slots. */
enum BattlePartySlotFlag {
    BATTLE_PARTY_SLOT_FLAGS = 0x33,
    BATTLE_PARTY_FLAG_READ = 0,
    BATTLE_PARTY_FLAG_WRITE = 1,
    BATTLE_PARTY_SLOT_COUNT = 3
};
enum BattleCommandMask {
    BATTLE_COMMAND_SKILLS = 2,
    BATTLE_COMMAND_ITEMS = 8
};

/* Battle fog animation selects an offset into the fog-density table. */
enum BattleFogPulseLayout {
    BATTLE_FOG_FLAGS = 0x14,
    BATTLE_FOG_RESET_VALUE = 0x18,
    BATTLE_FOG_TABLE_INDEX = 0x1a,
    BATTLE_FOG_ENABLED = 1,
    BATTLE_FOG_DESCENDING = 2,
    BATTLE_FOG_MAX_INDEX = 15,
    BATTLE_FOG_STATE_BYTES = 0x3c, BATTLE_FOG_DENSITY_TABLE = 0x1c,
    BATTLE_FOG_DENSITY_WORDS = 8,
    /* RGB555 white with maximum fog alpha (31). */
    BATTLE_FOG_COLOR = 0x1f7fff
};

#endif
