/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"

typedef struct { u32 f[6]; } Row24;
static inline u32 RoundupSize_02124cf8(u32 s) { return (s == 0) ? 16 : ((s + 15) & (~15)); }
extern Row24 data_0215617c[];
extern u32 data_02156160[];
extern u16 data_02173170;
extern u32 data_02156150;
extern u32 data_02156154;
extern void func_021205ec(u32, void *, s32);
extern void (*data_02156130[8])(s32 *, u8 *);
extern void (*data_02156110[8])(s32 *, u8 *);

extern void func_02003c78(void);
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_02124c78(void);

extern Row24 data_02156194, data_021561ac;
extern Row24 *data_02156168[];

extern int func_02124e60(void);

#pragma push
#pragma opt_strength_reduction off

#pragma pop

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma scheduling off

#pragma push
#pragma optimization_level 1

#pragma optimization_level 4
#pragma opt_propagation off

#pragma opt_propagation off

#pragma opt_propagation on

#pragma opt_propagation off

#pragma opt_propagation on

extern u32 data_02173174[];
extern u32 (*data_02156158)(u32, s32, s32);
extern s32 (*data_0215615c)(void);
extern void func_02125038(void);
extern u32 func_02124ef8(u32, s32, s32);
extern s32 func_02125014(void);

#pragma opt_strength_reduction off

#pragma push
#pragma opt_register_coalescing on
u32 func_02124cf8(u32 size, u32 flag)
{
  u32 addr;
  register int i asm("r4");
  register u32 sz asm("r3");
  sz = (size == 0) ? (16) : ((size + 15) & (~15));
  int ok;
  Row24 *q;
  Row24 *p;
  if (sz >= 0x7fff0)
  {
    return 0;
  }
  if (flag)
  {
    for (i = 0; i < 2; i++)
    {
      p = (Row24 *) data_02156160[i];
      if (p->f[2] && ((p->f[1] - p->f[0]) >= sz))
      {
        switch (*((u16 *) (&p->f[4])))
        {
          case 0:
            q = &data_02156194;
            break;

          case 3:
            q = &data_021561ac;
            break;

          default:
            q = 0;
            break;

        }

        if (q->f[2] && ((q->f[1] - q->f[0]) >= (sz / 2)))
        {
          u32 start = *((volatile u32 *) (&p->f[0]));
          p->f[0] = sz;
          p->f[0] = start + p->f[0];
          q->f[0] += sz / 2;
          addr = start + p->f[5];
          ok = 1;
          goto done;
        }
      }
    }

  }
  else
  {
    for (i = 0; i < 5; i++)
    {
      p = data_02156168[i];
      if (p->f[2] && ((p->f[1] - p->f[0]) >= sz))
      {
        u32 start = (*((volatile u32 *) (&p->f[1]))) - sz;
        p->f[1] = start;
        addr = start + p->f[5];
        ok = 1;
        goto done;
      }
    }

  }
  ok = 0;
  done:
  if (!ok)
  {
    return 0;
  }

  return (((sz >> 4) << 16) | ((addr >> 3) & 0xffff)) | (flag << 31);
}
#pragma pop
s32 func_02124e60(void) {
    return 0;
}

void func_02124e68(u32 *savedArenaEdges) {
    /* Save both allocation edges of each of the five texture VRAM arenas. */
    s32 arenaIndex;
    for (arenaIndex = 0; arenaIndex < 5; arenaIndex++) {
        savedArenaEdges[arenaIndex * 2] = data_0215617c[arenaIndex].f[0];
        savedArenaEdges[arenaIndex * 2 + 1] = data_0215617c[arenaIndex].f[1];
    }
}

/* Initialize the frame palette VRAM arena and optionally install its default allocation callbacks. */
void func_02124eac(u32 capacity, s32 useAsDefault) {
    data_02173174[PALETTE_VRAM_CAPACITY] = capacity;
    func_02125038();
    if (useAsDefault != 0) {
        data_02156158 = func_02124ef8;
        data_0215615c = func_02125014;
    }
}

