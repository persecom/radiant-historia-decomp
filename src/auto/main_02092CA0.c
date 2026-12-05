/* 16 functions from 0x02092CA0 to 0x020938B0 (main), found by ds-decomp. */
#include "common.h"

typedef struct List_02092cec {
    void *head;
    void *tail;
    u32 unk8;
} List_02092cec;

extern u8 *data_02160110;
extern s32 data_02155c3c;
void linked_list_remove(void *, void *);
void func_0210c5dc(void *);

static inline void ClearList_02092cec(List_02092cec *list) {
    void *node;
    while ((node = list->head) != NULL) {
        linked_list_remove(list, node);
        if (node != NULL) {
            func_0210c5dc(node);
        }
    }
}
void *func_02093658(u16);
void func_02093444(u16);
void *func_0210c594(s32, s32);
void func_021167ac(void *, s32);
void func_020f5114(void *, s32);
void func_02092ca0(void) {
    /* Unlink and free every object in the manager's list at offset 0x90. */
    void *object;
    while ((object = *(void **)(data_02160110 + 0x90)) != NULL) {
        linked_list_remove(data_02160110 + 0x90, object);
        if (object != NULL) {
            func_0210c5dc(object);
        }
    }
}

extern u8 *data_02160a6c;
extern char data_02148754[];
extern char data_02148774[];
extern char data_02148794[];
extern char data_021487b8[];
extern char data_021487dc[];
extern char data_021487fc[];
extern char data_0214881c[];
extern char data_02148840[];
extern char data_02148864[];
extern s32 func_020bd490(s32, u8);
extern void func_020ddbcc(void);
extern void *func_020ddb90(u16);
extern void func_02005e80(void *, const char *, ...);
extern void *func_021092d8(void *);
extern s32 func_02092ab0(void *, u16);
extern void *func_0210cd20(void *, s32);
extern void func_021093b0(void *);
extern void func_021167f0(void *, void *);
extern void func_0210a4a0(void);
extern void func_020f4870(void);
extern void *func_0210a4cc(void);
extern s32 func_020f1ffc(void *, const char *, s32, void *);
extern void *func_0210a7b4(void);
extern s32 func_020f2104(void *, const char *, s32, void *);
extern void func_020f4860(void *);
#pragma push
#pragma optimization_level 4
#pragma opt_scheduling off
