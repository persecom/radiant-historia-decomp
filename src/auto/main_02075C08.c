/* 23 functions from 0x02075C08 to 0x0207698C (main), found by ds-decomp. */
#include "common.h"
extern u32 data_02155c3c;
extern void func_02076dcc(void);
extern void func_02076d6c(void);
extern void func_020767a0(void);
extern void func_020767fc(void);
extern void func_020a2c20(void);
extern void func_021070c4(void);
extern void func_0210f6d4(void);
extern void *func_0210c594(u32, u32);
extern void func_0210d9e4(void *);
extern void func_0210db70(void *);
extern void func_0210dbd0(void *);
extern void func_0210dc00(void *);
extern void func_02077314(void);
extern void func_020774a4(void);
extern s32 func_02075ca4(void);
extern char data_021480d4[],data_021480ec[],data_02148104[],data_02148118[],data_0214812c[],data_02148144[],data_0214815c[],data_02148174[],data_0214818c[],data_021481a4[];
extern char *data_02148074[];
void *func_0203be10(s32);
void func_0203be60(void *, const char *, const char *);
void func_02008f74(void *, s32, u32);
void func_02015a10(char *, const char *, ...);
extern u8 gSinCosTable[];
extern u32 func_020764e4(void);
typedef struct { u32 a, b, c; } Unk_02075c08;
extern void *func_02109b14(s32, void *);
extern void func_02006dc4(void *, u32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(u32, u32, u32);
extern void func_0200462c(void);
extern void func_0203be4c(void *);

extern void linked_list_remove(void);
extern void func_0210c5dc(void *);
void func_02075c08(volatile u32 *arg0, volatile u32 *arg1) {
    u32 a = arg1[0];
    u32 b = arg1[1];
    u32 c = arg1[2];
    arg0[0] = a;
    arg0[1] = b;
    arg0[2] = c;
}

s32 func_02075c24(s32 arg0) {
    return *(s16 *)(gSinCosTable + (arg0 >> 4) * 4);
}

/* Look up the Q12 cosine of a binary angle using the interleaved trig table. */
s32 func_02075c3c(s32 angle) {
    s16 *sinCosSamples = (s16 *)gSinCosTable;
    return sinCosSamples[(angle >> SINCOS_ANGLE_INDEX_SHIFT) * SINCOS_SAMPLE_STRIDE + SINCOS_COSINE_INDEX];
}

/* Advance a seed/multiplier/increment LCG and optionally scale its high word to a range. */
u16 func_02075c5c(u32 *randomState, u32 upperBound) {
    u32 nextSeed = randomState[1] * randomState[0] + randomState[2];
    *randomState = nextSeed;
    if (upperBound == 0) {
        return nextSeed >> 16;
    } else {
        return ((nextSeed >> 16) * upperBound) >> 16;
    }
}

void func_02075c84(void) {
    linked_list_remove();
}

s32 func_02075c90(void) {
    return 0;
}

extern void func_0207630c(void);
void func_02075c98(void) {
    func_0207630c();
}

s32 func_02075ca4(void) {
    /* Load the credits font, upper/lower image strips, and selection UI textures. */
    char resourcePath[CREDITS_TEXTURE_PATH_CAPACITY];
    
    u8 *creditsState=(u8 *)func_020764e4();
    
    u32 *texture;
    
    texture=func_0203be10(1);
    
    func_0203be60(texture,data_021480d4,data_021480ec);
    
    texture[4]=4;
    texture[5]=4;
    texture[6]=3;
    
    *(void **)(creditsState+CREDITS_TEXTURE_FONT)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_02148104,data_02148074[0]);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=5;
    texture[5]=4;
    texture[6]=4;
    *(void **)(creditsState+CREDITS_TEXTURE_UPPER_0)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_02148118,data_02148074[0]);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=5;
    texture[5]=3;
    texture[6]=4;
    *(void **)(creditsState+CREDITS_TEXTURE_UPPER_1)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_0214812c,data_02148074[0]);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=5;
    texture[5]=4;
    texture[6]=4;
    *(void **)(creditsState+CREDITS_TEXTURE_LOWER_0)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_02148144,data_02148074[0]);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=5;
    texture[5]=3;
    texture[6]=4;
    *(void **)(creditsState+CREDITS_TEXTURE_LOWER_1)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_0214815c);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=2;
    texture[5]=2;
    texture[6]=3;
    *(void **)(creditsState+CREDITS_TEXTURE_SELECTION_1)=texture;
    
    texture=func_0203be10(1);
    func_0203be60(texture,data_02148174,data_0214818c);
    texture[4]=2;
    texture[5]=2;
    texture[6]=3;
    *(void **)(creditsState+CREDITS_TEXTURE_SELECTION_2)=texture;
    
    texture=func_0203be10(1);
    func_02008f74(resourcePath,0,CREDITS_TEXTURE_PATH_CAPACITY);
    func_02015a10(resourcePath,data_021481a4);
    func_0203be60(texture,resourcePath,resourcePath);
    texture[4]=2;
    texture[5]=2;
    texture[6]=2;
    *(void **)(creditsState+CREDITS_TEXTURE_CAMP_INFO)=texture;
    
    return 0;
    
}

