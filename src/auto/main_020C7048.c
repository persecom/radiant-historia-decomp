/* 33 functions from 0x020C641C to 0x020C7408 (main), found by ds-decomp. */
#include "common.h"
s32 func_020c6d78(void *arg0);
void func_020c6da0(void *arg0);
s32 func_020c6db4(void);
s32 func_020c6dbc(u8 *arg0);
void func_020c6de0(void *arg0);
s32 func_020c6df4(u8 *arg0);
void func_020c6f04(u8 *arg0, u16 arg1);
void func_020c6f0c(u8 *arg0, u16 arg1);
s32 func_020c6f14(u8 *arg0);
void func_020c706c(u8 *arg0, u8 arg1);
void func_020c7074(u8 *arg0, u8 arg1, u8 arg2);
s32 func_020c7080(void);
void func_020c7088(u8 *arg0, u8 arg1);
s32 func_020c71bc(u8 *arg0);
void func_020c71d8(void *arg0);
s32 func_020c71ec(u8 *p);
s32 func_020c7384(void);
typedef struct { s16 x,y,w,h; } Unk_020c71ec_Rect;

extern void func_0210c5dc(void *);
extern void *func_020c641c();
extern u32 data_02155c3c;
extern void *func_0210c594(u32,u32);
extern s32 func_021112b0();
extern s32 func_021110d0();
extern s32 func_0211128c();
extern s32 func_021110a8();
extern s32 func_020c8b90();
extern s32 func_020c8ba0();
extern s32 func_020c8bb4();
extern s32 func_020c8268();
extern s32 func_020c8278();
extern s32 func_020c82a8();
extern s32 func_020c8588();
extern s32 func_020c8590();
extern s32 func_020c862c();
extern s32 func_020c8634();
extern s32 func_020c8650();
extern s32 func_020c8624();
extern s32 func_020c85ac();
extern s32 func_020c77d8();
extern s32 func_020c7818();
extern s32 func_020c786c();
extern s32 func_020c7fe4();
extern s32 func_020c7ff4();
extern s32 func_020c805c();
extern s32 func_020c80ac();
extern s32 func_020c8124();
extern s32 func_020c8008();
extern s32 func_020c7604();
extern s32 func_020c760c();
extern s32 func_020c812c();
extern s32 func_020c813c();
extern s32 func_020c8150();
extern s32 func_020c7440();
extern s32 func_020c7448();
extern s32 func_020c745c();
extern s32 func_02112ae8();
extern s32 func_02112c94();
extern s32 func_02112ce0();
extern s32 func_02112d64();
extern s32 func_02112d74();
extern s32 func_02112cf4();
extern s32 func_02112d88();
extern s32 func_02110b94();
extern s32 func_0211104c();
extern s32 func_0211129c();
extern s32 func_021111f4();
extern s32 func_02111674();
extern s32 func_02111708();
extern s32 func_021117b0();
extern s32 func_021117dc();
extern s32 func_02111a18();
extern s32 func_02111a28();
extern s32 func_02111a3c();
extern s32 func_02112110();
extern s32 func_02112198();
extern s32 func_02112214();
extern s32 func_0211223c();
extern s32 func_02112554();
extern s32 func_02112564();
extern s32 func_02112578();
extern s32 func_021100e4();
extern s32 func_021101cc();
extern s32 func_02110228();
extern s32 func_0211023c();
extern s32 func_02110288();
extern s32 func_02110340();
extern s32 func_02110350();
extern s32 func_02110364();
extern s32 func_02110428();
extern s32 func_02110464();
extern s32 func_021104c0();
extern s32 func_021104d4();
extern s32 func_02110868();
extern s32 func_02110878();
extern s32 func_0211088c();
extern s32 func_02112690();
extern s32 func_021128c4();
extern s32 func_021128d4();
extern s32 func_021128f4();
extern s32 func_020c87a4();
extern s32 func_020c87f8();
extern s32 func_020c885c();
extern s32 func_020c8948();
extern s32 func_020c8958();
extern s32 func_020c8b88();
extern s32 func_020c8a14();
extern s32 func_020c896c();
extern s32 func_020c8a6c();
extern s32 func_020c8a08();
extern s32 func_021128fc();
extern s32 func_02112ac0();
extern s32 func_02112ae0();
extern s32 func_020c6324();
extern s32 func_020c636c();
extern s32 func_020c6334();
extern s32 func_020c6348();
extern s32 func_020c6414();
extern s32 func_020c8c08();
extern s32 func_020c8d24();
extern s32 func_020c8d70();
extern s32 func_020c8d98();
extern s32 func_020c8ec0();
extern s32 func_020c8ed0();
extern s32 func_020c8e5c();
extern s32 func_020ba78c();
extern s32 func_020ba7f8();
extern s32 func_020baba8();
extern s32 func_020babc8();
extern s32 func_020c874c();
extern s32 func_020c8780();
extern s32 func_020c7438();
extern void func_020c738c(void *, s32, s32);
extern s32 func_020c73c0();
extern void func_021098ac(void *);
extern void func_020a3bbc(u16);
 extern s16 data_02160220[10];
