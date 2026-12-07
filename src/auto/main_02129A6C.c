/* 57 functions from 0x02129A6C to 0x0212A9FC (main), found by ds-decomp. */
#include "common.h"
#include "cri_key_hash.h"
#include "adx_header.h"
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
/* Derive the ADX encryption seed, multiplier and increment from signed key bytes. */
s32 func_02129a6c(s8 *keyBytes, s32 keyLength, s16 *outSeed, s16 *outMultiplier, s16 *outIncrement) {
    int byteIndex;
    s16 seed, multiplier, increment;
    if (*(s32 *)(data_0217358c + ADXB_KEY_STATE_ACQUIRE_COUNT) == 0) func_02129a50();
    *outSeed = 0;
    *outMultiplier = 0;
    *outIncrement = 0;
    if (!keyBytes && keyLength <= 0) return 0;
    seed = CRI_KEY_HASH_SEED_INITIAL;
    for (byteIndex = 0; byteIndex < keyLength; byteIndex++)
        seed = data_02145088[(seed * data_02145088[keyBytes[byteIndex] + CRI_KEY_HASH_SIGNED_BYTE_BIAS]) % CRI_KEY_HASH_TABLE_SIZE];
    multiplier = CRI_KEY_HASH_MULTIPLIER_INITIAL;
    for (byteIndex = 0; byteIndex < keyLength; byteIndex++)
        multiplier = data_02145088[(multiplier * data_02145088[keyBytes[byteIndex] + CRI_KEY_HASH_SIGNED_BYTE_BIAS]) % CRI_KEY_HASH_TABLE_SIZE];
    increment = CRI_KEY_HASH_INCREMENT_INITIAL;
    for (byteIndex = 0; byteIndex < keyLength; byteIndex++)
        increment = data_02145088[(increment * data_02145088[keyBytes[byteIndex] + CRI_KEY_HASH_SIGNED_BYTE_BIAS]) % CRI_KEY_HASH_TABLE_SIZE];
    *outSeed = seed;
    *outMultiplier = multiplier;
    *outIncrement = increment;
    return 0;
}

void func_02129bb8(s32 arg0) {
    *(s32 *)(data_0217358c + 8) = arg0;
}

u32 func_02129bc8(void) {
    return *(u32 *)(data_0217358c + 8);
}

#pragma intrinsics on
/* Initialize ADX decoder jobs and key state, clear the ADXB pool, and require aligned headers. */
void func_02129bd8(void) {
    func_02129624();
    func_02129a50();
    __clear(data_021735a4, ADXB_DECODER_COUNT * ADXB_DECODER_SIZE);
    func_02129bb8(0);
}
#pragma intrinsics off
/* Report the PCM buffer, its current write position, and the remaining output samples. */
u32 func_02129c20(u8 *decoder, u32 *writePosition, u32 *bufferSamplesLeft, u32 *streamSamplesLeft) {
    *writePosition = *(u32 *)(decoder + ADXB_OUTPUT_BUFFER_POSITION);
    *bufferSamplesLeft = *(u32 *)(decoder + ADXB_OUTPUT_CAPACITY) - *(u32 *)(decoder + ADXB_OUTPUT_BUFFER_POSITION);
    *streamSamplesLeft = *(u32 *)(decoder + ADXB_HEADER_SAMPLE_COUNT) - *(u32 *)(decoder + ADXB_OUTPUT_COMMITTED_SAMPLES);
    return *(u32 *)(decoder + ADXB_OUTPUT_BUFFER);
}

void func_02129c50(u8 *arg0, s32 arg1, s32 arg2) {
    *(s32 *)(arg0 + 0x8c) += arg2;
    *(s32 *)(arg0 + 0x88) += arg2;
}

