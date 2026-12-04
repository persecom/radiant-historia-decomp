/* 23 functions from 0x020ADE8C to 0x020AEDC0 (main), found by ds-decomp. */
#include "common.h"

#include "texture_resource_init.h"

extern TextureResourceInitEntry data_02150788[];
extern void func_02008f74(void *, s32, u32);
extern void *func_020ade60(s32);
extern u8 *func_0203be10(s32);
extern s32 func_0203be60(u8 *, s32, s32);
extern void func_020aed5c(s32);
extern void func_020aea1c(void);
extern void func_020ae530(void);
extern void func_0203be4c(void *);
extern void func_021098ac(void *);
extern u8 *func_020adda8(void);
extern void func_020a994c(void *);

void func_020adf34(void **arg0)
{
  s32 i;
  u8 *obj;
  TextureResourceInitEntry *entry;
  for (i = 0;; i++)
  {
    entry = &data_02150788[i];
    if ((&data_02150788[i])->textureName == 0)
    {
      return;
    }
    obj = func_0203be10(1);
    if ((&data_02150788[i])->paletteName != 0)
    {
      func_0203be60(obj, entry->textureName, entry->paletteName);
    }
    else
    {
      func_0203be60(obj, entry->textureName, entry->textureName);
    }
    *((u32 *) (obj + 0x10)) = entry->widthShift;
    *((u32 *) (obj + 0x14)) = entry->heightShift;
    *((u32 *) (obj + 0x18)) = entry->format;
    arg0[i] = obj;
  }

}
