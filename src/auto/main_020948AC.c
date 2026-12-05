/* 19 functions from 0x020948AC to 0x02095874 (main), found by ds-decomp. */
#include "common.h"
#include "actor_row_ui.h"
#include "sprite_manager.h"
extern u8 *data_02160244;
extern u8 *data_0216011c;
extern void func_02096670(s32,s16,s16);
extern void func_02096880(u32,s32,u32);
extern void func_02096ad4(s32,s32,s32);
extern void func_02096740(u32,s32);
extern s32 func_020dda2c(s32);
extern void func_02095770(void);
extern void func_02095874(void);
extern void func_020947a0(void);

extern u8 *data_02160110;
extern void func_020a9544(void *);
extern void func_0203bc34(void *, void *, u32, s32, s32, s32);
extern void func_020a8ab8(void *);
extern void *func_020a94b8(void *);
extern u8 data_021488b0[];
extern u8 data_021488bc[];
typedef BattleHudTemplateTable Unk_020949f4;
extern const Unk_020949f4 data_021413f0;
extern void func_020951e8();
extern void *func_02064cb8(u32);
extern void func_02032c80(void *, s32);
extern void linked_list_remove(void *, void *);
extern void func_020934ac(void *);
extern void func_0210c5dc(void *);
extern void func_020951b4(void);
extern void func_0209532c(void);
extern void func_02094a34(u32 *, s32, s32);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern void func_021167f0(void *, void *);
void func_020948ac(void) {
    /* Release every HUD text asset and drawing surface, clearing the stored handles. */
    u8 *textResources = data_02160110;
    u16 slot;
    for (slot = 0; slot < BATTLE_HUD_TEXT_SLOT_COUNT; slot++) {
        if (((void **)(textResources + BATTLE_TEXT_ASSETS))[slot] != NULL) {
            func_020a9544(((void **)(textResources + BATTLE_TEXT_ASSETS))[slot]);
            ((void **)(textResources + BATTLE_TEXT_ASSETS))[slot] = NULL;
        }
        if (((void **)(textResources + BATTLE_TEXT_SURFACES))[slot] != NULL) {
            (*(void (**)(void *))((u8 *)((void **)(textResources + BATTLE_TEXT_SURFACES))[slot] + BATTLE_HUD_SURFACE_DESTROY))(((void **)(textResources + BATTLE_TEXT_SURFACES))[slot]);
            ((void **)(textResources + BATTLE_TEXT_SURFACES))[slot] = NULL;
        }
    }
}

/* Clear a battle text slot, optionally render its message, and upload changed tiles. */
void func_0209491c(s32 slotIndex, u32 messageId, s32 showMessage) {
    u8 *textResources = data_02160110;
    u8 *surface = *(u8 **)(textResources + slotIndex * 4 + BATTLE_TEXT_SURFACES);
    void *textAsset = *(void **)(textResources + slotIndex * 4 + BATTLE_TEXT_ASSETS);
    if (showMessage == 0) {
        (*(void (**)(void *))(surface + 4))(surface);
        return;
    }
    (*(void (**)(void *))(surface + 4))(surface);
    func_0203bc34(textAsset, surface, messageId, 0, 1, 0);
    func_020a8ab8(surface);
}

void func_02094990(s32 slotIndex, s32 textKind) {
    /* Replace a HUD text slot's archive with skill names or item names. */
    u8 *textResources = data_02160110;
    func_020a9544(*(void **)(textResources + slotIndex * 4 + BATTLE_TEXT_ASSETS));
    if (textKind == BATTLE_HUD_TEXT_SKILL_NAMES) {
        *(void **)(textResources + slotIndex * 4 + BATTLE_TEXT_ASSETS) = func_020a94b8(data_021488b0);
    } else if (textKind == BATTLE_HUD_TEXT_ITEM_NAMES) {
        *(void **)(textResources + slotIndex * 4 + BATTLE_TEXT_ASSETS) = func_020a94b8(data_021488bc);
    }
}

