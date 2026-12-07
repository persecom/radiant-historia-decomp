/* 47 functions from 0x0200C6B0 to 0x0200D63C (main), found by ds-decomp. */
#include "common.h"
#include "fs_path.h"

extern s32 func_0200d510(u8 *);
extern s32 func_02010f10(void);
extern void func_0200b710(u32 *, u32);
extern s32 func_0200b6c8(u32 *, u32, u32);
extern s32 func_02010c40();
extern void func_0200d534(u32 *);
extern const u8 data_0213e964[];
extern u32 data_0215ef98[2];

extern s32 func_0200c248(void *, void *, u32);
extern s32 func_0200cb40(void *, s32, s32);
extern void func_0200b888(void *);
extern void *func_0200f998(void *);
extern u8 *func_0200d500(u8 *, s32);
extern void func_02009008(void *, void *, u32);
extern u32 data_0215ef98[2];
extern void func_0200f9b0(u16);
extern void func_0200fa20(u16);
extern void func_0200c2a8(void *, u32);
extern void *func_0200b6b8(void *);
extern u32 func_02012348(void *);
extern u8 data_02145c08[];

/* Resolve a file ID through the archive allocation table and open its byte range. */
s32 func_0200ca2c(void *file) {
    void *archive = *(void **)((u8 *)file + FS_FILE_ARCHIVE_OFFSET);
    u32 fileId = *(u32 *)((u8 *)file + FS_OPEN_END_OR_ID);
    void *archiveTable = *(void **)((u8 *)archive + FS_DISPATCH_ARCHIVE_TABLE);
    u32 allocationOffset = fileId * FS_ALLOCATION_ENTRY_SIZE;
    FsAllocationRange range;
    FsArchiveReadPosition position;
    s32 result;
    if (allocationOffset >= *(u32 *)((u8 *)archiveTable + FS_DIR_ALLOCATION_SIZE)) {
        return FS_PATH_NOT_FOUND;
    }
    position.archive = archive;
    position.offset = *(u32 *)((u8 *)archiveTable + FS_DIR_ALLOCATION_BASE) + allocationOffset;
    result = func_0200c248(&position, &range, FS_ALLOCATION_ENTRY_SIZE);
    if (result == 0) {
        *(u32 *)((u8 *)file + FS_OPEN_START) = range.start;
        *(u32 *)((u8 *)file + FS_OPEN_END_OR_ID) = range.end;
        *(u32 *)((u8 *)file + FS_OPEN_FILE_ID) = fileId;
        result = func_0200cb40(file, FS_COMMAND_OPEN_FILE_DIRECT, 1);
    }
    return result;
}

/* Open the supplied file range and initialize its cursor to the range start. */
s32 func_0200cab4(void *file) {
    u32 rangeStart = *(u32 *)((u8 *)file + FS_OPEN_START);
    u32 rangeEnd = *(u32 *)((u8 *)file + FS_OPEN_END_OR_ID);
    u32 fileId = *(u32 *)((u8 *)file + FS_OPEN_FILE_ID);
    *(u32 *)((u8 *)file + FS_FILE_RANGE_START) = rangeStart;
    *(u32 *)((u8 *)file + FS_FILE_ABSOLUTE_POSITION) = rangeStart;
    *(u32 *)((u8 *)file + FS_FILE_RANGE_END) = rangeEnd;
    *(u32 *)((u8 *)file + FS_FILE_ID) = fileId;
    return 0;
}

/* Advance the file cursor and read the requested bytes through the archive callback. */
s32 func_0200cad8(void *file) {
    void *archive = *(void **)((u8 *)file + FS_FILE_ARCHIVE_OFFSET);
    void *storage = *(void **)((u8 *)archive + FS_DISPATCH_ARCHIVE_TABLE);
    u32 position = *(u32 *)((u8 *)file + FS_FILE_ABSOLUTE_POSITION);
    u32 byteCount = *(u32 *)((u8 *)file + FS_TRANSFER_ACTUAL_BYTES);
    void *destination = *(void **)((u8 *)file + FS_TRANSFER_BUFFER);
    *(u32 *)((u8 *)file + FS_FILE_ABSOLUTE_POSITION) = position + byteCount;
    return (*(s32 (**)(void *, void *, u32, u32))((u8 *)storage + FS_TABLE_STORAGE_READ_CALLBACK))(archive, destination, position, byteCount);
}

