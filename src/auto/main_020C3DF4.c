/* 16 functions from 0x020C3DF4 to 0x020C4C60 (main), found by ds-decomp. */
#include "common.h"
extern u8 *data_02160204;
typedef struct { u8 flag : 1; u8 rest : 7; } MenuFlag;
extern u16 data_021626a6;
u8 *func_020c3d64(int);
void func_020c3da4(u8 *, int, int);
u8 *func_020f0a5c(int);
u8 *func_020f0aa4(int);
int func_02064b84(int,int,int,int);
extern u16 data_021626a8,data_021628f8;
extern u8 *data_02160af0;
extern s32 data_02162830,data_02162834[],data_0216281c,data_02162820[];
void func_0210d27c(int);
void func_0210968c(int,int,int);
int func_02109754(int);
extern s32 data_0215118c[][7];
void func_021098ac(void *);

typedef struct { s32 x, y; } Unk8;
typedef struct { u16 v[7]; } Unk14;
typedef struct { u16 v[10]; } Unk20;
extern const Unk14 data_021444d0;
extern const Unk14 data_021444e0;
extern const Unk20 data_021444f0;
extern void func_020a3c54(s32);
extern void func_020a3bbc(s32);
extern void func_021099f8(void *);
extern void func_020c4720(int, u32);
extern u8 data_0216242c[];
extern u8 data_02162360[];
extern u8 *data_02155984;
extern void func_02107c70(void *);
extern void func_02107cb8(int, int, int, int, int);

extern void func_0210c5dc(void *);
extern u32 data_02155c3c;
extern void *func_0210c594(u32, u32);
extern u8 *data_0216013c;
extern u8 data_02151288[];
extern u8 data_021512a0[];
extern u8 *func_0203be10(s32);
extern void func_0203be60(void *, void *, void *);
extern void func_0203be4c(void *);
void func_020c3df4(u8 **sprites, s32 drawPass) {
    /* Draw enabled sprites for this pass as textured or solid-color quads. */
    Unk20 texturedQuad = data_021444f0;
    Unk14 colorQuad = data_021444e0;
    u8 *sprite = *sprites;

    while (sprite != NULL) {
        if ((drawPass == 1 && (*(u16 *)(sprite + 0x2a) & 2)) || (drawPass == 0 && !(*(u16 *)(sprite + 0x2a) & 2))) {
            if (*(u16 *)(sprite + 0x2a) & 1) {
                if (!(*(u16 *)(sprite + 0x2a) & 8)) {
                    *(volatile u32 *)0x040004a4 = 0x20000880 | ((*(s8 *)(sprite + 0x18)) << 16);
                    if (*(u16 *)(sprite + 0x2a) & 4) {
                        func_020a3c54(*(u16 *)(sprite + 0x14));
                    } else {
                        func_020a3bbc(*(u16 *)(sprite + 0x14));
                    }
                    texturedQuad.v[1] = *(s16 *)(sprite + 0x22);
                    texturedQuad.v[2] = *(s16 *)(sprite + 0x24);
                    texturedQuad.v[3] = *(s16 *)(sprite + 0x26);
                    texturedQuad.v[4] = *(s16 *)(sprite + 0x28);
                    {
                        s32 x = *(s32 *)(sprite + 0x0);
                        s32 y = *(s32 *)(sprite + 0x4);
                        texturedQuad.v[5] = x;
                        texturedQuad.v[6] = y;
                    }
                    texturedQuad.v[7] = *(s32 *)(sprite + 0x8);
                    {
                        s32 scaledHeight = (*(s16 *)(sprite + 0x28) * *(s32 *)(sprite + 0x10)) >> 12;
                        s32 scaledWidth = (*(s16 *)(sprite + 0x26) * *(s32 *)(sprite + 0xc)) >> 12;
                        texturedQuad.v[8] = scaledWidth;
                        texturedQuad.v[9] = scaledHeight;
                    }
                    func_021098ac(&texturedQuad);
                } else {
                    *(volatile u32 *)0x040004a4 = 0x20000880 | ((*(s8 *)(sprite + 0x18)) << 16);
                    colorQuad.v[1] = *(s32 *)(sprite + 0x0);
                    colorQuad.v[2] = *(s32 *)(sprite + 0x4);
                    colorQuad.v[3] = *(s32 *)(sprite + 0x8);
                    colorQuad.v[4] = *(s16 *)(sprite + 0x1e);
                    colorQuad.v[5] = *(s16 *)(sprite + 0x20);
                    colorQuad.v[6] = *(u16 *)(sprite + 0x14);
                    func_021099f8(&colorQuad);
                }
            }
        }
        sprite = *(u8 **)(sprite + 0x30);
    }
}

