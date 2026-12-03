/* 15 functions from 0x020D9E48 to 0x020DAA60 (main), found by ds-decomp. */
#include "common.h"
extern s32 func_020db864(void *,void *,s32),func_0202c668(void *,s32,s32);
extern u8 *func_02023108(void *);
u8 *func_02064cb8(u32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
extern u8 *data_02160080;

extern u8 *data_02160258;
extern s32 data_02151fcc;
extern u32 gLcgState[3];
extern s32 func_02002404(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160080;
extern void func_020d626c(void *, void *);
extern void func_020223f8(void *, s32);
extern void func_02026ddc(void *);

BOOL func_020da008(s32);

extern s32 func_020d2e14(s32, s32);
extern void func_0202b6ec(void);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202e4cc(void);
extern s32 func_020981fc(u16);
extern void func_02108ffc(void);
extern u16 func_020329d8(void *);
extern void func_020d0a40(s32);
extern u8 *data_0216011c;
extern u8 *data_02160244;
extern u8 *data_02160090;

#pragma push
#pragma opt_propagation off

#pragma push
#pragma opt_propagation off
#pragma opt_common_subs off
void func_020da1c0(void) {
    u8 *node;
    u8 *next;
    if (*(u16 *)(data_02160080 + 0x14) == 0) {
        return;
    }
    node = *(u8 **)(data_02160080 + 0x18);
    while (node != NULL) {
        u8 *obj = *(u8 **)(node + 0);
        u8 *sub;
        next = *(u8 **)(node + 0x18);
        if (obj != NULL && (sub = *(u8 **)(obj + 0x128)) != NULL) {
            switch (*(s16 *)(node + 0x10)) {
            case 0:
                *(u8 *)(sub + 0x76) |= 1;
                *(void **)(sub + 0x78) = node;
                *(s16 *)(node + 0x10) = 1;
                break;
            case 1:
                if (*(u16 *)(data_02160080 + 0x14) == 2) {
                    *(u32 *)(sub + 0x24) = 0x3f2;
                    func_020d626c(obj, sub);
                    *(s16 *)(node + 0x10) = 2;
                }
                break;
            case 2:
                if (*(u32 *)(sub + 0x24) == 0) {
                    *(void **)(sub + 0x78) = NULL;
                    *(u8 *)(sub + 0x76) = 0;
                    if (*(u8 *)(node + 0x12) & 1) {
                        func_020223f8(sub, 0);
                    }
                    func_02026ddc(node);
                }
                break;
            }
        }
        node = next;
    }
    if (*(u16 *)(data_02160080 + 0x16) == 0) {
        *(u16 *)(data_02160080 + 0x14) = 0;
    }
}
#pragma pop
void func_0202b950(u8 *);
u8 *func_0202c7d8(s32);
