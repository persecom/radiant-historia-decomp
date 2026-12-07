#ifndef ADX_HEADER_H
#define ADX_HEADER_H

/* Default decoder work-buffer configuration: capacities precede buffer addresses. */
enum AdxDefaultWorkConfigWord {
    ADX_DEFAULT_WORK_BYTES = 0,
    ADX_DEFAULT_SECONDARY_WORK_BYTES = 1,
    ADX_DEFAULT_WORK_BUFFER = 2,
    ADX_DEFAULT_SECONDARY_WORK_BUFFER = 3
};

/* Shared decoder state stores its initialization reference count in the first word. */
enum { AUDIO_DECODER_REFERENCE_COUNT = 0 };

/* RNA playback pool entries have a signed allocation flag and a 0xac-byte stride. */
typedef struct RnaPlaybackSlot {
    s8 inUse;
    u8 unk_01[0xab];
} RnaPlaybackSlot;
enum { RNA_PLAYBACK_SLOT_COUNT = 4 };

/* Fixed-size ADXT pool slot; a set in-use byte marks allocated players. */
typedef struct AdxtPlayerSlot {
    s8 inUse;
    u8 unk_01[0xc3];
} AdxtPlayerSlot;

/* RNA error reporting retains up to 255 message bytes in its shared buffer. */
enum {
    RNA_ERROR_MESSAGE_COPY_BYTES = 0xff,
    RNA_ERROR_MESSAGE_BUFFER_BYTES = 0x100,
    RNA_ERROR_CALLBACK_CONTEXT_WORD = 0,
    RNA_ERROR_CALLBACK_FUNCTION_WORD = 1
};

