/* 28 functions from 0x0200B8FC to 0x0200C6B0 (main), found by ds-decomp. */
#include "common.h"
#include "fs_path.h"
extern u32 data_0215ef80[];
extern u32 data_0215ef88[];

typedef struct {
    void *arc;
    u32 file_id;
} FSFileID;

typedef struct CallbackNode {
    struct CallbackNode *next;
    void (*callback)(u32);
    u32 arg;
} CallbackNode;

extern CallbackNode *data_0216004c;
extern u32 func_02008128(void);
extern void func_0200813c(u32);

typedef struct {
    void *file;
    u16 unk4;
    u16 unk6;
    u32 unk8;
} FSFilePos;

extern u32 func_0200bab8(u8 *);
extern s32 func_0200ba20(void *, void *, s32);
extern void *func_0200b2ac(const char *, u32 *, u8 *);
extern void func_0200b888(u8 *);
extern void func_02006e00(u32, u32);
extern void func_02006d8c(u32, u32);
extern void func_02008f74(void *, s32, s32);
extern void func_02009008(void *, void *, s32);
extern u32 func_020118c0(u32);
extern void func_02011bdc(void *, void *, u32, void *, u32);
extern s32 func_0200afb4(u8 *, s32, s32);
extern s32 func_0200d460(u8 *, u32 *);
extern s32 func_0200d4a0(u8 *, u32 *);
extern s32 func_020081e0(void);
extern u32 func_0200b0ec(void *, s32, s32);
extern u32 data_0215ef7c[];
extern u8 data_0213e8f0[];
extern u8 data_02145c04[];
/* Resolve a pathname to its archive and file ID using a synchronous filesystem lookup. */
s32 func_0200b8fc(u32 *fileIdOut, const char *pathName) {
    s32 success = 0;
    u8 normalizedPath[0x118];
    u8 file[0x48];
    u32 lookupArgs[4];
    u32 directoryId = 0;
    void *archive;

    archive = func_0200b2ac(pathName, &directoryId, normalizedPath);
    if (archive != NULL) {
        func_0200b888(file);
        *(void **)(file + 8) = archive;
        *(void **)(file + 0x10) = lookupArgs;
        lookupArgs[0] = directoryId;
        lookupArgs[1] = (u32)normalizedPath;
        lookupArgs[3] = 0;
        if (func_0200afb4(file, 4, 1) != 0) {
            fileIdOut[0] = (u32)archive;
            fileIdOut[1] = lookupArgs[2];
            success = 1;
        }
    }
    return success;
}

/* Open an archive file synchronously using explicit byte bounds and a file index. */
s32 func_0200b988(u8 *file, void *archive, u32 startOffset, u32 endOffset, u32 fileIndex) {
    u32 openArguments[4];
    *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = archive;
    *(void **)(file + FS_FILE_ARGUMENTS_OFFSET) = openArguments;
    openArguments[0] = fileIndex;
    openArguments[1] = startOffset;
    openArguments[2] = endOffset;
    openArguments[3] = 0;
    return func_0200afb4(file, FS_COMMAND_OPEN_FILE_DIRECT, 1);
}

s32 func_0200b9c8(u8 *file, FSFileID fileId) {
    /* Open an archive file by ID synchronously, failing when its archive is absent. */
    s32 success = 0;
    if (fileId.arc != NULL) {
        u32 openArguments[2];
        *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = fileId.arc;
        *(void **)(file + FS_FILE_ARGUMENTS_OFFSET) = openArguments;
        openArguments[0] = fileId.file_id;
        openArguments[1] = 0;
        success = func_0200afb4(file, FS_COMMAND_OPEN_FILE, 1);
    }
    return success;
}

