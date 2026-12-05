/* 26 functions from 0x02138E00 to 0x02139CDC (main), found by ds-decomp. */
#include "common.h"
extern char data_0215cc38[];
extern void func_021394f8(u8 *,u8 *,s32,u8);
extern void func_02139784(u8 *);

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
/* Attach AHX decoder workspaces to each player in an initialized ACSSND object. */
void func_02138e00(u8 *sound) {
    s32 playerIndex;
    void *player;
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cab0);
        return;
    }
    if (*(u32 *)(sound + ACS_SOUND_AHX_ENABLED) == 0) {
        func_02126c20(data_0215cae0);
        return;
    }
    for (playerIndex = 0; playerIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); playerIndex++) {
        if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 1) {
            func_02138fd0(sound, playerIndex);
        } else {
            player = func_02138f34(sound, playerIndex);
        }
        func_02130880(player, *(u8 **)(sound + ACS_SOUND_AHX_WORK) + playerIndex * ACS_SOUND_AHX_WORK_PER_PLAYER, ACS_SOUND_AHX_WORK_PER_PLAYER);
    }
}

void func_02138ea4(u8 *sound) {
    /* Detach AHX decoder support from every player in an initialized ACSSND object. */
    s32 playerIndex;
    void *player;
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cb10);
        return;
    }
    if (*(u32 *)(sound + ACS_SOUND_AHX_ENABLED) == 0) {
        func_02126c20(data_0215cb40);
        return;
    }
    for (playerIndex = 0; playerIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); playerIndex++) {
        if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 1) {
            func_02138fd0(sound, playerIndex);
        } else {
            player = func_02138f34(sound, playerIndex);
        }
        func_021309c8(player);
    }
}

/* Return the ADX decoder handle for a valid slot in an initialized ACSSND object. */
void *func_02138f34(void *soundObject, s32 playerIndex) {
    u8 *sound = (u8 *)soundObject;
    void *player;
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cb70);
        return NULL;
    }
    if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 1) {
        return NULL;
    }
    if (playerIndex < 0 || playerIndex >= *(s32 *)(sound + ACS_SOUND_SLOT_COUNT)) {
        return NULL;
    }
    player = ((void **)sound)[playerIndex];
    return (*(void *(**)(void *))(*(u8 **)player + ACS_SOUND_PLAYER_DECODER_METHOD))(player);
}

/* Return the initialized ACSSND object's ADX player count, or zero for alternate players. */
s32 func_02138f98(u8 *sound) {
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cba0);
        return 0;
    }
    if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 1) {
        return 0;
    }
    return *(s32 *)(sound + ACS_SOUND_SLOT_COUNT);
}

/* Return the alternate decoder handle for a valid slot in an initialized ACSSND object. */
void *func_02138fd0(void *soundObject, s32 playerIndex) {
    u8 *sound = (u8 *)soundObject;
    void *player;
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cbd4);
        return NULL;
    }
    if (*(s32 *)(sound + ACS_SOUND_PLAYER_KIND) == 0) {
        return NULL;
    }
    if (playerIndex < 0 || playerIndex >= *(s32 *)(sound + ACS_SOUND_SLOT_COUNT)) {
        return NULL;
    }
    player = ((void **)sound)[playerIndex];
    return (*(void *(**)(void *))(*(u8 **)player + ACS_SOUND_PLAYER_DECODER_METHOD))(player);
}

void func_02139034(u32 *arg0, u32 arg1) {
    arg0[0x33] += arg1;
    arg0[0x34] = 1;
}

void func_0213904c(u32 *arg0) {
    arg0[0x33] = 0;
    arg0[0x34] = 0;
}

/* Apply current slot volumes and poll pending playback and fade completion. */
void func_0213905c(u8 *sound) {
    s32 slotIndex;
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215cc04);
        return;
    }
    func_02126c00();
    if (*(s8 *)(sound + ACS_SOUND_POLL_ACTIVE) == 1) {
        func_02139804(sound);
    }
    for (slotIndex = 0; slotIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); slotIndex++) {
        if (*(s32 *)(sound + ACS_SOUND_APPLY_VOLUME_TO_ALL_SLOTS) == 1 || *(s8 *)(sound + slotIndex * ACS_SOUND_SLOT_BYTES + ACS_SOUND_SLOTS + ACS_SOUND_SLOT_STATE) != 0) {
            func_0213999c(sound, sound + ACS_SOUND_SLOTS + slotIndex * ACS_SOUND_SLOT_BYTES);
        }
    }
    func_021398d0(sound);
    func_02126c0c();
}