void func_020949f4(void) {
    /* Populate the HUD list from all default templates. */
    BattleHudTemplateTable templates = data_021413f0;
    func_02094a34(templates.data, HUD_DEFAULT_TEMPLATE_COUNT, HUD_TEMPLATE_WORDS);
}

void func_02094a34(u32 *templates, s32 templateCount, s32 strideWords) {
    /* Allocate HUD template nodes, copy their configuration and append them to the HUD list. */
    s32 templateIndex;
    for (templateIndex = 0; templateIndex < templateCount; templateIndex++) {
        u8 *node = (u8 *)func_0210c594(HUD_TEMPLATE_BYTES, data_02155c3c);
        u32 *source = &templates[templateIndex * strideWords];
        *(u32 *)(node + 0x0) = 0;
        *(u32 *)(node + 0x4) = 0;
        *(u32 *)(node + 0x8) = 0;
        *(u32 *)(node + 0xc) = 0;
        *(u32 *)(node + 0x20) = source[0];
        *(u32 *)(node + 0x24) = source[1];
        *(u32 *)(node + 0x2c) = source[3];
        *(u32 *)(node + 0x28) = source[5];
        *(u32 *)(node + 0x30) = source[4];
        *(u32 *)(node + 0x14) = source[7];
        *(u32 *)(node + 0x18) = source[2];
        *(u8 *)(node + 0x34) = source[6];
        func_021167f0(data_02160110 + HUD_TEMPLATE_LIST, node);
    }
}

void *func_020f4d40(u16);
void *func_020f4c2c(u16);
/* Initialize the nine shared sprite affine presets used by the UI. */
void func_02094aec(void) {
    u16 presetIndex;
    for (presetIndex = 0; presetIndex < SPRITE_AFFINE_PRESET_COUNT; presetIndex++) {
        u8 *affine = func_020f4d40(presetIndex);
        if (affine == NULL) affine = func_020f4c2c(presetIndex);
        switch (presetIndex) {
        case 1: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x2000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x2000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1; break;
        case 2: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x2000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x1000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1; break;
        case 3: *(u16 *)(affine+SPRITE_AFFINE_ANGLE)=SPRITE_AFFINE_HALF_TURN;
            *(u32 *)(affine+SPRITE_AFFINE_ROTATION_DIRTY)=1; break;
        case 4: *(u16 *)(affine+SPRITE_AFFINE_ANGLE)=SPRITE_AFFINE_THREE_QUARTER_TURN;
            *(u32 *)(affine+SPRITE_AFFINE_ROTATION_DIRTY)=1; break;
        case 7: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x1800;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x1000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1; break;
        case 5: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x1000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x1000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1; break;
        case 6: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x2000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x1000;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1;
            *(u16 *)(affine+SPRITE_AFFINE_ANGLE)=SPRITE_AFFINE_HALF_TURN;
            *(u32 *)(affine+SPRITE_AFFINE_ROTATION_DIRTY)=1; break;
        case 8: *(u32 *)(affine+SPRITE_AFFINE_SCALE_X)=0x16a1;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_Y)=0x1281;
            *(u32 *)(affine+SPRITE_AFFINE_SCALE_DIRTY)=1; break;
        }
    }
}

