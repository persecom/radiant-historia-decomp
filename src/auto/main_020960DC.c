/* 14 functions from 0x02095874 to 0x02096740 (main), found by ds-decomp. */
#include "common.h"
#include "actor_row_ui.h"
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
extern u8 *data_02160090;

extern u8 *data_02160110;
extern void *func_02093658(u16);
extern void func_02093424(void *, s32);
extern u8 *func_02095198(void);
extern void func_02093358(u16, s32, s32);
extern void func_02093510(void *, s32);
extern u8 func_020329d8(void);
extern void func_0209353c(s32, s32, s16);
extern void *func_020936f8(s32, s32, s32, s32, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);

void func_0209368c(u16,s32,s32);

#pragma opt_propagation off

#pragma opt_propagation on
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_lifetimes off

void func_020960dc(void) {
    func_02093424(func_02093658(0x1e), 0);
}

/* Restore the cached actor row's normal icons after its temporary display ends. */
void func_020960f4(void) {
    u8 *spriteGroup;
    s32 y, x;
    s32 groupKey = *(s16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET);
    if (groupKey == -1) return;
    spriteGroup = func_02093658((u16)groupKey);
    if (spriteGroup) {
        x = *(s16 *)(spriteGroup + 0xc); y = *(s16 *)(spriteGroup + 0xe);
        func_020938b0(func_020936f8(14, *(u16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET), x, y, 3, 2, 13), 1, 13);
        func_020938b0(func_020936f8(16, *(u16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET), x, y, 4, 4, 2), 1, 2);
        func_020938b0(func_020936f8((u16)(data_02160110[ACTOR_ROW_RESTORE_ICON_OFFSET] + 1), *(u16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET), x, y, 2, 4, 6), 1, 6);
    }
    *(s16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET) = -1;
}

void func_020961f8(u8 *turnEntry) {
    u8 *spriteGroup = *(u8 **)(*(u8 **)(turnEntry + ACTOR_ROW_TURN_ROW_OFFSET) + ACTOR_ROW_NODE_SPRITE_GROUP);
    u8 *actor = *(u8 **)turnEntry;
    /* Cache the actor row's identity and turn position, then remove its normal icons. */
    *(u16 *)(data_02160110 + ACTOR_ROW_RESTORE_GROUP_OFFSET) = *(u16 *)spriteGroup;
    data_02160110[ACTOR_ROW_RESTORE_ICON_OFFSET] = actor[ACTOR_ROW_ACTOR_ICON_OFFSET];
    data_02160110[ACTOR_ROW_RESTORE_TURN_OFFSET] = ((u8 (*)(u8 *))func_020329d8)(turnEntry);
    func_02093510(spriteGroup, ACTOR_ROW_FRAME_TAG);
    func_02093510(spriteGroup, ACTOR_ROW_ICON_TAG);
    func_02093510(spriteGroup, ACTOR_ROW_MARKER_TAG);
}

/* Rebuild each actor row's turn-number badge from its current list position. */
void func_0209625c(void) {
    u8 *turnEntry;
    u16 rowIndex = 0;
    turnEntry = *(u8 **)(data_02160090 + 8);
    while (turnEntry) {
        u8 *row = *(u8 **)(turnEntry + 0x14);
        if (row) {
            u8 *spriteGroup = *(u8 **)(row + 8);
            s32 x, y;
            u16 groupKey;
            func_02093510(spriteGroup, ACTOR_ROW_TURN_DIGIT_TAG); func_02093510(spriteGroup, ACTOR_ROW_TURN_OVERFLOW_TAG);
            x = *(s16 *)(spriteGroup + 0xc); y = *(s16 *)(spriteGroup + 0xe); groupKey = *(u16 *)spriteGroup;
            if (rowIndex + 1 <= 9) func_020938b0(func_020936f8((u16)((rowIndex + 1) % 10 + ACTOR_ROW_TURN_DIGIT_BASE), groupKey, x, y, 0, 4, ACTOR_ROW_TURN_DIGIT_TAG), 1, ACTOR_ROW_TURN_DIGIT_TAG);
            else func_020938b0(func_020936f8(ACTOR_ROW_TURN_OVERFLOW_SPRITE, groupKey, x, y, 0, 4, ACTOR_ROW_TURN_OVERFLOW_TAG), 1, ACTOR_ROW_TURN_OVERFLOW_TAG);
        }
        rowIndex++; turnEntry = *(u8 **)(turnEntry + 0x1c);
    }
}