extern s16 data_02162908[4];
extern u16 data_021628f8;
extern u16 data_021626aa;
void func_020c6ef4(u8 *arg0);
s32 func_020c6e40(void *arg0, u8 *arg1, s32 arg2, s32 arg3);
void func_020c6e2c(void *, void *);

#pragma opt_lifetimes off
extern u32 data_02160218[2];

#pragma opt_lifetimes on

extern s32 func_020c73d8();
extern s32 func_020c6fe4(u8 *);
extern s32 func_020c7048(u8 *);
extern void func_020c7090(u8 *);

#pragma push
#pragma optimization_level 3
extern s16 data_02162908[];
#pragma optimization_level 3

/* Advance the release delay; report ready only when it was already zero. */
s32 func_020c7048(u8 *widget) {
    if (widget[UI_WIDGET_RELEASE_COUNTDOWN] != 0) {
        widget[UI_WIDGET_RELEASE_COUNTDOWN]--;
    } else {
        return 1;
    }
    return 0;
}

void func_020c706c(u8 *arg0, u8 arg1) {
    arg0[0x42] = arg1;
}

void func_020c7074(u8 *arg0, u8 arg1, u8 arg2) {
    arg0[0x44] = arg1;
    arg0[0x45] = arg2;
}

s32 func_020c7080(void) {
    return 1;
}

void func_020c7088(u8 *arg0, u8 arg1) {
    arg0[0x43] = arg1;
}

void func_020c70a0(u8 *arg0, u8 arg1);
void func_020c7090(u8 *arg0) {
    func_020c70a0(arg0, 4);
}

/* Mark the widget pressed and start its release delay. */
void func_020c70a0(u8 *widget, u8 releaseDelay) {
    func_020c738c(widget, UI_WIDGET_FLAG_PRESSED, UI_WIDGET_FLAG_PRESSED);
    widget[UI_WIDGET_RELEASE_COUNTDOWN] = releaseDelay;
}

/* Update touch selection and its repeat delay, clearing touch flags when input ends. */
s32 func_020c70c0(u8 *widget, u32 heldKeyMask) {
    if (((u16 *)data_02162908)[2] == 0) {
        goto checkHeldKeys;
    }
    if (data_021628f8 == 0) {
        goto continueTouch;
    }
    if (func_020c6fe4(widget) != 0) {
        goto continueTouch;
    }
    func_020c7090(widget);
    func_020c738c(widget, 0x10, 0x10);
    widget[UI_TOUCH_REPEAT_COUNTDOWN] = UI_TOUCH_REPEAT_DELAY;
    return 1;
continueTouch:
    if (func_020c6fe4(widget) != 0) {
        goto clearTouchFlags;
    }
    if (widget[UI_TOUCH_REPEAT_COUNTDOWN] != 0) {
        goto advanceRepeatCountdown;
    }
    if (func_020c73d8(widget) == 0) {
        goto clearTouchFlags;
    }
    return 1;
advanceRepeatCountdown:
    widget[UI_TOUCH_REPEAT_COUNTDOWN]--;
    return 0;
checkHeldKeys:
    if ((data_021626aa & heldKeyMask) != 0) {
        return 0;
    }
clearTouchFlags:
    if (func_020c7048(widget) != 0) {
        func_020c738c(widget, 0, 2);
        func_020c738c(widget, 0, 0x10);
    }
    return 0;
}