extern void func_02013878(void *, s32, u32);
/* Reset the ACSSND playback state, two playback records, and default timing values. */
void func_021390fc(u8 *soundState) {
    s32 slot;
    *(u32 *)(soundState + 0x8) = 0;
    *(u32 *)(soundState + 0xc) = 0;
    *(u32 *)(soundState + 0x10) = 0;
    *(u32 *)(soundState + 0x14) = 0;
    for (slot = 0; slot < 2; slot++) {
        u8 *playbackRecord;
        *(u32 *)(soundState + slot * 4) = 0;
        playbackRecord = soundState + 0x18 + slot * 0xc;
        playbackRecord[0] = 0;
        playbackRecord[1] = 0;
        playbackRecord[2] = 0;
        playbackRecord[3] = 0;
        playbackRecord[4] = 0;
        playbackRecord[5] = 0;
        playbackRecord[6] = 0;
        playbackRecord[7] = 0;
        playbackRecord[8] = 0;
        playbackRecord[9] = 0;
        playbackRecord[10] = 0;
        playbackRecord[11] = 0;
    }
    func_02013878(soundState + 0x30, 0, 0x28);
    *(u32 *)(soundState + 0x58) = 0;
    *(u32 *)(soundState + 0x5c) = 0;
    *(u32 *)(soundState + 0x60) = 0;
    *(u32 *)(soundState + 0x64) = 0;
    *(u32 *)(soundState + 0x68) = 0;
    *(u32 *)(soundState + 0x6c) = 0;
    *(u32 *)(soundState + 0x70) = 0;
    *(u32 *)(soundState + 0x74) = 0;
    *(u32 *)(soundState + 0x78) = 0;
    *(u32 *)(soundState + 0x7c) = 0;
    func_02013878(soundState + 0x80, 0, 0x28);
    *(u32 *)(soundState + 0xa8) = 0;
    *(u8 *)(soundState + 0xac) = 0;
    *(u32 *)(soundState + 0xb0) = 0x1e;
    *(u32 *)(soundState + 0xb4) = 0;
    *(u32 *)(soundState + 0xb8) = 0;
    *(u32 *)(soundState + 0xbc) = 0;
    *(u32 *)(soundState + 0xc0) = 0x3c;
    *(u32 *)(soundState + 0xc4) = 0;
    *(u32 *)(soundState + 0xc8) = 0;
    *(u32 *)(soundState + 0xcc) = 0;
    *(u32 *)(soundState + 0xd0) = 0;
    *(u32 *)(soundState + 0xe0) = 0;
    *(u32 *)(soundState + 0xd4) = 0;
    *(u32 *)(soundState + 0xd8) = 0;
    *(u32 *)(soundState + 0xdc) = 0;
}

/* Start an ACSSND sound command, coordinating the current and previous sound slots. */
void func_02139200(u8 *sound, void *command) {
    s32 zero = 0, ready = zero;
    s32 positiveDelay, negativeDelay;
    void *player;
    if (!*(u32 *)(sound + 0x58)) { func_02126c20(data_0215cc38); return; }
    func_02126c00();
    if (*(s32 *)(sound + 0xbc) < 0) { positiveDelay = 0; negativeDelay = -*(s32 *)(sound + 0xbc); }
    else { positiveDelay = *(s32 *)(sound + 0xbc); negativeDelay = 0; }
    if (*(s32 *)(sound + 0xd8) == 1) {
        *(s32 *)(sound + 0xc4) = *(s32 *)(sound + 0xd4);
        *(s32 *)(sound + 0xd8) = zero;
        *(s32 *)(sound + 0xd4) = zero;
    }
    if (*(s32 *)(sound + 0x64)) {
        if (!*(s32 *)(sound + 0x6c)) func_02139784(sound);
        player = *(void **)(sound + *(s32 *)(sound + 0x14) * 12 + 0x18);
        if ((*(s32 (**)(void *))(*(u8 **)player + 0x2c))(player) != 0)
            func_021394f8(sound, sound + 0x18 + *(s32 *)(sound + 0x14) * 12, negativeDelay, 2);
        player = *(void **)(sound + *(s32 *)(sound + 0x14) * 12 + 0x18);
        if ((*(s32 (**)(void *))(*(u8 **)player + 0x2c))(player) == 2)
            func_02139450(sound, sound + 0x18 + *(s32 *)(sound + 0x10) * 12, positiveDelay, 0);
        else func_02139450(sound, sound + 0x18 + *(s32 *)(sound + 0x10) * 12, 0, 0);
        ready = 1;
    } else {
        player = *(void **)(sound + 8);
        if ((*(s32 (**)(void *))(*(u8 **)player + 0x2c))(player) != 0)
            func_021394f8(sound, sound + 0x18 + *(s32 *)(sound + 0x10) * 12, 0, 1);
        else { func_02139450(sound, sound + 0x18 + *(s32 *)(sound + 0x10) * 12, 0, 0); ready = 1; }
    }
    func_02126c0c();
    if (ready == 1) func_0213937c(sound, command);
}

