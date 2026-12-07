/* 75 functions from 0x02126134 to 0x02126F50 (main), found by ds-decomp. */
#include "common.h"
extern void func_02138c54(void);

extern BOOL func_02127350(void *);
extern BOOL func_0212737c(void *);
extern void func_02125ea4(u32);
extern const u8 data_02145000[];
extern u32 data_02156580[2];
void func_02126b0c(void);

void func_02126adc(void);

void func_02126aac(void);

void func_02126a7c(void);

void func_02126a4c(void);

void func_021269bc(void);

void func_02126a1c(void);


extern void func_02138af0(void);
extern void func_02126c18(void);
extern void func_02126c1c(void);
extern void func_02126c20(void);
extern void *func_02126924(void *);
extern void *func_02126c2c(void *, u32);
extern void func_02126cb0(void *, s32, s32, s32, s32);
extern void func_02126c74(void *);
extern u8 data_021564b0[52];
extern u8 data_021564e4[52];
extern u8 data_02156518[48];
extern u8 data_02156548[56];
extern void func_02126778(void *);
extern BOOL func_0212646c(void *);
extern BOOL func_021265b4(void *);
extern void func_021265dc(void *);
extern BOOL func_02138ae8(void *);
extern void func_0213904c(void *);
extern BOOL func_021265bc(void *);
extern s32 func_02138d60(void *);
extern u32 func_021265c4(void *);
extern void func_02139034(void *, u32);
extern void func_0213905c(void *);
extern void func_021263ac(void *, void *);
void *func_02126134(u32 unused, void *configData) {
    /* Calculate ACSV player and decoder work memory, including channel buffers and alignment slack. */
    AcsvWorkSizeConfig *config=configData;
    s32 decoderWorkSize=0;
    s32 workSize=0;
    workSize+=ACSV_PLAYER_WORK_SIZE;
    s32 bufferSize;
    if (config->separateDecoderWork) {
        decoderWorkSize+=0x10;
        if (config->unk_24) {
            bufferSize = (((((config->unk_00+1) * (((config->unk_08/1000)*2500)/16)+ACSV_SECTOR_SIZE)/ACSV_SECTOR_SIZE)*ACSV_SECTOR_SIZE)+0x24);
            bufferSize = config->unk_0c*(bufferSize+0x28c0);
            decoderWorkSize+=bufferSize+0x40;
        }
        else {
            bufferSize = config->unk_0c * (((((config->unk_00+1) * (((config->unk_08/1000)*(config->channelCount*2500))/16)+ACSV_SECTOR_SIZE)/ACSV_SECTOR_SIZE)*ACSV_SECTOR_SIZE)+0x24+((config->channelCount*ACSV_CHANNEL_WORK_SIZE)<<1));
            decoderWorkSize+=bufferSize+0x40;
        }
    }
    else {
        decoderWorkSize+=0xc;
        if(config->unk_24) {
            bufferSize=config->unk_10*(((((config->unk_00+1)*(((config->unk_08/1000)*2500)/16)+ACSV_SECTOR_SIZE)/ACSV_SECTOR_SIZE)*ACSV_SECTOR_SIZE)+0x24)+0x2900;
            decoderWorkSize+=bufferSize;
        }
        else {
            bufferSize=config->unk_10*(((((config->unk_00+1)*(((config->unk_08/1000)*(config->channelCount*2500))/16)+ACSV_SECTOR_SIZE)/ACSV_SECTOR_SIZE)*ACSV_SECTOR_SIZE)+0x24)+((config->channelCount*ACSV_CHANNEL_WORK_SIZE)<<1);
            decoderWorkSize+=bufferSize+0x40;
        }
    }
    if(config->unk_20) decoderWorkSize+=0x1800;
    decoderWorkSize+=0x44;
    if(config->doubleWorkArea) decoderWorkSize*=2;
    workSize+=decoderWorkSize;
    workSize+=ACSV_ALIGNMENT_ALLOWANCE;
    if(config->separateDecoderWork) workSize+=config->unk_0c*4;
    return (void *)workSize;
}