/* Resolve a path and synchronously open it through the archive's path-open command. */
s32 func_0200ba20(void *fileHandle, void *pathName, s32 openMode) {
    u8 *file = (u8 *)fileHandle;
    s32 success = 0;
    u8 normalizedPath[FS_OPEN_PATH_BUFFER_BYTES];
    u32 openArguments[3];
    u32 directoryId = 0;
    void *archive;

    archive = func_0200b2ac((const char *)pathName, &directoryId, normalizedPath);
    if (archive != NULL) {
        func_0200b888(file);
        *(void **)(file + FS_FILE_ARGUMENTS_OFFSET) = openArguments;
        *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = archive;
        openArguments[0] = directoryId;
        openArguments[1] = (u32)normalizedPath;
        openArguments[2] = openMode;
        if (func_0200afb4(file, FS_COMMAND_OPEN_PATH, 1) != 0) {
            success = 1;
        } else {
            *(void **)(file + FS_FILE_ARCHIVE_OFFSET) = NULL;
        }
    }
    return success;
}

s32 func_0200baa4(u8 *arg0) {
    return func_0200afb4(arg0, 8, 1);
}

/* Obtain the file length directly for memory archives, or issue a synchronous query. */
u32 func_0200bab8(u8 *file) {
    u32 fileLength = 0;
    if (func_0200d460(file, &fileLength) == 0) {
        u32 queriedLength;
        *(u32 **)(file + FS_FILE_ARGUMENTS_OFFSET) = &queriedLength;
        queriedLength = 0;
        if (func_0200afb4(file, FS_COMMAND_GET_FILE_LENGTH, 1) != 0) {
            fileLength = queriedLength;
        }
    }
    return fileLength;
}

s32 func_0200bb10(u8 *file, u32 offset, u32 origin) {
    /* Seek synchronously using a byte offset relative to the requested origin. */
    u32 seekArguments[2];
    *(u32 **)(file + FS_FILE_ARGUMENTS_OFFSET) = seekArguments;
    seekArguments[0] = offset;
    seekArguments[1] = origin;
    return func_0200afb4(file, FS_COMMAND_SEEK_FILE, FS_COMMAND_SYNCHRONOUS);
}

s32 func_0200bb3c(u8 *file, void *destination, s32 length) {
    /* Read synchronously, returning the transferred length or -1 for a file error. */
    u32 readArguments[2];
    *(u32 **)(file + FS_FILE_ARGUMENTS_OFFSET) = readArguments;
    readArguments[0] = (u32)destination;
    readArguments[1] = length;
    if (func_0200afb4(file, FS_COMMAND_READ_FILE, 1) != 0) {
        length = readArguments[1];
    } else {
        length = -1;
        if (*(u32 *)(file + FS_FILE_RESULT_OFFSET) != FS_RESULT_ERROR) {
            length = readArguments[1];
        }
    }
    return length;
}

/* Queue an asynchronous file read, clamping its length to the remaining bytes. */
u32 func_0200bb90(u8 *file, void *destination, u32 length) {
    u32 fileLength;
    u32 position;
    u32 *readArguments;
    if (func_0200d4a0(file, &position) != 0 && func_0200d460(file, &fileLength) != 0) {
        if (position + length > fileLength) {
            length = fileLength - position;
        }
    }
    readArguments = (u32 *)(file + FS_READ_ARGUMENTS_OFFSET);
    *(u32 **)(file + FS_FILE_ARGUMENTS_OFFSET) = readArguments;
    readArguments[0] = (u32)destination;
    readArguments[1] = length;
    func_0200afb4(file, FS_COMMAND_READ_FILE, FS_COMMAND_ASYNCHRONOUS);
    return length;
}

s32 func_0200bc08(void *arg0, void *arg1) {
    return func_0200ba20(arg0, arg1, 1);
}

u32 func_0200bc18(u8 *arg0) {
    return func_0200bab8(arg0);
}

