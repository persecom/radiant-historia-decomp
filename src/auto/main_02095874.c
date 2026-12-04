/* 14 functions from 0x02095874 to 0x02096740 (main), found by ds-decomp. */
#include "common.h"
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

/* Scroll active action overlays upward until each reaches its row position. */
void func_02095874(void) {
    u8 *spriteGroup;
    u8 *entry;
    u16 rowIndex = 0;
    entry = func_02095198();
    while (entry != NULL) {
        if (*(u8 *)(entry + ACTION_SCROLL_ACTIVE) == 1) {
            spriteGroup = *(u8 **)(entry + ACTION_SCROLL_GROUP);
            if (*(s16 *)(spriteGroup + UI_SPRITE_GROUP_Y) != rowIndex * ACTION_SCROLL_ROW_HEIGHT) {
                func_02093358(*(u16 *)spriteGroup, 0, ACTION_SCROLL_STEP);
                func_02093424(spriteGroup, 1);
            }
            rowIndex++;
            if (rowIndex > ACTION_SCROLL_LAST_ROW) {
                return;
            }
        }
        entry = *(u8 **)(entry + ACTION_SCROLL_NEXT);
    }
}

void func_0209368c(u16,s32,s32);
void func_020958f8(void) {
    /* Update visible party HUD sprite palettes using each entry's blink phase. */
    u8 *partyNode;
    u16 groupKey = 0;
    partyNode = *(u8 **)(data_02160090 + 8);
    s32 minY = -32, minX = -64, zero = 0, enemyPalette = 2, normalPalette = 0, blinkPalette = 1;
    while (partyNode) {
        u8 *hud = *(u8 **)(partyNode + 20);
        u8 *actor;
        s32 visible = 0;
        actor = *(u8 **)partyNode;
        if (hud) {
            u8 *spriteGroup = *(u8 **)(hud + 8);
            if (spriteGroup) {
                s32 x = *(s16 *)(spriteGroup + 12), y = *(s16 *)(spriteGroup + 14);
                groupKey = *(u16 *)spriteGroup;
                if (x > minX && x < 256 && y > minY && y < 192) visible = 1;
            }
        }
        if ((partyNode[PARTY_HUD_BLINK_FLAGS] & PARTY_HUD_BLINK_ALTERNATE) || (partyNode[PARTY_HUD_BLINK_FLAGS] & PARTY_HUD_BLINK_NORMAL)) {
            ++*(volatile s8 *)(partyNode + PARTY_HUD_BLINK_TIMER);
            *(volatile s8 *)(partyNode + PARTY_HUD_BLINK_TIMER) = *(volatile s8 *)(partyNode + PARTY_HUD_BLINK_TIMER) % PARTY_HUD_BLINK_PERIOD;
        } else partyNode[PARTY_HUD_BLINK_TIMER] = zero;
        if ((partyNode[PARTY_HUD_BLINK_FLAGS] & PARTY_HUD_BLINK_ALTERNATE) && *(volatile s8 *)(partyNode + PARTY_HUD_BLINK_TIMER) > PARTY_HUD_BLINK_HALF_PERIOD) {
            if (visible) {
                func_0209368c(groupKey, blinkPalette, blinkPalette);
                func_0209368c(groupKey, blinkPalette, 2);
                func_0209368c(groupKey, blinkPalette, 3);
            }
        } else if (!(partyNode[PARTY_HUD_BLINK_FLAGS] & PARTY_HUD_BLINK_NORMAL) || *(volatile s8 *)(partyNode + PARTY_HUD_BLINK_TIMER) <= PARTY_HUD_BLINK_HALF_PERIOD) {
            if (visible) {
                if (**(u8 **)(actor + BATTLE_ACTOR_UNIT) == 0) {
                    func_0209368c(groupKey, normalPalette, 1);
                    func_0209368c(groupKey, normalPalette, 2);
                    func_0209368c(groupKey, normalPalette, 3);
                } else {
                    func_0209368c(groupKey, enemyPalette, 1);
                    func_0209368c(groupKey, enemyPalette, enemyPalette);
                    func_0209368c(groupKey, enemyPalette, 3);
                }
            }
        }
        partyNode = *(u8 **)(partyNode + 0x1c);
    }
}

