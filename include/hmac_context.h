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
/* Raw descriptor word indices used by wrappers that store callback addresses as u32. */
enum HmacDescriptorWord {
    HMAC_DESCRIPTOR_WORDS = 7, HMAC_DESCRIPTOR_CONTEXT = 2,
    HMAC_DESCRIPTOR_DIGEST = 3, HMAC_DESCRIPTOR_INIT = 4,
    HMAC_DESCRIPTOR_UPDATE = 5, HMAC_DESCRIPTOR_FINISH = 6
};
enum HmacConstants {
    HMAC_MAX_BLOCK_BYTES = 64,
    HMAC_INNER_PAD_BYTE = 0x36,
    HMAC_OUTER_PAD_BYTE = 0x5c
};
#endif
