/* 53 functions from 0x02137E58 to 0x02138E00 (main), found by ds-decomp. */
#include "common.h"
#include "svm_callbacks.h"
#include "acs_sound.h"
typedef struct { s32 v[10]; } InitParams;
typedef struct { s32 a,b,c; } InitConfig;
static inline void InitConfigZero(InitConfig *p) {p->b=0;p->a=0;p->c=0;}
static inline void InitConfigSet(s32 *cfg, s32 channels, s32 mode, s32 count, s32 flag) { if(mode==1)cfg[1]=count;else cfg[1]=1;cfg[0]=channels;cfg[2]=flag; }
extern u8 data_0215c840[], data_0215c870[], data_0215c8a8[], data_0215c8e0[], data_0215c91c[];
extern void *func_021273a8(void *, s32);
extern void *func_02126c2c(void *, s32);
typedef struct { s32 v[5]; } StatusOrder;
extern const StatusOrder data_02145b88;
extern u8 data_0215ca20[], data_0215ca50[];
extern s32 func_02126c88(void *);

extern void func_021390fc(void *);
extern void func_02126c74(void *);
extern void func_021273f0(void *);
extern void func_02138338(u32, u32, u32, u32, u32);
extern u8 data_0215c74c[];
extern u8 data_0215c770[];
extern u8 data_0215c798[];
extern u8 data_0215c7d0[];
extern void func_0213807c(void);
extern void func_0213808c(void);
extern void func_02126c20(void *);
extern void func_02139200(void *, void *);
extern void func_02126c00(void);
extern void func_02126c0c(void);
extern void func_021394f8(void *, void *, s32, s32);
extern u8 data_0215c960[52];
extern u8 data_0215c994[44];
extern u8 data_0215c9c0[44];
extern u8 data_0215c9ec[52];
extern u8 data_0215c7d8[52];
extern u8 data_0215c80c[52];
extern u32 data_0217667c[8];
extern u32 data_02176654[2];
extern u32 data_02176674[2];
extern u32 data_0217665c[2];
extern u32 data_02176664[2];
extern u32 data_0217669c[8];
extern u8 data_02145b48[64];
extern u32 data_0215c658;
extern u32 data_0217666c[2];
extern void func_02138280(u32, u32);
extern void func_02132c08(void *, s32, void *, s32);
extern u32 data_02176644[16];
extern u8 data_021766bc[256];
extern char data_0215c65c[];
extern void func_02013878(void *, s32, u32);
extern void func_02132c68(void *, u32, const char *, char *);
extern void func_021380bc(const char *, ...);
extern u8 data_0215c6a4[40];
extern InitConfig data_021767bc[8][6];
extern u8 data_0215c6cc[8];
extern u8 data_0215c6d4[48];
extern u8 data_0215c704[32];
extern u8 data_0215c724[40];
extern u8 data_021767c0[572];
extern u8 data_021767c4[568];
extern void func_02137fc8(s32);
extern void func_02136958(void);
extern void func_02137ec4(void);
extern void func_02137f34(void);
extern s32 func_0213841c(s32);
extern void func_02137250(void *, void *);
extern u8 data_0215c604[12];
extern u8 data_0215c610[28];
extern u8 data_0215c62c[12];
extern u8 data_0215c638[32];
extern s32 data_02176400;
extern u32 data_02176404[144];
extern void *memset(void *, int, unsigned long);
/* Return the extra-byte value stored in a valid SJRBF handle, reporting invalid handles. */
void *func_02137e58(void *ring) {
    if (ring == NULL) {
        func_02137250(data_0215c604, data_0215c610);
        return NULL;
    }
    if (*(void **)((u8 *)ring + SJRBF_VALID) == NULL) {
        func_02137250(data_0215c62c, data_0215c638);
        return NULL;
    }
    return *(void **)((u8 *)ring + SJRBF_EXTRA_BYTES);
}

void func_02137eac(void) {
    func_02136958();
    func_021369a8();
    func_02137ec4();
    func_021369b4();
}

