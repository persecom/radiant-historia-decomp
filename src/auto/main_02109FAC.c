/* 33 functions from 0x021098AC to 0x0210A7E4 (main), found by ds-decomp. */
#include "common.h"
#include "archive_index.h"
extern u8 data_02155be0[], data_02155be8[];
extern u32 func_02016da4(const char *);
extern void func_02005e80(void *, void *, ...);
extern void *func_0210aad0(u32 **, void *, u32 *);
extern void *func_0210aca0(u32 **, void *, u32 *);
extern u32 func_0210f170(void *, u32, u32, u32);
extern void func_0210e3dc(u32);
extern void func_0211883c(u32 *, u32, u32, u32 *);
extern void func_02118624(u32 *, u32, u32, u32 *);
extern u32 func_021185c0(u32 *, u32);
extern u32 func_021185b8(u32 *, u32);

extern u8 data_02162610[64];

extern s32 func_0210a38c();
extern void func_0210a014(void);
extern u32 data_0216256c[];
extern void func_021167ac(void *, s32);
extern void func_0210a2f0(u8 *);
extern s32 func_0210a348(u8 *, s32);
extern s32 func_0210a30c(u32 *, u32, s32);
extern s32 func_0210a3d8(u8 *, u8 *, s32);
extern void *func_0210c518(u32, void *);
extern void func_02006dc4(void *, u32);
extern void linked_list_remove(void *, void *);
extern void func_0210c674(void *);
extern void func_0210c5dc(void *);
extern void *func_02109f3c(void);
extern void func_02109ea8(void *);
extern void *data_02155c3c;
extern u32 data_02162564[];
extern u32 func_0210a498(u32 *);

extern void func_02109c54(u8 *);
extern void func_0200b888(void *);
extern void func_0200bc08(void *, void *);
extern u32 func_0200bc18(void *);
extern void func_0200bb3c(void *, void *, u32);
extern void func_0200baa4(void *);
extern void *func_0210c594(u32, void *);
extern void func_02118594(void);
extern void *func_02109fac(void *);
extern u8 data_02155bb0[];
extern u8 data_02155bc0[];
extern u8 data_02155bd0[];
extern u8 data_02162578[];
extern u8 data_02162580[];
extern u8 data_021625c8[];
extern void func_021185d4(void *);
extern s32 func_0210a0f4(s32, void *, void *);
extern u32 func_02007904(void);
extern void func_0200bb10(void *, u32, u32);
extern void func_021091b4(void);
extern s32 func_0210a39c(u32 *, s32, u32 *);

/* Read an entire file into a newly allocated buffer and close its handle. */
void *func_02109fac(void *path) {
    register u8 *file asm("r5");
    register void *filePath asm("r4") = path;
    u8 fileStorage[0x48];
    u32 fileSize;
    void *contents;
    file = fileStorage;
    func_0200b888(file);
    func_0200bc08(file, filePath);
    fileSize = func_0200bc18(file);
    contents = func_0210c594(fileSize, data_02155c3c);
    func_0200bb3c(file, contents, fileSize);
    func_0200baa4(file);
    return contents;
}

/* Load Data.idx and open two file handles for the Data.bin archive. */
void func_0210a014(void) {
    void *indexData = ((void *(*)(void *, u32))func_02109fac)(data_02155bb0, 0);
    void *archiveFile;
    *(u32 *)(data_02162578 + 4) = (u32)indexData;
    *(u32 *)(data_02162578 + 0) = *(u32 *)indexData;
    archiveFile = data_021625c8;
    func_0200b888(archiveFile);
    func_0200bc08(archiveFile, data_02155bc0);
    archiveFile = data_02162580;
    func_0200b888(archiveFile);
    func_0200bc08(archiveFile, data_02155bd0);
}

/* Hash a case-insensitive archive path, normalizing separators and ignoring its leading slash. */
u32 func_0210a080(const s8 *path, u32 bucketCount) {
    u32 character;
    u32 hash = *path++;
    if (hash == 92) hash = 47;
    if (hash >= 65 && hash <= 90) hash += 32;
    if (hash == 47) hash = 0;
    while (*path) {
        character = *path++;
        if (character == 92) character = 47;
        if (character >= 65 && character <= 90) character += 32;
        hash = 37 * hash + character;
    }
    return hash & (bucketCount - 1);
}