#pragma opt_propagation off
/* Clear optional AINF metadata and restore the unset channel values. */
void func_02129c6c(u8 *decoder) {
    u8 zero = 0;
    u32 groupsRemaining;
    u8 *infoBytes;
    *(u32 *)(decoder + ADXB_INFO_VALUE) = 0;
    *(s16 *)(decoder + ADXB_INFO_FIELD_18) = 0;
    *(s16 *)(decoder + ADXB_INFO_FIELD_1C) = ADXB_INFO_UNSET;
    *(s16 *)(decoder + ADXB_INFO_FIELD_1E) = ADXB_INFO_UNSET;
    infoBytes = decoder + ADXB_INFO_BYTES;
    groupsRemaining = 4;
    do {
        infoBytes[0] = zero;
        infoBytes[1] = zero;
        infoBytes[2] = zero;
        infoBytes[3] = zero;
        infoBytes += 4;
    } while (--groupsRemaining != 0);
}
#pragma opt_propagation on
void *func_0212965c(void);
void func_02129d80(u8 *);
/* Allocate an ADXB decoder slot and install its output buffer callbacks. */
u8 *func_02129cac(u32 outputConfig38, u32 outputBuffer, u32 outputCapacity, u32 outputConfig44) {
    s32 slot;
    u8 *decoder;
    for (slot = 0; slot < ADXB_DECODER_COUNT; slot++) {
        if (*(s16 *)((u8 *)data_021735a4 + slot * ADXB_DECODER_SIZE) == 0) break;
    }
    if (slot == ADXB_DECODER_COUNT) return NULL;
    decoder = (u8 *)data_021735a4 + slot * ADXB_DECODER_SIZE;
    func_02013878(decoder, 0, ADXB_DECODER_SIZE);
    *(s16 *)decoder = 1;
    *(void **)(decoder + ADXB_CORE_DECODER) = func_0212965c();
    if (*(void **)(decoder + ADXB_CORE_DECODER) == NULL) { func_02129d80(decoder); return NULL; }
    *(u32 *)(decoder + ADXB_OUTPUT_CONFIG_38) = outputConfig38;
    *(u32 *)(decoder + ADXB_OUTPUT_BUFFER) = outputBuffer;
    *(u32 *)(decoder + ADXB_OUTPUT_CAPACITY) = outputCapacity;
    *(u32 *)(decoder + ADXB_OUTPUT_CONFIG_44) = outputConfig44;
    *(void **)(decoder + ADXB_QUERY_OUTPUT_CALLBACK) = (void *)func_02129c20;
    *(void **)(decoder + ADXB_QUERY_OUTPUT_CONTEXT) = decoder;
    *(void **)(decoder + ADXB_COMMIT_OUTPUT_CALLBACK) = (void *)func_02129c50;
    *(void **)(decoder + ADXB_COMMIT_OUTPUT_CONTEXT) = decoder;
    func_02129c6c(decoder);
    return decoder;
}

void func_02129d80(u8 *decoder) {
    /* Release the ADX decoder's job state and clear its pool slot. */
    if (decoder == NULL) {
        return;
    }
    {
        void *jobState = *(void **)(decoder + 8);
        *(void **)(decoder + 8) = NULL;
        func_02129798(jobState);
    }
    func_02013878(decoder, 0, ADXB_DECODER_SIZE);
    *(u16 *)(decoder + 0) = 0;
}

