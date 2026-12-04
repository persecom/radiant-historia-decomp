#ifndef HMAC_CONTEXT_H
#define HMAC_CONTEXT_H
#include "common.h"
/* Hash callbacks and scratch storage shared by the inner and outer HMAC passes. */
typedef struct HmacContext {
    u32 digestSize, blockSize;
    void *ctx, *digest;
    void (*init)(void *);
    void (*update)(void *, const void *, u32);
    void (*finish)(void *, void *);
} HmacContext;
enum HmacConstants {
    HMAC_MAX_BLOCK_BYTES = 64,
    HMAC_INNER_PAD_BYTE = 0x36,
    HMAC_OUTER_PAD_BYTE = 0x5c
};
#endif
