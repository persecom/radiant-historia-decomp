/* 19 functions from 0x020A84B8 to 0x020A94B8 (main), found by ds-decomp. */
#include "common.h"
#include "font_surface.h"
extern u8 *data_02160078, *data_02160204;
extern u8 *data_02162880;
void func_020a87b0(void *arg0);
extern void func_0210fd24();
extern void func_0210fd38();
extern void func_0210fd94();


extern void func_0210c5dc(void *);
extern void func_0210dba0(void *);
extern void (*data_02156154)(void *);
extern u32 data_02160148[];
u32 func_020a8828(u32 arg0);
extern u32 data_02155c3c;
extern u32 (*data_02156150)(s32, s32, s32);
void *func_0210c594(s32, u32);
void func_02008e68(s32, void *, u32);
void func_020a8ba4(u8 *, s32, s32, s32);
s32 func_020a916c(s32);
void func_020a8a50();
void func_020a899c(void *);
void func_020a8750(void *);
void func_020a9058(void);
void func_0210db70(void *);

void func_0210dbd0(void *);

extern void func_0210dbe8(void *);

void func_020a8a84(void *);
void func_020a8ab8(u8 *);
void func_020a8958(void *);
void func_020a8d4c();

#pragma opt_propagation off

#pragma opt_propagation on

#pragma push
#pragma scheduling off

#pragma pop

