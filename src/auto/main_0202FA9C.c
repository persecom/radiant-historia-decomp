/* 14 functions from 0x0202EC9C to 0x0202FB50 (main), found by ds-decomp. */
#include "common.h"

extern void *data_02160084;
extern void *data_02160088;
extern void *data_02155c3c;

void *func_020224cc(void);
void func_02022508(void *);
void func_02030574(void *);

typedef struct Struct_0202fad8 {
    u8 pad0[0x60];
    void *unk60;
    u8 pad64[0x3c];
    void *unkA0;
    u8 padA4[0x1c];
    void *unkC0;
} Struct_0202fad8;

typedef struct Node_0202f5fc {
    struct Node_0202f5fc *next;
    u8 pad4[4];
    s32 unk8;
    u8 unkc;
    u8 padD[3];
    void *unk10;
} Node_0202f5fc;

void *func_0210c594(u32, void *);
void func_0210c5dc(void *);
void func_021167ac(void *, u32);
void func_021167f0(void *, void *);
void linked_list_remove(void *, void *);
void func_0202f4d8(void *);

#pragma optimization_level 0
void *func_0202fa9c(void) {
    u8 *ptr = NULL;
    ptr = (u8 *)func_0210c594(0xcc, data_02155c3c);
    *(void **)(ptr + 0x60) = func_020224cc();
    func_021167ac(ptr + 0xc0, 8);
    return ptr;
}
#pragma optimization_level reset
void func_0202fad8(u8 *context) {
    /* Destroy the owned queue and collection, free every list node, then free the context. */
    void *node;
    if (*(void **)(context + 0x60) != NULL) {
        func_02022508(*(void **)(context + 0x60));
        *(u32 *)(context + 0x60) = 0;
    }
    func_02030574(*(void **)(context + 0xa0));
    *(u32 *)(context + 0xa0) = 0;
    node = *(void **)(context + 0xc0);
    while (node != NULL) {
        linked_list_remove(context + 0xc0, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
        node = *(void **)(context + 0xc0);
    }
    if (context != NULL) {
        func_0210c5dc(context);
    }
}