/* Dispatch a source command to the current ACSSND player. */
void func_0213937c(void *sound, void *commandData) {
    u32 *command = commandData;
    void *player;
    switch (command[0]) {
        case 0:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32))(*(u8 **)player + 8))(player, command[1]);
            break;
        case 1:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32))(*(u8 **)player + 12))(player, command[1]);
            break;
        case 2:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32, u32, u32))(*(u8 **)player + 16))(player, command[1], command[8], command[9]);
            break;
        case 3:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32, u32))(*(u8 **)player + 20))(player, command[2], command[3]);
            break;
        case 4:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32, u32))(*(u8 **)player + 24))(player, command[4], command[5]);
            break;
        case 5:
            player = *(void **)((u8 *)sound + ACS_SOUND_CURRENT_PLAYER);
            (*(void (**)(void *, u32, u32))(*(u8 **)player + 28))(player, command[6], command[7]);
            break;
    }
}

/* Start the current player's fade from silence and register fade-in event callbacks. */
void func_02139450(u8 *sound, u8 *slot, s32 delay, u8 action) {
    void *fader = *(void **)(slot + ACS_SOUND_SLOT_FADER);
    void *player;
    func_021396e8(sound, 1);
    player = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
    (*(void (**)(void *, s32))(*(u8 **)player + ACS_SOUND_PLAYER_PLAY_METHOD))(player, 1);
    *(u32 *)(sound + ACS_SOUND_PLAYING) = 1;
    func_02126c98(fader, ACS_SOUND_VOLUME_SILENT);
    func_02126cb0(fader, *(u32 *)(sound + ACS_SOUND_TARGET_VOLUME), *(u32 *)(sound + ACS_SOUND_FADE_IN_DURATION), delay, *(u32 *)(sound + ACS_SOUND_FADE_INTERVAL));
    func_02126e50(fader, (void *)func_02139a9c, sound, 1);
    func_02126e60(fader, (void *)func_02139a9c, sound, 4);
    slot[ACS_SOUND_SLOT_ACTION] = action;
    slot[ACS_SOUND_SLOT_STATE] = 2;
}

