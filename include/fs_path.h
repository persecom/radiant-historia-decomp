#ifndef FS_PATH_H
#define FS_PATH_H
/* Nitro filesystem path lookup commands and directory entry limits. */
/* Archive names use four inline bytes or one of sixteen shared long-name slots. */
enum FsArchiveNameConstants {
    FS_ARCHIVE_INLINE_NAME_MAX = 3,
    FS_ARCHIVE_NAME_MAX = 15,
    FS_ARCHIVE_NAME_SLOT_SIZE = 16,
    FS_ARCHIVE_NAME_SLOT_COUNT = 16,
    FS_ARCHIVE_NEXT_OFFSET = 4,
    FS_ARCHIVE_NAME_REGISTERED = 1
};
/* Temporary archive commands use a 72-byte file handle with the archive at word two. */
enum FsTemporaryFileLayout {
    FS_TEMPORARY_FILE_WORDS = 0x12, FS_FILE_ARCHIVE_WORD = 2
};
/* Temporary find-path request overlays a file's command argument area. */
enum FsFindPathLayout {
    FS_FIND_PATH_FILE_BYTES = 0x48, FS_FIND_PATH_COMMAND = 4,
    FS_FIND_PATH_ARCHIVE = 0x30, FS_FIND_PATH_DIRECTORY = 0x34,
    FS_FIND_PATH_FILE_ID = 0x36, FS_FIND_PATH_NAME_OFFSET = 0x38,
    FS_FIND_PATH_STRING = 0x3c, FS_FIND_PATH_IS_DIRECTORY = 0x40,
    FS_FIND_PATH_RESULT = 0x44
};
enum FsPathConstants {
    FS_PATH_SEEK_DIRECTORY = 2, FS_PATH_READ_DIRECTORY = 3,
    FS_PATH_INVALID = 6, FS_PATH_NOT_FOUND = 11,
    FS_PATH_NAME_MAX = 127, FS_PATH_ENTRY_SIZE = 0x94,
    FS_DIRECTORY_NAME_LENGTH = 0x10, FS_DIRECTORY_IS_DIRECTORY = 0x0c,
    FS_DIRECTORY_NAME = 0x14, FS_DIRECTORY_ID_MASK = 0x0fff
};
/* Directory command output: position, identifier, kind and a bounded filename. */
typedef struct FsDirectoryEntry {
    unsigned int unk00;
    union {
        unsigned int fileId;
        struct { unsigned short directoryId; unsigned short unk06; } directory;
    } id;
    unsigned int unk08;
    unsigned int isDirectory;
    unsigned int nameLength;
    unsigned char name[128];
} FsDirectoryEntry;
enum FsDirectoryStatLayout {
    FS_DIR_COMMAND_OUTPUT = 0x30, FS_DIR_COMMAND_SKIP = 0x34,
    FS_DIR_STAT_UNK10 = 0x10, FS_DIR_STAT_NAME = 0x14,
    FS_DIR_STAT_NAME_LENGTH = 0x118, FS_DIR_STAT_FLAGS = 0x11c,
    FS_DIR_STAT_LENGTH = 0x168, FS_DIR_STAT_ID = 0x16c,
    FS_DIR_ARCHIVE_TABLE = 0x20, FS_DIR_ALLOCATION_BASE = 4,
    FS_DIR_ALLOCATION_SIZE = 8
};
/* Archive file-allocation records and cursors used by metadata reads. */
typedef struct { unsigned int start; unsigned int end; } FsAllocationRange;
typedef struct { void *archive; unsigned int offset; } FsArchiveReadPosition;
enum FsStatConstants {
    FS_STAT_SIZE = 0x54, FS_STAT_ID = 0x50, FS_STAT_LENGTH = 0x4c,
    FS_STAT_DIRECTORY = 0x100, FS_STAT_VALID = 0x200, FS_STAT_SPECIAL = 0x400,
    FS_ALLOCATION_ENTRY_SIZE = 8, FS_STAT_NOT_FOUND = 5
};
/* Open-by-ID first resolves the allocation range, then issues OPENFILEDIRECT. */
enum FsOpenFileLayout {
    FS_OPEN_START = 0x30, FS_OPEN_END_OR_ID = 0x34, FS_OPEN_FILE_ID = 0x38,
    FS_COMMAND_OPEN_FILE = 6, FS_COMMAND_OPEN_FILE_DIRECT = 7,
    FS_COMMAND_OPEN_PATH = 13, FS_OPEN_PATH_BUFFER_BYTES = 0x118
};
/* Asynchronous reads keep their request arguments inside the file handle. */
enum FsReadCommandLayout {
    FS_READ_ARGUMENTS_OFFSET = 0x30, FS_COMMAND_READ_FILE = 0,
    FS_COMMAND_ASYNCHRONOUS = 0
};
/* Nintendo DS ARM9/ARM7 overlay table entries occupy 32 bytes. */
enum FSOverlayInfoLayout {
    FS_OVERLAY_TABLE_ENTRY_SIZE = 32,
    FS_OVERLAY_ID = 0, FS_OVERLAY_RAM_ADDRESS = 4,
    FS_OVERLAY_RAM_SIZE = 8, FS_OVERLAY_BSS_SIZE = 0xc,
    FS_OVERLAY_INITIALIZERS_START = 0x10,
    FS_OVERLAY_INITIALIZERS_END = 0x14, FS_OVERLAY_FILE_ID = 0x18,
    FS_OVERLAY_SIZE_AND_FLAGS = 0x1c,
    FS_OVERLAY_COMPRESSED = 1, FS_OVERLAY_AUTHENTICATED = 2,
    FS_OVERLAY_DIGEST_BYTES = 20, FS_OVERLAY_DOWNLOAD_PLAY_CHILD = 1,
    FS_OVERLAY_INFO_PROCESSOR = 0x20,
    FS_OVERLAY_INFO_FILE_START = 0x24,
    FS_OVERLAY_INFO_FILE_LENGTH = 0x28,
    FS_OVERLAY_INFO_SIZE = 0x2c
};
/* Archive procedures may defer commands to the built-in handler table. */
enum FsDispatchConstants {
    FS_DISPATCH_SUCCESS = 0, FS_DISPATCH_FAILURE = 1,
    FS_DISPATCH_UNSUPPORTED = 4, FS_DISPATCH_ASYNC = 0x100,
    FS_DISPATCH_DEFAULT = 0x101, FS_DISPATCH_UNKNOWN = 0x102,
    FS_COMMAND_WRITE_FILE = 1, FS_COMMAND_ACTIVATE = 9, FS_COMMAND_IDLE = 10,
    FS_COMMAND_SUSPEND = 11, FS_COMMAND_RESUME = 12,
    FS_DISPATCH_COMMAND_COUNT = 13,
    FS_DISPATCH_ARCHIVE_TABLE = 0x20,
    FS_DISPATCH_PROCEDURE = 0x2c, FS_DISPATCH_MASK = 0x30
};
/* Overlay loader state is indexed as words; table pairs hold address and byte size. */
enum FsOverlayLoaderState {
    FS_OVERLAY_ROM_ARCHIVE = 0,
    FS_OVERLAY_ARM9_TABLE_ADDRESS = 1, FS_OVERLAY_ARM9_TABLE_SIZE = 2,
    FS_OVERLAY_ARM7_TABLE_ADDRESS = 3, FS_OVERLAY_ARM7_TABLE_SIZE = 4,
    FS_OVERLAY_AUTH_KEY = 5, FS_OVERLAY_AUTH_KEY_SIZE = 6,
    FS_OVERLAY_AUTH_KEY_BYTES = 64, FS_OVERLAY_ROM_NAME_BYTES = 3,
    FS_OVERLAY_BOOT_MODE_MULTIBOOT = 2
};
/* Saved filename-table directory cursor, including the next file ID. */
typedef struct FsDirectoryPosition {
    void *archive;
    unsigned short directoryId;
    unsigned short fileId;
    unsigned int nameOffset;
} FsDirectoryPosition;
/* Seeking a directory marks the handle as a directory rather than a regular file. */
enum FsDirectoryHandleFlags {
    FS_HANDLE_DIRECTORY = 0x20, FS_HANDLE_REGULAR_FILE = 0x10,
    FS_SEEK_DIRECTORY_ID = 0x34, FS_SEEK_DIRECTORY_FILE_ID = 0x36,
    FS_SEEK_DIRECTORY_NAME_OFFSET = 0x38
};
enum FsDirectorySeekLayout {
    FS_FILE_ARCHIVE = 8, FS_FILE_DIRECTORY_POSITION = 0x20,
    FS_FILE_DIRECTORY_ARGUMENT = 0x30, FS_FILE_DIRECTORY_FILE_ID = 0x26,
    FS_FILE_DIRECTORY_NAME_OFFSET = 0x28, FS_FILE_PARENT_DIRECTORY = 0x2c,
    FS_ARCHIVE_NAME_TABLE_INDEX = 3, FS_NAME_DIRECTORY_RECORD_SHIFT = 3,
    FS_NAME_DIRECTORY_RECORD_SIZE = 8
};
/* Seek arguments contain a byte offset followed by an FsMemorySeekLayout origin. */
enum { FS_COMMAND_SEEK_FILE = 14, FS_COMMAND_SYNCHRONOUS = 1 };
/* Query a file's byte length through the synchronous archive command. */
enum { FS_COMMAND_GET_FILE_LENGTH = 15 };
/* In-memory archive seek state uses absolute byte positions within its backing range. */
enum FsMemorySeekLayout {
    FS_MEMORY_FILE_STATE = 4,
    FS_MEMORY_RANGE_START_WORD = 1,
    FS_MEMORY_RANGE_END_WORD = 2,
    FS_MEMORY_POSITION_WORD = 3,
    FS_SEEK_ORIGIN_START = 0,
    FS_SEEK_ORIGIN_CURRENT = 1,
    FS_SEEK_ORIGIN_END = 2
};
/* Backing storage, metadata tables and I/O callbacks embedded at archive offset 0x28. */
typedef struct FsArchiveStorage {
    unsigned int base;
    unsigned int allocationTable;
    unsigned int allocationTableBytes;
    unsigned int nameTable;
    unsigned int nameTableBytes;
    unsigned int originalAllocationTable;
    unsigned int originalNameTable;
    void *loadedTables;
    void *readCallback;
    void *writeCallback;
} FsArchiveStorage;
enum { FS_ARCHIVE_STORAGE_OFFSET = 0x28, FS_ARCHIVE_COMMAND_TABLE = 0x24 };
/* Table reads keep an archive pointer and byte cursor; cached tables bypass the read callback. */
enum FsTableReadLayout {
    FS_TABLE_CURSOR_ARCHIVE_WORD = 0, FS_TABLE_CURSOR_POSITION_WORD = 1,
    FS_TABLE_ARCHIVE_STORAGE = 0x20, FS_TABLE_ARCHIVE_COMPLETION = 8,
    FS_TABLE_STORAGE_LOADED_TABLES = 0x1c, FS_TABLE_STORAGE_READ_CALLBACK = 0x20
};
/* ROM archive resource report: 64-bit values occupy consecutive word pairs. */
enum FsRomResourceLayout {
    FS_ROM_RESOURCE_SIZE_WORD = 0,
    FS_ROM_RESOURCE_FREE_WORD = 2,
    FS_ROM_RESOURCE_LIMIT_10_WORD = 4,
    FS_ROM_RESOURCE_LIMIT_18_WORD = 6,
    FS_ROM_RESOURCE_UNK20_WORD = 8,
    FS_ROM_RESOURCE_UNK24_WORD = 9,
    FS_ROM_RESOURCE_UNK28_WORD = 10,
    FS_ROM_RESOURCE_UNK2C_WORD = 11,
    FS_ROM_HEADER_USED_SIZE = 0x80,
    FS_ROM_RESOURCE_LIMIT = 0x7fffffff
};
/* Read/write commands retain the original request as well as the range-clamped length. */
enum FsTransferLayout {
    FS_TRANSFER_BUFFER = 0x30,
    FS_TRANSFER_REQUESTED_BYTES = 0x34,
    FS_TRANSFER_ACTUAL_BYTES = 0x38,
    FS_COMMAND_READ = 0,
    FS_COMMAND_WRITE = 1
};
/* Get-path commands clear cached length/directory fields before reconstructing the path. */
enum FsGetPathLayout {
    FS_COMMAND_GET_PATH = 5,
    FS_GET_PATH_BUFFER = 0x30,
    FS_GET_PATH_BUFFER_BYTES = 0x34,
    FS_GET_PATH_TOTAL_LENGTH = 0x38,
    FS_GET_PATH_DIRECTORY_ID = 0x3a
};
/* Open-file state retains its allocation range and file ID alongside the cursor. */
enum FsOpenFileStateLayout {
    FS_FILE_ID = 0x20, FS_FILE_RANGE_START = 0x24, FS_FILE_RANGE_END = 0x28
};
/* Default file writes advance the absolute cursor before calling archive storage. */
enum FsDefaultTransferLayout {
    FS_FILE_ABSOLUTE_POSITION = 0x2c,
    FS_TABLE_STORAGE_WRITE_CALLBACK = 0x24
};
/* Closing clears the handle's backing state and both open-kind flags. */
enum FsCloseLayout {
    FS_COMMAND_CLOSE_FILE = 8,
    FS_CLOSE_BACKING_STATE = 4,
    FS_CLOSE_HANDLE_FLAGS = 0xc
};
/* Archive completion reports an absent game card as filesystem result 5. */
enum { FS_RESULT_MEDIA_REMOVED = 5 };
/* Optional archive procedure and the command mask selecting when it runs. */
enum FsArchiveProcedureLayout {
    FS_ARCHIVE_PROCEDURE = 0x54,
    FS_ARCHIVE_PROCEDURE_COMMAND_MASK = 0x58
};
#endif
