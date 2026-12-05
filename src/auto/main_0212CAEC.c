/* 37 functions from 0x0212C824 to 0x0212D7BC (main), found by ds-decomp. */
#include "common.h"
#include "adx_decode.h"
extern char data_02156d20[],data_02156d44[];

typedef AdxOutputBufferState Unk0212D3B4;

extern u8 data_02173df4[20];
extern u8 data_02173e08[720];
extern void func_0212a4a4(void *, u32);

extern s32 func_0212a584(void *);
extern s32 func_0212a58c(void *);
extern s32 func_0212a4b8(void *);
extern void func_0212cbb8(void *);
extern void func_0212a904(void *);
extern void func_0212cfc4(void *);
extern void func_0212a9dc(void);
extern void func_0212d288(void *);
extern void func_0212a9e8(void);
extern void func_0212c824(void *);
static void func_0212d3b4(void *);

extern s32 func_02137d44(void *);
extern s32 func_0212a1d4(void *);
extern char data_02156cdc[];
extern char data_02156cfc[];
extern void func_02137f80(void *, s32, void *, void *);
extern s32 func_0212a180(void *, void *);
extern s32 func_02129bc8(void);
extern void func_0212be08(const char *, ...);
extern void func_0212a0e4(void *);
extern void func_0212a0d0(void *);
extern void func_02013858(void *, void *, s32);
#pragma push
#pragma opt_scheduling off

#pragma pop

/* Query channel output chunks and report buffered, writable, and remaining sample counts. */
s32 func_0212caec(u8 *stream, s32 *bufferedSamples, s32 *writableSamples, s32 *remainingSamples) {
    void *firstBuffer = *(void **)(stream + ADX_STREAM_BUFFERS);
    s32 channel;

    for (channel = 0; channel < func_0212a1ec(*(void **)(stream + ADX_STREAM_DECODER)); channel++) {
        void *buffer = *(void **)(stream + ADX_STREAM_BUFFERS + channel * 4);
        (*(void (**)(void *, s32, s32, void *))(*(u8 **)buffer + 0x18))(buffer, 0, ADX_OUTPUT_QUERY_BYTES, stream + ADX_STREAM_OUTPUT_CHUNKS + channel * 8);
    }

    *bufferedSamples = (*(s32 *)(stream + ADX_STREAM_OUTPUT_CHUNKS) - func_02137d44(firstBuffer)) / 2;
    {
        s32 availableSamples = *(s32 *)(stream + ADX_STREAM_OUTPUT_CHUNKS + 4) / 2;
        s32 sampleCap = *(s32 *)(stream + ADX_STREAM_MAX_OUTPUT_SAMPLES);
        *writableSamples = sampleCap > availableSamples ? availableSamples : sampleCap;
    }
    if (*(s32 *)(stream + ADX_STREAM_SAMPLE_LIMIT) >= 0) {
        *remainingSamples = *(s32 *)(stream + ADX_STREAM_SAMPLE_LIMIT) - *(s32 *)(stream + ADX_STREAM_TOTAL_SAMPLES);
    } else {
        *remainingSamples = ADX_OUTPUT_UNLIMITED_SAMPLES;
    }
    return func_0212a1d4(*(void **)(stream + ADX_STREAM_DECODER));
}

