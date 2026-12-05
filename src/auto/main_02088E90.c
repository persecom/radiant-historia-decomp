/* 13 functions from 0x02088E90 to 0x02089BB0 (main), found by ds-decomp. */
#include "common.h"
#include "battle_text.h"

extern u16 data_02162908[4];
extern u8 *data_0216010c;
extern void func_020a8810(void *, u32);
extern int func_020895a0(int, int, int, int, u8, void *, u8, int, int);
extern void func_020a994c(void *);

#include "equipment_stats.h"
#include "gx_registers.h"


extern char data_021485f0[];
void *func_021092d8(void *);
s32 func_02092994(void *,s32);
s32 func_02109444(void *);
void func_021093b0(void *);
/* Load per-character battle tricks from UserTrick.csv, retaining entries with usable actions. */
void func_02088e90(void)
{
  void *csv = func_021092d8(data_021485f0);
  s16 groupIndex;
  for (groupIndex = 0; groupIndex < USER_TRICK_GROUP_COUNT; groupIndex++)
  {
    data_0216010c[(groupIndex * USER_TRICK_GROUP_STRIDE) + USER_TRICK_COUNT] = 0;
  }

  do
  {
    s16 groupId = func_02092994(csv, 0);
    if (groupId > 0)
    {
      s32 groupOffset = ((s16) (groupId - 1)) * USER_TRICK_GROUP_STRIDE;
      unsigned char trickIndex = data_0216010c[groupOffset + USER_TRICK_COUNT];
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x690)) = (u8) func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x654)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x656)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x658)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x65a)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x65b)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x66a)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x66c)) = func_02092994(csv, 0);
      *((s8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x66e)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x670)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x668)) = func_02092994(csv, 0);
      *((s32 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x65c)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x658)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + ((((((((((trickIndex & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) & 0xFFFFFFFFFFFFFFFF) << USER_TRICK_ENTRY_SHIFT)) + 0x656)) = func_02092994(csv, 0);
      func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x672)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x678)) = func_02092994(csv, 0);
      *((s16 *) (((groupOffset + data_0216010c) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x68c)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x68e)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x674)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x676)) = func_02092994(csv, 0);
      *((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x67a)) = func_02092994(csv, 0);
      *((u8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x67c)) = func_02092994(csv, 0);
      if ((*((s16 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x670))) > 0)
      {
        data_0216010c[groupOffset + USER_TRICK_COUNT]++;
      }
      else
        if ((*((s8 *) (((data_0216010c + groupOffset) + (trickIndex << USER_TRICK_ENTRY_SHIFT)) + 0x66e))) >= 2)
      {
        data_0216010c[groupOffset + USER_TRICK_COUNT]++;
      }
    }
  }
  while (func_02109444(csv));
  if (csv)
  {
    func_021093b0(csv);
  }
}

s32 func_02089220(s32 characterIndex, s16 trickId) {
    /* Find a character's loaded trick by ID, returning its slot or -1. */
    volatile u8 *characterTricks = data_0216010c + characterIndex * USER_TRICK_GROUP_STRIDE;
    s16 trickIndex;
    for (trickIndex = 0; trickIndex < (s16)characterTricks[USER_TRICK_COUNT]; trickIndex++) {
        if (*(s16 *)(characterTricks + 0x600 + (trickIndex << USER_TRICK_ENTRY_SHIFT) + 0x90) == trickId) {
            return (s8)trickIndex;
        }
    }
    return -1;
}

