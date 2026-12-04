/* 5 functions from 0x0209D0F0 to 0x0209DFDC (main), found by ds-decomp. */
#include "common.h"
extern void func_02033138(void *);
extern void func_0209625c(void);
extern void func_02096740(void *,s32);
extern u8 *func_020c2dd8(u16);
extern void func_02031da0(u32,u32,u32,void *,u16);
extern void func_020df9dc(void *,void *);
extern void func_020df9c8(void *);
extern void func_020960dc(void);
extern void func_02096670(s32,s32,s32);
extern void func_020d0a40(s32);
extern void func_02096cfc(void *);
extern void func_02093424(void *,s32);
extern void func_02095f68(void *);
extern void func_0209353c(u32,s32,s32);
extern void func_02033144(void *,void *);
extern void func_02031fbc(void *,s32,s32);
extern void func_02031ec8(u32,u32,u32,void *,u16);
extern void func_0209568c(s32,u8);
extern void func_02095770(s32);
extern void func_020934ac(void *);
extern void func_020de078(void);
extern u8 *data_02160a74;
extern u8 *data_02160110;
extern u16 data_021626a8,data_021626a6;

extern u32 data_02155c3c;
extern u8 data_02148958[];
extern void *func_0210c594(u32, u32);
extern void func_0210c5dc(void *);
extern void *func_020a94b8(void *);
extern void *func_020a8604(s32, s32);
extern void func_020a8810(void *, u32);
extern void func_020a957c(void ***);

