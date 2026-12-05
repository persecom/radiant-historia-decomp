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
/* Create a 2-bit font texture surface and register it with the current update list. */
void *func_020a84b8(s32 widthShift, s32 heightShift) {
    s32 width = 8 << widthShift;
    s32 height = 8 << heightShift;
    u8 *surface = (u8 *)func_0210c594(FONT_TEXTURE_SURFACE_SIZE, data_02155c3c);
    u32 textureKey;
    u32 dirtyRowBytes;
    u32 *dirtyRows;

    *(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES) = (width * height) >> 2;
    *(void **)(surface + FONT_SURFACE_PIXELS) = func_0210c594(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0x10);
    textureKey = data_02156150(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0, 0);
    *(u32 *)(surface + FONT_TEXTURE_KEY) = textureKey;
    *(u32 *)(surface + FONT_TEXTURE_IMAGE_PARAMS) = ((u16)textureKey & ~0xE0000000) | 0x48000000 | (widthShift << 20) | (heightShift << 23) | 0x20000000;
    *(u32 *)(surface + FONT_TEXTURE_PALETTE_BASE) = (u16)data_02160148[0] & ~0xE0000000;
    *(s32 *)(surface + FONT_TEXTURE_FIELD_40) = 1;
    *(s32 *)(surface + FONT_SURFACE_WIDTH) = width;
    *(s32 *)(surface + FONT_SURFACE_HEIGHT) = height;
    *(void (**)(void))(surface + 0x0) = (void (*)(void))func_020a8ba4;
    *(void (**)(void))(surface + 0x4) = func_020a8a50;
    *(void (**)(void *))(surface + 0x8) = func_020a899c;
    *(void (**)(void *))(surface + 0xc) = func_020a8750;
    dirtyRowBytes = (((u32)(height + 0x1f)) >> 5) << 2;
    dirtyRows = (u32 *)func_0210c594((s32)(dirtyRowBytes + 8), data_02155c3c);
    dirtyRows[0] = (u32)height;
    dirtyRows[1] = dirtyRowBytes;
    *(u32 **)(surface + FONT_TEXTURE_DIRTY_ROWS) = dirtyRows;
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 8, *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 4));
    func_020a899c(surface);
    *(void (**)(void))(surface + FONT_TEXTURE_UPDATE_TASK) = func_020a9058;
    *(s32 *)(surface + FONT_TEXTURE_UPDATE_PRIORITY) = 0x3ec;
    *(void **)(surface + FONT_TEXTURE_UPDATE_OWNER) = surface;
    func_0210db70(surface + FONT_TEXTURE_UPDATE_TASK);
    return surface;
}

void func_0210dbd0(void *);
/* Create a 2-bit font texture surface and register its update task. */
void *func_020a8604(s32 widthShift, s32 heightShift) {
    s32 width = 8 << widthShift;
    s32 height = 8 << heightShift;
    u8 *surface = (u8 *)func_0210c594(FONT_TEXTURE_SURFACE_SIZE, data_02155c3c);
    u32 textureKey;
    u32 dirtyRowBytes;
    u32 *dirtyRows;

    *(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES) = (width * height) >> 2;
    *(void **)(surface + FONT_SURFACE_PIXELS) = func_0210c594(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0x10);
    textureKey = data_02156150(*(s32 *)(surface + FONT_TEXTURE_PIXEL_BYTES), 0, 0);
    *(u32 *)(surface + FONT_TEXTURE_KEY) = textureKey;
    *(u32 *)(surface + FONT_TEXTURE_IMAGE_PARAMS) = ((u16)textureKey & ~0xE0000000) | 0x48000000 | (widthShift << 20) | (heightShift << 23) | 0x20000000;
    *(u32 *)(surface + FONT_TEXTURE_PALETTE_BASE) = (u16)data_02160148[0] & ~0xE0000000;
    *(s32 *)(surface + FONT_TEXTURE_FIELD_40) = 1;
    *(s32 *)(surface + FONT_SURFACE_WIDTH) = width;
    *(s32 *)(surface + FONT_SURFACE_HEIGHT) = height;
    *(void (**)(void))(surface + 0x0) = (void (*)(void))func_020a8ba4;
    *(void (**)(void))(surface + 0x4) = func_020a8a50;
    *(void (**)(void *))(surface + 0x8) = func_020a899c;
    *(void (**)(void *))(surface + 0xc) = func_020a87b0;
    dirtyRowBytes = (((u32)(height + 0x1f)) >> 5) << 2;
    dirtyRows = (u32 *)func_0210c594((s32)(dirtyRowBytes + 8), data_02155c3c);
    dirtyRows[0] = (u32)height;
    dirtyRows[1] = dirtyRowBytes;
    *(u32 **)(surface + FONT_TEXTURE_DIRTY_ROWS) = dirtyRows;
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 8, *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 4));
    func_020a899c(surface);
    *(void (**)(void))(surface + FONT_TEXTURE_UPDATE_TASK) = func_020a9058;
    *(s32 *)(surface + FONT_TEXTURE_UPDATE_PRIORITY) = 0x3ec;
    *(void **)(surface + FONT_TEXTURE_UPDATE_OWNER) = surface;
    func_0210dbd0(surface + FONT_TEXTURE_UPDATE_TASK);
    return surface;
}