extern void func_02126d1c(void *);
void func_021394f8(u8 *sound, u8 *slot, s32 delay, u8 action) {
    /* Fade a sound slot to silence, or stop its player immediately when fading is unavailable. */
    void *fader = *(void **)(slot + ACS_SOUND_SLOT_FADER);
    s32 stop_immediately = 1;
    func_021396e8(sound, 1);
    if (*(void **)(slot + ACS_SOUND_SLOT_PLAYER) != *(void **)(sound + ACS_SOUND_CURRENT_PLAYER) || *(s32 *)(sound + ACS_SOUND_PLAYING) != 1) {
        void *player = *(void **)(slot + ACS_SOUND_SLOT_PLAYER);
        if (((s32 (*)(void *))(*(void **)(*(u8 **)player + ACS_SOUND_PLAYER_STATE_METHOD)))(player) == 2 && *(s32 *)(sound + ACS_SOUND_STOP_MODE) == 0) {
            stop_immediately = 0;
        } else {
            stop_immediately = 1;
        }
    }
    if (stop_immediately == 1) {
        void *player;
        func_02126cb0(fader, (u32)ACS_SOUND_VOLUME_SILENT, 0, 0, 0);
        func_02126e50(fader, (void *)func_02139a9c, sound, 0);
        func_02126e60(fader, (void *)func_02139a9c, sound, 3);
        func_02126d1c(fader);
        player = *(void **)(slot + ACS_SOUND_SLOT_PLAYER);
        ((void (*)(void *))(*(void **)(*(u8 **)player + ACS_SOUND_PLAYER_STOP_METHOD)))(player);
    } else {
        func_02126cb0(fader, (u32)ACS_SOUND_VOLUME_SILENT, *(u32 *)(sound + ACS_SOUND_FADE_OUT_DURATION), delay, *(u32 *)(sound + ACS_SOUND_FADE_INTERVAL));
        func_02126e50(fader, (void *)func_02139a9c, sound, 0);
        func_02126e60(fader, (void *)func_02139a9c, sound, 3);
    }
    if (*(void **)(slot + ACS_SOUND_SLOT_PLAYER) == *(void **)(sound + ACS_SOUND_CURRENT_PLAYER)) {
        if (*(s32 *)(sound + ACS_SOUND_STOP_MODE) == 0 && *(s32 *)(sound + ACS_SOUND_PLAYING) == 1) {
            void *player = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
            ((void (*)(void *, s32))(*(void **)(*(u8 **)player + ACS_SOUND_PLAYER_PLAY_METHOD)))(player, 0);
        }
        *(s32 *)(sound + ACS_SOUND_PLAYING) = 0;
    }
    slot[ACS_SOUND_SLOT_STATE] = 1;
    slot[ACS_SOUND_SLOT_ACTION] = action;
}

/* Schedule a slot volume fade and its start and completion notifications. */
void func_02139664(u8 *sound, u8 *slot, u32 delay, u8 action, u32 targetVolume) {
    void *fader = *(void **)(slot + ACS_SOUND_SLOT_FADER);
    func_021396e8(sound, 1);
    func_02126cb0(fader, targetVolume, *(u32 *)(sound + ACS_SOUND_VOLUME_FADE_DURATION), delay, *(u32 *)(sound + ACS_SOUND_FADE_INTERVAL));
    func_02126e50(fader, (void *)func_02139a9c, sound, ACS_SOUND_VOLUME_FADE_STARTED_EVENT);
    func_02126e60(fader, (void *)func_02139a9c, sound, ACS_SOUND_VOLUME_FADE_FINISHED_EVENT);
    slot[ACS_SOUND_SLOT_ACTION] = action;
    slot[ACS_SOUND_SLOT_STATE] = ACS_SOUND_SLOT_VOLUME_FADING;
}

void func_021396e8(u8 *arg0, u32 arg1) {
    *(u8 *)(arg0 + 0xac) = arg1;
}

/* Execute a slot's deferred restart, stop, or play action after its fade. */
void func_021396f0(u8 *sound, u8 *slot) {
    switch ((s8)slot[ACS_SOUND_SLOT_ACTION]) {
        case ACS_SOUND_ACTION_NONE:
            break;
        case ACS_SOUND_ACTION_RESTART: {
            s32 restartDelay;
            func_02126c00();
            restartDelay = *(s32 *)(sound + ACS_SOUND_RESTART_DELAY) - *(s32 *)(sound + ACS_SOUND_FADE_OUT_DURATION);
            if (*(s32 *)(sound + ACS_SOUND_RESTART_DELAY) <= *(s32 *)(sound + ACS_SOUND_FADE_OUT_DURATION)) {
                restartDelay = 0;
            }
            func_02139450(sound, slot, restartDelay, 0);
            func_02126c0c();
            func_0213937c(sound, sound + ACS_SOUND_COMMAND);
            break;
        }
        case ACS_SOUND_ACTION_STOP: {
            void *player = *(void **)slot;
            (*(void (**)(void *))(*(u8 **)player + ACS_SOUND_PLAYER_STOP_METHOD))(player);
            break;
        }
        case ACS_SOUND_ACTION_PLAY: {
            void *player = *(void **)slot;
            (*(void (**)(void *, s32))(*(u8 **)player + ACS_SOUND_PLAYER_PLAY_METHOD))(player, 1);
            break;
        }
    }
}