void func_02126330(void *player) {
    /* Update automatic fading and each sound between the player's update callbacks. */
    s32 soundIndex;
    if (!func_0212646c(player)) {
        return;
    }
    if (*(void (**)(void *))((u8 *)player + ACSV_SOUND_PRE_UPDATE_CALLBACK) != NULL) {
        (*(void (**)(void *))((u8 *)player + ACSV_SOUND_PRE_UPDATE_CALLBACK))(*(void **)((u8 *)player + ACSV_SOUND_PRE_UPDATE_ARGUMENT));
    }
    if (func_021265b4(*(void **)((u8 *)player + ACSV_SOUND_FADE_CONTROLLER))) {
        func_021265dc(*(void **)((u8 *)player + ACSV_SOUND_FADE_CONTROLLER));
    }
    for (soundIndex = 0; soundIndex < ACSV_AUTO_FADE_PLAYER_COUNT; soundIndex++) {
        void *sound = ((void **)player)[soundIndex];
        if (sound != NULL) {
            func_021263ac(player, sound);
        }
    }
    if (*(void (**)(void *))((u8 *)player + ACSV_SOUND_POST_UPDATE_CALLBACK) != NULL) {
        (*(void (**)(void *))((u8 *)player + ACSV_SOUND_POST_UPDATE_CALLBACK))(*(void **)((u8 *)player + ACSV_SOUND_POST_UPDATE_ARGUMENT));
    }
}

/* Apply active automatic fade attenuation before updating an initialized ACS sound. */
void func_021263ac(void *player, void *sound) {
    if (!func_0212646c(player)) {
        return;
    }
    if (!func_02138ae8(sound)) {
        return;
    }
    func_0213904c(sound);
    if (func_021265b4(*(void **)((u8 *)player + ACSV_SOUND_FADE_CONTROLLER))
        && (func_021265bc)(*(void **)((u8 *)player + ACSV_SOUND_FADE_CONTROLLER))
        && func_02138d60(sound) == 1) {
        func_02139034(sound, func_021265c4(*(void **)((u8 *)player + ACSV_SOUND_FADE_CONTROLLER)));
    }
    func_0213905c(sound);
}

void *func_0212642c(void *arg0) {
    return *(void **)((u8 *)arg0 + 0x10);
}

/* Clear the sound slots, active state and update callbacks without touching embedded work. */
void func_02126434(void *player) {
    s32 soundIndex;
    for (soundIndex = 0; soundIndex < ACSV_AUTO_FADE_PLAYER_COUNT; soundIndex++) {
        ((void **)player)[soundIndex] = NULL;
    }
    *(s32 *)((u8 *)player + ACSV_SOUND_ACTIVE) = 0;
    *(s32 *)((u8 *)player + ACSV_SOUND_UNK_78) = 0;
    *(s32 *)((u8 *)player + ACSV_SOUND_UNK_7C) = 0;
    *(void **)((u8 *)player + ACSV_SOUND_PRE_UPDATE_CALLBACK) = NULL;
    *(void **)((u8 *)player + ACSV_SOUND_PRE_UPDATE_ARGUMENT) = NULL;
    *(void **)((u8 *)player + ACSV_SOUND_POST_UPDATE_CALLBACK) = NULL;
    *(void **)((u8 *)player + ACSV_SOUND_POST_UPDATE_ARGUMENT) = NULL;
}

BOOL func_0212646c(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0x74) > 0;
}

s32 func_02126480(void *player) {
    /* Service a non-null ACSV player between the library's update hooks. */
    if (player == NULL) {
        return 0;
    }
    func_02126c18();
    func_02126330(player);
    func_02126c1c();
    return 0;
}

