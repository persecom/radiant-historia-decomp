#ifndef HEAP_HEADER_H
#define HEAP_HEADER_H
#include "common.h"

/* Common heap header: hierarchy link, child heaps, usable bounds, and options. */
typedef struct HeapHeader {
    u32 signature;
    u8 hierarchyLink[8];
    u8 childHeaps[12];
    void *start;
    void *end;
    union {
        u32 value;
        struct {
            u32 options : 8;
            u32 reserved : 24;
        } fields;
    } attributes;
} HeapHeader;

/* Expandable heaps keep separate free and used block lists after the common header. */
typedef struct ExpHeapHeader {
    HeapHeader common;
    void *freeHead;
    void *freeTail;
    void *usedHead;
    void *usedTail;
    u16 groupId;
    u16 allocationMode;
} ExpHeapHeader;

/* Frame heaps save their allocation bounds in a stack of tagged states. */
enum FrameHeapStateLayout {
    FRAME_HEAP_HEAD = 0x24, FRAME_HEAP_TAIL = 0x28,
    FRAME_HEAP_SAVED_STATE = 0x2c,
    FRAME_HEAP_STATE_TAG_WORD = 0, FRAME_HEAP_STATE_HEAD_WORD = 1,
    FRAME_HEAP_STATE_TAIL_WORD = 2, FRAME_HEAP_STATE_NEXT_WORD = 3
};

/* Unit heaps pop fixed-size blocks from a singly linked free list. */
enum UnitHeapLayout {
    UNIT_HEAP_OPTIONS = 0x20, UNIT_HEAP_FREE_LIST = 0x24,
    UNIT_HEAP_BLOCK_BYTES = 0x28, UNIT_HEAP_CLEAR_ALLOCATIONS = 1
};

enum {
    HEAP_HIERARCHY_LINK_OFFSET = 4,
    EXP_HEAP_SIGNATURE = 0x45585048,
    EXP_HEAP_HEADER_SIZE = 0x38
};
#endif