void func_02075f18(s32 texturePath, u8 *texture) {
    /* Load and flush a credits texture, then stage its upper-screen VRAM upload. */
    u8 *credits = (u8 *)func_020764e4();
    s32 textureBytes;
    void *textureData = func_02109b14(texturePath, &textureBytes);
    func_02006dc4(textureData, textureBytes);
    *(u32 *)(credits + CREDITS_TEXTURE_VRAM_OFFSET) = (*(u32 *)(texture + 0) & 0xffff) << 3;
    *(void **)(credits + CREDITS_UPPER_BUFFER) = textureData;
    *(u32 *)(credits + CREDITS_TEXTURE_UPLOAD_BYTES) = textureBytes;
}

/* Load and flush a credits palette, then stage its VRAM destination and upload buffer. */
void func_02075f6c(s32 palettePath, u8 *texture) {
    u8 *credits = (u8 *)func_020764e4();
    s32 paletteBytes;
    void *paletteData = func_02109b14(palettePath, &paletteBytes);
    func_02006dc4(paletteData, paletteBytes);
    *(u32 *)(credits + CREDITS_PALETTE_VRAM_OFFSET) = (*(u32 *)(texture + 8) & 0xffff) << 3;
    *(void **)(credits + CREDITS_LOWER_BUFFER) = paletteData;
}