void func_0200bc24(void) {
    /* Initialize overlay table sources, authentication key, and the ROM archive handle. */
    if (func_020081e0() == FS_OVERLAY_BOOT_MODE_MULTIBOOT) {
        data_0215ef7c[FS_OVERLAY_ARM9_TABLE_ADDRESS] = -1;
        data_0215ef7c[FS_OVERLAY_ARM9_TABLE_SIZE] = 0;
        data_0215ef7c[FS_OVERLAY_ARM7_TABLE_ADDRESS] = -1;
        data_0215ef7c[FS_OVERLAY_ARM7_TABLE_SIZE] = 0;
    } else {
        data_0215ef7c[FS_OVERLAY_ARM9_TABLE_ADDRESS] = 0;
        data_0215ef7c[FS_OVERLAY_ARM9_TABLE_SIZE] = 0;
        data_0215ef7c[FS_OVERLAY_ARM7_TABLE_ADDRESS] = 0;
        data_0215ef7c[FS_OVERLAY_ARM7_TABLE_SIZE] = 0;
    }
    data_0215ef7c[FS_OVERLAY_AUTH_KEY] = (u32)data_0213e8f0;
    data_0215ef7c[FS_OVERLAY_AUTH_KEY_SIZE] = FS_OVERLAY_AUTH_KEY_BYTES;
    data_0215ef7c[FS_OVERLAY_ROM_ARCHIVE] = func_0200b0ec(data_02145c04, FS_OVERLAY_ROM_NAME_BYTES, FS_OVERLAY_AUTH_KEY_BYTES);
}

extern s32 func_0200d4a0(u8 *, u32 *);
extern s32 func_020081e0(void);
extern u32 func_0200b0ec(void *, s32, s32);
extern u32 data_0215ef7c[];
extern u8 data_0213e8f0[];
extern u8 data_02145c04[];
u32 func_0200bc94(u8 *arg0) {
    struct {
        u32 low : 24;
        u32 flag : 8;
    } *s = (void *)(arg0 + 0x1c);
    if (s->flag & 1) {
        return s->low;
    }
    return *(u32 *)(arg0 + 8);
}

/* Invalidate the overlay's instruction/data caches and clear its trailing BSS before loading. */
void func_0200bcb0(u32 *overlayInfo) {
    u32 ramAddress = overlayInfo[FS_OVERLAY_RAM_ADDRESS / 4];
    u32 imageBytes = overlayInfo[FS_OVERLAY_RAM_SIZE / 4];
    u32 totalBytes = imageBytes + overlayInfo[FS_OVERLAY_BSS_SIZE / 4];
    func_02006e00(ramAddress, totalBytes);
    func_02006d8c(ramAddress, totalBytes);
    func_02008f74((void *)(ramAddress + imageBytes), 0, totalBytes - imageBytes);
}

void func_0200bcec(FSFileID *fileIdOut, u8 *overlayInfo) {
    /* Resolve an overlay's backing file ID in the ROM archive. */
    FSFileID fileId;
    fileId.arc = (void *)data_0215ef7c[FS_OVERLAY_ROM_ARCHIVE];
    fileId.file_id = *(u32 *)(overlayInfo + FS_OVERLAY_FILE_ID);
    *fileIdOut = fileId;
}

u8 *func_0200f9a4(void);
s32 func_0200d790(u8 *,u32,u32);
u32 func_0200d524(u8 *);
s32 func_0200bd18(u8 *overlayInfo,void *processorArg,void *overlayIdArg) {
    /* Load an overlay table entry and resolve its backing file bounds. */
    s32 processor=(s32)processorArg;
    u32 overlayId=(u32)overlayIdArg;
    u32 *overlayTable=processor==0?data_0215ef80:data_0215ef88;
    s32 success=0;
    u32 entryOffset=overlayId<<5;
    if(overlayTable[0]) {
        u8 fileStorage[0x48];
        FSFileID fileId;
        if(entryOffset>=overlayTable[1])goto done;
        func_0200b888(fileStorage);
        func_02009008((void *)(overlayTable[0]+entryOffset),overlayInfo,FS_OVERLAY_TABLE_ENTRY_SIZE);
        *(s32 *)(overlayInfo+FS_OVERLAY_INFO_PROCESSOR)=processor;
        func_0200bcec(&fileId,overlayInfo);
        if(!func_0200b9c8(fileStorage,fileId))goto done;
        *(u32 *)(overlayInfo+FS_OVERLAY_INFO_FILE_START)=func_0200d524(fileStorage);
        *(u32 *)(overlayInfo+FS_OVERLAY_INFO_FILE_LENGTH)=func_0200bab8(fileStorage);
        func_0200baa4(fileStorage);
        success=1;
    }
    else {
        u8 fileStorage[0x48];
        FSFileID fileId;
        if(processor==0)overlayTable=(u32 *)(func_0200f9a4()+0x50);
        else overlayTable=(u32 *)(func_0200f9a4()+0x58);
        if(entryOffset>=overlayTable[1])goto done;
        func_0200b888(fileStorage);
        if(!func_0200d790(fileStorage,overlayTable[0]+entryOffset,overlayTable[0]+overlayTable[1]))goto done;
        if(func_0200bb3c(fileStorage,overlayInfo,FS_OVERLAY_TABLE_ENTRY_SIZE)!=FS_OVERLAY_TABLE_ENTRY_SIZE) {
            func_0200baa4(fileStorage);
            goto done;
        }
        func_0200baa4(fileStorage);
        *(s32 *)(overlayInfo+FS_OVERLAY_INFO_PROCESSOR)=processor;
        func_0200bcec(&fileId,overlayInfo);
        if(!func_0200b9c8(fileStorage,fileId))goto done;
        *(u32 *)(overlayInfo+FS_OVERLAY_INFO_FILE_START)=func_0200d524(fileStorage);
        *(u32 *)(overlayInfo+FS_OVERLAY_INFO_FILE_LENGTH)=func_0200bab8(fileStorage);
        func_0200baa4(fileStorage);
        success=1;
    }
    done:return success;
}

