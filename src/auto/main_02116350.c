/* 54 functions from 0x02116350 to 0x02117304 (main), found by ds-decomp. */
#include "common.h"

typedef struct {
 u8 pad[0x118];
 s32 b0:1; s32 b1:1; s32 b2:1; s32 b3:1;
 s32 unk11c, unk120;
 u8 pad124[0x30];
 void **unk154;
 s32 unk158, unk15c, unk160, unk164;
 u8 pad168[0x14];
} SndStrmPlayer;
extern SndStrmPlayer data_0216cb40[4];
extern s16 data_0213e51c[128];
void func_021146b8(void *);
void func_02114728(void *, s32);
void func_0211677c(void *);
s32 func_02116794(void *);

extern void func_02116ad8();
extern u32 data_0216e21c;
extern u8 data_0216e220[12];
extern void *func_021169cc(void *, const void *);
extern void func_021167ac(void *, u16);
extern u8 data_0216cb1c[12];
extern u8 data_0216e1f8[24];
extern u8 data_0216e210[12];
extern u8 *data_0216cb10[3];
extern s32 data_02155dc4[54];
extern void *func_02116958(void *, void *);
void func_0211645c(u8 *arg0);
void func_021164e0(u8 *arg0);
void func_02116578(u8 *arg0);
void func_021165e0(u8 *arg0);
void func_02116604(void *arg0, void *arg1);
void func_02116674(void *arg0);
void func_02116720(s32 *arg0, s32 arg1, s32 arg2);
s32 func_02116748(s32 *arg0);
extern void func_021167f0(void *, void *);
extern void linked_list_remove(void *, void *);
extern s32 func_02008128(void);
extern void func_0200813c(s32);
#pragma optimization_level 3
void func_02116350(void) {
    /* Start ready streams, advance volume fades, and stop finished or faded-out players. */
    SoundStreamPlayerState *player;
    s32 playerIndex;
    for (playerIndex = 0; playerIndex < SOUND_STREAM_PLAYER_COUNT; playerIndex++) {
        player = &((SoundStreamPlayerState *)data_0216cb40)[playerIndex];
        s32 decibels;
        if (!player->active) continue;
        if (!player->unk_11c) { func_021164e0((u8 *)player); continue; }
        if (player->startPending && player->unk_120) {
            func_021146b8(player); player->playing = 1; player->startPending = 0;
        }
        if (!player->playing) continue;
        func_0211677c((u8 *)player + SOUND_STREAM_VOLUME_FADE_OFFSET);
        decibels = data_0213e51c[player->volume];
        decibels = data_0213e51c[func_02116748((s32 *)((u8 *)player + SOUND_STREAM_VOLUME_FADE_OFFSET)) >> 8] - (-decibels) + data_0213e51c[player->initialVolume];
        if (decibels != player->appliedDecibels) { func_02114728(player, decibels); player->appliedDecibels = decibels; }
        if (!player->stopAfterFade) continue;
        if (!func_02116794((u8 *)player + SOUND_STREAM_VOLUME_FADE_OFFSET)) continue;
        func_021164e0((u8 *)player);
    }
}
#pragma optimization_level 4
void func_0211645c(u8 *arg0) {
    typedef struct {
        u8 pad[0x118];
        s32 b0 : 1;
        s32 b1 : 1;
        s32 b2 : 1;
        s32 b3 : 1;
        u8 pad2[0x38];
        void **unk154;
    } SndStrmPlayer;
    SndStrmPlayer *p = (SndStrmPlayer *)arg0;
    if (p->unk154 != NULL) {
        *p->unk154 = NULL;
        p->unk154 = NULL;
    }
    p->b0 = 0;
    p->b2 = 0;
    p->b1 = 0;
}
