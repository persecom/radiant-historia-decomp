/* 18 functions from 0x0211B0E8 to 0x0211BDE8 (main), found by ds-decomp. */
#include "common.h"
#include "screen_blit.h"
typedef struct { s32 x,y; } Vec2_bb3c;
extern const u16 data_02144d84[3][4];
extern const u16 data_02144d6c[3][4];
extern u32 *data_021701f8;
static inline s32 Mode_bb3c(u32 a) {
s32 mode=a&0x300;
if(mode!=0x100 && mode!=0x300) mode|=a&0x30000000;
return mode;
}
      static inline s32 WidthTab_bb3c(const u16 (*wtab)[4], u32 a) {
          u32 size_bits; s32 shape;
          a &= 0xc000c000;
          size_bits = a & 0xc0000000;
          a &= 0xc000;
          shape = (s32)a >> 14;
          return wtab[shape][size_bits >> 30];
          }
          static inline s32 Width_bb3c(u32 a) {
            u32 size_bits; s32 shape;
            a &= 0xc000c000;
            size_bits = a & 0xc0000000;
            a &= 0xc000;
            shape = (s32)a >> 14;
            return data_02144d84[shape][size_bits >> 30];
            }
          static inline s32 Height_bb3c(u32 a) {
          u32 size_bits; s32 shape;
          a &= 0xc000c000;
          size_bits = a & 0xc0000000;
          a &= 0xc000;
          shape = (s32)a >> 14;
          return data_02144d6c[shape][size_bits >> 30];
          }
      typedef struct { s32 w, h; } WH_bb3c_t;
      static inline WH_bb3c_t WH_bb3c(u32 a, const u16 (*wtab)[4]) {
      WH_bb3c_t r;
      u32 size_bits; s32 shape;
      a &= 0xc000c000;
      size_bits=a&0xc0000000;
      a &= 0xc000;
      shape=(s32)a>>14;
      r.w = wtab[shape][size_bits>>30];
      r.h = data_02144d6c[shape][size_bits>>30];
      return r;
      }
  static inline s32 Double_bb3c(u32 a) { return Mode_bb3c(a)==0x300; }
static inline s32 ModeWH_bb3c(const u16 (*wtab)[4], u32 a, s32 *w, s32 *h) {
    s32 mode = a & 0x300;
    u32 size_bits; s32 shape;
    if (mode != 0x100 && mode != 0x300) mode |= a & 0x30000000;
    a &= 0xc000c000;
    size_bits = a & 0xc0000000;
    a &= 0xc000;
    shape = (s32)a >> 14;
    *w = wtab[shape][size_bits >> 30];
    *h = data_02144d6c[shape][size_bits >> 30];
    return mode;
}
static inline void GetDouble_bb3c(u32 a,s32 *result) { *result=Double_bb3c(a); }
static inline void SetMode_bb3c(u32 *p,s32 mode) {
if(mode==0x100) { *(volatile u32 *)p=(*p&0xc1fffcff)|mode; }
else { *(volatile u32 *)p=(*p&0xc1fffcff)|mode; }
}
static inline void Offset_bb3c(Vec2_bb3c *p,const s32 *m,s32 w,s32 h) {
s32 x=-(w<<12),y=-(h<<12);
x+=m[0]*w; y+=m[1]*w;
x+=m[2]*h; y+=m[3]*h;
p->x+=x;p->y+=y;
}
static inline void Transform_bb3c(Vec2_bb3c *dst,const s32 *m,const Vec2_bb3c *src) {
Vec2_bb3c temp;
Vec2_bb3c *out=dst;
if(dst==src)out=&temp;
out->x=((s64)m[2]*src->y+0x1000+(s64)m[0]*src->x)>>12;
out->y=((s64)m[3]*src->y+0x1000+(s64)m[1]*src->x)>>12;
if(out==&temp) {dst->x=temp.x;dst->y=temp.y;}
}
      static inline s32 tile_offset(s32 x, s32 y, s32 width, s32 height) {
        s32 by = y / 32;
        s32 ry = y % 32;
        s32 bx = x / 32;
        s32 rx = x % 32;
        s32 bw = bx == width / 32 ? width % 32 : 32;
        s32 bh = by == height / 32 ? height % 32 : 32;
        return rx + (by * (width * 32) + bx * (bh * 32) + bw * ry);
    }
    static inline void blit_screen_tile(u16 *dst, u16 *p, s32 x, s32 y, s32 xx, s32 yy, s32 sw, s32 sh, s32 dw, s32 dh) {
        s32 by = y / 32;
        s32 ry = y % 32;
        s32 bx = x / 32;
        s32 rx = x % 32;
        s32 dby = yy / 32;
        s32 dry = yy % 32;
        s32 dbx = xx / 32;
        s32 drx = xx % 32;
        s32 bh = by == sh / 32 ? sh % 32 : 32;
        s32 dbh = dby == dh / 32 ? dh % 32 : 32;
        s32 bw = bx == sw / 32 ? sw % 32 : 32;
        s32 dbw = dbx == dw / 32 ? dw % 32 : 32;
        dst[drx + dby * (dw * 32) + dbx * (dbh * 32) + dbw * dry] =
            p[rx + by * (sw * 32) + bx * (bh * 32) + bw * ry];
    }