extern void func_02013878(void *, s32, s32);
extern void *func_02021f10(s32);
extern void func_02013858(void *, void *, s32);
extern void func_02015a3c(void *, s32, s32, void *);
extern void func_02088e10(void);
/* Build and sort the character's available trick list, then size its scroll thumb. */
void func_02089284(s32 characterId, s32 specialOnly) {
    s16 slot;
    s16 filteredCount = 0;
    u8 *character;
    data_0216010c[USER_TRICK_FILTERED_COUNT] = filteredCount;
    func_02013878(data_0216010c + USER_TRICK_FILTERED_COUNT, filteredCount, USER_TRICK_GROUP_STRIDE);
    character = (u8 *)func_02021f10(characterId);
    if (specialOnly == 0) {
        s32 groupOffset = characterId * USER_TRICK_GROUP_STRIDE;
        for (slot = 0; slot < 0x1e; slot++) {
            u8 trickId = character[slot + 0x4e];
            if (trickId != 0) {
                s32 trickIndex = func_02089220(characterId, trickId);
                if (trickIndex != -1) {
                    if (*(s16 *)((u8 *)(groupOffset + (u32)data_0216010c) + (trickIndex << 6) + 0x670) != 0 ||
                        *(s8 *)((u8 *)(groupOffset + (u32)data_0216010c) + (trickIndex << 6) + 0x66e) >= 2) {
                        func_02013858(data_0216010c + USER_TRICK_FILTERED_ENTRIES + (filteredCount << 6),
                                      data_0216010c + USER_TRICK_ENTRIES + groupOffset + (trickIndex << 6),
                                      0x40);
                        filteredCount++;
                        data_0216010c[USER_TRICK_FILTERED_COUNT] = filteredCount;
                    }
                }
            }
        }
        for (slot = 0; slot < 3; slot++) {
            u8 trickId = character[slot + 0x6c];
            if (trickId != 0) {
                s32 trickIndex = func_02089220(characterId, trickId);
                if (trickIndex != -1) {
                    if (*(s8 *)((u8 *)(groupOffset + (u32)data_0216010c) + (trickIndex << 6) + 0x66e) >= 2) {
                        func_02013858(data_0216010c + USER_TRICK_FILTERED_ENTRIES + (filteredCount << 6),
                                      data_0216010c + USER_TRICK_ENTRIES + groupOffset + (trickIndex << 6),
                                      0x40);
                        filteredCount++;
                        data_0216010c[USER_TRICK_FILTERED_COUNT] = filteredCount;
                    }
                }
            }
        }
    } else {
        s32 groupOffset = characterId * USER_TRICK_GROUP_STRIDE;
        for (slot = 0; slot < 0x1e; slot++) {
            u8 trickId = character[slot + 0x4e];
            if (trickId != 0) {
                s32 trickIndex = func_02089220(characterId, trickId);
                if (trickIndex != -1) {
                    if (*(u8 *)((u8 *)(groupOffset + (u32)data_0216010c) + (trickIndex << 6) + 0x65b) == 5) {
                        func_02013858(data_0216010c + USER_TRICK_FILTERED_ENTRIES + (filteredCount << 6),
                                      data_0216010c + USER_TRICK_ENTRIES + groupOffset + (trickIndex << 6),
                                      0x40);
                        filteredCount++;
                        data_0216010c[USER_TRICK_FILTERED_COUNT] = filteredCount;
                    }
                }
            }
        }
    }
    func_02015a3c(data_0216010c + USER_TRICK_FILTERED_ENTRIES, data_0216010c[USER_TRICK_FILTERED_COUNT], 0x40, func_02088e10);
    *(s16 *)(data_0216010c + USER_TRICK_VISIBLE_COUNT) = data_0216010c[USER_TRICK_FILTERED_COUNT];
    if (*(s16 *)(data_0216010c + USER_TRICK_VISIBLE_COUNT) <= 6) {
        data_0216010c[USER_TRICK_SCROLL_THUMB] = 0x5f;
        return;
    }
    data_0216010c[USER_TRICK_SCROLL_THUMB] = 0x23a / *(s16 *)(data_0216010c + USER_TRICK_VISIBLE_COUNT);
    {
        struct {
            u8 pad[USER_TRICK_SCROLL_THUMB];
            u8 scrollThumb;
        } *listView = (void *)data_0216010c;
        if (listView->scrollThumb < 8) {
            listView->scrollThumb = 8;
        }
    }
}

