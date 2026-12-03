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

#endif
