#ifndef CRI_KEY_HASH_H
#define CRI_KEY_HASH_H

/* Prime-table recurrence used to derive three ADX encryption key values. */
#define CRI_KEY_HASH_TABLE_SIZE 1024
#define CRI_KEY_HASH_SIGNED_BYTE_BIAS 128
#define CRI_KEY_HASH_SEED_INITIAL 0x4a1d
#define CRI_KEY_HASH_MULTIPLIER_INITIAL 0x53ff
#define CRI_KEY_HASH_INCREMENT_INITIAL 0x5dc1

/* Byte offset of the ADXB key-state acquisition count. */
#define ADXB_KEY_STATE_ACQUIRE_COUNT 12

/* ADXB decoder pool and caller-supplied output buffer configuration. */
enum AdxbDecoderLayout {
    ADXB_DECODER_COUNT = 4, ADXB_DECODER_SIZE = 0xf4,
    ADXB_CORE_DECODER = 8, ADXB_OUTPUT_CONFIG_38 = 0x38,
    ADXB_OUTPUT_BUFFER = 0x3c, ADXB_OUTPUT_CAPACITY = 0x40,
    ADXB_OUTPUT_CONFIG_44 = 0x44,
    ADXB_QUERY_OUTPUT_CALLBACK = 0x78, ADXB_QUERY_OUTPUT_CONTEXT = 0x7c,
    ADXB_COMMIT_OUTPUT_CALLBACK = 0x80, ADXB_COMMIT_OUTPUT_CONTEXT = 0x84
};
/* Shared audio key state byte offset and built-in key string length. */
#define CRI_AUDIO_KEY_ACQUIRE_COUNT_OFFSET 4
#define CRI_DEFAULT_KEY_LENGTH 6
#endif
