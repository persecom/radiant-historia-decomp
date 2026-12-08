/* 54 functions from 0x021251A0 to 0x02126134 (main), found by ds-decomp. */
#include "common.h"
#include "adx_player.h"
extern char data_02156390[], data_021563a0[];
s32 func_0212646c(void *);
void func_02126434(void *);
void func_02126480(void);
void func_021382fc(s32, s32, void (*)(void), void *, void *);
void *func_021264a8(void *, u32);
s32 func_02126504(void *);
void func_021265d4(void *, void *);
void func_02125f64(u8 *);
void func_02126c20(void *);
void func_021260ec(void *, void *);
extern char data_0215640c[48];
extern char data_0215643c[60];
extern char data_02156478[56];

extern void (*const data_02144f70[])(u32, u32, u32);
extern void func_02006dc4(u32, u32);
extern s32 func_02125074(void *);
extern u16 func_02125054(void *, u16);
extern u32 data_02173180[5];
typedef struct {
    u32 f0, f4, f8, fc, f10;
} Header_02173180;

extern void func_0212e610(void);
extern s32 func_02125708(u32 *);
extern s32 func_0212508c(u8 *);
extern u8 data_02173198[];
extern u8 data_02173194;
extern u32 data_021561f4[];
extern void func_02125e68(u32, u32);
extern void **func_02125dc4(void *);
extern s32 func_021269c8(void *);
extern void func_02125e20(void *);
extern void func_02126940(void *, void *);
extern void func_02126970(void *);
extern u8 data_0217319c[];
extern u8 data_02173354[];
extern char data_02156388[];
extern void func_0200baa4(void *);
extern void func_02126998(void *, s32);
extern void func_02015a10(void *, const char *, u32, u32);
extern void func_02008f74(void *, s32, u32);
extern void func_0212e7f0(u32, void *);
extern void func_0212ebd8(void);
extern void func_0212c0b8(void);
extern void func_02126844(void);
extern void func_02126bd0(void);
extern void func_0212e7e4(void *, s32);
extern void func_02134844(s32, s32);
extern u8 data_02156328[];
extern void func_02125e48(void *, void *);
extern void func_02125e64(void);
static inline s32 func_02125e20_check(u8 *p) {
    if (*(u32 *)(p + 0x28) & 0x10) {
        return 1;
    }
    return 0;
}

extern void func_02003ab8(void);

extern void func_02003b98(void);

extern void func_020036b8(void);

extern void func_020035f8(void);

extern void func_02004138(void);
extern void func_02004180(u32, u32, u32);
extern void func_020041f0(void);

extern void func_02003ff8(void);
extern void func_02004084(u32, u32, u32);
extern void func_020040f8(void);

extern void func_02003770(void);

extern void func_02003830(void);

extern void func_02003ce8(void);

extern void func_02003dc8(void);

extern void func_02003ea8(void);

extern void func_02003f88(void);

extern void func_02003968(void);

extern void func_02003a48(void);

extern void func_02003b28(void);

extern void func_02003c08(void);

extern void func_02003714(void);

extern void func_0200365c(void);

extern void func_020042e4(void);
extern void func_020042fc(u32, u32, u32);
extern void func_02004364(void);

extern void func_0200422c(void);
extern void func_02004244(u32, u32, u32);
extern void func_020042ac(void);

extern void func_020037d4(void);

extern void func_02003894(void);

#pragma opt_schedule off

#pragma opt_schedule reset

#pragma push
#pragma opt_lifetimes off

