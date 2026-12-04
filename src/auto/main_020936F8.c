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

#pragma pop

void func_020f4f04(void *);
void *func_020935ec(void *, s32);

void *func_02092c1c(void);
void *func_02092c38(void);

extern void *func_020f4d40(void *);
extern void *func_020f4c2c(void *);
extern void *func_020f4ec4(void);
extern s32 func_020f50bc(void *,void *,void *);
extern void func_021167f0(void *,void *);

/* Create a display sprite and append it to the group identified by groupKey. */
void *func_020936f8(s32 spriteId, u16 groupKey, s32 x, s32 y, u8 drawMode, s32 groupFlags, u16 tag) {
    u8 *record;
    u8 *sprite = 0;
    record = func_02093624(spriteId);
    void *resource = func_020f4d40(*(void **)(record + 0x30));
    if (!resource) resource = func_020f4c2c(*(void **)(record + 0x30));
    if (data_02160110[0xcc] == 1) {
        *(s32 *)(record + 0x1c) = 1;
        data_02160110[0xcc] = 0;
    }
    sprite = func_020f4ec4();
    *(s32 *)(sprite + 8) = x;
    *(s32 *)(sprite + 0xc) = y;
    *(s32 *)(sprite + 0x48) = tag;
    if (drawMode > 4) drawMode = 0;
    *(u16 *)(sprite + 0x44) = drawMode;
    *(u16 *)(sprite + 0x40) = *(s32 *)(record + 8);
    *(u16 *)(sprite + 0x42) = *(s32 *)(record + 0xc);
    sprite[0x10] = record[0x34];
    if (!func_020f50bc(sprite, record + 0x1c, resource)) return 0;
    if (x > -64 && x < 256 && y > -32 && y < 192) func_020f5114(sprite, 1);
    else func_020f5114(sprite, 0);
    record = func_02093658(groupKey);
    if (record) {
        if (groupFlags == 2) *(u16 *)(record + 4) = record[6];
        record[0x14] |= groupFlags;
        record[6]++;
        func_021167f0(record + 0x20, sprite);
        return record;
    }
    if (!record) {
        record = func_02093278();
        *(u16 *)(record + 2) = spriteId;
        *(u16 *)(record) = groupKey;
        if (groupFlags == 2) {
            *(u16 *)(record + 0xc) = x;
            *(u16 *)(record + 0xe) = y;
        }
        record[0x14] |= groupFlags;
        record[6]++;
        func_021167f0(record + 0x20, sprite);
        func_021167f0(data_02160110 + 0x90, record);
        return record;
    }
    return 0;
}

