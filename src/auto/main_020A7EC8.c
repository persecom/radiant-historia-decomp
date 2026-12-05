/* 26 functions from 0x020A7598 to 0x020A84B8 (main), found by ds-decomp. */
#include "common.h"
#include "scene_callbacks.h"
#include "scene_setup.h"
#include "gx_registers.h"
extern s32 data_02162868;
extern u8 *data_02160204;
extern void func_02108e54(s32);
extern void func_0210968c(s32,s32,s32);
extern void func_02109790(s32);
extern void func_0210dc88(void);
extern void func_020a7ec8(void);

extern u8 *data_02160140;
extern u32 data_02155c3c;
extern u32 data_02162830, data_02162834[3], data_0216281c, data_02162820[4];
extern void func_020a83a8(void),func_020a83c4(void),func_020a83e4(void);
extern u8 *func_0210c594(u32,u32);
extern void *func_020c3ca8(void),*func_020c3c78(void);
extern u8 data_02150088[16];
extern u8 data_021601d0[4];
extern u32 data_02160148[34];
extern u32 data_02160144;
extern u32 data_0216bf84;
extern u32 data_02162858[2];
extern u32 data_02162854;
extern u8 data_021436cc[264];
extern u32 (*data_02156158)(s32, s32, s32);
extern u32 func_02109c60(void *, void *);
extern void func_020a8440(void);
extern void func_020a3b84(void);
extern void func_0210e290(s32);
extern void func_020c3cd4(void *);
extern void func_020c3c94(void *);
extern void func_0210da14(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210c5dc(void *);
extern void func_0210f138(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, s32);
extern void func_0200462c(void);
extern u8 *data_0216013c;
extern u32 data_02162850;
extern u8 data_0216242c[];
extern u8 *data_02155984;
extern void func_020c3df4(void *, s32);
extern void func_020c49ec(void *);
extern void func_020c3fa0(void *);
extern void func_020c48b8(void);
extern u8 *data_021600e4;
extern void func_020c3850(void *);
extern void func_020a78f0(void);
extern void *func_020c6d5c(s32);
extern void func_020c7654(void *, s32, u32, s32, s32, s32, s32, s32, s32);
extern void func_020a7834(void);
extern void func_020a773c(void);
extern s32 func_020aa818(void *, u16);
extern void func_020c7734(void *, s32);
extern void func_020c7760(void *, s16, s16);
extern void func_020c3df4(void *, s32);
extern void func_020c6d4c(u8 *);
extern void *func_020a6360(void *, u8);

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
} Struct20_020a7598;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
} Struct36_020a7598;

typedef struct {
    Struct36_020a7598 entries[3];
} Struct108_020a7598;

extern const Struct20_020a7598 data_0214364c;
extern const Struct108_020a7598 data_02143660;
extern void *func_020a7460(void);
extern void *func_020f4d40(u32);
extern void *func_020f4c2c(u32);
extern s32 func_020f50bc(void *, void *);
extern void func_020f5114(void *, s32);
extern void func_021167f0(void *, void *);

void func_020a7ec8(void) {
    /* Tear down the setup scene, release its effects and callbacks, and reset rendering. */
    s32 zero, one;
    if (data_0216013c == NULL) return;
    zero = 0;
    data_0216bf84 = zero;
    func_020c470c();
    func_020a3b84();
    one = 1;
    func_020f0090(one);
    func_0210e290(zero);
    data_02162858[0] = zero;
    data_02162854 = zero;
    data_02155984 = data_0216242c;
    data_02162850 = one;
    func_0210b894();
    data_02162850 = zero;
    if (data_0216013c) {
        func_020c3cd4(*(void **)(data_0216013c + SCENE_SETUP_EFFECTS));
        *(u32 *)(data_0216013c + SCENE_SETUP_EFFECTS) = zero;
        func_020c3c94(*(void **)(data_0216013c + SCENE_SETUP_CONTROLLER));
        *(u32 *)(data_0216013c + SCENE_SETUP_CONTROLLER) = zero;
        func_0210da14(data_0216013c);
        func_0210da14(data_0216013c + SCENE_SETUP_UPDATE_CALLBACK_A);
        func_0210dac8(data_0216013c + SCENE_SETUP_UPDATE_CALLBACK_B);
        func_0210dba0(data_0216013c + SCENE_DRAW_CALLBACK_A);
        func_0210dbe8(data_0216013c + SCENE_DRAW_CALLBACK_B);
        func_0210db10(data_0216013c + SCENE_RENDER_LIST);
        func_0210db58(data_0216013c + SCENE_SETUP_RENDER_CALLBACK_B);
        if (data_0216013c) {
            func_0210c5dc(data_0216013c);
            data_0216013c = NULL;
        }
    }
    func_0210f138();
}

void func_020a7fe8(void) {
    /* Reset main BG3 scrolling and enable all backgrounds and sprites for the title scene. */
    *(volatile u32 *)GX_REG_BG3_SCROLL = 0;
    *(volatile u32 *)GX_REG_DISPCNT = (*(volatile u32 *)GX_REG_DISPCNT & ~GX_DISPLAY_PLANES_MASK) | GX_DISPLAY_PLANES_MASK;
}