void *func_021264a8(void *work, u32 workSize) {
    /* Validate caller-provided work memory and reset the ACSVHL automatic fade controller. */
    if (work == NULL) {
        ((void (*)(void *))func_02126c20)(data_021564b0);
        return NULL;
    }
    if (workSize < ACSV_AUTO_FADE_WORK_SIZE) {
        ((void (*)(void *))func_02126c20)(data_021564e4);
        return NULL;
    }
    func_02126778(work);
    return work;
}

void func_021264f0(void *arg0) {
    if (arg0 != NULL) {
        func_02126778(arg0);
    }
}

/* Initialize the ACSV player's embedded ACSFDR fader and reset its fade state. */
BOOL func_02126504(void *player) {
    void *fader;
    if (*(void **)((u8 *)player + 4) != NULL) {
        ((void (*)(void *))func_02126c20)(data_02156518);
        return FALSE;
    }
    fader = func_02126c2c((u8 *)player + 8, 0x44);
    *(void **)((u8 *)player + 4) = fader;
    if (fader == NULL) {
        ((void (*)(void *))func_02126c20)(data_02156548);
        return FALSE;
    }
    func_02126cb0(fader, 0, 0, 0, 0);
    return TRUE;
}

void func_02126584(void *controller) {
    /* Reset and detach the automatic attenuation controller's embedded fader. */
    if (((AcsvAutoFadeController *)controller)->fader != NULL) {
        func_02126c74(((AcsvAutoFadeController *)controller)->fader);
        ((AcsvAutoFadeController *)controller)->fader = NULL;
    }
}

void func_021265a8(void *arg0) {
    *(s32 *)((u8 *)arg0 + 0x4c) = 0;
}

s32 func_021265b4(void *arg0) {
    return *(s32 *)((u8 *)arg0 + 0x4c);
}

s32 func_021265bc(void *arg0) {
    return *(s8 *)((u8 *)arg0 + 0x50);
}

extern u32 func_02126c90(void *);
extern void func_02013878(void *, s32, s32);
u32 func_021265c4(void *arg0) {
    return func_02126c90(*(void **)((u8 *)arg0 + 4));
}

void func_021265d4(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
}

extern s32 func_02138c1c(void *);
extern s32 func_021267c8(s32 *);
extern s32 func_02126804(s32 *);
extern s32 func_02126c88(s8 *);
extern void func_021267c0(void *, u8);
extern void func_02126d40(u8 *);
/* Fade attenuation in for active qualifying players, and restore it when they stop. */
void func_021265dc(void *controller) {
 s32 playerIndex;
 s32 needsAttenuation=0;
 for (playerIndex=0;playerIndex<ACSV_AUTO_FADE_PLAYER_COUNT;playerIndex++) {
  void *player = (*(void ***)controller)[playerIndex];
  if (player && func_02138ae8(player) && func_02138d60(player)==2) {
   switch(((s32 (*)(void *))func_02138c54)(player)) {
   case 0: break;
   case 1: case 2: if (func_02138c1c(player)==0) needsAttenuation=1; break;
   case 3: case 4: break;
   }
  }
 }
 switch(*(s8 *)((u8 *)controller+ACSV_AUTO_FADE_STATE_OFFSET)) {
 case 0:
  if (needsAttenuation==1) {
   func_02126cb0(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD],-((s32 *)controller)[ACSV_AUTO_FADE_DEPTH_WORD],((s32 *)controller)[ACSV_AUTO_FADE_DOWN_TIME_WORD],0,0);
   func_021267c0(controller,1);
  }
  break;
 case 1:
  if (needsAttenuation==0) {
   s32 remainingFrames=func_021267c8(controller);
   func_02126cb0(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD],0,remainingFrames,0,0);
   func_021267c0(controller,3);
  } else if (func_02126c88(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD])==0) func_021267c0(controller,2);
  break;
 case 2:
  if (needsAttenuation==0) {
   func_02126cb0(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD],0,((s32 *)controller)[ACSV_AUTO_FADE_UP_TIME_WORD],0,0);
   func_021267c0(controller,3);
  }
  break;
 case 3:
  if (needsAttenuation==1) {
   s32 remainingFrames=func_02126804(controller);
   func_02126cb0(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD],-((s32 *)controller)[ACSV_AUTO_FADE_DEPTH_WORD],remainingFrames,0,0);
   func_021267c0(controller,1);
  } else if (func_02126c88(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD])==0) func_021267c0(controller,0);
  break;
 }
 func_02126d40(((void **)controller)[ACSV_AUTO_FADE_TWEEN_WORD]);
}