extern char data_021481bc[];
extern char data_021481d4[];
extern char data_021481ec[];
extern char data_02148208[];
extern char data_02148224[];
extern char data_0214823c[];
extern char data_02148254[];
extern char data_02148270[];
extern s32 func_02008128(void);
extern void func_0200813c(s32);
/* Stage the next credits page textures and free buffers after their uploads finish. */
void func_02075fb8(s32 frame) {
    char texturePath[0x40];
    s32 pageIndex;
    s32 pageFrame;
    u8 *credits;
    s32 interruptState;
    s32 elapsedFrames;

    credits = (u8 *)func_020764e4();
    if (frame < CREDITS_START_FRAME) {
        return;
    }

    elapsedFrames = frame - CREDITS_START_FRAME;
    pageIndex = elapsedFrames / CREDITS_PAGE_FRAMES;
    pageFrame = elapsedFrames - pageIndex * CREDITS_PAGE_FRAMES;
    interruptState = func_02008128();

    if (*(s32 *)(credits + CREDITS_UPPER_PENDING) != 0 && *(s32 *)(credits + CREDITS_UPPER_UPLOADED) != 0) {
        if (*(void **)(credits + CREDITS_UPPER_BUFFER) != NULL) {
            func_0210c5dc(*(void **)(credits + CREDITS_UPPER_BUFFER));
            *(void **)(credits + CREDITS_UPPER_BUFFER) = NULL;
        }
        *(void **)(credits + CREDITS_UPPER_BUFFER) = NULL;
        *(s32 *)(credits + CREDITS_UPPER_PENDING) = 0;
        *(s32 *)(credits + CREDITS_UPPER_UPLOADED) = 0;
    }

    if (*(s32 *)(credits + CREDITS_LOWER_PENDING) != 0 && *(s32 *)(credits + CREDITS_LOWER_UPLOADED) != 0) {
        if (*(void **)(credits + CREDITS_LOWER_BUFFER) != NULL) {
            func_0210c5dc(*(void **)(credits + CREDITS_LOWER_BUFFER));
            *(void **)(credits + CREDITS_LOWER_BUFFER) = NULL;
        }
        *(void **)(credits + CREDITS_LOWER_BUFFER) = NULL;
        *(s32 *)(credits + CREDITS_LOWER_PENDING) = 0;
        *(s32 *)(credits + CREDITS_LOWER_UPLOADED) = 0;
    }

    if (pageIndex + 1 < CREDITS_PAGE_COUNT) {
        if (pageFrame == 0x10f) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_021481bc, data_02148074[pageIndex + 1]);
            func_02075f18((s32)texturePath, *(s32 *)(credits + 0x5c));
            *(s32 *)(credits + CREDITS_UPPER_PENDING) = 1;
        } else if (pageFrame == 0x110) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_021481d4, data_02148074[pageIndex + 1]);
            func_02075f18((s32)texturePath, *(s32 *)(credits + 0x60));
            *(s32 *)(credits + CREDITS_UPPER_PENDING) = 1;
        } else if (pageFrame == 0x111) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_021481ec, data_02148074[pageIndex + 1]);
            func_02075f18((s32)texturePath, *(s32 *)(credits + 0x64));
            *(s32 *)(credits + CREDITS_UPPER_PENDING) = 1;
        } else if (pageFrame == 0x112) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_02148208, data_02148074[pageIndex + 1]);
            func_02075f18((s32)texturePath, *(s32 *)(credits + 0x68));
            *(s32 *)(credits + CREDITS_UPPER_PENDING) = 1;
        } else if (pageFrame == 0x113) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_02148224, data_02148074[pageIndex + 1]);
            func_02075f6c((s32)texturePath, *(s32 *)(credits + 0x5c));
            *(s32 *)(credits + CREDITS_LOWER_PENDING) = 1;
        } else if (pageFrame == 0x114) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_0214823c, data_02148074[pageIndex + 1]);
            func_02075f6c((s32)texturePath, *(s32 *)(credits + 0x60));
            *(s32 *)(credits + CREDITS_LOWER_PENDING) = 1;
        } else if (pageFrame == 0x115) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_02148254, data_02148074[pageIndex + 1]);
            func_02075f6c((s32)texturePath, *(s32 *)(credits + 0x64));
            *(s32 *)(credits + CREDITS_LOWER_PENDING) = 1;
        } else if (pageFrame == 0x116) {
            func_02008f74(texturePath, 0, 0x40);
            func_02015a10(texturePath, data_02148270, data_02148074[pageIndex + 1]);
            func_02075f6c((s32)texturePath, *(s32 *)(credits + 0x68));
            *(s32 *)(credits + CREDITS_LOWER_PENDING) = 1;
        }
    }

    func_0200813c(interruptState);
}

void func_0207628c(void) {
    u8 *credits = (u8 *)func_020764e4();
    /* Upload staged credits texture and palette data, then mark each pending transfer complete. */
    if (*(u32 *)(credits + CREDITS_UPPER_PENDING)) {
        if (*(void **)(credits + CREDITS_UPPER_BUFFER)) {
            func_0200439c();
            func_020043f8(*(void **)(credits + CREDITS_UPPER_BUFFER), *(u32 *)(credits + CREDITS_TEXTURE_VRAM_OFFSET), *(u32 *)(credits + CREDITS_TEXTURE_UPLOAD_BYTES));
            func_02004544();
        }
        *(u32 *)(credits + CREDITS_UPPER_UPLOADED) = 1;
    }
    if (*(u32 *)(credits + CREDITS_LOWER_PENDING)) {
        if (*(void **)(credits + CREDITS_LOWER_BUFFER)) {
            func_02004588();
            func_020045bc(*(u32 *)(credits + CREDITS_LOWER_BUFFER), *(u32 *)(credits + CREDITS_PALETTE_VRAM_OFFSET), CREDITS_PALETTE_UPLOAD_BYTES);
            func_0200462c();
        }
        *(u32 *)(credits + CREDITS_LOWER_UPLOADED) = 1;
    }
}