s32 func_0200be78(u8 *loadRequest) {
    /* Read the request's archive file into its prepared buffer, succeeding only on a full read. */
    u8 file[0x48];
    FSFileID fileId;
    s32 success = 0;
    func_0200b888(file);
    func_0200bcec(&fileId, loadRequest);
    if (func_0200b9c8(file, fileId) != 0) {
        u32 readSize = func_0200bc94(loadRequest);
        func_0200bcb0((u32 *)loadRequest);
        if (func_0200bb3c(file, *(void **)(loadRequest + 4), readSize) == readSize) {
            success = 1;
        }
        func_0200baa4(file);
    }
    return success;
}

s32 func_0200bef8(u8 *expectedDigest, void *data, u32 dataBytes, s32 useAlternateHash) {
    u8 digest[FS_OVERLAY_DIGEST_BYTES];
    u8 key[0x40];
    u32 previousHashMode = 0, digestOffset;
    /* Compute the keyed SHA-1 digest and compare it with the expected overlay digest. */
    func_02008f74(digest, 0, FS_OVERLAY_DIGEST_BYTES);
    func_02009008((void *)data_0215ef7c[5], key, data_0215ef7c[6]);
    if (useAlternateHash) previousHashMode = func_020118c0(1);
    func_02011bdc(digest, data, dataBytes, key, data_0215ef7c[6]);
    if (useAlternateHash) func_020118c0(previousHashMode);
    for (digestOffset = 0; digestOffset < FS_OVERLAY_DIGEST_BYTES; digestOffset += 4)
        if (*(u32 *)(digest + digestOffset) != *(u32 *)(expectedDigest + digestOffset)) break;
    return digestOffset == FS_OVERLAY_DIGEST_BYTES ? 1 : 0;
}