/* Reset HUD scrolling and transient state, then rebuild the actor rows. */
void func_02094bf4(void) {
    u8 *hud = data_02160110;
    u16 previousFlags;
    *(u16 *)(hud + ACTOR_ROW_BASE_SCROLL_OFFSET) = 0;
    *(u32 *)(hud + 0x7c) = 0;
    *(u16 *)(hud + 0x76) = 0;
    *(u16 *)(hud + ACTOR_ROW_SCROLL_OFFSET) = 0;
    *(u16 *)(hud + 0xbc) = 0;
    *(u16 *)(hud + 0xba) = 0;
    *(u16 *)(hud + 0xb8) = 0;
    previousFlags = *(u16 *)(hud + 0x70);
    *(u16 *)(hud + 0x70) = 0;
    if (previousFlags & 2) {
        *(u16 *)(hud + 0x70) |= 2;
    } else {
        *(u16 *)(hud + 0xbc) = 0;
    }
    func_020951b4();
    func_0209532c();
    *(u16 *)(hud + ACTOR_ROW_LAYOUT_FLAGS_OFFSET) |= ACTOR_ROW_FORCE_LAYOUT;
    *(u16 *)(hud + 0x74) = 0xc0;
    *(u32 *)(hud + 0xa8) = 0;
    *(u32 *)(hud + 0xac) = 0;
    *(u32 *)(hud + 0xb0) = 0;
    *(u16 *)(hud + ACTOR_ROW_POSITION_DIRTY_OFFSET) = 0;
}

void func_02094c74(u8 *row) {
    /* Cache the actor's row data and refresh bit 1 from its type byte. */
    u8 *rowData = (u8 *)func_02064cb8(*(u32 *)(*(u8 **)row + 0x11c));
    *(u8 **)(row + 8) = rowData;
    if (*(u8 *)(rowData + 0x14) == 1) {
        *(u16 *)(row + 0xe) |= 2;
    } else {
        *(u16 *)(row + 0xe) &= 0xfffd;
    }
    func_02032c80(row, 6);
}