extern s32 func_0212d5e0(void *);
extern s32 func_0212d5d0(void *);
extern s32 func_0212a210(void *);
extern s32 func_0212bcd0(void *,s32,void *);
extern void func_0212a4c0(void *,void *,s32);
extern void func_0212a528(void *);
extern u32 func_0212d70c(void *);
/* Feed a streaming decoder after handling ADX headers, padding, output capacity and end-of-stream limits. */
void func_0212cbb8(void *streamArg) {
    u8 *stream=streamArg;
    void *decoder=*(void **)(stream+4);
    void *inputBuffer=*(void **)(stream+8);
    s32 shouldStop=0;
    s32 inputChannel=1;
    s16 headerBytes;
    s32 remainingInput[2],excessInput[2];
    s32 totalSamples;
    if(*(s32 *)(stream+0x3c)>=0 && *(s32 *)(stream+0x40)>=*(s32 *)(stream+0x3c) && *(void **)(stream+0x48)) (*(void (**)(void *))(stream+0x48))(*(void **)(stream+0x4c));
    if(*(s8 *)(stream+3)==1) {
        if((*(s32 (**)(void *,s32))(*(u8 **)inputBuffer+0x24))(inputBuffer,1)==0) {
            stream[1]=ADX_STREAM_STOPPED;
            return;
        }
    }
    (*(void (**)(void *,s32,s32,void *))(*(u8 **)inputBuffer+0x18))(inputBuffer,inputChannel,0x7fffffff,stream+0x14);
    if(func_0212a1dc(decoder)==ADX_FORMAT_ADPCM && *(s32 *)(stream+0x18)>=4 && (u16)(s16)(((*(s16 **)(stream+0x14))[0]>>8&255)|(((*(s16 **)(stream+0x14))[0]<<8)&0xff00))==ADX_HEADER_SIGNATURE) {
        stream[1]=ADX_STREAM_STOPPED;
        if(func_0212bcd0(*(void **)(stream+0x14),*(s32 *)(stream+0x18),&headerBytes)==0) {
            if(headerBytes>*(s32 *)(stream+0x18)) {
                (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,inputChannel,stream+0x14);
                return;
            }
            func_02137f80(stream+0x14,headerBytes,stream+0x14,remainingInput);
            (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x20))(inputBuffer,0,stream+0x14);
            (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,inputChannel,remainingInput);
        }
        if(*(s32 *)(stream+0xa4)==0) return;
        while(1) {
            s32 paddingBytes,inputBytes;
            (*(void (**)(void *,s32,s32,void *))(*(u8 **)inputBuffer+0x18))(inputBuffer,1,0x7fffffff,stream+0x14);
            inputBytes=*(s32 *)(stream+0x18);
            if(inputBytes==0) return;
            for(paddingBytes=0;paddingBytes<inputBytes;paddingBytes++) if((*(s8 **)(stream+0x14))[paddingBytes]!=0) break;
            func_02137f80(stream+0x14,paddingBytes,stream+0x14,remainingInput);
            (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x20))(inputBuffer,0,stream+0x14);
            (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,1,remainingInput);
            if(paddingBytes<inputBytes) return;
        }
    }
    totalSamples=func_0212d5e0(stream);
    if(*(s32 *)(stream+0x34)>=totalSamples) {
        if(func_0212a1dc(decoder)!=ADX_FORMAT_WAVE || func_0212d70c(stream)!=1) shouldStop=1;
    }
    else if(func_0212a1dc(decoder)==ADX_FORMAT_EXTERNAL) {
        if(*(s32 *)(stream+0x34)>0 && *(s32 *)(stream+0x34)+0x240>=totalSamples) shouldStop=1;
        if(totalSamples<=0) shouldStop=1;
    }
    if(shouldStop) {
        stream[1]=ADX_STREAM_STOPPED;
        (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,1,stream+0x14);
        return;
    }
    {
        s32 bufferedSamples=func_0212d5d0(stream);
        void *outputBuffer=*(void **)(stream+12);
        if(bufferedSamples > (*(s32 (**)(void *,s32))(*(u8 **)outputBuffer+0x24))(outputBuffer,0)/2) {
            (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,1,stream+0x14);
            return;
        }
    }
    if(func_0212d70c(stream)!=1 && func_0212a1dc(decoder)==ADX_FORMAT_WAVE) {
        if(func_0212a210(decoder)==ADX_WAVE_BITS_16) {
            s32 channelCount=func_0212a1ec(*(void **)(stream+4));
            s32 decodedSamples=*(s32 *)(stream+0x34);
            if(decodedSamples+(*(s32 *)(stream+0x18)/channelCount)/2>totalSamples) {
                func_02137f80(stream+0x14,2*(channelCount*(totalSamples-decodedSamples)),stream+0x14,excessInput);
                (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,1,excessInput);
            }
        }
        else func_0212be08(data_02156d20,data_02156d44);
    }
    if(func_0212a1dc(decoder)==ADX_FORMAT_EXTERNAL) {
        (*(void (**)(void *,s32,void *))(*(u8 **)inputBuffer+0x1c))(inputBuffer,1,stream+0x14);
    }
    func_0212a4c0(decoder,*(void **)(stream+0x14),*(s32 *)(stream+0x18));
    func_0212a528(decoder);
}

