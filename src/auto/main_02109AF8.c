/* 33 functions from 0x021098AC to 0x0210A7E4 (main), found by ds-decomp. */
#include "common.h"
#include "archive_index.h"
static inline void SetTranslation_021098ac(s32 x, s32 y, s32 z) {
 *(volatile s32 *)0x4000470=x; *(volatile s32 *)0x4000470=y; *(volatile s32 *)0x4000470=z;
}
static inline void SetScale_021098ac(s32 x, s32 y) {
 *(volatile s32 *)0x400046c=x; *(volatile s32 *)0x400046c=y;
}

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

void func_02109af8(void) {
    func_0210a014();
    func_021167ac(data_0216256c, 0);
}

extern s32 data_02155bac;
extern u8 data_02162684;
extern u8 data_02162688[];
extern void *data_02162638;
extern void *func_02109c60(void *, u32 *);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006afc(void *);
extern void func_02006b4c(void *);
extern u32 func_02117088(void *);
extern u32 func_02117078(void *, u32);
extern u8 *func_02109d04(void *);
/* Load a file through the cache when enabled, restoring the heap group and lock state afterward. */
void *func_02109b14(void *fileName, u32 *sizeOut) {
    struct { u8 bit : 1; } allocationMode;
    u32 savedInterrupts;
    u32 previousHeapGroup;
    u8 *cacheEntry;

    if (data_02155bac == 0) {
        return func_02109c60(fileName, sizeOut);
    }
    if (data_02162684 != 0) {
        savedInterrupts = func_02008128();
        func_02006afc(data_02162688);
    }
    *(u8 *)&allocationMode = (u8)func_02117088(data_02162638);
    allocationMode.bit = 1;
    previousHeapGroup = func_02117078(data_02162638, *(u8 *)&allocationMode);
    cacheEntry = func_02109d04(fileName);
    func_02117078(data_02162638, previousHeapGroup);
    if (data_02162684 != 0) {
        func_02006b4c(data_02162688);
        func_0200813c(savedInterrupts);
    }
    if (cacheEntry == NULL) {
        return NULL;
    }
    if (sizeOut != NULL) {
        struct { u32 size : 24; } *sizeField = (void *)(cacheEntry + FILE_CACHE_SIZE_FLAGS);
        *sizeOut = sizeField->size;
    }
    return *(void **)(cacheEntry + FILE_CACHE_DATA);
}

/* Initialize an archive file range and resolve its path in the archive index. */
s32 func_02109c04(u8 *fileRange, u8 *path, s32 unused2, s32 unused3) {
    func_0210a2f0();
    func_0210a348((u32)fileRange, (u32)path);
}

/* Seek to an archive-relative byte offset and read the requested range. */
void func_02109c24(u32 fileRange, u32 destination, u32 byteOffset, u32 byteCount) {
    func_0210a30c(fileRange, byteOffset, ARCHIVE_CURSOR_SEEK_START);
    func_0210a3d8(fileRange, destination, byteCount);
}

void func_02109c54(u8 *arg0) {
    func_0210a38c();
}