extern int func_020df38c(int,int);
extern int func_02064b84(int,int,int,int);
extern void func_0210d27c(int);
extern void func_020e86c0(int);
extern void func_020e8410(int,int,int);
extern void func_0209cbac(void);
extern u8 *func_02032254(u16);
extern void func_02095a9c(u32,u32,u16,u8);
extern void func_020e24bc(void *,int,int,int,int);
extern void func_020e8504(int);
/* Handle battle UI pad/touch: B cancel, X toggle, Up/Down retarget, A confirm. */
void func_0209d0f0(void) {
    void *screen = *(void **)(data_02160a74 + 0x94);
    int one = 1;
    u8 *actor;
    u8 *other;
    int toggled = 0;

    *(u32 *)(data_02160a74 + 0x58) |= 0x80000;
    if (*(s16 *)(data_02160110 + 0xde) < *(s16 *)(data_02160110 + 0xe2))
        *(s16 *)(data_02160110 + 0xde) = *(s16 *)(data_02160110 + 0xe2);

    if (!func_020df38c(3, 0x384000) && ((data_021626a8 & 2) || func_02064b84(4, 0x80, 0x12, 0x12))) {
        func_020df38c(1, 1);
        func_0210d27c(5);
        func_020e86c0(0x13);
    }

    if (!func_020df38c(3, 0x380001) && ((data_021626a8 & 0x400) || func_02064b84(0xcf, 4, 0x2d, 0xe))) {
        u8 *ui;
        u32 bit;
        func_020df38c(one, 0x4000);
        *(u32 *)(data_02160a74 + 0x19c) = 0x4000;
        ui = data_02160a74;
        bit = *(u32 *)(ui + 0x58) & 0x4000;
        if (bit) {
            *(u32 *)(ui + 0x58) &= ~0x4000;
            func_020e8410(one, 3, 0);
        } else if (bit == 0) {
            *(u32 *)(ui + 0x58) |= 0x4000;
            func_020e8410(one, 3, one);
        }
        toggled = 1;
        func_0210d27c(1);
    }

    if (!func_020df38c(3, 0x304001) && ((data_021626a6 & 0x40) || func_02064b84(0xb, 0x2f, 0x94, 0xe))) {
        func_020df38c(1, 0x80000);
        *(u32 *)(data_02160a74 + 0x19c) = 0x80000;
        func_0210d27c(0x1f);
        (*(s16 *)(data_02160110 + 0xde))--;
        if (*(s16 *)(data_02160110 + 0xde) < *(s16 *)(data_02160110 + 0xe2))
            *(s16 *)(data_02160110 + 0xde) = 8;
        func_0209cbac();
    }

    if (!func_020df38c(3, 0x184001) && ((data_021626a6 & 0x80) || func_02064b84(0xb, 0x53, 0x94, 0xe))) {
        func_020df38c(1, 0x200000);
        *(u32 *)(data_02160a74 + 0x19c) = 0x200000;
        func_0210d27c(0x1f);
        (*(s16 *)(data_02160110 + 0xde))++;
        if (*(s16 *)(data_02160110 + 0xde) > 8)
            *(s16 *)(data_02160110 + 0xde) = *(s16 *)(data_02160110 + 0xe2);
        func_0209cbac();
    }

    if (!func_020df38c(3, 0x384001) && ((data_021626a8 & 1) || func_02064b84(0xb, 0x41, 0x94, 0xe))) {
        if (data_02160a74[0x1c3] == 0) {
            func_020df38c(1, 0x100000);
            *(u32 *)(data_02160a74 + 0x19c) = 0x100000;
            if (data_02160a74[0x1cd] == 0) {
                u8 *entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
                if (**(u8 **)(*(u8 **)entry + 0x118) == 1) {
                    entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
                    func_02095a9c(*(u32 *)(entry + 20), *(u32 *)(entry + 8), *(u16 *)(data_02160110 + 0x108), data_02160110[0x10a]);
                    func_020e24bc(screen, 0x2a, 0x43, 0xd, 0);
                    func_020e86c0(0x14);
                }
            } else if (data_02160a74[0x1cd] == 1) {
                u8 *entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
                actor = *(u8 **)entry;
                other = *(u8 **)func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
                u32 value = *(u32 *)(entry + 8);
                func_0210d27c(0x10);
                if (**(u8 **)(actor + 0x118) == 0 && actor != other) {
                    func_020e24bc(screen, 0x2a, 0x43, 0xe, 0);
                    func_02095a9c(*(u32 *)(entry + 20), value, *(u16 *)(data_02160110 + 0x108), data_02160110[0x10a]);
                    func_020e86c0(0x16);
                }
            }
        } else
            func_0210d27c(7);
    }

    if (toggled) {
        if (data_02160a74[0x1cd] == 0)
            func_020e8504(8);
        else if (data_02160a74[0x1cd] == 1)
            func_020e8504(9);
    }
}