/* Reset the automatic attenuation controller and its default fade timings. */
void func_02126778(void *controllerData) {
    AcsvAutoFadeController *controller = controllerData;
    controller->players = NULL;
    controller->fader = NULL;
    func_02013878(controller->faderWork, 0, 0x44);
    controller->enabled = 0;
    controller->state = ACSV_AUTO_FADE_IDLE;
    controller->downTime = 0x1e;
    controller->upTime = 0x3c;
    controller->depth = 0x78;
}

void func_021267c0(void *arg0, u8 arg1) {
    *(u8 *)((u8 *)arg0 + 0x50) = arg1;
}

/* Scale the fade-down time by current attenuation when reversing toward full volume. */
s32 func_021267c8(s32 *controller) {
    s32 downTime;
    if (controller[ACSV_AUTO_FADE_DEPTH_WORD] == 0) {
        return 0;
    }
    downTime = controller[ACSV_AUTO_FADE_DOWN_TIME_WORD];
    return downTime - (downTime * (s32)func_02126c90((void *)controller[ACSV_AUTO_FADE_TWEEN_WORD])) / -controller[ACSV_AUTO_FADE_DEPTH_WORD];
}

/* Scale the fade-down duration to reverse an in-progress restoration of volume. */
s32 func_02126804(s32 *controller) {
    if (controller[ACSV_AUTO_FADE_DEPTH_WORD] == 0) {
        return 0;
    }
    return controller[ACSV_AUTO_FADE_DOWN_TIME_WORD] - (controller[ACSV_AUTO_FADE_UP_TIME_WORD] * (s32)func_02126c90((void *)controller[ACSV_AUTO_FADE_TWEEN_WORD])) / -controller[ACSV_AUTO_FADE_DEPTH_WORD];
}

/* Publish the ADXCS version string and acquire the default sound server. */
void func_02126844(void) {
    data_02156580[ADXCS_VERSION_STRING_WORD] = (u32)data_02145000;
    func_02125ea4(data_02156580[ADXCS_DEFAULT_SERVER_WORD]);
}

extern s32 func_0212689c(s32, s32, s32);
extern void func_02125ea4(u32);
extern const u8 data_02145000[];
extern u32 data_02156580[2];
/* Create a sound on the default server between the library's entry and exit hooks. */
s32 func_02126868(s32 soundConfig, s32 workMemory, s32 workSize) {
    s32 soundHandle;
    func_02126c18();
    soundHandle = func_0212689c(soundConfig, workMemory, workSize);
    func_02126c1c();
    return soundHandle;
}

/* Create a sound object on the default sound server using the supplied work memory. */
s32 func_0212689c(s32 soundConfig, s32 workMemory, s32 workSize) {
    return func_02126010(data_02156580[1], soundConfig, workMemory, workSize);
}

extern void func_02126c18(void);
extern void func_021268e4(void *);
extern void func_02126c1c(void);
extern BOOL func_0212646c(void *);
extern BOOL func_021265b4(void *);
extern void func_021265dc(void *);
extern BOOL func_02138ae8(void *);
extern void func_0213904c(void *);
extern BOOL func_021265bc(void *);
extern s32 func_02138d60(void *);
extern u32 func_021265c4(void *);
extern void func_02139034(void *, u32);
extern void func_0213905c(void *);
extern void func_021263ac(void *, void *);
void func_021268c8(void *arg0) {
    func_02126c18();
    func_021268e4(arg0);
    func_02126c1c();
}

