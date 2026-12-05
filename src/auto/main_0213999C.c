/* 26 functions from 0x02138E00 to 0x02139CDC (main), found by ds-decomp. */
#include "common.h"
#include "audio_synthesis.h"
#include "audio_container.h"
typedef struct {
 u8 pad0; u8 state; u8 flag2; u8 pad3[5];
 u32 field8; u8 padc[0x54]; s16 field60; u8 pad62[0x46];
 u8 flaga8; u8 pada9[3]; u32 fieldac, fieldb0, fieldb4, fieldb8, fieldbc;
} State_02139be8;
extern char data_0215ccac[];
extern char data_0215ccd8[];

extern char data_0215cab0[];
extern char data_0215cae0[];
extern char data_0215cb10[];
extern char data_0215cb40[];
extern char data_0215cb70[];
extern char data_0215cba0[];
extern char data_0215cbd4[];
extern char data_0215cc04[];
extern void func_02126c20(const char *);
extern void *func_02138fd0(void *, s32);
extern void *func_02138f34(void *, s32);
extern void func_02130880(void *, u8 *, u32);
extern void func_021309c8(void *);
extern s32 func_02126c88(void *);
extern void func_021396e8(u8 *, u32);
extern void func_02126c98(void *, s32);
extern void func_02126cb0(void *, u32, u32, u32, u32);
extern void func_02126e50(void *, void *, void *, s32);
extern void func_02126e60(void *, void *, void *, s32);
extern void func_02139a9c();
extern void func_02126c00(void);
extern void func_02126c0c(void);
extern void func_0213937c(void *, void *);
extern void func_02139450(u8 *, u8 *, s32, u8);
extern void func_02126c00(void);
extern void func_02126c0c(void);
extern void func_02139804(void *);
extern void func_021398d0(void *);
extern void func_0213999c(u8 *, u8 *);
extern char data_0215cc64[];
extern void (*data_0215cc6c[])(void *, s32, void *);
extern s32 func_020138b8(const void *, const void *, u32);
extern u32 func_02126c90(void *);
extern void func_02130b48(s32, s32, void *);
typedef void (*Fn3)(void *, s32, u32);
typedef void (*Fn2)(void *, s32);
typedef struct { u8 pad[0x38]; Fn3 f38; } Vt3;
typedef struct { u8 pad[0x30]; Fn2 f30; } Vt2;

extern void func_0212a9f4(void);
extern void func_02139be8(u32, u32, u32);
extern void func_0212a9f8(void);

extern void func_02126d40(void *);

/* Apply the slot's faded volume and sound-wide offsets to its player or individual channels. */
void func_0213999c(u8 *sound, u8 *slot) {
    s32 channel;
    void *fader = *(void **)(slot + ACS_SOUND_SLOT_FADER);
    if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 1) {
        for (channel = 0; channel < *(s32 *)(sound + ACS_SOUND_CHANNEL_COUNT); channel++) {
            s32 volume = *(s32 *)(sound + ACS_SOUND_VOLUME_OFFSET) + ((*(s32 **)(sound + ACS_SOUND_CHANNEL_VOLUMES))[channel] + (s32)func_02126c90(fader));
            void *player = *(void **)slot;
            (*(void (**)(void *, s32, s32))(*(u8 **)player + ACS_SOUND_PLAYER_CHANNEL_VOLUME_METHOD))(player, channel, volume);
        }
    } else {
        s32 fadedVolume = func_02126c90(fader);
        void *player = *(void **)slot;
        (*(void (**)(void *, s32))(*(u8 **)player + ACS_SOUND_PLAYER_VOLUME_METHOD))(
            player, *(s32 *)(sound + ACS_SOUND_VOLUME_OFFSET) + fadedVolume);
    }
}

