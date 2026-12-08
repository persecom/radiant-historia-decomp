/* 40 functions from 0x02126F50 to 0x02127E74 (main), found by ds-decomp. */
#include "common.h"
static inline void init_playback_02127ad0(u8 *obj) {
    *(s16 *)(obj + 0x46) = 0;
    obj[0x6c] = 1;
    *(s32 *)(obj + 0x54) = 0;
    *(s32 *)(obj + 0x58) = 0;
    *(s32 *)(obj + 0x5c) = 0;
    *(s16 *)(obj + 0x60) = 0;
    *(s32 *)(obj + 0x64) = 0;
    *(s16 *)(obj + 0x68) = 0;
    *(s16 *)(obj + 0x6a) = 0;
    obj[0x6d] = 1;
    obj[0x72] = 0;
    *(s32 *)(obj + 0x88) = 0;

}

extern void func_0212a9f4(void);
extern void func_0212a9f8(void);

extern u8 data_0215665c[60];
extern void *func_02127dec(void *, s32);
extern void *func_02127a9c(void *, void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void func_02127e58(void *);
extern void func_0212c3b0(void *);
extern void func_021277f4();
extern void func_02126c20(void *);
extern void func_02127600(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];
extern void (*data_02173428[])(void *);
extern void func_02127e74(void *);

extern void func_02127600(void *);
extern double func_0201e690(double);
extern double func_0201e518(double);
extern double func_0201dea0(double);
extern double func_0201e69c(double);
extern double func_0201e6b4(double);
extern double func_0201e6c0(double, double);
/* Convert fader gain to tenths of a decibel using its selected response curve. */
s32 func_02126f50(u8 *fader, s32 gain) {
    f32 decibels;
    if (gain == 0)
        return AUDIO_GAIN_SILENCE_DB10;
    if (gain == AUDIO_GAIN_FULL_SCALE)
        return 0;
    switch (*(s8 *)(fader + AUDIO_GAIN_CURVE_FIELD)) {
    default:
    case AUDIO_GAIN_CURVE_LOG:
        decibels = 200.0 * func_0201e6b4((f64)((f32)gain / 3238200.0f));
        break;
    case AUDIO_GAIN_CURVE_LINEAR:
        decibels = -960.0f + 960.0f * ((f32)gain / 3238200.0f);
        break;
    case AUDIO_GAIN_CURVE_SINE:
        decibels = 3238200.0f * (f32)func_0201e518((f64)(1.57079637f * (f32)gain / 3238200.0f));
        decibels = 200.0 * func_0201e6b4((f64)(decibels / 3238200.0f));
        break;
    case AUDIO_GAIN_CURVE_COSINE:
        decibels =
            3238200.0f * (1.0f - (f32)func_0201dea0((f64)(1.57079637f * (f32)gain / 3238200.0f)));
        decibels = 200.0 * func_0201e6b4((f64)(decibels / 3238200.0f));
        break;
    case AUDIO_GAIN_CURVE_EXPONENTIAL: {
        f32 logSilenceMagnitude = (f32)func_0201e6b4(960.0);
        decibels = 0.0f - (f32)func_0201e6c0(10.0, (f64)(logSilenceMagnitude *
                                                         (f32)(AUDIO_GAIN_FULL_SCALE - gain) /
                                                         3238200.0f));
    } break;
    }
    if (decibels <= -960.0f)
        decibels = -960.0f;
    if (decibels >= 0.0f)
        decibels = 0.0f;
    return (s32)decibels;
}

/* Convert tenths of a decibel to fader gain using the selected response curve. */
s32 func_0212716c(u8 *fader, s32 decibels) {
    f32 gain;

    if (decibels == 0) {
        return AUDIO_GAIN_FULL_SCALE;
    }
    if (decibels == AUDIO_GAIN_SILENCE_DB10) {
        return 0;
    }

    switch (*(s8 *)(fader + AUDIO_GAIN_CURVE_FIELD)) {
    case AUDIO_GAIN_CURVE_LOG:
    default:
        gain = 3238200.0f * (f32)func_0201e6c0(10.0, (f64)((f32)decibels / 200.0f));
        break;
    case AUDIO_GAIN_CURVE_LINEAR:
        gain = 3238200.0f * ((f32)(decibels - AUDIO_GAIN_SILENCE_DB10) / 960.0f);
        break;
    case AUDIO_GAIN_CURVE_SINE:
        gain = 3238200.0f * (f32)func_0201e6c0(10.0, (f64)((f32)decibels / 200.0f));
        gain = 3238200.0f * ((f32)func_0201e69c((f64)(gain / 3238200.0f)) / 1.57079637f);
        break;
    case AUDIO_GAIN_CURVE_COSINE:
        gain = 3238200.0f * (f32)func_0201e6c0(10.0, (f64)((f32)decibels / 200.0f));
        gain = 3238200.0f * ((f32)func_0201e690((f64)(1.0f - gain / 3238200.0f)) / 1.57079637f);
        break;
    case AUDIO_GAIN_CURVE_EXPONENTIAL:
        {
            f32 logSilenceMagnitude = (f32)func_0201e6b4(960.0);
            gain = 3238200.0f * (f32)func_0201e6b4((f64)(-decibels)) / logSilenceMagnitude;
        }
        break;
    }

    if (gain <= 0.0f) {
        gain = 0.0f;
    }
    if (gain >= 3238200.0f) {
        gain = 3238200.0f;
    }
    return (s32)gain;
}

/* Invoke the gain fader's start callback when one is registered. */
BOOL func_02127350(void *fader) {
    void (*callback)(void *, void *) = *(void (**)(void *, void *))((u8 *)fader + AUDIO_GAIN_START_CALLBACK);
    if (callback == NULL) {
        return FALSE;
    }
    callback(*(void **)((u8 *)fader + AUDIO_GAIN_START_ARGUMENT1), *(void **)((u8 *)fader + AUDIO_GAIN_START_ARGUMENT2));
    return TRUE;
}

/* Invoke the gain fader's end callback when one is registered. */
BOOL func_0212737c(void *fader) {
    void (*callback)(void *, void *) = *(void (**)(void *, void *))((u8 *)fader + AUDIO_GAIN_END_CALLBACK);
    if (callback == NULL) {
        return FALSE;
    }
    callback(*(void **)((u8 *)fader + AUDIO_GAIN_END_ARGUMENT1), *(void **)((u8 *)fader + AUDIO_GAIN_END_ARGUMENT2));
    return TRUE;
}

/* Validate caller-provided work memory and initialize an ACSSBADX decoder wrapper. */
void *func_021273a8(void *work, u32 workBytes) {
    if (work == NULL) {
        func_02126c20(data_021565f0);
        return NULL;
    }
    if (workBytes < ACSSBADX_WORK_BYTES) {
        func_02126c20(data_02156624);
        return NULL;
    }
    func_02127600(work);
    return work;
}

void func_021273f0(void *arg0) {
    if (arg0 != NULL) {
        func_02127600(arg0);
    }
}

#pragma push
#pragma optimization_level 3
BOOL func_02127404(void *arg0, void *arg1, void *arg2, s32 arg3) {
    void *p;
    if (*(s32 *)((u8 *)arg1 + 8) != 0) {
        p = func_02127dec(arg2, arg3 - 0xc);
    } else {
        p = func_02127a9c(*(void **)arg1, arg2, arg3 - 0xc);
    }
    *(void **)((u8 *)arg0 + 4) = p;
    if (p != NULL) {
        *(void **)((u8 *)arg0 + 8) = *(void **)arg1;
        return 1;
    }
    func_02126c20(data_0215665c);
    return 0;
}
#pragma pop
/* Destroy the wrapper's ADXT playback object and clear its handle. */
void func_02127468(void *decoderWrapper) {
    if (*(void **)((u8 *)decoderWrapper + 4) != NULL) {
        func_02127e58(*(void **)((u8 *)decoderWrapper + 4));
        *(void **)((u8 *)decoderWrapper + 4) = NULL;
    }
}

extern void func_0212789c();
extern void func_02126c20(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];
void func_0212748c(void *arg0) {
    func_0212789c(*(void **)((u8 *)arg0 + 4));
}

void func_0212749c(void *arg0) {
    func_0212c3b0(*(void **)((u8 *)arg0 + 4));
}

void func_021274ac(void *arg0) {
    func_021277f4(*(void **)((u8 *)arg0 + 4));
}

extern void func_02139bbc(void *);
extern void func_021278d8();
extern void func_02127988();
extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern void func_0212824c(void *);
void func_021274bc(void *arg0) {
    func_02139bbc(*(void **)((u8 *)arg0 + 4));
}

void func_021274cc(void *arg0) {
    func_021278d8(*(void **)((u8 *)arg0 + 4));
}

void func_021274dc(void *arg0) {
    func_02127988(*(void **)((u8 *)arg0 + 4));
}

void func_021274ec(void *arg0) {
    func_0212824c(*(void **)((u8 *)arg0 + 4));
}

extern void func_0212879c(void *);
extern void func_021287d0(void *);
void func_021274fc(void *arg0) {
    func_0212879c(*(void **)((u8 *)arg0 + 4));
}

void func_0212750c(void *arg0) {
    func_021287d0(*(void **)((u8 *)arg0 + 4));
}

extern s32 func_021282cc(void *);
extern void func_021284bc(void *, s32);
/* Map the audio player's internal playback state to its public state group. */
s32 func_0212751c(void *playerHandle) {
    switch (func_021282cc(*(void **)((u8 *)playerHandle + 4))) {
    case 0:
        return 0;
    case 1:
    case 2:
        return 1;
    case 3:
    case 4:
        return 2;
    case 5:
        return 3;
    case 6:
        return 4;
    default:
        return 4;
    }
}

void func_02127580(void *playerHandle, s32 volumeDb10) {
    /* Clamp volume to the silence floor and apply it to the audio player. */
    if (volumeDb10 < AUDIO_GAIN_SILENCE_DB10) {
        volumeDb10 = AUDIO_GAIN_SILENCE_DB10;
    }
    func_021284bc(*(void **)((u8 *)playerHandle + 4), volumeDb10);
}

extern s32 func_02128530(void *);
s32 func_021275a0(void *arg0) {
    return func_02128530(*(void **)((u8 *)arg0 + 4));
}

void func_021275b0(void *arg0, s32 arg1, s32 arg2) {
    if (arg1 != 0) {
        return;
    }
    func_021284bc(*(void **)((u8 *)arg0 + 4), arg2);
}

extern void func_0212869c(void *);
s32 func_021275cc(void *arg0, s32 arg1) {
    if (arg1 != 0) {
        return 0;
    }
    return func_02128530(*(void **)((u8 *)arg0 + 4));
}

void func_021275e8(void *arg0) {
    func_0212869c(*(void **)((u8 *)arg0 + 4));
}

s32 func_021275f8(s32 *arg0) {
    return arg0[1];
}

extern u8 data_02145040[];
extern u8 data_02156698[48];
extern void func_0212bda8(void *);
extern void func_02132bf8(void *, s32, void *);
extern void func_02128880();
void func_02127600(void *arg0) {
    *(void **)arg0 = data_02145040;
    *(u32 *)((u8 *)arg0 + 4) = 0;
    *(u32 *)((u8 *)arg0 + 8) = 0;
}

extern void *func_02013858(void *, const void *, s32);
void func_0212761c(s16 *src, s32 srcLen, s16 *dst, s32 dstLen) {
    /* Resize a PCM16 block by crossfading overlapping sections, saturating the mix. */
    if (srcLen < dstLen) {
        s32 extension = dstLen - srcLen;
        s32 overlap = srcLen - extension;
        s32 sample;
        for (sample = 0; sample < extension; sample++) {
            dst[sample] = src[sample];
        }
        for (sample = 0; sample < overlap; sample++) {
            s16 fadeOut = (s16)((overlap - sample) * src[extension + sample] / overlap);
            s16 fadeIn = (s16)(sample * src[sample] / overlap);
            s32 mixed = fadeOut + fadeIn;
            if (mixed > PCM16_MAX) {
                mixed = PCM16_MAX;
            } else if (mixed < PCM16_MIN) {
                mixed = PCM16_MIN;
            }
            dst[extension + sample] = mixed;
        }
        for (sample = 0; sample < extension; sample++) {
            dst[srcLen + sample] = src[overlap + sample];
        }
    } else if (srcLen == dstLen) {
        func_02013858(dst, src, dstLen * 2);
    } else if (srcLen > dstLen) {
        s32 removed = srcLen - dstLen;
        s32 sample;
        for (sample = 0; sample < dstLen; sample++) {
            s16 fadeOut = (s16)(src[sample] * (dstLen - sample) / dstLen);
            s16 fadeIn = (s16)(sample * src[removed + sample] / dstLen);
            s32 mixed = fadeOut + fadeIn;
            if (mixed > PCM16_MAX) {
                mixed = PCM16_MAX;
            } else if (mixed < PCM16_MIN) {
                mixed = PCM16_MIN;
            }
            dst[sample] = mixed;
        }
    }
}

extern void func_02127828(void *, void *, s32, s32);
extern void func_021278c0(void *, void *);
/* Start file-range playback between the audio library's entry and exit hooks. */
void func_021277f4(void *player, void *filename, s32 rangeStart, s32 rangeLength) {
    func_0212a9f4();
    func_02127828(player, filename, rangeStart, rangeLength);
    func_0212a9f8();
}

#pragma push
#pragma optimization_level 4