#pragma push
#pragma opt_lifetimes on
void func_02125524(s32 arg0, s32 arg1, s32 arg2, s32 arg3, volatile s32 arg4) {
    if (data_02173194 != 0) {
        data_02173194 = data_02173194 + 1;
        return;
    }
    func_02008f74(data_02173198, 0, 0x200);
    if (arg3 == 0) {
        *(u32 *)((u8 *)data_02173198 + 0x1fc) = (u32)func_02125e64;
    } else {
        *(u32 *)((u8 *)data_02173198 + 0x1fc) = (u32)arg3;
    }
    if (arg0 == 0) {
        u32 handler = data_021561f4[3];
        func_02125e68((u32)func_02125e48, handler);
        return;
    }
    func_0212ebd8();
    {
        u32 first = *(volatile u32 *)arg0, second = *(volatile u32 *)(arg0 + 4);
        *(u32 *)(data_02173198 + 0x1a8) = first;
        *(u32 *)(data_02173198 + 0x1ac) = second;
    }
    if (arg4 == 0) {
        func_0212e7f0(1, 0);
        data_02173198[0] = 0;
    } else {
        s32 blk[9];
        s32 (*allocate)(s32) = *(s32 (**)(s32))arg0;
        blk[0] = 0xc;
        blk[1] = 0xe;
        blk[2] = 0x18;
        *(u32 *)((u8 *)data_02173198 + 0x1b0) = allocate(0x1000);
        *(u32 *)((u8 *)data_02173198 + 0x1b4) = (*(s32 (**)(s32))arg0)(0x1000);
        *(u32 *)((u8 *)data_02173198 + 0x1b8) = (*(s32 (**)(s32))arg0)(0x1000);
        *(volatile s32 *)&blk[3] = *(s32 *)((u8 *)data_02173198 + 0x1b0);
        *(volatile s32 *)&blk[4] = *(volatile s32 *)((u8 *)data_02173198 + 0x1b4);
        *(volatile s32 *)&blk[5] = *(s32 *)((u8 *)data_02173198 + 0x1b8);
        blk[6] = 0x1000; blk[7] = 0x1000; blk[8] = 0x1000;
        func_0212e7f0(2, blk);
        data_02173198[0] = 1;
    }
    func_0212c0b8();
    func_02126844();
    func_02126bd0();
    func_0212e7e4(data_02156328, 0);
    func_02134844(arg2, arg1);
    data_02173198[2] = 2;
    data_02173194 = 1;
}
#pragma pop
/* Service the configured ADX task groups while the audio library is initialized. */
void func_021256b4(void) {
    if (data_02173194 != 0) {
        func_0212e610();
    }
}

void func_021256d4(u32 allocatorAddress, u32 channelCount, u32 decoderOption) {
    /* Create an ADX player using allocator callbacks and the default enabled mode. */
    u32 createArgs[5];
    createArgs[0] = allocatorAddress;
    createArgs[1] = 0;
    createArgs[2] = channelCount;
    createArgs[3] = decoderOption;
    createArgs[4] = 1;
    func_02125708(createArgs);
}

extern char data_0215633c[];
extern char data_0215635c[];
extern u32 func_02126900(void *);
extern void *func_02126868(void *, void *, u32);
extern void func_02126a28(void *, s32);
extern void func_02126a58(void *, s32);
extern void func_02126a88(void *, s32);
extern void func_02126ab8(void *, s32);
extern void func_02126ae8(void *, s32);
extern void func_02126b18(void *);
extern s32 func_02126ba0(void *);
extern void *func_02126b68(void *, s32);
extern void func_021357dc(void *, s32);
extern void func_0200b888(void *);
#pragma opt_propagation off
/* Validate creation settings, allocate an ADX decoder, and initialize its channels. */
s32 func_02125708(u32 *__restrict arg0) {
    AdxPlayerCreateArgs *__restrict args = (void *)arg0;
    s32 zero = 0;
    AdxPlayerSlot *__restrict player;
    s32 bufferSize;
    AdxDecoderCreateConfig config;
    u32 size;
    s32 channel;

    if (data_02173194 == 0) {
        func_02125e68(data_021561f4[8], data_021561f4[1]);
        return zero;
    }
    if (args->allocator == NULL && args->workMemory == NULL) {
        func_02125e68(data_021561f4[8], data_021561f4[3]);
        return zero;
    }
    if (args->allocator != NULL && (args->allocator->alloc == NULL || args->allocator->free == NULL)) {
        func_02125e68(data_021561f4[8], data_021561f4[3]);
        return 0;
    }
    if (args->channels == 0 || args->channels > 2) {
        func_02125e68(data_021561f4[8], (u32)data_0215633c);
        return 0;
    }
    player = (void *)func_02125dc4((void *)zero);
    if (player == NULL) {
        return zero;
    }
    bufferSize = ((s8)data_02173198[2] + 1) * 0x1ff6;
    func_02008f74(&config, zero, sizeof(config));
    config.unk_00 = 1;
    config.channels = args->channels;
    config.bufferSize = bufferSize;
    config.unk_0c = zero;
    config.unk_10 = 1;
    config.unk_14 = 1;
    config.unk_18 = args->unk_0c;
    config.unk_20 = args->unk_10;
    config.unk_1c = zero;
    size = func_02126900(&config);
    if (args->allocator != NULL) {
        player->workMemory = args->allocator->alloc(size);
    } else {
        player->workMemory = args->workMemory;
    }
    player->decoder = func_02126868(&config, player->workMemory, size);
    if (player->decoder == NULL) {
        func_02125e68(data_021561f4[8], (u32)data_0215635c);
        return 0;
    }
    func_02126a28(player->decoder, 0x10);
    func_02126a58(player->decoder, zero);
    func_02126a88(player->decoder, zero);
    func_02126ab8(player->decoder, zero);
    func_02126ae8(player->decoder, zero);
    if (args->unk_10 != 0) {
        func_02126b18(player->decoder);
    }
    player->unk_18 = args->unk_10;
    if (args->allocator != NULL) {
        player->allocator = *args->allocator;
    } else {
        player->allocator.alloc = (void *(*)(u32))zero;
        player->allocator.free = (void (*)(void *))zero;
    }
    player->self = player;
    for (channel = 0; channel < func_02126ba0(player->decoder); channel++) {
        func_021357dc(func_02126b68(player->decoder, channel), 1);
    }
    func_0200b888(&player->unk_1c);
    data_02173198[1]++;
    return (s32)&player->handle;
}
#pragma opt_propagation on
extern u8 data_02156378[];
extern void func_02126b40(void *);
extern void func_021268c8(void *);
/* Destroy an ADX player decoder, release its work memory, and unlock its slot. */
void func_02125994(void *handle) {
    AdxPlayerSlot *slot;
    if (!data_02173194) {
        func_02125e68(data_021561f4[9], data_021561f4[1]);
        return;
    }
    if (handle == NULL) {
        func_02125e68(data_021561f4[9], data_021561f4[5]);
        return;
    }
    slot = (AdxPlayerSlot *)func_02125dc4(handle);
    if (slot == NULL) {
        func_02125e68(data_021561f4[9], (u32)data_02156378);
        return;
    }
    if (slot->unk_18 != 0) {
        func_02126b40(slot->decoder);
    }
    func_021268c8(slot->decoder);
    slot->decoder = NULL;
    if (slot->allocator.free != NULL) {
        slot->allocator.free(slot->workMemory);
    }
    func_02125e20(slot);
    data_02173198[1]--;
}