extern void func_02006dc4(void *, u32);
extern u32 data_02145ba4;
extern void func_02008690(u32, void *, void *, u32, u32);
extern void func_02008e08(void *, void *, u32);

extern u8 data_02144e58[16];
extern u8 data_02144e80[24];
extern u8 data_02144e98[24];
extern u8 data_02144eb0[32];
extern u16 *data_02144ee8[8];
extern u32 data_021701f4;
extern void *func_0211adb4(void *, u32, u32, u32);
extern void func_0211adf4(void *);
extern void func_0211ae38(void *);
extern u32 func_020055a0(void);
extern void func_0211b0e8(s32, u32, u32, u32, u32);
extern void func_0211b17c(s32, u32, u32, u32, u32);
extern s32 func_0211b0bc(s32);
extern s32 func_0211ae60(s32, s32, s32);
extern s32 func_0211af90(s32, s32, s32);
extern void func_02009008(void *, void *, s32);

/* Configure a text background's size, color mode, and tile/map memory bases. */
void func_0211b0e8(s32 background, u32 screenSize, u32 colorMode, u32 screenBase, u32 characterBase) {
    u32 paletteSlot;
    u32 layer;
    u32 graphicsMode;
    u16 *control;
    u32 bits;
    layer = background & 3;
    paletteSlot = 0;
    if (background <= 3) {
        graphicsMode = func_020055a0();
        if (graphicsMode != 0x20 && graphicsMode != 0x10 && graphicsMode != 0x60) {
            paletteSlot = 1;
        }
        func_0211adf4(data_02144eb0 + layer * 8);
    } else {
        func_0211ae38(data_02144eb0 + layer * 8);
    }
    control = data_02144ee8[background];
    bits = (screenSize << TEXT_BG_SIZE_SHIFT) | (screenBase << TEXT_BG_SCREEN_BASE_SHIFT) | (characterBase << TEXT_BG_CHARACTER_BASE_SHIFT) | (paletteSlot << TEXT_BG_PALETTE_SLOT_SHIFT) | (colorMode << TEXT_BG_COLOR_MODE_SHIFT);
    *control = (*control & TEXT_BG_PRESERVE_MASK) | (u16)bits;
}

/* Select an affine-compatible display mode and configure the background's size, wrapping, and VRAM bases. */
void func_0211b17c(s32 background, u32 screenSize, u32 wraparound, u32 screenBase, u32 characterBase) {
    u16 *control;
    u32 bits;
    if (background <= 3) {
        func_0211adf4(data_02144e58 + (background - 2) * 8);
    } else {
        func_0211ae38(data_02144e58 + (background - 6) * 8);
    }
    control = data_02144ee8[background];
    bits = (screenSize << EXT_BG_SIZE_SHIFT) | (screenBase << EXT_BG_SCREEN_BASE_SHIFT) | (characterBase << EXT_BG_CHARACTER_BASE_SHIFT) | (wraparound << EXT_BG_WRAP_SHIFT);
    *control = (*control & EXT_BG_PRESERVE_MASK) | (u16)bits;
}

