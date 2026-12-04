#ifndef SCAN_02015_H
#define SCAN_02015_H
#include "common.h"

/* Parsed scanf conversion specifier (MSL-style). */
typedef struct ScanSpec_02015 {
    u8 suppress;   /* '*' assignment suppression */
    u8 hasWidth;
    u8 length;     /* h/hh/l/ll/L/j/z/t encoded */
    u8 conversion; /* d/i/o/u/x/... or 255 if invalid */
    s32 width;
    u8 set[32];    /* scanset bitmap for %[ / %s */
} ScanSpec_02015;

/* Reader callbacks share get, unget, and end-of-input actions. */
enum RuntimeScanInputAction {
    RUNTIME_SCAN_GET = 0, RUNTIME_SCAN_UNGET = 1, RUNTIME_SCAN_AT_END = 2,
    RUNTIME_SCAN_EOF = -1
};

/* data_0213eb14 ctype bit: decimal digit */
#define CTYPE_DIGIT 8

#endif

