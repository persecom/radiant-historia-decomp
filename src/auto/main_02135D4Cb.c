/* 35 functions from 0x02134F44 to 0x02135F40 (main), found by ds-decomp. */
#include "common.h"

extern u8 data_021759b4[256];
extern u32 data_021759ac[2];
extern void func_02013878(void *, s32, u32);
extern void func_0213689c(void *);
extern s32 func_02134c94(u8 *);
extern void func_02134f44(u8 *);
extern s32 func_02134edc(u8 *);
extern s32 func_02136930(void *);
extern void func_02134cb4(u8 *, s32, s32);
extern s32 func_02135920();
extern s32 func_02135960(u8 *, s32, s32);
extern void func_02135984(u8 *, s32, s32);
extern u32 data_02175ab8[104];
typedef struct { u8 pad[0x26]; u16 f26; u16 f28; u8 tail[0xa]; } Rec02135d4c;
extern void func_021147e8(void *, s32, s32);
extern void func_0211470c(void *);
extern void func_02135f0c(void *, u16 *, u16 *);

typedef struct {
    s8 field_0;
    u8 field_1[0xab];
} Unk_021756d8;
extern Unk_021756d8 data_021756d8[4];

extern void func_0213807c(void);
void func_02013858(void *,void *,s32);
void func_0212761c(s16 *,s32,s16 *,s32);
u16 func_02135f7c(u8 *,u32,u16 *);
void func_02136138(void *,void *,u16);
void func_02135abc(u8 *,s16 *,s32);
void func_02135b1c(u8 *,s16 *,s32,s16 **);
void func_02137f80(void *,s32,void *,void *);
#pragma push
#pragma optimization_level 3

#pragma pop

extern u8 data_0215be8c[];
extern s16 func_02135d94(u8 *);
extern void func_02135c8c(void *);
extern s32 func_02135e18(void *, s32);

extern void func_0212a9dc(void);
extern void func_0212a9e8(void);
extern void func_02114728(u8 *, s16);

#pragma opt_lifetimes off

extern void func_02114794(u8 *, s32, s32);

#pragma opt_common_subs off

#pragma opt_common_subs on

#pragma push
#pragma scheduling off

#pragma pop

extern void func_0213808c(void);

extern void func_02016e88(void *, void *, s32);
extern void func_02135d4c(s32, u16);
extern void func_02135d24(u16);
extern s32 data_02175ab4;

extern void *memset(void *, int, unsigned long);

#pragma push
#pragma opt_propagation off

#pragma pop

s16 func_02135d94(u8 *arg0) {
    return *(s16 *)(arg0 + 0x26);
}

/* Reserve an RNA voice and assign its channel's ring buffer. */
u8 *func_02135d9c(s32 channelIndex, s32 bufferAddress, u16 channelId) {
    s32 slot;
    u8 *voice;
    for (slot = 0; slot < RNA_VOICE_COUNT; slot++) {
        if (*(u16 *)((u8 *)data_02175ab8 + slot * RNA_VOICE_SIZE) == 0) {
            break;
        }
    }
    if (slot == RNA_VOICE_COUNT) {
        return NULL;
    }
    voice = (u8 *)data_02175ab8 + slot * RNA_VOICE_SIZE;
    *(u32 *)(voice + RNA_VOICE_BUFFER) = channelIndex * RNA_RING_BUFFER_BYTES + bufferAddress;
    *(u32 *)(voice + RNA_VOICE_TIMER) = RNA_VOICE_INITIAL_TIMER;
    *(u16 *)(voice + RNA_VOICE_BUFFER_SIZE) = RNA_RING_BUFFER_BYTES;
    *(u16 *)(voice + RNA_VOICE_ALLOCATED) = 1;
    *(u16 *)(voice + RNA_CHANNEL_ID) = channelId;
    *(u32 *)(voice + RNA_VOICE_BUFFER_POSITION) = 0;
    return voice;
}

s32 func_0201f884(s32);
s32 func_02020888(s32,s32);
s32 func_020203d4(s32,s32);
s32 func_0201ff0c(s32);
/* Select the RNA voice's rate-conversion step and rounded hardware timer period. */
s32 func_02135e18(void *voicePtr, s32 sampleRate) {
    u8 *voice = voicePtr;
    if (voice == NULL) return 0;
    if (*(s16 *)(voice + RNA_VOICE_RATE_CONVERSION)) {
        if (sampleRate == RNA_VOICE_RATE_UNIT) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 1; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else if (sampleRate == RNA_VOICE_RATE_UNIT * 2) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 2; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else if (sampleRate == RNA_VOICE_RATE_UNIT * 3) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 3; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else if (sampleRate == RNA_VOICE_RATE_UNIT * 4) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 4; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else if (sampleRate == RNA_VOICE_RATE_UNIT * 5) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 5; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else if (sampleRate == RNA_VOICE_RATE_UNIT * 6) { *(s16 *)(voice + RNA_VOICE_RATE_STEP) = 6; sampleRate = RNA_DEFAULT_SAMPLE_RATE; }
        else *(s16 *)(voice + RNA_VOICE_RATE_STEP) = RNA_VOICE_FULL_RATE_STEP;
    } else *(s16 *)(voice + RNA_VOICE_RATE_STEP) = RNA_VOICE_FULL_RATE_STEP;
    *(s32 *)(voice + RNA_VOICE_TIMER) = func_0201ff0c(func_020203d4(RNA_HALF_FLOAT_BITS, func_02020888(RNA_TIMER_CLOCK_FLOAT_BITS, func_0201f884(sampleRate))));
    return sampleRate;
}

/* Snapshot the voice ring buffer's free and queued byte counts with interrupts masked. */
void func_02135f0c(void *voice, u16 *freeBytesOut, u16 *queuedBytesOut) {
    u16 savedInterruptMasterEnable = *(volatile u16 *)PCM_REG_IME;
    *(volatile u16 *)PCM_REG_IME = 0;
    *freeBytesOut = *(u16 *)((u8 *)voice + RNA_VOICE_FREE_BYTES);
    *queuedBytesOut = *(u16 *)((u8 *)voice + RNA_VOICE_QUEUED_BYTES);
    (void)*(volatile u16 *)PCM_REG_IME;
    *(volatile u16 *)PCM_REG_IME = savedInterruptMasterEnable;
}

