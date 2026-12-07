/* 4 functions from 0x0203E8C0 to 0x0203F038 (main), found by ds-decomp. */
#include "common.h"
#include "quad_renderer.h"

extern u8 *data_021600a0;
extern u16 data_021626a6;
extern u8 *data_02160200;
extern u32 gLcgState[3];
extern void func_020ec8cc(void *, s32, s32);
extern void func_020ec548(void *);
static inline u32 random_0203e8c0(u16 limit) {
              u32 seed;
              register u32 r;
              u32 tmp;
              seed = gLcgState[1] * gLcgState[0] + gLcgState[2];
              gLcgState[0] = seed;
              r = seed >> 16;
              if (limit != 0) {
                  tmp = r * limit;
                  r = tmp >> 16;
              }
              return r;
          }
static inline s32 rand_0203e8c0(s32 max) {
    if (!max) return 0;
    return random_0203e8c0((u16)(max*2))-max;
}
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern void func_0210da14(u8 *);
extern void func_0210dba0(u8 *);
extern void func_0210dbe8(s32);
extern void *data_02155c3c;
extern void func_0203efc4(void);
extern void func_0203f038(void);
extern void *func_0210c594(s32, void *);
extern void func_021167ac(void *, s32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0203faf4(void);
#pragma push
#pragma opt_strength_reduction off
#pragma scheduling off
void func_0203e8c0(void)
{
  u8 **g = (u8 **) (&data_021600a0);
  u16 mask = 0x7fff;
  s32 one = 1;
  u8 new_var;
  s32 zero = 0;
  u8 *node = *((u8 **) (((u8 **) (&data_021600a0))[1] + 0x28));
  u8 *obj;
  u8 *next;
  if (node != NULL)
  {
    while (node != NULL)
    {
      obj = *((u8 **) node);
      *((u32 *) (node + 8)) = zero;
      if (((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x38))) == 0) && ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x34))) == (*((u16 *) (node + 6)))))
      {
        *((u32 *) (node + 8)) = one;
        if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x36))) != (*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x34))))
        {
          *((s32 *) (node + 0xc)) = -(*((u8 *) (node + 0x18)));
          func_020ec8cc(obj, one, zero);
        }
      }
      if (((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3e))) == 0) && ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3a))) == (*((u16 *) (node + 6)))))
      {
        *((u32 *) (node + 8)) = one;
        if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3c))) != (*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3a))))
        {
          *((s32 *) (node + 0xc)) = (*((u8 *) (node + 0x18))) + 0x100;
          func_020ec8cc(obj, one, zero);
        }
      }
      if ((*((u32 *) (node + 8))) != 0)
      {
        if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x34))) == (*((u16 *) (node + 6))))
        {
          if ((*((u32 *) (node + 0x1c))) == 1)
          {
            *((s32 *) (node + 0xc)) = (*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x50))) + 0x80;
          }
          else
          {
            if ((data_021626a6 & 0x400) || ((*((u32 *) ((*((u8 **) (&data_02160200))) + 0x160))) & 4))
            {
              *((u32 *) (node + 0x1c)) = one;
            }
            *((s32 *) (node + 0xc)) += *((u8 *) (node + 0x18));
            if ((*((s32 *) (node + 0xc))) > ((*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x50))) + 0x80))
            {
              *((s32 *) (node + 0xc)) = (*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x50))) + 0x80;
            }
          }
        }
        else
          if ((*((u32 *) (node + 0x1c))) == 1)
        {
          *((s32 *) (node + 0xc)) = (*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x54))) + 0x80;
        }
        else
        {
          if ((data_021626a6 & 0x400) || ((*((u32 *) ((*((u8 **) (&data_02160200))) + 0x160))) & 4))
          {
            *((u32 *) (node + 0x1c)) = one;
          }
          *((s32 *) (node + 0xc)) -= *((u8 *) (node + 0x18));
          if ((*((s32 *) (node + 0xc))) < ((*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x54))) + 0x80))
          {
            *((s32 *) (node + 0xc)) = (*((s32 *) (((u8 **) (&data_021600a0))[1] + 0x54))) + 0x80;
          }
        }
      }
      else
      {
        func_020ec8cc(obj, zero, one);
      }
      if ((*((u8 *) (((u8 **) (&data_021600a0))[1] + 0x40))) & 1)
      {
        if ((*((u16 *) (node + 6))) == 1)
        {
          *((u16 *) (obj + 0x3c)) = zero;
        }
      }
      else
        if ((*((u16 *) (node + 6))) == 1)
      {
        *((u16 *) (obj + 0x3c)) = mask;
      }
      if ((*((u8 *) (((u8 **) (&data_021600a0))[1] + 0x41))) & 1)
      {
        if ((*((u16 *) (node + 6))) == 2)
        {
          *((u16 *) (obj + 0x3c)) = zero;
        }
      }
      else
        if ((*((u16 *) (node + 6))) == 2)
      {
        *((u16 *) (obj + 0x3c)) = mask;
      }
      node = *((u8 **) (node + 0x24));
    }
  }
  if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x38))) == 0)
  {
    *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x36)) = *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x34));
  }
  if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3e))) == 0)
  {
    *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3c)) = *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3a));
  }
  if (((u8 **) (&data_021600a0))[1][0x40] & 2)
  {
    {
      u8 *cfg = ((u8 **) (&data_021600a0))[1];
      s32 value;
      u16 r;
      if (cfg[0x42])
      {
        r = (u16)(random_0203e8c0((u16) (cfg[0x42] * 2)) );
        value = r - cfg[0x42];
      }
      else
      {
        value = 0;
      }
      *((s16 *) (cfg + 0x44)) = value;
    }
    {
      u8 *cfg = ((u8 **) (&data_021600a0))[1];
      s32 value;
      u16 r;
      if (cfg[0x42])
      {
        r = (u16)(random_0203e8c0((u16) (cfg[0x42] * 2)) );
        value = r - cfg[0x42];
      }
      else
      {
        value = 0;
      }
      *((s16 *) (cfg + 0x46)) = value;
    }
  }
  if (((u8 **) (&data_021600a0))[1][0x41] & 2)
  {
    {
      u8 *cfg = ((u8 **) (&data_021600a0))[1];
      s32 value;
      u16 r;
      if (cfg[0x48])
      {
        r = (u16)(random_0203e8c0((u16) (cfg[0x48] * 2)) );
        value = r - cfg[0x48];
      }
      else
      {
        value = 0;
      }
      *((s16 *) (cfg + 0x4a)) = value;
    }
    {
      u8 *cfg = ((u8 **) (&data_021600a0))[1];
      s32 value;
      u16 r;
      if (cfg[0x48])
      {
        r = (u16)(random_0203e8c0((u16) (cfg[0x48] * 2)) );
        value = r - cfg[0x48];
      }
      else
      {
        value = 0;
      }
      *((s16 *) (cfg + 0x4c)) = value;
    }
  }
  node = *((u8 **) (((u8 **) (&data_021600a0))[1] + 0x28));
  while (node)
  {
    next = *((u8 **) (node + 0x24));
    obj = *((u8 **) node);
    if ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x38))) == (*((u16 *) (node + 6))))
    {
      *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x38)) = zero;
      func_020ec8cc(obj, zero, one);
      func_021168f8(((u8 **) (&data_021600a0))[1] + 0x28, node);
      func_020ec548(obj);
      if (node != NULL)
      {
        func_0210c5dc(node);
        node = NULL;
      }
      *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x36)) = zero;
      func_020ec8cc(obj, one, zero);
    }
    if ((node != NULL) && ((*((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3e))) == (*((u16 *) (node + 6)))))
    {
      *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3e)) = zero;
      func_020ec8cc(obj, zero, one);
      func_021168f8(((u8 **) (&data_021600a0))[1] + 0x28, node);
      func_020ec548(obj);
      if (node != NULL)
      {
        func_0210c5dc(node);
        node = NULL;
      }
      *((u16 *) (((u8 **) (&data_021600a0))[1] + 0x3c)) = zero;
      func_020ec8cc(obj, one, zero);
    }
    if (node != NULL)
    {
      if (((*((u8 *) (((u8 **) (&data_021600a0))[1] + 0x40))) & 2) && ((*((u16 *) (node + 6))) == 1))
      {
        *((s32 *) (obj + 0x14)) = ((*((s32 *) (node + 0xc))) + (*((s16 *) (((u8 **) (&data_021600a0))[1] + 0x44)))) << 12;
        *((s32 *) (obj + 0x18)) = ((*((s32 *) (node + 0x10))) + (*((s16 *) (((u8 **) (&data_021600a0))[1] + 0x46)))) << 12;
      }
      else
        if (((*((u8 *) (((u8 **) (&data_021600a0))[1] + 0x41))) & 2) && ((*((u16 *) (node + 6))) == 2))
      {
        *((s32 *) (obj + 0x14)) = ((*((s32 *) (node + 0xc))) + (*((s16 *) (((u8 **) (&data_021600a0))[1] + 0x4a)))) << 12;
        *((s32 *) (obj + 0x18)) = ((*((s32 *) (node + 0x10))) + (*((s16 *) (((u8 **) (&data_021600a0))[1] + 0x4c)))) << 12;
      }
      else
      {
        *((s32 *) (obj + 0x14)) = (*((s32 *) (node + 0xc))) << 12;
      }
    }
    node = next;
  }
}
#pragma pop
/* Allocate the textured overlay, register its tasks, and load its texture resources. */
void func_0203ee20(s32 drawListMode) {
    s32 updatePriority = TEXTURED_OVERLAY_TASK_PRIORITY;
    if (data_021600a0 != NULL) {
        return;
    }
    data_021600a0 = func_0210c594(TEXTURED_OVERLAY_SIZE, data_02155c3c);
    func_021167ac(data_021600a0 + TEXTURED_OVERLAY_TEXTURES, TEXTURED_OVERLAY_TEXTURE_LINK_OFFSET);
    *(void (**)(void))(data_021600a0 + TEXTURED_OVERLAY_UPDATE_CALLBACK) = func_0203efc4;
    *(s32 *)(data_021600a0 + TEXTURED_OVERLAY_UPDATE_PRIORITY) = updatePriority;
    func_0210d9e4(data_021600a0);
    if (drawListMode == TEXTURED_OVERLAY_CURRENT_DRAW_LIST) {
        *(void (**)(void))(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK) = func_0203f038;
        *(s32 *)(data_021600a0 + TEXTURED_OVERLAY_DRAW_PRIORITY) = updatePriority - TEXTURED_OVERLAY_DRAW_PRIORITY_DELTA;
        func_0210db70(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK);
    } else if (drawListMode == TEXTURED_OVERLAY_FIXED_DRAW_LIST) {
        *(void (**)(void))(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK) = func_0203f038;
        *(s32 *)(data_021600a0 + TEXTURED_OVERLAY_DRAW_PRIORITY) = updatePriority - TEXTURED_OVERLAY_DRAW_PRIORITY_DELTA;
        func_0210dbd0(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK);
    }
    func_0203faf4();
    *(u16 *)(data_021600a0 + TEXTURED_OVERLAY_VISIBLE_PARTS) = 0;
    *(u8 *)(data_021600a0 + TEXTURED_OVERLAY_ENABLED) = 1;
}

