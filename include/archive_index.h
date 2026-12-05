#ifndef ARCHIVE_INDEX_H
#define ARCHIVE_INDEX_H
/* Six-byte disk entries are zero-extended to eight bytes before bitfield access.
 * Direct entries store size in words; collision entries store a list offset. */
typedef union ArchiveIndexEntry {
    u8 bytes[8];
    struct {
        u32 hasCollisions : 1;
        u32 sizeOrListOffset : 25;
        u32 offsetLow : 6;
        u32 offsetHigh : 16;
    } fields;
} ArchiveIndexEntry;
enum ArchiveIndexConstants {
    ARCHIVE_INDEX_HEADER_SIZE = 8,
    ARCHIVE_INDEX_ENTRY_SIZE = 6
};
/* An archive range tracks position, byte size, archive offset, and a status byte. */
enum ArchiveFileRangeOffset {
    ARCHIVE_RANGE_POSITION = 0, ARCHIVE_RANGE_SIZE = 4,
    ARCHIVE_RANGE_OFFSET = 8, ARCHIVE_RANGE_STATUS = 0xc
};
enum ArchiveCursorSeekOrigin {
    ARCHIVE_CURSOR_SEEK_START = 0,
    ARCHIVE_CURSOR_SEEK_CURRENT = 1,
    ARCHIVE_CURSOR_SEEK_BACK_FROM_LIMIT = 2
};
/* Bounded read cursor: position is relative to the base used for read offsets. */
typedef struct ArchiveReadCursor {
    u32 position;
    u32 baseOffset;
    u32 limit;
} ArchiveReadCursor;
/* Palette resources embed a three-target palette proxy followed by VRAM ownership. */
enum PaletteResourceAllocation { PALETTE_RESOURCE_BYTES = 0x24 };
/* Image proxy plus its texture allocation, texture parameters, and cache ownership. */
enum CharacterProxyAllocation { CHARACTER_PROXY_BYTES = 0x34 };
#endif