extern void func_02008414(void);
extern void func_02000950(void *);
extern void func_02006dc4(void *, u32);
extern u8 data_0215cd08[];
extern u8 data_0215cd08_end[];
/* Authenticate and decompress an overlay, flush its image, then run its initializers. */
void func_0200bfb8(u8 *overlayInfo) {
    u32 imageSize = func_0200bc94(overlayInfo);
    if (func_020081e0() != FS_OVERLAY_DOWNLOAD_PLAY_CHILD) {
        s32 authenticated = 0;
        if (((*(u32 *)(overlayInfo + FS_OVERLAY_SIZE_AND_FLAGS) >> 24) & FS_OVERLAY_AUTHENTICATED) != 0) {
            u32 digestCount = (s32)(data_0215cd08_end - data_0215cd08) / FS_OVERLAY_DIGEST_BYTES;
            if (*(u32 *)overlayInfo < digestCount) {
                authenticated = func_0200bef8(data_0215cd08 + *(u32 *)overlayInfo * FS_OVERLAY_DIGEST_BYTES, *(void **)(overlayInfo + FS_OVERLAY_RAM_ADDRESS), imageSize, 0);
            }
        }
        if (authenticated == 0) {
            func_02008f74(*(void **)(overlayInfo + FS_OVERLAY_RAM_ADDRESS), 0, imageSize);
            func_02008414();
            return;
        }
    }
    if (((*(u32 *)(overlayInfo + FS_OVERLAY_SIZE_AND_FLAGS) >> 24) & FS_OVERLAY_COMPRESSED) != 0) {
        func_02000950(*(u8 **)(overlayInfo + FS_OVERLAY_RAM_ADDRESS) + imageSize);
    }
    func_02006dc4(*(void **)(overlayInfo + FS_OVERLAY_RAM_ADDRESS), *(u32 *)(overlayInfo + FS_OVERLAY_RAM_SIZE));
    {
        void (**initializer)(void) = *(void (***)(void))(overlayInfo + FS_OVERLAY_INITIALIZERS_START);
        void (**initializersEnd)(void) = *(void (***)(void))(overlayInfo + FS_OVERLAY_INITIALIZERS_END);
        while (initializer < initializersEnd) {
            if (*initializer != NULL) {
                (*initializer)();
            }
            initializer++;
        }
    }
}

/* Drain registered destructors belonging to the overlay, including newly registered ones. */
void func_0200c0a8(u8 *overlayInfo) {
    for (;;) {
        CallbackNode *extractedHead = NULL;
        CallbackNode *tail = NULL;
        u32 overlayStart = *(u32 *)(overlayInfo + FS_OVERLAY_RAM_ADDRESS);
        u32 overlayEnd = overlayStart + (*(u32 *)(overlayInfo + FS_OVERLAY_RAM_SIZE) + *(u32 *)(overlayInfo + FS_OVERLAY_BSS_SIZE));
        u32 interruptState = func_02008128();
        CallbackNode *previous = NULL;
        CallbackNode *head = data_0216004c;
        CallbackNode *node = head;
        CallbackNode *next;

        for (; node != NULL; node = next) {
            u32 objectAddress = node->arg;
            next = node->next;
            u32 callbackAddress = (u32)node->callback;
            if ((objectAddress == 0 && callbackAddress >= overlayStart && callbackAddress < overlayEnd)
                || (objectAddress >= overlayStart && objectAddress < overlayEnd)) {
                if (tail != NULL) {
                    tail->next = node;
                } else {
                    extractedHead = node;
                }
                if (head == node) {
                    data_0216004c = next;
                    head = next;
                }
                node->next = NULL;
                tail = node;
                if (previous != NULL) {
                    previous->next = next;
                }
            } else {
                previous = node;
            }
        }
        func_0200813c(interruptState);
        if (extractedHead == NULL) {
            return;
        }
        do {
            void (*destructor)(u32) = extractedHead->callback;
            next = extractedHead->next;
            if (destructor != NULL) {
                destructor(extractedHead->arg);
            }
            extractedHead = next;
        } while (extractedHead != NULL);
    }
}

extern void func_0200c0a8(u8 *);
extern s32 func_0200cb40(u8 *, s32, s32);
extern s32 func_0200bd18(u8 *, void *, void *);
extern s32 func_0200be78(u8 *);
extern void func_0200bfb8(u8 *);
extern s32 func_0200a928(void *, s32);
s32 func_0200c198(void *arg0) {
    func_0200c0a8(arg0);
    return 1;
}

/* Load an overlay image and start it after its metadata and file read succeed. */
s32 func_0200c1a8(void *processor, void *overlayId) {
    u8 overlayInfo[FS_OVERLAY_INFO_SIZE];
    s32 success = 0;
    if (func_0200bd18(overlayInfo, processor, overlayId) != 0 && func_0200be78(overlayInfo) != 0) {
        func_0200bfb8(overlayInfo);
        success = 1;
    }
    return success;
}

/* Resolve an overlay and run its registered destructors before unloading. */
s32 func_0200c1fc(void *processor, void *overlayId) {
    u8 overlayInfo[FS_OVERLAY_INFO_SIZE];
    if (func_0200bd18(overlayInfo, processor, overlayId) != 0 && func_0200c198(overlayInfo) != 0) {
        return 1;
    }
    return 0;
}