/* Advance the file cursor and write the requested bytes through the archive callback. */
s32 func_0200cb08(void *file) {
    void *archive = *(void **)((u8 *)file + FS_FILE_ARCHIVE_OFFSET);
    void *storage = *(void **)((u8 *)archive + FS_DISPATCH_ARCHIVE_TABLE);
    u32 position = *(u32 *)((u8 *)file + FS_FILE_ABSOLUTE_POSITION);
    u32 byteCount = *(u32 *)((u8 *)file + FS_TRANSFER_ACTUAL_BYTES);
    void *source = *(void **)((u8 *)file + FS_TRANSFER_BUFFER);
    *(u32 *)((u8 *)file + FS_FILE_ABSOLUTE_POSITION) = position + byteCount;
    return (*(s32 (**)(void *, void *, u32, u32))((u8 *)storage + FS_TABLE_STORAGE_WRITE_CALLBACK))(archive, source, position, byteCount);
}

s32 func_0200cb38(void) {
    return 0;
}

typedef s32 (*CmdFunc_0200cb40)(void *);
extern CmdFunc_0200cb40 data_0213e930[];
extern s32 func_0200a928(void *, s32);
s32 func_0200cb40(void *file, s32 command, s32 waitForCompletion) {
    /* Dispatch an archive command through its procedure or the default handler and optionally wait. */
    void *commandTable = *(void **)((u8 *)*(void **)((u8 *)file + FS_FILE_ARCHIVE_OFFSET) + FS_DISPATCH_ARCHIVE_TABLE);
    s32 result = FS_DISPATCH_DEFAULT;

    if (*(u32 *)((u8 *)commandTable + FS_DISPATCH_MASK) & (1 << command)) {
        result = (*(s32 (**)(void *, s32))((u8 *)commandTable + FS_DISPATCH_PROCEDURE))(file, command);
        switch (result) {
        case FS_DISPATCH_SUCCESS:
        case FS_DISPATCH_FAILURE:
        case FS_DISPATCH_UNSUPPORTED:
        case FS_DISPATCH_ASYNC:
            break;
        case FS_DISPATCH_UNKNOWN:
            *(u32 *)((u8 *)commandTable + FS_DISPATCH_MASK) &= ~(1 << command);
            result = FS_DISPATCH_DEFAULT;
            break;
        default:
            break;
        }
    }

    if (result == FS_DISPATCH_DEFAULT) {
        if ((u32)command >= FS_DISPATCH_COMMAND_COUNT) {
            result = FS_DISPATCH_UNSUPPORTED;
        } else {
            result = data_0213e930[command](file);
        }
    }

    if (waitForCompletion != 0) {
        result = func_0200a928(file, result);
    }

    return result;
}

/* Clamp a read to the remaining file range and dispatch it without waiting. */
s32 func_0200cc10(void *archive, void *file, void *destination, u32 *byteCount) {
    void *state = *(void **)((u8 *)file + FS_MEMORY_FILE_STATE);
    u32 requestedBytes = *byteCount;
    u32 remainingBytes = *(u32 *)((u8 *)state + 0x8) - *(u32 *)((u8 *)state + 0xc);
    if (requestedBytes > remainingBytes) {
        *byteCount = remainingBytes;
    }
    *(u32 *)((u8 *)file + FS_TRANSFER_REQUESTED_BYTES) = requestedBytes;
    *(void **)((u8 *)file + FS_TRANSFER_BUFFER) = destination;
    *(u32 *)((u8 *)file + FS_TRANSFER_ACTUAL_BYTES) = *byteCount;
    return func_0200cb40(file, FS_COMMAND_READ, 0);
}