void func_020c4574(void);
/* Drive yes/no confirm-menu states: open UI, fade, poll D-pad/A, write choice. */
void func_020c3fa0(u8 *menu) {
    int zero = 0, one = 1;
    u8 *elem;
    s32 *scroll;
    int confirmed;
    int timer;

    switch (*(u32 *)(menu + 4)) {
    case 0:
    case 4:
    case 6:
        break;
    case 1:
        func_020c3da4(func_020c3d64(2), one, one);
        func_020c3da4(func_020c3d64(zero), one, one);
        func_020c3da4(func_020c3d64(4), one, one);
        func_020c3da4(func_020c3d64(one), one, one);
        func_020c3da4(func_020c3d64(6), one, zero);
        func_020c3da4(func_020c3d64(7), one, zero);
        func_020c3da4(func_020c3d64(10), one, zero);
        func_020c3da4(func_020c3d64(12), one, zero);
        func_020c3da4(func_020c3d64(11), one, zero);
        if (((MenuFlag *)(data_02160204 + 0x68))->flag) {
            menu[0x24] = one;
            func_020c3da4(func_020c3d64(11), one, one);
            func_020c3da4(func_020c3d64(13), one, zero);
        }
        elem = func_020f0a5c(*(u16 *)(data_0216013c + 0x230));
        if (elem)
            *(u32 *)(elem + 0x14) |= 1;
        elem = func_020f0aa4(*(u16 *)(data_0216013c + 0x232));
        *(u32 *)(elem + 0x14) |= 0x11;
        scroll = *(s32 **)(*(u8 **)elem + 0x100);
        if (scroll)
            *scroll = 0x320000;
        func_020c4574();
        *(s16 *)(menu + 0x1c) = 0;
        menu[0x23] |= 1;
        func_0210968c(3, 0, 30);
        *(s32 *)(menu + 4) = 2;
        break;
    case 2:
        elem = func_020c3d64(5);
        *(s8 *)(elem + 0x18) -= 2;
        if (*(volatile s8 *)(elem + 0x18) <= 1)
            func_020c3da4(elem, one, one);
        elem = func_020c3d64(3);
        *(s8 *)(elem + 0x18) -= 2;
        if (*(volatile s8 *)(elem + 0x18) <= 1)
            func_020c3da4(elem, 1, 1);
        ++*(s16 *)(menu + 0x1c);
        if (*(volatile s16 *)(menu + 0x1c) > 16) {
            *(s16 *)(menu + 0x1c) = zero;
            *(s32 *)(menu + 4) = 3;
        }
        break;
    case 3:
        if (menu[0x23] & 1) {
            ++*(s16 *)(menu + 0x1c);
            if (*(volatile s16 *)(menu + 0x1c) > 4) {
                *(s16 *)(menu + 0x1c) = zero;
                *(s32 *)(menu + 4) = 5;
            }
        }
        break;
    case 5:
        confirmed = zero;
        if (!(menu[0x23] & 2)) {
            if ((data_021626a6 & 0x40) || (data_021626a6 & 0x80)) {
                menu[0x24]++;
                menu[0x24] = (int)menu[0x24] % 2;
                func_0210d27c(9);
            } else if (func_02064b84(77, 118, 94, 17)) {
                if (menu[0x24] == 0)
                    confirmed = one;
                else
                    func_0210d27c(9);
                menu[0x24] = 0;
            } else if (func_02064b84(77, 139, 94, 17)) {
                if (menu[0x24] == 1)
                    confirmed = one;
                else
                    func_0210d27c(9);
                menu[0x24] = one;
            }
            if ((data_021626a8 & 8) || (data_021626a8 & 1) || confirmed) {
                menu[0x23] |= 2;
                func_0210d27c(132);
            }
        }
        if (menu[0x24] == 0) {
            func_020c3da4(func_020c3d64(11), one, 0);
            func_020c3da4(func_020c3d64(13), one, one);
        } else if (menu[0x24] == 1) {
            func_020c3da4(func_020c3d64(11), one, one);
            func_020c3da4(func_020c3d64(13), one, 0);
        }
        if (menu[0x23] & 2) {
            ++*(s16 *)(menu + 0x1c);
            timer = *(volatile s16 *)(menu + 0x1c);
            if (timer == 1) {
                if (menu[0x24] == 0) {
                    func_020c3da4(func_020c3d64(10), 1, 1);
                    elem = func_020c3d64(11);
                    ++*(s32 *)elem;
                    ++*(s32 *)(elem + 4);
                } else if (menu[0x24] == 1) {
                    func_020c3da4(func_020c3d64(12), 1, 1);
                    elem = func_020c3d64(13);
                    ++*(s32 *)elem;
                    ++*(s32 *)(elem + 4);
                }
            } else if (timer > 4) {
                *(s32 *)(data_0216013c + 0x238) = one;
                data_0216013c[0x23c] = menu[0x24];
            }
        }
        break;
    }
    elem = func_020f0aa4(*(u16 *)(data_0216013c + 0x232));
    scroll = *(s32 **)(*(u8 **)elem + 0x100);
    if (scroll)
        *scroll = 0x320000;
}