#pragma push
#pragma optimization_level 4
/* Battle HUD layout: slide timeline panels and refresh list scroll from battle phase. */
void func_02094cc0(void)
{
  s32 zero = 0;
  s32 one = 1;
  s16 stride = 19;
  u8 **base = &data_02160110;
  u8 *hud = data_02160110;
  u8 *phase = *((u8 **) data_02160244);
  *((u16 *) (hud + 0xd2)) = 0;
  switch (*((u16 *) phase))
  {
    case 0:  case 4:  case 7:  case 8:  case 9:  case 10:
    case 11: case 12: case 13: case 14: case 15: case 16:
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26: case 27: case 28:
    case 29: case 30: case 31: case 32:
      break;
    case 1:
      *((s16 *) (hud + 0xd4)) = 212;
      *((s16 *) (hud + 0xd6)) = -44;
      *((s16 *) (hud + 0xd8)) = 0;
      *((u16 *) (hud + 0xd2)) |= 1;
      break;
    case 2:
      *((s16 *) (hud + 0xd4)) = 212 - (*((s16 *) (hud + 0xd8)));
      if ((*((volatile s16 *) (hud + 0xd4))) < 20) *((s16 *) (hud + 0xd4)) = 20;
      *((s16 *) (hud + 0xd6)) = (*((s16 *) (hud + 0xd8))) - 44;
      if ((*((volatile s16 *) (hud + 0xd6))) > 20) *((s16 *) (hud + 0xd6)) = 20;
      *((s16 *) (hud + 0xd8)) += 12;
      if ((*((volatile s16 *) (hud + 0xd8))) > 200) *((s16 *) (hud + 0xd8)) = 200;
      *((u16 *) (hud + 0xd2)) |= 1;
      break;
    case 3:
      *((s16 *) (hud + 0xd4)) = 20;
      *((s16 *) (hud + 0xd6)) = 20;
      break;
    case 33:
      *((s16 *) (hud + 0xd4)) = 20;
      *((s16 *) (hud + 0xd6)) = 20;
      *((u16 *) (hud + 0xd2)) |= 1;
      break;
    case 5:
    case 6:
    case 34:
      *((s16 *) (hud + 0xd4)) = 20;
      *((s16 *) (hud + 0xd6)) = 20;
      *((u16 *) (hud + 0xd2)) |= 1;
      if (hud[0xdc] & 8)
      {
        func_02096670(zero, zero, zero);
        func_02096670(one, zero, ((*((s16 *) ((*(&data_02160110)) + 0xe2))) * stride) + 23);
        hud[0xdc] &= 0xf7;
        hud[0xdc] |= 0x10;
        func_02096880(*((u32 *) (hud + 0xe4)), zero, zero);
      }
      else if (hud[0xdc] & 0x40)
      {
        func_02096670(zero, zero, zero);
        func_02096670(one, zero, ((*((s16 *) ((*(&data_02160110)) + 0xe2))) * stride) + 23);
        hud[0xdc] &= 0xbf;
        hud[0xdc] |= 0x10;
        func_02096880(*((u32 *) (hud + 0xe4)), 2, *((u32 *) (hud + 0x100)));
      }
      else if (hud[0xdc] & 0x20)
      {
        func_02096670(2, zero, zero);
        if (data_0216011c == NULL)
        {
          func_02096880(zero, one, zero);
          hud[0xdc] = zero;
        }
        else if (data_0216011c != NULL)
        {
          func_02096ad4(zero, zero, one);
          hud[0xdc] = zero;
        }
      }
      else if (hud[0xdc] & 0x10)
      {
        *((s16 *) (hud + 0xe8)) += 2;
        if ((*((volatile s16 *) (hud + 0xe8))) > 30) *((s16 *) (hud + 0xe8)) = zero;
        if (((*((s16 *) (hud + 0xde))) != (*((s16 *) (hud + 0xe0)))) || ((*((s16 *) (hud + 0xe8))) != (*((s16 *) (hud + 0xea)))))
        {
          *((s16 *) (hud + 0xe0)) = *((s16 *) (hud + 0xde));
          *((s16 *) (hud + 0xea)) = *((s16 *) (hud + 0xe8));
          func_02096670(1, (-(*((s16 *) (hud + 0xe8)))) % 15, ((*((s16 *) (hud + 0xde))) * stride) + 23);
        }
      }
      else if (hud[0xdc] & 1)
      {
        u8 *obj = data_0216011c;
        if (obj == NULL)
        {
          func_02096670(zero, zero, zero);
          func_02096670(one, zero, ((*((s16 *) ((*(&data_02160110)) + 0xe2))) * stride) + 23);
          hud[0xdc] &= 0xfe;
          hud[0xdc] |= 2;
          func_02096740(*((u32 *) (hud + 0xe4)), zero);
        }
        else if (obj[0x46] == 0)
        {
          func_02096670(zero, zero, zero);
          func_02096670(one, zero, ((*((s16 *) ((*(&data_02160110)) + 0xe2))) * stride) + 23);
          hud[0xdc] &= 0xfe;
          hud[0xdc] |= 2;
          func_02096740(*((u32 *) (hud + 0xe4)), zero);
        }
        else if (obj != NULL)
        {
          func_02096670(zero, zero, zero);
          func_02096670(one, zero, ((*((s16 *) ((*(&data_02160110)) + 0xe2))) * stride) + 23);
          hud[0xdc] &= 0xfe;
          hud[0xdc] |= 2;
          if (data_0216011c[0x46] == 1)
          {
            s32 a = func_020dda2c(one);
            func_02096ad4(zero, a, zero);
          }
          else if (data_0216011c[0x46] == 2)
          {
            func_02096ad4(zero, zero, 2);
          }
        }
      }
      else if (hud[0xdc] & 4)
      {
        func_02096670(2, zero, zero);
        func_02096740(*((u32 *) (hud + 0xe4)), one);
        hud[0xdc] = zero;
      }
      else if (hud[0xdc] & 2)
      {
        *((s16 *) (hud + 0xe8)) += 2;
        if ((*((volatile s16 *) (hud + 0xe8))) > 30) *((s16 *) (hud + 0xe8)) = zero;
        if (((*((s16 *) (hud + 0xde))) != (*((s16 *) (hud + 0xe0)))) || ((*((s16 *) (hud + 0xe8))) != (*((s16 *) (hud + 0xea)))))
        {
          *((s16 *) (hud + 0xe0)) = *((s16 *) (hud + 0xde));
          *((s16 *) (hud + 0xea)) = *((s16 *) (hud + 0xe8));
          func_02096670(1, (-(*((s16 *) (hud + 0xe8)))) % 15, ((*((s16 *) (hud + 0xde))) * stride) + 23);
        }
      }
      break;
  }
  if ((*((u16 *) (hud + 0xd2))) & 1) ((void (*)(s32)) func_02095770)(1);
  if ((*((u16 *) (hud + 0x70))) & 0x40) func_02095874();
  func_020947a0();
}
#pragma pop
u32 func_02095198(void) {
    if (data_02160110 != NULL) {
        return *(u32 *)(data_02160110 + 0x9c);
    }
    return 0;
}