extern u8 data_02144e38[16];
/* Configure an extended affine background and select a compatible display mode. */
void func_0211b1f8(s32 background, u32 screenSize, u32 wraparound, u32 screenBase, u32 characterBase) {
    u16 *control;
    u32 bits;
    if (background <= 3) {
        func_0211adf4(data_02144e38 + (background - 2) * 8);
    } else {
        func_0211ae38(data_02144e38 + (background - 6) * 8);
    }
    control = data_02144ee8[background];
    bits = (screenSize << EXT_BG_SIZE_SHIFT) | (screenBase << EXT_BG_SCREEN_BASE_SHIFT) | (characterBase << EXT_BG_CHARACTER_BASE_SHIFT) | (wraparound << EXT_BG_WRAP_SHIFT);
    *control = (*control & EXT_BG_PRESERVE_MASK) | (u16)bits;
}

void func_0211b274(s32 background, u32 colorMode, u32 width, u32 height, u32 screenBase, u32 characterBase) {
    /* Select a text background size for the requested dimensions and configure its VRAM bases. */
    u8 *sizeRecord = func_0211adb4(data_02144e98, width, height, height);
    func_0211b0e8(background, *(u16 *)(sizeRecord + BG_SIZE_LOOKUP_CODE), colorMode, screenBase, characterBase);
}

void func_0211b2b4(s32 background, u32 width, u32 height, u32 screenBase, u32 characterBase) {
    /* Select the smallest affine background size that holds the requested dimensions. */
    u8 *sizeRecord = func_0211adb4(data_02144e80, width, height, screenBase);
    func_0211b17c(background, *(u16 *)(sizeRecord + BG_SIZE_LOOKUP_CODE), data_021701f4, screenBase, characterBase);
}

extern u8 data_02144e68[24];
extern void func_0211b1f8(s32, u32, u32, u32, u32);
void func_0211b2f4(s32 background, u32 width, u32 height, u32 screenBase, u32 characterBase) {
    /* Select an extended affine background size and configure wrapping and VRAM bases. */
    u8 *sizeRecord = func_0211adb4(data_02144e68, width, height, screenBase);
    func_0211b1f8(background, *(u16 *)(sizeRecord + BG_SIZE_LOOKUP_CODE), data_021701f4, screenBase, characterBase);
}

s32 func_0211b334(s32 background, s32 useExtendedPalette, s32 paletteData, s32 paletteIndexMap) {
    /* Upload a background palette to extended VRAM or standard palette RAM. */
    if (useExtendedPalette != 0) {
        return func_0211ae60(func_0211b0bc(background), paletteData, paletteIndexMap);
    } else {
        return func_0211af90(background, paletteData, paletteIndexMap);
    }
}

s32 func_0211b36c(s32 background, s32 *paletteData, u16 *screenData, s32 paletteIndexMap) {
    /* Choose standard or extended palette memory from screen format and display state. */
    u16 screenFormat = screenData[BG_PALETTE_SCREEN_FORMAT];
    if (screenFormat == BG_PALETTE_TEXT_SCREEN && screenData[BG_PALETTE_SCREEN_COLOR_MODE] == BG_PALETTE_256_COLOR_MODE) {
        s32 useExtendedPalette;
        if (background <= BG_MAIN_LAST_LAYER) {
            useExtendedPalette = (*(volatile u32 *)BG_MAIN_DISPLAY_CONTROL & GX_BG_EXT_PALETTE_ENABLE) ? 1 : 0;
        } else {
            useExtendedPalette = (*(volatile u32 *)BG_SUB_DISPLAY_CONTROL & GX_BG_EXT_PALETTE_ENABLE) ? 1 : 0;
        }
        return func_0211b334(background, useExtendedPalette, (s32)paletteData, paletteIndexMap);
    } else {
        return func_0211b334(background, (*paletteData != PALETTE_FORMAT_16_COLORS && screenFormat != BG_PALETTE_AFFINE_SCREEN) ? 1 : 0, (s32)paletteData, paletteIndexMap);
    }
}