void func_020c4454(void) {
    /* Initialize the two default menu camera views and save their state. */
    data_02155984 = data_0216242c;
    func_02107c70(data_0216242c);
    Camera_SetProjection(0x165, 0xff0, 0x1555, 0x64000, 0x800000);
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 4) = 0x15a000;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 8) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 4) = 0x15a000;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 8) = -0x3e8000;
    func_02009008(data_02162360, data_0216013c + MENU_CAMERA_FIRST_BACKUP, MENU_CAMERA_VIEW_SIZE);
    data_02155984 = data_02162360;
    func_02107c70(data_02162360);
    Camera_SetProjection(0x165, 0xff0, 0x1555, 0x64000, 0x800000);
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 4) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 8) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION) = 0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 4) = 0x190000;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 8) = 0x3e8000;
    func_02009008(data_02162360, data_0216013c + MENU_CAMERA_SECOND_BACKUP, MENU_CAMERA_VIEW_SIZE);
}

void func_020c4574(void) {
    /* Configure the two menu camera views and save copies in the menu state. */
    data_02155984 = data_0216242c;
    func_02107c70(data_0216242c);
    func_02107cb8(0x165, 0xff0, 0x1555, 0x64000, 0x800000);
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET) = 0xc26a0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 4) = 0x156000;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 8) = 0x184f8e;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION) = 0xfff01e60;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 4) = 0x2cf0bb;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 8) = 0xffcb7b51;
    func_02009008(data_0216242c, data_0216013c + MENU_CAMERA_FIRST_BACKUP, MENU_CAMERA_VIEW_SIZE);
    data_02155984 = data_02162360;
    func_02107c70(data_02162360);
    func_02107cb8(0x165, 0xff0, 0x1555, 0x64000, 0x800000);
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET) = 0xc26a0;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 4) = -0x4000;
    *(s32 *)(data_02155984 + CAMERA_VIEW_TARGET + 8) = 0x184f8e;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION) = 0xfff01e60;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 4) = 0x2cf0bb;
    *(s32 *)(data_02155984 + CAMERA_VIEW_POSITION + 8) = 0xffcb7b51;
    func_02009008(data_02162360, data_0216013c + MENU_CAMERA_SECOND_BACKUP, MENU_CAMERA_VIEW_SIZE);
}