/* Return a CRISS player's recognized status, or zero for invalid input or status. */
s32 func_02125a5c(void *handle) {
    s32 status;
    if (!data_02173194) {
        func_02125e68(data_021561f4[CRISS_GET_STATUS_FUNCTION_NAME], data_021561f4[CRISS_FADE_NOT_INITIALIZED]);
        return 0;
    }
    if (handle == NULL) {
        func_02125e68(data_021561f4[CRISS_GET_STATUS_FUNCTION_NAME], data_021561f4[CRISS_FADE_NULL_HANDLE]);
        return 0;
    }
    status = func_021269c8(*func_02125dc4(handle));
    if (status == 0) {
        return 0;
    }
    if (status == 1) {
        return 1;
    }
    if (status == 2) {
        return 2;
    }
    if (status == 3) {
        return 3;
    }
    return 0;
}

/* Validate a CRISS player and playback argument, synchronize it, and start playback. */
void func_02125af0(void *playerHandle, void *playbackArgument) {
    void **playerSlot;
    if (!data_02173194) {
        func_02125e68(data_021561f4[CRISS_PLAY_FUNCTION_NAME], data_021561f4[CRISS_FADE_NOT_INITIALIZED]);
        return;
    }
    if (playerHandle == NULL) {
        func_02125e68(data_021561f4[CRISS_PLAY_FUNCTION_NAME], data_021561f4[CRISS_FADE_NULL_HANDLE]);
        return;
    }
    if (playbackArgument == NULL) {
        func_02125e68(data_021561f4[CRISS_PLAY_FUNCTION_NAME], data_021561f4[CRISS_PLAY_NULL_ARGUMENT]);
        return;
    }
    playerSlot = func_02125dc4(playerHandle);
    func_02125e20(playerSlot);
    func_02126940(*playerSlot, playbackArgument);
}

/* Stop a CRISS player, reporting uninitialized-library and null-handle errors. */
void func_02125b78(void *playerHandle) {
    if (!data_02173194) {
        func_02125e68(data_021561f4[CRISS_STOP_FUNCTION_NAME], data_021561f4[CRISS_FADE_NOT_INITIALIZED]);
        return;
    }
    if (playerHandle == NULL) {
        func_02125e68(data_021561f4[CRISS_STOP_FUNCTION_NAME], data_021561f4[CRISS_FADE_NULL_HANDLE]);
        return;
    }
    func_02126970(*func_02125dc4(playerHandle));
}

