#ifndef ROM_ARCHIVE_H
#define ROM_ARCHIVE_H

/* Cartridge header file-system table locations and ROM archive procedure mask. */
enum RomArchiveLayout {
    ROM_HEADER_FNT_OFFSET = 0x40, ROM_HEADER_FNT_SIZE = 0x44,
    ROM_HEADER_FAT_OFFSET = 0x48, ROM_HEADER_FAT_SIZE = 0x4c,
    ROM_ARCHIVE_FLAGS = 0x14, ROM_ARCHIVE_LOADED = 2,
    ROM_ARCHIVE_PROCEDURE_MASK = 0x682,
    ROM_ARCHIVE_DIRECT_FILE_INDEX = 0xffff
};

#endif
