/* 33 functions from 0x021098AC to 0x0210A7E4 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_02162610[64];

extern s32 func_0210a38c();
extern void func_0210a014(void);
extern u32 data_0216256c[];
extern void func_021167ac(void *, s32);
extern void func_0210a2f0(u8 *);
extern void func_0210a348(u32, u32);
extern s32 func_0210a30c(u32 *, u32, s32);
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

/* Release a cached file reference and free an unretained entry when its count reaches zero. */
void func_02109ea8(void *entry) {
    u8 *cacheEntry = entry;
    u16 referenceCount = *(u16 *)(cacheEntry + FILE_CACHE_REFERENCES);
    *(u16 *)(cacheEntry + FILE_CACHE_REFERENCES) = referenceCount - 1;
    if (*(u16 *)(cacheEntry + FILE_CACHE_REFERENCES) != 0) {
        return;
    }
    if (data_02162564[1] != 0) {
        return;
    }
    if (((*(u32 *)(cacheEntry + FILE_CACHE_SIZE_FLAGS) << 7) >> 31) != 0) {
        return;
    }
    linked_list_remove(data_0216256c, cacheEntry);
    func_0210c674(*(void **)(cacheEntry + FILE_CACHE_DATA));
    if (*(void **)(cacheEntry + FILE_CACHE_AGE) != NULL) {
        func_0210c5dc(*(void **)(cacheEntry + FILE_CACHE_AGE));
        *(void **)(cacheEntry + FILE_CACHE_AGE) = NULL;
    }
    func_0210c674(cacheEntry);
}

void func_02109f24(void) {
    void *p = func_02109f3c();
    if (p != NULL) {
        func_02109ea8(p);
    }
}