void func_02125bd4(void *playerHandle, s32 pause) {
    /* Validate the CRISS player handle before changing its pause state. */
    if (!data_02173194) {
        func_02125e68(data_021561f4[CRISS_PAUSE_FUNCTION_NAME], data_021561f4[CRISS_FADE_NOT_INITIALIZED]);
        return;
    }
    if (playerHandle == NULL) {
        func_02125e68(data_021561f4[CRISS_PAUSE_FUNCTION_NAME], data_021561f4[CRISS_FADE_NULL_HANDLE]);
        return;
    }
    func_02126998(*func_02125dc4(playerHandle), pause);
}

double func_0201e6b4(double);
void func_021269f8(void *, s32);
/* Convert linear player volume to tenths of a decibel, clamping silence and unity gain. */
void func_02125c38(void *handle, float volume) {
void **slot;
s32 attenuation;
if (!data_02173194) {func_02125e68(data_021561f4[7],data_021561f4[1]); return;}
if (!handle) {func_02125e68(data_021561f4[7],data_021561f4[5]); return;}
slot=func_02125dc4(handle);
if(volume < 0.01f) attenuation=-960;
else if(volume >= 1.0f) attenuation=0;
else attenuation=(s32)(10.0f * (20.0f * (float)func_0201e6b4((double)volume)));
func_021269f8(*slot,attenuation);
}

s32 func_0201f8cc(u32);
s32 func_020203d4(s32,s32);
s32 func_02020888(s32,s32);
s32 func_0201ff0c(s32);
/* Convert both CRISS fade durations from milliseconds to rounded player ticks. */
void func_02125d00(void *handle, u32 fadeTime1, u32 fadeTime2) {
    void **playerSlot;
    s32 ticks;
    if (data_02173194 == 0) {
        func_02125e68(data_021561f4[CRISS_FADE_FUNCTION_NAME], data_021561f4[CRISS_FADE_NOT_INITIALIZED]);
        return;
    }
    if (handle == NULL) {
        func_02125e68(data_021561f4[CRISS_FADE_FUNCTION_NAME], data_021561f4[CRISS_FADE_NULL_HANDLE]);
        return;
    }
    playerSlot = func_02125dc4(handle);
    ticks = func_0201ff0c(func_02020888(func_020203d4(CRISS_FADE_ROUND_BIAS_BITS, func_0201f8cc(fadeTime2)), CRISS_FADE_TICK_MILLISECONDS_BITS));
    func_02126a28(*playerSlot, ticks);
    ticks = func_0201ff0c(func_02020888(func_020203d4(CRISS_FADE_ROUND_BIAS_BITS, func_0201f8cc(fadeTime1)), CRISS_FADE_TICK_MILLISECONDS_BITS));
    func_02126a58(*playerSlot, ticks);
}

void **func_02125dc4(void *handle) {
    /* Resolve a player handle, or find the first unused ADX player slot for a new handle. */
    void **playerSlot = NULL;
    if (handle == NULL) {
        s32 slotIndex;
        for (slotIndex = 0; slotIndex < CRISS_PLAYER_SLOT_COUNT; slotIndex++) {
            if (*(u32 *)(data_02173198 + slotIndex * CRISS_PLAYER_SLOT_BYTES + CRISS_PLAYER_SLOT_DECODER) == 0) {
                playerSlot = (void **)(data_0217319c + slotIndex * CRISS_PLAYER_SLOT_BYTES);
                break;
            }
        }
    } else {
        playerSlot = *(void ***)((u8 *)handle + CRISS_PLAYER_HANDLE_SLOT);
    }
    return playerSlot;
}

#pragma opt_propagation off
/* Close the embedded file handle if its open flag is set. */
void func_02125e20(void *fileObject) {
    u8 *file = (u8 *)fileObject;
    s32 isOpen = (*(u32 *)(file + 0x28) & 0x10) != 0;
    if (isOpen != 0) {
        func_0200baa4(file + 0x1c);
    }
}
#pragma opt_propagation on
void func_02125e48(void *arg0, void *arg1) {
    (*(void (**)(void *))((u8 *)data_02173198 + 0x1fc))(arg1);
}

void func_02125e64(void) {
}

void func_02125e68(u32 functionName, u32 errorMessage) {
    /* Format function:error and deliver it to the CRISS diagnostic callback. */
    func_02015a10(data_02173354, data_02156388, functionName, errorMessage);
    (*(void (**)(void *))((u8 *)data_02173198 + CRISS_ERROR_CALLBACK))(data_02173354);
}

