/* 5 functions from 0x020637E4 to 0x02064590 (main), found by ds-decomp. */
#include "common.h"

extern u8 *data_021600c4;
extern u8 **data_02160244;
extern u32 data_02155c3c;
extern void func_0210da14(void *);
extern void func_0210c5dc(void *);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void battle_entities_update(void);
extern void func_02064590(void);
extern void func_02064a30(void);
extern void func_0202d444(void *);
extern s32 battle_grid_resolve_moves(void *);
s16 func_02063e18(void);
#pragma push
#pragma optimization_level 4
void func_020637e4(void) {
    typedef struct {
        s8 f0;
        s8 f1;
        s8 f2;
        s8 f3;
        u8 f4;
    } Info020637e4;
    register u8 *p0 = *data_02160244;
    s32 saved[9];
    s32 i;
    s32 count;
    u8 *list;

    *(s32 *)(p0 + 0xc) = 0x1a;
    ((s16 (*)(s32))func_02063e18)(0);
    for (i = 0; i < 9; i++) {
        ((s8 *)data_02160244)[0x38 + i] = -1;
    }

    for (i = 0; i < 9; i++) {
        saved[i] = -1;
    }

    count = 0;
    for (i = 0; i < 9; i++) {
        u8 *cell = ((u8 **)((u8 *)data_02160244 + 8))[i];
        u8 *node = *(u8 **)(cell + 0x10);
        while (node != NULL && node[4] == 0) {
            u8 *unit = *(u8 **)(node + 0);
            node = *(u8 **)(node + 0xc);
            if (unit != NULL) {
                saved[(u32)count] = (*(Info020637e4 **)(*(u8 **)(unit + 0x128) + 0x54))->f2;
                count++;
            }
        }
    }

    for (i = 0; i < 9; i++) {
        u8 *node = *(u8 **)(((u8 **)((u8 *)data_02160244 + 8))[i] + 0x10);
        u8 *cell = ((u8 **)((u8 *)data_02160244 + 8))[i];
        while (node != NULL && node[4] == 0) {
            u8 *unit = *(u8 **)(node + 0);
            if (unit != NULL) {
s8 left = (s8)(i - 3);
s8 middle = (s8)(i - 2);
s8 right = (s8)(i + 1);
                Info020637e4 *info = *(Info020637e4 **)(*(u8 **)(unit + 0x128) + 0x54);
                info->f4 = 0;
                if (info->f0 == info->f2) {
                    info->f4 |= 1;
                    ((u8 *)data_02160244)[0x38 + i] = 1;
                    switch (info->f1) {
                    case 0:
                    case 4:
                        break;
                    case 1:
                        if (info->f0 == (u8)cell[0]) {
                            s8 idx = right;
                            if (idx >= 0 && idx <= 8) {
                                ((u8 *)data_02160244)[0x38 + idx] = 1;
                            }
                        }
                        break;
                    case 2:
                        if (info->f0 == (u8)cell[0]) {
                            s8 idx = left;
                            if (idx >= 0 && idx <= 8) {
                                ((u8 *)data_02160244)[0x38 + idx] = 1;
                            }
                        }
                        break;
                    case 3:
                        if (info->f0 == (u8)cell[0]) {
                            s8 idx3 = middle;
                            s8 idx1 = left;
                            s8 idx2 = right;
                            if (idx1 >= 0 && idx1 <= 8) {
                                ((u8 *)data_02160244)[0x38 + idx1] = 1;
                            }
                            if (idx2 >= 0 && idx2 <= 8) {
                                ((u8 *)data_02160244)[0x38 + idx2] = 1;
                            }
                            if (idx3 >= 0 && idx3 <= 8) {
                                ((u8 *)data_02160244)[0x38 + idx3] = 1;
                            }
                        }
                        break;
                    }
                } else if (info->f0 != info->f2 && info->f1 != 0) {
                    if (info->f1 == 1) {
                        if ((i + 1) / 3 == i / 3 && i + 1 <= 8) {
                            u8 *c1 = ((u8 **)((u8 *)data_02160244 + 8))[i + 1];
                            if (*(u16 *)(cell + 0x18) == 1 && *(u16 *)(c1 + 0x18) == 1) {
                                info->f4 |= 1;
                                info->f2 = info->f0;
                                info->f3 = -1;
                                ((u8 *)data_02160244)[0x38 + i] = 1;
                                ((u8 *)data_02160244)[0x39 + i] = 1;
                            }
                        }
                    } else if (info->f1 == 2) {
                        if ((i - 3) % 3 == i % 3 && i - 3 >= 0) {
                            u8 *c1 = ((u8 **)((u8 *)data_02160244 + 8))[i - 3];
                            if (*(u16 *)(cell + 0x18) == 1 && *(u16 *)(c1 + 0x18) == 1) {
                                info->f4 |= 1;
                                info->f2 = info->f0;
                                info->f3 = -1;
                                ((u8 *)data_02160244)[0x38 + i] = 1;
                                ((u8 *)data_02160244)[0x35 + i] = 1;
                            }
                        }
                    } else if (info->f1 == 3) {
                        if ((i - 3) % 3 == i % 3 && i - 3 >= 0 && (i + 1) / 3 == i / 3 && i + 1 <= 8) {
                            u8 *c1 = ((u8 **)((u8 *)data_02160244 + 8))[i - 3];
                            u8 *c2 = ((u8 **)((u8 *)data_02160244 + 8))[i + 1];
                            u8 *c3 = ((u8 **)((u8 *)data_02160244 + 8))[i - 2];
                            if (*(u16 *)(cell + 0x18) == 1 &&
                                *(u16 *)(c1 + 0x18) == 1 &&
                                *(u16 *)(c2 + 0x18) == 1 &&
                                *(u16 *)(c3 + 0x18) == 1) {
                                info->f4 |= 1;
                                info->f2 = info->f0;
                                info->f3 = -1;
                                ((u8 *)data_02160244)[0x38 + i] = 1;
                                ((u8 *)data_02160244)[0x35 + i] = 1;
                                ((u8 *)data_02160244)[0x39 + i] = 1;
                                ((u8 *)data_02160244)[0x36 + i] = 1;
                            }
                        }
                    }
                }
            }
            node = *(u8 **)(node + 0xc);
        }
    }

    for (i = 0; i < 9; i++) {
        u8 *cell = ((u8 **)((u8 *)data_02160244 + 8))[i];
        s32 flag = 1;
        if (*(u16 *)(cell + 0x18) == 1) {
            u8 *node = *(u8 **)(cell + 0x10);
            if (node != NULL && node[4] == 0) {
                switch ((*(Info020637e4 **)(*(u8 **)(*(u8 **)(node + 0) + 0x128) + 0x54))->f1) {
                case 0:
                    break;
                case 4:
                    flag = 0;
                    break;
                case 1:
                    if (((u8 **)((u8 *)data_02160244 + 8))[i + 1][2] == 1) {
                        flag = 0;
                    }
                    break;
                case 2:
                    if (((u8 **)((u8 *)data_02160244 + 8))[i - 3][2] == 1) {
                        flag = 0;
                    }
                    break;
                case 3:
                    if (((u8 **)((u8 *)data_02160244 + 8))[i - 3][2] == 1) {
                        flag = 0;
                    }
                    if (((u8 **)((u8 *)data_02160244 + 8))[i + 1][2] == 1) {
                        flag = 0;
                    }
                    if (((u8 **)((u8 *)data_02160244 + 8))[i - 2][2] == 1) {
                        flag = 0;
                    }
                    break;
                }
            }
        } else if (*(u16 *)(cell + 0x18) == 0) {
            flag = 0;
        }
        if (flag != 0) {
            func_0202d444(cell);
        }
    }

    list = *(u8 **)((u8 *)data_02160244 + 0x44);
    if (list != NULL) {
        u8 *cur = list;
        while (cur != NULL) {
            cur = *(u8 **)(cur + 0xc);
        }
    }
    if (list == NULL) {
        return;
    }
    if (battle_grid_resolve_moves(list) != 0) {
        s32 count = 0;
        for (i = 0; i < 9; i++) {
            u8 *cell = ((u8 **)((u8 *)data_02160244 + 8))[i];
            u8 *node = *(u8 **)(cell + 0x10);
            while (node != NULL && node[4] == 0) {
                u8 *unit = *(u8 **)(node + 0);
                if (unit != NULL) {
                    Info020637e4 *info = *(Info020637e4 **)(*(u8 **)(unit + 0x128) + 0x54);
                    info->f2 = (s8)saved[(u32)count];
                    ++count;
                    info->f3 = -1;
                }
                node = *(u8 **)(node + 0xc);
            }
        }
    }
    *(s32 *)(p0 + 0xc) = 0x10;
    p0[0x3c] = 0;
}
#pragma pop
