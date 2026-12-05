#ifndef ADX_PLAYER_H
#define ADX_PLAYER_H

/* Decoder service selects the built-in ADX path or the external format backend. */
enum { ADX_STREAM_FORMAT = 0x98, ADX_STREAM_FORMAT_ADPCM = 0, ADX_STREAM_FORMAT_EXTERNAL = 10 };
#include "common.h"

/* CRISS player slots occupy fixed records; handles store their slot pointer at +4. */
enum CriSsPlayerSlotLayout {
    CRISS_PLAYER_SLOT_COUNT = 4,
    CRISS_PLAYER_SLOT_BYTES = 0x68,
    CRISS_PLAYER_SLOT_DECODER = 4,
    CRISS_PLAYER_HANDLE_SLOT = 4
};

/* ADX player creation accepts allocator callbacks or caller-owned work memory. */
typedef struct AdxPlayerAllocator {
    void *(*alloc)(u32);
    void (*free)(void *);
} AdxPlayerAllocator;
typedef struct AdxPlayerCreateArgs {
    AdxPlayerAllocator *allocator;
    void *workMemory;
    u32 channels;
    u32 unk_0c;
    u32 unk_10;
} AdxPlayerCreateArgs;
typedef struct AdxPlayerSlot {
    void *decoder;
    void *workMemory;
    u32 handle;
    struct AdxPlayerSlot *self;
    AdxPlayerAllocator allocator;
    u32 unk_18;
    u32 unk_1c;
} AdxPlayerSlot;
typedef struct AdxDecoderCreateConfig {
    u32 unk_00;
    u32 channels;
    u32 bufferSize;
    u32 unk_0c;
    u32 unk_10;
    u8 unk_14;
    u8 padding[3];
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
} AdxDecoderCreateConfig;
/* ADX streaming decoder offsets; buffer positions and lengths count PCM samples. */
enum AdxStreamLayout {
    ADX_STREAM_STATE = 4,
    ADX_STREAM_JOB = 8,
    ADX_STREAM_AVAILABLE_SAMPLES = 0x6c,
    ADX_STREAM_ACQUIRE_CALLBACK = 0x78,
    ADX_STREAM_ACQUIRE_CONTEXT = 0x7c,
    ADX_STREAM_PUBLISH_CALLBACK = 0x80,
    ADX_STREAM_PUBLISH_CONTEXT = 0x84,
    ADX_STREAM_BUFFER_SAMPLES = 0x40,
    ADX_STREAM_CHANNEL_STRIDE = 0x44,
    ADX_STREAM_CHANNELS = 0x50,
    ADX_STREAM_BLOCK_BYTES = 0x54,
    ADX_STREAM_BLOCK_SAMPLES = 0x58,
    ADX_STREAM_PCM_BUFFER = 0x5c,
    ADX_STREAM_WRITE_POSITION = 0x68,
    ADX_STREAM_REMAINING_SAMPLES = 0x70,
    ADX_STREAM_DECODED_SAMPLES = 0x90,
    ADX_STREAM_DECODED_BYTES = 0x94,
    /* Progress notifications retain the previous byte counter across updates. */
    ADX_STREAM_PROGRESS_PREVIOUS_BYTES = 0xe4,
    ADX_STREAM_PROGRESS_CALLBACK = 0xec,
    ADX_STREAM_PROGRESS_CONTEXT = 0xf0,
    ADX_STREAM_UNK_0E = 0x0e,
    ADX_STREAM_STEREO = 2
};
/* The stream acquires a buffer, decodes it, then publishes the completed block. */
enum AdxStreamDecodeState {
    ADX_STREAM_WAITING_FOR_JOB = 1,
    ADX_STREAM_DECODING = 2,
    ADX_STREAM_BLOCK_READY = 3
};
/* CRISS fade times are rounded to player ticks using raw IEEE-754 helper arguments. */
#define CRISS_FADE_ROUND_BIAS_BITS 0x4184cccdu
#define CRISS_FADE_TICK_MILLISECONDS_BITS 0x4185999au
enum CriSsFadeErrorIndex {
    CRISS_FADE_FUNCTION_NAME = 0, CRISS_FADE_NOT_INITIALIZED = 1,
    CRISS_STOP_FUNCTION_NAME = 2,
    CRISS_FADE_NULL_HANDLE = 5, CRISS_PAUSE_FUNCTION_NAME = 6,
    CRISS_GET_STATUS_FUNCTION_NAME = 11,
    CRISS_PLAY_NULL_ARGUMENT = 4, CRISS_PLAY_FUNCTION_NAME = 10
};
/* ACSSVR owns four ACSSND objects, each constructed in 0xe4 caller-owned bytes. */
enum AcsSoundServerConstant {
    ACS_SOUND_SERVER_SLOTS = 4,
    ACS_SOUND_OBJECT_BYTES = 0xe4
};
/* ACSSVR initialization is reference counted and constructs VHL in embedded work memory. */
enum AcsSoundServerLayout {
    ACS_SERVER_VHL = 0x10,
    ACS_SERVER_VHL_WORK = 0x14,
    ACS_SERVER_VHL_WORK_BYTES = 0x60,
    ACS_SERVER_REFERENCES = 0x74,
    ACS_SERVER_INITIALIZING = 0x78,
    ACS_SERVER_MAIN_TASK_SLOT = 0x7c,
    ACS_SERVER_EXEC_TASK_GROUP = 2,
    ACS_SERVER_EXEC_TASK_SLOT = 4
};
/* Output commits advance both the current buffer position and total sample count. */
enum AdxbOutputProgressLayout {
    ADXB_OUTPUT_COMMITTED_SAMPLES = 0x88,
    ADXB_OUTPUT_BUFFER_POSITION = 0x8c
};

/* Optional AINF metadata copied from the stream header; absent pan values use -128. */
/* Decode-job history and evolving encryption state retained between blocks. */
enum AdxbSavedDecodeStateLayout {
    ADXB_SAVED_KEY = 0xa6, ADXB_SAVED_KEY_MULTIPLIER = 0xa8,
    ADXB_SAVED_KEY_INCREMENT = 0xaa,
    ADXB_SAVED_HISTORY_RECENT = 0xb0, ADXB_SAVED_HISTORY_OLDER = 0xb4,
    ADXB_SAVED_HISTORY_LEFT = ADXB_SAVED_HISTORY_RECENT,
    ADXB_SAVED_HISTORY_RIGHT = ADXB_SAVED_HISTORY_OLDER
};

enum AdxbInfoLayout {
    ADXB_INFO_VALUE = 0xc4, ADXB_INFO_BYTES = 0xc8,
    ADXB_INFO_FIELD_18 = 0xd8, ADXB_INFO_FIELD_1C = 0xda,
    ADXB_INFO_FIELD_1E = 0xdc, ADXB_INFO_UNSET = -128
};
#endif