/* Allocate aligned palette VRAM from either edge and encode its address and size in a key. */
u32 func_02124ef8(u32 size, s32 fourColor, s32 direction) {
    u32 address = 0; s32 allocated; u32 totalSize, edge, padding, end;
    if (size == 0) size = 8; else size = (size + 7) & ~7;
    if (size >= 0x7fff8) return 0;
    if (direction == PALETTE_VRAM_ALLOCATE_LOW) {
        edge = data_02173174[PALETTE_VRAM_LOW_EDGE];
        if (fourColor) padding = (8 - (edge & 7)) & 7; else padding = (16 - (edge & 15)) & 15;
        totalSize = size + padding;
        if (data_02173174[PALETTE_VRAM_HIGH_EDGE] - edge >= totalSize) {
            end = edge + totalSize;
            if (fourColor && end > PALETTE_VRAM_4COLOR_LIMIT) allocated = 0;
            else { address = edge + padding; data_02173174[PALETTE_VRAM_LOW_EDGE] += totalSize; allocated = 1; }
        } else allocated = 0;
    } else {
        edge = data_02173174[PALETTE_VRAM_HIGH_EDGE];
        if (edge >= size) {
            if (fourColor) padding = (edge - size) & 7; else padding = (edge - size) & 15;
            totalSize = size + padding;
            if (edge - data_02173174[PALETTE_VRAM_LOW_EDGE] >= totalSize) {
                if (fourColor && edge > PALETTE_VRAM_4COLOR_LIMIT) allocated = 0;
                else { allocated = 1; address = *(volatile u32 *)&data_02173174[PALETTE_VRAM_HIGH_EDGE] - totalSize; data_02173174[PALETTE_VRAM_HIGH_EDGE] = address; }
            } else goto fail;
        } else goto fail;
    }
    goto done;
fail: allocated = 0;
done:
    if (allocated) { u32 addressUnits = (address << 13) >> 16; u32 sizeUnits = size >> 3; return (sizeUnits << 16) | addressUnits; }
    return 0;
}

s32 func_02125014(void) {
    return 0;
}

extern int func_02124e60(void);
void func_0212501c(u32 *arg0) {
    arg0[0] = data_02173174[0];
    arg0[1] = data_02173174[1];
}

void func_02125038(void) {
    data_02173174[0] = 0;
    data_02173174[1] = data_02173174[2];
}

/* Advance a transfer ring index, wrapping at the queue's capacity. */
u16 func_02125054(u32 *queue, u32 index) {
    return (index + 1) % queue[TRANSFER_QUEUE_CAPACITY / 4];
}

s32 func_02125074(u8 *arg0) {
    return *(u16 *)(arg0 + 0xc) == *(u32 *)(arg0 + 4);
}

s32 func_0212508c(u8 *arg0) {
    return *(u16 *)(arg0 + 0xc) == 0;
}

extern void func_0200439c(void);
extern void func_020043f8(u32, u32, u32);
extern void func_02004544(void);
/* Upload texture bytes while temporarily mapping the texture VRAM banks for CPU access. */
void func_021250a0(u32 sourceAddress, u32 textureOffset, u32 byteCount) {
    func_0200439c();
    func_020043f8(sourceAddress, textureOffset, byteCount);
    func_02004544();
}

extern void func_02004588(void);
extern void func_020045bc(u32, u32, u32);
extern void func_0200462c(void);
/* Upload texture palette bytes and restore the original VRAM bank mapping. */
void func_021250cc(u32 sourceAddress, u32 paletteOffset, u32 byteCount) {
    func_02004588();
    func_020045bc(sourceAddress, paletteOffset, byteCount);
    func_0200462c();
}

extern void func_02004668(void);
extern void func_020046f8(void *, void *);
extern void func_020047d4(void);
void func_021250f8(void *source, void *unusedDestination, void *byteCount) {
    /* Upload clear-image color data and restore the original VRAM bank mapping. */
    func_02004668();
    ((void (*)(void *, void *))func_020046f8)(source, byteCount);
    func_020047d4();
}

extern void func_02004764(void *, void *);
void func_0212511c(void *source, void *unusedDestination, void *byteCount) {
    /* Upload clear-image depth data while temporarily mapping its VRAM banks to LCDC. */
    func_02004668();
    ((void (*)(void *, void *))func_02004764)(source, byteCount);
    func_020047d4();
}

void func_02125140(void) {
    func_02003c78();
}

extern void func_02003d58(void);
void func_0212514c(void) {
    func_02003d58();
}

extern void func_02003e38(void);
void func_02125158(void) {
    func_02003e38();
}

extern void func_02003f18(void);
void func_02125164(void) {
    func_02003f18();
}

extern void func_020038f8(void);
void func_02125170(void) {
    func_020038f8();
}

extern void func_020039d8(void);
void func_0212517c(void) {
    func_020039d8();
}

extern void func_02003ab8(void);
void func_02125188(void) {
    func_02003ab8();
}

extern void func_02003b98(void);
void func_02125194(void) {
    func_02003b98();
}

