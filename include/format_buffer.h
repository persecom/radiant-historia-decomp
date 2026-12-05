#ifndef FORMAT_BUFFER_H
#define FORMAT_BUFFER_H
#include "common.h"
/* Bounded printf output state; the leading word is reserved by the wrapper. */
typedef struct BoundedFormatState {
    u32 reserved;
    u8 *buffer;
    u32 capacity;
    u32 written;
} BoundedFormatState;
/* State passed directly to the bounded formatting output callback. */
typedef struct FormatBufferWriter {
    u8 *buffer;
    u32 capacity;
    u32 written;
} FormatBufferWriter;
#endif