extern void func_021260ec(u32, void *);
extern s32 func_02126010(u32, s32, s32, s32);
extern void func_0212698c(void);
extern void func_021269ec(void);
void func_021268e4(void *arg0) {
    func_021260ec(data_02156580[1], arg0);
}

void *func_02126900(void *configData) {
    /* Calculate ACSV work memory requirements between the platform hooks. */
    void *workSize;
    func_02126c18();
    workSize = func_02126924(configData);
    func_02126c1c();
    return workSize;
}

extern void *func_02126134(u32, void *);
extern u8 data_02156588[52];
extern u8 data_021565bc[52];
void *func_02126924(void *arg0) {
    return func_02126134(data_02156580[1], arg0);
}

extern void func_02126964(void);
void func_02126940(void *sound, void *filename) {
    /* Queue a sound filename between the ACSV entry and exit hooks. */
    func_02126c18();
    ((void (*)(void *, void *))func_02126964)(sound, filename);
    func_02126c1c();
}

void func_02126964(void) {
    func_02138af0();
}

void func_02126970(void *arg0) {
    func_02126c18();
    ((void (*)(void *))func_0212698c)(arg0);
    func_02126c1c();
}

extern void func_02138b40(void);
void func_0212698c(void) {
    func_02138b40();
}

/* Set pause state on all sound decoders between middleware entry and exit hooks. */
void func_02126998(void *sound, void *paused) {
    func_02126c18();
    ((void (*)(void *, void *))func_021269bc)(sound, paused);
    func_02126c1c();
}

extern void func_02138ba8(void);
void func_021269bc(void) {
    func_02138ba8();
}

/* Query the ACSV player's combined channel status between platform entry and exit hooks. */
void *func_021269c8(void *player) {
    void *playbackStatus;
    func_02126c18();
    playbackStatus = ((void *(*)(void *))func_021269ec)(player);
    func_02126c1c();
    return playbackStatus;
}

extern void func_02138c54(void);
void func_021269ec(void) {
    func_02138c54();
}

/* Set the sound's target output volume between the middleware entry and exit hooks. */
void func_021269f8(void *sound, void *targetVolume) {
    func_02126c18();
    ((void (*)(void *, void *))func_02126a1c)(sound, targetVolume);
    ACSV_Leave();
}

extern void func_02138d68(void);
void func_02126a1c(void) {
    func_02138d68();
}

void func_02126a28(void *sound, void *fadeOutTicks) {
    /* Set the sound's fade-out duration between the ACSV entry and exit hooks. */
    func_02126c18();
    ((void (*)(void *, void *))func_02126a4c)(sound, fadeOutTicks);
    func_02126c1c();
}

extern void func_02138dd8(void);
void func_02126a4c(void) {
    func_02138dd8();
}

/* Set the sound fade-in duration in player ticks between middleware entry and exit hooks. */
void func_02126a58(void *sound, void *durationTicks) {
    func_02126c18();
    ((void (*)(void *, void *))func_02126a7c)(sound, durationTicks);
    func_02126c1c();
}

extern void func_02138de0(void);
void func_02126a7c(void) {
    func_02138de0();
}

/* Set the sound volume-fade duration between middleware entry and exit hooks. */
void func_02126a88(void *sound, void *durationTicks) {
    func_02126c18();
    ((void (*)(void *, void *))func_02126aac)(sound, durationTicks);
    func_02126c1c();
}

extern void func_02138de8(void);
void func_02126aac(void) {
    func_02138de8();
}