/* Upload character tiles to the selected background, after an optional reserved tile rectangle. */
void func_0211b3dc(s32 backgroundId, s32 characterDataAddress, u32 reservedImageAddress) {
    u8 *characterData = (u8 *)characterDataAddress;
    u16 *reservedImage = (u16 *)reservedImageAddress;
    s32 byteOffset = 0;
    s32 characterBase;
    u32 dataSize, dmaChannel;
    void *source;
    u8 *vramBase, *destination;
    if (reservedImage) {
        s32 tileCount = reservedImage[1] * reservedImage[2];
        s32 tileBytes = (*(u32 *)(characterData + BG_CHAR_PIXEL_FORMAT) == BG_CHAR_COLOR_256) ? BG_CHAR_TILE_BYTES_256 : BG_CHAR_TILE_BYTES_16;
        byteOffset = tileCount * tileBytes;
    }
    func_02006dc4(*(void **)(characterData + BG_CHAR_DATA), *(u32 *)(characterData + BG_CHAR_DATA_SIZE));
    characterBase = (*data_02144ee8[backgroundId] & BG_CHAR_BASE_MASK) >> 2;
    dataSize = *(u32 *)(characterData + BG_CHAR_DATA_SIZE);
    source = *(void **)(characterData + BG_CHAR_DATA);
    if (backgroundId > 3) vramBase = (u8 *)BG_SUB_VRAM;
    else vramBase = (u8 *)(BG_MAIN_VRAM + (((*(volatile u32 *)BG_MAIN_DISPLAY_CONTROL & BG_MAIN_CHAR_OFFSET_MASK) >> 24) << 16));
    destination = vramBase + (characterBase << 14);
    dmaChannel = data_02145ba4;
    if (dmaChannel > 3) dmaChannel = -1;
    if (dmaChannel != -1) func_02008690(dmaChannel, source, destination + byteOffset, dataSize, 1);
    else func_02008e08(source, destination + byteOffset, dataSize);
}

void func_0211c934(s32 *, s32 *, s32);
void func_02006dc4(void *, u32);
void func_0211b9e8(void *, void *, s32,s32,s32,s32,s32,s32,s32,s32);
/* Copy a screen resource into the selected background's map, clipped to its tile dimensions. */
void func_0211b4b8(s32 backgroundId, s32 screenResource) {
    u8 *resource = (u8 *)screenResource;
    s32 screenBlock = (*data_02144ee8[backgroundId] & BG_SCREEN_BASE_MASK) >> BG_SCREEN_BASE_SHIFT;
    u8 *destination;
    u8 *vramBase;
    s32 copyWidth, copyHeight;
    s32 backgroundWidth, backgroundHeight;
    if (backgroundId > 3) vramBase = (u8 *)BG_SUB_VRAM;
    else vramBase = (u8 *)(BG_MAIN_VRAM + (((*(volatile u32 *)BG_MAIN_DISPLAY_CONTROL & BG_MAIN_SCREEN_OFFSET_MASK) >> BG_MAIN_SCREEN_OFFSET_SHIFT) << 16));
    destination = vramBase + (screenBlock << BG_SCREEN_BLOCK_SHIFT);
    copyWidth = (u32)*(u16 *)resource >> SCREEN_BLIT_TILE_SHIFT;
    copyHeight = (u32)*(u16 *)(resource + 2) >> SCREEN_BLIT_TILE_SHIFT;
    func_0211c934(&backgroundWidth, &backgroundHeight, backgroundId);
    if (backgroundWidth <= copyWidth) copyWidth = backgroundWidth;
    if (backgroundHeight <= copyHeight) copyHeight = backgroundHeight;
    func_02006dc4(resource + BG_SCREEN_DATA, *(u32 *)(resource + BG_SCREEN_DATA_BYTES));
    func_0211b9e8(destination, resource, 0, 0, 0, 0, backgroundWidth, backgroundHeight, copyWidth, copyHeight);
}

void func_0211b584(s32 background, s32 mapFormat, u32 colorMode, u32 width, u32 height, u32 screenBase, u32 characterBase) {
    /* Configure a background for the screen-map format and dimensions. */
    switch (mapFormat) {
        case SCREEN_BLIT_TEXT_16:
            func_0211b274(background, colorMode, width, height, screenBase, characterBase);
            break;
        case SCREEN_BLIT_AFFINE_8:
            func_0211b2b4(background, width, height, screenBase, characterBase);
            break;
        case SCREEN_BLIT_AFFINE_16:
            func_0211b2f4(background, width, height, screenBase, characterBase);
            break;
    }
}