/* Clamp a write to the remaining file range and dispatch it without waiting. */
s32 func_0200cc54(void *archive, void *file, void *source, u32 *byteCount) {
    void *state = *(void **)((u8 *)file + FS_MEMORY_FILE_STATE);
    u32 requestedBytes = *byteCount;
    u32 remainingBytes = *(u32 *)((u8 *)state + 0x8) - *(u32 *)((u8 *)state + 0xc);
    if (requestedBytes > remainingBytes) {
        *byteCount = remainingBytes;
    }
    *(u32 *)((u8 *)file + FS_TRANSFER_REQUESTED_BYTES) = requestedBytes;
    *(void **)((u8 *)file + FS_TRANSFER_BUFFER) = source;
    *(u32 *)((u8 *)file + FS_TRANSFER_ACTUAL_BYTES) = *byteCount;
    return func_0200cb40(file, FS_COMMAND_WRITE, 0);
}

s32 func_0200cc98(void *archive, u8 *directory, u32 packedIds, u32 nameOffset) {
    /* Seek to a saved directory position and mark the handle as an open directory on success. */
    s32 result;
    *(void **)(directory + FS_FILE_ARCHIVE_OFFSET) = archive;
    *(void **)(directory + FS_FILE_DIRECTORY_ARGUMENT) = archive;
    *(u16 *)(directory + FS_SEEK_DIRECTORY_ID) = (u16)packedIds;
    *(u16 *)(directory + FS_SEEK_DIRECTORY_FILE_ID) = (u16)(packedIds >> 16);
    *(u32 *)(directory + FS_SEEK_DIRECTORY_NAME_OFFSET) = nameOffset;
    result = func_0200cb40(directory, FS_PATH_SEEK_DIRECTORY, 1);
    if (result == 0) {
        *(u32 *)(directory + FS_FILE_FLAGS_OFFSET) = (*(u32 *)(directory + FS_FILE_FLAGS_OFFSET) | FS_HANDLE_DIRECTORY) & ~FS_HANDLE_REGULAR_FILE;
        *(void **)(directory + FS_MEMORY_FILE_STATE) = directory + FS_FILE_DIRECTORY_POSITION;
        *(void **)(directory + FS_FILE_ARCHIVE_OFFSET) = archive;
    }
    return result;
}