void func_02126ab8(void *sound, void *delayTicks) {
    /* Set the signed restart delay between the middleware entry and exit hooks. */
    func_02126c18();
    ((void (*)(void *, void *))func_02126adc)(sound, delayTicks);
    func_02126c1c();
}

extern void func_02138df0(void);
void func_02126adc(void) {
    func_02138df0();
}

/* Set the sound fade interval between middleware entry and exit hooks. */
void func_02126ae8(void *sound, void *intervalTicks) {
    func_02126c18();
    ((void (*)(void *, void *))func_02126b0c)(sound, intervalTicks);
    func_02126c1c();
}

extern void func_02138df8(void);
void func_02126b0c(void) {
    func_02138df8();
}

extern void func_02126b34(void);
extern void func_02126b5c(void);
extern void func_02126bc4(void);
void func_02126b18(void *arg0) {
    func_02126c18();
    ((void (*)(void *))func_02126b34)(arg0);
    func_02126c1c();
}

extern void func_02138e00(void);
void func_02126b34(void) {
    func_02138e00();
}

void func_02126b40(void *arg0) {
    func_02126c18();
    ((void (*)(void *))func_02126b5c)(arg0);
    func_02126c1c();
}

extern void func_02138ea4(void);
void func_02126b5c(void) {
    func_02138ea4();
}

extern s32 func_02126b94(void *, void *);
/* Query a sound player's decoder between the middleware's entry and exit hooks. */
s32 func_02126b68(void *soundObject, void *playerIndex) {
    s32 decoder;
    func_02126c18();
    decoder = func_02126b94(soundObject, playerIndex);
    func_02126c1c();
    return decoder;
}

extern s32 func_02138f34(void *, void *);
s32 func_02126b94(void *arg0, void *arg1) {
    return func_02138f34(arg0, arg1);
}

/* Query the sound's slot count between the library's enter and leave hooks. */
void *func_02126ba0(void *sound) {
    void *slotCount;
    func_02126c18();
    slotCount = ((void *(*)(void *))func_02126bc4)(sound);
    func_02126c1c();
    return slotCount;
}

extern void func_02138f98(void);
void func_02126bc4(void) {
    func_02138f98();
}

extern void func_02126be4(void);
void func_02126bd0(void) {
    func_02126c18();
    func_02126be4();
    func_02126c1c();
}

void func_02126be4(void) {
    func_0212642c((void *)data_02156580[1]);
    ((void (*)(void))func_021265a8)();
}

extern void func_0213809c(void);
void func_02126c00(void) {
    func_0213809c();
}

extern void func_021380ac(void);
void func_02126c0c(void) {
    func_021380ac();
}

void func_02126c18(void) {
}

void func_02126c1c(void) {
}

extern void func_0212bda8(void);
void func_02126c20(void) {
    func_0212bda8();
}

void func_02126e70(void *);
/* Validate caller-provided work memory and initialize an ACSFDR audio fader. */
void *func_02126c2c(void *work, u32 workSize) {
    if (work == NULL) {
        ((void (*)(void *))func_02126c20)(data_02156588);
        return NULL;
    }
    if (workSize < AUDIO_GAIN_WORK_BYTES) {
        ((void (*)(void *))func_02126c20)(data_021565bc);
        return NULL;
    }
    func_02126e70(work);
    return work;
}

extern void func_02126e70(void *);
void func_02126c74(void *arg0) {
    if (arg0 != NULL) {
        func_02126e70(arg0);
    }
}

s32 func_02126c88(s8 *arg0) {
    return *arg0;
}

u32 func_02126c90(void *arg0) {
    return *(u32 *)((u8 *)arg0 + 0x1c);
}

void func_02126c98(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x1c) = arg1;
    *(s32 *)((u8 *)arg0 + 0x20) = func_0212716c((s32)arg0, arg1);
}