/* Battle UI phase: animate left/right timeline portraits sliding, then hand off to next mode. */
void func_0209d550(void) {
    u8 *entry, *sprite, *actor;
    s32 zero = 0;
    s32 i, count;
    switch (*(u16 *)(data_02160110 + 0xec)) {
    case 0:
        entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        func_020960dc();
        func_02096670(2, zero, zero);
        *(u16 *)(data_02160110 + 0xd2) &= 0xfffe;
        func_020d0a40(32);
        sprite = *(u8 **)(*(u8 **)(entry + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xee) = *(s16 *)(sprite + 12);
        *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(sprite + 14);
        *(s16 *)(data_02160110 + 0xf2) = *(s16 *)(sprite + 14);
        entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
        sprite = *(u8 **)(*(u8 **)(entry + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xf4) = *(s16 *)(sprite + 14);
        data_02160110[0xf6] = 1;
        data_02160110[0xf7] = zero;
        data_02160110[0xf8] = zero;
        data_02160110[0xf9] = 8;
        data_02160110[0xfa] = zero;
        data_02160110[0xfb] = 9;
        data_02160110[0xfc] = zero;
        *(u16 *)(data_02160110 + 0xec) = 1;
        break;
    case 1:
        entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        sprite = *(u8 **)(*(u8 **)(entry + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xee) = *(s16 *)(sprite + 12);
        *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(sprite + 14);
        switch (data_02160110[0xf6]) {
        case 0:
            break;
        case 1:
            *(s16 *)(data_02160110 + 0xee) += 10;
            if (*(s16 *)(data_02160110 + 0xee) > 20) {
                *(s16 *)(data_02160110 + 0xee) = 20;
                data_02160110[0xf6] = 3;
            }
            break;
        }
        func_0209353c(*(u16 *)sprite, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
        entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
        sprite = *(u8 **)(*(u8 **)(entry + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xee) = *(s16 *)(sprite + 12);
        *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(sprite + 14);
        if (data_02160110[0xf7] == 0) {
            *(s16 *)(data_02160110 + 0xee) += data_02160110[0xfb];
            if (*(s16 *)(data_02160110 + 0xee) > 100) {
                data_02160110[0xfb]--;
                if (data_02160110[0xfb] < 3)
                    data_02160110[0xfb] = 3;
            }
            if (*(s16 *)(data_02160110 + 0xee) > 256)
                *(s16 *)(data_02160110 + 0xee) = -256;
            func_0209353c(*(u16 *)sprite, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
            data_02160110[0xfa]++;
            if (data_02160110[0xfa] > 6) {
                data_02160110[0xfa] = 0;
                data_02160110[0xf9] -= 2;
                if (data_02160110[0xf9] == 0) {
                    func_02093424(sprite, 0);
                    data_02160110[0xf7] = 1;
                }
            }
            data_02160110[0xfc]++;
            data_02160110[0xf8]++;
            if (data_02160110[0xf8] > (data_02160110[0xf9] >> 1)) {
                if (data_02160110[0xfc] < 26)
                    func_0210d27c(128);
                func_02093424(sprite, zero);
                if (data_02160110[0xf8] > data_02160110[0xf9])
                    data_02160110[0xf8] = zero;
            } else
                func_02093424(sprite, 1);
            if (data_02160110[0xfc] == 28)
                func_0210d27c(53);
            if (data_02160110[0xfc] > 60)
                data_02160110[0xfc] = 60;
        }
        if (data_02160110[0xf7] == 1 && data_02160110[0xf6] == 3)
            *(u16 *)(data_02160110 + 0xec) = 2;
        break;
    case 2:
        entry = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        sprite = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
        func_02033138(*(void **)(sprite + 0x48));
        i = zero;
        func_02031fbc(sprite, i, 4);
        func_0209625c();
        func_02096740(entry, 1);
        actor = *(u8 **)entry;
        *(u32 *)(actor + 0x80) &= ~0x1000;
        *(u16 *)(*(u8 **)(actor + 0x118) + 0x5a) = i;
        count = i;
        for (;; i++) {
            u8 *info = func_020c2dd8((u16)i);
            if (info) {
                if (count == 10)
                    func_02031da0(*(u32 *)(info + 4), *(u32 *)(info + 12), *(u32 *)(info + 8), info, (u16)i);
                count++;
                if (count == 11)
                    break;
            }
        }
        func_0209568c(3, zero);
        if (actor && **(u8 **)(actor + 0x118) == 0) {
            if (*(u32 *)(actor + 0x80) & 0x20000) {
                *(u32 *)(actor + 0x80) &= ~0x20000;
                *(u16 *)(*(u8 **)(actor + 0x118) + 0xbc) = zero;
            }
        }
        if (*(void **)(data_02160a74 + 0x50)) {
            func_020df9dc(data_02160a74 + 0x4c, *(void **)(data_02160a74 + 0x50));
            func_020df9c8(*(void **)(data_02160a74 + 0x50));
        }
        *(u16 *)(data_02160110 + 0xec) = 3;
        break;
    case 3:
        *(u16 *)(data_02160110 + 0xec) = zero;
        func_020e86c0(21);
        break;
    }
}

/* Animate a timeline jump between two event nodes, then swap their field actors and finish. */
void func_0209da34(void) {
    u8 *src_node;
    u8 *dst_node;
    u8 *sprite;
    u8 *info;
    switch (*(u16 *)(data_02160110 + 0xec)) {
    case 0:
        func_020960dc();
        func_02096670(2, 0, 0);
        *(u16 *)(data_02160110 + 0xd2) &= 0xfffe;
        func_020d0a40(32);
        src_node = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        dst_node = *(u8 **)(*(u8 **)(src_node + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xee) = *(s16 *)(dst_node + 12);
        *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(dst_node + 14);
        *(s16 *)(data_02160110 + 0xf2) = *(s16 *)(dst_node + 14);
        src_node = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
        dst_node = *(u8 **)(*(u8 **)(src_node + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xf4) = *(s16 *)(dst_node + 14);
        data_02160110[0xf6] = 0;
        data_02160110[0xf7] = 0;
        data_02160110[0xf8] = 0;
        data_02160110[0xf9] = 8;
        data_02160110[0xfa] = 0;
        data_02160110[0xfb] = 9;
        *(u16 *)(data_02160110 + 0xec) = 1;
        func_02096cfc(*(void **)src_node);
        sprite = *(u8 **)(data_02160110 + 0x104);
        *(s16 *)(sprite + 12) = 0;
        *(s16 *)(sprite + 14) = 0;
        func_02093424(sprite, 0);
        break;
    case 1:
        src_node = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        dst_node = *(u8 **)(*(u8 **)(src_node + 0x14) + 8);
        *(s16 *)(data_02160110 + 0xee) = *(s16 *)(dst_node + 12);
        *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(dst_node + 14);
        if (data_02160110[0xf6] == 0) {
            *(s16 *)(data_02160110 + 0xee) += 16;
            if (*(s16 *)(data_02160110 + 0xee) > 256) {
                *(s16 *)(data_02160110 + 0xee) = -100;
                data_02160110[0xf6] = 1;
                func_02095f68(*(void **)(src_node + 0x14));
            }
        }
        func_0209353c(*(u16 *)dst_node, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
        sprite = *(u8 **)(data_02160110 + 0x104);
        if (data_02160110[0xf7] <= 1) {
            *(s16 *)(data_02160110 + 0xee) = 20;
            *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(data_02160110 + 0xf4);
            func_0209353c(0x321, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
            data_02160110[0xf7]++;
        } else if (data_02160110[0xf7] == 2) {
            *(s16 *)(data_02160110 + 0xee) += 4;
            if (*(s16 *)(data_02160110 + 0xee) > 82)
                data_02160110[0xf7] = 3;
            goto horizontal;
        } else if (data_02160110[0xf7] == 3) {
            *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(sprite + 14);
            *(s16 *)(data_02160110 + 0xee) = *(s16 *)(sprite + 12);
            if (*(s16 *)(data_02160110 + 0xf2) < *(s16 *)(data_02160110 + 0xf0)) {
                *(s16 *)(data_02160110 + 0xf0) -= 8;
                if (*(s16 *)(data_02160110 + 0xf2) >= *(s16 *)(data_02160110 + 0xf0)) {
                    *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(data_02160110 + 0xf2);
                    data_02160110[0xf7] = 4;
                }
            } else if (*(s16 *)(data_02160110 + 0xf2) > *(s16 *)(data_02160110 + 0xf0)) {
                *(s16 *)(data_02160110 + 0xf0) += 8;
                if (*(s16 *)(data_02160110 + 0xf2) <= *(s16 *)(data_02160110 + 0xf0)) {
                    *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(data_02160110 + 0xf2);
                    data_02160110[0xf7] = 4;
                }
            }
            func_0209353c(0x321, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
        } else if (data_02160110[0xf7] == 4) {
            *(s16 *)(data_02160110 + 0xee) = *(s16 *)(sprite + 12);
            *(s16 *)(data_02160110 + 0xee) -= 4;
            if (*(s16 *)(data_02160110 + 0xee) < 20) {
                func_0210d27c(19);
                *(s16 *)(data_02160110 + 0xee) = 20;
                data_02160110[0xf7] = 5;
            }
        horizontal:
            *(s16 *)(data_02160110 + 0xf0) = *(s16 *)(sprite + 14);
            func_0209353c(0x321, *(s16 *)(data_02160110 + 0xee), *(s16 *)(data_02160110 + 0xf0));
        }
        if (data_02160110[0xf7] == 5)
            *(u16 *)(data_02160110 + 0xec) = 2;
        break;
    case 2:
        src_node = func_02032254((u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        dst_node = func_02032254((u16)(*(s16 *)(data_02160110 + 0xde) + 1));
        func_02033144(*(void **)(src_node + 0x48), *(void **)(dst_node + 0x48));
        sprite = *(u8 **)src_node;
        info = *(u8 **)(src_node + 0x48);
        func_02031fbc(src_node, 0, 4);
        if (sprite && **(u8 **)(sprite + 0x118) == 0) {
            if (*(u32 *)(sprite + 0x80) & 0x20000) {
                *(u32 *)(sprite + 0x80) &= ~0x20000;
                *(u16 *)(*(u8 **)(sprite + 0x118) + 0xbc) = 0;
            }
        }
        func_02031ec8(*(u32 *)(info + 4), *(u32 *)(info + 12), *(u32 *)(info + 8), info, (u16)(*(s16 *)(data_02160110 + 0xb6) - 1));
        func_0209568c(0, (u8)(*(s16 *)(data_02160110 + 0xb6) - 1));
        func_02095770(0);
        if (*(u8 **)(data_02160110 + 0x104)) {
            func_020934ac(*(u8 **)(data_02160110 + 0x104));
            *(u8 **)(data_02160110 + 0x104) = 0;
        }
        *(u16 *)(data_02160110 + 0xec) = 3;
        break;
    case 3:
        *(u16 *)(data_02160110 + 0xec) = 0;
        func_020de078();
        func_020e86c0(23);
        data_02160a74[0x1cd] = 0;
        break;
    }
}

/* Create the info-list resource and its seven palette-backed text surfaces. */
void *func_0209decc(void)
{
  void **renderer = (void **) func_0210c594(INFO_LIST_RENDERER_SIZE, data_02155c3c);
  u16 surfaceIndex;
  void **heapId = (void **) (&data_02155c3c);
  renderer[0] = func_020a94b8(data_02148958);
  for (surfaceIndex = 0; surfaceIndex < INFO_LIST_SURFACE_COUNT; surfaceIndex++)
  {
    renderer[surfaceIndex + 1] = func_0210c594(INFO_LIST_SURFACE_HANDLE_SIZE, *heapId);
    *((void **) renderer[surfaceIndex + 1]) = func_020a8604(INFO_LIST_WIDTH_SHIFT, INFO_LIST_HEIGHT_SHIFT);
    func_020a8810(*((void **) renderer[surfaceIndex + 1]), INFO_LIST_PALETTE_INDEX);
  }

  return renderer;
}

void func_0209df60(void **renderer) {
    /* Destroy the seven info-list text surfaces, their handles, and the shared resource. */
    s16 surfaceIndex;
    for (surfaceIndex = 0; surfaceIndex < INFO_LIST_SURFACE_COUNT; surfaceIndex++) {
        void *surfaceHandle = renderer[surfaceIndex + 1];
        void **surface = *(void ***)surfaceHandle;
        ((void (*)(void *))surface[3])(surface);
        surfaceHandle = renderer[surfaceIndex + 1];
        if (surfaceHandle != NULL) {
            func_0210c5dc(surfaceHandle);
            renderer[surfaceIndex + 1] = NULL;
        }
    }
    if (renderer[0] != NULL) func_020a957c((void ***)renderer);
    if (renderer != NULL) func_0210c5dc(renderer);
}