void func_020a8010(void) {
    /* Advance the intro or title menu and wrap the menu animation frame counter. */
    u8 *controller = *(u8 **)(data_0216013c + SCENE_SETUP_CONTROLLER);
    if (*(s32 *)(controller + TITLE_CONTROLLER_STATE) == TITLE_CONTROLLER_INTRO) {
        func_020c49ec(controller);
        return;
    }
    func_020c3fa0(controller);
    *(s32 *)(data_0216013c + SCENE_SETUP_FRAME) += 1;
    if (*(s32 *)(data_0216013c + SCENE_SETUP_FRAME) >= SCENE_SETUP_FRAME_CYCLE) {
        *(s32 *)(data_0216013c + SCENE_SETUP_FRAME) -= SCENE_SETUP_FRAME_CYCLE;
    }
}

/* Draw the intro background or the title scene's foreground sprite pass. */
void func_020a8064(void) {
    u8 *scene = data_0216013c;
    if (*(s32 *)(*(u8 **)(scene + SCENE_SETUP_CONTROLLER) + TITLE_CONTROLLER_STATE) == TITLE_CONTROLLER_INTRO) {
        func_020c48b8();
        return;
    }
    func_020c3df4(*(void **)(scene + SCENE_SETUP_EFFECTS), 1);
}

/* Draw the title scene's background sprites once the intro has finished. */
void func_020a809c(void) {
    u8 *scene = data_0216013c;
    if (*(s32 *)(*(u8 **)(scene + SCENE_SETUP_CONTROLLER) + TITLE_CONTROLLER_STATE) != TITLE_CONTROLLER_INTRO) {
        func_020c3df4(*(void **)(scene + SCENE_SETUP_EFFECTS), 0);
    }
}

void func_020a80cc(void) {
}

void func_020a80d0(void) {
}

void func_020a80d4(void) {
}

void func_020a80d8(void) {
}

extern s32 data_02162868;
extern void func_02108e54(s32);
extern void func_0210968c(s32, s32, s32);
extern void func_020a81a8(void);
extern void func_02109790(s32);
extern void func_0210dc88(void);
extern void func_020a82f0(void);
/* Run the scene between white fades, wait for completion, and release its resources. */
s32 func_020a80dc(void) {
    data_02162868 = 0;
    data_0216bf84 = 0;
    func_02108e54(0);
    func_0210968c(SCENE_RUN_BOTH_SCREENS, SCENE_RUN_WHITE, 1);
    func_020a81a8();
    func_0210968c(SCENE_RUN_BOTH_SCREENS, 0, SCENE_RUN_FADE_FRAMES);
    func_02109790(SCENE_RUN_BOTH_SCREENS);
    for (;;) {
        if (*(u32 *)(data_02160140 + SCENE_RUN_DONE) != 0) {
            break;
        }
        func_0210dc88();
    }
    if ((*(u8 **)(data_02160140 + SCENE_RENDER_STATE))[SCENE_RUN_FAST_EXIT] != 0) {
        func_0210968c(SCENE_RUN_BOTH_SCREENS, SCENE_RUN_WHITE, SCENE_RUN_FAST_FADE_FRAMES);
    } else {
        func_0210968c(SCENE_RUN_BOTH_SCREENS, SCENE_RUN_WHITE, SCENE_RUN_FADE_FRAMES);
    }
    func_02109790(SCENE_RUN_BOTH_SCREENS);
    func_020a82f0();
    func_0210dc88();
    data_02162868 = 0;
    data_0216bf84 = 0;
    return SCENE_RUN_NEXT_STATE;
}

/* Allocate the scene's rendering state and register its update and draw callbacks. */
void func_020a81a8(void) {
    s32 enabled;
    if (data_02160140) return;
    func_020a2c20();
    func_0210f6d4();
    enabled = 1;
    data_02162858[0] = (u32)func_020a7fe8;
    data_02162854 = (u32)func_020a7fe8;
    func_02120524(enabled);
    func_020a31c8(18);
    data_02160140 = func_0210c594(0x54, data_02155c3c);
    *(u32 *)data_02160140 = (u32)func_020a83a8;
    *(u32 *)(data_02160140 + SCENE_CALLBACK_PRIORITY) = SCENE_UPDATE_PRIORITY_1011;
    func_0210d9e4(data_02160140);
    *(u32 *)(data_02160140 + SCENE_DRAW_CALLBACK_A) = (u32)func_020a83c4;
    *(u32 *)(data_02160140 + SCENE_DRAW_CALLBACK_A + SCENE_CALLBACK_PRIORITY) = SCENE_DRAW_PRIORITY;
    func_0210db70(data_02160140 + SCENE_DRAW_CALLBACK_A);
    *(u32 *)(data_02160140 + SCENE_DRAW_CALLBACK_B) = (u32)func_020a83e4;
    *(u32 *)(data_02160140 + SCENE_DRAW_CALLBACK_B + SCENE_CALLBACK_PRIORITY) = SCENE_DRAW_PRIORITY;
    func_0210dbd0(data_02160140 + SCENE_DRAW_CALLBACK_B);
    *(void **)(data_02160140 + SCENE_RENDER_LIST) = func_020c3ca8();
    *(void **)(data_02160140 + SCENE_RENDER_STATE) = func_020c3c78();
    func_020c3738(*(void **)(data_02160140 + SCENE_RENDER_LIST));
    data_02162830 = 30;
    data_02162834[0] = enabled;
    data_0216281c = 2;
    data_02162820[0] = 2;
    data_0216bf84 = 0;
}