#pragma intrinsic on
/* Clear shared SVM storage on first initialization, then acquire an initialization reference. */
void func_02137ec4(void) {
    if (data_02176400 == 0) {
        __clear(data_02176404, sizeof(data_02176404));
    }
    data_02176400++;
}
void func_02137f1c(void) {
    func_021369a8();
    func_02137f34();
    func_021369b4();
    func_02136980();
}

/* Release an initialization reference and clear shared SVM storage after the last release. */
void func_02137f34(void) {
    data_02176400--;
    if (data_02176400 == 0) {
        __clear(data_02176404, sizeof(data_02176404));
    }
}

void func_02137f80(s32 *chunk, s32 maxBytes, s32 *prefix, s32 *remainder) {
    /* Split a stream chunk into a bounded prefix and the remaining bytes. */
    s32 address = *(volatile s32 *)chunk;
    s32 length = *(volatile s32 *)(chunk + 1);
    s32 remainingBytes;
    *(volatile s32 *)prefix = address;
    *(volatile s32 *)(prefix + 1) = length;
    remainder[SVM_CHUNK_BYTES] = length;
    if (prefix[SVM_CHUNK_BYTES] > maxBytes) {
        prefix[SVM_CHUNK_BYTES] = maxBytes;
    }
    remainingBytes = remainder[SVM_CHUNK_BYTES] - prefix[SVM_CHUNK_BYTES];
    remainder[SVM_CHUNK_BYTES] = remainingBytes;
    remainder[SVM_CHUNK_ADDRESS] = (remainingBytes == 0) ? 0 : (prefix[SVM_CHUNK_ADDRESS] + prefix[SVM_CHUNK_BYTES]);
}

/* Invoke the SVM lock callback and record the type of the outermost lock. */
void func_02137fc8(s32 lockType) {
    if (data_02176644[SVM_LOCK_CALLBACK] == 0) {
        return;
    }
    ((void (*)(u32))data_02176644[SVM_LOCK_CALLBACK])(data_02176644[SVM_LOCK_ARGUMENT]);
    if (data_02176644[SVM_LOCK_DEPTH] == 0) {
        data_02176644[SVM_LOCK_TYPE] = (u32)lockType;
    }
    data_02176644[SVM_LOCK_DEPTH]++;
}

void func_0213800c(s32 lockType) {
    /* Release one SVM lock level and report a mismatched outer lock type. */
    if (data_02176644[SVM_UNLOCK_CALLBACK] == 0) {
        return;
    }
    ((volatile u32 *)data_02176644)[SVM_LOCK_DEPTH] = ((volatile u32 *)data_02176644)[SVM_LOCK_DEPTH] - 1;
    if (((volatile u32 *)data_02176644)[SVM_LOCK_DEPTH] == 0) {
        if (((volatile u32 *)data_02176644)[SVM_LOCK_TYPE] != (u32)lockType) {
            func_021380bc(data_0215c65c, ((volatile u32 *)data_02176644)[SVM_LOCK_TYPE], lockType);
        }
        ((volatile u32 *)data_02176644)[SVM_LOCK_TYPE] = 0;
    }
    ((void (*)(u32))data_02176644[SVM_UNLOCK_CALLBACK])(data_02176644[SVM_UNLOCK_ARGUMENT]);
}

void func_0213807c(void) {
    func_02137fc8(1);
}

extern void func_0213800c(s32);
void func_0213808c(void) {
    func_0213800c(1);
}

void func_0213809c(void) {
    func_02137fc8(3);
}

void func_021380ac(void) {
    func_0213800c(3);
}

/* Format a diagnostic message and deliver it to the registered output callback. */
void func_021380bc(const char *format, ...) {
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_02013878(data_021766bc, 0, SVM_DIAGNOSTIC_BUFFER_SIZE);
    func_02132c68(data_021766bc, SVM_DIAGNOSTIC_BUFFER_SIZE, format, arguments);
    if (data_02176644[SVM_DIAGNOSTIC_CALLBACK] != 0) {
        ((void (*)(u32, void *))data_02176644[SVM_DIAGNOSTIC_CALLBACK])(data_02176644[SVM_DIAGNOSTIC_ARGUMENT], data_021766bc);
    }
}

