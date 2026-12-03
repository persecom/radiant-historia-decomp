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
#endif