#pragma push
#pragma scheduling off
void func_0211b614(void *dst, void *src, s32 sx, s32 sy, s32 dx, s32 dy, s32 dw, s32 dh, s32 w, s32 h) {
    s32 ey = sy + h;
    register u16 *p = (u16 *)src + 6;
    s32 ex = sx + w;
    s32 sh = (u32)*(u16 *)((u8*)src+2) >> 3;
    s32 sw = (u32)*(u16 *)src >> 3;
    s32 yy = dy;
 s32 sw32=sw*32;
    s32 x, xx;
    for (; sy < ey; sy++, yy++) {
        for (x = sx, xx = dx; x < ex; x++, xx++) {
            u16 *q = p + tile_offset(x, sy, sw32/32, sh);
            ((u16 *)dst)[tile_offset(xx, yy, dw, dh)] = *q;
        }
    }
}
#pragma pop
/* Copy an affine 8-bit screen-map rectangle, with coordinates and strides in tiles. */
void func_0211b83c(u8 *dst, u8 *screen, s32 srcX, s32 srcY, s32 dstX, s32 dstY, s32 dstStride, s32 width, s32 height) {
    s32 srcStride = (u32)(*(u16 *)screen) >> SCREEN_BLIT_TILE_SHIFT;
    s32 endY = srcY + height;
    s32 dstOffset = (dstY * dstStride) + dstX;
    u8 *srcRow = (screen + BG_SCREEN_DATA) + (srcY * srcStride + srcX);
    u8 *dstRow = dst + dstOffset;
    s32 y;
    for (y = srcY; y < endY; y++) {
        func_02009008(srcRow, dstRow, width);
        srcRow += srcStride;
        dstRow += dstStride;
    }
}

#pragma opt_propagation off
/* Copy a rectangle of 16-bit screen entries into a linear destination tilemap. */
void func_0211b8a4(u8 *destination, u8 *screenData, s32 sourceX, s32 sourceY, s32 destinationX, s32 destinationY, s32 destinationStride, s32 width, s32 height)
{
    s32 sourceStride = ((u32)(*((u16 *)screenData))) >> SCREEN_BLIT_TILE_SHIFT;
    s32 rowBytes = width * 2;
    s32 endY = sourceY + height;
    u8 *sourceRow = (screenData + BG_SCREEN_DATA) + (((sourceY * sourceStride) + sourceX) * 2);
    s32 destinationOffset = (destinationY * destinationStride) + destinationX;
    u8 *destinationRow = destination + (destinationOffset * 2);
    s32 row;
    for (row = sourceY; row < endY; row++) {
        func_02008e08(sourceRow, destinationRow, rowBytes);
        sourceRow += sourceStride * 2;
        destinationRow += destinationStride * 2;
    }
}
#pragma opt_propagation on
extern void func_0211b3dc(s32, s32, u32);
extern void func_0211b4b8(s32, s32);
/* Load the supplied background palette, character tiles, and screen map into VRAM. */
void func_0211b910(s32 backgroundId, u32 screenData, u32 characterData, u32 paletteData, u32 reservedImage, u32 paletteIndexMap) {
    if (paletteData != 0 && screenData != 0) {
        func_0211b36c(backgroundId, (s32 *)paletteData, (u16 *)screenData, paletteIndexMap);
    }
    if (characterData != 0) {
        func_0211b3dc(backgroundId, characterData, reservedImage);
    }
    if (screenData != 0) {
        func_0211b4b8(backgroundId, screenData);
    }
}

#pragma push
#pragma optimization_level 4
void func_0211b96c(s32 arg0, u16 *arg1, u32 arg2, u32 arg3, u32 arg4, unsigned long long arg5, u32 arg6, u32 arg7)
{
  u32 flag = 0;
  u16 a = arg1[3];
  u16 b = arg1[0];
  u16 *new_var;
  u16 c;
  new_var = arg1;
  if (new_var[2] != 0)
  {
    flag = 1;
  }
  func_0211b584(arg0, a, flag, b, c, arg6, arg7);
  func_0211b910(arg0, (u32) arg1, arg2, arg3, arg4, arg5);
  c = new_var[1];
}
#pragma pop

