#ifndef ACTOR_ROW_UI_H
#define ACTOR_ROW_UI_H
/* Sprite group keys for actor rows cycle through 500..600. */
/* The battle HUD owns ten text assets and their corresponding drawing surfaces. */
/* Text slots can load skill names or item names. */
enum BattleHudTextKind {
    BATTLE_HUD_TEXT_SKILL_NAMES = 0, BATTLE_HUD_TEXT_ITEM_NAMES = 1
};
enum BattleHudTextCleanup {
    BATTLE_HUD_TEXT_SLOT_COUNT = 10, BATTLE_HUD_SURFACE_DESTROY = 0xc
};
/* HUD template nodes retain the source table's unidentified words. */
enum BattleHudTemplateLayout {
    HUD_TEMPLATE_BYTES = 0x44, HUD_TEMPLATE_LIST = 0x84,
    HUD_DEFAULT_TEMPLATE_COUNT = 94, HUD_TEMPLATE_WORDS = 8
};
/* Preserve the complete default template table for the original stack copy. */
typedef struct BattleHudTemplateTable {
    unsigned int data[HUD_DEFAULT_TEMPLATE_COUNT * HUD_TEMPLATE_WORDS];
} BattleHudTemplateTable;
/* Row-list nodes own a sprite group and refer back to the battle turn entry. */
enum ActorRowNodeLayout {
    ACTOR_ROW_NODE_SIZE = 0x1c, ACTOR_ROW_NODE_NEXT = 4,
    ACTOR_ROW_NODE_SPRITE_GROUP = 8, ACTOR_ROW_NODE_TURN_ENTRY = 0xc,
    ACTOR_ROW_NODE_INDEX = 0x10, ACTOR_ROW_NODE_STATE = 0x14,
    ACTOR_ROW_NODE_SECONDARY_STATE = 0x15, ACTOR_ROW_NODE_LIST = 0x9c
};
enum ActorRowLayout {
    ACTOR_ROW_HEIGHT = 19,
    ACTOR_ROW_KEY_BASE = 500,
    ACTOR_ROW_KEY_LAST_INDEX = 100,
    ACTOR_ROW_SCROLL_OFFSET = 0xb6,
    ACTOR_ROW_NEXT_KEY_OFFSET = 0xc8,
    ACTOR_ROW_CACHED_Y_OFFSET = 0x6c,
    ACTOR_ROW_LAYOUT_FLAGS_OFFSET = 0x72,
    ACTOR_ROW_BASE_SCROLL_OFFSET = 0x78,
    ACTOR_ROW_POSITION_DIRTY_OFFSET = 0xb4,
    ACTOR_ROW_SCROLL_ADJUST_OFFSET = 0xc2,
    ACTOR_ROW_KIND0_X_OFFSET = 0xd4,
    ACTOR_ROW_KIND1_X_OFFSET = 0xd6,
    ACTOR_ROW_FORCE_LAYOUT = 0x200,
    ACTOR_ROW_LAYOUT_CAPACITY = 24,
    ACTOR_ROW_VISIBLE_COUNT = 11,
    ACTOR_ROW_ICON_Y_OFFSET = 3,
    ACTOR_ROW_RESTORE_GROUP_OFFSET = 0xce,
    ACTOR_ROW_RESTORE_ICON_OFFSET = 0xd0,
    ACTOR_ROW_RESTORE_TURN_OFFSET = 0xd1,
    ACTOR_ROW_TURN_ROW_OFFSET = 0x14,
    ACTOR_ROW_ACTOR_ICON_OFFSET = 0x114,
    ACTOR_ROW_FRAME_TAG = 13, ACTOR_ROW_ICON_TAG = 6,
    ACTOR_ROW_MARKER_TAG = 2,
    ACTOR_ROW_TURN_DIGIT_BASE = 0x55,
    ACTOR_ROW_TURN_OVERFLOW_SPRITE = 0x5f,
    ACTOR_ROW_TURN_DIGIT_TAG = 0x7c,
    ACTOR_ROW_TURN_OVERFLOW_TAG = 0x7d
};
/* Known fields in a battle turn-list entry; remaining fields are unidentified. */
typedef struct ActorRowTurnEntry {
    u32 actorAddress;
    u8 unk_04[0x10];
    void *row;
    u32 unk_18;
    struct ActorRowTurnEntry *next;
} ActorRowTurnEntry;

enum ActorRowMode {
    ACTOR_ROW_MODE_DEFAULT = 0,
    ACTOR_ROW_MODE_SIDE = 1,
    ACTOR_ROW_MODE_SHIFTED = 3,
    ACTOR_ROW_LIST_LIMIT = 10
};
/* Two linked HUD sprites share group 0x24 and layout preset 5. */
enum BattleHudPairConstants {
    HUD_PAIR_CREATE = 0, HUD_PAIR_MOVE = 1, HUD_PAIR_DESTROY = 2,
    HUD_PAIR_GROUP = 0x24, HUD_PAIR_BASE_X = 0x56,
    HUD_PAIR_FIRST_SPRITE = 0x61, HUD_PAIR_SECOND_SPRITE = 0x62,
    HUD_PAIR_FIRST_TAG = 0x7f, HUD_PAIR_SECOND_TAG = 0x80,
    HUD_PAIR_LAYOUT = 5, HUD_PAIR_GROUP_ANCHOR = 2,
    HUD_PAIR_GROUP_CHILD = 4
};
#endif