void func_02129724(void *,void *,void *);
void func_0212976c(void *,s32,s32,s32);
s32 func_0212a2dc(u8 *,u32,s16 *,s16 *,s16 *);
/* Parse an ADX or AHX header, initialize decoder and encryption parameters, and reset stream counters. */
s32 func_02129db4(void *decoderHandle,void *headerData,u32 headerSize) {
u8 *decoder=decoderHandle; u32 loopStarts,loopEnds; s16 ahxKeyParameters[4]; s16 headerBytes,keySeed,keyMultiplier,keyIncrement;
s32 zero=0;
if(((u32)headerData&1)&&!func_02129bc8()){func_0212be08(data_02156a84,data_02156aa4);return -1;}
*(s16*)(decoder+2)=1;
if(func_0212b5ac(headerData,headerSize,&headerBytes,decoder+ADXB_HEADER_ENCODING,decoder+ADXB_HEADER_SAMPLE_BITS,decoder+ADXB_HEADER_BLOCK_BYTES,decoder+ADXB_HEADER_CHANNELS,decoder+ADXB_HEADER_SAMPLE_RATE,decoder+ADXB_HEADER_SAMPLE_COUNT,decoder+ADXB_HEADER_SAMPLES_PER_BLOCK)<0)return 0;
if(*(s8*)(decoder+ADXB_HEADER_ENCODING)>4){
if(!*(u32*)(decoder+ADXB_AHX_DECODER)){func_0212be08(data_02156ac4,data_02156ae4);return -1;}
decoder[ADXB_HEADER_SAMPLE_BITS]=8;decoder[ADXB_HEADER_BLOCK_BYTES]=*(s8*)(decoder+ADXB_HEADER_CHANNELS)*192;*(u32*)(decoder+ADXB_HEADER_SAMPLES_PER_BLOCK)=96;
*(s16*)(decoder+0x98)=10;
*(s16*)(decoder+0x1c)=zero;*(s16*)(decoder+0x24)=zero;*(s16*)(decoder+0x26)=zero;
*(u32*)(decoder+0x20)=zero;*(u32*)(decoder+0x28)=zero;*(u32*)(decoder+0x2c)=zero;*(u32*)(decoder+0x30)=zero;*(u32*)(decoder+0x34)=zero;*(u32*)(decoder+0x88)=zero;
if(func_0212b72c(headerData,headerSize,decoder+ADXB_HEADER_VERSION,decoder+ADXB_HEADER_REVISION)<0)return 0;
ahxKeyParameters[0]=zero;
if(func_0212a2dc(decoder,*(u32*)(decoder+ADXB_HEADER_SAMPLE_COUNT),&ahxKeyParameters[1],&ahxKeyParameters[2],&ahxKeyParameters[3])<0)return -1;
if(*(void (**)(void *,void *))(data_0217358c+20))
(*(void (**)(void *,void *))(data_0217358c+20))(*(void**)(decoder+ADXB_AHX_DECODER),ahxKeyParameters);
}else{
if(func_0212b72c(headerData,headerSize,decoder+ADXB_HEADER_VERSION,decoder+ADXB_HEADER_REVISION)<0)return 0;
if(func_0212a2dc(decoder,*(u32*)(decoder+ADXB_HEADER_SAMPLE_COUNT),&keySeed,&keyMultiplier,&keyIncrement)<0)return -1;
func_0212976c(*(void**)(decoder+8),keySeed,keyMultiplier,keyIncrement);
if(func_0212b69c(headerData,headerSize,decoder+0x1c)<0)return 0;
if(func_0212b7ac(headerData,headerSize,&loopStarts,&loopEnds)<0)return 0;
func_02129708(*(void**)(decoder+8),*(s32*)(decoder+ADXB_HEADER_SAMPLE_RATE),*(s16*)(decoder+0x1c));
func_02129724(*(void**)(decoder+8),&loopStarts,&loopEnds);
func_0212b8e0(headerData,headerSize,decoder+0x20,decoder+0x24,decoder+0x26,decoder+0x28,decoder+0x2c,decoder+0x30,decoder+0x34);
func_0212bad8(headerData,headerSize,decoder+0xc4,decoder+0xc8,decoder+0xd8,decoder+0xda);
*(s16*)(decoder+0x98)=zero;
}
*(s32*)(decoder+0x50)=*(s8*)(decoder+ADXB_HEADER_CHANNELS);
*(s32*)(decoder+0x54)=*(s8*)(decoder+ADXB_HEADER_BLOCK_BYTES);
*(s32*)(decoder+0x58)=*(s32*)(decoder+ADXB_HEADER_SAMPLES_PER_BLOCK);
*(u32*)(decoder+0x5c)=*(u32*)(decoder+0x3c);
*(u32*)(decoder+0x60)=*(u32*)(decoder+0x40);
*(u32*)(decoder+0x64)=*(u32*)(decoder+0x44);
*(u32*)(decoder+0x8c)=0;
return headerBytes;
}

void func_0212a0d0(u8 *arg0) {
    s16 v = *(s16 *)(arg0 + 0x9a);
    *(s16 *)(arg0 + 0x98) = v;
    func_0212a0e4(arg0, v);
}