extern s32 func_0200d52c();
/* Read the next directory entry and fill its name, identifier, flags and file length. */
s32 func_0200ccf0(void *archive, void *directory, void *stat) {
    FsDirectoryEntry entry;
    s32 result;

    *(void **)((u8 *)directory + FS_DIR_COMMAND_OUTPUT) = &entry;
    *(u32 *)((u8 *)directory + FS_DIR_COMMAND_SKIP) = 0;
    result = func_0200cb40(directory, FS_PATH_READ_DIRECTORY, 1);
    if (result == 0) {
        u32 nameLength;
        *(u32 *)((u8 *)stat + FS_DIR_STAT_UNK10) = 0;
        nameLength = entry.nameLength;
        *(u32 *)((u8 *)stat + FS_DIR_STAT_NAME_LENGTH) = nameLength;
        func_02009008(entry.name, (u8 *)stat + FS_DIR_STAT_NAME, nameLength);
        *((u8 *)stat + FS_DIR_STAT_NAME + *(u32 *)((u8 *)stat + FS_DIR_STAT_NAME_LENGTH)) = 0;
        if (entry.isDirectory != 0) {
            *(u32 *)((u8 *)stat + FS_DIR_STAT_FLAGS) = FS_STAT_DIRECTORY;
            *(u32 *)((u8 *)stat + FS_DIR_STAT_ID) = entry.id.directory.directoryId | (entry.id.directory.unk06 << 16);
            *(u32 *)((u8 *)stat + FS_DIR_STAT_LENGTH) = 0;
        } else {
            void *allocationTable;
            u32 fileId;
            u32 entryOffset;
            *(u32 *)((u8 *)stat + FS_DIR_STAT_FLAGS) = 0;
            fileId = entry.id.fileId;
            *(u32 *)((u8 *)stat + FS_DIR_STAT_ID) = fileId;
            *(u32 *)((u8 *)stat + FS_DIR_STAT_LENGTH) = 0;
            allocationTable = *(void **)((u8 *)archive + FS_DIR_ARCHIVE_TABLE);
            entryOffset = fileId * FS_ALLOCATION_ENTRY_SIZE;
            if (entryOffset < *(u32 *)((u8 *)allocationTable + FS_DIR_ALLOCATION_SIZE)) {
                FsAllocationRange range;
                FsArchiveReadPosition readPosition;
                readPosition.archive = archive;
                readPosition.offset = *(u32 *)((u8 *)allocationTable + FS_DIR_ALLOCATION_BASE) + entryOffset;
                if (func_0200c248(&readPosition, &range, FS_ALLOCATION_ENTRY_SIZE) == 0) {
                    *(u32 *)((u8 *)stat + FS_DIR_STAT_LENGTH) = range.end - range.start;
                    if (func_0200d52c(archive, range.start) != 0) {
                        *(u32 *)((u8 *)stat + FS_DIR_STAT_FLAGS) |= FS_STAT_SPECIAL;
                    }
                }
            }
        }
        *(u32 *)((u8 *)stat + 0x138) = 0;
        *(u32 *)((u8 *)stat + 0x13c) = 0;
        *(u32 *)((u8 *)stat + 0x140) = 0;
        *(u32 *)((u8 *)stat + 0x144) = 0;
        *(u32 *)((u8 *)stat + 0x148) = 0;
        *(u32 *)((u8 *)stat + 0x14c) = 0;
    }
    return result;
}

/* Resolve a path relative to an archive directory and return its file or directory ID. */
s32 func_0200ce18(void *archive, u16 directoryId, void *path, u32 *entryId, s32 isDirectory) {
    u8 file[FS_FIND_PATH_FILE_BYTES];
    u32 pathResult[3];
    s32 result;

    func_0200b888(file);
    *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = archive;
    *(void **)(file + FS_FIND_PATH_ARCHIVE) = archive;
    *(u16 *)(file + FS_FIND_PATH_DIRECTORY) = directoryId;
    *(u16 *)(file + FS_FIND_PATH_FILE_ID) = 0;
    *(u32 *)(file + FS_FIND_PATH_NAME_OFFSET) = 0;
    *(void **)(file + FS_FIND_PATH_STRING) = path;
    *(s32 *)(file + FS_FIND_PATH_IS_DIRECTORY) = isDirectory;
    *(void **)(file + FS_FIND_PATH_RESULT) = pathResult;
    result = func_0200cb40(file, FS_FIND_PATH_COMMAND, 1);
    if (result == 0) {
        if (isDirectory != 0) {
            *entryId = *(u16 *)((u8 *)pathResult + 4);
        } else {
            *entryId = pathResult[1];
        }
    }
    return result;
}

/* Reconstruct a file's archive path synchronously and return the command's buffer-length value. */
s32 func_0200cea4(void *archive, u8 *file, u32 unused, u32 pathBuffer, u32 *bufferBytes) {
    s32 result;
    *(u16 *)(file + FS_GET_PATH_TOTAL_LENGTH) = 0;
    *(u16 *)(file + FS_GET_PATH_DIRECTORY_ID) = 0;
    *(u32 *)(file + FS_GET_PATH_BUFFER) = pathBuffer;
    *(u32 *)(file + FS_GET_PATH_BUFFER_BYTES) = *bufferBytes;
    result = func_0200cb40(file, FS_COMMAND_GET_PATH, 1);
    if (result == 0) {
        *bufferBytes = *(u32 *)(file + FS_GET_PATH_BUFFER_BYTES);
    }
    return result;
}