extern u32 func_020764e4(void);
void func_0207630c(void) {
    /* Free the credits textures and clear their saved handles. */
    u8 *creditsState = (u8 *)func_020764e4();

    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_FONT));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_UPPER_0));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_UPPER_1));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_LOWER_0));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_LOWER_1));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_SELECTION_1));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_SELECTION_2));
    func_0203be4c(*(void **)(creditsState + CREDITS_TEXTURE_CAMP_INFO));
    *(u32 *)(creditsState + CREDITS_TEXTURE_FONT) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_UPPER_0) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_UPPER_1) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_LOWER_0) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_LOWER_1) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_1) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_2) = 0;
    *(u32 *)(creditsState + CREDITS_TEXTURE_CAMP_INFO) = 0;
}

extern void func_020772b8(void);
extern void func_02077180(s32, s32);
extern void func_02077110(s32);
extern void func_020763ec(u32);
extern void func_02107104(void);
extern void func_0210c5dc(void *);
extern void func_0210dba0(void *);
extern void func_0210dbe8(void *);
extern void func_0210da14(void *);
extern void func_0210dc2c(void *);
extern void func_0210e290(s32);
extern void func_0210f138(void);
extern u32 data_02162858;
extern u32 data_02162854;
extern void func_0207763c(void);
extern void func_02108ea4(s32, s32, s32);
extern void func_02075fb8(s32);
extern u16 data_021626a8;
extern s16 data_02162908[4];
extern u16 data_021628f8;
/* Bind the texture and palette, enable transparent color zero, and reset vertex color to white. */
void func_02076380(u8 *texture) {
    s32 paletteShiftAdjustment;
    *(volatile u32 *)GEOMETRY_TEXIMAGE_PARAM = (*(u32 *)(texture + GEOMETRY_TEXTURE_ADDRESS) >> 3) | (*(u32 *)(texture + GEOMETRY_TEXTURE_FORMAT) << 26) |
                                  GEOMETRY_TEXCOORD_TRANSFORM | (*(u32 *)(texture + GEOMETRY_TEXTURE_WIDTH_SHIFT) << 20) |
                                  (*(u32 *)(texture + GEOMETRY_TEXTURE_HEIGHT_SHIFT) << 23) | GEOMETRY_COLOR0_TRANSPARENT;
    paletteShiftAdjustment = 1;
    if (*(u32 *)(texture + GEOMETRY_TEXTURE_FORMAT) != GEOMETRY_TEXTURE_FORMAT_PLTT4) {
        paletteShiftAdjustment = 0;
    }
    *(volatile u32 *)GEOMETRY_TEXPLTT_BASE = *(u32 *)(texture + GEOMETRY_PALETTE_ADDRESS) >> (4 - paletteShiftAdjustment);
    *(volatile u32 *)GEOMETRY_COLOR = GEOMETRY_COLOR_WHITE;
}

extern void func_020a49a4(s32, s32, s32, s32, s32, s32, s32, s32, s32);
/* Draw the credits information panel and swap the two selection-row textures for the selected option. */
void func_020763ec(u32 selectedOption) {
    u8 *creditsState = (u8 *)func_020764e4();
    func_02076380(*(u32 *)(creditsState + CREDITS_TEXTURE_CAMP_INFO));
    func_020a49a4(0x65, 0, 0, 0x20, 0x11, 0, 0x2a, 0xdc, 0x23);
    if (selectedOption == 0) {
        func_02076380(*(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_2));
    } else {
        func_02076380(*(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_1));
    }
    func_020a49a4(0x65, 0, 0, 0x20, 0x12, 0x8a, 0x84, 0x8c, 0x12);
    if (selectedOption == 0) {
        func_02076380(*(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_1));
    } else {
        func_02076380(*(u32 *)(creditsState + CREDITS_TEXTURE_SELECTION_2));
    }
    func_020a49a4(0x65, 0, 0, 0x20, 0x12, 0x8a, 0x98, 0x8c, 0x12);
}

