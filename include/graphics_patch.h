#ifndef GRAPHICS_PATCH_H
#define GRAPHICS_PATCH_H

/* NCGR/NCBR character data and linked source-region descriptors. */
enum GraphicsPatchLayout {
    GRAPHICS_DATA_HEIGHT = 0, GRAPHICS_DATA_WIDTH = 2,
    GRAPHICS_DATA_FORMAT = 4, GRAPHICS_DATA_PIXELS = 0x14,
    GRAPHICS_PATCH_DEST_X = 0x100, GRAPHICS_PATCH_DEST_Y = 0x102,
    GRAPHICS_PATCH_SOURCE_X = 0x104, GRAPHICS_PATCH_SOURCE_Y = 0x106,
    GRAPHICS_PATCH_WIDTH = 0x108, GRAPHICS_PATCH_HEIGHT = 0x10a,
    GRAPHICS_PATCH_BITMAP = 0x10c, GRAPHICS_PATCH_NEXT = 0x118
};
/* NCLR palette patches reuse the region descriptor's Y fields as bank indices. */
enum PalettePatchLayout {
    PALETTE_PATCH_DATA = 0xc,
    PALETTE_PATCH_DEST_BANK = 0x102,
    PALETTE_PATCH_SOURCE_BANK = 0x106,
    PALETTE_PATCH_NEXT = 0x118,
    PALETTE_PATCH_BANK_BYTES = 0x20,
    PALETTE_PATCH_MAX_BANK = 0xf,
    PALETTE_PATCH_PATH_BYTES = 0x100
};
enum GraphicsPatchFormat {
    GRAPHICS_PATCH_FORMAT_4BPP = 3, GRAPHICS_PATCH_FORMAT_8BPP = 4
};

/* Owned graphics attachment: two buffers and a resource released with its VRAM wrapper. */
enum GraphicsAttachmentLayout {
    GRAPHICS_OWNER_ATTACHMENT = 0x58,
    GRAPHICS_ATTACHMENT_BUFFER_0 = 0,
    GRAPHICS_ATTACHMENT_BUFFER_8 = 8,
    GRAPHICS_ATTACHMENT_RESOURCE = 0x14
};
/* Owned resource entries belong to a type list and may occupy a two-dimensional cache slot. */
enum OwnedResourceEntryLayout {
    OWNED_RESOURCE_PAYLOAD = 0x1c, OWNED_RESOURCE_LIST_INDEX = 0x20,
    OWNED_RESOURCE_CACHE_X = 0x21, OWNED_RESOURCE_CACHE_Y = 0x22,
    OWNED_RESOURCE_LIST_BYTES = 12, OWNED_RESOURCE_CACHE_VALUE_WORD = 2
};
/* Registered character graphics pair: character resource followed by its palette. */
enum GraphicsResourcePairLayout {
    GRAPHICS_RESOURCE_PAIR_BYTES = 8,
    GRAPHICS_RESOURCE_PAIR_CHARACTER = 0,
    GRAPHICS_RESOURCE_PAIR_PALETTE = 1
};
/* Borrowed entries link into category lists and refer to a terrain cache cell. */
enum BorrowedResourceLayout {
    BORROWED_RESOURCE_LISTS = 0x48, BORROWED_RESOURCE_LIST_INDEX = 0xc,
    BORROWED_RESOURCE_CACHE_X = 0xd, BORROWED_RESOURCE_CACHE_Y = 0xe,
    BORROWED_RESOURCE_LIST_BYTES = 12, BORROWED_RESOURCE_CACHE_VALUE_WORD = 2
};
/* Sprite instance wrapper; fields without established semantics retain offset names. */
typedef struct SpriteInstance {
    void *drawObject;
    u32 unk_04;
    u32 unk_08;
    u16 unk_0c;
    u16 unk_0e;
    u32 unk_10;
    u32 unk_14;
    u16 unk_18;
    u16 unk_1a;
} SpriteInstance;
#endif
