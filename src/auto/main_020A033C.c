/* 7 functions from 0x020A033C to 0x020A1234 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s16 data[10]; } Unk14;
typedef struct { s16 data[18]; } Unk24;
extern const Unk14 data_02142c04, data_02142c2c;
extern const Unk24 data_02142d30;
extern s8 *data_021600b0;
void func_020a3bbc(s32);
void func_021098ac(void *);

extern void *data_02155c3c;
extern void *func_0210c594(s32, void *);
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
extern s16 *func_02116984(void *, u16);

extern void *func_021092d8(const char *);
extern s32 func_02109444(void *);
extern s32 func_0210cd20(void *, s32);
extern s32 func_0210cdfc(void *, s32);
extern u8 *data_02160200;
extern u8 *data_02160204;
extern const char data_021489f8[28];
extern const u8 data_02148a14[4];

    extern void *func_020a0dac(void);
    extern s32 func_020a0e5c(const char *);
    extern u32 func_020a1734(u32);
    extern s32 func_020123f0(const char *, const char *);
    extern void func_021093b0(u32);
    extern void func_02108ffc(void);
    extern void func_021167f0(void *, void *);
#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_pointer_aliasing off
#pragma opt_scheduling off
#pragma opt_strength_reduction off
void func_020a033c(s32 id)
{
    extern void *func_020a0dac(void);
    extern s32 func_020a0e5c(const char *);
    extern u32 func_020a1734(u32);
    extern s32 func_020123f0(const char *, const char *);
    extern void func_021093b0(u32);
    extern void func_02108ffc(void);
    extern void func_021167f0(void *, void *);
    s32 col = 0;
    register s32 matched;
    long row;
    void *fp;
    register s8 *g;
    const char *alt_kind;
    const char *kind;
    register s32 requirement;
    s16 entry_group;
    s16 alt_requirement;
    
    s32 entry_extra;
    s16 item_base;
                                                                     s32 volatile values[4];
        s16 special_slots[32];
        s16 item_req[5];
        s16 item_args[5];
        s32 unlocked[10];
        s16 links[4];
        s32 id_word;
        s32 id_bit;
        unsigned req_word;
        register unsigned req_bit;
        s32 alt_word;
        s32 alt_bit;
        s8 row_byte;
        volatile u8 group_byte;
    s8 base_arg;
    register s32 i;
    s32 entry_col;
    s32 entry_row;
    s16 entry_id;
    s32 slot;
    s16 special_count;
    

    matched = col;
    special_count = matched;
    slot = matched;
    row = matched - 2;
    g = data_021600b0;
    fp = func_021092d8(data_021489f8);

    if (fp == NULL) {
        return;
    }
    func_02109444(fp);
    { s32 j; for (j = col; j < 10; ++j) { unlocked[j] = 0; } }
    *(u16 *)(g + 0x1ec) = 1;
    *(u16 *)(g + 0x1ee) = 0;
    g[0x238] = 8;

next_record:
    i = 0;
    kind = (const char *)func_0210cd20(fp, i);
    if (func_020123f0(data_02148a14, kind) == 0) {
        goto finish_file;
    }
    entry_id = (s16)(u16)func_0210cdfc(fp, i);
    entry_col = (s16)func_0210cdfc(fp, i);
    entry_row = (s16)func_0210cdfc(fp, i);
    links[0] = (s16)func_0210cdfc(fp, i);
    links[1] = (s16)func_0210cdfc(fp, i);
    links[2] = (s16)func_0210cdfc(fp, i);
    requirement = (s16)(u16)func_0210cdfc(fp, i);
    entry_group = (s16)(u16)func_0210cdfc(fp, i);
    values[0] = (s16)(u16)func_0210cdfc(fp, i);
    alt_requirement = (s16)func_0210cdfc(fp, i);
    alt_kind = (const char *)func_0210cd20(fp, i);
    entry_extra = (s16)(u16)func_0210cdfc(fp, i);
    item_base = (s16)(u16)func_0210cdfc(fp, i);
    values[1] = (s16)(u16)func_0210cdfc(fp, i);
    {
        s32 zero = i;
        for (; i < 5; ++i) {
            item_req[i] = (s16)func_0210cdfc(fp, zero);
            item_args[i] = (s16)func_0210cdfc(fp, zero);
        }
    }
    id_bit = entry_id % 32;
    id_word = entry_id / 32;
    req_word = requirement / 32;
    req_bit = requirement % 32;
    alt_word = alt_requirement / 32;
    alt_bit = alt_requirement % 32;
    group_byte = (u8)entry_group;
    base_arg = (s8)values[1];
    row_byte = (s8)entry_row;

fill_slot:
    {
        s8 *entry = g + slot * 40;
        s8 *fields = entry + 0x200;
        *(s16 *)(fields + 0x4e) = 0;
        if ((int)entry_col == col && entry_row == row) {
            s16 *node = (s16 *)func_020a0dac();
            s8 *record = g + slot * 40;
            s32 type = func_020a0e5c(kind);
            record[0x23a] = (s8)type;
            if (func_020a1734((u8)type) == 1) {
                s8 *rf = record + 0x200;
                *(s16 *)(rf + 0x3c) = (s16)entry_col;
                record[0x23e] = row_byte;
                *(s16 *)(rf + 0x46) = (s16)entry_id;
                record[0x248] = (s8)group_byte;
                *(s16 *)(rf + 0x4a) = (s16)values[0];
                *(s16 *)(rf + 0x4c) = (s16)entry_extra;
                if (*(u32 *)(data_02160200 + 0x160) & 0x40) {
                    s32 j;
                    register s16 *flags = (s16 *)(entry + 0x24e);
                    for (j = 0; j < 3; ++j) {
                        s32 link = links[j];
                        *(s16 *)(entry + 0x240 + j * 2) = (s16)link;
                        if (link != -1) {
                            *flags |= (s16)(1 << j);
                            *flags |= (s16)(1 << (j + 3));
                        }
                    }
                    *(s16 *)(fields + 0x4e) |= 0x40;
                    unlocked[id_word] |= 1 << id_bit;
                    goto count_unlocked;
                }
                if (((u32 *)data_02160200)[req_word] & (1U << req_bit)) {
                    register s32 j;
                    s16 *flags = (s16 *)(entry + 0x24e);
                    unlocked[id_word] |= (short)1 << id_bit;
                    for (j = 0; j < 3; ++j) {
                        s32 link = links[j];
                        *(s16 *)((u32)entry + 0x240 + (unsigned short)j * 2) = (s16)link;
                        if (link != -1) {
                            *flags |= (s16)(1 << j);
                        }
                    }
                    *(s16 *)(fields + 0x4e) |= 0x40;
                    if (alt_requirement == -1) goto count_unlocked;
                    if (((u32 *)data_02160200)[alt_word] & (1U << alt_bit)) {
                        ++*(u8 *)(g + 0x1f2);
                    }
                    goto item_data;
count_unlocked:
                    ++*(u8 *)(g + 0x1f2);
                }
item_data:
                *(s16 *)(record + (unsigned)0x250) = (s16)item_base;
                record[0x25c] = base_arg;
                {
                    s32 j;
                    s32 count = 1;
                    s16 expected = 1;
                    for (j = 1; j < 6; ++j) {
                        int req;
                        *(s16 *)(entry + 0x250 + j * 2) = 0;
                        req = item_req[j - 1];
                        if (req == -1) {
                            continue;
                        }
                        if ((*(u32 *)(data_02160200 + 0x160) & 0x40) ||
                            (((u32 *)data_02160200)[req / 32] & (1U << (req % 32)))) {
                            *(s16 *)(entry + 0x250 + count * 2) = (s16)(item_base + j);
                            entry[0x25c + count] = (s8)item_args[j - 1];
                            count++;
                        }
                        expected += 1;
                    }
                    if (count == expected) {
                        *(s16 *)(fields + 0x4e) |= 0x80;
                    }
                }
                if (alt_requirement != -1 &&
                    (((u32 *)data_02160200)[alt_word] & (1U << alt_bit))) {
                    entry[0x23a] = (s8)func_020a0e5c((s32)alt_kind);
                }
                ++*(s16 *)(g + 0x1f0);
                if (*(u16 *)(data_02160204 + 0x148) == (s32)entry_id) {
                    *(s16 *)(g + 0x1ea) = (s16)entry_id;
                    *(s16 *)(g + 0x1ec) = (s16)entry_col;
                    *(s16 *)(g + 0x1ee) = (s16)entry_row;
                }
            } else {
                long j;
                s8 *rf = record + 0x200;
                *(s16 *)(rf + 0x3c) = (s16)entry_col;
                record[0x23e] = row_byte;
                *(s16 *)(rf + 0x46) = (s16)entry_id;
                record[0x248] = 1;
                *(s16 *)(rf + 0x4a) = 1;
                *(s16 *)(rf + 0x4c) = (s16)entry_extra;
                for (j = 0; j < 3; ++j) {
                    *(s16 *)(entry + 0x240 + j * 2) = links[j];
                }
                special_slots[special_count] = (s16)slot;
                special_count = (u8)(special_count + 1);
            }
            node[0] = (s16)entry_id;
            node[1] = (s16)slot;
            func_021167f0((void *)id, node);
            matched = 1;
        } else {
            s8 *empty = g + slot * 40;
            *(s16 *)(empty + 0x246) = -1;
            empty[0x23e] = (s8)*(s16 *)(empty + 0x246);
            *(s16 *)(empty + 0x23c) = empty[0x23e];
            empty[0x23a] = 0;
        }
    }
    ++row;
    if (row >= 3) {
        ++col;
        row = -2;
    }
    slot += 1;
    if (slot % 8 == 0) {
        func_02108ffc();
    }
    if (matched != 1) {
        goto fill_slot;
    }
    matched = 0;
    if (((s32 (*)(void *))(void (*)(void))func_02109444)(fp) != 0) {
        goto next_record;
    }

finish_file:
    func_021093b0(fp);
    func_02108ffc();
    {
        register s32 j;
        for (j = special_count - 1; j > -1; --j) {
            s8 *fields = g + (unsigned long)(s32)special_slots[j] * 40 + 0x200;
            s32 link;
            switch (fields[0x3a]) {
            case 10:
                link = *(s16 *)(fields + 0x40);
                if (unlocked[link / 32] & (1 << (link % 32))) {
                    *(s16 *)(fields + 0x4e) |= 0x49;
                    link = *(s16 *)(fields + 0x46);
                    unlocked[link / 32] |= 1 << (link % 32);
                }
                break;
            case 9:
            case 12:
            case 13:
                link = *(s16 *)(fields + 0x42);
                if (unlocked[link / 32] & (1 << (link % 32))) {
                    *(s16 *)(fields + 0x4e) |= 0x52;
                    link = *(s16 *)(fields + 0x46);
                    unlocked[link / 32] |= 1 << (link % 32);
                }
                break;
            case 11:
                link = *(s16 *)(fields + 0x44);
                if (unlocked[link / 32] & (1 << (link % 32))) {
                    *(s16 *)(fields + 0x4e) |= 0x64;
                    link = *(s16 *)(fields + 0x46);
                    unlocked[link / 32] |= 1 << (link % 32);
                }
                break;
            }
            if (j % 8 == 0) {
                func_02108ffc();
            }
        }
    }
    i = 0;
    func_02108ffc();
    *(s16 *)(g + 0x1f8) = 0;
    {
    s16 *node = func_02116984(data_021600b0 + 0x1d4, (u16)i);
    do {
        register s32 key = node[0];
        if (unlocked[key / 32] & (1 << (key % 32))) {
            s32 j;
            s8 *fields = g + node[1] * 40 + 0x200;
            s16 x = *(s16 *)(fields + 0x3c);
            if (*(s16 *)(g + 0x1f8) < x) {
                *(s16 *)(g + 0x1f8) = x;
            }
            for (j = 0; j < 3; ++j) {
                s8 *entry = g + node[1] * 40;
                s32 link = *(s16 *)(entry + 0x240 + j * 2);
                if (link != -1) {
                    *(s16 *)(entry + 0x24e) |= (s16)(1 << j);
                    if (unlocked[link / 32] & (1 << (link % 32))) {
                        *(s16 *)(g + node[1] * 40 + 0x24e) |= (s16)(1 << (j + 3));
                    }
                }
            }
        }
        ++i;
        if (i % 8 == 0) {
            func_02108ffc();
        }
        node = func_02116984(data_021600b0 + 0x1d4, (u16)i);
    } while (node != NULL);
    }
}
#pragma pop