/* Copy a diagnostic string into shared storage and deliver it, or forward a null message. */
void func_02138130(void *message) {
    if (message == NULL) {
        ((void (*)(u32, void *))data_02176644[SVM_DIAGNOSTIC_CALLBACK])(data_02176644[SVM_DIAGNOSTIC_ARGUMENT], NULL);
        return;
    }
    {
        u8 *diagnosticBuffer = data_021766bc;
        func_02132c08(diagnosticBuffer, SVM_DIAGNOSTIC_BUFFER_SIZE, message, SVM_DIAGNOSTIC_BUFFER_SIZE - 1);
        if (data_02176644[SVM_DIAGNOSTIC_CALLBACK] != 0) {
            ((void (*)(u32, void *))data_02176644[SVM_DIAGNOSTIC_CALLBACK])(data_02176644[SVM_DIAGNOSTIC_ARGUMENT], diagnosticBuffer);
        }
    }
}

extern s32 func_021381cc(u8 *, s32, s32, s32 *);
s32 func_02138190(u8 *serverType, s32 callback, s32 callbackArgument, s32 *callbackName) {
    /* Register a server callback while holding the SVM lock. */
    s32 callbackSlot;
    func_0213807c();
    callbackSlot = func_021381cc(serverType, callback, callbackArgument, callbackName);
    func_0213808c();
    return callbackSlot;
}

/* Register a server callback in the first free slot and return its slot index. */
s32 func_021381cc(u8 *serverType, s32 callback, s32 callbackArgument, s32 *callbackName) {
    s32 slot;
    u8 *callbackTable;
    if ((u32)serverType >= SVM_SERVER_TYPE_COUNT) {
        func_02138130(data_0215c6a4);
        return -1;
    }
    callbackTable = (u8 *)data_021767bc + (u32)serverType * SVM_CALLBACK_TYPE_BYTES;
    for (slot = 0; slot < SVM_CALLBACKS_PER_TYPE; slot++) {
        u32 *entry = (u32 *)(callbackTable + slot * SVM_CALLBACK_BYTES);
        if (entry[SVM_CALLBACK_FUNCTION] == 0) {
            entry[SVM_CALLBACK_FUNCTION] = (u32)callback;
            entry[SVM_CALLBACK_ARGUMENT] = (u32)callbackArgument;
            if (callbackName != NULL) {
                entry[SVM_CALLBACK_NAME] = (u32)callbackName;
            } else {
                entry[SVM_CALLBACK_NAME] = (u32)data_0215c6cc;
            }
            break;
        }
    }
    if (slot == SVM_CALLBACKS_PER_TYPE) {
        func_02138130(data_0215c6d4);
        return -1;
    }
    return slot;
}

void func_0213825c(void *serverType, void *callbackId) {
    /* Clear a server callback slot while holding the SVM lock. */
    func_0213807c();
    ((void (*)(void *, void *))func_02138280)(serverType, callbackId);
    func_0213808c();
}

#pragma opt_lifetimes off
void func_02138280(u32 serverType, u32 callbackId) {
    /* Clear the callback, argument, and diagnostic name in a validated server slot. */
    if (callbackId >= SVM_CALLBACKS_PER_TYPE) {
        func_02138130(data_0215c704);
        return;
    }
    if (serverType >= SVM_SERVER_TYPE_COUNT) {
        func_02138130(data_0215c724);
        return;
    }
    data_021767bc[serverType][callbackId].a = 0;
    data_021767bc[serverType][callbackId].b = 0;
    data_021767bc[serverType][callbackId].c = 0;
}
#pragma opt_lifetimes reset
/* Set a server callback slot while holding the SVM lock. */
void func_021382fc(u32 serverType, u32 callbackId, u32 callback, u32 callbackArgument, u32 callbackName) {
    func_0213807c();
    func_02138338(serverType, callbackId, callback, callbackArgument, callbackName);
    func_0213808c();
}

