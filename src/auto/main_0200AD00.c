/* 20 functions from 0x0200A980 to 0x0200B8FC (main), found by ds-decomp. */
#include "common.h"
typedef struct CmdPair_0200a980 { u32 a,b; } CmdPair_0200a980;
typedef struct CmdTriple_0200a980 { u32 a,b,c; } CmdTriple_0200a980;
extern s32 func_0200a85c(s32);
extern s32 func_0200a928(void *, s32);

void func_0200b888(u32 *arg0);
u8 *func_0200b6b8(u8 *arg0);
extern s32 func_0200a980(void *, s32);
extern u32 func_02008128(void);
extern void func_02006560(void *);
extern void func_0200813c(u32);
extern void func_0200a884();
extern s32 func_0200ad00(void *, s32);
extern void func_0200aeac();
extern void func_02008f74(void *, s32, s32);
extern s32 func_020124a8(s32, u8 *, s8 *);
extern u8 *data_0215ed68;
extern char data_02145c00[];
s32 func_0200b810(const char *str, s32 pos);
s32 func_0200b844(char *str);
extern s8 data_0215ed78[0x100];
extern s32 func_02012348(const char *);
s32 func_0200b77c(const char *str, s32 pos);

#pragma push
#pragma optimization_level 4
#pragma opt_reorder off
#pragma peephole off
s32 func_0200ad00(void *arg0, s32 arg1) {
    u8 *arc = arg0;
    u8 *ret = NULL;
    u32 irq;

    irq = func_02008128();
    if (*(u32 *)(arc + 0x14) & 0x20) {
        u8 *cur;
        *(u32 *)(arc + 0x14) &= ~0x20;
        cur = *(u8 **)(arc + 8);
        while (cur != NULL) {
            u8 *next = *(u8 **)cur;
            s32 flag = (*(volatile u32 *)(cur + 0xc) & 2) ? 1 : 0;
            if (flag && !(*(volatile u32 *)(cur + 0xc) & 0x40)) {
                func_0200a884(cur, 3);
                if (next == NULL) {
                    next = *(u8 **)(arc + 8);
                }
            }
            cur = next;
        }
    }
    func_0200813c(irq);

    irq = func_02008128();
    if (!(*(u32 *)(arc + 0x14) & 0x40) && !(*(u32 *)(arc + 0x14) & 8) && *(u8 **)(arc + 8) != NULL) {
        s32 do_activate = (arg1 != 0 && !(*(u32 *)(arc + 0x14) & 0x10));
        if (do_activate) {
            *(u32 *)(arc + 0x14) |= 0x10;
        }
        func_0200813c(irq);
        if (do_activate) {
            func_0200a980(*(u8 **)(arc + 8), 9);
        }
        irq = func_02008128();
        if (arg1 != 0 || do_activate != 0) {
            ret = *(u8 **)(arc + 8);
            *(u32 *)(ret + 0xc) |= 0x40;
        }
        if (arg1 != 0 && (*(u32 *)(ret + 0xc) & 4)) {
            func_02006560(ret + 0x18);
            ret = NULL;
        }
        func_0200813c(irq);
    } else {
        if (arg1 != 0) {
            if (*(u32 *)(arc + 0x14) & 0x10) {
                u32 tmp[0x48 / 4];
                func_0200b888(tmp);
                tmp[2] = (u32)arc;
                *(u32 *)(arc + 0x14) &= ~0x10;
                func_0200a980(tmp, 10);
            }
            if (*(u32 *)(arc + 0x14) & 0x40) {
                *(u32 *)(arc + 0x14) = (*(u32 *)(arc + 0x14) & ~0x40) | 8;
                func_02006560(arc + 0xc);
            }
        }
        func_0200813c(irq);
    }
    return (s32)ret;
}
#pragma pop