/* Configure a gain ramp and its delays, invoking the start callback immediately when no delay is needed. */
void func_02126cb0(void *fader, s32 targetDb10, s32 rampFrames, s32 startDelay, s32 endDelay) {
    s32 previousTarget = *(s32 *)((u8 *)fader + AUDIO_GAIN_TARGET_DB10);
    s32 gainStep;
    *(s32 *)((u8 *)fader + 0x28) = previousTarget;
    *(s32 *)((u8 *)fader + AUDIO_GAIN_TARGET_DB10) = targetDb10;
    gainStep = func_02126f08((s32)fader, *(s32 *)((u8 *)fader + AUDIO_GAIN_DB10), targetDb10, rampFrames);
    *(s32 *)((u8 *)fader + AUDIO_GAIN_START_DELAY) = startDelay;
    *(s32 *)((u8 *)fader + AUDIO_GAIN_END_DELAY) = endDelay;
    *(s32 *)((u8 *)fader + AUDIO_GAIN_STEP) = gainStep;
    *(s32 *)((u8 *)fader + AUDIO_GAIN_TICK) = 0;
    *(s32 *)((u8 *)fader + AUDIO_GAIN_HOLD_START) = 0;
    if (startDelay > 0) {
        *(u8 *)fader = AUDIO_GAIN_WAITING;
        return;
    }
    *(u8 *)fader = AUDIO_GAIN_RAMPING;
    func_02127350(fader);
}

void func_02126d1c(void *fader) {
    /* Apply the fade target, stop the ramp, and invoke its completion callback. */
    func_02126c98(fader, *(s32 *)((u8 *)fader + AUDIO_GAIN_TARGET_DB10));
    *(u8 *)fader = AUDIO_GAIN_IDLE;
    func_0212737c(fader);
}

extern s32 func_02126f50(void *, s32);
extern void func_02126c98(void *, s32);
/* Advance a delayed gain fade, clamp its ramp, and invoke start/end callbacks. */
void func_02126d40(u8 *fader) {
    s32 state = func_02126c88((s8 *)fader);
    if (state == AUDIO_GAIN_IDLE) {
        return;
    }
    *(s32 *)(fader + AUDIO_GAIN_TICK) += 1;
    if (*(s32 *)(fader + AUDIO_GAIN_TICK) < *(s32 *)(fader + AUDIO_GAIN_START_DELAY)) {
        return;
    }
    if (state == AUDIO_GAIN_WAITING) {
        state = AUDIO_GAIN_RAMPING;
        fader[0] = AUDIO_GAIN_RAMPING;
        func_02127350(fader);
    }
    if (state == AUDIO_GAIN_RAMPING) {
        s32 gain = *(s32 *)(fader + AUDIO_GAIN_CURRENT) + *(s32 *)(fader + AUDIO_GAIN_STEP);
        *(s32 *)(fader + AUDIO_GAIN_CURRENT) = gain;
        if (gain <= 0) {
            gain = 0;
        }
        *(s32 *)(fader + AUDIO_GAIN_CURRENT) = gain;
        if (gain >= AUDIO_GAIN_FULL_SCALE) {
            gain = AUDIO_GAIN_FULL_SCALE;
        }
        *(s32 *)(fader + AUDIO_GAIN_CURRENT) = gain;
        *(s32 *)(fader + AUDIO_GAIN_DB10) = func_02126f50(fader, gain);
        if ((*(s32 *)(fader + AUDIO_GAIN_STEP) > 0 && *(s32 *)(fader + AUDIO_GAIN_DB10) >= *(s32 *)(fader + AUDIO_GAIN_TARGET_DB10)) ||
            (*(s32 *)(fader + AUDIO_GAIN_STEP) < 0 && *(s32 *)(fader + AUDIO_GAIN_DB10) <= *(s32 *)(fader + AUDIO_GAIN_TARGET_DB10)) ||
            *(s32 *)(fader + AUDIO_GAIN_STEP) == 0) {
            func_02126c98(fader, *(s32 *)(fader + AUDIO_GAIN_TARGET_DB10));
            *(s32 *)(fader + AUDIO_GAIN_HOLD_START) = *(s32 *)(fader + AUDIO_GAIN_TICK);
            state = AUDIO_GAIN_HOLDING;
            fader[0] = AUDIO_GAIN_HOLDING;
        }
    }
    if (state != AUDIO_GAIN_HOLDING) {
        return;
    }
    if (*(s32 *)(fader + AUDIO_GAIN_TICK) - *(s32 *)(fader + AUDIO_GAIN_HOLD_START) < *(s32 *)(fader + AUDIO_GAIN_END_DELAY)) {
        return;
    }
    fader[0] = AUDIO_GAIN_IDLE;
    func_0212737c(fader);
}