/* Copy a 2bpp 12-by-12 glyph into tiled 4bpp pixels and mark touched tiles dirty. */
void func_020a8d4c(u8 *surface, s32 x, s32 y, s32 glyphIndex)
{
  u32 *tilePixels;
  u8 *glyphPixels;
  s32 endX;
  s32 tileRowShift;
  s32 fitsSurface;
  s32 endY;
  s32 lastGlyphColumn;
  s32 pixelX;
  s32 pixelIndex;
  if (x < 0)
  {
    fitsSurface = 0;
  }
  else
    if ((x + func_020a916c(glyphIndex)) > (*((s32 *) (surface + FONT_SURFACE_WIDTH))))
  {
    fitsSurface = 0;
  }
  else
    if (y < 0)
  {
    fitsSurface = 0;
  }
  else
    if ((y + FONT_GLYPH_SIZE) > (*((s32 *) (surface + FONT_SURFACE_HEIGHT))))
  {
    fitsSurface = 0;
  }
  else
  {
    fitsSurface = 1;
  }
  if (!fitsSurface)
  {
    return;
  }
  tileRowShift = *((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT));
  glyphPixels = (((u8 *) data_02160148[FONT_GLYPH_BITMAP_SLOT]) + (glyphIndex << 5)) + (glyphIndex << 2);
  endY = y + FONT_GLYPH_SIZE;
  tilePixels = *((u32 **) (surface + FONT_SURFACE_PIXELS));
  endX = x + FONT_GLYPH_SIZE;
  lastGlyphColumn = func_020a916c(glyphIndex) - 1;
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = ((y >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + (x >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = (((y + 6) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + (x >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = (((y + 11) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + (x >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = ((y >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + lastGlyphColumn) >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = (((y + 6) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + lastGlyphColumn) >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  {
    u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
    u32 tileIndex = (((y + 11) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + lastGlyphColumn) >> 3);
    dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
  }
  if (lastGlyphColumn > 8)
  {
    {
      u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
      u32 tileIndex = ((y >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + (lastGlyphColumn >> 1)) >> 3);
      dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
    }
    {
      u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
      u32 tileIndex = (((y + 6) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + (lastGlyphColumn >> 1)) >> 3);
      dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
    }
    {
      u32 *dirtyWords = (*((u32 **) (surface + FONT_SURFACE_DIRTY_BITMAP))) + 2;
      u32 tileIndex = (((y + 11) >> 3) << (*((s32 *) (surface + FONT_SURFACE_TILE_ROW_SHIFT)))) + ((x + (lastGlyphColumn >> 1)) >> 3);
      dirtyWords[tileIndex >> 5] |= 1 << (tileIndex & 31);
    }
  }
  pixelIndex = 0;
  for (; y < endY; y++)
  {
    for (pixelX = x; pixelX < endX; pixelX++)
    {
      u32 pixel = (glyphPixels[pixelIndex >> 2] >> ((pixelIndex & 3) * 2)) & 3;
      long tileWordOffset = ((pixelX & (~7)) + (y & 7)) + ((y & (~7)) << tileRowShift);
      u32 nibbleShift = (pixelX & 7) * 4;
      pixelIndex++;
      tilePixels[tileWordOffset] &= ~(15 << nibbleShift);
      tilePixels[tileWordOffset] |= pixel << nibbleShift;
    }

  }

}

extern void func_0210fd24(u32 *, u32);
extern void func_0210fd38(u32 *, u32, u32, u32);
extern void func_0210fd94(u32 *);
extern void func_020a9068(u32);
void func_020a9058(void) {
    func_020a9068(0x1f);
}

void func_020a9068(u32 alpha) {
u8 *p=data_02162880;
s32 w,h;
s16 s,t;
*(volatile u32 *)0x40004a4=(alpha<<16)|0xc0;
*(volatile u32 *)0x4000480=0x7fff;
if(!*(s32 *)(p+0x40)) return;
w=*(s32 *)(p+0x18)<<12;
h=*(s32 *)(p+0x1c)<<12;
*(volatile u32 *)0x4000444=0;
*(volatile u32 *)0x40004a8=*(u32 *)(p+0x38);
*(volatile u32 *)0x40004ac=*(u32 *)(p+0x3c);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x44);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x48);
*(volatile u32 *)0x4000470=*(u32 *)(p+0x4c);
*(volatile u32 *)0x400046c=w;
*(volatile u32 *)0x400046c=h;
*(volatile u32 *)0x400046c=0x1000;
s=(s16)(w>>8);
t=(s16)(h>>8);
*(volatile u32 *)0x4000500=1;
*(volatile u32 *)0x4000488=0;
*(volatile u32 *)0x4000490=0;
*(volatile u32 *)0x4000488=(u16)t<<16;
*(volatile u32 *)0x4000490=0x10000;
*(volatile u32 *)0x4000488=(u16)s|((u16)t<<16);
*(volatile u32 *)0x4000490=0x10040;
*(volatile u32 *)0x4000488=(u16)s;
*(volatile u32 *)0x4000490=0x40;
*(volatile u32 *)0x4000504=0;
*(volatile u32 *)0x4000448=1;
}

extern s8 data_02150008[128];
extern u32 data_02160144;
s32 func_020a916c(s32 arg0) {
    s32 v = arg0 >= 0x80 ? 0xc : data_02150008[arg0];
    return v + data_02160144;
}

/* Decode the next text code, expanding name substitutions and resuming the parent string. */
u16 func_020a9194(u8 **cursor) {
s32 code;
if (*cursor == 0) return TEXT_CODE_END;
for (;;) {
code = *(*cursor)++;
if (code < TEXT_BYTE_CONTROL || code == TEXT_BANK1_PREFIX || ((u32)(code - TEXT_BANK4_PREFIX) <= 2)) {
switch(code) {
case TEXT_BANK1_PREFIX: code = *(*cursor)++ | 0x100; break;
case TEXT_BANK2_PREFIX: code = *(*cursor)++ | 0x200; break;
case TEXT_BANK3_PREFIX: code = *(*cursor)++ | 0x300; break;
case TEXT_BANK4_PREFIX: code = *(*cursor)++ | 0x400; break;
}
break;
}
if(code == TEXT_BYTE_END) {
if (cursor[1] == 0) { --*cursor; code = TEXT_CODE_END; break; }
*cursor = cursor[1]; cursor[1] = 0; continue;
}
code = *(*cursor)++ | ((u16)code << 8);
if(code >= TEXT_INSERT_SAVE_NAME && code <= TEXT_INSERT_NAME_2) {
cursor[1] = *cursor;
switch(code) {
case TEXT_INSERT_SAVE_NAME: *cursor = data_02160078+TEXT_SAVE_NAME_OFFSET; break;
case TEXT_INSERT_NAME_0: *cursor = data_02160204+TEXT_NAME_0_OFFSET; break;
case TEXT_INSERT_NAME_1: *cursor = data_02160204+TEXT_NAME_1_OFFSET; break;
case TEXT_INSERT_NAME_2: *cursor = data_02160204+TEXT_NAME_2_OFFSET; break;
}
continue;
}
break;
}
return code;
}

/* Decode the next glyph/control code, expanding saved and runtime name references. */
u16 func_020a932c(u8 **textCursor) {
    s32 code;
    if (*textCursor == 0) return TEXT_CODE_END;
    for (;;) {
        code = *(*textCursor)++;
        if (code < TEXT_BYTE_CONTROL || code == TEXT_BANK1_PREFIX || ((u32)(code - TEXT_BANK4_PREFIX) <= 2)) {
            switch(code) {
            case TEXT_BANK1_PREFIX: code = *(*textCursor)++ | 0x100; break;
            case TEXT_BANK2_PREFIX: code = *(*textCursor)++ | 0x200; break;
            case TEXT_BANK3_PREFIX: code = *(*textCursor)++ | 0x300; break;
            case TEXT_BANK4_PREFIX: code = *(*textCursor)++ | 0x400; break;
            }
            break;
        }
        if(code == TEXT_BYTE_END) continue;
        code = *(*textCursor)++ | ((u16)code << 8);
        if(code >= TEXT_INSERT_SAVE_NAME && code <= TEXT_INSERT_NAME_2) {
            textCursor[1] = *textCursor;
            switch(code) {
            case TEXT_INSERT_SAVE_NAME: *textCursor = data_02160078+TEXT_SAVE_NAME_OFFSET; break;
            case TEXT_INSERT_NAME_0: *textCursor = data_02160204+TEXT_NAME_0_OFFSET; break;
            case TEXT_INSERT_NAME_1: *textCursor = data_02160204+TEXT_NAME_1_OFFSET; break;
            case TEXT_INSERT_NAME_2: *textCursor = data_02160204+TEXT_NAME_2_OFFSET; break;
            }
            continue;
        }
        if (code == 0xfd14) code = 0xfd14;
        else if (code == 0xfd00) code = 0xfd00;
        break;
    }
    return code;
}

