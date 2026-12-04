/* 33 functions from 0x021098AC to 0x0210A7E4 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_02162610[64];

extern s32 func_0210a38c();
extern void func_0210a014(void);
extern u32 data_0216256c[];
extern void func_021167ac(void *, s32);
extern void func_0210a2f0(void);
extern void func_0210a348(u32, u32);
extern void func_0210a30c(u32, u32, s32);
extern void func_0210a3d8(u32, u32, u32);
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
/* Read an entire file into heap memory, report its size, and flush its data-cache range. */
void *func_02109c60(u8 *fileName, u32 *sizeOut) {
    u8 fileHandle[0x10];
    u32 fileSize = 0;
    void *fileData = NULL;
    if (func_02109c04(fileHandle, fileName) == 1) {
        fileSize = func_0210a498((u32 *)fileHandle);
        fileData = func_0210c518(fileSize, data_02155c3c);
        func_02109c24((u32)fileHandle, (u32)fileData, 0, fileSize);
        func_02109c54(fileHandle);
    }
    if (sizeOut != NULL) {
        *sizeOut = fileSize;
    }
    func_02006dc4(fileData, fileSize);
    return fileData;
}

s32 func_02109cf0(s8 *arg0) {
    return *arg0 != '-';
}

extern u32 func_02012348(const char *);
extern u32 func_0210c060(const char *, u32);
extern u32 func_02007904(void);
extern void func_02108ffc(void);
extern s32 func_020123f0(const char *, const char *);
extern void *func_0210c594(u32, void *);
extern void func_02012210(char *, const char *);
extern void func_021167f0(void *, void *, s32);
#pragma schedule off
void *func_02109d04(const char *name) {
    /* Acquire a cached file by name, loading and registering it on a cache miss. */
    u32 nameHash;
    u32 nameLength;
    u64 lastYieldTick = 0;
    u8 *cachedEntry;
    u8 *newEntry;
    void *fileData;
    u32 fileSize;

    nameLength = func_02012348(name);
    nameHash = func_0210c060(name, nameLength);
    cachedEntry = NULL;

    while ((cachedEntry = (cachedEntry != NULL ? *(u8 **)(cachedEntry + *(u16 *)((u8 *)data_02162564 + 0x12) + 4) : *(u8 **)((u8 *)data_02162564 + 8))) != NULL) {
        if (((u32)((u64)func_02007904() - lastYieldTick) * 64) / 33514 > 40) {
            func_02108ffc();
            lastYieldTick = func_02007904();
        }
        if (*(u16 *)(cachedEntry + FILE_CACHE_NAME_HASH) == nameHash && func_020123f0((char *)(cachedEntry + FILE_CACHE_NAME), name) == 0) {
            if (data_02162564[1] != 0) {
                if (*(u16 *)(cachedEntry + FILE_CACHE_REFERENCES) == 0) {
                    *(u16 *)(cachedEntry + FILE_CACHE_REFERENCES) = FILE_CACHE_RETAINED_REFERENCE_BASE;
                }
            }
            *(u16 *)(cachedEntry + FILE_CACHE_REFERENCES) += 1;
            return cachedEntry;
        }
    }

    newEntry = func_0210c594(nameLength + FILE_CACHE_ALLOCATION_BASE, data_02155c3c);
    if (newEntry == NULL) {
        return NULL;
    }
    *(u32 *)(newEntry + FILE_CACHE_SIZE_FLAGS) = (*(u32 *)(newEntry + FILE_CACHE_SIZE_FLAGS) & ~FILE_CACHE_OWNERSHIP_FLAG) | ((data_02162564[0] & 1) << 24);
    fileData = func_02109c60((u8 *)name, &fileSize);
    *(void **)(newEntry + FILE_CACHE_DATA) = fileData;
    *(u32 *)(newEntry + FILE_CACHE_SIZE_FLAGS) = (*(u32 *)(newEntry + FILE_CACHE_SIZE_FLAGS) & FILE_CACHE_FLAG_MASK) | (fileSize & FILE_CACHE_SIZE_MASK);
    if (fileData == NULL) {
        func_0210c674(newEntry);
        return NULL;
    }
    func_02012210((char *)(newEntry + FILE_CACHE_NAME), name);
    *(u16 *)(newEntry + FILE_CACHE_NAME_HASH) = nameHash;
    *(u16 *)(newEntry + FILE_CACHE_REFERENCES) = 1;
    *(u32 *)(newEntry + FILE_CACHE_AGE) = 0;
    func_021167f0(data_0216256c, newEntry, 0);
    func_02108ffc();
    return newEntry;
}
#pragma schedule on