/* Create the action icon, value display, and four digit sprites for an entry. */
void func_02095a9c(u8 *entry, u8 *action, s32 valueSlot, s32 variant) {
    s32 groupId; u16 digit; s32 x, y; u8 *group; s32 spriteId; s32 digitBase;
    if (!entry) return;
    group = *(u8 **)(entry + ACTION_OVERLAY_GROUP); groupId = *(u16 *)group;
    if (entry[ACTION_OVERLAY_FLAGS] & ACTION_OVERLAY_CREATED) return;
    entry[ACTION_OVERLAY_FLAGS] |= ACTION_OVERLAY_CREATED;
    y = *(s16 *)(group + UI_SPRITE_GROUP_Y); x = *(s16 *)(group + UI_SPRITE_GROUP_X);
    func_020938b0(func_020936f8(0x53, groupId, x, (s16)(y - 16), 4, 4, 16), 1, 16);
    func_020938b0(func_020936f8(0x54, groupId, x, y, 4, 4, 18), 1, 18);
    if (action[0] == 2) { if (variant == 1) spriteId = 0x21; else spriteId = 0x20; }
    else if (action[0] == 5) spriteId = 0x22;
    else if (action[0] == 3) spriteId = 0x23;
    else if (action[0] == 4 || action[0] == 1) spriteId = 0x25;
    else if (action[0] == 6) spriteId = 0x24;
    else if (action[0] == 0) spriteId = 0x24;
    else if (action[0] == 9) spriteId = 0x20;
    func_020938b0(func_020936f8(spriteId, groupId, x, y, 3, 4, ACTION_OVERLAY_VALUE_TAG), 1, ACTION_OVERLAY_VALUE_TAG);
    if (action[0] == 2 || action[0] == 3 || action[0] == 4 || action[0] == 6) { func_02094990(valueSlot, 0); func_0209491c(valueSlot, *(u16 *)(action + ACTION_OVERLAY_VALUE), 1); }
    else if (action[0] == 5) { func_02094990(valueSlot, 1); func_0209491c(valueSlot, *(u16 *)(action + ACTION_OVERLAY_VALUE), 1); }
    digitBase = valueSlot * 4 + 0x2b;
    digit = 0;
    do {
        s32 tag = digit + ACTION_OVERLAY_DIGIT_TAG; void *spriteGroup;
        spriteGroup = func_020936f8((u16)(digit + digitBase), groupId, x, y, 3, 4, (u16)tag);
        func_020938b0(spriteGroup, 1, (u32)tag & 0xffff);
        digit++;
    } while (digit < ACTION_OVERLAY_DIGIT_COUNT);
}