/* Initialize the ACSSVR service and embedded VHL on first use, then retain it. */
s32 func_02125ea4(u8 *server) {
 if(func_0212646c(server)==0 && *(s32 *)(server+ACS_SERVER_INITIALIZING)==0) {
  func_02126434(server);
  *(s32 *)(server+ACS_SERVER_INITIALIZING)=1;
  func_0212c0b8();
  func_021382fc(ACS_SERVER_EXEC_TASK_GROUP,ACS_SERVER_EXEC_TASK_SLOT,func_02126480,server,data_02156390);
  *(void **)(server+ACS_SERVER_VHL)=func_021264a8(server+ACS_SERVER_VHL_WORK,ACS_SERVER_VHL_WORK_BYTES);
  if(func_02126504(*(void **)(server+ACS_SERVER_VHL))==0) {
   func_02126c20(data_021563a0);
   func_02125f64(server);
   return 0;
  }
  func_021265d4(*(void **)(server+ACS_SERVER_VHL),server);
  *(s32 *)(server+ACS_SERVER_INITIALIZING)=0;
 }
 ++*(s32 *)(server+ACS_SERVER_REFERENCES);
 return 1;
}

extern char data_021563d4[];
void func_02126584(void *);
void func_021264f0(void *);
void func_0213825c(s32,s32);
void func_0212c200(void);
/* Release an ACSSVR reference and destroy sound objects, VHL and tasks on final shutdown. */
void func_02125f64(u8 *server) {
 s32 slot;
 if (*(s32 *)(server+ACS_SERVER_INITIALIZING)==0) --*(s32 *)(server+ACS_SERVER_REFERENCES);
 if (*(s32 *)(server+ACS_SERVER_REFERENCES)<0) {func_02126c20(data_021563d4); return;}
 if (*(s32 *)(server+ACS_SERVER_REFERENCES)==0 || *(s32 *)(server+ACS_SERVER_INITIALIZING)==1) {
  for(slot=0;slot<ACS_SOUND_SERVER_SLOTS;slot++) func_021260ec(server,((void **)server)[slot]);
  if(*(void **)(server+ACS_SERVER_VHL)) {
   func_02126584(*(void **)(server+ACS_SERVER_VHL));
   func_021264f0(*(void **)(server+ACS_SERVER_VHL));
   *(void **)(server+ACS_SERVER_VHL)=NULL;
  }
  func_0213825c(ACS_SERVER_EXEC_TASK_GROUP,ACS_SERVER_EXEC_TASK_SLOT);
  func_0213825c(5,*(s32 *)(server+ACS_SERVER_MAIN_TASK_SLOT));
  func_0212c200();
  *(s32 *)(server+ACS_SERVER_INITIALIZING)=0;
 }
}

void *func_021386a8(void *, u32);
s32 func_0212646c(void *);
s32 func_02138704(void *, void *, void *, u32);
void func_02126c20(void *);
void func_021260ec(void *, void *);
/* Create and initialize a sound in a free server slot using caller-owned work memory. */
void *func_02126010(void **server, void *soundConfig, u8 *workMemory, u32 workSize) {
    s32 slotIndex;
    void *sound = NULL;
    if (func_0212646c(server) == 0) {
        func_02126c20(data_0215640c);
        return sound;
    }
    for (slotIndex = 0; slotIndex < ACS_SOUND_SERVER_SLOTS; slotIndex++) {
        if (server[slotIndex] == NULL) {
            sound = server[slotIndex] = func_021386a8(workMemory, workSize);
            workMemory += ACS_SOUND_OBJECT_BYTES;
            workSize -= ACS_SOUND_OBJECT_BYTES;
            break;
        }
    }
    if (slotIndex == ACS_SOUND_SERVER_SLOTS) {
        func_02126c20(data_0215643c);
        func_021260ec(server, sound);
        return NULL;
    }
    if (func_02138704(sound, soundConfig, workMemory, workSize) == 0) {
        func_02126c20(data_02156478);
        func_021260ec(server, sound);
        return NULL;
    }
    return sound;
}

extern void func_02138a60(void *);
extern void func_021386f0(void *);
void func_021260ec(void *server, void *sound) {
    /* Stop a sound and reset its registered server slot for reuse. */
    void **soundSlots = (void **)server;
    s32 slotIndex;
    if (sound == NULL) {
        return;
    }
    func_02138a60(sound);
    for (slotIndex = 0; slotIndex < ACS_SOUND_SERVER_SLOTS; slotIndex++) {
        if (soundSlots[slotIndex] == sound) {
            func_021386f0(soundSlots[slotIndex]);
            soundSlots[slotIndex] = NULL;
            return;
        }
    }
}