s32 func_020c71bc(u8 *arg0) {
    func_020c6dbc(arg0);
    *(s32 *)(arg0 + 0x4c) = 1;
    return 0;
}

void func_020c71d8(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

/* Draw the absolute decimal value using the selected alignment, then restore both rectangles. */
s32 func_020c71ec(u8 *widget) {
    s32 remainingValue=*(s32*)(widget+UI_NUMBER_VALUE);
    u8 digitCount=0;
    UiNumberRect sourceRect,destRect;
    u32 digitIndex;
    if(remainingValue!=0) { while(remainingValue!=0){digitCount++;remainingValue/=10;} } else digitCount=1;
    sourceRect=*(UiNumberRect*)(widget+UI_NUMBER_SOURCE_RECT);
    destRect=*(UiNumberRect*)(widget+UI_NUMBER_DEST_RECT);
    *(volatile u32*)0x40004a4=(widget[UI_NUMBER_ALPHA]<<16)|0xc0;
    remainingValue=*(s32*)(widget+UI_NUMBER_VALUE); if(remainingValue<0)remainingValue=-remainingValue;
    for(digitIndex=0;digitIndex<digitCount;digitIndex++){
        u8 digit=remainingValue%10;
        remainingValue/=10;
        *(s16*)(widget+UI_NUMBER_SOURCE_RECT)=sourceRect.x+digit*sourceRect.w;
        switch(widget[UI_NUMBER_ALIGNMENT]){
            case UI_NUMBER_ALIGN_LEFT:*(s16*)(widget+UI_NUMBER_DEST_RECT)=destRect.x+destRect.w*(digitCount-digitIndex-1);break;
            case UI_NUMBER_ALIGN_RIGHT:*(s16*)(widget+UI_NUMBER_DEST_RECT)=destRect.x-digitIndex*destRect.w;break;
            case UI_NUMBER_ALIGN_RIGHT_TIGHT:*(s16*)(widget+UI_NUMBER_DEST_RECT)=destRect.x-digitIndex*destRect.w;if(digitIndex!=0)(*(s16*)(widget+UI_NUMBER_DEST_RECT))++;break;
        }
        func_020c6e2c(widget,widget+UI_NUMBER_QUAD);
    }
    *(s16*)(widget+UI_NUMBER_SOURCE_RECT)=sourceRect.x;
    *(s16*)(widget+UI_NUMBER_DEST_RECT)=destRect.x;
    return 0;
}

s32 func_020c7384(void) {
    return 2;
}

/* Replace the selected bits in the widget's flags, preserving all other bits. */
void func_020c738c(void *widget, s32 flagValues, s32 flagMask) {
    *(volatile u16 *)((u8 *)widget + 0x2c) &= (u16)~flagMask;
    *(volatile u16 *)((u8 *)widget + 0x2c) |= (u16)(flagValues & flagMask);
}

u16 func_020c73b8(u16 *arg0) {
    return arg0[0x16];
}

s32 func_020c73c0(u16 *arg0) {
    return (func_020c73b8(arg0) & 1) == 0;
}

s32 func_020c73d8(u16 *arg0) {
    return (func_020c73b8(arg0) & 2) != 0;
}

s32 func_020c73f0(u16 *arg0) {
    return (func_020c73b8(arg0) & 0x10) != 0;
}