s32 func_0212a1dc(void *);
s32 func_0212a228(void *);
u32 func_0212d70c(void *);
void func_02137f80(void *, s32, void *, void *);
void func_0212cfc4(void *streamArg) {
    /* Consume decoded input and publish each channel's PCM samples to its buffer. */
    u8 *stream = streamArg;
    AdxStreamBuffers *buffers = streamArg;
    void *decoder = *(void **)(stream + 4);
    void *buffer = *(void **)(stream + 8);
    s32 sampleLimit = func_0212a228(decoder);
    s32 inputBytes = func_0212a584(decoder);
    s32 sampleCount = func_0212a58c(decoder);
    s32 consumedChunk[2], remainingChunk[2];
    s32 channel;
    if (func_0212a1dc(decoder) != 1 || func_0212d70c(stream) != 1) {
        s32 remainingSamples = sampleLimit - *(s32 *)(stream + ADX_STREAM_DECODED_SAMPLES);
        sampleCount = sampleCount < remainingSamples ? sampleCount : remainingSamples;
    }
    func_02137f80(stream + ADX_STREAM_INPUT_CHUNK, inputBytes, consumedChunk, remainingChunk);
    (*(void (**)(void *, s32, void *))(*(u8 **)buffer + 0x20))(buffer, 0, consumedChunk);
    (*(void (**)(void *, s32, void *))(*(u8 **)buffer + 0x1c))(buffer, 1, remainingChunk);
    for (channel = 0; channel < func_0212a1ec(*(void **)(stream + 4)); channel++) {
        s32 one = 1;
        func_02137f80(stream + ADX_STREAM_OUTPUT_CHUNKS + channel * 8, sampleCount * 2, consumedChunk, remainingChunk);
        if (buffers->callback) buffers->callback(*(void **)(stream + 0x5c), channel, consumedChunk[0], consumedChunk[1]);
        buffer = buffers->outputBuffers[channel];
        (*(void (**)(void *, s32, void *))(*(u8 **)buffer + 0x20))(buffer, one, consumedChunk);
        buffer = buffers->outputBuffers[channel];
        (*(void (**)(void *, s32, void *))(*(u8 **)buffer + 0x1c))(buffer, 0, remainingChunk);
    }
    *(s32 *)(stream + ADX_STREAM_BUFFERED_SAMPLES) += sampleCount;
    *(s32 *)(stream + ADX_STREAM_INPUT_BYTES) += inputBytes;
    *(s32 *)(stream + ADX_STREAM_DECODED_SAMPLES) += sampleCount;
    *(s32 *)(stream + ADX_STREAM_TOTAL_SAMPLES) += sampleCount;
    *(s32 *)(stream + ADX_STREAM_TOTAL_INPUT_BYTES) += inputBytes;
    func_0212a558(decoder);
}

/* Accumulate the decoder's consumed input bytes and produced output samples. */
void func_0212d168(u8 *stream) {
    void *decoder = *(void **)(stream + ADX_STREAM_DECODER);
    s32 inputBytes = func_0212a584(decoder);
    s32 outputSamples = func_0212a58c(decoder);
    *(s32 *)(stream + ADX_STREAM_BUFFERED_SAMPLES) += outputSamples;
    *(s32 *)(stream + ADX_STREAM_INPUT_BYTES) += inputBytes;
    *(s32 *)(stream + ADX_STREAM_DECODED_SAMPLES) += outputSamples;
}

