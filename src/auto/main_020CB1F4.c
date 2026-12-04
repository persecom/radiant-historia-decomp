/* 6 functions from 0x020CB1F4 to 0x020CC09C (main), found by ds-decomp. */
#include "common.h"
#include "camera_restore_fade.h"
typedef struct { u32 _[0x5a6]; } SaveWork1698;

extern u32 data_02155c3c;
extern u8 *data_02160078;
extern u32 data_02162858[2];
extern u32 data_02162854;
extern u8 *data_02160204;
extern u8 data_021512f0;
extern char data_021512f8[];
extern char data_02151304[];
extern char data_02151318[];
extern char data_02151334[];
extern char data_02151340[];
extern char data_02151350[];
extern char data_02151368[];

extern void func_02089550(void);
extern void func_02089578(void);
extern void func_020cd0ac(void);
extern void func_020cd0b0(void);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_020cda64(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_020ccd34(s32);

extern void *func_0210c594(u32, s32);
extern void func_0210c5dc(void *);
extern void func_020a2c20(void);
extern void func_021070c4(void);
extern void func_0210f6d4(void);
extern void func_020a31c8(s32);
extern void func_021167ac(void *, u16);
extern void *func_020a94b8(s32);
extern void *func_020a8604(s32, s32);
extern void *func_020a84b8(s32, s32);
extern void func_020a8810(void *, u32);
extern void func_020a9830(void *, void *, u32, u32, u32, u32);
extern void func_020a9610(u32 *, void **, u32, u32, u32, u32);
extern s32 func_020bdf24(const char *, ...);
extern void *func_020c6d5c(u32);
extern s32 func_020c8344(void *, s32, s32);
extern void func_020c8640(void *, u32);
extern void func_020c83f4(void *, s32, s32, s32);
extern void func_020c738c(void *, s32, s32);
extern s32 func_0210e600(void);
extern void func_0210e620(s32);
extern void func_02021a3c(void);
extern u32 func_02021a50(void);
extern void func_0210dc88(void);
extern void func_020cea74(void *);
extern void func_020cdf18(void);
extern u8 *func_020cda08(u32, u16);
extern u8 *func_020cdbc4(u16, u32, u16, u16, s16, s8, u16, u8, u8);
extern void func_020cc09c(void);
extern void func_020ce8d4(void);
extern u8 *data_02160238;

void func_020cb1f4(void) {
}

void func_020cb1f8(void) {
}

extern u8 *data_02160234;
extern u8 *data_0216020c;
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_020bec04(u16);
extern void func_020bebc8(u16);
void func_020cb1fc(void) {
    /* Restore camera angles and fade both displays in, hold, then fade out. */
    u8 *transition = data_02160234;
    *(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) += 1;
    if (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) > CAMERA_RESTORE_DURATION) {
        *(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) = CAMERA_RESTORE_DURATION;
    }
    func_020bec04(*(u32 *)(data_0216020c + CAMERA_RESTORE_SAVED_PITCH));
    func_020bebc8(*(u32 *)(data_0216020c + CAMERA_RESTORE_SAVED_YAW));
    if (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) <= CAMERA_RESTORE_FADE_FRAMES) {
        data_02162884 = (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) * CAMERA_RESTORE_BRIGHTNESS_RANGE) / CAMERA_RESTORE_FADE_FRAMES - CAMERA_RESTORE_BRIGHTNESS_RANGE;
        data_02162814 = (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) * CAMERA_RESTORE_BRIGHTNESS_RANGE) / CAMERA_RESTORE_FADE_FRAMES - CAMERA_RESTORE_BRIGHTNESS_RANGE;
    } else if (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) > CAMERA_RESTORE_HOLD_GATE && *(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) <= CAMERA_RESTORE_FADE_OUT_START) {
        data_02162884 = 0;
        data_02162814 = 0;
    } else if (*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) > CAMERA_RESTORE_FADE_OUT_START) {
        data_02162884 = -((*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) - CAMERA_RESTORE_FADE_OUT_START) * CAMERA_RESTORE_BRIGHTNESS_RANGE) / CAMERA_RESTORE_FADE_FRAMES;
        data_02162814 = -((*(s16 *)(transition + CAMERA_RESTORE_FADE_TIMER) - CAMERA_RESTORE_FADE_OUT_START) * CAMERA_RESTORE_BRIGHTNESS_RANGE) / CAMERA_RESTORE_FADE_FRAMES;
    }
}

#pragma push
#pragma optimization_level 4
#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma scheduling off
