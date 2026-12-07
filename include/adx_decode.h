#ifndef ADX_DECODE_H
#define ADX_DECODE_H

/* ADX blocks contain a big-endian scale followed by 32 four-bit samples. */
#define ADX_BLOCK_BYTES 18
#define ADX_SAMPLES_PER_BLOCK 32
#define ADX_SCALE_MASK 0x1fff
#define ADX_END_MARKER 0x8000
#define ADX_PCM_MAX 0x7fff
#define ADX_PCM_MIN (-0x8000)

/* ADX predictor coefficients use twelve fractional bits. */
#define ADX_PREDICTOR_SCALE 4096.0f
#define ADX_TWO_PI 6.2831855f

/* Decoder format codes used by the ADXSJD streaming layer. */
#define ADX_FORMAT_ADPCM 0
#define ADX_FORMAT_WAVE 1
#define ADX_FORMAT_EXTERNAL 10
#define ADX_STREAM_STOPPED 3
#define ADX_HEADER_SIGNATURE 0x8001
#define ADX_WAVE_BITS_16 16

/* Streaming decoder buffers and cumulative input-byte/output-sample counts. */
typedef struct AdxStreamBuffers {
    u32 head;
    void *decoder;
    void *inputBuffer;
    void *outputBuffers[2];
    s32 inputChunk[2];
    s32 outputChunks[2][2];
    s32 unk_2c, inputBytes, decodedSamples, unk_38, unk_3c;
    s32 totalSamples, totalInputBytes;
    u32 pad[4];
    void (*callback)(void *, s32, s32, s32);
    void *user;
} AdxStreamBuffers;

/* Output channel buffers and pending silence/drain sample counts. */
typedef struct AdxOutputBufferState {
    s8 unk00[2]; s8 count; u8 unk03[9];
    void *objs[4]; u8 unk1c[0x8c];
    s32 unkA8; /* Samples of silence still to append. */
    s32 remaining; /* Samples still to discard from every output channel. */
} AdxOutputBufferState;

/* Four ADXSJD instances share this fixed pool; the buffer list starts with input. */
/* Byte offsets of callbacks bracketing the stream pool service pass. */
enum AdxStreamServiceLayout {
    ADX_STREAM_SERVICE_AFTER_CONTEXT = 0, ADX_STREAM_SERVICE_AFTER_CALLBACK = 4,
    ADX_STREAM_SERVICE_BEFORE_CONTEXT = 8, ADX_STREAM_SERVICE_BEFORE_CALLBACK = 12,
    ADX_STREAM_SLOT_ACTIVE = 1
};

enum AdxStreamInstanceLayout {
    ADX_STREAM_SLOT_COUNT = 4, ADX_STREAM_SLOT_BYTES = 0xb4,
    ADX_STREAM_DECODER = 4, ADX_STREAM_WORK = 8,
    ADX_STREAM_BUFFER_COUNT = 2, ADX_STREAM_BUFFERS = 12,
    ADX_STREAM_END_CALLBACK = 0x48, ADX_STREAM_END_CONTEXT = 0x4c,
    ADX_STREAM_EVENT_CALLBACK = 0x58, ADX_STREAM_EVENT_CONTEXT = 0x5c
};

enum AdxStreamBufferOffset {
    ADX_STREAM_INPUT_CHUNK = 0x14, ADX_STREAM_OUTPUT_CHUNKS = 0x1c,
    ADX_STREAM_BUFFERED_SAMPLES = 0x2c, ADX_STREAM_INPUT_BYTES = 0x30,
    ADX_STREAM_DECODED_SAMPLES = 0x34, ADX_STREAM_TOTAL_SAMPLES = 0x40,
    ADX_STREAM_TOTAL_INPUT_BYTES = 0x44,
    ADX_STREAM_MAX_OUTPUT_SAMPLES = 0x38, ADX_STREAM_SAMPLE_LIMIT = 0x3c,
    ADX_OUTPUT_QUERY_BYTES = 0x4000, ADX_OUTPUT_UNLIMITED_SAMPLES = 0x1fffffff
};

/* Queued encrypted ADX decode job; offsets preserve the middleware's byte layout. */
enum AdxDecodeJobLayout {
    ADX_JOB_COUNT = 4, ADX_JOB_BYTES = 0x3c,
    ADX_JOB_POOL_BYTES = ADX_JOB_COUNT * ADX_JOB_BYTES,
    ADX_JOB_STATE = 0x0c, ADX_JOB_BLOCKS_DECODED = 0x10,
    ADX_JOB_CHANNELS = 0x14, ADX_JOB_INPUT = 0x18,
    ADX_JOB_BLOCK_COUNT = 0x1c, ADX_JOB_OUTPUT_LEFT = 0x20,
    ADX_JOB_OUTPUT_RIGHT = 0x24, ADX_JOB_HISTORY_LEFT = 0x28,
    ADX_JOB_HISTORY_RIGHT = 0x2c, ADX_JOB_COEF1 = 0x30,
    ADX_JOB_COEF2 = 0x32, ADX_JOB_KEY = 0x34,
    ADX_JOB_KEY_MULTIPLIER = 0x36, ADX_JOB_KEY_INCREMENT = 0x38
};
/* Each channel stores its most recent sample followed by the preceding sample. */
enum { ADX_HISTORY_OLDER_SAMPLE_OFFSET = 2 };
enum AdxDecodeJobState {
    ADX_JOB_IDLE = 0, ADX_JOB_QUEUED = 1,
    ADX_JOB_RUNNING = 2, ADX_JOB_COMPLETE = 3
};

/* Decoder service status is separate from the stream's playback state. */
enum AdxDecoderServiceLayout {
    ADX_DECODER_NEEDS_INPUT = 0,
    ADX_DECODER_OUTPUT_READY = 3,
    ADX_DECODER_ERROR_CODE = 0x98
};
/* Word indices for the callbacks surrounding the ADXT backend service call. */
enum AdxtServiceCallbackIndex {
    ADXT_SERVICE_AFTER_CALLBACK = 0,
    ADXT_SERVICE_BEFORE_CONTEXT = 1,
    ADXT_SERVICE_BEFORE_CALLBACK = 2,
    ADXT_SERVICE_AFTER_CONTEXT = 3
};

#endif