void func_02126e50(void *arg0, u32 arg1, u32 arg2, u32 arg3) {
    *(u32 *)((u8 *)arg0 + 0x2c) = arg1;
    *(u32 *)((u8 *)arg0 + 0x30) = arg2;
    *(u32 *)((u8 *)arg0 + 0x34) = arg3;
}

void func_02126e60(void *arg0, u32 arg1, u32 arg2, u32 arg3) {
    *(u32 *)((u8 *)arg0 + 0x38) = arg1;
    *(u32 *)((u8 *)arg0 + 0x3c) = arg2;
    *(u32 *)((u8 *)arg0 + 0x40) = arg3;
}

/* Reset a gain fader to silence and clear its timing and callbacks. */
void func_02126e70(void *faderData) {
    u8 *fader = faderData;
    s32 silenceDb10 = AUDIO_GAIN_SILENCE_DB10;
    fader[0] = AUDIO_GAIN_IDLE;
    *(s32 *)(fader + AUDIO_GAIN_STEP) = 0;
    *(s32 *)(fader + AUDIO_GAIN_TICK) = 0;
    *(s32 *)(fader + AUDIO_GAIN_HOLD_START) = 0;
    *(s32 *)(fader + AUDIO_GAIN_START_DELAY) = 0;
    *(s32 *)(fader + AUDIO_GAIN_END_DELAY) = 0;
    fader[AUDIO_GAIN_CURVE_FIELD] = 0;
    *(s32 *)(fader + AUDIO_GAIN_DB10) = silenceDb10;
    *(s32 *)(fader + AUDIO_GAIN_CURRENT) = 0;
    *(s32 *)(fader + AUDIO_GAIN_TARGET_DB10) = silenceDb10;
    *(s32 *)(fader + 0x28) = silenceDb10;
    fader[0x2c] = 0;
    fader[0x2d] = 0;
    fader[0x2e] = 0;
    fader[0x2f] = 0;
    fader[0x30] = 0;
    fader[0x31] = 0;
    fader[0x32] = 0;
    fader[0x33] = 0;
    fader[0x34] = 0;
    fader[0x35] = 0;
    fader[0x36] = 0;
    fader[0x37] = 0;
    fader[0x38] = 0;
    fader[0x39] = 0;
    fader[0x3a] = 0;
    fader[0x3b] = 0;
    fader[0x3c] = 0;
    fader[0x3d] = 0;
    fader[0x3e] = 0;
    fader[0x3f] = 0;
    fader[0x40] = 0;
    fader[0x41] = 0;
    fader[0x42] = 0;
    fader[0x43] = 0;
}

s32 func_0212716c(s32, s32);
s32 func_02126f08(s32 fader, s32 startDb10, s32 targetDb10, s32 rampFrames) {
    /* Calculate the per-frame gain change between two decibel levels. */
    s32 targetGain;
    s32 startGain;
    if (rampFrames <= 0) {
        return AUDIO_GAIN_FULL_SCALE;
    }
    targetGain = func_0212716c(fader, targetDb10);
    startGain = func_0212716c(fader, startDb10);
    return (targetGain - startGain) / rampFrames;
}