extern u8 *func_020935ec(void *, s32);
void func_02096360(s32 showReplacement) {
    /* Replace flagged party HUD values with a marker, or restore their sprites. */
    u8 *partyNode = *(u8 **)(data_02160090 + 8);

    while (partyNode != NULL) {
        u8 *hud = *(u8 **)(partyNode + 0x14);
        if (hud != NULL) {
            u8 *spriteGroup = *(u8 **)(hud + 8);
            s16 x = *(s16 *)(spriteGroup + 0xc);
            s16 y = *(s16 *)(spriteGroup + 0xe);
            u16 groupKey = *(u16 *)(spriteGroup + 0);

            if (showReplacement != 0) {
                if (*(u32 *)(*(u8 **)partyNode + 0x80) & PARTY_HUD_REPLACEMENT_ACTOR_FLAG) {
                    u8 *replacementGroup = (u8 *)func_020936f8(PARTY_HUD_REPLACEMENT_SPRITE, groupKey, x, y, 0, 4, PARTY_HUD_REPLACEMENT_TAG);
                    func_020938b0(replacementGroup, 1, PARTY_HUD_REPLACEMENT_TAG);
                    if (func_020935ec(replacementGroup, 0x77) != NULL) {
                        *(u32 *)(func_020935ec(replacementGroup, 0x77) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                        *(u32 *)(func_020935ec(replacementGroup, 0x78) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                        *(u32 *)(func_020935ec(replacementGroup, 0x79) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                        *(u32 *)(func_020935ec(replacementGroup, 0x7a) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                        *(u32 *)(func_020935ec(replacementGroup, 0x10) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                        *(u32 *)(func_020935ec(replacementGroup, 0x12) + PARTY_HUD_WIDGET_VISIBLE) = 0;
                    }
                }
            } else {
                func_02093510(spriteGroup, PARTY_HUD_REPLACEMENT_TAG);
                if (func_020935ec(spriteGroup, 0x77) != NULL) {
                    u8 *lastSprite;
                    *(u32 *)(func_020935ec(spriteGroup, 0x77) + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    *(u32 *)(func_020935ec(spriteGroup, 0x78) + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    *(u32 *)(func_020935ec(spriteGroup, 0x79) + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    *(u32 *)(func_020935ec(spriteGroup, 0x7a) + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    *(u32 *)(func_020935ec(spriteGroup, 0x10) + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    lastSprite = func_020935ec(spriteGroup, 0x12);
                    if (lastSprite != NULL) {
                        *(u32 *)(lastSprite + PARTY_HUD_WIDGET_VISIBLE) = 1;
                    }
                }
            }
        }
        partyNode = *(u8 **)(partyNode + 0x1c);
    }
}

#pragma opt_propagation on
void func_02096504(u8 *hud, s32 unused, s32 partyIndex) {
    /* Create the party member's HUD sprites and four value widgets once. */
    u8 *spriteGroup;
    s32 groupKey;
    u16 valueIndex;
    s32 x, y;
    s32 spriteBase;
    if (!hud) return;
    spriteGroup = *(u8 **)(hud + PARTY_HUD_SPRITE_GROUP);
    groupKey = *(u16 *)spriteGroup;
    if (hud[PARTY_HUD_WIDGET_FLAGS] & PARTY_HUD_WIDGETS_CREATED) return;
    hud[PARTY_HUD_WIDGET_FLAGS] |= PARTY_HUD_WIDGETS_CREATED;
    y = *(s16 *)(spriteGroup + PARTY_HUD_GROUP_Y);
    x = *(s16 *)(spriteGroup + PARTY_HUD_GROUP_X);
    func_020938b0(func_020936f8(0x53, groupKey, x, (s16)(y - 16), 4, 4, 16), 1, 16);
    func_020938b0(func_020936f8(0x54, groupKey, x, y, 4, 4, 18), 1, 18);
    func_020938b0(func_020936f8(0x25, groupKey, x, y, 3, 4, 7), 1, 7);
    valueIndex = 0;
    func_02094990(partyIndex, 0);
    func_0209491c(partyIndex, 8, 1);
    spriteBase = partyIndex * 4 + PARTY_HUD_VALUE_SPRITE_BASE;
    do {
        u32 tag = valueIndex + PARTY_HUD_VALUE_TAG_BASE;
        void *group = func_020936f8((u16)(valueIndex + spriteBase), groupKey, x, y, 3, 4, (u16)(tag & 0xffff));
        func_020938b0(group, 1, (u16)tag);
        valueIndex++;
    } while (valueIndex < PARTY_HUD_VALUE_COUNT);
}
#pragma opt_propagation on
extern void *func_020936f8(s32, s32, s32, s32, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);
extern void func_020932a8(s32, s16);
extern void func_02093444(s32);
void func_02096670(s32 command, s16 xOffset) {
    /* Create, move horizontally, or destroy the paired battle HUD sprite group. */
    if (command == HUD_PAIR_CREATE) {
        void *spriteGroup;
        spriteGroup = func_020936f8(HUD_PAIR_FIRST_SPRITE, HUD_PAIR_GROUP, HUD_PAIR_BASE_X, 0, 0, HUD_PAIR_GROUP_ANCHOR, HUD_PAIR_FIRST_TAG);
        func_020938b0(spriteGroup, HUD_PAIR_LAYOUT, HUD_PAIR_FIRST_TAG);
        spriteGroup = func_020936f8(HUD_PAIR_SECOND_SPRITE, HUD_PAIR_GROUP, HUD_PAIR_BASE_X, 0, 0, HUD_PAIR_GROUP_CHILD, HUD_PAIR_SECOND_TAG);
        func_020938b0(spriteGroup, HUD_PAIR_LAYOUT, HUD_PAIR_SECOND_TAG);
    } else if (command == HUD_PAIR_MOVE) {
        func_020932a8(HUD_PAIR_GROUP, (s16)(xOffset + HUD_PAIR_BASE_X));
    } else if (command == HUD_PAIR_DESTROY) {
        func_02093444(HUD_PAIR_GROUP);
    }
}

