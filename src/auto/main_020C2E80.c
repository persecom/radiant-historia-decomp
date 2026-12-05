/* 24 functions from 0x020C2E80 to 0x020C3DF4 (main), found by ds-decomp. */
#include "common.h"
#include "ui_fade_sequence.h"
extern u16 data_021626a8,data_021628f8;

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u8 *data_02160090;
extern u8 *data_02160140;
extern u8 *data_0216013c;
extern void func_021167ac(void *, u32);
extern void func_021167f0(void *, void *);
extern void *func_020c2dd8(u32);
struct UnkB0 {
    s16 data[88];
};
extern const struct UnkB0 data_02144318;
struct Unk108 { s16 data[132]; };
extern const struct Unk108 data_021443c8;
extern void *func_020c3d24(void *);
extern void func_02116844(void *, void *);
extern void func_02116894(void *, void *, void *);
/* Exchange turn-order ranks and reposition the entries in the active list. */
void func_020c2e80(u8 *firstEntry, u8 *secondEntry) {
    u8 *secondNext = NULL;
    s32 adjacent;

    if (firstEntry == NULL || secondEntry == NULL) {
        return;
    }
    if (firstEntry[BATTLE_ORDER_GROUP] == secondEntry[BATTLE_ORDER_GROUP]) {
        u8 savedRank = firstEntry[BATTLE_ORDER_RANK];
        firstEntry[BATTLE_ORDER_RANK] = secondEntry[BATTLE_ORDER_RANK];
        secondEntry[BATTLE_ORDER_RANK] = savedRank;
    } else {
        u8 savedRank, savedGroup;
        *(u16 *)(firstEntry + BATTLE_ORDER_FLAGS) |= 1;
        *(u16 *)(secondEntry + BATTLE_ORDER_FLAGS) |= 1;
        savedRank = firstEntry[BATTLE_ORDER_RANK];
        firstEntry[BATTLE_ORDER_RANK] = secondEntry[BATTLE_ORDER_RANK];
        secondEntry[BATTLE_ORDER_RANK] = savedRank;
        savedGroup = firstEntry[BATTLE_ORDER_GROUP];
        firstEntry[BATTLE_ORDER_GROUP] = secondEntry[BATTLE_ORDER_GROUP];
        secondEntry[BATTLE_ORDER_GROUP] = savedGroup;
    }
    adjacent = 0;
    if (firstEntry == *(u8 **)(secondEntry + BATTLE_ORDER_PREV) || firstEntry == *(u8 **)(secondEntry + BATTLE_ORDER_NEXT)) {
        adjacent = 1;
    }
    if (adjacent == 1) {
        u8 *orderManager;
        secondNext = *(u8 **)(secondEntry + BATTLE_ORDER_NEXT);
        linked_list_remove(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        orderManager = data_02160090;
        if (firstEntry == NULL) {
            func_021167f0(orderManager + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        } else if (firstEntry == *(u8 **)(orderManager + BATTLE_ORDER_ACTIVE_LIST)) {
            func_02116844(orderManager + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        } else {
            func_02116894(orderManager + BATTLE_ORDER_ACTIVE_LIST, firstEntry, secondEntry);
        }
    } else if (adjacent == 0) {
        u8 *orderManager;
        secondNext = *(u8 **)(secondEntry + BATTLE_ORDER_NEXT);
        linked_list_remove(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        orderManager = data_02160090;
        if (firstEntry == NULL) {
            func_021167f0(orderManager + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        } else if (firstEntry == *(u8 **)(orderManager + BATTLE_ORDER_ACTIVE_LIST)) {
            func_02116844(orderManager + BATTLE_ORDER_ACTIVE_LIST, secondEntry);
        } else {
            func_02116894(orderManager + BATTLE_ORDER_ACTIVE_LIST, firstEntry, secondEntry);
        }
    }
    if (adjacent != 0) {
        return;
    }
    {
        u8 *orderManager;
        linked_list_remove(data_02160090 + BATTLE_ORDER_ACTIVE_LIST, firstEntry);
        orderManager = data_02160090;
        if (secondNext == NULL) {
            func_021167f0(orderManager + BATTLE_ORDER_ACTIVE_LIST, firstEntry);
        } else if (secondNext == *(u8 **)(orderManager + BATTLE_ORDER_ACTIVE_LIST)) {
            func_02116844(orderManager + BATTLE_ORDER_ACTIVE_LIST, firstEntry);
        } else {
            func_02116894(orderManager + BATTLE_ORDER_ACTIVE_LIST, secondNext, firstEntry);
        }
    }
}

void func_020c3020(void *actor) {
    /* Remove this actor's turns and ownerless turns, clearing display references before freeing them. */
    u8 *turn = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    u8 *nextTurn;
    u8 *display;
    while (turn != NULL) {
        nextTurn = *(u8 **)(turn + BATTLE_ORDER_NEXT);
        if (*(void **)(turn + BATTLE_ORDER_OBJECT) == actor || *(void **)(turn + BATTLE_ORDER_OBJECT) == NULL) {
            display = *(u8 **)(data_02160090 + BATTLE_ORDER_DISPLAY_LIST);
            while (display != NULL) {
                if (*(void **)(display + BATTLE_ORDER_DISPLAY_TURN) == turn) {
                    *(void **)(display + BATTLE_ORDER_DISPLAY_TURN) = NULL;
                }
                display = *(u8 **)(display + BATTLE_ORDER_DISPLAY_NEXT);
            }
            linked_list_remove((void **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST), turn);
            if (turn != NULL) {
                func_0210c5dc(turn);
            }
        }
        turn = nextTurn;
    }
}

/* Find the active turn-order entry with the requested group and rank. */
void *func_020c30b4(u8 groupId, u8 rank) {
    u8 *entry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    while (entry != NULL) {
        if (entry[BATTLE_ORDER_GROUP] == groupId && entry[BATTLE_ORDER_RANK] == rank) {
            return entry;
        }
        entry = *(u8 **)(entry + BATTLE_ORDER_NEXT);
    }
    return NULL;
}

/* Walk up to ten active turn entries without modifying the turn-order list. */
void func_020c30f8(void) {
    u8 *turnEntry = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    u8 visitedCount = 0;
    while (turnEntry != NULL) {
        visitedCount++;
        if (visitedCount > 9) {
            return;
        }
        turnEntry = *(u8 **)(turnEntry + BATTLE_ORDER_NEXT);
    }
}

/* Free an active turn entry and walk at most sixteen remaining entries. */
void func_020c3134(void *turnEntry) {
    u8 visitedCount;
    u8 *remainingTurn;
    linked_list_remove((void **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST), turnEntry);
    if (turnEntry != NULL) {
        func_0210c5dc(turnEntry);
    }
    visitedCount = 0;
    remainingTurn = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    while (remainingTurn != NULL) {
        visitedCount++;
        remainingTurn = *(u8 **)(remainingTurn + BATTLE_ORDER_NEXT);
        if (visitedCount > 15) {
            return;
        }
    }
}

/* Copy three words at offsets 4 through 0xc, then visit at most eleven active turns. */
void func_020c319c(u8 *destination, u8 *source) {
    u8 *turn;
    u8 visitedCount;
    *(u32 *)(destination + 4) = *(u32 *)(source + 4);
    *(u32 *)(destination + 8) = *(u32 *)(source + 8);
    *(u32 *)(destination + 0xc) = *(u32 *)(source + 0xc);
    turn = *(u8 **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST);
    visitedCount = 0;
    while (turn != NULL) {
        visitedCount++;
        turn = *(u8 **)(turn + BATTLE_ORDER_NEXT);
        if (visitedCount > BATTLE_ORDER_PREVIEW_COUNT) {
            return;
        }
    }
}

void func_020c31f0(void) {
    /* Move every active turn entry to the staged list. */
    u8 *turnEntry;
    u8 firstEntryOrdinal = 0;
    do {
        turnEntry = func_020c2dd8(firstEntryOrdinal);
        if (turnEntry != NULL) {
            linked_list_remove((void **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST), turnEntry);
            func_021167f0((void **)(data_02160090 + BATTLE_ORDER_STAGED_LIST), turnEntry);
        }
    } while (*(u16 *)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST + INTRUSIVE_LIST_COUNT) != 0);
}

/* Restore staged turns, advancing groups and numbering ranks within each group. */
void func_020c3244(u8 groupDecrement) {
    u8 *turn;
    s8 previousGroup = -1;
    u8 rank;
    if (*(u16 *)(data_02160090 + BATTLE_ORDER_STAGED_COUNT) == 0) {
        return;
    }
    do {
        turn = *(u8 **)(data_02160090 + BATTLE_ORDER_STAGED_LIST);
        turn[BATTLE_ORDER_GROUP] -= groupDecrement;
        if (previousGroup == -1) {
            rank = 1;
            previousGroup = (s8)turn[BATTLE_ORDER_GROUP];
        } else if (previousGroup != turn[BATTLE_ORDER_GROUP]) {
            previousGroup = (s8)turn[BATTLE_ORDER_GROUP];
            rank = 1;
        }
        turn[BATTLE_ORDER_RANK] = rank;
        rank++;
        linked_list_remove((void **)(data_02160090 + BATTLE_ORDER_STAGED_LIST), turn);
        func_021167f0((void **)(data_02160090 + BATTLE_ORDER_ACTIVE_LIST), turn);
    } while (*(u16 *)(data_02160090 + BATTLE_ORDER_STAGED_COUNT) != 0);
}

extern void *func_020c2584(void *, s32);
/* Accumulate an actor's excess speed and queue an extra turn when it exceeds 50. */
void func_020c32e8(void *actor, s16 excessSpeed, u8 turnGroup) {
    u8 *node = *(u8 **)(data_02160090 + BATTLE_ORDER_EXCESS_LIST);
    while (node != NULL) {
        if (*(void **)(node + BATTLE_EXCESS_ACTOR) == actor) {
            break;
        }
        node = *(u8 **)(node + BATTLE_EXCESS_NEXT);
    }
    if (node == NULL) {
        node = (u8 *)func_0210c594(BATTLE_EXCESS_NODE_SIZE, data_02155c3c);
        *(s16 *)node = excessSpeed;
        *(void **)(node + BATTLE_EXCESS_ACTOR) = actor;
        func_021167f0((void **)(data_02160090 + BATTLE_ORDER_EXCESS_LIST), node);
    } else {
        *(u16 *)node = *(s16 *)node + excessSpeed;
        s32 accumulatedSpeed = *(volatile s16 *)node;
        if (accumulatedSpeed > BATTLE_EXTRA_TURN_THRESHOLD) {
            *(s16 *)node = accumulatedSpeed - BATTLE_EXTRA_TURN_THRESHOLD;
            if (data_02160090[BATTLE_ORDER_SUPPRESS_EXTRA_TURNS] != 1) {
                u8 *extraTurn = (u8 *)func_020c2584(actor, 0);
                extraTurn[BATTLE_ORDER_GROUP] = turnGroup;
                extraTurn[BATTLE_ORDER_TIE_BREAK] = 0;
                extraTurn[BATTLE_ORDER_NEEDS_NORMALIZATION] = 0;
                *(u16 *)(extraTurn + BATTLE_ORDER_FLAGS) |= 1;
                func_021167f0((void **)(data_02160090 + BATTLE_ORDER_PENDING_LIST), extraTurn);
            }
        }
    }
}

void func_020c33d4(void) {
}

/* Draw a textured quad with translation and X/Z scaling, restoring the matrix afterward. */
void func_020c33d8(u32 *translation, s32 textureX, s32 textureY, s32 textureWidth, s32 textureHeight, u32 scaleX, u32 scaleZ) {
    u32 textureLeft = (s16)(textureX >> 8);
    u32 textureTop = (s16)(textureY >> 8);
    u32 textureRight = ((textureX + textureWidth) << 20) >> 16;
    u32 textureBottom = ((textureY + textureHeight) << 20) >> 16;
    u32 translateX = translation[0];
    u32 translateY = translation[1];
    u32 translateZ = translation[2];
    *(volatile u32 *)GX_REG_MTX_PUSH = 0;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateX;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateY;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateZ;
    *(volatile u32 *)GX_REG_MTX_SCALE = scaleX << 12;
    *(volatile u32 *)GX_REG_MTX_SCALE = GX_FIXED_ONE;
    *(volatile u32 *)GX_REG_MTX_SCALE = scaleZ << 12;
    *(volatile u32 *)GX_REG_BEGIN = GX_PRIMITIVE_QUADS;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureLeft | ((u32)(u16)textureTop << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_BOTTOM;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureLeft | ((u32)(u16)textureBottom << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_TOP;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureRight | ((u32)(u16)textureBottom << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_TOP;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureRight | ((u32)(u16)textureTop << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_BOTTOM;
    *(volatile u32 *)GX_REG_END = 0;
    *(volatile u32 *)GX_REG_MTX_POP = 1;
}

void func_020c34c8(u32 *translation, s32 textureX, s32 textureY, s32 textureWidth, s32 textureHeight, u32 scaleX, u32 scaleZ, u16 color) {
    /* Draw the fixed quad with caller-supplied texture coordinates, translation, scale and color. */
    u32 textureLeft = (s16)(textureX >> 8);
    u32 textureTop = (s16)(textureY >> 8);
    u32 textureRight = ((textureX + textureWidth) << 20) >> 16;
    u32 textureBottom = ((textureY + textureHeight) << 20) >> 16;
    u32 translateX = translation[0];
    u32 translateY = translation[1];
    u32 translateZ = translation[2];
    *(volatile u32 *)GX_REG_MTX_PUSH = 0;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateX;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateY;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = translateZ;
    *(volatile u32 *)GX_REG_MTX_SCALE = scaleX << 12;
    *(volatile u32 *)GX_REG_MTX_SCALE = GX_FIXED_ONE;
    *(volatile u32 *)GX_REG_MTX_SCALE = scaleZ << 12;
    *(volatile u32 *)GX_REG_BEGIN = GX_PRIMITIVE_QUADS;
    *(volatile u32 *)GX_REG_COLOR = color;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureLeft | ((u32)(u16)textureTop << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_BOTTOM;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureLeft | ((u32)(u16)textureBottom << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_TOP;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureRight | ((u32)(u16)textureBottom << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_TOP;
    *(volatile u32 *)GX_REG_TEXCOORD = (u16)textureRight | ((u32)(u16)textureTop << 16);
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_BOTTOM;
    *(volatile u32 *)GX_REG_END = 0;
    *(volatile u32 *)GX_REG_MTX_POP = 1;
}

/* Draw a colored, untextured quad in the XZ plane at the supplied position. */
void func_020c35c4(u32 *position, u32 unused1, u32 unused2, u32 unused3, u32 unused4, u32 halfWidth, u32 halfDepth, u16 color, u32 unused8) {
    u32 x = position[0];
    u32 y = position[1];
    u32 z = position[2];
    *(volatile u32 *)0x40004a8 = 0;
    *(volatile u32 *)GX_REG_MTX_PUSH = 0;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = x;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = y;
    *(volatile u32 *)GX_REG_MTX_TRANSLATE = z;
    *(volatile u32 *)GX_REG_MTX_SCALE = halfWidth << 12;
    *(volatile u32 *)GX_REG_MTX_SCALE = GX_FIXED_ONE;
    *(volatile u32 *)GX_REG_MTX_SCALE = halfDepth << 12;
    *(volatile u32 *)GX_REG_BEGIN = GX_PRIMITIVE_QUADS;
    *(volatile u32 *)GX_REG_COLOR = color;
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_BOTTOM;
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_RIGHT_TOP;
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_TOP;
    *(volatile u32 *)GX_REG_VERTEX_XY = QUAD_VERTEX_LEFT_BOTTOM;
    *(volatile u32 *)GX_REG_END = 0;
    *(volatile u32 *)GX_REG_MTX_POP = 1;
}

/* Create the twelve UI quad sprites from the long preset table. */
void func_020c3660(void *spriteList) {
    struct Unk108 presets = data_021443c8;
    u16 spriteIndex;

    for (spriteIndex = 0; spriteIndex < UI_QUAD_SPRITE_LONG_PRESET_COUNT; spriteIndex++) {
        u16 presetOffset = spriteIndex * UI_QUAD_SPRITE_PRESET_FIELDS;
        u8 *sprite = (u8 *)func_020c3d24(spriteList);
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_X) = presets.data[presetOffset + 0];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_Y) = presets.data[presetOffset + 1];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_WIDTH) = presets.data[presetOffset + 2];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_HEIGHT) = presets.data[presetOffset + 3];
        *(s32 *)(sprite + UI_QUAD_SPRITE_X) = presets.data[presetOffset + 4];
        *(s32 *)(sprite + UI_QUAD_SPRITE_Y) = presets.data[presetOffset + 5];
        *(s32 *)(sprite + UI_QUAD_SPRITE_Z) = presets.data[presetOffset + 6];
        *(s16 *)(sprite + UI_QUAD_SPRITE_SOLID_WIDTH) = presets.data[presetOffset + 7];
        *(s16 *)(sprite + UI_QUAD_SPRITE_SOLID_HEIGHT) = presets.data[presetOffset + 8];
        *(s16 *)(sprite + UI_QUAD_SPRITE_RESOURCE) = presets.data[presetOffset + 9];
        *(s16 *)(sprite + UI_QUAD_SPRITE_ID) = presets.data[presetOffset + 10];
        sprite[UI_QUAD_SPRITE_ALPHA] = UI_FADE_OPACITY_MAX;
    }
}

void func_020c3738(void *spriteList) {
    /* Create the eight UI quad sprites from the short preset table. */
    struct UnkB0 presets = data_02144318;
    u16 spriteIndex;
    for (spriteIndex = 0; spriteIndex < UI_QUAD_SPRITE_SHORT_PRESET_COUNT; spriteIndex++) {
        u16 presetOffset = spriteIndex * UI_QUAD_SPRITE_PRESET_FIELDS;
        u8 *sprite = (u8 *)func_020c3d24(spriteList);
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_X) = presets.data[presetOffset + 0];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_Y) = presets.data[presetOffset + 1];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_WIDTH) = presets.data[presetOffset + 2];
        *(s16 *)(sprite + UI_QUAD_SPRITE_TEXTURE_HEIGHT) = presets.data[presetOffset + 3];
        *(s32 *)(sprite + UI_QUAD_SPRITE_X) = presets.data[presetOffset + 4];
        *(s32 *)(sprite + UI_QUAD_SPRITE_Y) = presets.data[presetOffset + 5];
        *(s32 *)(sprite + UI_QUAD_SPRITE_Z) = presets.data[presetOffset + 6];
        *(s16 *)(sprite + UI_QUAD_SPRITE_SOLID_WIDTH) = presets.data[presetOffset + 7];
        *(s16 *)(sprite + UI_QUAD_SPRITE_SOLID_HEIGHT) = presets.data[presetOffset + 8];
        *(s16 *)(sprite + UI_QUAD_SPRITE_RESOURCE) = presets.data[presetOffset + 9];
        *(s16 *)(sprite + UI_QUAD_SPRITE_ID) = presets.data[presetOffset + 10];
        sprite[UI_QUAD_SPRITE_ALPHA] = UI_FADE_OPACITY_MAX;
    }
}

/* Find a UI quad sprite by ID in the current manager's sprite list. */
void *func_020c3810(u16 spriteId) {
    u8 **spriteList = *(u8 ***)(data_02160140 + UI_QUAD_MANAGER_LIST);
    u8 *sprite = *spriteList;
    while (sprite != NULL) {
        if (*(u16 *)(sprite + UI_QUAD_SPRITE_ID) == spriteId) {
            return sprite;
        }
        sprite = *(u8 **)(sprite + UI_QUAD_SPRITE_NEXT);
    }
    return sprite;
}

extern void func_020c3da4(void *,u16,s32);
/* Advance paired UI fades and holds, allowing input to accelerate or finish the sequence. */
void func_020c3850(u8 *sequence) {
    int secondRevealState=5,zeroValue=0,oneValue=1;
    u8 *element;
    if(*(u32 *)(sequence+4)>=1 && *(u32 *)(sequence+4)<=6 && sequence[0x25]==0) {
        if((data_021626a8&1) || (data_021626a8&8) || data_021628f8!=0) sequence[0x25]=oneValue;
    }
    if(sequence[0x25]==1 && *(u32 *)(sequence+4)<=6 && *(u32 *)(sequence+4)>=3) {
        *(u32 *)(sequence+4)=11;
        sequence[0x25]=2;
        *(u32 *)(data_02160140+0x4c)=oneValue;
    }
    switch(*(u32 *)(sequence+4)) {
        case UI_FADE_INITIAL_DELAY: func_020c3da4(func_020c3810(4),11,zeroValue);
        func_020c3da4(func_020c3810(6),9,zeroValue);
        (*(volatile s16 *)(sequence+0x1c))++;
        if(*(volatile s16 *)(sequence+0x1c)>2) {
            *(volatile s16 *)(sequence+0x1c)=zeroValue;
            *(u32 *)(sequence+4)=oneValue;
        }
        break;
        case UI_FADE_SETUP: func_020c3da4(func_020c3810(0),3,zeroValue);
        func_020c3da4(func_020c3810(5),11,zeroValue);
        func_020c3da4(func_020c3810(3),1,zeroValue);
        func_020c3da4(func_020c3810(7),9,zeroValue);
        *(u32 *)(sequence+4)=2;
        break;
        case UI_FADE_FIRST_REVEAL: {
            int fadeStep=1;
            if(sequence[0x25]==1) fadeStep=3;
            element=func_020c3810(5);
            fadeStep*=2;
            *(volatile s8 *)(element+0x18)-=(s8)fadeStep;
            if(*(volatile s8 *)(element+0x18)<=1) {
                func_020c3da4(element,1,1);
                *(u32 *)(sequence+4)=3;
            }
            element=func_020c3810(7);
            *(volatile s8 *)(element+0x18)-=(s8)fadeStep;
            if(*(volatile s8 *)(element+0x18)<=1) func_020c3da4(element,1,1);
            break;
        }
        case UI_FADE_FIRST_HOLD: (*(volatile s16 *)(sequence+0x1c))++;
        if(*(volatile s16 *)(sequence+0x1c)>70) {
            *(volatile s16 *)(sequence+0x1c)=zeroValue;
            *(u32 *)(sequence+4)=4;
        }
        break;
        case UI_FADE_SWITCH_CONTENT: element=func_020c3810(5);
        *(volatile s8 *)(element+0x18)+=3;
        if(*(volatile s8 *)(element+0x18)>=2) func_020c3da4(element,1,0);
        if(*(volatile s8 *)(element+0x18)>=UI_FADE_OPACITY_MAX) {
            *(volatile s8 *)(element+0x18)=UI_FADE_OPACITY_MAX;
            func_020c3da4(func_020c3810(zeroValue),3,oneValue);
            func_020c3da4(func_020c3810(3),oneValue,oneValue);
            func_020c3da4(func_020c3810(oneValue),3,zeroValue);
            func_020c3da4(func_020c3810(2),oneValue,zeroValue);
            *(u32 *)(sequence+4)=secondRevealState;
        }
        element=func_020c3810(7);
        *(volatile s8 *)(element+0x18)+=3;
        if(*(volatile s8 *)(element+0x18)>=2) func_020c3da4(element,1,0);
        if(*(volatile s8 *)(element+0x18)>=UI_FADE_OPACITY_MAX) *(volatile s8 *)(element+0x18)=UI_FADE_OPACITY_MAX;
        break;
        case UI_FADE_SECOND_REVEAL: element=func_020c3810(5);
        *(volatile s8 *)(element+0x18)-=3;
        if(*(volatile s8 *)(element+0x18)<=1) {
            *(volatile s8 *)(element+0x18)=zeroValue;
            func_020c3da4(element,1,1);
        }
        element=func_020c3810(7);
        *(volatile s8 *)(element+0x18)-=3;
        if(*(volatile s8 *)(element+0x18)<=1) {
            *(volatile s8 *)(element+0x18)=zeroValue;
            func_020c3da4(element,1,1);
            *(u32 *)(sequence+4)=6;
        }
        break;
        case UI_FADE_SECOND_HOLD: (*(volatile s16 *)(sequence+0x1c))++;
        if(*(volatile s16 *)(sequence+0x1c)>70) {
            *(volatile s16 *)(sequence+0x1c)=zeroValue;
            *(u32 *)(sequence+4)=11;
        }
        break;
        case UI_FADE_FINISH: element=func_020c3810(5);
        *(volatile s8 *)(element+0x18)+=3;
        if(*(volatile s8 *)(element+0x18)>=UI_FADE_OPACITY_MAX) *(volatile s8 *)(element+0x18)=UI_FADE_OPACITY_MAX;
        func_020c3da4(element,1,0);
        element=func_020c3810(7);
        *(volatile s8 *)(element+0x18)+=3;
        if(*(volatile s8 *)(element+0x18)>=UI_FADE_OPACITY_MAX) *(volatile s8 *)(element+0x18)=UI_FADE_OPACITY_MAX;
        func_020c3da4(element,oneValue,zeroValue);
        (*(volatile s16 *)(sequence+0x1c))++;
        if(*(volatile s16 *)(sequence+0x1c)>16) {
            *(volatile s16 *)(sequence+0x1c)=zeroValue;
            *(u32 *)(data_02160140+0x4c)=oneValue;
        }
        break;
    }
}

void *func_020c3c78(void) {
    return func_0210c594(0x28, data_02155c3c);
}

void func_020c3c94(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Allocate an empty intrusive list for quad sprites, linked at offset 0x2c. */
void *func_020c3ca8(void) {
    void *spriteList = func_0210c594(UI_QUAD_SPRITE_LIST_SIZE, data_02155c3c);
    func_021167ac(spriteList, UI_QUAD_SPRITE_LINK);
    return spriteList;
}

extern void linked_list_remove(void *, void *);
void func_020c3cd4(void **list) {
    /* Unlink and free every list entry, then free the list header. */
    void *entry;
    while ((entry = *list) != NULL) {
        linked_list_remove(list, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

/* Allocate a cleared quad sprite with unit scale and append it to the sprite list. */
void *func_020c3d24(void *spriteList) {
    void *sprite = func_0210c594(UI_QUAD_SPRITE_SIZE, data_02155c3c);
    *(u32 *)((u8 *)sprite + UI_QUAD_SPRITE_SCALE_X) = UI_QUAD_SPRITE_UNIT_SCALE;
    *(u32 *)((u8 *)sprite + UI_QUAD_SPRITE_SCALE_Z) = UI_QUAD_SPRITE_UNIT_SCALE;
    func_021167f0(spriteList, sprite);
    return sprite;
}

/* Find a scene quad sprite by ID, returning NULL when none matches. */
void *func_020c3d64(u16 spriteId) {
    u8 **spriteList = *(u8 ***)(data_0216013c + UI_QUAD_SCENE_LIST);
    u8 *sprite = *spriteList;
    while (sprite != NULL) {
        if (*(u16 *)(sprite + UI_QUAD_SPRITE_ID) == spriteId) {
            return sprite;
        }
        sprite = *(u8 **)(sprite + UI_QUAD_SPRITE_NEXT);
    }
    return sprite;
}

/* Set, clear, or reset a quad sprite's flags when the sprite exists. */
void func_020c3da4(void *sprite, u16 flagMask, s32 operation) {
    if (sprite == NULL) {
        return;
    }
    switch (operation) {
    case UI_QUAD_FLAGS_SET:
        *(u16 *)((u8 *)sprite + UI_QUAD_SPRITE_FLAGS) |= flagMask;
        break;
    case UI_QUAD_FLAGS_CLEAR:
        *(u16 *)((u8 *)sprite + UI_QUAD_SPRITE_FLAGS) &= (u16)~flagMask;
        break;
    case UI_QUAD_FLAGS_RESET:
        *(u16 *)((u8 *)sprite + UI_QUAD_SPRITE_FLAGS) = 0;
        break;
    }
}