#pragma opt_propagation off
/* Create an action overlay's frame and four tagged value sprites for the selected slot. */
void func_02095cb8(u8 *entry, s32 slot, s32 value) {
    s32 groupKey;
    u16 digitIndex;
    s32 x, y;
    u8 *group;
    if (!entry) return;
    group = *(u8 **)(entry + ACTION_OVERLAY_GROUP); groupKey = *(u16 *)group;
    if (entry[ACTION_OVERLAY_FLAGS] & ACTION_OVERLAY_CREATED) return;
    entry[ACTION_OVERLAY_FLAGS] |= ACTION_OVERLAY_CREATED; entry[ACTION_OVERLAY_FLAGS] |= ACTION_OVERLAY_SPECIAL; entry[ACTION_OVERLAY_SLOT] = slot;
    y = *(s16 *)(group + UI_SPRITE_GROUP_Y); x = *(s16 *)(group + UI_SPRITE_GROUP_X);
    func_020938b0(func_020936f8(0x53, groupKey, x, (s16)(y - 16), 4, 4, 16), 1, 16);
    func_020938b0(func_020936f8(0x54, groupKey, x, y, 4, 4, 18), 1, 18);
    func_020938b0(func_020936f8(0x26, groupKey, x, y, 3, 4, ACTION_OVERLAY_VALUE_TAG), 1, ACTION_OVERLAY_VALUE_TAG);
    digitIndex = 0;
    func_02094990(slot, 0); func_0209491c(slot, value, 1);
    do {
        s32 tag = digitIndex + ACTION_OVERLAY_DIGIT_TAG;
        void *spriteGroup;
        spriteGroup = func_020936f8((u16)(digitIndex + (slot * 4 + 0x2b)), groupKey, x, y, 3, 4, (u16)tag);
        func_020938b0(spriteGroup, 1, (u16)(digitIndex + ACTION_OVERLAY_DIGIT_TAG));
        digitIndex++;
    } while (digitIndex < ACTION_OVERLAY_DIGIT_COUNT);
}
#pragma opt_propagation on
extern void func_02094990(s32,s32);
extern void func_0209491c(s32,s32,s32);
#pragma opt_propagation off
/* Rebuild a HUD entry's base sprite and four slot-specific sprites at its current position. */
void func_02095e34(u8 *entry) {
    s32 groupKey;
    u16 spriteIndex;
    s32 x, y;
    u8 *spriteGroup;
    if (!entry) return;
    spriteGroup = *(u8 **)(entry + 8);
    groupKey = *(u16 *)spriteGroup;
    entry[0x16] &= 0xfb;
    x = *(s16 *)(spriteGroup + 0xc);
    y = *(s16 *)(spriteGroup + 0xe);
    func_02093510(spriteGroup, 7);
    func_02093510(spriteGroup, 0x77);
    func_02093510(spriteGroup, 0x78);
    func_02093510(spriteGroup, 0x79);
    func_02093510(spriteGroup, 0x7a);
    func_020938b0(func_020936f8(0x20, groupKey, x, y, 3, 4, 7), 1, 7);
    spriteIndex = 0;
    func_02094990(entry[0x18], 0);
    func_0209491c(entry[0x18], 0x6f, 1);
    do {
        s32 tag = spriteIndex + 0x77;
        void *group;
        group = func_020936f8((u16)(spriteIndex + (entry[0x18] * 4 + 0x2b)), groupKey, x, y, 3, 4, (u16)tag);
        func_020938b0(group, 1, (u16)(spriteIndex + 0x77));
        spriteIndex++;
    } while (spriteIndex < 4);
}
#pragma opt_propagation on
/* Remove an entry's action overlay frame, value icon, and four digit sprites. */
void func_02095f68(u8 *entry) {
    u8 *spriteGroup;
    if (entry == NULL) {
        return;
    }
    spriteGroup = *(u8 **)(entry + ACTION_OVERLAY_GROUP);
    if ((*(u8 *)(entry + ACTION_OVERLAY_FLAGS) & ACTION_OVERLAY_CREATED) == 0) {
        return;
    }
    func_02093510(spriteGroup, 0x10);
    func_02093510(spriteGroup, 0x12);
    func_02093510(spriteGroup, ACTION_OVERLAY_VALUE_TAG);
    func_02093510(spriteGroup, ACTION_OVERLAY_DIGIT_TAG);
    func_02093510(spriteGroup, ACTION_OVERLAY_DIGIT_TAG + 1);
    func_02093510(spriteGroup, ACTION_OVERLAY_DIGIT_TAG + 2);
    func_02093510(spriteGroup, ACTION_OVERLAY_DIGIT_TAG + 3);
    *(u8 *)(entry + ACTION_OVERLAY_FLAGS) &= 0xfe;
}

#pragma opt_lifetimes off