extern u8 *data_021600ec;
extern void func_020766ec(void);
u32 func_020764e4(void) {
    return (u32)data_021600ec;
}

extern void func_0210968c(s32, s32, s32);
extern void func_02108eec(s32, s32);
extern s32 func_02109264(u32);
extern void func_021089e8(u32, s32, u32);
extern void func_0210dc88(void);
extern void func_02109790(s32);
extern void func_02008250(u32);
extern void func_020766ec(void);
/* Run the credits with music and fades, then return the next scene or reset the game. */
u32 func_020764f4(u32 nextScene) {
    s32 zero = 0;
    s32 one = 1;
    if (func_020765e4() != 0) {
        return nextScene;
    }
    func_0210968c(CREDITS_BOTH_SCREENS, zero, one);
    func_02108eec(zero, CREDITS_MUSIC_STOP_TIME);
    func_02108eec(one, CREDITS_MUSIC_STOP_TIME);
    *(u32 *)(data_021600ec + CREDITS_RETURN_SCENE) = nextScene;
    func_02109264(zero);
    func_021089e8(zero, CREDITS_MUSIC_TRACK, one);
    for (;;) {
        if (*(u8 *)(data_021600ec + CREDITS_PHASE) == CREDITS_PHASE_FINISHED) {
            break;
        }
        func_0210dc88();
    }
    nextScene = *(u32 *)(data_021600ec + CREDITS_RETURN_SCENE);
    func_0210968c(CREDITS_BOTH_SCREENS, 3 - CREDITS_FADE_BLACK, CREDITS_FADE_FRAMES);
    func_02109790(CREDITS_BOTH_SCREENS);
    func_020766ec();
    func_02108eec(0, CREDITS_MUSIC_STOP_TIME);
    func_02108eec(1, CREDITS_MUSIC_STOP_TIME);
    if (nextScene != CREDITS_SCENE_NO_RESET) {
        func_02008250(*(u32 *)0x02fffc20 + 1);
    }
    return nextScene;
}

int func_020765e4(void) {
    /* Allocate the credits scene, register update/draw/transfer tasks, and load its resources. */
    func_020a2c20(); func_021070c4(); func_0210f6d4();
    data_02162858 = (u32)func_02076dcc; data_02162854 = (u32)func_02076dcc;
    data_021600ec = func_0210c594(CREDITS_STATE_BYTES, data_02155c3c);
    if (data_021600ec != NULL) {
        *(void (**)(void))(data_021600ec) = func_02076d6c;
        *(u32 *)(data_021600ec + CREDITS_UPDATE_PRIORITY) = CREDITS_TASK_PRIORITY;
        func_0210d9e4(data_021600ec);
        *(void (**)(void))(data_021600ec + CREDITS_MAIN_DRAW_TASK) = func_020767a0;
        *(u32 *)(data_021600ec + CREDITS_MAIN_DRAW_PRIORITY) = CREDITS_TASK_PRIORITY;
        func_0210db70(data_021600ec + CREDITS_MAIN_DRAW_TASK);
        *(void (**)(void))(data_021600ec + CREDITS_SUB_DRAW_TASK) = func_020767fc;
        *(u32 *)(data_021600ec + CREDITS_SUB_DRAW_PRIORITY) = CREDITS_TASK_PRIORITY;
        func_0210dbd0(data_021600ec + CREDITS_SUB_DRAW_TASK);
        *(void (**)(void))(data_021600ec + CREDITS_TRANSFER_TASK) = func_0207628c;
        *(u32 *)(data_021600ec + CREDITS_TRANSFER_PRIORITY) = CREDITS_TASK_PRIORITY;
        func_0210dc00(data_021600ec + CREDITS_TRANSFER_TASK);
        func_02077314(); func_020774a4(); func_02075c90(); func_02075ca4();
        return 0;
    }
    func_020766ec(); return 1;
}

