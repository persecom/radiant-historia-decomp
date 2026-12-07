/* 57 functions from 0x02129A6C to 0x0212A9FC (main), found by ds-decomp. */
#include "common.h"
#include "adx_player.h"
extern char data_02156a84[], data_02156aa4[], data_02156ac4[], data_02156ae4[];
extern void func_0212be08(void *,void *);
extern s32 func_0212b5ac(void *,s32,void *,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212b72c(void *,s32,void *,void *);
extern s32 func_0212b69c(void *,s32,void *);
extern s32 func_0212b7ac(void *,s32,void *,void *);
extern s32 func_0212b8e0(void *,s32,void *,void *,void *,void *,void *,void *,void *);
extern s32 func_0212bad8(void *,s32,void *,void *,void *,void *);
extern void func_02129708(void *,s32,s32);
extern void func_0212bda8(char *);
extern s32 data_02156a80;
extern char data_02156b30[];
extern char data_02156b38[];
extern void func_02132c40(void *,s32,const char *,...);
extern s16 data_02145088[];

extern void func_021297c0(void *, u32, u32, u32, u32);
extern void func_021297f8(void *, u32, u32, u32, u32);
extern void func_02129830(void *);
extern void func_0212a71c(u16 *, s16 *, s32);

extern void func_0213807c(void);
extern void func_02129624(void);
extern void func_02129a50(void);
extern void func_02129798(void *);
extern void func_02013878(void *, s32, u32);
extern void func_0212a0e4();
extern void *memset(void *, int, unsigned long);
extern u32 data_021735a4[244];
extern u8 data_0217358c[12];
extern volatile u32 data_02173974[2];
extern s32 func_02129db4(void *, void *, u32);

#pragma intrinsics on

#pragma intrinsics off

#pragma opt_propagation off

#pragma opt_propagation on
void *func_0212965c(void);
void func_02129d80(u8 *);

void func_02129724(void *,void *,void *);
void func_0212976c(void *,s32,s32,s32);
s32 func_0212a2dc(u8 *,u32,s16 *,s16 *,s16 *);

extern void func_02129624(void);
extern void func_02129a50(void);

extern char data_02156b08[];
extern void func_0212bda8(char *);
extern void func_02129748(void *, void *, void *);
extern void func_0212977c(void *, void *, void *, void *);
extern void func_02129724(void *, void *, void *);
extern void func_0212976c(void *, s32, s32, s32);

extern u64 _s32_div_f(s32, s32);

extern u64 _s32_div_f(s32, s32);
extern void func_0212984c(void *);
extern void func_02129878(void *);

#pragma scheduling off

#pragma scheduling on

#pragma scheduling off

/* Copy the requested number of 16-bit samples in forward order. */
void func_0212a71c(u16 *destination, s16 *source, s32 sampleCount) {
    if (sampleCount > 0) {
        do {
            *destination++ = *source++;
        } while (--sampleCount > 0);
    }
}

extern s32 func_021297b8(u32);
extern void func_021298a8(u32);
extern void func_0212a61c(u8 *);
extern void func_0212a788(u8 *);
extern void func_02129a14(u8 *);
extern void func_0212a864(u8 *);
extern void func_0212a944(u8 *);
/* Move overflow PCM samples to the start of each planar stereo channel. */
void func_0212a73c(u16 *pcmBuffer, s32 bufferSamples, s32 channelStride, s32 overflowSamples) {
    func_0212a71c(pcmBuffer, pcmBuffer + bufferSamples, overflowSamples);
    func_0212a71c(pcmBuffer + channelStride, pcmBuffer + (channelStride + bufferSamples), overflowSamples);
}

void func_0212a774(u16 *arg0, u32 arg1, u32 arg2, s32 arg3) {
    func_0212a71c(arg0, arg0 + arg1, arg3);
}

extern void *func_0212988c(void *);
extern void func_0212a73c(u16 *, s32, s32, s32);
extern void func_0212a774(u16 *, u32, u32, s32);
void func_0212a788(u8 *stream) {
    s32 blockSamples = *(s32 *)(stream + ADX_STREAM_BLOCK_SAMPLES);
    s32 blockBytes = *(s32 *)(stream + ADX_STREAM_BLOCK_BYTES);
    s32 channels;
    s32 roundedSamples = *(s32 *)(stream + ADX_STREAM_REMAINING_SAMPLES) + blockSamples - 1;
    s32 writePosition = *(s32 *)(stream + ADX_STREAM_WRITE_POSITION);
    s32 pcmBuffer = *(s32 *)(stream + ADX_STREAM_PCM_BUFFER);
    s32 bufferSamples = *(s32 *)(stream + ADX_STREAM_BUFFER_SAMPLES);
    s32 channelStride = *(s32 *)(stream + ADX_STREAM_CHANNEL_STRIDE);
    s32 decodedBlocks, decodedSamples, remainingBlocks;
    s32 paddingSamples;
    /* Publish decoded progress and move PCM overflow back to the buffer start. */
    paddingSamples = blockSamples - 1 - roundedSamples % blockSamples;
    decodedBlocks = (s32)func_0212988c(*(void **)(stream + ADX_STREAM_JOB));
    channels = *(s32 *)(stream + ADX_STREAM_CHANNELS);
    decodedSamples = decodedBlocks * blockSamples / channels;
    remainingBlocks = roundedSamples / blockSamples;
    if (remainingBlocks * channels <= decodedBlocks) decodedSamples -= paddingSamples;
    *(s32 *)(stream + ADX_STREAM_DECODED_SAMPLES) = decodedSamples;
    *(s32 *)(stream + ADX_STREAM_DECODED_BYTES) = decodedBlocks * blockBytes;
    if (writePosition + decodedSamples < bufferSamples) return;
    writePosition += decodedSamples;
    writePosition -= bufferSamples;
    if (*(s32 *)(stream + ADX_STREAM_CHANNELS) == ADX_STREAM_STEREO)
        func_0212a73c((u16 *)pcmBuffer, bufferSamples, channelStride, writePosition);
    else
        func_0212a774((u16 *)pcmBuffer, bufferSamples, channelStride, writePosition);
}

void func_0212a864(u8 *stream) {
    /* Acquire PCM space, run the decode job, and publish the completed block. */
    if (*(u32 *)(stream + ADX_STREAM_STATE) == ADX_STREAM_WAITING_FOR_JOB) {
        if (func_021297b8(*(u32 *)(stream + ADX_STREAM_JOB)) == 0) {
            ((void (*)(u32, u8 *, u8 *, u8 *))(*(u32 *)(stream + ADX_STREAM_ACQUIRE_CALLBACK)))(
                *(u32 *)(stream + ADX_STREAM_ACQUIRE_CONTEXT), stream + ADX_STREAM_WRITE_POSITION, stream + ADX_STREAM_AVAILABLE_SAMPLES, stream + ADX_STREAM_REMAINING_SAMPLES);
            func_0212a61c(stream);
            *(u32 *)(stream + ADX_STREAM_STATE) = ADX_STREAM_DECODING;
        }
    }
    if (*(u32 *)(stream + ADX_STREAM_STATE) == ADX_STREAM_DECODING) {
        func_021298a8(*(u32 *)(stream + ADX_STREAM_JOB));
        if (func_021297b8(*(u32 *)(stream + ADX_STREAM_JOB)) == 3) {
            func_0212a788(stream);
            func_02129878((void *)*(u32 *)(stream + ADX_STREAM_JOB));
            ((void (*)(u32, u32, u32))*(u32 *)(stream + ADX_STREAM_PUBLISH_CALLBACK))(
                *(u32 *)(stream + ADX_STREAM_PUBLISH_CONTEXT), *(u32 *)(stream + ADX_STREAM_DECODED_BYTES), *(u32 *)(stream + ADX_STREAM_DECODED_SAMPLES));
            *(u32 *)(stream + ADX_STREAM_STATE) = ADX_STREAM_BLOCK_READY;
        }
    }
}

/* Service the selected decoder backend, then report progress when requested. */
void func_0212a904(u8 *stream) {
    s16 format = *(s16 *)(stream + ADX_STREAM_FORMAT);
    if (format == ADX_STREAM_FORMAT_ADPCM) {
        func_0212a864(stream);
    } else if (format == ADX_STREAM_FORMAT_EXTERNAL) {
        func_02129a14(stream);
    }
    if (*(u32 *)(stream + ADX_STREAM_PROGRESS_CALLBACK) != 0) {
        func_0212a944(stream);
    }
}

/* Report decoded-byte progress and the scaled PCM block size, then save the byte counter. */
void func_0212a944(u8 *stream) {
    u32 decodedSamples = *(u32 *)(stream + ADX_STREAM_DECODED_SAMPLES);
    s32 byteDelta = *(u32 *)(stream + ADX_STREAM_DECODED_BYTES) - *(u32 *)(stream + ADX_STREAM_PROGRESS_PREVIOUS_BYTES);
    if (byteDelta < 0) {
        byteDelta = 0x7fffffff - *(u32 *)(stream + ADX_STREAM_PROGRESS_PREVIOUS_BYTES) + *(u32 *)(stream + ADX_STREAM_DECODED_BYTES);
    }
    ((void (*)(u32, s32, u32))(*(u32 *)(stream + ADX_STREAM_PROGRESS_CALLBACK)))(
        *(u32 *)(stream + ADX_STREAM_PROGRESS_CONTEXT), byteDelta, *(s8 *)(stream + ADX_STREAM_UNK_0E) * (decodedSamples << 1));
    *(u32 *)(stream + ADX_STREAM_PROGRESS_PREVIOUS_BYTES) = *(u32 *)(stream + ADX_STREAM_DECODED_BYTES);
}

void func_0212a98c(void) {
    /* Acquire the ADX stream library and clear its state word for the first user. */
    data_02173974[STREAM_LIBRARY_REFERENCE_COUNT_WORD]++;
    if (data_02173974[STREAM_LIBRARY_REFERENCE_COUNT_WORD] == 1) {
        data_02173974[STREAM_LIBRARY_FIELD_00_WORD] = 0;
    }
}

void func_0212a9b4(void) {
    /* Release the ADX stream library and clear its state word when the last user exits. */
    data_02173974[STREAM_LIBRARY_REFERENCE_COUNT_WORD]--;
    if (data_02173974[STREAM_LIBRARY_REFERENCE_COUNT_WORD] == 0) {
        data_02173974[STREAM_LIBRARY_FIELD_00_WORD] = 0;
    }
}

void func_0212a9dc(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_0212a9e8(void) {
    func_0213808c();
}

void func_0212a9f4(void) {
}

void func_0212a9f8(void) {
}