s32 func_0200cee8(void *archive, u8 *file, u32 fileId, void *unused) {
    /* Open an archive file by ID and attach its embedded state after successful dispatch. */
    s32 result;
    *(u32 *)(file + FS_OPEN_END_OR_ID) = fileId;
    *(void **)(file + FS_FILE_DIRECTORY_ARGUMENT) = archive;
    result = func_0200cb40(file, FS_COMMAND_OPEN_FILE, 1);
    if (result == 0) {
        *(u32 *)(file + FS_FILE_FLAGS_OFFSET) = (*(u32 *)(file + FS_FILE_FLAGS_OFFSET) | FS_HANDLE_REGULAR_FILE) & ~FS_HANDLE_DIRECTORY;
        *(void **)(file + FS_MEMORY_FILE_STATE) = file + FS_FILE_DIRECTORY_POSITION;
        *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = archive;
    }
    return result;
}

s32 func_0200cf30(void *archive, u8 *file, u32 start, u32 end, u32 *fileId) {
    /* Open an explicit archive byte range and attach its state to the file handle. */
    s32 result;
    *(u32 *)(file + FS_OPEN_START) = start;
    *(u32 *)(file + FS_OPEN_END_OR_ID) = end;
    *(u32 *)(file + FS_OPEN_FILE_ID) = *fileId;
    result = func_0200cb40(file, FS_COMMAND_OPEN_FILE_DIRECT, 1);
    if (result == 0) {
        *(u32 *)(file + FS_FILE_FLAGS_OFFSET) = (*(u32 *)(file + FS_FILE_FLAGS_OFFSET) | FS_HANDLE_REGULAR_FILE) & ~FS_HANDLE_DIRECTORY;
        *(void **)(file + FS_MEMORY_FILE_STATE) = file + FS_FILE_DIRECTORY_POSITION;
        *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = archive;
    }
    return result;
}

s32 func_0200cf84(void *archive, u8 *file) {
    /* Close the file synchronously and clear its backing state and open-kind flags. */
    s32 result = func_0200cb40(file, FS_COMMAND_CLOSE_FILE, 1);
    *(void **)(file + FS_CLOSE_BACKING_STATE) = NULL;
    *(u32 *)(file + FS_CLOSE_HANDLE_FLAGS) &= ~(FS_HANDLE_REGULAR_FILE | FS_HANDLE_DIRECTORY);
    return result;
}

/* Activate an archive using a temporary file handle without waiting for completion. */
s32 func_0200cfb4(void *archive) {
    u32 file[FS_TEMPORARY_FILE_WORDS];
    func_0200b888(file);
    file[FS_FILE_ARCHIVE_WORD] = (u32)archive;
    return func_0200cb40(file, FS_COMMAND_ACTIVATE, FS_COMMAND_ASYNCHRONOUS);
}

/* Notify an archive that it is idle using a temporary file handle. */
s32 func_0200cfe8(void *archive) {
    u32 file[FS_TEMPORARY_FILE_WORDS];
    func_0200b888(file);
    file[FS_FILE_ARCHIVE_WORD] = (u32)archive;
    return func_0200cb40(file, FS_COMMAND_IDLE, FS_COMMAND_ASYNCHRONOUS);
}

/* Dispatch an archive suspend notification using a temporary file handle. */
s32 func_0200d01c(void *archive) {
    u32 file[FS_TEMPORARY_FILE_WORDS];
    func_0200b888(file);
    file[FS_FILE_ARCHIVE_WORD] = (u32)archive;
    return func_0200cb40(file, FS_COMMAND_SUSPEND, FS_COMMAND_ASYNCHRONOUS);
}

