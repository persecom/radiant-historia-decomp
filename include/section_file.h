#ifndef SECTION_FILE_H
#define SECTION_FILE_H
#include "common.h"

/* Optional lookup index stores bracketed section names and their 16-bit hashes. */
typedef struct { char *name; u16 hash; u16 pad; } SectionEntry;
enum SectionFileLayout {
    SECTION_FILE_STOP_REQUESTED = 4,
    SECTION_FILE_REACHED_END = 8,
    SECTION_FILE_LINE_CALLBACK = 0xc,
    SECTION_FILE_INDEX_COUNT = 0x14,
    SECTION_FILE_INDEX = 0x18,
    SECTION_FILE_NAME_CAPACITY = 64,
    SECTION_TEXT_CURSOR = 8,
    SECTION_INDEX_ENTRY_SIZE = 8
};
#endif