/* Feed and service the decoder, publish ready PCM, and account for output on selected errors. */
void func_0212d1b0(u8 *stream) {
    u8 *decoder = *(u8 **)(stream + ADX_STREAM_DECODER);
    s16 errorCode;
    if (func_0212a4b8(decoder) == ADX_DECODER_NEEDS_INPUT) {
        func_0212cbb8(stream);
    }
    func_0212a904(decoder);
    if (func_0212a4b8(decoder) == ADX_DECODER_OUTPUT_READY) {
        func_0212cfc4(stream);
    }
    errorCode = *(s16 *)(decoder + ADX_DECODER_ERROR_CODE);
    if (errorCode == 0xa || errorCode == 0x14 || errorCode == 0xb || errorCode == 0xc || errorCode == 0xf) {
        func_0212d168(stream);
    }
}

/* Service pending silence, header parsing or decoding, then discard queued output. */
void func_0212d21c(u8 *stream) {
    s8 phase;
    if (*(s32 *)(stream + 0xa8) > 0) {
        func_0212a9dc();
        func_0212d288(stream);
        adx_stream_unlock();
    }
    phase = *(s8 *)(stream + 1);
    if (phase == 2) {
        func_0212d1b0(stream);
    } else if (phase == 1) {
        func_0212c824(stream);
    }
    if (*(s32 *)(stream + 0xac) > 0) {
        func_0212a9dc();
        func_0212d3b4(stream);
        adx_stream_unlock();
    }
}

extern void func_02013878(void *, s32, s32);
/* Append silence equally to each output channel, limited by the smallest free chunk. */
void func_0212d288(void *streamArg) {
AdxOutputBufferState *stream=streamArg;
s32 chunk[2], availableBytes=stream->unkA8*2, channelIndex, sampleCount; long byteCount;
for(channelIndex=0;channelIndex<stream->count;channelIndex++){
void *outputBuffer=stream->objs[channelIndex];
(*(void (**)(void *,s32,s32,void *))(*(u8 **)outputBuffer+0x18))(outputBuffer,0,0x7fffffff,chunk);
availableBytes=availableBytes<chunk[1]?availableBytes:chunk[1];
outputBuffer=stream->objs[channelIndex];
(*(void (**)(void *,s32,void *))(*(u8 **)outputBuffer+0x1c))(outputBuffer,0,chunk);
}
sampleCount=availableBytes/2; byteCount=sampleCount*2;
if(byteCount<=0)return;
for(channelIndex=0;channelIndex<stream->count;channelIndex++){
void *outputBuffer=stream->objs[channelIndex];
(*(void (**)(void *,s32,s32,void *))(*(u8 **)outputBuffer+0x18))(outputBuffer,0,byteCount,chunk);
func_02013878((void *)chunk[0],0,byteCount);
outputBuffer=stream->objs[channelIndex];
(*(void (**)(void *,s32,void *))(*(u8 **)outputBuffer+0x20))(outputBuffer,1,chunk);
}
stream->unkA8-=sampleCount;
}

