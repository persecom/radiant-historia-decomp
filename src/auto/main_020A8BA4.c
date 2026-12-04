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

#pragma push
#pragma opt_propagation off
void func_020a8ba4(u8 *surface, s32 x, s32 y, s32 glyph) {
    /* Copy a packed 2-bit glyph into the surface and mark its twelve rows dirty. */
    s32 zero = 0;
    s32 width, bytesPerGlyphRow, skipPixels, row, byteColumn, pixel, initialShift, fits;
    u8 *dst, *src;
    if (x < 0) fits = 0;
    else if (x + func_020a916c(glyph) > *(s32 *)(surface + FONT_SURFACE_WIDTH)) fits = 0;
    else if (y < 0) fits = 0;
    else if (y + FONT_GLYPH_SIZE > *(s32 *)(surface + FONT_SURFACE_HEIGHT)) fits = 0;
    else fits = 1;
    if (!fits) return;
    width = *(s32 *)(surface + FONT_SURFACE_WIDTH);
    dst = *(u8 **)(surface + FONT_SURFACE_PIXELS) + (x >> 2) + y * (width >> 2);
    initialShift = (x & 3) * 2;
    if (glyph < 0) {
        src = (u8 *)data_02160148[FONT_GLYPH_BITMAP_SLOT] + (glyph << 4) + (glyph << 3);
        bytesPerGlyphRow = 2;
    } else {
        src = (u8 *)data_02160148[FONT_GLYPH_BITMAP_SLOT] + (glyph << 5) + (glyph << 2);
        bytesPerGlyphRow = 3;
    }
    skipPixels = width - bytesPerGlyphRow * 4;
    row = 0;
    do {
        s32 bitShift = initialShift;
        u8 *writePtr = dst;
        u8 sourceBits;
        u8 packedPixels = *writePtr;
        byteColumn = zero;
        if (bytesPerGlyphRow > 0) {
            do {
                sourceBits = *src++;
                pixel = zero;
                do {
                    s32 remainingBits = (s32)sourceBits >> 2;
                    u8 pixelValue = sourceBits & 3;
                    sourceBits = (u8)remainingBits;
                    {
                        u8 clearMask = ~(3u << bitShift);
                        u8 positionedPixel = pixelValue << bitShift;
                        packedPixels &= clearMask;
                        packedPixels |= positionedPixel;
                    }
                    bitShift = (bitShift + 2) & 7;
                    if (bitShift == 0) { *writePtr++ = packedPixels; packedPixels = *writePtr; }
                } while (++pixel < 4);
            } while (++byteColumn < bytesPerGlyphRow);
        }
        if (bitShift == 0) *writePtr = packedPixels;
        dst = writePtr + (skipPixels >> 2);
    } while (++row < FONT_GLYPH_SIZE);
    row = 0;
    do {
        u32 scanline = y + row;
        (*(u32 **)(surface + 0x50))[2 + (scanline >> 5)] |= 1 << (scanline & 31);
    } while (++row < FONT_GLYPH_SIZE);
}
#pragma pop
