#ifndef FS_PATH_H
#define FS_PATH_H
/* Nitro filesystem path lookup commands and directory entry limits. */
enum FsPathConstants {
    FS_PATH_SEEK_DIRECTORY = 2, FS_PATH_READ_DIRECTORY = 3,
    FS_PATH_INVALID = 6, FS_PATH_NOT_FOUND = 11,
    FS_PATH_NAME_MAX = 127, FS_PATH_ENTRY_SIZE = 0x94
};
/* Nintendo DS ARM9/ARM7 overlay table entries occupy 32 bytes. */
enum FSOverlayInfoLayout {
    FS_OVERLAY_TABLE_ENTRY_SIZE = 32,
    FS_OVERLAY_INFO_PROCESSOR = 0x20,
    FS_OVERLAY_INFO_FILE_START = 0x24,
    FS_OVERLAY_INFO_FILE_LENGTH = 0x28
};
#endif