/* Report completion only after playback stops and every slot's volume fade becomes idle. */
s32 func_02139a34(u8 *sound) {
    s32 slotIndex;
    s32 complete = 0;
    if (*(s32 *)(sound + ACS_SOUND_PLAYING) == 1) {
        return complete;
    }
    for (slotIndex = 0; slotIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); slotIndex++) {
        if (func_02126c88(*(void **)(sound + ACS_SOUND_SLOTS + ACS_SOUND_SLOT_FADER + slotIndex * ACS_SOUND_SLOT_BYTES)) != 0) {
            break;
        }
    }
    if (slotIndex == *(s32 *)(sound + ACS_SOUND_SLOT_COUNT)) {
        complete = 1;
    }
    return complete;
}

void func_02139a9c(void *arg0, void *arg1) {
    if (arg0 != NULL) {
        void (*f)(void *, void *) = *(void (**)(void *, void *))((u8 *)arg0 + 0xe0);
        if (f != NULL) {
            f(arg0, arg1);
        }
    }
}

/* Find the first RIFF signature and return its byte offset truncated to 16 bits. */
s32 func_02139ab8(u8 *buffer, s32 byteCount, u16 *markerOffset) {
    s32 offset;
    s32 foundOffset = AUDIO_RIFF_SEARCH_NOT_FOUND;

    for (offset = 0; offset < byteCount - 3; offset++) {
        if (func_020138b8(buffer + offset, data_0215cc64, AUDIO_RIFF_SIGNATURE_BYTES) == 0) {
            foundOffset = (offset < AUDIO_RIFF_SEARCH_NOT_FOUND) ? offset : AUDIO_RIFF_SEARCH_NOT_FOUND;
            break;
        }
    }
    if (foundOffset != AUDIO_RIFF_SEARCH_NOT_FOUND) {
        *markerOffset = foundOffset;
        return 0;
    }
    *markerOffset = 0;
    return -1;
}

/* Transform subband values into the channel ring and window them into 32 PCM16 samples. */
void func_02139b34(u8 *workspace, s32 subbandAddress, s32 channel, void *pcmOutput) {
    s32 cursor = (*(s32 *)(workspace + channel * 4 + AUDIO_SYNTHESIS_CURSOR) - AUDIO_SYNTHESIS_BLOCK_SAMPLES) & AUDIO_SYNTHESIS_RING_MASK;
    u8 *ring = workspace + AUDIO_SYNTHESIS_RING + (channel << AUDIO_SYNTHESIS_RING_BYTE_SHIFT);
    u8 *transformOutput = ring + cursor * 2;
    s32 transformTableAddress;
    *(s32 *)(workspace + channel * 4 + AUDIO_SYNTHESIS_CURSOR) = cursor;
    transformTableAddress = *(s32 *)(workspace + AUDIO_SYNTHESIS_TRANSFORM_TABLE);
    if ((subbandAddress & AUDIO_SYNTHESIS_ALIGNMENT_MASK) != 0 || (transformTableAddress & AUDIO_SYNTHESIS_ALIGNMENT_MASK) != 0) {
        while (1) {
        }
    }
    AudioSynthesis_Transform32(subbandAddress, transformTableAddress, transformOutput);
    data_0215cc6c[*(s32 *)((u8 *)workspace + AUDIO_SYNTHESIS_CURSOR + channel * 4) >> AUDIO_SYNTHESIS_PHASE_SHIFT](ring + *(s32 *)((u8 *)workspace + AUDIO_SYNTHESIS_CURSOR + channel * 4) * 2, *(u32 *)(workspace + AUDIO_SYNTHESIS_WINDOW_TABLE), pcmOutput);
}

/* Start playback of an AFS archive entry between the ADX synchronization hooks. */
void func_02139bbc(u32 player, u32 archiveId, u32 entryId) {
    func_0212a9f4();
    func_02139be8(player, archiveId, entryId);
    func_0212a9f8();
}

void func_0212824c(void *);
void func_0212bda8(const char *);
void func_0212be08(const char *, const char *);
void func_0212bf38(u32,u32,void *,s32);
s32 func_0212e5d4(u32,u32,u32,u32 *,u32 *,u32 *);
void func_02128880(void *,s32);
#pragma push
#pragma optimization_level 4
