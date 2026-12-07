/* 54 functions from 0x02116350 to 0x02117304 (main), found by ds-decomp. */
#include "common.h"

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

/* Stop immediately when idle or requested, otherwise fade the stream volume to zero. */
void func_02116488(u8 *player, s32 fadeFrames) {
    SoundStreamPlayerStatus *status = (SoundStreamPlayerStatus *)player;
    if (!status->playing) {
        func_021164e0(player);
        return;
    }
    if (fadeFrames == 0) {
        func_021164e0(player);
        return;
    }
    func_02116720(player + SOUND_STREAM_VOLUME_FADE_OFFSET, 0, fadeFrames);
    status->fadingOut = 1;
    *(void **)(player + 0x158) = NULL;
}

/* Stop playback, invoke the stream stop callback, and release queued work under both mutexes. */
void func_021164e0(u8 *player) {
    SoundStreamPlayerStatus *status = (SoundStreamPlayerStatus *)player;
    func_02006afc(data_0216e1f8);
    if (data_0216cb10[1] != NULL) {
        func_02006afc(data_0216cb10[1] + SOUND_STREAM_WORKER_MUTEX);
    }
    if (status->playing) {
        func_0211470c(player);
    }
    if (status->allocated) {
        ((void (*)(u8 *))(*(void **)(player + SOUND_STREAM_STOP_CALLBACK)))(player);
    }
    func_02116578(player);
    func_02006b4c(data_0216e1f8);
    if (data_0216cb10[1] != NULL) {
        func_02006b4c(data_0216cb10[1] + SOUND_STREAM_WORKER_MUTEX);
    }
}

/* Release an allocated stream player, cancel its queued work, and clear its handle. */
void func_02116578(u8 *player) {
    SoundStreamPlayerStatus *status = (SoundStreamPlayerStatus *)player;
    if (!status->allocated) {
        return;
    }
    func_021165e0(player);
    ((void (*)(u8 *))(*(void **)(player + SOUND_STREAM_RELEASE_CALLBACK)))(player);
    func_02116604(data_0216e210, player);
    if (data_0216cb10[1] != NULL) {
        func_02116604(data_0216cb10[1] + SOUND_STREAM_WORKER_QUEUE, player);
    }
    func_0211645c(player);
}

/* Release the stream's channels when its last channel reference is dropped. */
void func_021165e0(u8 *player) {
    if (*(s32 *)(player + SOUND_STREAM_CHANNEL_REFERENCES) == 0) {
        return;
    }
    if (--(*(s32 *)(player + SOUND_STREAM_CHANNEL_REFERENCES)) == 0) {
        func_021144f0(player);
    }
}

void func_02116604(void *workList, void *player) {
    /* Remove this player's queued stream work and return it to the pool with IRQs disabled. */
    s32 savedIrqState = func_02008128();
    u8 *work = func_02116958(workList, NULL);
    while (work != NULL) {
        u8 *nextWork = func_02116958(workList, work);
        if (*(void **)(work + SOUND_STREAM_WORK_PLAYER) == player) {
            linked_list_remove(workList, work);
            func_02116674(work);
        }
        work = nextWork;
    }
    func_0200813c(savedIrqState);
}

/* Return a stream work item to the free pool with interrupts disabled. */
void func_02116674(void *work) {
    s32 interruptState = func_02008128();
    func_021167f0(data_0216cb1c, work);
    func_0200813c(interruptState);
}

/* Clear surround decay when enabled, then stop capture that requires output reset. */
void func_021166a0(void) {
    if (data_02155dc4[0] == 1) {
        func_020097d0(0);
    }
    func_02114a38();
}

/* Return a sequence archive entry when its index and sequence-data offset are valid. */
void *func_021166c8(u8 *archive, s32 entryIndex) {
    u8 *entry;
    if (entryIndex < 0) {
        return NULL;
    }
    if ((u32)entryIndex >= *(u32 *)(archive + SOUND_SEQUENCE_ARCHIVE_COUNT)) {
        return NULL;
    }
    entry = archive + SOUND_SEQUENCE_ARCHIVE_ENTRIES + entryIndex * SOUND_SEQUENCE_ARCHIVE_ENTRY_SIZE;
    if (*(s32 *)entry == SOUND_SEQUENCE_ARCHIVE_ENTRY_ABSENT) {
        return NULL;
    }
    return entry;
}

void func_02116708(s32 *arg0) {
    arg0[1] = 0;
    arg0[0] = 0;
    arg0[3] = 0;
    arg0[2] = 0;
}