s32 func_0200c248(u32 *cursor, void *destination, u32 byteCount) {
    /* Read cached or backend archive table bytes, wait for completion, and advance the cursor. */
    u8 *archive = (u8 *)cursor[FS_TABLE_CURSOR_ARCHIVE_WORD];
    u8 *storage = *(u8 **)(archive + FS_TABLE_ARCHIVE_STORAGE);
    s32 result;
    if (*(u32 *)(storage + FS_TABLE_STORAGE_LOADED_TABLES) != 0) {
        func_02009008((void *)cursor[FS_TABLE_CURSOR_POSITION_WORD], destination, byteCount);
        result = 0;
    } else {
        s32 readResult = ((s32 (*)(u8 *, void *, u32, u32))(*(void **)(storage + FS_TABLE_STORAGE_READ_CALLBACK)))(archive, destination, cursor[FS_TABLE_CURSOR_POSITION_WORD], byteCount);
        result = func_0200a928(*(void **)(archive + FS_TABLE_ARCHIVE_COMPLETION), readResult);
    }
    cursor[FS_TABLE_CURSOR_POSITION_WORD] += byteCount;
    return result;
}

s32 func_0200c2a8(u8 *file, u32 directoryId) {
    /* Initialize a directory cursor and dispatch a synchronous directory seek. */
    *(u32 *)(file + FS_FILE_DIRECTORY_ARGUMENT) = *(u32 *)(file + FS_FILE_ARCHIVE);
    *(u16 *)(file + FS_SEEK_DIRECTORY_ID) = directoryId;
    *(u16 *)(file + FS_SEEK_DIRECTORY_FILE_ID) = 0;
    *(u32 *)(file + FS_SEEK_DIRECTORY_NAME_OFFSET) = 0;
    return func_0200cb40(file, FS_PATH_SEEK_DIRECTORY, FS_COMMAND_SYNCHRONOUS);
}

/* Seek to a filename-table directory, restoring a saved cursor or its initial position. */
s32 func_0200c2d4(u8 *file) {
    u32 tableRead[4];
    u8 *archive = *(u8 **)(file + FS_FILE_ARCHIVE);
    u32 *archiveTable = *(u32 **)(archive + FS_DIR_ARCHIVE_TABLE);
    FsDirectoryPosition *position = (FsDirectoryPosition *)(file + FS_FILE_DIRECTORY_ARGUMENT);
    s32 result;

    tableRead[0] = (u32)archive;
    tableRead[1] = archiveTable[FS_ARCHIVE_NAME_TABLE_INDEX] + (position->directoryId << FS_NAME_DIRECTORY_RECORD_SHIFT);
    result = func_0200c248(tableRead, &tableRead[2], FS_NAME_DIRECTORY_RECORD_SIZE);
    if (result != 0) {
        goto quit;
    }
    *(FsDirectoryPosition *)(file + FS_FILE_DIRECTORY_POSITION) = *position;
    if (position->fileId == 0 && position->nameOffset == 0) {
        *(u16 *)(file + FS_FILE_DIRECTORY_FILE_ID) = *(u16 *)((u8 *)tableRead + 0xc);
        *(u32 *)(file + FS_FILE_DIRECTORY_NAME_OFFSET) = archiveTable[FS_ARCHIVE_NAME_TABLE_INDEX] + tableRead[2];
    }
    *(u32 *)(file + FS_FILE_PARENT_DIRECTORY) = *(u16 *)((u8 *)tableRead + 0xe) & FS_DIRECTORY_ID_MASK;
quit:
    return result;
}