/* Register a server callback, argument, and diagnostic name in the requested slot. */
void func_02138338(u32 serverType, u32 callbackId, u32 callback, u32 callbackArg, u32 callbackName) {
    u8 *entry;
    if (callbackId >= SVM_CALLBACKS_PER_TYPE) {
        func_02138130(data_0215c74c);
        return;
    }
    if (serverType >= SVM_SERVER_TYPE_COUNT) {
        func_02138130(data_0215c770);
        return;
    }
    entry = (u8 *)data_021767bc + serverType * SVM_CALLBACK_TYPE_BYTES + callbackId * SVM_CALLBACK_BYTES;
    if (*(u32 *)entry != 0) {
        func_02138130(data_0215c798);
    }
    *(u32 *)entry = callback;
    *(u32 *)(entry + SVM_CALLBACK_ARGUMENT_OFFSET) = callbackArg;
    if (callbackName != 0) {
        *(u32 *)(entry + SVM_CALLBACK_NAME_OFFSET) = callbackName;
    } else {
        *(u32 *)(entry + SVM_CALLBACK_NAME_OFFSET) = (u32)data_0215c7d0;
    }
}

extern void func_02138338(u32, u32, u32, u32, u32);
extern void func_02138130(void *);
extern u8 data_0215c74c[];
extern u8 data_0215c770[];
extern u8 data_0215c798[];
extern u8 data_0215c7d0[];
/* Set the diagnostic output callback and its argument while holding the SVM lock. */
void func_021383cc(u32 callback, u32 callbackArgument) {
    func_0213807c();
    data_02176644[SVM_DIAGNOSTIC_CALLBACK] = callback;
    data_02176644[SVM_DIAGNOSTIC_ARGUMENT] = callbackArgument;
    func_0213808c();
}

void func_021383f4(u32 arg0, u32 arg1) {
    data_02176644[0xc] = arg0;
    data_02176644[0xd] = arg1;
}

void func_02138408(u32 arg0, u32 arg1) {
    data_02176644[6] = arg0;
    data_02176644[7] = arg1;
}

/* Invoke each registered server callback, combine its result flags, and count the dispatch. */
s32 func_0213841c(s32 serverType) {
    s32 slot;
    s32 resultFlags = 0;
    u8 *callbackTable = (u8 *)data_021767bc + serverType * SVM_CALLBACK_TYPE_BYTES;
    for (slot = 0; slot < SVM_CALLBACKS_PER_TYPE; slot++) {
        u32 *entry = (u32 *)(callbackTable + slot * SVM_CALLBACK_BYTES);
        u32 callback = entry[SVM_CALLBACK_FUNCTION];
        u32 callbackArgument = entry[SVM_CALLBACK_ARGUMENT];
        if (callback != 0) {
            data_0217667c[serverType] = 1;
            resultFlags |= ((s32 (*)(u32))callback)(callbackArgument);
            data_0217667c[serverType] = 0;
        }
    }
    data_0217669c[serverType]++;
    return resultFlags;
}

void func_021384a0(void) {
    func_0213841c(0);
}

void func_021384b0(void) {
    func_0213841c(1);
}

void func_021384c0(void) {
    func_0213841c(2);
}

void func_021384d0(void) {
    func_0213841c(3);
}

void func_021384e0(void) {
    func_0213841c(4);
}

void func_021384f0(void) {
    func_0213841c(5);
}

void func_02138500(void) {
    func_0213841c(6);
}

void func_02138510(void) {
    func_0213841c(7);
}

#pragma optimization_level 3
/* Reset SVM dispatch flags, state pairs, counters, and registered server callbacks. */
void func_02138520(void) {
    s32 serverType;
    __clear(data_0217667c, SVM_ACTIVE_FLAGS_BYTES);
    __clear(data_02176654, SVM_STATE_PAIR_BYTES);
    __clear(data_02176674, SVM_STATE_PAIR_BYTES);
    __clear(data_0217665c, SVM_STATE_PAIR_BYTES);
    __clear(data_02176664, SVM_STATE_PAIR_BYTES);
    for (serverType = 0; serverType < SVM_RESET_COUNTER_COUNT; serverType++) data_0217669c[serverType] = 0;
    data_02176644[2] = 0;
    __clear(data_021767bc, SVM_CALLBACK_TABLE_BYTES);
}
#pragma optimization_level 4
/* Publish the SVM version and reset shared state on the first initialization reference. */
void func_021385d4(void) {
    *(volatile u32 *)&data_0215c658 = (u32)data_02145b48;
    if (((volatile u32 *)data_02176644)[SVM_INITIALIZATION_REFERENCES] == 0) {
        func_02138520();
    }
    ((volatile u32 *)data_02176644)[SVM_INITIALIZATION_REFERENCES] = ((volatile u32 *)data_02176644)[SVM_INITIALIZATION_REFERENCES] + 1;
}