/* Free overlay textures, unregister its update and draw tasks, and release the overlay. */
void func_0203ef0c(s32 drawListMode) {
    u8 *texture;
    if (data_021600a0 == NULL) {
        return;
    }
    texture = *(u8 **)(data_021600a0 + TEXTURED_OVERLAY_TEXTURES);
    while (texture != NULL) {
        u8 *nextTexture = *(u8 **)(texture + TEXTURED_OVERLAY_TEXTURE_NEXT);
        linked_list_remove(data_021600a0 + TEXTURED_OVERLAY_TEXTURES, texture);
        if (*(void **)(texture + TEXTURED_OVERLAY_TEXTURE_DATA) != NULL) {
            func_0210c5dc(*(void **)(texture + TEXTURED_OVERLAY_TEXTURE_DATA));
            *(u32 *)(texture + TEXTURED_OVERLAY_TEXTURE_DATA) = 0;
        }
        if (texture != NULL) {
            func_0210c5dc(texture);
        }
        texture = nextTexture;
    }
    func_0210da14(data_021600a0);
    if (drawListMode == 0) {
        func_0210dba0(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK);
    } else {
        func_0210dbe8((s32)(data_021600a0 + TEXTURED_OVERLAY_DRAW_TASK));
    }
    if (data_021600a0 != NULL) {
        func_0210c5dc(data_021600a0);
        data_021600a0 = NULL;
    }
}

/* Advance the enabled overlay blink timer, toggling its visible phase every 16 frames. */
void func_0203efc4(void) {
    u16 blinkState = *(u16 *)(data_021600a0 + TEXTURED_OVERLAY_BLINK);
    u32 frameCount;
    u16 visiblePhase;
    if (!(blinkState & TEXTURED_OVERLAY_BLINK_ENABLED)) return;
    frameCount = (u16)(blinkState & ~TEXTURED_OVERLAY_BLINK_FLAGS);
    frameCount++;
    visiblePhase = blinkState & TEXTURED_OVERLAY_BLINK_PHASE;
    frameCount = (u16)frameCount;
    if (frameCount > TEXTURED_OVERLAY_BLINK_LAST_FRAME) { visiblePhase ^= TEXTURED_OVERLAY_BLINK_PHASE; frameCount = 0; }
    *(u16 *)(data_021600a0 + TEXTURED_OVERLAY_BLINK) = frameCount;
    *(u16 *)(data_021600a0 + TEXTURED_OVERLAY_BLINK) |= (u16)(visiblePhase | TEXTURED_OVERLAY_BLINK_ENABLED);
}