void func_02139784(u8 *sound) {
    /* Advance the circular playback slot, retaining the previous player for transitions. */
    s32 slotIndex;
    func_02126c00();
    if (*(s32 *)(sound + ACS_SOUND_STOP_MODE) == 0 && *(s32 *)(sound + ACS_SOUND_PLAYING) == 1) {
        void **player = *(void ***)(sound + ACS_SOUND_CURRENT_PLAYER);
        (*(void (**)(void *, s32))(*(u8 **)player + ACS_SOUND_PLAYER_PLAY_METHOD))(player, 0);
    }
    slotIndex = *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT);
    *(s32 *)(sound + 0x14) = slotIndex;
    slotIndex++;
    *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) = slotIndex;
    if (slotIndex >= *(s32 *)(sound + ACS_SOUND_SLOT_COUNT)) {
        *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) = 0;
    }
    *(void **)(sound + 0xc) = *(void **)(sound + *(s32 *)(sound + 0x14) * ACS_SOUND_SLOT_BYTES + ACS_SOUND_SLOTS);
    *(void **)(sound + ACS_SOUND_CURRENT_PLAYER) = *(void **)(sound + *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) * ACS_SOUND_SLOT_BYTES + ACS_SOUND_SLOTS);
    func_02126c0c();
}

extern void func_02126d40(void *);
/* Advance active sound-slot fades once the current player is ready. */
void func_02139804(void *soundObject) {
    u8 *sound = (u8 *)soundObject;
    s32 slotIndex;
    if (*(s32 *)(sound + ACS_SOUND_STOP_MODE) == 1 || *(s32 *)(sound + ACS_SOUND_UNK_DC) == 1) {
        return;
    }
    if (*(s32 *)(sound + ACS_SOUND_PLAYING) == 1) {
        if (func_02126c88(*(void **)(sound + *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) * ACS_SOUND_SLOT_BYTES + ACS_SOUND_SLOTS + ACS_SOUND_SLOT_FADER)) != AUDIO_GAIN_WAITING) {
            void *player = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
            if (((s32 (*)(void *))(*(void **)(*(u8 **)player + ACS_SOUND_PLAYER_STATE_METHOD)))(player) != ACS_SOUND_PLAYER_READY) {
                return;
            }
            func_0213999c(sound, sound + ACS_SOUND_SLOTS + *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) * ACS_SOUND_SLOT_BYTES);
            player = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
            ((void (*)(void *, s32))(*(void **)(*(u8 **)player + ACS_SOUND_PLAYER_PLAY_METHOD)))(player, 0);
            *(s32 *)(sound + ACS_SOUND_PLAYING) = 0;
        }
    }
    for (slotIndex = 0; slotIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); slotIndex++) {
        u8 *slotBase = sound + slotIndex * ACS_SOUND_SLOT_BYTES;
        if (*(s8 *)(slotBase + ACS_SOUND_SLOTS + ACS_SOUND_SLOT_STATE) != 0) {
            func_02126d40(*(void **)(slotBase + ACS_SOUND_SLOTS + ACS_SOUND_SLOT_FADER));
        }
    }
}

void func_021398d0(void *context) {
    /* Finish faders for stopped players, dispatch slot actions, and notify when all fades end. */
    u8 *sound = context; s32 slotIndex; u8 *slot; void *player, *fader;
    if (*(s8 *)(sound + ACS_SOUND_POLL_ACTIVE) != 1) return;
    for (slotIndex = 0; slotIndex < *(s32 *)(sound + ACS_SOUND_SLOT_COUNT); slotIndex++) {
        slot = sound + ACS_SOUND_SLOTS + slotIndex * ACS_SOUND_SLOT_BYTES;
        player = ((void **)sound)[slotIndex];
        fader = *(void **)(slot + ACS_SOUND_SLOT_FADER);
        if ((*(s32 (**)(void *))(*(u8 **)player + ACS_SOUND_PLAYER_STATE_METHOD))(player) == ACS_SOUND_PLAYER_FINISHED) func_02126d1c(fader);
        if (func_02126c88(fader) == 0 && *(s8 *)(slot + ACS_SOUND_SLOT_STATE) != 0) {
            slot[ACS_SOUND_SLOT_STATE] = 0; func_021396f0(sound, slot);
        }
    }
    if (func_02139a34(sound) != 1) return;
    if (*(void **)(sound + ACS_SOUND_EVENT_CALLBACK)) (*(void (**)(void *, s32))(sound + ACS_SOUND_EVENT_CALLBACK))(sound, ACS_SOUND_FINISHED_EVENT);
    func_021396e8(sound, 0);
}