/* Discard the same number of complete PCM samples from every output channel. */
static void func_0212d3b4(void *streamArg) {
    AdxOutputBufferState *stream = streamArg;
    s32 chunk[2];
    s32 availableBytes = stream->remaining * 2;
    s32 channel;
    s32 sampleCount;
    s32 byteCount;
    for (channel = 0; channel < stream->count; channel++) {
        void *outputBuffer = stream->objs[channel];
        (*(void (**)(void *, s32, s32, void *))(*(u8 **)outputBuffer + 0x18))(outputBuffer, SJRBF_READ, 0x7fffffff, chunk);
        availableBytes = availableBytes < chunk[1] ? availableBytes : chunk[1];
        outputBuffer = stream->objs[channel];
        (*(void (**)(void *, s32, void *))(*(u8 **)outputBuffer + 0x1c))(outputBuffer, SJRBF_READ, chunk);
    }
    sampleCount = availableBytes / 2;
    byteCount = sampleCount * 2;
    if (byteCount <= 0) return;
    for (channel = 0; channel < stream->count; channel++) {
        void *outputBuffer = stream->objs[channel];
        (*(void (**)(void *, s32, s32, void *))(*(u8 **)outputBuffer + 0x18))(outputBuffer, SJRBF_READ, byteCount, chunk);
        outputBuffer = stream->objs[channel];
        (*(void (**)(void *, s32, void *))(*(u8 **)outputBuffer + 0x20))(outputBuffer, SJRBF_WRITE, chunk);
    }
    stream->remaining -= sampleCount;
}

/* Service each active ADX stream between the registered before/after callbacks. */
void func_0212d4d0(void) {
    s32 slot;
    if (*(void (**)(void *))(data_02173df4 + ADX_STREAM_SERVICE_BEFORE_CALLBACK) != NULL) {
        (*(void (**)(void *))(data_02173df4 + ADX_STREAM_SERVICE_BEFORE_CALLBACK))(*(void **)(data_02173df4 + ADX_STREAM_SERVICE_BEFORE_CONTEXT));
    }
    for (slot = 0; slot < ADX_STREAM_SLOT_COUNT; slot++) {
        if ((s8)data_02173e08[slot * ADX_STREAM_SLOT_BYTES] == ADX_STREAM_SLOT_ACTIVE) {
            func_0212d21c(&data_02173e08[slot * ADX_STREAM_SLOT_BYTES]);
        }
    }
    if (*(void (**)(void *))(data_02173df4 + ADX_STREAM_SERVICE_AFTER_CALLBACK) != NULL) {
        (*(void (**)(void *))(data_02173df4 + ADX_STREAM_SERVICE_AFTER_CALLBACK))(*(void **)(data_02173df4 + ADX_STREAM_SERVICE_AFTER_CONTEXT));
    }
}

u32 func_0212d540(u8 *arg0) {
    return *(u32 *)(arg0 + 0x30);
}

u32 func_0212d548(void *arg0) {
    return *(u32 *)((u8 *)arg0 + 0x2c);
}

void func_0212d550(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x34) = arg1;
}

void func_0212d558(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0xa4) = arg1;
    func_0212a4a4(*(void **)((u8 *)arg0 + 4), arg1);
}

void func_0212d56c(void *arg0, u32 arg1, u32 arg2) {
    *(u32 *)((u8 *)arg0 + 0x48) = arg1;
    *(u32 *)((u8 *)arg0 + 0x4c) = arg2;
}

void func_0212d578(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x3c) = arg1;
}

void func_0212d580(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x40) = arg1;
}

void func_0212d588(void *arg0, u32 arg1) {
    *(u32 *)((u8 *)arg0 + 0x44) = arg1;
}

extern s32 func_0212a1dc(void *);
extern s32 func_0212a584(void *);
extern s32 func_0212a58c(void *);
extern s32 func_0212a4b8(void *);
extern void func_0212cbb8(void *);
extern void func_0212a904(void *);
extern void func_0212cfc4(void *);
extern void func_0212a9dc(void);
extern void func_0212d288(void *);
extern void func_0212a9e8(void);
extern void func_0212c824(void *);
static void func_0212d3b4(void *);
void func_0212d590(void *arg0) {
    func_0212a1dc(*(void **)((u8 *)arg0 + 4));
}

extern u8 data_02173df4[20];
extern u8 data_02173e08[720];
extern void func_0212a4a4(void *, u32);
extern s32 func_0212a1e4(void *);
void func_0212d5a0(void *arg0) {
    func_0212a1e4(*(void **)((u8 *)arg0 + 4));
}

