/* 4 functions from 0x0207CDD4 to 0x0207D4CC (main), found by ds-decomp. */
#include "common.h"

extern void *data_02155c3c;
extern u8 *data_0216010c;
extern u8 data_021484dc[8];
extern u8 *data_021600ac;
extern u8 *data_02160af0;
extern s32 data_02162884;
extern s32 data_02162814;
extern u8 *data_02160204;

typedef struct {
    s32 x, y, z;
} Vec3s32;
#define Vec3_0207cdd4 Vec3s32

extern void func_0210d27c(s32);
extern void func_020477dc(void *, s32, s32);
extern void func_0206e8f0(s32, void *, s32);
extern u32 func_02052a88(void *, s32);
extern u8 *func_020f0aa4(s32);
extern void func_020bdbe8(s32, Vec3_0207cdd4);
extern void func_020bdd80(s32, s32);

extern void func_0207d4cc(void);
extern void *func_0210c594(s32, void *);
extern void func_020a9544(void *);
extern void *func_020a94b8(void *);
extern void func_02080d30(void);
extern void func_0210c5dc(void *);
extern void func_02089a98(void);

/* Field mode 13: fly the player to node object 0x3e6, fade the screen, and trigger a map warp. */
void field_update_node_warp(void) {
    u8 *hud = data_021600ac;
    u8 *player = *(u8 **)(hud + 0x68);
    u8 *node;

    switch (*(u16 *)(hud + 0x8e0)) {
    case 0:
        func_0210d27c(0x62);
        *(volatile s16 *)(hud + 0x8e2) = 0;
        *(s8 *)(hud + 0x8fc) = 0;
        *(u8 *)(data_02160af0 + 0x7d) = 1;
        *(u16 *)(hud + 0x8e0) = 1;
        break;
    case 1:
        *(volatile s16 *)(hud + 0x8e2) += 1;
        if (*(volatile s16 *)(hud + 0x8e2) > 8 && *(s8 *)(hud + 0x8fc) < 2) {
            *(volatile s16 *)(hud + 0x8e2) = 0;
            *(s8 *)(hud + 0x8fc) += 1;
            func_0210d27c(0x62);
        }
        if (*(u8 *)(data_02160af0 + 0x7d) == 2) {
            *(u16 *)(hud + 0x8e0) = 2;
        }
        break;
    case 2:
        *(u16 *)(player + 0x92) = 0x8000;
        func_020477dc(player, 8, 0);
        func_0206e8f0(0x7b, player, 1);
        *(Vec3s32 *)(hud + 0x8f0) = *(Vec3s32 *)player;
        func_0210d27c(0x83);
        *(u16 *)(hud + 0x8e0) = 3;
        break;
    case 3:
        if (func_02052a88(player, 0) & 2) {
            func_020477dc(player, 9, 0);
            node = func_020f0aa4(0x3e6);
            *(s32 *)(hud + 0x8e4) = *(s32 *)(node + 4) - *(s32 *)(player + 0);
            *(s32 *)(hud + 0x8e8) = 0x20000;
            *(s32 *)(hud + 0x8ec) = *(s32 *)(node + 0xc) - *(s32 *)(player + 8);
            *(volatile s16 *)(hud + 0x8e2) = 0;
            *(u16 *)(hud + 0x8e0) = 4;
        }
        break;
    case 4:
        if (*(volatile s16 *)(hud + 0x8e2) == 1) {
            func_0210d27c(0x75);
        }
        node = func_020f0aa4(0x3e6);
        *(volatile s16 *)(hud + 0x8e2) += 1;
        if (*(volatile s16 *)(hud + 0x8e2) > 6) {
            *(volatile s16 *)(hud + 0x8e2) = 6;
        }
        *(s32 *)(player + 0) = (*(s32 *)(node + 4) - *(s32 *)(hud + 0x8e4)) + (*(s32 *)(hud + 0x8e4) * *(volatile s16 *)(hud + 0x8e2)) / 6;
        *(s32 *)(player + 8) = (*(s32 *)(node + 0xc) - *(s32 *)(hud + 0x8ec)) + (*(s32 *)(hud + 0x8ec) * *(volatile s16 *)(hud + 0x8e2)) / 6;
        *(s32 *)(player + 4) = ((*(s32 *)(node + 8) + 0x20000) - *(s32 *)(hud + 0x8e8)) + (*(s32 *)(hud + 0x8e8) * *(volatile s16 *)(hud + 0x8e2)) / 6;
        if (*(volatile s16 *)(hud + 0x8e2) >= 6) {
            *(u8 *)(data_02160af0 + 0x7d) = 3;
            *(volatile s16 *)(hud + 0x8e2) = 0;
            *(u32 *)(player + 0x80) &= ~2;
            *(u16 *)(hud + 0x8e0) = 5;
        }
        break;
    case 5:
        *(volatile s16 *)(hud + 0x8e2) += 1;
        if (*(volatile s16 *)(hud + 0x8e2) > 20) {
            *(volatile s16 *)(hud + 0x8e2) = 20;
        }
        if (data_02162884 != -16) {
            data_02162884 = (-16 * *(volatile s16 *)(hud + 0x8e2)) / 20;
        }
        data_02162814 = (-16 * *(volatile s16 *)(hud + 0x8e2)) / 20;
        if (*(volatile s16 *)(hud + 0x8e2) == 20) {
            *(u16 *)(hud + 0x8e0) = 0;
            *(volatile s16 *)(hud + 0x8e2) = 0;
            func_020bdbe8(2, *(Vec3s32 *)(hud + 0x8f0));
            func_020bdd80(2, 1);
            *(u8 *)(data_02160204 + 0x110) = 0;
            *(s32 *)(data_021600ac + 0xc) = 1;
            *(u16 *)(data_02160204 + 0x72) = 0x7d0;
            *(u8 *)(data_02160204 + 0xd8) = 0x12;
            *(u8 *)(data_021600ac + 0x334) = 0;
            *(u8 *)(data_021600ac + 0x3ac) |= 0x20;
            *(u8 *)(data_02160204 + 0x7e) = 0;
            *(s32 *)(data_021600ac + 0x10) = 4;
            *(u8 *)(data_02160204 + 0x11e) = 2;
        }
        break;
    case 6:
        *(u8 *)(data_02160af0 + 0x7d) = 4;
        *(u16 *)(hud + 0x8e0) = 7;
        *(u32 *)(player + 0x80) &= ~2;
        node = func_020f0aa4(0x3e6);
        *(s32 *)(hud + 0x8e4) = *(s32 *)(node + 4) - *(s32 *)(player + 0);
        *(s32 *)(hud + 0x8e8) = 0x20000;
        *(s32 *)(hud + 0x8ec) = *(s32 *)(node + 0xc) - *(s32 *)(player + 8);
        *(s32 *)(player + 0) = *(s32 *)(node + 4);
        *(s32 *)(player + 8) = *(s32 *)(node + 0xc);
        *(s32 *)(player + 4) = *(s32 *)(node + 8) + 0x20000;
        break;
    case 7:
        if (*(u8 *)(data_02160af0 + 0x7d) == 2) {
            *(volatile s16 *)(hud + 0x8e2) = 0;
            *(u16 *)(hud + 0x8e0) = 8;
        }
        break;
    case 8:
        *(volatile s16 *)(hud + 0x8e2) += 1;
        if (*(volatile s16 *)(hud + 0x8e2) > 30) {
            func_020477dc(player, 9, 0);
            func_0210d27c(0x77);
            *(u32 *)(player + 0x80) |= 2;
            *(volatile s16 *)(hud + 0x8e2) = 0;
            *(u16 *)(hud + 0x8e0) = 9;
        }
        break;
    case 9:
        node = func_020f0aa4(0x3e6);
        *(volatile s16 *)(hud + 0x8e2) += 1;
        if (*(volatile s16 *)(hud + 0x8e2) > 10) {
            *(volatile s16 *)(hud + 0x8e2) = 10;
        }
        *(s32 *)(player + 0) = (*(s32 *)(node + 4) - *(s32 *)(hud + 0x8e4)) + (*(s32 *)(hud + 0x8e4) * (10 - *(volatile s16 *)(hud + 0x8e2))) / 10;
        *(s32 *)(player + 8) = (*(s32 *)(node + 0xc) - *(s32 *)(hud + 0x8ec)) + (*(s32 *)(hud + 0x8ec) * (10 - *(volatile s16 *)(hud + 0x8e2))) / 10;
        *(s32 *)(player + 4) = ((*(s32 *)(node + 8) + 0x20000) - *(s32 *)(hud + 0x8e8)) + (*(s32 *)(hud + 0x8e8) * (10 - *(volatile s16 *)(hud + 0x8e2))) / 10;
        if (*(volatile s16 *)(hud + 0x8e2) == 10) {
            *(u8 *)(data_02160af0 + 0x7d) = 3;
            func_0210d27c(0x83);
            func_020477dc(player, 10, 0);
            func_0206e8f0(0x7b, player, 1);
            *(u16 *)(hud + 0x8e0) = 10;
        }
        break;
    case 10:
        if (func_02052a88(player, 0) & 2) {
            func_020477dc(player, 2, 0);
        }
        if (*(u8 *)(data_02160af0 + 0x7d) == 0) {
            *(u16 *)(hud + 0x8e0) = 11;
        }
        break;
    case 11:
        *(u8 *)(data_02160204 + 0x7e) = 0;
        *(s32 *)(data_021600ac + 0x10) = 4;
        *(u16 *)(hud + 0x8e0) = 0;
        *(volatile s16 *)(hud + 0x8e2) = 0;
        break;
    }
}

