/* 10 functions from 0x020EA188 to 0x020EB180 (main), found by ds-decomp. */
#include "common.h"
#include "sprite_draw.h"
typedef struct {s32 x,y,z;} Vec_EAAE0;
static inline u32 GetRenderId(const u8 *node) {return node[0x104];}
extern s32 data_02160a80[4];

extern u32 data_02160a90[5];
extern u8 data_021518c0[8];
extern s32 func_0210dba0(void *);
extern s32 func_021086d4();
extern char data_02151784[],data_0215179c[],data_021517b4[],data_021517c8[],data_021517e4[],data_02151800[],data_0215181c[],data_0215183c[],data_02151860[],data_0215187c[],data_0215189c[];
extern u32 data_02155c3c;
extern void *func_0210957c(s32);
extern void func_0210950c(void *);
extern void func_02005e80(char *,const char *,...);
extern void *func_021092d8(char *);
extern s32 func_02092ab0(void *,s32);
extern s32 func_0210cd20(void *,s32);
extern void func_021091b4(void);
extern s32 func_02108620(void *,char *,char *,char *,s32);
extern void func_021093b0(void *);
extern u8 *func_02109f3c(void *);
extern s32 func_020020bc(u32,u32);
extern s32 func_02002080(u32,u32);
extern u8 *func_0210c594(u32,u32);
extern void func_02108680(void *, u32, s32);
extern void *func_0210a4cc(void);
extern s32 func_020f1ffc(void *, s32, s32, s32);
extern void func_0210c5dc(void *);
extern void *func_0210eb98(void *, s32);
extern void func_0210f3ac(void *, void *, s32);
extern s32 func_0210db70(void *);
extern void func_020eaae0(void);
extern s32 data_02170248[],data_02170204[];
extern void func_02001134(void *,void *);
extern void func_02002028(s32);
extern s64 func_02001fd0(void);
static inline void ProjectRenderPosition(const Vec_EAAE0 *pos,s32 *outX,s32 *outY){
const s32 *m=data_02170248,*p=data_02170204;
register s32 z,y;
s32 x,py,px,sy,sx;
s64 inv;
x=m[9]+(s32)(((s64)pos->x*m[0]+(s64)pos->y*m[3]+(s64)pos->z*m[6])>>12);
y=m[10]+(s32)(((s64)pos->x*m[1]+(s64)pos->y*m[4]+(s64)pos->z*m[7])>>12);
z=m[11]+(s32)(((s64)pos->x*m[2]+(s64)pos->y*m[5]+(s64)pos->z*m[8])>>12);
func_02002028(p[15]+(s32)(((s64)x*p[3]+(s64)y*p[7]+(s64)z*p[11])>>12));
px=p[12]+(s32)(((s64)x*p[0]+(s64)y*p[4]+(s64)z*p[8])>>12);
py=p[13]+(s32)(((s64)x*p[1]+(s64)y*p[5]+(s64)z*p[9])>>12);
inv=func_02001fd0();
sy=(s32)((inv*py+0x80000000LL)>>32);
sy=(sy+4096)>>1;
sy=((sy<<7)+(sy<<6)+2048)>>12;
sx=(s32)((inv*px+0x80000000LL)>>32);
sx=((((sx+4096)>>1)<<8)+2048)>>12;
sy=192-sy;
*outX=sx;*outY=sy;
}
extern s32 func_020ebddc(void *, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160a6c;
#pragma push
#pragma optimization_level 4
#pragma scheduling off
s32 func_020ea188(u8 *actor, s32 spriteId, u8 sourceKind)
{
  /* Load actor sprite files and cache the available animation groups. */
  char csvPath[40];
  char cellPath[50];
  char imagePath[50];
  char palettePath[50];
  s32 zero = 0;
  void *reader = 0;
  s32 usesCachedReader = zero;
  u8 *cacheEntry;
  if (sourceKind == ACTOR_SPRITE_WORLD)
  {
    func_02005e80(csvPath, data_02151784);
  }
  else if (((u8)(sourceKind + 255)) <= 1)
  {
    if (func_0210957c(zero))
    {
      reader = func_0210957c(zero);
      csv_reset_fields(reader);
      usesCachedReader = 1;
    }
    else
    {
      func_02005e80(csvPath, data_0215179c);
    }
  }
  data_02160a80[1] = zero;
  data_02160a80[2] = zero;
  data_02160a80[3] = zero;
  if (!usesCachedReader)
  {
    reader = func_021092d8(csvPath);
  }
  if (func_02092ab0(reader, spriteId) != -1)
  {
    data_02160a80[1] = func_0210cd20(reader, zero);
    data_02160a80[2] = func_0210cd20(reader, zero);
    data_02160a80[3] = func_0210cd20(reader, zero);
  }
  func_021091b4();
  if (data_02160a80[1] && data_02160a80[2] && data_02160a80[3])
  {
    if (sourceKind == ACTOR_SPRITE_WORLD)
    {
      func_02005e80(cellPath, data_021517b4, data_02160a80[1]);
      func_02005e80(imagePath, data_021517c8, data_02160a80[2]);
      func_02005e80(palettePath, data_021517e4, data_02160a80[3]);
    }
    else if (sourceKind == ACTOR_SPRITE_FIELD_OBJECT)
    {
      func_02005e80(cellPath, data_02151800, data_02160a80[1]);
      func_02005e80(imagePath, data_0215181c, data_02160a80[2]);
      func_02005e80(palettePath, data_0215183c, data_02160a80[3]);
    }
    else if (sourceKind == ACTOR_SPRITE_FIELD_PLAYER)
    {
      func_02005e80(cellPath, data_02151860, data_02160a80[1]);
      func_02005e80(imagePath, data_0215187c, data_02160a80[2]);
      func_02005e80(palettePath, data_0215189c, data_02160a80[3]);
    }
    if (!func_02108620(*((void **)actor), cellPath, imagePath, palettePath, zero))
    {
      return zero;
    }
  }
  if ((!usesCachedReader) && reader)
  {
    func_021093b0(reader);
  }
  cacheEntry = func_02109f3c(*((void **)((*((u8 **)((*((u8 **)actor)) + SPRITE_DRAW_RESOURCE))) + 8)));
  if (!(*((u8 **)(cacheEntry + SPRITE_CACHE_ANIMATION_GROUPS))))
  {
    if (sourceKind <= ACTOR_SPRITE_FIELD_OBJECT)
    {
      u16 sequenceCount = *(*((u16 **)((*((u8 **)((*((u8 **)actor)) + SPRITE_DRAW_RESOURCE))) + 0xc)));
      s32 direction;
      s32 sequenceIndex;
      s32 groupIndex;
      u8 *group;
      u16 groupCount = ((func_020020bc(sequenceCount, 2) != 0) ? 1 : 0) + func_02002080(sequenceCount, 2);
      u8 *groups = (u8 *)func_0210c594(groupCount * ACTOR_SPRITE_GROUP_BYTES, data_02155c3c);
      group = groups;
      for (groupIndex = 0; groupIndex < groupCount; groupIndex++, group += ACTOR_SPRITE_GROUP_BYTES)
      {
        sequenceIndex = groupIndex * 2;
        *((u16 *)(group + ACTOR_SPRITE_GROUP_FIRST)) = sequenceIndex;
        group[ACTOR_SPRITE_GROUP_MASK] = 0;
        for (direction = 0; direction < 2; direction++, sequenceIndex++)
        {
          s32 isEmpty;
          if (sequenceCount <= sequenceIndex)
            break;
          isEmpty = func_021086d4(*((void **)actor), (u16)sequenceIndex) == 0;
          if (!isEmpty)
            group[ACTOR_SPRITE_GROUP_MASK] |= (u8)(1 << direction);
        }
      }
      *((u8 **)(cacheEntry + SPRITE_CACHE_ANIMATION_GROUPS)) = groups;
    }
    else if (sourceKind == ACTOR_SPRITE_FIELD_PLAYER)
    {
      u16 sequenceCount = *(*((u16 **)((*((u8 **)((*((u8 **)actor)) + SPRITE_DRAW_RESOURCE))) + 0xc)));
      u16 groupCount = ((func_020020bc(sequenceCount, 4) != 0) ? 1 : 0) + func_02002080(sequenceCount, 4);
      u8 *groups = (u8 *)func_0210c594(groupCount * ACTOR_SPRITE_GROUP_BYTES, data_02155c3c);
      u8 *group;
      s32 groupIndex;
      group = groups;
      for (groupIndex = 0; groupIndex < groupCount; groupIndex++, group += ACTOR_SPRITE_GROUP_BYTES)
      {
        *((u16 *)(group + ACTOR_SPRITE_GROUP_FIRST)) = groupIndex;
        group[ACTOR_SPRITE_GROUP_MASK] |= 1;
      }
      *((u8 **)(cacheEntry + SPRITE_CACHE_ANIMATION_GROUPS)) = groups;
    }
  }
  *((u8 **)(actor + ACTOR_SPRITE_GROUPS)) = *((u8 **)(cacheEntry + SPRITE_CACHE_ANIMATION_GROUPS));
  return 1;
}
#pragma pop