/* Release an SVM initialization reference and reset service state after the last user exits. */
u32 func_02138618(void) {
    u32 remainingReferences;
    *(volatile u32 *)data_02176644 = *(volatile u32 *)data_02176644 - 1;
    remainingReferences = *(volatile u32 *)data_02176644;
    if (remainingReferences != 0) {
        return remainingReferences;
    }
    func_02138520();
    data_0217666c[0] = 0;
    data_0217666c[1] = 0;
    return 0;
}

/* Atomically set a flag to one and report whether it was previously clear. */
s32 func_02138658(s32 *flag) {
    s32 acquired;
    if (data_02176644[SVM_TEST_AND_SET_CALLBACK] != 0) {
        acquired = ((s32 (*)(void *))data_02176644[SVM_TEST_AND_SET_CALLBACK])(flag);
    } else {
        func_0213807c();
        acquired = 1;
        if (*flag == 1) {
            acquired = 0;
        }
        *flag = 1;
        func_0213808c();
    }
    return acquired;
}

/* Validate the caller's ACSSND work buffer, initialize it, and return the sound state. */
void *func_021386a8(void *workBuffer, u32 workBytes) {
    if (workBuffer == NULL) {
        func_02126c20(data_0215c7d8);
        return NULL;
    }
    if (workBytes < ACSSND_WORK_BYTES) {
        func_02126c20(data_0215c80c);
        return NULL;
    }
    func_021390fc(workBuffer);
    return workBuffer;
}

void func_021386f0(void *arg0) {
    if (arg0 != NULL) {
        func_021390fc(arg0);
    }
}

void func_02138a60(u8 *);
/* Initialize ACSSND decoders and faders in the caller's work area. */ s32 func_02138704(u8 *sound, const InitParams *params, u8 *work, s32 workSize) {
    s32 decoderIndex;
    s32 workUsed=0;
    if (*(s32 *)(sound+0x58)==1 || *(s32 *)(sound+0x5c)==1) {
        func_02126c20(data_0215c840);
        return 0;
    }
    func_021390fc(sound);
    *(s32 *)(sound+0x5c)=1;
    *(InitParams *)(sound+0x80)=*params;
    {
        s32 decoderConfig[3]={
            0,0,0
        }
        ;
        decoderConfig[0]=params->v[1];
        if(params->v[7]==1) decoderConfig[1]=params->v[3];
        else decoderConfig[1]=1;
        decoderConfig[2]=params->v[9];
        if(params->v[6]==1){
            *(s32 *)(sound+0x64)=1;
            *(s32 *)(sound+0xa8)=2;
        }
        else {
            *(s32 *)(sound+0x64)=0;
            *(s32 *)(sound+0xa8)=1;
        }
        for(decoderIndex=0;decoderIndex<*(s32 *)(sound+0xa8);decoderIndex++){
            if(params->v[7]==0){
                void *decoder;
                s32 decoderWorkSize;
                decoder=func_021273a8(work+workUsed,12);
                *(void **)(sound+decoderIndex*4)=decoder;
                if(!decoder){
                    func_02126c20(data_0215c870);
                    func_02138a60(sound);
                    return 0;
                }
                workUsed+=12;
                if(params->v[9]) decoderWorkSize=0x2900+params->v[4]*((((params->v[0]+1)*((params->v[2]/1000*2500)/16)+2048)/2048)*2048+36);
                else {
                    s32 channelOverhead=params->v[1]*5216;
                    s32 channelScale=params->v[1]*2500;
                    decoderWorkSize=params->v[4]*((((params->v[0]+1)*((params->v[2]/1000*channelScale)/16)+2048)/2048)*2048+36)+(channelOverhead<<1)+64;
                }
                if(!((s32 (*)(void *,void *,void *,s32))(*(u32 **)decoder)[0])(decoder,decoderConfig,work+workUsed,decoderWorkSize)){
                    func_02126c20(data_0215c8a8);
                    func_02138a60(sound);
                    return 0;
                }
                *(void **)(sound+decoderIndex*12+0x18)=*(void **)(sound+decoderIndex*4);
                workUsed+=decoderWorkSize;
            }
            *(void **)(sound+decoderIndex*12+0x20)=func_02126c2c(work+workUsed,68);
            if(!*(void **)(sound+decoderIndex*12+0x20)){
                func_02126c20(data_0215c8e0);
                func_02138a60(sound);
                return 0;
            }
            workUsed+=68;
        }
    }
    decoderIndex=0;
    *(s32 *)(sound+0x10)=decoderIndex;
    *(void **)(sound+8)=*(void **)(sound+*(s32 *)(sound+0x10)*12+0x18);
    if(params->v[8]==1){
        *(void **)(sound+0x74)=work+workUsed;
        workUsed+=*(s32 *)(sound+0xa8)*0x1800;
    }
    *(void **)(sound+0x78)=work+workUsed;
    *(void **)(sound+0x34)=work+workUsed;
    workUsed+=256;
    if(params->v[7]==1){
        s32 streamCount=params->v[3];
        *(void **)(sound+0xc8)=work+workUsed;
        workUsed+=streamCount*4;
        func_02013878(*(void **)(sound+0xc8),0,streamCount*4);
    }
    if(workUsed<=workSize){
        *(s32 *)(sound+0x58)=1;
        *(s32 *)(sound+0x5c)=0;
        return 1;
    }
    func_02126c20(data_0215c91c);
    func_02138a60(sound);
    return 0;
}

