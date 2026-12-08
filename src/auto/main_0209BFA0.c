/* 13 functions from 0x0209B328 to 0x0209C2AC (main), found by ds-decomp. */
#include "common.h"
typedef struct { u16 unk[10]; } Unk20;
typedef struct { s16 data[1080]; } Unk870;
extern const Unk20 data_0214209c;
extern const Unk20 data_021420c4;
extern const Unk20 data_021420d8;
extern const Unk870 data_02142344;
extern void func_021167f0(void *, void *);
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern u32 data_02155c3c;
extern u8 *data_02160120;
extern void *func_0210c594(u32, u32);
extern void func_021167ac(void *, s32);
extern void func_0209b194(s32);
extern void func_0210d27c(s32);
extern u8 *func_0209ac14(void);
extern void *func_0209c14c(u16);
extern void func_0209acdc(void *, s32);

extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern u16 func_0209ac28(void *, u16);
extern void func_0210d448(void);
#pragma opt_propagation off

#pragma opt_propagation on

extern u8 *func_0209ac14(void);
extern void *func_020bd490(s32, u8);
extern s32 func_02065884(void *, u16);
extern s32 func_02065958(void *, u16);
extern void func_0209ca18(void *, void *, s32, s32, s16, s32);
extern void *func_0209c14c(u16);
extern void func_0210d27c(s32);
extern void func_0209c94c(void *, void *);

s32 func_0201fd28(s32,s32);
void func_021099f8(void *);

extern const Unk20 data_021420b0;

#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma optimization_level 4
#pragma opt_strength_reduction off
void func_0209bfa0(s32 val,s32 x,s32 y,s32 arg3,u8 flag) {
Unk20 buf=data_021420d8;
*(volatile u32 *)0x40004a4=0x1f0080;
if(flag==0) func_020a3bbc(0x19); else func_020a3bbc(0x1b);
{
s32 dx = x-14;
s32 zero = 0;
buf.unk[2]=zero;
buf.unk[3]=7;
buf.unk[4]=8;
buf.unk[7]=arg3;
buf.unk[5]=dx;
buf.unk[8]=7;
buf.unk[9]=8;
buf.unk[6]=y;
buf.unk[1]=(s16)((val/10)%10)*7;
}
func_021098ac(&buf);
buf.unk[5]=x-7; buf.unk[6]=y; buf.unk[1]=(s16)(val%10)*7;
func_021098ac(&buf); func_021098ac(&buf);
}
#pragma pop
/* Allocate an empty list for battle results entries. */
void *func_0209c0d0(void) {
    void *entryList = func_0210c594(BATTLE_RESULTS_LIST_BYTES, data_02155c3c);
    func_021167ac(entryList, BATTLE_RESULTS_ENTRY_LINK);
    return entryList;
}

void func_0209c0fc(void **list) {
    /* Free all owned list entries, then the intrusive list header. */
    void *entry;
    while ((entry = *list) != NULL) {
        linked_list_remove(list, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
    if (list != NULL) {
        func_0210c5dc(list);
    }
}

void *func_0209c14c(u16 entryId) {
    /* Find a battle results entry by its ID in the active screen's list. */
    u8 *entry;
    if (data_02160120 == NULL) {
        return NULL;
    }
    entry = **(u8 ***)(data_02160120 + BATTLE_RESULTS_ENTRY_LIST);
    while (entry != NULL) {
        if (*(u16 *)(entry + BATTLE_RESULTS_ENTRY_ID) == entryId) {
            return entry;
        }
        entry = *(u8 **)(entry + BATTLE_RESULTS_ENTRY_NEXT);
    }
    return NULL;
}

void func_0209c198(void) {
    /* Expand packed halfword definitions into allocated list entries with full alpha. */
    Unk870 definitions = data_02142344;
    u8 *screenState = data_02160120;
    void *entryList;
    u16 entryIndex;

    if (screenState == NULL) {
        return;
    }

    entryList = *(void **)(screenState + 0x704);
    for (entryIndex = 0; entryIndex < 0x5d; entryIndex++) {
        u16 definitionOffset = entryIndex * 12;
        u8 *entry = (u8 *)func_0210c594(0x2c, data_02155c3c);
        *(s16 *)(entry + 0x06) = definitions.data[definitionOffset + 0];
        *(s16 *)(entry + 0x08) = definitions.data[definitionOffset + 1];
        *(s16 *)(entry + 0x0a) = definitions.data[definitionOffset + 2];
        *(s16 *)(entry + 0x0c) = definitions.data[definitionOffset + 3];
        *(s32 *)(entry + 0x10) = definitions.data[definitionOffset + 4];
        *(s32 *)(entry + 0x14) = definitions.data[definitionOffset + 5];
        *(s32 *)(entry + 0x18) = definitions.data[definitionOffset + 6];
        *(s16 *)(entry + 0x1c) = definitions.data[definitionOffset + 7];
        *(s16 *)(entry + 0x1e) = definitions.data[definitionOffset + 8];
        *(s16 *)(entry + 0x04) = definitions.data[definitionOffset + 9];
        *(s16 *)(entry + 0x00) = definitions.data[definitionOffset + 10];
        *(s16 *)(entry + 0x02) = definitions.data[definitionOffset + 11];
        entry[0x20] = 0x1f;
        func_021167f0(entryList, entry);
    }
}