void func_020a8750(void *object) {
    /* Unregister a font texture surface and release its dirty rows, texture, pixels, and storage. */
    u8 *surface = (u8 *)object;
    if (*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS));
    }
    func_0210dba0(surface + FONT_TEXTURE_UPDATE_TASK);
    data_02156154(*(void **)(surface + FONT_TEXTURE_KEY));
    if (*(void **)(surface + FONT_SURFACE_PIXELS) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_SURFACE_PIXELS));
        *(void **)(surface + FONT_SURFACE_PIXELS) = NULL;
    }
    if (surface != NULL) {
        func_0210c5dc(surface);
    }
}

extern void func_0210dbe8(void *);
void func_020a87b0(void *object) {
    /* Unregister a font texture surface's alternate update task and release its resources. */
    u8 *surface = (u8 *)object;
    if (*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS));
    }
    func_0210dbe8(surface + FONT_TEXTURE_UPDATE_TASK);
    data_02156154(*(void **)(surface + FONT_TEXTURE_KEY));
    if (*(void **)(surface + FONT_SURFACE_PIXELS) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_SURFACE_PIXELS));
        *(void **)(surface + FONT_SURFACE_PIXELS) = NULL;
    }
    if (surface != NULL) {
        func_0210c5dc(surface);
    }
}

void func_020a8810(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x3C) = func_020a8828(arg1);
}

u32 func_020a8828(u32 arg0) {
    return (u16)data_02160148[arg0] & ~0xE0000000;
}

void func_020a8a84(void *);
void func_020a8ab8(u8 *);
void func_020a8958(void *);
void func_020a8d4c();
void *func_020a8844(s32 destinationRowWidth, s32 destinationBaseTile, s32 columns, s32 rows) {
    /* Allocate a tiled font surface, its pixel buffer, and a dirty-tile bitmap. */
    u8 *surface = func_0210c594(FONT_TILED_SURFACE_SIZE, data_02155c3c);
    u32 tileCount = columns * rows;
    u32 bitmapBytes;
    u32 *dirtyTiles;
    *(u32 *)(surface + FONT_TILED_PIXEL_BYTES) = tileCount << FONT_TILE_BYTE_SHIFT;
    *(void **)(surface + FONT_SURFACE_PIXELS) = func_0210c594(tileCount << FONT_TILE_BYTE_SHIFT, 0x10);
    bitmapBytes = ((tileCount + 31) >> 5) << 2;
    dirtyTiles = func_0210c594(bitmapBytes + 8, data_02155c3c);
    dirtyTiles[0] = tileCount;
    dirtyTiles[1] = bitmapBytes;
    *(u32 **)(surface + FONT_SURFACE_DIRTY_BITMAP) = dirtyTiles;
    *(s32 *)(surface + FONT_TILED_DEST_ROW_WIDTH) = destinationRowWidth;
    *(s32 *)(surface + FONT_TILED_DEST_BASE_TILE) = destinationBaseTile;
    *(s32 *)(surface + FONT_TILED_COLUMNS) = columns;
    *(s32 *)(surface + FONT_TILED_ROWS) = rows;
    *(s32 *)(surface + FONT_SURFACE_WIDTH) = columns << FONT_TILE_PIXEL_SHIFT;
    *(s32 *)(surface + FONT_SURFACE_HEIGHT) = rows << FONT_TILE_PIXEL_SHIFT;
    for (*(s32 *)(surface + FONT_SURFACE_TILE_ROW_SHIFT) = 6; *(s32 *)(surface + FONT_SURFACE_TILE_ROW_SHIFT) != 0; --*(s32 *)(surface + FONT_SURFACE_TILE_ROW_SHIFT)) {
        if ((1 << *(s32 *)(surface + FONT_SURFACE_TILE_ROW_SHIFT)) == columns) break;
    }
    for (*(s32 *)(surface + FONT_TILED_DEST_ROW_SHIFT) = 6; *(s32 *)(surface + FONT_TILED_DEST_ROW_SHIFT) != 0; --*(s32 *)(surface + FONT_TILED_DEST_ROW_SHIFT)) {
        if ((1 << *(s32 *)(surface + FONT_TILED_DEST_ROW_SHIFT)) == destinationRowWidth) break;
    }
    *(void (**)(void))(surface + 0) = func_020a8d4c;
    *(void (**)(void *))(surface + 4) = func_020a8a84;
    *(void (**)(u8 *))(surface + 8) = func_020a8ab8;
    *(void (**)(void *))(surface + 12) = func_020a8958;
    return surface;
}