/* Clip a tile rectangle against source and destination bounds, then copy it by screen format. */
void func_0211b9e8(void *destination, void *source, s32 sourceX, s32 sourceY, s32 destinationX, s32 destinationY, s32 destinationWidth, s32 destinationHeight, s32 copyWidth, s32 copyHeight) {
    if (destinationX < 0) { destinationX = -destinationX; sourceX += destinationX; copyWidth -= destinationX; destinationX = 0; }
    if (destinationY < 0) { destinationY = -destinationY; sourceY += destinationY; copyHeight -= destinationY; destinationY = 0; }
    if (destinationX + copyWidth > destinationWidth) copyWidth -= destinationX + copyWidth - destinationWidth;
    if (destinationY + copyHeight > destinationHeight) copyHeight -= destinationY + copyHeight - destinationHeight;
    if (sourceX < 0) { sourceX = -sourceX; destinationX += sourceX; copyWidth -= sourceX; sourceX = 0; }
    if (sourceY < 0) { sourceY = -sourceY; destinationY += sourceY; copyHeight -= sourceY; sourceY = 0; }
    if (sourceX + copyWidth > (s32)((u32)*(u16 *)source >> SCREEN_BLIT_TILE_SHIFT)) copyWidth -= sourceX + copyWidth - ((u32)*(u16 *)source >> SCREEN_BLIT_TILE_SHIFT);
    if (sourceY + copyHeight > (s32)((u32)((u16 *)source)[SCREEN_BLIT_HEIGHT_HALFWORD] >> SCREEN_BLIT_TILE_SHIFT)) copyHeight -= sourceY + copyHeight - ((u32)((u16 *)source)[SCREEN_BLIT_HEIGHT_HALFWORD] >> SCREEN_BLIT_TILE_SHIFT);
    if (copyWidth <= 0 || copyHeight <= 0) return;
    switch (((u16 *)source)[SCREEN_BLIT_FORMAT_HALFWORD]) {
    case SCREEN_BLIT_TEXT_16: func_0211b614(destination, source, sourceX, sourceY, destinationX, destinationY, destinationWidth, destinationHeight, copyWidth, copyHeight); break;
    case SCREEN_BLIT_AFFINE_8: func_0211b83c(destination, source, sourceX, sourceY, destinationX, destinationY, destinationWidth, copyWidth, copyHeight); break;
    case SCREEN_BLIT_AFFINE_16: func_0211b8a4(destination, source, sourceX, sourceY, destinationX, destinationY, destinationWidth, copyWidth, copyHeight); break;
    }
}

#pragma push
#pragma opt_register_coloring off
void func_0211bb3c(const s32 *m, u32 *sprite, const Vec2_bb3c *translation) {
    Vec2_bb3c pos;
    s16 x = (s16)((*sprite & 0x1ff0000) >> 16);
    register s16 y;
    s32 mode, w, h;
    if (x > 255) x |= 0xff00;
    pos.x = x << 12;
    y = *sprite & 255;
    if (y > 127) y |= 0xff00;
    pos.y = y << 12;
    if (Mode_bb3c(*sprite) == 0x300) {
        u32 attr = *sprite & 0xc000c000;
        u32 size = (attr & 0xc0000000) >> 30;
        s32 shape = (s32)(attr & 0xc000) >> 14;
        w = data_02144d84[shape][size];
        h = data_02144d6c[shape][size];
        pos.x += w << 11;
        pos.y += h << 11;
    }
    Transform_bb3c(&pos, m, &pos);
    mode = data_021701f8[1];
    if (mode) {
        mode = mode == 2 ? 0x300 : 0x100;
        {
            u32 *p2 = sprite;
            if (mode != 0x100) { *(s32 *)p2 = (*p2 & 0xc1fffcff) | mode; }
            else { *p2 = (*p2 & 0xc1fffcff) | mode; }
        }
    }
    mode = Double_bb3c(*sprite);
    h = Height_bb3c(*sprite) >> 1;
    w = Width_bb3c(*sprite) >> 1;
    {
        s32 oy = -(h << 12), ox = -(w << 12);
        ox += w * m[0]; oy += w * m[1];
        ox += h * m[2]; oy += h * m[3];
        pos.y += oy; pos.x += ox;
    }
    switch (mode) {
        case 0: break;
        default:
            pos.x -= w << 12;
            pos.y -= h << 12;
            break;
    }
    ((volatile Vec2_bb3c *)&pos)->x += translation->x;
    ((volatile Vec2_bb3c *)&pos)->y += translation->y;
    *sprite = (*sprite & 0xfe00ff00) | ((pos.y >> 12) & 255) | (((pos.x >> 12) & 511) << 16);
}
#pragma pop
