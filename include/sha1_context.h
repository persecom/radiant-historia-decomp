#ifndef SHA1_CONTEXT_H
#define SHA1_CONTEXT_H
/* Word indices preserve the SDK's five state words, block buffer, and counters. */
enum Sha1ContextConstants {
    SHA1_BUFFERED_BYTES_WORD = 21,
    SHA1_BLOCK_COUNT_LOW_WORD = 22,
    SHA1_BLOCK_COUNT_HIGH_WORD = 23,
    SHA1_BLOCK_BYTES = 0x40,
    SHA1_LENGTH_OFFSET = 0x38,
    SHA1_DIGEST_BYTES = 0x14,
    SHA1_CONTEXT_BYTES = 0x60
};
#endif
