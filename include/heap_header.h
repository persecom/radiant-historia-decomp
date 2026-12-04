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

enum { HEAP_HIERARCHY_LINK_OFFSET = 4 };
#endif