/* Reset an ADXB decoder to default stereo PCM parameters and clear stream counters. */
void func_0212a0e4(u8 *decoder) {
    *(u16 *)(decoder+2)=1;
    *(u32 *)(decoder+ADXB_HEADER_SAMPLE_RATE)=48000;
    *(u8 *)(decoder+ADXB_HEADER_CHANNELS)=2;
    *(u8 *)(decoder+ADXB_HEADER_SAMPLE_BITS)=16;
    *(u32 *)(decoder+ADXB_HEADER_SAMPLE_COUNT)=2147483647;
    *(u8 *)(decoder+ADXB_HEADER_BLOCK_BYTES)=127;
    *(u32 *)(decoder+ADXB_HEADER_SAMPLES_PER_BLOCK)=1024;
    *(u32 *)(decoder+80)=2;
    *(u32 *)(decoder+84)=127;
    *(u32 *)(decoder+88)=1024;
    *(u32 *)(decoder+92)=*(u32 *)(decoder+ADXB_OUTPUT_BUFFER);
    *(u32 *)(decoder+96)=*(u32 *)(decoder+ADXB_OUTPUT_CAPACITY);
    *(u32 *)(decoder+100)=*(u32 *)(decoder+ADXB_OUTPUT_CONFIG_44);
    *(u32 *)(decoder+140)=0;
    *(u16 *)(decoder+28)=0;
    *(u16 *)(decoder+36)=0;
    *(u16 *)(decoder+38)=0;
    *(u32 *)(decoder+32)=0;
    *(u32 *)(decoder+40)=0;
    *(u32 *)(decoder+44)=0;
    *(u32 *)(decoder+48)=0;
    *(u32 *)(decoder+52)=0;
    *(u32 *)(decoder+136)=0;
    *(u8 *)(decoder+222)=0;
    *(u8 *)(decoder+223)=0;
}

/* Reset header extension state, validate ADX magic, and parse the supplied header. */
s32 func_0212a180(void *decoder, u8 *headerData, u32 headerSize) {
    u16 magic;
    func_02129c6c(decoder);
    magic = (headerData[0] << 8) | headerData[1];
    if (magic != ADX_HEADER_MAGIC) {
        return -1;
    }
    return func_02129db4(decoder, headerData, headerSize);
}

void func_0212a1c8(u8 *arg0, u32 arg1, u32 arg2) {
    *(u32 *)(arg0 + 0x78) = arg1;
    *(u32 *)(arg0 + 0x7c) = arg2;
}

u32 func_0212a1d4(u8 *arg0) {
    return *(u32 *)(arg0 + 0x3c);
}

s16 func_0212a1dc(u8 *arg0) {
    return *(s16 *)(arg0 + 0x98);
}

u32 func_0212a1e4(u8 *arg0) {
    return *(u32 *)(arg0 + 0x14);
}

/* Return the header channel count, reporting a null decoder as an error. */
s32 func_0212a1ec(u8 *decoder) {
    extern char data_02156b08[];
    extern void func_0212bda8(char *);
    if (decoder != NULL) {
        return *(s8 *)(decoder + ADXB_HEADER_CHANNELS);
    }
    func_0212bda8(data_02156b08);
    return -1;
}

s8 func_0212a210(s8 *a0) {
    return a0[0xd];
}

s32 func_0212a218(void) {
    return 0x10;
}

void *func_0212a220(void *arg0) {
    return *(void **)((u8 *)arg0 + 0x10);
}

s32 func_0212a228(s32 *arg0) {
    return arg0[6];
}

s32 func_0212a230(s16 *arg0) {
    return arg0[0x12];
}

s32 func_0212a238(s32 *arg0) {
    return arg0[10];
}

u32 func_0212a240(u32 *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    return arg0[0xb];
}

extern void func_02129624(void);
extern void func_02129a50(void);
u32 func_0212a250(u8 *arg0) {
    return *(u32 *)(arg0 + 0x30);
}

s32 func_0212a258(s32 *arg0) {
    return arg0[13];
}

s32 func_0212a260(s32 *arg0) {
    return arg0[0x31];
}

s32 func_0212a268(s16 *arg0) {
    return arg0[0x6c];
}

s16 func_0212a270(u8 *a0, s32 a1) {
    return *(s16 *)(a0 + a1 * 2 + 0xda);
}

/* Save predictor history and encryption state from the decoder's current job. */
void func_0212a27c(u8 *decoder) {
    extern void func_02129748(void *, void *, void *);
    extern void func_0212977c(void *, void *, void *, void *);
    func_02129748(*(void **)(decoder + ADX_STREAM_JOB), decoder + ADXB_SAVED_HISTORY_RECENT, decoder + ADXB_SAVED_HISTORY_OLDER);
    func_0212977c(*(void **)(decoder + ADX_STREAM_JOB), decoder + ADXB_SAVED_KEY, decoder + ADXB_SAVED_KEY_MULTIPLIER, decoder + ADXB_SAVED_KEY_INCREMENT);
}