extern s32 func_0212a1ec(void *);
void func_0212d5b0(void *arg0) {
    func_0212a1ec(*(void **)((u8 *)arg0 + 4));
}

extern void func_0212a218(void *);
extern s32 func_0212a220(void *);
extern s32 func_0212a228(void *);
void func_0212d5c0(void *arg0) {
    func_0212a218(*(void **)((u8 *)arg0 + 4));
}

s32 func_0212d5d0(void *arg0) {
    return func_0212a220(*(void **)((u8 *)arg0 + 4));
}

s32 func_0212d5e0(void *arg0) {
    return func_0212a228(*(void **)((u8 *)arg0 + 4));
}

extern void func_0212a230(void *);
extern void func_0212a238(void *);
extern s32 func_0212a240(void *);
extern void func_0212a250(void *);
void func_0212d5f0(void *arg0) {
    func_0212a230(*(void **)((u8 *)arg0 + 4));
}

void func_0212d600(void *arg0) {
    func_0212a238(*(void **)((u8 *)arg0 + 4));
}

s32 func_0212d610(void *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return func_0212a240(*(void **)((u8 *)arg0 + 4));
}

void func_0212d62c(void *arg0) {
    func_0212a250(*(void **)((u8 *)arg0 + 4));
}

extern void func_0212a258(void *);
extern s32 func_0212a260(void *);
extern s32 func_0212a268(void *);
extern s32 func_0212a270(void *, s32);
void func_0212d63c(void *arg0) {
    func_0212a258(*(void **)((u8 *)arg0 + 4));
}

s32 func_0212d64c(void *stream) {
    /* Return AINF metadata field 0x18 only when present and playback is in state 2 or 3. */
    if (func_0212a260(*(void **)((u8 *)stream + ADX_STREAM_DECODER)) > 0) {
        if ((u8)(s8)(*(s8 *)((u8 *)stream + 1) - 2) <= 1) {
            return func_0212a268(*(void **)((u8 *)stream + ADX_STREAM_DECODER));
        }
    }
    return 0;
}

s32 func_0212d694(void *stream, s32 valueIndex) {
    /* Query a decoder value only when it is available and the stream is in state 2 or 3. */
    if (func_0212a260(*(void **)((u8 *)stream + ADX_STREAM_DECODER)) > 0) {
        if ((u8)(s8)(*(s8 *)((u8 *)stream + 1) - 2) <= 1) {
            return func_0212a270(*(void **)((u8 *)stream + ADX_STREAM_DECODER), valueIndex);
        }
    }
    return -0x80;
}

void *func_0212d6e4(void *arg0) {
    return (u8 *)arg0 + 0x60;
}

extern void func_0212a27c(void *);
extern void func_0212a2ac(void *);
extern s32 data_021740d8[];
extern u32 data_021740f0[250];
void func_0212d6ec(void *arg0) {
    func_0212a27c(*(void **)((u8 *)arg0 + 4));
}

void func_0212d6fc(void *arg0) {
    func_0212a2ac(*(void **)((u8 *)arg0 + 4));
}

u32 func_0212d70c(void *arg0) {
    return *(u32 *)((u8 *)arg0 + 0xb0);
}

/* Acquire a buffered-reader pool reference, clearing the pool for the first caller. */
s32 func_0212d714(void) {
    if (++data_021740d8[BUFFERED_READ_INIT_REFERENCES_WORD] == 1) __clear(data_021740f0, BUFFERED_READ_POOL_BYTES);
    return 1;
}

extern void *memset(void *, int, unsigned long);
#pragma intrinsic on
/* Release one buffered-reader initialization reference and clear the pool after the last user. */
void func_0212d76c(void) {
    if (--data_021740d8[BUFFERED_READ_INIT_REFERENCES_WORD] != 0) return;
    __clear(data_021740f0, BUFFERED_READ_POOL_BYTES);
}
