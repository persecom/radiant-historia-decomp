#ifndef RUNTIME_FORMAT_H
#define RUNTIME_FORMAT_H
#include "common.h"
/* Packed printf conversion descriptor; unknown bytes retain their original names. */
typedef struct {
    u8 padding, sign, unk2, alternate, unk4, conversion;
    u16 unk6;
    s32 width, precision;
} FormatSpec;
enum FormatPadding { FORMAT_PAD_LEFT = 0, FORMAT_PAD_SPACES = 1, FORMAT_PAD_ZEROES = 2 };
enum FormatSign { FORMAT_SIGN_NEGATIVE_ONLY = 0, FORMAT_SIGN_ALWAYS = 1, FORMAT_SIGN_SPACE = 2 };
enum { FORMAT_INTEGER_BUFFER_LIMIT = 509 };
#endif