#pragma opt_propagation off
/* Find a normalized archive path and return its byte offset and size. */
s32 func_0210a0f4(s32 pathAddress, void *outOffset, void *outSize) {
    ArchiveIndexEntry entryStorage;
    ArchiveIndexEntry *entry = &entryStorage;
    const u8 *path = (const u8 *)pathAddress;
    s32 pathLength;
    u32 bucketIndex;
    u8 *table, *packedEntry;
    s32 result = 0;

    entry->bytes[6] = 0;
    entry->bytes[7] = 0;
    pathLength = func_02016da4((const char *)path);
    bucketIndex = func_0210a080((const s8 *)path, *(u32 *)data_02162578);
    table = *(u8 **)(data_02162578 + 4);
    packedEntry = table + ARCHIVE_INDEX_HEADER_SIZE + bucketIndex * ARCHIVE_INDEX_ENTRY_SIZE;
    entry->bytes[0] = packedEntry[0];
    entry->bytes[1] = packedEntry[1];
    entry->bytes[2] = packedEntry[2];
    entry->bytes[3] = packedEntry[3];
    entry->bytes[4] = packedEntry[4];
    entry->bytes[5] = packedEntry[5];
    if (entry->fields.hasCollisions == 0) {
        *(u32 *)outSize = entry->fields.sizeOrListOffset << 2;
        *(u32 *)outOffset = entry->fields.offsetLow + (entry->fields.offsetHigh << 6);
    } else {
        s32 candidateIndex;
        u8 *signature;
        u8 *candidateData;
        s32 candidateCount;
        s32 pathMatches;
        u32 offset;
        u8 *collisionList = table + entry->fields.sizeOrListOffset;
        candidateCount = *collisionList;
        offset = entry->fields.offsetLow + (entry->fields.offsetHigh << 6);
        pathMatches = 0;
        candidateIndex = 0;
        signature = collisionList + 1;
        if (candidateCount > 0) {
            do {
                candidateData = signature;
                signature += 4;
                if (candidateIndex != 0) signature += 4;
                pathMatches = 1;
                while (*signature != 0) {
                    u8 expectedChar = *signature;
                    u8 charIndex = signature[1];
                    if (pathLength > charIndex) {
                        u8 pathChar = path[charIndex];
                        if (pathChar == '\\') pathChar = '/';
                        if (pathChar >= 'A' && pathChar <= 'Z') pathChar = (pathChar + 0x20) & 0xff;
                        if (pathChar != expectedChar) pathMatches = 0;
                    } else {
                        pathMatches = 0;
                    }
                    signature += 2;
                }
                signature++;
                if (pathMatches != 0) {
                    u32 sizeInWords = candidateData[0] + (candidateData[1] << 8) + (candidateData[2] << 16) + (candidateData[3] << 24);
                    if (candidateIndex != 0) {
                        offset = candidateData[4] + (candidateData[5] << 8) + (candidateData[6] << 16) + (candidateData[7] << 24);
                    }
                    *(u32 *)outSize = sizeInWords << 2;
                    *(u32 *)outOffset = offset;
                    break;
                }
                candidateIndex++;
            } while (candidateIndex < candidateCount);
        }
        if (pathMatches == 0) result = 1;
    }
    return result;
}
#pragma opt_propagation on
void func_0210a2f0(u8 *p) {
    u32 zero = 0;
    *(u32 *)p = ~zero;
    *(u32 *)(p + 4) = zero;
    *(u32 *)(p + 8) = zero;
    p[0xc] = zero;
}

/* Set the cursor position relative to the start, current position, or limit. */
s32 func_0210a30c(u32 *cursor, u32 offset, s32 origin) {
    switch (origin) {
    case ARCHIVE_CURSOR_SEEK_CURRENT: cursor[0] += offset; break;
    case ARCHIVE_CURSOR_SEEK_START: cursor[0] = offset; break;
    case ARCHIVE_CURSOR_SEEK_BACK_FROM_LIMIT: cursor[0] = cursor[2] - offset; break;
    }
    return 1;
}

/* Initialize an archive file range from its path and report a nonzero archive offset. */
s32 func_0210a348(u8 *fileRange, s32 pathAddress) {
    s32 hasOffset = 0;
    *(u32 *)fileRange = hasOffset;
    fileRange[ARCHIVE_RANGE_STATUS] = hasOffset;
    if (func_0210a0f4(pathAddress, fileRange + ARCHIVE_RANGE_OFFSET, fileRange + ARCHIVE_RANGE_SIZE) == 1) {
        return 0;
    }
    if (*(u32 *)(fileRange + ARCHIVE_RANGE_OFFSET) != 0) {
        hasOffset = 1;
    }
    return hasOffset;
}