/* Read the next Nitro filename-table entry, optionally skipping its name. */
s32 func_0200c370(u8 *file) {
    u8 *entry=*(u8 **)(file+0x30);
    u32 position[2];
    u8 nameHeader;
    u16 directoryId;
    s32 result;
    position[0]=*(u32 *)(file+8);position[1]=*(u32 *)(file+0x28);
    result=func_0200c248(position,&nameHeader,1);
    if(result)return result;
    *(u32 *)(entry+FS_DIRECTORY_NAME_LENGTH)=nameHeader&FS_PATH_NAME_MAX;
    *(u32 *)(entry+FS_DIRECTORY_IS_DIRECTORY)=(nameHeader>>7)&1;
    if(!*(u32 *)(entry+FS_DIRECTORY_NAME_LENGTH))return 1;
    if(!*(u32 *)(file+0x34)) {
        result=func_0200c248(position,entry+FS_DIRECTORY_NAME,*(u32 *)(entry+FS_DIRECTORY_NAME_LENGTH));
        if(result)return result;
        (entry+*(u32 *)(entry+FS_DIRECTORY_NAME_LENGTH))[FS_DIRECTORY_NAME]=0;
    } else position[1]+=*(u32 *)(entry+FS_DIRECTORY_NAME_LENGTH);
    if(!*(u32 *)(entry+FS_DIRECTORY_IS_DIRECTORY)) {
        *(u32 *)entry=*(u32 *)(file+8);
        *(u32 *)(entry+4)=*(u16 *)(file+0x26);
        ++*(u16 *)(file+0x26);
    } else {
        result=func_0200c248(position,&directoryId,2);
        if(!result) {
            *(u32 *)entry=*(u32 *)(file+8);
            *(u16 *)(entry+4)=directoryId&FS_DIRECTORY_ID_MASK;
            *(u16 *)(entry+6)=0;*(u32 *)(entry+8)=0;
        }
    }
    if(!result) *(u32 *)(file+0x28)=position[1];
    return result;
}

extern s32 func_0200b7bc(const char *,s32);
/* Resolve a relative path by walking directory entries with case-insensitive name comparison. */
s32 func_0200c49c(u8 *file){
u8 entry[FS_PATH_ENTRY_SIZE];s32 wantDirectory=*(s32 *)(file+0x40);char *path=*(char **)(file+0x3c);
s32 one=1,zero=0;
func_0200cb40(file,FS_PATH_SEEK_DIRECTORY,1);
while(*path){
s32 nameLength=func_0200b7bc(path,zero);s32 isDirectory=1;
if(path[nameLength]==0 && wantDirectory==0)isDirectory=zero;
if(nameLength==0)return FS_PATH_INVALID;
if(path[0]=='.'){
if(nameLength==1){path++;goto nextComponent;}
if(nameLength==2 && path[1]=='.'){
if(*(u16 *)(file+0x24))func_0200c2a8(file,*(u32 *)(file+0x2c));
path+=2;goto nextComponent;
}
}else if(path[0]=='*')break;
if(nameLength>FS_PATH_NAME_MAX)return FS_PATH_NOT_FOUND;
*(void **)(file+0x30)=entry;*(s32 *)(file+0x34)=zero;
for(;;){
s32 comparison;u32 nameIndex;
if(func_0200cb40(file,FS_PATH_READ_DIRECTORY,one)!=0)return FS_PATH_NOT_FOUND;
if(isDirectory!=*(s32 *)(entry+12)||nameLength!=*(s32 *)(entry+16))continue;
comparison=zero;nameIndex=zero;
while(nameIndex<(u32)nameLength){
u32 pathCharacter=(u8)(path[nameIndex]-'A');u32 entryCharacter=(u8)((s8)entry[nameIndex+20]-'A');
if(pathCharacter<=25)pathCharacter+=32;if(entryCharacter<=25)entryCharacter+=32;comparison=pathCharacter-entryCharacter;if(comparison)break;nameIndex++;
}
if(comparison)continue;
break;
}
if(isDirectory){
*(FSFilePos *)(file+0x30)=*(FSFilePos *)entry;
path+=nameLength;func_0200cb40(file,FS_PATH_SEEK_DIRECTORY,1);
}else{
FSFileID *fileId;
if(wantDirectory)return FS_PATH_NOT_FOUND;
fileId=*(FSFileID **)(file+0x44);*fileId=*(FSFileID *)entry;return 0;
}
nextComponent:path+=*path!=0;
}
{s32 result;if(wantDirectory==0){result=FS_PATH_NOT_FOUND;goto finish;}
**(FSFilePos **)(file+0x44)=*(FSFilePos *)(file+0x20);result=0;
finish:return result;}
}

