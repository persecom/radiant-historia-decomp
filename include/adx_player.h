#ifndef ADX_PLAYER_H
#define ADX_PLAYER_H
#include "common.h"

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
    ADX_STREAM_JOB = 8,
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
    ADX_STREAM_STEREO = 2
};
/* ACSSVR owns four ACSSND objects, each constructed in 0xe4 caller-owned bytes. */
enum AcsSoundServerConstant {
    ACS_SOUND_SERVER_SLOTS = 4,
    ACS_SOUND_OBJECT_BYTES = 0xe4
};
#endif