u8 *func_020c46ac(void) {
    return *(u8 **)(data_0216013c + 0x90) + 8;
}

/* Load the title text texture and palette and set its texture dimensions and format. */
void func_020c46c4(void) {
    u8 *titleState = func_020c46ac();
    u8 *textureBundle = func_0203be10(1);
    func_0203be60(textureBundle, data_02151288, data_021512a0);
    *(s32 *)(textureBundle + TEXTURE_BUNDLE_WIDTH_OFFSET) = 5;
    *(s32 *)(textureBundle + TEXTURE_BUNDLE_HEIGHT_OFFSET) = 5;
    *(s32 *)(textureBundle + TEXTURE_BUNDLE_FORMAT_OFFSET) = 1;
    *(u8 **)(titleState + 0x10) = textureBundle;
}

void func_020c470c(void) {
    func_0203be4c(*(void **)(func_020c46ac() + 0x10));
}

/* Reveal a timed texture strip segment by segment, then fade it out at its end frame. */
void func_020c4720(int stripIndex,u32 frame) {
    s16 quad[10];
    s32 *strip=data_0215118c[stripIndex];
    s32 revealedSegments,elapsed,x,y,endFrame,revealedWidth,alpha;
    elapsed=(s32)frame-strip[TIMED_STRIP_START]; if(elapsed<0)return;
    endFrame=strip[TIMED_STRIP_END]; if((s32)frame>=endFrame+32)return;
    x=strip[TIMED_STRIP_X];y=strip[TIMED_STRIP_Y];
    revealedSegments=elapsed/TIMED_STRIP_SEGMENT_FRAMES; if(revealedSegments>strip[TIMED_STRIP_SEGMENTS])revealedSegments=strip[TIMED_STRIP_SEGMENTS];
    if(revealedSegments!=0) {
        
        if((s32)frame>=endFrame)alpha=endFrame+31-frame;else alpha=31;
        if(alpha==0)return;
        if(alpha>=32)alpha=31;
        *(volatile u32 *)0x040004a4=0x10000c0|(alpha<<16);
        revealedWidth=revealedSegments*TIMED_STRIP_SEGMENT_WIDTH;
        quad[UI_QUAD_FLAGS]=1;quad[UI_QUAD_SOURCE_X]=strip[TIMED_STRIP_SOURCE_X];quad[UI_QUAD_SOURCE_Y]=strip[TIMED_STRIP_SOURCE_Y];quad[UI_QUAD_WIDTH]=(s16)revealedWidth;quad[UI_QUAD_HEIGHT]=TIMED_STRIP_HEIGHT;
        quad[UI_QUAD_X]=x;quad[UI_QUAD_Y]=y;quad[UI_QUAD_Z]=101;quad[UI_QUAD_TEXTURE_WIDTH]=(s16)revealedWidth;quad[UI_QUAD_TEXTURE_HEIGHT]=TIMED_STRIP_HEIGHT;
        func_021098ac(quad);
    }
    if(revealedSegments==strip[TIMED_STRIP_SEGMENTS])return;
    alpha=elapsed-revealedSegments*TIMED_STRIP_SEGMENT_FRAMES;
    if(alpha>=32)alpha=31;
    if(alpha==0)return;
    {
        *(volatile u32 *)0x040004a4=0x10000c0|(alpha<<16);
        revealedWidth=revealedSegments*TIMED_STRIP_SEGMENT_WIDTH;
        quad[UI_QUAD_FLAGS]=1;quad[UI_QUAD_SOURCE_X]=strip[TIMED_STRIP_SOURCE_X]+revealedWidth;quad[UI_QUAD_SOURCE_Y]=strip[TIMED_STRIP_SOURCE_Y];quad[UI_QUAD_WIDTH]=TIMED_STRIP_SEGMENT_WIDTH;quad[UI_QUAD_HEIGHT]=TIMED_STRIP_HEIGHT;
        quad[UI_QUAD_X]=x+revealedWidth;quad[UI_QUAD_Y]=y;quad[UI_QUAD_Z]=101;quad[UI_QUAD_TEXTURE_WIDTH]=TIMED_STRIP_SEGMENT_WIDTH;quad[UI_QUAD_TEXTURE_HEIGHT]=TIMED_STRIP_HEIGHT;
        func_021098ac(quad);
    }
}