/* Reset channel faders and release the sound's initialized decoders. */
void func_02138a60(u8 *sound) {
    s32 channel;
    if (*(s32 *)(sound + ACSSND_INITIALIZED) != 1 && *(s32 *)(sound + ACSSND_INITIALIZING) != 1) {
        return;
    }
    *(s32 *)(sound + ACSSND_INITIALIZED) = 0;
    *(s32 *)(sound + ACSSND_INITIALIZING) = 0;
    if (*(s32 *)(sound + ACSSND_DECODER_COUNT) <= 0) {
        return;
    }
    for (channel = 0; channel < *(s32 *)(sound + ACSSND_DECODER_COUNT); channel++) {
        func_02126c74(*(void **)(sound + ACSSND_CHANNEL_FADER + channel * ACSSND_CHANNEL_BYTES));
        if (*(void **)(sound + channel * 4) != NULL) {
            void *decoder = *(void **)(sound + channel * 4);
            ((void (*)(void *))(*(u32 **)decoder)[1])(decoder);
            if (*(s32 *)(sound + ACSSND_EXTERNAL_DECODERS) == 0) {
                func_021273f0(*(void **)(sound + channel * 4));
            }
        }
    }
}

u32 func_02138ae8(u8 *arg0) {
    return *(u32 *)(arg0 + 0x58);
}

/* Copy a filename into an initialized ACS sound and submit its playback command. */
void func_02138af0(u8 *sound, void *filename) {
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215c960);
        return;
    }
    *(u32 *)(sound + ACS_SOUND_COMMAND) = ACS_SOUND_COMMAND_FILENAME;
    func_02132c08(*(void **)(sound + ACS_SOUND_FILENAME), ACS_SOUND_FILENAME_BYTES, filename, ACS_SOUND_FILENAME_BYTES);
    func_02139200(sound, sound + ACS_SOUND_COMMAND);
}

void func_02138b40(u8 *sound) {
    /* Stop the current sound slot when its player is active, reporting uninitialized use. */
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215c994);
        return;
    }
    {
        void *player = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
        if (((s32 (*)(void *))(*(u32 **)player)[ACS_SOUND_PLAYER_STATE_METHOD / 4])(player) != 0) {
            func_02126c00();
            func_021394f8(sound, sound + 0x18 + *(s32 *)(sound + ACS_SOUND_CURRENT_SLOT) * 0xc, 0, ACS_SOUND_ACTION_STOP);
            func_02126c0c();
        }
    }
}

