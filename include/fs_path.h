#ifndef FS_PATH_H
#define FS_PATH_H
/* Nitro filesystem path lookup commands and directory entry limits. */
enum FsPathConstants {
    FS_PATH_SEEK_DIRECTORY = 2, FS_PATH_READ_DIRECTORY = 3,
    FS_PATH_INVALID = 6, FS_PATH_NOT_FOUND = 11,
    FS_PATH_NAME_MAX = 127, FS_PATH_ENTRY_SIZE = 0x94
};
#endif
