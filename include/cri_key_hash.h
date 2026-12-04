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

#endif