/* Restore saved predictor history and encryption state to the current decode job. */
void func_0212a2ac(u8 *decoder) {
    extern void func_02129724(void *, void *, void *);
    extern void func_0212976c(void *, s32, s32, s32);
    func_02129724(*(void **)(decoder + ADX_STREAM_JOB), decoder + ADXB_SAVED_HISTORY_RECENT, decoder + ADXB_SAVED_HISTORY_OLDER);
    func_0212976c(*(void **)(decoder + ADX_STREAM_JOB), *(s16 *)(decoder + ADXB_SAVED_KEY), *(s16 *)(decoder + ADXB_SAVED_KEY_MULTIPLIER), *(s16 *)(decoder + ADXB_SAVED_KEY_INCREMENT));
}

/* Resolve ADX/AHX encryption keys, rejecting keyed streams in the old format. */
s32 func_0212a2dc(u8 *decoder, u32 sampleCount, s16 *keySeed, s16 *keyMultiplier, s16 *keyIncrement) {
    s8 sampleCountText[16];
    if (data_02156a80 == 0) {
        if (decoder[ADXB_HEADER_VERSION] < 4) { *keySeed=0; *keyMultiplier=0; *keyIncrement=0; goto done; }
        if (decoder[ADXB_HEADER_REVISION] >= 16) {
            func_02132c40(sampleCountText,16,data_02156b30,sampleCount);
            func_02129a6c(sampleCountText,8,keySeed,keyMultiplier,keyIncrement);
            goto done;
        }
        if (decoder[ADXB_HEADER_REVISION] >= 8) {
            if (*(s16 *)(decoder+0xa0)==0 && *(s16 *)(decoder+0xa2)==0 && *(s16 *)(decoder+0xa4)==0) {
                *(s16 *)(decoder+0xa0)=*(s16 *)data_0217358c;
                *(s16 *)(decoder+0xa2)=*(s16 *)(data_0217358c+2);
                *(s16 *)(decoder+0xa4)=*(s16 *)(data_0217358c+4);
            }
            *keySeed=*(s16 *)(decoder+0xa0); *keyMultiplier=*(s16 *)(decoder+0xa2); *keyIncrement=*(s16 *)(decoder+0xa4);
            goto done;
        }
        *keySeed=0; *keyMultiplier=0; *keyIncrement=0; goto done;
    }
    if (decoder[ADXB_HEADER_VERSION] < 4) {
        if (*(s16 *)(decoder+0xa0)==0 && *(s16 *)(decoder+0xa2)==0 && *(s16 *)(decoder+0xa4)==0 && *(s16 *)data_0217358c==0 && *(s16 *)(data_0217358c+2)==0 && *(s16 *)(data_0217358c+4)==0) { *keySeed=0; *keyMultiplier=0; *keyIncrement=0; return 0; }
        *keySeed=-4096; *keyMultiplier=-32548; *keyIncrement=32767;
        func_0212bda8(data_02156b38);
        return -1;
    }
    if (*(s16 *)(decoder+0xa0)==0 && *(s16 *)(decoder+0xa2)==0 && *(s16 *)(decoder+0xa4)==0) {
        *(s16 *)(decoder+0xa0)=*(s16 *)data_0217358c;
        *(s16 *)(decoder+0xa2)=*(s16 *)(data_0217358c+2);
        *(s16 *)(decoder+0xa4)=*(s16 *)(data_0217358c+4);
    }
copy:
    *keySeed=*(s16 *)(decoder+0xa0); *keyMultiplier=*(s16 *)(decoder+0xa2); *keyIncrement=*(s16 *)(decoder+0xa4);
done:
    return 0;
}

extern char data_02156b08[];
extern void func_0212bda8(char *);
extern void func_02129748(void *, void *, void *);
extern void func_0212977c(void *, void *, void *, void *);
extern void func_02129724(void *, void *, void *);
extern void func_0212976c(void *, s32, s32, s32);
void func_0212a4a4(u8 *arg0, s32 arg1) {
    if (arg1 == 0) {
        *(s32 *)(arg0 + 0xac) = 0;
    } else {
        *(s32 *)(arg0 + 0xac) = 1;
    }
}