s32 func_0210a38c(u8 *arg0) {
    *(s32 *)arg0 = -1;
    return 1;
}

/* Return a bounded read length and its starting offset, advancing the cursor. */
s32 func_0210a39c(u32 *cursorStorage, s32 requestedBytes, u32 *outOffset) {
    ArchiveReadCursor *cursor = (ArchiveReadCursor *)cursorStorage;
    s32 readBytes = requestedBytes;
    u32 readOffset = cursor->baseOffset + cursor->position;
    *outOffset = readOffset;
    {
        u32 limit = cursor->limit;
        u32 position = cursor->position;
        if (position >= limit) {
            readBytes = 0;
        } else {
            u32 nextPosition = position + requestedBytes;
            if (nextPosition > limit) {
                cursor->position = limit;
                readBytes = limit - position;
            } else {
                cursor->position = nextPosition;
            }
        }
    }
    return readBytes;
}

s32 func_0210a3d8(u8 *fileRange, u8 *destination, s32 bytesRemaining) {
    u32 fileOffset;
    s32 chunkBytes;
    s32 bytesRead;
    u64 startTicks = func_02007904();
    /* Read the bounded archive range in sector chunks while periodically servicing audio. */
    bytesRemaining = func_0210a39c((u32 *)fileRange, bytesRemaining, &fileOffset);
    if (bytesRemaining > 0) {
        bytesRead = 0;
        func_0200bb10(data_021625c8, fileOffset, 0);
        while (1) {
            if (((u32)((u64)func_02007904() - startTicks) * ARCHIVE_TICK_MS_NUMERATOR) / 33514u > ARCHIVE_READ_AUDIO_INTERVAL_MS) {
                func_021091b4();
            }
            if (bytesRemaining == 0) {
                break;
            }
            chunkBytes = bytesRemaining;
            if (bytesRemaining >= ARCHIVE_READ_CHUNK_BYTES) {
                chunkBytes = ARCHIVE_READ_CHUNK_BYTES;
                bytesRemaining -= ARCHIVE_READ_CHUNK_BYTES;
            } else {
                bytesRemaining = 0;
            }
            func_0200bb3c(data_021625c8, destination, chunkBytes);
            destination += chunkBytes;
            bytesRead += chunkBytes;
        }
        bytesRemaining = bytesRead;
    }
    return bytesRemaining;
}

u32 func_0210a498(u32 *arg) {
    return arg[2];
}

void func_0210a4a0(void) {
    *(u32 *)(data_02162610 + 4) = 0;
}

extern u8 data_02162610[64];
void *func_0210a4b4(void) {
    return data_02162610;
}

extern u8 data_02162614[64];
void *func_0210a4c0(void) {
    return data_02162614;
}

/* Allocate a character image proxy and clear its owned texture VRAM key. */
void *func_0210a4cc(void) {
    u8 *imageProxy = func_0210c594(CHARACTER_PROXY_BYTES, data_02155c3c);
    func_02118594();
    *(u32 *)(imageProxy + CHARACTER_PROXY_TEXTURE_KEY * sizeof(u32)) = 0;
    return imageProxy;
}

