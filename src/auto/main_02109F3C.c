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
extern void *func_02109f3c(u32);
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

#pragma opt_schedule off
/* Find the cached file entry whose data pointer matches the requested value. */
void *func_02109f3c(u32 dataAddress)
{
    unsigned long linkOffset;
    u8 *entry = NULL;
    u16 listLinkOffset = *((volatile u16 *)(((u8 *)data_02162564) + 0x12));
    u8 *head = *((u8 **)(((u8 *)data_02162564) + 8));
    linkOffset = listLinkOffset;
    for (; (entry = (entry != NULL) ? (*((u8 **)((entry + linkOffset) + 4))) : (head)) != NULL;)
    {
        if ((*((u32 *)(entry + FILE_CACHE_DATA))) == dataAddress)
        {
            return entry;
        }
    }
    return NULL;
}
#pragma opt_schedule on
/* Report whether the cached file has at least two references. */
s32 func_02109f84(u32 dataAddress) {
    u8 *entry = func_02109f3c(dataAddress);
    if (entry == NULL) {
        return 0;
    }
    return *(u16 *)(entry + FILE_CACHE_REFERENCES) >= 2;
}