/* Dispatch an archive resume notification using a temporary file handle. */
s32 func_0200d050(void *archive) {
    u32 file[FS_TEMPORARY_FILE_WORDS];
    func_0200b888(file);
    file[FS_FILE_ARCHIVE_WORD] = (u32)archive;
    return func_0200cb40(file, FS_COMMAND_RESUME, FS_COMMAND_ASYNCHRONOUS);
}

/* Resolve a path relative to an archive directory, then open the resulting file ID. */
s32 func_0200d084(void *archive, u8 *file, u16 directoryId, void *path, void *openArg) {
    u32 fileId;
    s32 result = func_0200ce18(archive, directoryId, path, &fileId, 0);
    if (result != 0) {
        return result;
    }
    return func_0200cee8(archive, file, fileId, openArg);
}

/* Seek within the file's backing range and return the resulting absolute position. */
s32 func_0200d0d4(void *archive, void *file, s32 *offset, s32 origin) {
    s32 *fileState = *(s32 **)((u8 *)file + FS_MEMORY_FILE_STATE);
    s32 position = *offset;
    switch (origin) {
    case FS_SEEK_ORIGIN_START:
        position += fileState[FS_MEMORY_RANGE_START_WORD];
        break;
    case FS_SEEK_ORIGIN_CURRENT:
    default:
        position += fileState[FS_MEMORY_POSITION_WORD];
        break;
    case FS_SEEK_ORIGIN_END:
        position += fileState[FS_MEMORY_RANGE_END_WORD];
        break;
    }
    if (position < fileState[FS_MEMORY_RANGE_START_WORD] || position > fileState[FS_MEMORY_RANGE_END_WORD]) {
        return FS_PATH_INVALID;
    }
    fileState[FS_MEMORY_POSITION_WORD] = position;
    *offset = position;
    return 0;
}

s32 func_0200d140(void *arg0, void *arg1, void *arg2) {
    u32 *p = *(u32 **)((u8 *)arg1 + 4);
    *(u32 *)arg2 = p[2] - p[1];
    return 0;
}

s32 func_0200d15c(void *arg0, void *arg1, void *arg2) {
    u32 *p = *(u32 **)((u8 *)arg1 + 4);
    *(u32 *)arg2 = p[3] - p[1];
    return 0;
}

/* Clear the archive's backing-store metadata, preserving its cache and callbacks. */
void func_0200d178(u8 *archive) {
    u32 *storage = *(u32 **)(archive + FS_DISPATCH_ARCHIVE_TABLE);
    func_0200d510(archive);
    storage[0] = 0;
    storage[1] = 0;
    storage[2] = 0;
    storage[3] = 0;
    storage[4] = 0;
    storage[5] = 0;
    storage[6] = 0;
}

void func_0200d1a8(u32 arg0, u32 *ptr) {
    *ptr = 0;
}

/* Resolve a directory path relative to its parent and open its directory handle. */
s32 func_0200d1b4(void *archive, u8 *directory, u16 parentDirectoryId, void *path) {
    u32 directoryId = 0;
    s32 result = func_0200ce18(archive, parentDirectoryId, path, &directoryId, 1);
    if (result != 0) {
        return result;
    }
    return func_0200cc98(archive, directory, directoryId, 0);
}

s32 func_0200d20c(u32 arg0, void *arg1) {
    *(u32 *)((u8 *)arg1 + 4) = 0;
    *(u32 *)((u8 *)arg1 + 0xc) &= ~0x30;
    return 0;
}

