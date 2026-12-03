#ifndef ADX_HEADER_H
#define ADX_HEADER_H
/* ADX loop metadata is big endian; version 4 inserts twelve bytes before it. */
enum AdxHeaderConstants {
    ADX_HEADER_MAGIC = 0x8000,
    ADX_HEADER_VERSION_4 = 4,
    ADX_VERSION_4_EXTENSION_BYTES = 0xc,
    ADX_LOOP_METADATA_OFFSET = 0x14,
    ADX_LOOP_START_SAMPLE = 8, ADX_LOOP_START_BYTE = 0xc,
    ADX_LOOP_END_SAMPLE = 0x10, ADX_LOOP_END_BYTE = 0x14,
    ADX_ERROR_TRUNCATED = -1, ADX_ERROR_FORMAT = -2
};
#endif