/* Drain the actor-row list through the row destruction helper. */
void func_020951b4(void) {
    while (*(u32 *)(data_02160110 + ACTOR_ROW_NODE_LIST) != 0) {
        func_020951e8();
    }
}

void func_020951e8(u8 *actorRow) {
    /* Unlink the actor row, destroy its sprite group, and free the row. */
    if (actorRow == NULL) {
        return;
    }
    linked_list_remove(data_02160110 + ACTOR_ROW_NODE_LIST, actorRow);
    func_020934ac(*(void **)(actorRow + ACTOR_ROW_NODE_SPRITE_GROUP));
    if (actorRow != NULL) {
        func_0210c5dc(actorRow);
    }
}

/* Insert an actor row at the requested index, shifting existing row indices upward. */
void *func_02095228(u32 spriteGroup, u16 rowIndex, u32 turnEntry) {
    u8 *cur = (u8 *)func_02095198();
    u8 *node = (u8 *)func_0210c594(ACTOR_ROW_NODE_SIZE, data_02155c3c);
    while (cur != NULL) {
        if (*(u16 *)(cur + ACTOR_ROW_NODE_INDEX) >= rowIndex) {
            *(u16 *)(cur + ACTOR_ROW_NODE_INDEX) += 1;
        }
        cur = *(u8 **)(cur + ACTOR_ROW_NODE_NEXT);
    }
    *(u32 *)(node + ACTOR_ROW_NODE_SPRITE_GROUP) = spriteGroup;
    *(u16 *)(node + ACTOR_ROW_NODE_INDEX) = rowIndex;
    *(u8 *)(node + ACTOR_ROW_NODE_STATE) = 0;
    *(u32 *)(node + ACTOR_ROW_NODE_TURN_ENTRY) = turnEntry;
    *(u8 *)(node + ACTOR_ROW_NODE_SECONDARY_STATE) = 0;
    func_021167f0(data_02160110 + ACTOR_ROW_NODE_LIST, node);
    return node;
}

extern void *func_0203222c(void);
extern void func_02095374(u32, void *, s32, s32);
/* Remove an actor row and close the gap in the remaining row indices. */
void func_020952b4(u8 *row) {
    s16 removedIndex;
    u8 *currentRow;
    if (row == NULL) {
        return;
    }
    removedIndex = *(s16 *)(row + ACTOR_ROW_NODE_INDEX);
    currentRow = (u8 *)func_02095198();
    while (currentRow != NULL) {
        if (*(u16 *)(currentRow + ACTOR_ROW_NODE_INDEX) > removedIndex) {
            *(u16 *)(currentRow + ACTOR_ROW_NODE_INDEX) -= 1;
        }
        currentRow = *(u8 **)(currentRow + ACTOR_ROW_NODE_NEXT);
    }
    func_020951e8(row);
}

/* Find an actor row by its zero-based row index. */
void *func_020952f8(u16 rowIndex) {
    u8 *row = (u8 *)func_02095198();
    while (row != NULL) {
        if (*(u16 *)(row + ACTOR_ROW_NODE_INDEX) == rowIndex) {
            return row;
        }
        row = *(u8 **)(row + ACTOR_ROW_NODE_NEXT);
    }
    return NULL;
}