/* Pause or resume every decoder and record the sound's pause state. */
void func_02138ba8(u8 *sound, s32 paused) {
    s32 channel;
    if (*(u32 *)(sound + ACSSND_INITIALIZED) == 0) {
        func_02126c20(data_0215c9c0);
        return;
    }
    func_02126c00();
    for (channel = 0; channel < *(s32 *)(sound + ACSSND_DECODER_COUNT); channel++) {
        void *decoder = *(void **)(sound + channel * ACSSND_CHANNEL_BYTES + ACSSND_CHANNEL_DECODER);
        ((void (*)(void *, s32))(*(u32 **)decoder)[ACSSND_DECODER_PAUSE_METHOD])(decoder, paused);
    }
    *(s32 *)(sound + ACSSND_PAUSED) = paused;
    func_02126c0c();
}

/* Query the current decoder's pause state, reporting uninitialized sounds. */
s32 func_02138c1c(u8 *sound) {
    if (*(u32 *)(sound + ACS_SOUND_INITIALIZED) == 0) {
        func_02126c20(data_0215c9ec);
        return ACSSND_INVALID_PAUSE_STATUS;
    }
    {
        void *decoder = *(void **)(sound + ACS_SOUND_CURRENT_PLAYER);
        return ((s32 (*)(void *))(*(u32 **)decoder)[ACSSND_DECODER_GET_PAUSE_METHOD])(decoder);
    }
}

/* Return the highest-priority ACSSND channel status, accounting for pending playback. */
s32 func_02138c54(u8 *sound) {
    StatusOrder priority = data_02145b88;
    s32 channel;
    s32 result = 0;
    s32 maximumPriority = 0;
    if (*(s32 *)(sound + 0x58) == 0) { func_02126c20(data_0215ca20); return 4; }
    for (channel = 0; channel < *(s32 *)(sound + 0xa8); channel++) {
        void *channelObject = ((void **)sound)[channel];
        s32 status = ((s32 (*)(void *))(*(u32 **)channelObject)[11])(channelObject);
        if (status >= 5) func_02126c20(data_0215ca50);
        if (maximumPriority <= priority.v[status]) maximumPriority = priority.v[status];
    }
    for (channel = 0; channel < 5; channel++) { if (maximumPriority == priority.v[channel]) { result = channel; break; } }
    if (channel == 5) result = 4;
    if (result == 3) { if (func_02126c88(*(void **)(sound + *(s32 *)(sound + 0x10) * 12 + 0x20))) result = 2; }
    return result;
}

s8 func_02138d60(u8 *arg0) {
    return *(s8 *)(arg0 + 0x94);
}

extern u8 data_0215ca80[48];
extern void func_02139664(void *, void *, s32, s32, s32);
void func_02138d68(u8 *sound, s32 targetVolume)
{
    /* Store the output volume and fade the current slot unless its state is 1. */
    int slotsOffset;
    u8 *currentSlot;
    if ((*((u32 *)(sound + ACS_SOUND_INITIALIZED))) == 0)
    {
        func_02126c20(data_0215ca80);
        return;
    }
    func_02126c00();
    *((s32 *)(sound + ACS_SOUND_TARGET_VOLUME)) = targetVolume;
    slotsOffset = ACS_SOUND_SLOTS;
    {
        u8 *slots = sound + slotsOffset;
        currentSlot = slots + ((*((volatile s32 *)(sound + ACS_SOUND_CURRENT_SLOT))) * ACS_SOUND_SLOT_BYTES);
        if ((*((s8 *)(currentSlot + ACS_SOUND_SLOT_STATE))) != 1)
        {
            func_02139664(sound, slots + ((*((volatile s32 *)(sound + ACS_SOUND_CURRENT_SLOT))) * ACS_SOUND_SLOT_BYTES), 0, 0, targetVolume);
        }
    }
    func_02126c0c();
}

void func_02138dd8(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0xb0) = arg1;
}

void func_02138de0(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0xb4) = arg1;
}

void func_02138de8(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0xb8) = arg1;
}

void func_02138df0(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0xbc) = arg1;
}

void func_02138df8(u8 *arg0, u32 arg1) {
    *(u32 *)(arg0 + 0xc0) = arg1;
}