/* Release a tiled font surface's dirty bitmap, pixel buffer, and storage. */
void func_020a8958(void *object) {
    u8 *surface = (u8 *)object;
    if (*(void **)(surface + FONT_SURFACE_DIRTY_BITMAP) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_SURFACE_DIRTY_BITMAP));
    }
    if (*(void **)(surface + FONT_SURFACE_PIXELS) != NULL) {
        func_0210c5dc(*(void **)(surface + FONT_SURFACE_PIXELS));
        *(void **)(surface + FONT_SURFACE_PIXELS) = NULL;
    }
    if (surface != NULL) {
        func_0210c5dc(surface);
    }
}

#pragma opt_propagation off
/* Queue transfers for dirty rows of a 2-bit font texture, then clear their dirty bits. */
void func_020a899c(void *surfaceArg) {
    u8 *surface = surfaceArg;
    u32 transferContext[FONT_TRANSFER_CONTEXT_WORDS];
    u32 row = 0;
    u32 textureAddressBits = *(u32 *)(surface + FONT_TEXTURE_KEY) << 16;
    s32 width = *(s32 *)(surface + FONT_SURFACE_WIDTH);
    u32 height = *(u32 *)(surface + FONT_SURFACE_HEIGHT);
    u32 textureOffset = textureAddressBits >> 13;
    u32 sourceAddress = *(u32 *)(surface + FONT_SURFACE_PIXELS);
    s32 rowBytes = width >> 2;
    func_0210fd24(transferContext, row);
    while (row < height) {
        if (((u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + 8))[row >> 5] & (1 << (row & 31))) {
            func_0210fd38(transferContext, textureOffset, sourceAddress, rowBytes);
            *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + ((row >> 5) << 2) + 8) &= ~(1 << (row & 31));
        }
        row++;
        textureOffset += rowBytes;
        sourceAddress += rowBytes;
    }
    func_0210fd94(transferContext);
}
#pragma opt_propagation on
void func_020a8a50(void *textureSurface) {
    /* Clear the font texture pixels and mark every row for upload. */
    u8 *surface = textureSurface;
    func_02008e68(0, *(void **)(surface + FONT_SURFACE_PIXELS), *(u32 *)(surface + FONT_TEXTURE_PIXEL_BYTES));
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + FONT_DIRTY_BITMAP_BITS, *(u32 *)((u8 *)*(void **)(surface + FONT_TEXTURE_DIRTY_ROWS) + FONT_DIRTY_BITMAP_BYTE_COUNT));
}

/* Clear tiled font pixels and mark every tile dirty for upload. */
void func_020a8a84(void *surfaceArg) {
    u8 *surface = surfaceArg;
    func_02008e68(0, *(void **)(surface + FONT_SURFACE_PIXELS), *(u32 *)(surface + FONT_TILED_PIXEL_BYTES));
    func_02008e68(-1, (u8 *)*(void **)(surface + FONT_SURFACE_DIRTY_BITMAP) + FONT_DIRTY_BITMAP_BITS, *(u32 *)((u8 *)*(void **)(surface + FONT_SURFACE_DIRTY_BITMAP) + FONT_DIRTY_BITMAP_BYTE_COUNT));
}

/* Upload dirty font tiles, coalescing adjacent transfers, then clear their dirty bits. */
void func_020a8ab8(u8 *surface) {
    s32 baseTile;
    s32 rows;
    rows = *(s32 *)(surface + FONT_TILED_ROWS);
    baseTile = *(s32 *)(surface + FONT_TILED_DEST_BASE_TILE);
    u32 transfer[FONT_TRANSFER_CONTEXT_WORDS];
    u32 tileIndex = 0;
    s32 column, row;
    s32 destinationRowShift = *(s32 *)(surface + FONT_TILED_DEST_ROW_SHIFT);
    s32 columns = *(s32 *)(surface + FONT_TILED_COLUMNS);
    func_0210fd24(transfer, FONT_BG_TILE_TRANSFER_KIND);
    for (row = 0; row < rows; row++) {
        for (column = 0; column < columns; column++, tileIndex++) {
            u32 word = tileIndex >> 5, bit = tileIndex & 31;
            if ((*(u32 **)(surface + FONT_SURFACE_DIRTY_BITMAP))[word + FONT_DIRTY_BITMAP_HEADER_WORDS] & (1 << bit)) {
                func_0210fd38(transfer, (baseTile + column + (row << destinationRowShift)) << FONT_TILE_BYTE_SHIFT, *(u8 **)(surface + FONT_SURFACE_PIXELS) + (column << FONT_TILE_BYTE_SHIFT) + (row << (*(s32 *)(surface + FONT_SURFACE_TILE_ROW_SHIFT) + FONT_TILE_BYTE_SHIFT)), FONT_TILE_BYTES);
                (*(u32 **)(surface + FONT_SURFACE_DIRTY_BITMAP))[word + FONT_DIRTY_BITMAP_HEADER_WORDS] &= ~(1 << bit);
            }
        }
    }
    func_0210fd94(transfer);
}

#pragma push
#pragma scheduling off