void func_02089550(void) {
    /* Reset main BG3 scrolling and enable all four backgrounds and OBJ rendering. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_02089578(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_0203bc34(void *,void *,void *,int,int,int);
void func_020a9610(void *,void *,void *,void *,int,int);
int func_020a96f0(void *);
void func_020a98ac(void *);
void func_020a98f4(void *);
/* Position a battle text window and print a message with animated or immediate alignment. */
int func_020895a0(int textSlot, int windowX, int windowY, int depth, u8 messageBank, void *messageKey, u8 alignment, int textX, int textY) {
    u32 slotOffset = textSlot * BATTLE_TEXT_SLOT_BYTES;
    int textWidth = 0;
    func_020a994c(data_0216010c + BATTLE_TEXT_PRINTER + slotOffset);
    if (!messageKey) return textWidth;
    *(int *)(*(u8 **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW) + BATTLE_TEXT_WINDOW_Z) = (depth + BATTLE_TEXT_DEPTH_BIAS) << 12;
    *(int *)(*(u8 **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW) + BATTLE_TEXT_WINDOW_X) = windowX;
    *(int *)(*(u8 **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW) + BATTLE_TEXT_WINDOW_Y) = windowY;
    switch (alignment) {
    case BATTLE_TEXT_RIGHT_ALIGNED:
        func_0203bc34(*(void **)(data_0216010c + BATTLE_TEXT_BANKS + messageBank * 4), *(void **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW), messageKey, textX, textY, BATTLE_TEXT_RIGHT_ALIGNED);
        break;
    case BATTLE_TEXT_CENTERED:
        func_0203bc34(*(void **)(data_0216010c + BATTLE_TEXT_BANKS + messageBank * 4), *(void **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW), messageKey, textX, textY, BATTLE_TEXT_CENTERED);
        break;
    default:
        func_020a9610(data_0216010c + BATTLE_TEXT_REQUEST + slotOffset, *(void **)(data_0216010c + BATTLE_TEXT_BANKS + messageBank * 4), messageKey, *(void **)(data_0216010c + slotOffset + BATTLE_TEXT_WINDOW), 0, 0);
        textWidth = func_020a96f0(*(void **)(data_0216010c + slotOffset + BATTLE_TEXT_STRING));
        func_020a98ac(data_0216010c + BATTLE_TEXT_PRINTER + slotOffset);
        func_020a98f4(data_0216010c + BATTLE_TEXT_PRINTER + slotOffset);
    }
    return textWidth;
}

void func_0203bcf8(void *, void *, void *, s32, s32, s32, s32, s32);
s32 func_020a899c(void *);
/* Render battle text with the selected alignment, upload it, and set its display position. */
s32 func_020896f4(s32 textIndex, s32 x, s32 y, s32 z, u8 fontSlot, void *text, u8 alignment) {
    u32 entryOffset = textIndex * BATTLE_TEXT_ENTRY_STRIDE;
    u8 *textObject = *(u8 **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE);
    s32 uploadResult;
    ((void (*)(void *))*(u32 *)(textObject + BATTLE_TEXT_RESET_CALLBACK))(textObject);
    if (alignment == 0) {
        func_0203bc34(*(void **)(data_0216010c + fontSlot * 4 + BATTLE_TEXT_FONT_TABLE), *(void **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE), text, 0, 0, 0);
    } else if (alignment == 1) {
        func_0203bc34(*(void **)(data_0216010c + fontSlot * 4 + BATTLE_TEXT_FONT_TABLE), *(void **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE), text, 0x40, 0, 1);
    } else if (alignment == 2) {
        func_0203bc34(*(void **)(data_0216010c + fontSlot * 4 + BATTLE_TEXT_FONT_TABLE), *(void **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE), text, 0x71, 0, 2);
    } else if (alignment == 3) {
        func_0203bcf8(*(void **)(data_0216010c + fontSlot * 4 + BATTLE_TEXT_FONT_TABLE), *(void **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE), text, 0, 0, 0x100, 0x40, 14);
    }
    uploadResult = func_020a899c(*(void **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE));
    *(s32 *)(*(u8 **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE) + BATTLE_TEXT_POSITION_Z) = z << BATTLE_TEXT_POSITION_SHIFT;
    *(s32 *)(*(u8 **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE) + BATTLE_TEXT_POSITION_X) = x << BATTLE_TEXT_POSITION_SHIFT;
    *(s32 *)(*(u8 **)(data_0216010c + entryOffset + BATTLE_TEXT_OBJECT_TABLE) + BATTLE_TEXT_POSITION_Y) = y << BATTLE_TEXT_POSITION_SHIFT;
    return uploadResult;
}

/* Refresh the selected inventory item's name and description, or clear empty entries. */
void func_02089878(void)
{
    u8 **menuState = &data_0216010c;
    s32 zero = 0;
    s32 depth = 50;
    s32 itemId;
    u8 *menu = *menuState;
    u8 selectedEntry = *(u8 *)(menu + INVENTORY_LIST_TOP);

    itemId = *(s16 *)(menu + selectedEntry * INVENTORY_LIST_ENTRY_SIZE + INVENTORY_LIST_ENTRIES);
    if (itemId >= 1) {
        func_020a8810(*(void **)(*menuState + 0x340), BATTLE_TEXT_ITEM_NAME_COLOR);
        itemId = (u16)itemId;
        func_020895a0(BATTLE_TEXT_ITEM_NAME_SLOT, 0x12000, 0x86000, depth, zero, itemId, zero, zero, zero);
        func_020a8810(*(void **)(*menuState + 0x2f0), BATTLE_TEXT_ITEM_DESCRIPTION_COLOR);
        func_020895a0(BATTLE_TEXT_ITEM_DESCRIPTION_SLOT, 0x14000, 0x98000, depth, 1, itemId, zero, zero, zero);
    } else {
        func_020a994c(menu + 0x2f4);
        func_020a994c(*menuState + 0x344);
    }
}

/* Set the colors and display the battle item's name and description. */
void func_0208994c(s32 messageId) {
    u8 **battleText = &data_0216010c;
    s32 zero = 0;
    s32 depth = BATTLE_TEXT_DETAIL_DEPTH;
    s32 itemMessageId;
    func_020a8810(*(void **)(*battleText + BATTLE_TEXT_NAME_WINDOW), BATTLE_TEXT_ITEM_NAME_COLOR);
    itemMessageId = (u16)messageId;
    func_020895a0(BATTLE_TEXT_ITEM_NAME_SLOT, BATTLE_TEXT_NAME_X, BATTLE_TEXT_NAME_Y, depth, zero, itemMessageId, zero, zero, zero);
    func_020a8810(*(void **)(*battleText + BATTLE_TEXT_DESCRIPTION_WINDOW), BATTLE_TEXT_ITEM_DESCRIPTION_COLOR);
    func_020895a0(BATTLE_TEXT_ITEM_DESCRIPTION_SLOT, BATTLE_TEXT_DESCRIPTION_X, BATTLE_TEXT_DESCRIPTION_Y, depth, 1, itemMessageId, zero, zero, zero);
}

#pragma opt_common_subs off
void func_020899e8(s32 entryIndex) {
 /* Display an entry's name and description from message banks eight and nine. */
 u8 **menuState = &data_0216010c;
 s32 zero=0, depth=BATTLE_TEXT_DETAIL_DEPTH, messageId;
 func_020a8810(*(void **)(*menuState+BATTLE_TEXT_NAME_WINDOW),BATTLE_TEXT_ITEM_NAME_COLOR);
 messageId=entryIndex+1;
 func_020895a0(BATTLE_TEXT_ITEM_NAME_SLOT,BATTLE_TEXT_NAME_X,BATTLE_TEXT_NAME_Y,depth,BATTLE_TEXT_DETAIL_NAME_BANK,(u16)messageId,zero,zero,zero);
 func_020a8810(*(void **)(*menuState+BATTLE_TEXT_DESCRIPTION_WINDOW),BATTLE_TEXT_ITEM_DESCRIPTION_COLOR);
 func_020895a0(BATTLE_TEXT_ITEM_DESCRIPTION_SLOT,BATTLE_TEXT_DESCRIPTION_X,BATTLE_TEXT_DESCRIPTION_Y,depth,BATTLE_TEXT_DETAIL_DESCRIPTION_BANK,(u16)messageId,zero,zero,zero);
}
#pragma opt_common_subs reset
void func_02089a98(void) {
    /* Reset the two main-menu text objects and the seven character text objects. */
    u8 **menuWork = &data_0216010c;
    s32 characterIndex;
    func_020a994c(*menuWork + MAIN_MENU_TEXT_FIRST);
    func_020a994c(*menuWork + MAIN_MENU_TEXT_SECOND);
    for (characterIndex = 0; characterIndex < 7; characterIndex++) {
        func_020a994c(*menuWork + 0x74 + characterIndex * 0x50);
    }
}

s32 func_02089ae4(s32 left, s32 top, s32 width, s32 height)
{
    /* Test the sampled touch coordinates against an inclusive rectangle. */
    s32 right = left + width;
    u16 touchX;
    s32 bottom = top + height;
    int pastLeft;
    u16 touchY = data_02162908[1];
    s32 inside;
    touchX = data_02162908[0];
    pastLeft = touchX >= left;
    if (((pastLeft && (touchX <= right)) && (touchY >= top)) && (touchY <= bottom)) {
        inside = 1;
    } else {
        inside = 0;
    }
    return !(!inside);
}

/* Compare inventory entries by ascending CSV display order. */
s32 func_02089b38(InventorySortEntry *left, InventorySortEntry *right)
{
  InventorySortEntry leftEntry;
  int isGreater;
  s16 leftOrder;
  InventorySortEntry rightEntry;
  leftEntry = *left;
  rightEntry = *right;
  leftOrder = leftEntry.sortOrder;
  if (leftEntry.sortOrder < rightEntry.sortOrder)
  {
    return -1;
  }
  isGreater = leftOrder > rightEntry.sortOrder;
  if (isGreater)
  {
    return 1;
  }
  return 0;
}