/* Create default HUD rows for the first ten entries in the battle turn list. */
void func_0209532c(void) {
    ActorRowTurnEntry *turnEntry;
    s32 rowIndex = 0;
    turnEntry = (ActorRowTurnEntry *)func_0203222c();
    while (turnEntry != NULL) {
        func_02095374(turnEntry->actorAddress, turnEntry, rowIndex, ACTOR_ROW_MODE_DEFAULT);
        rowIndex++;
        if (rowIndex >= ACTOR_ROW_LIST_LIMIT) {
            return;
        }
        turnEntry = turnEntry->next;
    }
}

extern s32 func_02093658(u16);
extern u8 *func_020936f8(u16, u16, s16, s16, s32, s32, s32);
extern void func_020938b0(void *, s32, s32);
extern s32 func_020329d8(void *);
/* Create actor row icons and the turn-number badge, then attach their list entry. */
void func_02095374(u32 actorAddress, void *turnEntryPointer, s32 rowIndex, s32 layoutMode) {
    u8 *actor = (u8 *)actorAddress;
    u8 *turnEntry = (u8 *)turnEntryPointer;
    s16 x = 0;
    s16 y = (rowIndex + *(s16 *)(data_02160110 + ACTOR_ROW_SCROLL_OFFSET)) * ACTOR_ROW_HEIGHT;
    u16 groupKey;
    u8 *spriteGroup;
    s32 turnNumber;

    if (layoutMode == 1) {
        y -= 14;
        x = 0x4e;
    } else if (layoutMode == 3) {
        y += 10;
    }

    for (;;) {
        if (func_02093658((u16)(*(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) + ACTOR_ROW_KEY_BASE)) == 0) {
            groupKey = (u16)(*(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) + ACTOR_ROW_KEY_BASE);
            break;
        }
        *(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) += 1;
        if (*(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) > ACTOR_ROW_KEY_LAST_INDEX) {
            *(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) = 0;
        }
    }

    if (**(u8 **)(actor + 0x118) == 0) {
        spriteGroup = func_020936f8(0xe, groupKey, x, y, 3, 2, 0xd);
        func_020938b0(spriteGroup, 1, 0xd);
        spriteGroup = func_020936f8(0x10, groupKey, x, y, 4, 4, 2);
        func_020938b0(spriteGroup, 1, 2);
    } else if (**(u8 **)(actor + 0x118) == 1) {
        spriteGroup = func_020936f8(0xf, groupKey, x, y, 3, 2, 0xd);
        func_020938b0(spriteGroup, 1, 0xd);
        spriteGroup = func_020936f8(0x11, groupKey, x, y, 4, 4, 2);
        func_020938b0(spriteGroup, 1, 2);
        spriteGroup = func_020936f8(0x28, groupKey, x, y, 2, 4, 4);
        func_020938b0(spriteGroup, 1, 4);
        spriteGroup = func_020936f8(0x29, groupKey, x, y, 2, 4, 5);
        func_020938b0(spriteGroup, 1, 5);
    }

    if (actor[0x114] <= 2) {
        spriteGroup = func_020936f8((u16)(actor[0x114] + 1), groupKey, x, y, 2, 4, 6);
        func_020938b0(spriteGroup, 1, 6);
    }

    turnNumber = func_020329d8(turnEntry) + 1;
    if (turnNumber <= 9) {
        spriteGroup = func_020936f8((u16)(turnNumber % 10 + 0x55), groupKey, x, y, 0, 4, 0x7c);
        func_020938b0(spriteGroup, 1, 0x7c);
    } else {
        spriteGroup = func_020936f8(0x5f, groupKey, x, y, 0, 4, 0x7d);
        func_020938b0(spriteGroup, 1, 0x7d);
    }

    *(u8 **)(spriteGroup + 8) = actor;
    *(void **)(turnEntry + 0x14) = func_02095228((u32)spriteGroup, (u16)rowIndex, (u32)turnEntry);

    *(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) += 1;
    if (*(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) > ACTOR_ROW_KEY_LAST_INDEX) {
        *(s32 *)(data_02160110 + ACTOR_ROW_NEXT_KEY_OFFSET) = 0;
    }
}