extern u64 _s32_div_f(s32, s32);

s32 func_0212a4b8(s32 *arg0) {
    return arg0[1];
}

/* Set the encoded input buffer, compute its block count, and reset decoder progress. */
void func_0212a4c0(u8 *decoder, s32 inputBufferAddress, s32 inputByteCount) {
    if (*(s16 *)(decoder + ADXB_DECODE_MODE) == 0) {
        *(s32 *)(decoder + ADXB_INPUT_BUFFER) = inputBufferAddress;
        *(s32 *)(decoder + ADXB_INPUT_BLOCK_COUNT) = _s32_div_f(inputByteCount, *(s8 *)(decoder + ADXB_HEADER_BLOCK_BYTES));
        *(s32 *)(decoder + 0x74) = 0;
    } else {
        *(s32 *)(decoder + ADXB_INPUT_BUFFER) = inputBufferAddress;
        *(s32 *)(decoder + ADXB_INPUT_BLOCK_COUNT) = _s32_div_f(inputByteCount, (*(s8 *)(decoder + ADXB_HEADER_SAMPLE_BITS) / 8) * *(s8 *)(decoder + ADXB_HEADER_CHANNELS));
        *(s32 *)(decoder + 0x74) = 0;
    }
    *(s32 *)(decoder + ADXB_DECODED_SAMPLES) = 0;
    *(s32 *)(decoder + ADXB_DECODED_BYTES) = 0;
    *(s32 *)(decoder + 0xe8) = 0;
    *(s32 *)(decoder + 0xe4) = 0;
}

extern u64 _s32_div_f(s32, s32);
extern void func_0212984c(void *);
extern void func_02129878(void *);
void func_0212a528(u8 *arg0) {
    if (*(s32 *)(arg0 + 0x4) == 0) {
        *(s32 *)(arg0 + 0x4) = 1;
    }
}

void func_0212a53c(u8 *arg0) {
    func_0212984c(*(void **)(arg0 + 0x8));
    *(s32 *)(arg0 + 0x4) = 0;
}

void func_0212a558(u8 *decoder) {
    /* Release a completed decode job and reset the output buffer position and state. */
    if (*(s32 *)(decoder + ADX_STREAM_STATE) == ADX_STREAM_BLOCK_READY) {
        func_02129878(*(void **)(decoder + ADX_STREAM_JOB));
        *(s32 *)(decoder + ADXB_OUTPUT_BUFFER_POSITION) = 0;
        *(s32 *)(decoder + ADX_STREAM_STATE) = 0;
    }
}

s32 func_0212a584(s32 *arg0) {
    return arg0[0x25];
}

void *func_0212a58c(u8 *arg0) {
    return *(void **)(arg0 + 0x90);
}

#pragma scheduling off
/* Configure one PCM output region at the write position and start the decode job. */
void func_0212a594(u8 *decoder, u32 sampleCount) {
    u8 *coreDecoder = *(u8 * volatile *)(decoder + ADXB_CORE_DECODER);
    u32 outputAddress = *(u32 *)(decoder + ADX_STREAM_PCM_BUFFER) + *(volatile u32 *)(decoder + ADX_STREAM_WRITE_POSITION) * 2;
    func_021297c0(coreDecoder, *(u32 *)(decoder + ADXB_INPUT_BUFFER), sampleCount, outputAddress, 0);
    func_02129830(coreDecoder);
}
#pragma scheduling on
void func_0212a5d4(u8 *decoder, u32 sampleCount) {
    /* Configure two PCM output regions and start the core decoder. */
    u8 *coreDecoder = *(u8 **)(decoder + ADXB_CORE_DECODER);
    u32 firstOutput = *(u32 *)(decoder + ADX_STREAM_PCM_BUFFER) + *(u32 *)(decoder + ADX_STREAM_WRITE_POSITION) * 2;
    u32 secondOutput = firstOutput + *(u32 *)(decoder + 0x64) * 2;
    func_021297f8(coreDecoder, *(u32 *)(decoder + ADXB_INPUT_BUFFER), sampleCount * 2, firstOutput, secondOutput);
    func_02129830(coreDecoder);
}

#pragma scheduling off