/* ADXT filename playback retains a copy and passes the requested range to its reader. */
enum AdxtFilenamePlaybackLayout {
    ADXT_FILENAME_READER = 0x94, ADXT_FILENAME_BUFFER = 0xac,
    ADXT_ACTIVE_FILENAME = 0xb0, ADXT_FILENAME_BUFFER_BYTES = 0x100
};
/* Seamless playback reuses the owned stream and expresses reader length in sectors. */
enum AdxtSeamlessPlaybackConstants {
    ADXT_SOURCE_SEAMLESS = 4, ADXT_READER_SECTORS = 0x3e
};
/* ADX loop metadata is big endian; version 4 inserts twelve bytes before it. */
/* Four-byte copies preserve the two halfwords in each decoded loop field. */
typedef struct AdxLoopFieldPair { u16 low, high; } AdxLoopFieldPair;
/* Opaque eight-byte key retained for subsequent stream-header decoding. */
typedef struct AdxSavedKey { u8 bytes[8]; } AdxSavedKey;
enum AdxStreamHeaderConstants {
    ADX_STREAM_READER_OFFSET = 0x1b0,
    ADX_STREAM_INFO_OFFSET = 0x1e8,
    ADX_STREAM_SAVED_KEY_OFFSET = 0xa24,
    ADX_HEADER_PREFIX_BYTES = 4,
    ADX_HEADER_BUFFER_BYTES = 512
};
enum AdxHeaderConstants {
    ADX_HEADER_MAGIC = 0x8000,
    /* Version/revision bytes require at least 16 bytes after the header prefix. */
    ADX_VERSION_HEADER_BYTES = 0x14, ADX_VERSION_MIN_DATA_OFFSET = 0x10,
    ADX_HEADER_VERSION_OFFSET = 0x12, ADX_HEADER_REVISION_OFFSET = 0x13,
    ADX_CUTOFF_HEADER_BYTES = 0x12,
    ADX_CUTOFF_MIN_DATA_OFFSET = 0xe,
    ADX_CUTOFF_HALFWORD_INDEX = 8,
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
    /* Native-endian base header fields; version and flags follow the loop storage. */
    ADX_DECODED_SAMPLE_RATE = 4, ADX_DECODED_SAMPLE_COUNT = 8,
    ADX_DECODED_HIGH_PASS_CUTOFF = 12,
    ADX_DECODED_VERSION = 0x3c, ADX_DECODED_FLAGS = 0x3d,
    ADX_DECODED_LOOP_COUNT = 14, ADX_DECODED_LOOPS = 16,
    ADX_LOOP_RECORD_BYTES = 20,
    ADX_DECODED_CHANNEL_COUNT = 3, ADX_DECODED_CHANNEL_RECORDS = 36,
          ADX_CHANNEL_RECORD_BYTES = 12,
    /* Positive signed presence fields enable the following channel value. */
    ADX_CHANNEL_HALFWORD_PRESENT = 0, ADX_CHANNEL_HALFWORD_VALUE = 2,
    ADX_CHANNEL_BYTE_PAIR_0 = 4, ADX_CHANNEL_BYTE_PAIR_1 = 6,
    ADX_CHANNEL_BYTE_PAIR_2 = 8, ADX_CHANNEL_BYTE_PAIR_3 = 10,
    ADX_ERROR_BAD_MAGIC = -4,
    ADX_ERROR_TRUNCATED = -1, ADX_ERROR_FORMAT = -2
};
/* ADXT service passes select all groups, group 5, or groups 6 and 7. */
enum AdxtServiceMode {
    ADXT_SERVICE_AUTO = -1, ADXT_SERVICE_NONE = 0,
    ADXT_SERVICE_ALL = 1, ADXT_SERVICE_GROUP_5 = 2,
    ADXT_SERVICE_GROUPS_6_7 = 3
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
/* Derived MPEG frame information used by subband decoding. */
enum AudioFrameInfoLayout {
    AUDIO_FRAME_PRECONFIGURED = 0, AUDIO_FRAME_CHANNELS = 4,
    AUDIO_FRAME_SAMPLE_RATE = 8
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
/* Decoder work areas are cleared independently when a new stream is attached. */
enum AudioDecoderWorkConstants {
    AUDIO_DECODER_READER = 0x1b0,
    AUDIO_DECODER_FRAME_INFO = 0x1e8,
    AUDIO_MPEG_HEADER_BITS = 20,
    AUDIO_DECODER_WORKSPACE = 0x1b4,
    AUDIO_DECODER_HEADER_READY = 0x1a9,
    AUDIO_DECODER_BUFFERED_COUNT = 0x1ac,
    AUDIO_DECODER_HEADER = 0x1b8,
    AUDIO_DECODER_HEADER_BYTES = 0x30,
    AUDIO_DECODER_INFO_BYTES = 0x3c,
    AUDIO_DECODER_TABLE_0 = 0x224,
    AUDIO_DECODER_TABLE_1 = 0x324,
    AUDIO_DECODER_TABLE_BYTES = 0x100,
    AUDIO_DECODER_HISTORY_0 = 0x424,
    AUDIO_DECODER_HISTORY_1 = 0x724,
    AUDIO_DECODER_HISTORY_BYTES = 0x300,
    AUDIO_DECODER_OUTPUT_BYTES = 0x180,
    AUDIO_DECODER_WORKSPACE_BYTES = 0x81c,
    AUDIO_DECODER_BYTES = 0xa2c,
    AUDIO_DECODER_CONFIG_1A4 = 0x1a4,
    AUDIO_DECODER_ACTIVE = 0x1a8,
    AUDIO_DECODER_SAMPLE_BITS = 0x1ab,
    AUDIO_DECODER_DEFAULT_SAMPLE_BITS = 16
};
/* Stream method at 0x24 reports available bytes for the selected channel. */
typedef struct AudioBitReaderStreamVtable {
    u8 reserved[0x24];
    s32 (*availableBytes)(void *, s32);
} AudioBitReaderStreamVtable;
/* Word layout of the buffered, big-endian audio bit reader. */
enum AudioBitReaderLayout {
    AUDIO_BIT_READER_WORK_BYTES = 0x34, AUDIO_BIT_READER_BYTES = 0x2c,
    AUDIO_BIT_READER_ACTIVE = 0, AUDIO_BIT_READER_STREAM = 1,
    AUDIO_BIT_READER_BITS = 2, AUDIO_BIT_READER_BIT_COUNT = 3,
    AUDIO_BIT_READER_POSITION = 4, AUDIO_BIT_READER_CAPACITY = 5,
    AUDIO_BIT_READER_REFILL_BYTES = 6, AUDIO_BIT_READER_SPAN = 7,
    AUDIO_BIT_READER_SPAN_LENGTH = 8, AUDIO_BIT_READER_BYTES_LEFT = 9,
    AUDIO_BIT_READER_CURSOR = 10
};
/* Output pan is stored per channel; mono samples can be routed to a stereo pair. */
enum AdxOutputPanLayout {
    ADX_OUTPUT_CHANNEL_COUNT = 2,
    ADX_OUTPUT_SOURCE_CHANNEL_COUNT = 3,
    ADX_OUTPUT_STEREO_ROUTING = 4,
    ADX_OUTPUT_CHANNEL_PAN = 0x1a,
    ADX_OUTPUT_VOICES = 0x20,
    ADX_OUTPUT_RNA = 0x34,
    ADX_VOICE_PAN = 0x20,
    ADX_HARDWARE_PAN_CENTER = 0x40,
    ADX_HARDWARE_PAN_MAX = 0x7f,
    ADX_OUTPUT_PAN_LEFT = -15,
    ADX_OUTPUT_PAN_RIGHT = 15,
    ADX_OUTPUT_MONO_CHANNELS = 1,
    ADX_OUTPUT_STEREO_CHANNELS = 2
};
/* ADXT applies the requested output volume with an optional decoder volume offset. */
enum AdxtOutputVolumeLayout {
    ADXT_VOLUME_DECODER = 4, ADXT_VOLUME_OUTPUT_HANDLE = 0xc,
    ADXT_REQUESTED_VOLUME = 0x40, ADXT_USE_DECODER_VOLUME = 0xa9
};
/* Requested output pan is retained separately for the two ADXT channels. */
enum AdxtRequestedPanLayout {
    ADXT_PAN_DECODER = 4, ADXT_REQUESTED_PAN_0 = 0x42, ADXT_REQUESTED_PAN_1 = 0x44
};
/* ADX output keeps its clamped attenuation before the embedded hardware stream. */
enum AdxOutputVolumeLayout {
    ADX_OUTPUT_VOLUME = 0x18,
    ADX_OUTPUT_VOLUME_MIN = -999,
    ADX_OUTPUT_VOLUME_MAX = 0
};
/* RNA channel attenuation is retained in each voice and applied through its embedded stream. */
enum RnaChannelAttenuationLayout {
    RNA_OUTPUT_VOICES = 0x20, RNA_OUTPUT_SOUND_STREAM = 0x34,
    RNA_VOICE_ATTENUATION = 0x22
};
/* Per-voice playback position is reset along with the measured output level. */
enum AdxVoicePlaybackLayout {
    ADX_VOICE_PLAYBACK_POSITION = 0x14
};
#endif