extern void *func_02032254(u16);
/* Create missing HUD rows from the requested turn-list position onward. */
void func_0209568c(u32 layoutMode, u16 turnIndex) {
    ActorRowTurnEntry *entry;

    if (layoutMode == ACTOR_ROW_MODE_DEFAULT || layoutMode == ACTOR_ROW_MODE_SHIFTED) {
        entry = (ActorRowTurnEntry *)func_02032254(turnIndex);
        if (entry == NULL) {
            return;
        }
        do {
            if (entry->row == 0 && turnIndex < ACTOR_ROW_LIST_LIMIT) {
                if (layoutMode == ACTOR_ROW_MODE_SHIFTED) {
                    func_02095374(entry->actorAddress, entry, turnIndex, ACTOR_ROW_MODE_SHIFTED);
                } else {
                    func_02095374(entry->actorAddress, entry, turnIndex, ACTOR_ROW_MODE_DEFAULT);
                }
            }
            turnIndex = (u16)(turnIndex + 1);
            entry = entry->next;
        } while (entry != NULL);
    } else if (layoutMode == ACTOR_ROW_MODE_SIDE) {
        entry = (ActorRowTurnEntry *)func_02032254(turnIndex);
        if (entry == NULL) {
            return;
        }
        do {
            if (entry->row == 0 && turnIndex < ACTOR_ROW_LIST_LIMIT) {
                func_02095374(entry->actorAddress, entry, turnIndex, ACTOR_ROW_MODE_SIDE);
            }
            turnIndex = (u16)(turnIndex + 1);
            entry = entry->next;
        } while (entry != NULL);
    }
}

void func_0209353c(u16, s16, s16);
void func_02093424(void *, int);
/* Refresh actor row positions after scrolling and hide rows past the visible range. */
void func_02095770(void) {
    u8 *hud = data_02160110;
    u8 *spriteGroup;
    u16 rowIndex;
    s32 baseY;
    u16 rowCount = 0;
    baseY = (*(s16 *)(hud + ACTOR_ROW_BASE_SCROLL_OFFSET) + *(s16 *)(hud + ACTOR_ROW_SCROLL_ADJUST_OFFSET)) * ACTOR_ROW_HEIGHT;
    if (*(s32 *)(hud + ACTOR_ROW_CACHED_Y_OFFSET) == baseY && !(*(u16 *)(hud + ACTOR_ROW_LAYOUT_FLAGS_OFFSET) & ACTOR_ROW_FORCE_LAYOUT) && *(u16 *)(hud + ACTOR_ROW_POSITION_DIRTY_OFFSET) == 0) return;
    *(u16 *)(hud + ACTOR_ROW_POSITION_DIRTY_OFFSET) = 0;
    *(s32 *)(hud + ACTOR_ROW_CACHED_Y_OFFSET) = baseY;
    for (rowIndex = 0; rowIndex < ACTOR_ROW_LAYOUT_CAPACITY; rowIndex++) {
        u8 *row;
        rowCount++;
        row = func_020952f8(rowIndex);
        if (row) {
            spriteGroup = *(u8 **)(row + 8);
            u8 actorKind = **(u8 **)(**(u8 ***)(row + 12) + 0x118);
            if (actorKind == 0) func_0209353c(*(u16 *)spriteGroup, *(s16 *)(hud + ACTOR_ROW_KIND0_X_OFFSET), (s16)(baseY + rowIndex * ACTOR_ROW_HEIGHT + ACTOR_ROW_ICON_Y_OFFSET));
            else if (actorKind == 1) func_0209353c(*(u16 *)spriteGroup, *(s16 *)(hud + ACTOR_ROW_KIND1_X_OFFSET), (s16)(baseY + rowIndex * ACTOR_ROW_HEIGHT + ACTOR_ROW_ICON_Y_OFFSET));
            if (rowCount > ACTOR_ROW_VISIBLE_COUNT) func_02093424(spriteGroup, 0);
        }
    }
}

