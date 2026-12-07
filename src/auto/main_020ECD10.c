/* 19 functions from 0x020EC12C to 0x020ED0BC (main), found by ds-decomp. */
#include "common.h"
typedef struct ECResourceIds { u32 a, b, c; } ECResourceIds;
extern char data_02151b0c[], data_02151b28[], data_02151b48[];
extern void *func_0210957c(s32);
extern s32 func_02092ab0(void *, s32);
extern u32 func_0210cd20(void *, s32);
extern s32 func_02005e80(char *, const char *, ...);
extern s32 func_02108620(void *, char *, char *, char *, s32);
extern u8 *func_02109f3c(void *);
extern s32 func_021086d4(void *, u16);
typedef struct ECModelFlags { u8 pad[0x70]; u8 unused:1; u8 flip:1; u8 rest:6; } ECModelFlags;
extern s32 data_02162860[];
extern u8 data_021612c8[];
static inline void ECSetPolygonAttr(s32 lights,s32 mode,s32 cull,s32 id,s32 alpha,s32 misc) {
 *(volatile u32 *)0x40004a4=(alpha<<16)|((cull<<6)|(mode<<4)|lights|(id<<24));
}

extern void func_02108594(void *);
extern void func_0210c5dc(void *);
extern u8 *data_02160ab4;
extern void func_020ebc24(u8 *);
extern s32 func_020ebddc(void *, s32);
extern void linked_list_remove(u8 *, u8 *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210dc70(void *);
void func_020ec548(u8 *arg0);

void func_020ec88c(u8 *,s32,s32);
void func_020ec8cc(u8 *,s32,u32);
void *func_020ec908(u32);
void func_02119130(void *);

extern void func_0211a4d4(void *,s32,s32);
extern void func_02119da4(void *);
extern void func_02119f1c(void);
extern void func_0211a178(s32,s32,s32);
extern void func_0211a26c(s32,s32,s32);
extern void func_02119eb8(void *);
extern void func_0211a128(void);
extern void func_02119e4c(void);
#pragma optimization_level 0

#pragma optimization_level 4

extern u8 data_02160ad8[];
extern u8 data_02160ac4[];
extern u8 data_02160ab8[];
extern void *data_02155c3c;
extern void func_0210db10(void *);
extern void func_0210db58(void *);
extern void func_0210dae0(void *);
extern void func_0210db40(void *);
extern void func_020ed0bc(void);
extern void *func_0210c594(s32, void *);
extern void *func_0210853c(void);

extern s32 func_02117d80(void *);
extern s32 func_020ebd5c(void *, s32, s32);

#pragma optimization_level 3

#pragma push
#pragma optimization_level 3

#pragma pop
extern char data_02151b6c[];
extern char data_02151b84[];
extern char data_02151ba4[];
extern char data_02151bc4[];
extern char data_02151be0[];
extern char data_02151c00[];
extern char data_02151c24[];
extern char data_02151c40[];
extern char data_02151c60[];
extern char data_02151c84[];
void *func_0210957c(s32);
u32 func_0210cd20(void *, s32);
void func_02108ffc(void);
s32 func_02108620(void *, char *, char *, char *, s32);
s32 func_02109f84(void *);
void func_020ed3a4(void *, u16, u16);
u8 *func_02109f3c(void *);
s32 func_020020bc(s32, s32);
s32 func_02002080(s32, s32);
s32 func_021086d4(void *, u16);
#pragma push
#pragma optimization_level 3
#pragma opt_schedule off

#pragma push
#pragma optimization_level 4
#pragma opt_dead_assignments off
s32 func_020ecd10(void **spriteHandle, u32 characterId, void **characterLists)
{
  /* Load field sprite resources and cache four-animation availability masks. */
  char cellPath[50];
  char characterPath[50];
  char palettePath[50];
  u8 *cacheEntry;
  s32 groupIndex;
  u8 *frameMasks;
  u16 groupCount;
  void *resourceCsv;
  ((u32 *) data_02160ab8)[0] = 0;
  ((u32 *) data_02160ab8)[2] = (((u32 *) data_02160ab8)[1] = 0);
  resourceCsv = func_0210957c(0);
  if (func_02092ab0(resourceCsv, characterId) != (-1))
  {
    ((u32 *) data_02160ab8)[0] = func_0210cd20(resourceCsv, 0);
    ((u32 *) data_02160ab8)[1] = func_0210cd20(resourceCsv, 0);
    ((u32 *) data_02160ab8)[2] = func_0210cd20(resourceCsv, 0);
  }
  func_02108ffc();
  if (((((u32 *) data_02160ab8)[0] != 0) && (((u32 *) data_02160ab8)[1] != 0)) && (((u32 *) data_02160ab8)[2] != 0))
  {
    u8 *characterEntry = NULL;
    if ((characterId > 1000) && (characterId < 5000))
    {
      func_02005e80(cellPath, data_02151b6c, ((u32 *) data_02160ab8)[0]);
      func_02005e80(characterPath, data_02151b84, ((u32 *) data_02160ab8)[1]);
      func_02005e80(palettePath, data_02151ba4, ((u32 *) data_02160ab8)[2]);
    }
    else if ((characterId != 0) && (characterId < 0x52))
    {
      func_02005e80(cellPath, data_02151bc4, ((u32 *) data_02160ab8)[0]);
      func_02005e80(characterPath, data_02151be0, ((u32 *) data_02160ab8)[1]);
      func_02005e80(palettePath, data_02151c00, ((u32 *) data_02160ab8)[2]);
    }
    else
    {
      func_02005e80(cellPath, data_02151c24, ((u32 *) data_02160ab8)[0]);
      func_02005e80(characterPath, data_02151c40, ((u32 *) data_02160ab8)[1]);
      func_02005e80(palettePath, data_02151c60, ((u32 *) data_02160ab8)[2]);
    }
    if ((characterLists != NULL) && ((*characterLists) != NULL))
    {
      u8 *listNode;
      for (listNode = *characterLists; listNode != NULL; listNode = *((u8 **) (listNode + 8)))
      {
        u8 *characterList = *((u8 **) listNode);
        if (characterList == NULL)
          break;
        characterEntry = *((u8 **) characterList);
        if (characterEntry != NULL)
        {
          u8 *listEnd = *((u8 **) (characterList + 4));
          do
          {
            if (characterEntry == listEnd)
              break;
            if (characterId == (*((u16 *) (characterEntry + 0x10e))))
            {
              func_02005e80(characterPath, data_02151c84, listEnd);
              break;
            }
            characterEntry = *((u8 **) (characterEntry + 0x118));
          } while (characterEntry != NULL);
        }
      }
    }
    if (!func_02108620(*spriteHandle, cellPath, characterPath, palettePath, 0))
      return 0;
    if ((func_02109f84(*(*((void ***) (((u8 *) (*spriteHandle)) + SPRITE_ANIMATION_RESOURCES)))) == 0) && (characterEntry != NULL))
    {
      if (((*((u16 *) (characterEntry + 0x100))) != 0) || ((*((u16 *) (characterEntry + 0x102))) != 0))
      {
        func_020ed3a4(spriteHandle, *((u16 *) (characterEntry + 0x100)), *((u16 *) (characterEntry + 0x102)));
      }
    }
  }
  func_02108ffc();
  cacheEntry = func_02109f3c(*((void **) ((*((u8 **) (((u8 *) (*spriteHandle)) + SPRITE_ANIMATION_RESOURCES))) + 8)));
  if ((*((void **) (cacheEntry + 0x10))) == NULL)
  {
    u16 animationCount = *(*((u16 **) ((*((u8 **) (((u8 *) (*spriteHandle)) + SPRITE_ANIMATION_RESOURCES))) + 0xc)));
    s32 bitIndex;
    s32 animationIndex;
    u8 *maskEntry;
    groupCount = ((func_020020bc(animationCount, 4) != 0) ? (1) : (0)) + func_02002080(animationCount, 4);
    frameMasks = (u8 *) func_0210c594(groupCount * 4, data_02155c3c);
    maskEntry = frameMasks;
    for (groupIndex = 0; groupIndex < groupCount; groupIndex++, maskEntry += 4)
    {
      animationIndex = groupIndex * 4;
      *((u16 *) (maskEntry + 2)) = animationIndex;
      maskEntry[0] = 0;
      for (bitIndex = 0; bitIndex < 4; bitIndex++, animationIndex++)
      {
        s32 isEmpty;
        if (animationCount <= animationIndex)
          break;
        isEmpty = func_021086d4(*spriteHandle, (u16) animationIndex) == 0;
        if (!isEmpty)
          maskEntry[0] |= (u8) (1 << bitIndex);
      }
    }
    *((void **) (cacheEntry + 0x10)) = frameMasks;
  }
  spriteHandle[4] = *((void **) (cacheEntry + 0x10));
  return 1;
}
#pragma pop