s32 func_0210a4fc(void *imageProxy, s32 resourceName, s32 target) {
    /* Load character graphics into allocated texture VRAM or the next object VRAM slot. */
    u32 *proxy = imageProxy; void *allocation; u32 vramOffset; u32 *resource; u32 fileSize; u8 path[CHARACTER_UPLOAD_PATH_SIZE];
    if (target == CHARACTER_UPLOAD_TEXTURE) {
        func_02005e80(path, data_02155be0, resourceName);
        allocation = func_0210aad0(&resource, path, &fileSize);
        if (!allocation) return 0;
        func_02006dc4((void *)resource[CHARACTER_RESOURCE_DATA], resource[CHARACTER_RESOURCE_BYTES]);
        vramOffset = 0;
        proxy[CHARACTER_PROXY_TEXTURE_KEY] = func_0210f170(path, resource[CHARACTER_RESOURCE_BYTES], vramOffset, vramOffset);
        if (!proxy[CHARACTER_PROXY_TEXTURE_KEY]) { if (allocation) func_0210c5dc(allocation); return 0; }
        proxy[CHARACTER_PROXY_TEXTURE_ADDRESS] = (u16)proxy[CHARACTER_PROXY_TEXTURE_KEY] * 8;
        func_0210e3dc(proxy[CHARACTER_PROXY_TEXTURE_ADDRESS]);
        if (resource[CHARACTER_RESOURCE_MAPPING] == 0) {
            func_0211883c(resource, proxy[CHARACTER_PROXY_TEXTURE_ADDRESS], vramOffset, proxy);
            if (func_021185c0(proxy, vramOffset)) vramOffset = func_021185b8(proxy, vramOffset);
            proxy[CHARACTER_PROXY_TEXTURE_PARAMS] = (vramOffset >> 3) | (proxy[CHARACTER_PROXY_FORMAT] << 26) | 0x40000000 | (proxy[CHARACTER_PROXY_WIDTH] << 20) | (proxy[CHARACTER_PROXY_HEIGHT] << 23) | (proxy[CHARACTER_PROXY_MAPPING] << 29);
        } else func_02118624(resource, proxy[CHARACTER_PROXY_TEXTURE_ADDRESS], vramOffset, proxy);
    } else {
        u32 *nextVramOffset;
        func_02005e80(path, data_02155be8, resourceName);
        allocation = func_0210aca0(&resource, path, &fileSize);
        if (!allocation) return 0;
        func_02006dc4((void *)resource[CHARACTER_RESOURCE_DATA], resource[CHARACTER_RESOURCE_BYTES]);
        nextVramOffset = (u32 *)data_02162610;
        if (target != CHARACTER_UPLOAD_MAIN_OBJ) nextVramOffset = (u32 *)data_02162614;
        if (resource[CHARACTER_RESOURCE_MAPPING] == 0) func_0211883c(resource, *nextVramOffset, target, proxy);
        else func_02118624(resource, *nextVramOffset, target, proxy);
        *nextVramOffset += resource[CHARACTER_RESOURCE_BYTES];
    }
    if (allocation) func_0210c5dc(allocation);
    return 1;
}

extern u8 data_02155bf0[8];
extern u8 data_02155bf8[8];
extern void *func_0210eb98(void *, s32);
extern void *func_0210f3ec(void *, s32);
extern s32 func_0210a4fc(void *, s32, s32);
extern void func_0210f3ac(void *, void *, s32);
/* Reuse a cached character texture proxy, loading and caching it on a miss. */
void *func_0210a6d8(s32 resourceName) {
    void *imageProxy = func_0210f3ec(func_0210eb98(&data_02155bf0, resourceName), 0);
    if (imageProxy == NULL) {
        imageProxy = ((void *(*)(void))func_0210a4cc)();
        if (imageProxy == NULL) {
            return NULL;
        }
        if (!func_0210a4fc(imageProxy, resourceName, 0)) {
            if (imageProxy != NULL) {
                func_0210c5dc(imageProxy);
            }
            return NULL;
        }
        func_0210f3ac(func_0210eb98(&data_02155bf8, resourceName), imageProxy, 0);
        *(s32 *)((u8 *)imageProxy + 0x30) = 1;
    }
    return imageProxy;
}

extern void *data_02156154;
/* Free an uncached character image proxy and its texture VRAM allocation. */
void func_0210a76c(void *imageProxy) {
    void *textureKey;
    if (imageProxy == NULL) {
        return;
    }
    if (*(s32 *)((u8 *)imageProxy + 0x30) != 0) {
        return;
    }
    textureKey = *(void **)((u8 *)imageProxy + CHARACTER_PROXY_TEXTURE_KEY * sizeof(u32));
    if (textureKey != NULL) {
        ((void (*)(void *))data_02156154)(textureKey);
    }
    if (imageProxy != NULL) {
        func_0210c5dc(imageProxy);
    }
}

/* Allocate a palette resource with invalid proxy locations and no owned VRAM key. */
void *func_0210a7b4(void) {
    u8 *paletteResource = func_0210c594(PALETTE_RESOURCE_BYTES, data_02155c3c);
    func_021185d4(paletteResource);
    *(u32 *)(paletteResource + PALETTE_RESOURCE_VRAM_KEY * sizeof(u32)) = 0;
    return paletteResource;
}