/* Draw the background, bind the strip texture, and render all nine timed strips. */
void func_020c48b8(void) {
    u8 *stripState = func_020c46ac();
    u32 *texture = *(u32 **)(stripState + 0x10);
    Unk14 backgroundQuad = data_021444d0;
    *(volatile u32 *)0x40004a4 = 0x1f00c0;
    func_021099f8(&backgroundQuad);
    *(volatile u32 *)0x40004a8 = (texture[1] >> 3 | texture[6] << 26 | 0x40000000 | texture[4] << 20 | texture[5] << 23 | 0x20000000);
    *(volatile u32 *)0x40004ac = texture[3] >> (4 - (texture[6] == 2));
    *(volatile u32 *)0x4000480 = 0x7fff;
    func_020c4720(0, *(u32 *)(stripState + 4));
    func_020c4720(1, *(u32 *)(stripState + 4));
    func_020c4720(2, *(u32 *)(stripState + 4));
    func_020c4720(3, *(u32 *)(stripState + 4));
    func_020c4720(4, *(u32 *)(stripState + 4));
    func_020c4720(5, *(u32 *)(stripState + 4));
    func_020c4720(6, *(u32 *)(stripState + 4));
    func_020c4720(7, *(u32 *)(stripState + 4));
    func_020c4720(8, *(u32 *)(stripState + 4));
}

/* Wait for timeout or skip input, request exit, fade both screens, and finish the task. */
void func_020c49ec(u8 *task) {
s32 *sequence=(s32 *)func_020c46ac();
sequence[TIMED_SCREEN_FRAME]++;
switch(sequence[TIMED_SCREEN_PHASE]) {
case TIMED_SCREEN_WAIT:
if(sequence[TIMED_SCREEN_FRAME]>=1000) {sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_REQUEST_EXIT;return;}
if((data_021626a8&1)||(data_021626a8&8)||data_021628f8) {sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_REQUEST_EXIT;sequence[TIMED_SCREEN_SKIPPED]=1;}
break;
case TIMED_SCREEN_REQUEST_EXIT:
func_0210d27c(98);data_02160af0[0x7d]=1;sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_WAIT_EXIT;break;
case TIMED_SCREEN_WAIT_EXIT:
if(data_02160af0[0x7d]==2) {func_0210d27c(131);sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_FADE;}break;
case TIMED_SCREEN_FADE:
func_0210968c(3,16,30);sequence[TIMED_SCREEN_PHASE]++;break;
case TIMED_SCREEN_WAIT_FADE:
if(func_02109754(3)!=0)return;
if(sequence[TIMED_SCREEN_SKIPPED]==0) {sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_HOLD;sequence[TIMED_SCREEN_EXIT_FRAME]=0;}
else {data_02162830=30;data_02162834[0]=0;data_0216281c=1;data_02162820[0]=2;sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_DONE;}
break;
case TIMED_SCREEN_HOLD:
sequence[TIMED_SCREEN_EXIT_FRAME]++;if(sequence[TIMED_SCREEN_EXIT_FRAME]>=30)sequence[TIMED_SCREEN_PHASE]=TIMED_SCREEN_DONE;break;
case TIMED_SCREEN_DONE:
*(s32 *)(task+4)=1;break;
}
}

void *func_020c4bd0(void) {
    return func_0210c594(0x10, data_02155c3c);
}

void func_020c4bec(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void *func_020c4c00(void) {
    return func_0210c594(0xe, data_02155c3c);
}

void func_020c4c1c(void *arg0) {
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void *func_020c4c30(void) {
    return func_0210c594(0x80, data_02155c3c);
}

extern void func_020a5858(void *);
void func_020c4c4c(void *arg0) {
    if (arg0 != NULL) {
        func_020a5858(arg0);
    }
}