extern void func_02008f74(void *, s32, u32);
/* Resolve a directory or file and fill its metadata, including allocation length. */
s32 func_0200d224(void *archive, u16 directoryId, void *path, void *stat) {
    u32 entryId = 0;
    s32 result = FS_STAT_NOT_FOUND;
    func_02008f74(stat, 0, FS_STAT_SIZE);
    if (func_0200ce18(archive, directoryId, path, &entryId, 1) == 0) {
        *(u32 *)((u8 *)stat + 0x0) = FS_STAT_DIRECTORY;
        *(u32 *)((u8 *)stat + FS_STAT_ID) = entryId;
        result = 0;
    } else if (func_0200ce18(archive, directoryId, path, &entryId, 0) == 0) {
        void *archiveTables;
        u32 allocationOffset;
        *(u32 *)((u8 *)stat + 0x0) = 0;
        *(u32 *)((u8 *)stat + FS_STAT_ID) = entryId;
        *(u32 *)((u8 *)stat + FS_STAT_LENGTH) = 0;
        archiveTables = *(void **)((u8 *)archive + 0x20);
        allocationOffset = entryId * FS_ALLOCATION_ENTRY_SIZE;
        if (allocationOffset < *(u32 *)((u8 *)archiveTables + 0x8)) {
            FsAllocationRange allocation;
            FsArchiveReadPosition position;
            position.archive = archive;
            position.offset = *(u32 *)((u8 *)archiveTables + 0x4) + allocationOffset;
            if (func_0200c248(&position, &allocation, FS_ALLOCATION_ENTRY_SIZE) == 0) {
                *(u32 *)((u8 *)stat + FS_STAT_LENGTH) = allocation.end - allocation.start;
                if (func_0200d52c(archive, allocation.start) != 0) {
                    *(u32 *)((u8 *)stat + 0x0) |= FS_STAT_SPECIAL;
                }
            }
        }
        result = 0;
    }
    *(u32 *)((u8 *)stat + 0x0) |= FS_STAT_VALID;
    return result;
}

/* Report ROM size, no free space, and the archive's fixed resource limits. */
s32 func_0200d350(void *archive, u32 *resources) {
    void *romHeader = func_0200f998(archive);
    resources[FS_ROM_RESOURCE_UNK20_WORD] = 0;
    resources[FS_ROM_RESOURCE_UNK24_WORD] = 0;
    resources[FS_ROM_RESOURCE_UNK28_WORD] = 0;
    resources[FS_ROM_RESOURCE_UNK2C_WORD] = 0;
    *(u64 *)(resources + FS_ROM_RESOURCE_SIZE_WORD) = *(u32 *)((u8 *)romHeader + FS_ROM_HEADER_USED_SIZE);
    *(u64 *)(resources + FS_ROM_RESOURCE_FREE_WORD) = 0;
    resources[FS_ROM_RESOURCE_LIMIT_10_WORD] = FS_ROM_RESOURCE_LIMIT;
    resources[5] = 0;
    resources[FS_ROM_RESOURCE_LIMIT_18_WORD] = FS_ROM_RESOURCE_LIMIT;
    resources[7] = 0;
    return 0;
}

s32 func_0200d3a0(u8 *archive, void *destination, s32 offset, u32 byteCount) {
    /* Copy bytes from the memory archive at the requested offset. */
    func_02009008(func_0200d500(archive, offset), destination, byteCount);
    return 0;
}

s32 func_0200d3c8(u8 *archive, void *source, s32 offset, u32 byteCount) {
    /* Copy bytes into the memory archive at the requested offset. */
    func_02009008(source, func_0200d500(archive, offset), byteCount);
    return 0;
}

/* Initialize archive metadata and storage callbacks, then load its filesystem tables. */
void func_0200d3f4(void *archive, u32 base, u32 allocationTable, u32 allocationTableBytes, u32 nameTable, u32 nameTableBytes, void *readCallback, void *writeCallback) {
    FsArchiveStorage *storage = (void *)((u8 *)archive + FS_ARCHIVE_STORAGE_OFFSET);
    storage->base = base;
    storage->allocationTable = allocationTable;
    storage->allocationTableBytes = allocationTableBytes;
    storage->nameTableBytes = nameTableBytes;
    storage->nameTable = nameTable;
    storage->originalAllocationTable = allocationTable;
    storage->originalNameTable = nameTable;
    storage->readCallback = readCallback ? readCallback : (void *)func_0200d3a0;
    storage->writeCallback = writeCallback ? writeCallback : (void *)func_0200d3c8;
    storage->loadedTables = 0;
    func_0200b6c8(archive, (u32)storage, (u32)data_0213e964);
}

