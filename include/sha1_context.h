#ifndef SHA1_CONTEXT_H
#define SHA1_CONTEXT_H
/* Word indices preserve the SDK's five state words, block buffer, and counters. */
enum Sha1ContextConstants {
    SHA1_ZEROED_WORD_6_OFFSET = 0x2c,
    SHA1_ZEROED_WORD_14_OFFSET = 0x4c,
    SHA1_BUFFERED_BYTES_WORD = 21,
    SHA1_BLOCK_COUNT_LOW_WORD = 22,
    SHA1_BLOCK_COUNT_HIGH_WORD = 23,
    SHA1_BLOCK_BYTES = 0x40,
    SHA1_LENGTH_OFFSET = 0x38,
    SHA1_DIGEST_BYTES = 0x14,
    SHA1_CONTEXT_BYTES = 0x60
};
/* SHA-1 chaining state, partial input block, and completed-block counters. */
typedef struct Sha1Context {
    u32 state[5];
    u8 block[SHA1_BLOCK_BYTES];
    u32 bufferedBytes;
    u32 blockCountLow;
    u32 blockCountHigh;
} Sha1Context;
#endif
