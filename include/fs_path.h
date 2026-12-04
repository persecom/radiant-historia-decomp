#ifndef FS_PATH_H
#define FS_PATH_H
/* Nitro filesystem path lookup commands and directory entry limits. */
enum FsPathConstants {
    FS_PATH_SEEK_DIRECTORY = 2, FS_PATH_READ_DIRECTORY = 3,
    FS_PATH_INVALID = 6, FS_PATH_NOT_FOUND = 11,
    FS_PATH_NAME_MAX = 127, FS_PATH_ENTRY_SIZE = 0x94,
    FS_DIRECTORY_NAME_LENGTH = 0x10, FS_DIRECTORY_IS_DIRECTORY = 0x0c,
    FS_DIRECTORY_NAME = 0x14, FS_DIRECTORY_ID_MASK = 0x0fff
};
/* Archive file-allocation records and cursors used by metadata reads. */
typedef struct { unsigned int start; unsigned int end; } FsAllocationRange;
typedef struct { void *archive; unsigned int offset; } FsArchiveReadPosition;
enum FsStatConstants {
    FS_STAT_SIZE = 0x54, FS_STAT_ID = 0x50, FS_STAT_LENGTH = 0x4c,
    FS_STAT_DIRECTORY = 0x100, FS_STAT_VALID = 0x200, FS_STAT_SPECIAL = 0x400,
    FS_ALLOCATION_ENTRY_SIZE = 8, FS_STAT_NOT_FOUND = 5
};
/* Nintendo DS ARM9/ARM7 overlay table entries occupy 32 bytes. */
enum FSOverlayInfoLayout {
    FS_OVERLAY_TABLE_ENTRY_SIZE = 32,
    FS_OVERLAY_INFO_PROCESSOR = 0x20,
    FS_OVERLAY_INFO_FILE_START = 0x24,
    FS_OVERLAY_INFO_FILE_LENGTH = 0x28
};
#endif
