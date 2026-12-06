/* 33 functions from 0x02118234 to 0x021191F0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad[0x100]; u16 entries[128][4]; u8 tail[0x40]; } UnkOamBuffer;
extern UnkOamBuffer data_0216e274[];
#include "oam_transfer.h"
extern OamFn data_02155e9c[5];
extern void func_02003770(void *, u32, u32);
extern void func_020037d4(void *, u32, u32);
extern void func_02006dc4(void *, u32);
static inline u8 *GetOamEntries(u32 index) { return ((UnkOamBuffer *)data_0216e274)[index].pad + 0x100; }
extern u32 data_02145ba4;
extern void func_02006d8c(void *,u32);
extern void func_02008568(u32,void *,u32,u32,u32);
extern void func_02008e24(u32,void *,u32);

extern void func_02118234(void *);
extern void func_02118430(void *);
#pragma push
#pragma opt_peephole off
/* Upload the managed sprite attributes and affine matrices to hardware OAM. */
void func_02118234(void *manager)
{
  u16 firstEntry;
  u16 lastEntry;
  OamFn uploadAttributes;
  u16 entryIndex;
  u16 byteOffset;
  u16 unusedCount;
  u8 *unusedDestination;
  int startByteOffset;
  u8 *oam;
  u32 type;
  OamManager_2118234 *range = manager;
  if (range->full != 0)
  {
    type = range->type;
    firstEntry = range->first;
    lastEntry = range->last;
    oam = GetOamEntries(type);
    entryIndex = ((lastEntry - firstEntry) + 1) * OAM_ENTRY_BYTES;
    startByteOffset = firstEntry * OAM_ENTRY_BYTES;
    byteOffset = startByteOffset;
    func_02006dc4(oam + (firstEntry * OAM_ENTRY_BYTES), entryIndex);
    switch (type)
    {
      case OAM_MAIN_ENGINE:
        func_02003770(oam + startByteOffset, byteOffset, entryIndex);
        break;

      case OAM_SUB_ENGINE:
        func_020037d4(oam + startByteOffset, byteOffset, entryIndex);
        break;

    }

    return;
  }
  else
  {
    u16 attributeOffset;
    u16 entryCount;
    u8 *attributeSource;
    type = range->type;
    firstEntry = range->first;
    lastEntry = range->last;
    oam = GetOamEntries(type);
    attributeSource = oam + (firstEntry * OAM_ENTRY_BYTES);
    entryCount = (lastEntry - firstEntry) + 1;
    attributeOffset = firstEntry * OAM_ENTRY_BYTES;
    uploadAttributes = data_02155e9c[type];
    for (entryIndex = 0; entryIndex < entryCount; entryIndex++)
    {
      uploadAttributes(attributeSource, attributeOffset, OAM_ATTRIBUTE_BYTES);
      attributeOffset += OAM_ENTRY_BYTES;
      attributeSource += OAM_ENTRY_BYTES;
    }

  }
  {
    s32 hasAffineRange = 0;
    if (range->affineLimit <= (range->affineLast + 1))
    {
      if (range->affineFirst <= range->affineLast)
      {
        hasAffineRange = 1;
      }
    }
    if (hasAffineRange == 0)
    {
      return;
    }
  }
  {
    OamFn uploadAffine;
    u16 matrixIndex;
    u16 matrixOffset;
    u16 matrixCount;
    u8 *matrixSource;
    type = range->type;
    oam = GetOamEntries(type);
    firstEntry = range->affineFirst;
    matrixSource = oam + (firstEntry * OAM_AFFINE_STRIDE);
    matrixCount = (((volatile OamManager_2118234 *) range)->affineLast - firstEntry) + 1;
    matrixOffset = firstEntry * OAM_AFFINE_STRIDE;
    uploadAffine = data_02155e9c[type];
    for (matrixIndex = 0; matrixIndex < matrixCount; matrixIndex++)
    {
      uploadAffine(matrixSource + 6, matrixOffset + 6, 2);
      uploadAffine(matrixSource + 14, matrixOffset + 14, 2);
      uploadAffine(matrixSource + 22, matrixOffset + 22, 2);
      uploadAffine(matrixSource + 30, matrixOffset + 30, 2);
      matrixOffset += OAM_AFFINE_STRIDE;
      matrixSource += OAM_AFFINE_STRIDE;
    }

  }
}
#pragma push
#pragma opt_loads off
void func_02118430(void *arg0)
{
  u8 *p = arg0;
 OamManager_2118234 *range=arg0;
  if (*((u32 *) (p + 0x14)))
  {
    u32 size;
    register u8 *dst;
    s32 valid = 0;
    u32 channel;
    if (((*((u16 *) (p + 8))) <= ((*((u16 *) (p + 6))) + 1)) && ((*((u16 *) (p + 4))) <= (*((u16 *) (p + 6)))))
    {
      valid = 1;
    }
    if (!valid)
    {
      size = 0;
    }
    else
    {
      size = ((u16) (((*((u16 *) (p + 6))) - (*((u16 *) (p + 4)))) + 1)) * 8;
    }
    dst = (u8 *)((u32)data_0216e274+range->type*0x540+0x100);
    dst += *(u16 *)(p+4)*8;
    func_02006d8c(dst, size);
    channel = data_02145ba4;
    if (channel > 3)
    {
      channel = -1;
    }
    if (channel != (-1))
    {
      func_02008568(channel, dst, 0xc0, size, 1);
    }
    else
    {
      func_02008e24(0xc0, dst, size);
    }
  }
  else
  {
    u16 count = ((*((u16 *) (p + 6))) - (*((u16 *) (p + 4)))) + 1;
    register u8 *dst = (u8 *)((u32)data_0216e274+range->type*0x540+0x100);
    u16 i;
    dst += *(u16 *)(p+4)*8;
    for (i = 0; i < count; i++)
    {
      *((u16 *) dst) = 0xc0;
      dst += 8;
    }
  }
  *((u16 *) (p + 8)) = *((u16 *) (p + 4));
  *((u16 *) (p + 0xe)) = *((u16 *) (p + 0xa));
}
#pragma pop