#pragma optimization_level 0
void func_0207d3cc(void) {
    func_0207d4cc();
}
#pragma optimization_level 0
/* Allocate name-entry work storage and reload the name_id archive. */
void func_0207d3d8(void) {
    s32 unusedIndex = 0;
    u8 unused[4];
    *(void **)(data_0216010c + NAME_ENTRY_WORK_BUFFER) = func_0210c594(NAME_ENTRY_WORK_BUFFER_BYTES, data_02155c3c);
    if (*(void **)(data_0216010c + NAME_ENTRY_ARCHIVE_HANDLE)) {
        if (**(void ***)(data_0216010c + NAME_ENTRY_ARCHIVE_HANDLE)) {
            func_020a9544(*(void **)(data_0216010c + NAME_ENTRY_ARCHIVE_HANDLE));
        }
    }
    *(void **)(data_0216010c + NAME_ENTRY_ARCHIVE_HANDLE) = func_020a94b8(&data_021484dc);
}
/* Release name-entry storage and portraits, then reset shared menu resources. */
void func_0207d464(void) {
    func_02080d30();
    if (*(void **)(data_0216010c + NAME_ENTRY_WORK_BUFFER)) {
        func_0210c5dc(*(void **)(data_0216010c + NAME_ENTRY_WORK_BUFFER));
        *(void **)(data_0216010c + NAME_ENTRY_WORK_BUFFER) = NULL;
    }
    *(void **)(data_0216010c + NAME_ENTRY_WORK_BUFFER) = NULL;
    *(u8 *)(data_0216010c + 0x3f) = 0;
    func_02089a98();
}
#pragma optimization_level 4

