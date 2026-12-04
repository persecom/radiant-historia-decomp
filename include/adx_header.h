#ifndef ADX_HEADER_H
#define ADX_HEADER_H
/* ADX loop metadata is big endian; version 4 inserts twelve bytes before it. */
/* Four-byte copies preserve the two halfwords in each decoded loop field. */
typedef struct AdxLoopFieldPair { u16 low, high; } AdxLoopFieldPair;
enum AdxStreamHeaderConstants {
    ADX_STREAM_READER_OFFSET = 0x1b0,
    ADX_STREAM_INFO_OFFSET = 0x1e8,
    ADX_STREAM_SAVED_KEY_OFFSET = 0xa24,
    ADX_HEADER_PREFIX_BYTES = 4,
    ADX_HEADER_BUFFER_BYTES = 512
};
enum AdxHeaderConstants {
    ADX_HEADER_MAGIC = 0x8000,
    ADX_BASE_HEADER_BYTES = 16,
    ADX_BLOCK_SCALE_BYTES = 2,
    ADX_HEADER_VERSION_4 = 4,
    /* Version 4 stores two predictor-history samples per channel, interleaved. */
    ADX_HISTORY_HEADER_BYTES = 32, ADX_HISTORY_MIN_DATA_OFFSET = 28,
    ADX_HISTORY_RECENT_LEFT = 24, ADX_HISTORY_OLDER_LEFT = 26,
    ADX_HISTORY_RECENT_RIGHT = 28, ADX_HISTORY_OLDER_RIGHT = 30,
    ADX_VERSION_4_EXTENSION_BYTES = 0xc,
    ADX_LOOP_METADATA_OFFSET = 0x14,
    ADX_LOOP_START_SAMPLE = 8, ADX_LOOP_START_BYTE = 0xc,
    ADX_LOOP_END_SAMPLE = 0x10, ADX_LOOP_END_BYTE = 0x14,
    ADX_AINF_MAGIC = 0x41494e46,
    ADX_AINF_PAYLOAD_BYTES = 16,
    ADX_AINF_FIELD_18 = 24, ADX_AINF_FIELD_1C = 28, ADX_AINF_FIELD_1E = 30,
    ADX_DECODED_VERSION = 0x3c,
    ADX_DECODED_LOOP_COUNT = 14, ADX_DECODED_LOOPS = 16,
    ADX_LOOP_RECORD_BYTES = 20,
    ADX_DECODED_CHANNEL_COUNT = 3, ADX_DECODED_CHANNEL_RECORDS = 36,
    ADX_CHANNEL_RECORD_BYTES = 12,
    ADX_ERROR_BAD_MAGIC = -4,
    ADX_ERROR_TRUNCATED = -1, ADX_ERROR_FORMAT = -2
};
/* ADXT lifecycle state uses word indices to preserve the original storage layout. */
enum AdxtLibraryConstants {
    ADXT_FILESYSTEM_SERVER_ID = 1,
    ADXT_MAIN_THREAD_SERVER_ID = 3,
    ADXT_INITIALIZATION_REFERENCES = 4,
    ADXT_PLAYER_POOL_BYTES = 784,
    ADXT_TIME_SERVER_GROUP = 2,
    ADXT_FILESYSTEM_SERVER_GROUP = 4,
    ADXT_MAIN_THREAD_SERVER_GROUP = 5
};
/* MPEG allocation tables contain one 0x180-byte record per subband. */
enum AudioBitAllocationConstants {
    AUDIO_ALLOCATION_CHANNELS = 4,
    AUDIO_ALLOCATION_SUBBAND_LIMIT = 0x10,
    AUDIO_ALLOCATION_JOINT_STEREO_BOUND = 0x14,
    AUDIO_ALLOCATION_TABLE = 0x18,
    AUDIO_ALLOCATION_RECORD_BYTES = 0x180,
    AUDIO_ALLOCATION_BIT_COUNT = 4
};
#endif
