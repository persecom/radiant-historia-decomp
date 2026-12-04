#ifndef UI_SPRITE_NODE_H
#define UI_SPRITE_NODE_H
#include "common.h"

/* Flat records: source rectangle, display size, position, depth, texture, list, ID. */
typedef struct { s16 v[36]; } Init_02084828;

typedef struct UnkNode_02084a70 {
    u8 pad00[2]; /* s16 sprite ID */
    u8 unk02; /* visible */
    u8 unk03; /* texture index */
    s16 unk04, unk06; /* source x, y */
    s16 unk08, unk0a; /* source width, height */
    s16 unk0c, unk0e; /* screen x, y */
    s16 unk10, unk12; /* display width, height */
    s32 unk14, unk18; /* position offsets, 20.12 fixed point */
    s32 unk1c, unk20; /* size offsets, 20.12 fixed point */
    s16 unk24; /* depth */
    u8 unk26; /* polygon alpha, 0..31 */
    u8 pad27[3];
    s8 unk2a; /* shared x/y offset */
    u8 pad2b[5];
    struct UnkNode_02084a70 *next;
} UnkNode_02084a70;

/* Stable menu ordering uses seven one-based IDs; empty summaries have both bytes zero. */
typedef struct { u8 characterId, summaryByte; u32 nextExperience; } MenuCharacterSummary;
typedef struct { u8 bytes[7]; } MenuCharacterOrder;

/* Menu experience thresholds and per-character summary records. */
enum MenuExperienceLayout {
    MENU_EXPERIENCE_TABLE = 0x53d4, MENU_EXPERIENCE_NEXT = 0x53d8,
    MENU_EXPERIENCE_ROW_COUNT = 98, MENU_CHARACTER_COUNT = 7,
    MENU_CHARACTER_LIST = 0x608, MENU_CHARACTER_LIST_COUNT = 0x614,
    MENU_CHARACTER_ID = 0x618, MENU_CHARACTER_SUMMARY_BYTE = 0x619,
    MENU_CHARACTER_NEXT_EXPERIENCE = 0x61c
};
#endif