extern const u8 data_0213e964[];
extern s32 func_0200d140(void *, void *, void *);
/* Query the file length directly when its archive uses the built-in command table. */
BOOL func_0200d460(u8 *file, void *lengthOut) {
    BOOL succeeded = FALSE;
    u8 *archive = *(u8 **)(file + FS_FILE_ARCHIVE);
    if (*(const void **)(archive + FS_ARCHIVE_COMMAND_TABLE) == data_0213e964) {
        if (func_0200d140(archive, file, lengthOut) == 0) {
            succeeded = TRUE;
        }
    }
    return succeeded;
}

extern s32 func_0200d15c(void *, void *, void *);
/* Query the current file position directly for an archive using the built-in command table. */
BOOL func_0200d4a0(u8 *file, void *positionOut) {
    BOOL succeeded = FALSE;
    u8 *archive = *(u8 **)(file + FS_FILE_ARCHIVE);
    if (*(const void **)(archive + FS_ARCHIVE_COMMAND_TABLE) == data_0213e964) {
        if (func_0200d15c(archive, file, positionOut) == 0) {
            succeeded = TRUE;
        }
    }
    return succeeded;
}

/* Set the archive procedure and its command mask, disabling both if either is absent. */
void func_0200d4e0(void *archive, void *procedure, u32 commandMask) {
    if (commandMask == 0) {
        procedure = NULL;
    } else if (procedure == NULL) {
        commandMask = 0;
    }
    *(void **)((u8 *)archive + FS_ARCHIVE_PROCEDURE) = procedure;
    *(u32 *)((u8 *)archive + FS_ARCHIVE_PROCEDURE_COMMAND_MASK) = commandMask;
}

u8 *func_0200d500(u8 *arg0, s32 arg1) {
    return *(u8 **)(*(u8 **)(arg0 + 0x20)) + arg1;
}

s32 func_0200d510(u8 *arg0) {
    return (*(s32 *)(arg0 + 0x14) & 4) ? 1 : 0;
}

u32 func_0200d524(u8 *arg0) {
    return *(u32 *)(arg0 + 0x24);
}

s32 func_0200d52c(void) {
    return 0;
}

/* Complete the archive request with success or a game-card removal error. */
void func_0200d534(u32 *archive) {
    s32 cardRemoved = func_02010f10();
    u32 result = FS_RESULT_MEDIA_REMOVED;
    if (cardRemoved == 0) {
        result = FS_RESULT_SUCCESS;
    }
    func_0200b710(archive, result);
}

s32 func_0200d558(u32 archive, u32 destination, u32 sourceOffset, void *byteCount) {
    /* Start an asynchronous archive ROM read and report that completion is pending. */
    func_02010c40(*(void **)data_0215ef98, sourceOffset, destination, byteCount, func_0200d534, archive, 1);
    return FS_DISPATCH_ASYNC;
}

u32 func_0200d5a0(void *archive, s32 command) {
    /* Acquire or release the ROM card lock as the archive becomes active or idle. */
    switch (command) {
    case FS_COMMAND_ACTIVATE:
        func_0200f9b0((u16)data_0215ef98[1]);
        return FS_DISPATCH_SUCCESS;
    case FS_COMMAND_IDLE:
        func_0200fa20((u16)data_0215ef98[1]);
        return FS_DISPATCH_SUCCESS;
    case FS_COMMAND_WRITE_FILE:
        return FS_DISPATCH_UNSUPPORTED;
    default:
        return FS_DISPATCH_UNKNOWN;
    }
}

u32 func_0200d610(void *arg0, s32 arg1) {
    return (arg1 == 1) ? 4 : 0x102;
}

s32 func_0200d624(void) {
    return 4;
}

s32 func_0200d62c(void) {
    return 4;
}

s32 func_0200d634(void) {
    return 0;
}

