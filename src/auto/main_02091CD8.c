/* 19 functions from 0x02091CD8 to 0x02092CA0 (main), found by ds-decomp. */
#include "common.h"
#include "battle_ui_palette.h"
typedef UiNotificationState Unk_02092010;
extern u8 *data_0216010c;
#include "textured_quad.h"
typedef TexturedQuadCommand Unk_02092194;
extern const Unk_02092194 data_02140f2c;
extern const Unk_02092194 data_02140f40;
extern const s16 gSinCosTable[];
extern const Unk_02092194 data_02140f18;
extern const Unk_02092194 data_02141224;
extern const Unk_02092194 data_021412ec;
extern const Unk_02092194 data_021413dc;
extern void func_020a3bbc(s32);
extern void func_021098ac(void *);

extern u8 *data_02160110;
extern void func_0210c5dc(void *);
extern void *data_02155c3c;
extern void *func_0210c594(u32, void *);
extern void func_02094700(void);
extern void func_021167ac(void *, s32);
extern void func_020949f4(void);
extern void func_02094aec(void);
extern void func_02094cc0(void);
extern void func_0210d9e4(void *);
extern void func_02092cec(void);
extern void func_02096e94(void);
extern void func_020947e8(void);
extern void func_02094774(void);
extern void func_020951b4(void);
extern void func_020934ac(void);
extern void func_02092c54(void);
extern void func_02092ca0(void);
extern void func_020948ac(void);
extern void func_0210da14(void *);

extern u8 data_0214874c[4];
extern s32 func_021093f0(void *);

extern void func_02012590(const char *, const char *, ...);
extern s16 func_020851bc(s32, s32, s32, s32, s32);
extern void func_02092010(s32, s32);
void func_02091cd8(void) {
    /* Draw the notification banner and advance its entry, hold, exit, or queued replacement. */
    Unk_02092194 quad = data_02140f40;
    UiNotificationState *notice = (UiNotificationState *)data_0216010c;
    s16 kind = notice->kind;
    s16 slideStartX = notice->slideStartX;

    if (!(notice->flags & UI_NOTICE_VISIBLE)) {
        return;
    }

    func_020a3bbc(0x52);
    quad.data[2] = kind * 0x13;
    if (kind == 1) {
        quad.data[2] = (kind + 1) * 0x13;
    }
    if (kind == 2) {
        quad.data[2] = (kind - 1) * 0x13;
    }
    quad.data[5] = ((UiNotificationState *)data_0216010c)->x;
    func_021098ac(&quad);

    notice = (UiNotificationState *)data_0216010c;
    if (notice->flags & UI_NOTICE_SLIDING) {
        if (notice->flags & UI_NOTICE_ENTERING) {
            notice->x = (s32)(260.0f - (f32)((gSinCosTable[(((s32)notice->timer << 10) >> 4) * 2] * 0xfc) / 0x1000));
            if (((UiNotificationState *)data_0216010c)->timer >= 0x10) {
                ((UiNotificationState *)data_0216010c)->flags &= ~8;
                ((UiNotificationState *)data_0216010c)->timer = 0;
                ((UiNotificationState *)data_0216010c)->slideStartX = ((UiNotificationState *)data_0216010c)->x;
            } else {
                ((UiNotificationState *)data_0216010c)->timer = func_020851bc(((UiNotificationState *)data_0216010c)->timer, 1, 0x10, 0, 1);
            }
        } else {
            notice->x = slideStartX + ((-120 - slideStartX) * notice->timer) / 8;
            if (((UiNotificationState *)data_0216010c)->timer >= 8) {
                ((UiNotificationState *)data_0216010c)->flags &= ~8;
                ((UiNotificationState *)data_0216010c)->timer = 0;
                if (((UiNotificationState *)data_0216010c)->flags & UI_NOTICE_PENDING) {
                    ((UiNotificationState *)data_0216010c)->flags &= ~8;
                    func_02092010(1, (s8)((UiNotificationState *)data_0216010c)->pendingKind);
                } else if (!(((UiNotificationState *)data_0216010c)->flags & UI_NOTICE_PERSISTENT)) {
                    ((UiNotificationState *)data_0216010c)->flags &= ~1;
                }
            } else {
                ((UiNotificationState *)data_0216010c)->timer = func_020851bc(((UiNotificationState *)data_0216010c)->timer, 1, 8, 0, 1);
            }
        }
    } else if (notice->flags & UI_NOTICE_PENDING) {
        notice->flags |= 8;
        ((UiNotificationState *)data_0216010c)->flags &= ~0x10;
        ((UiNotificationState *)data_0216010c)->flags &= ~0x20;
        ((UiNotificationState *)data_0216010c)->timer = 0;
        ((UiNotificationState *)data_0216010c)->slideStartX = ((UiNotificationState *)data_0216010c)->x;
    } else {
        ((UiNotificationState *)data_0216010c)->timer = func_020851bc(notice->timer, 1, 0x5a, 0, 1);
        if (((UiNotificationState *)data_0216010c)->timer >= 0x5a) {
            ((UiNotificationState *)data_0216010c)->flags |= 8;
            if (!(((UiNotificationState *)data_0216010c)->flags & UI_NOTICE_ENTERING)) {
                ((UiNotificationState *)data_0216010c)->flags |= 0x10;
            } else {
                ((UiNotificationState *)data_0216010c)->flags &= ~0x10;
                ((UiNotificationState *)data_0216010c)->slideStartX = ((UiNotificationState *)data_0216010c)->x;
            }
            ((UiNotificationState *)data_0216010c)->timer = 0;
        }
    }
}

void func_02092010(s32 action, s32 kind) {
    /* Show, queue, dismiss, or immediately hide the notification banner. */
    switch(action) {
        case UI_NOTICE_SHOW:
        if (!(((UiNotificationState *)data_0216010c)->flags & UI_NOTICE_SLIDING)) {
            ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_VISIBLE;
            ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_SLIDING;
            ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_ENTERING;
            ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_PERSISTENT;
            ((UiNotificationState *)data_0216010c)->timer=0;
            ((UiNotificationState *)data_0216010c)->x=UI_NOTICE_OFFSCREEN_X;
            ((UiNotificationState *)data_0216010c)->kind=kind;
            ((UiNotificationState *)data_0216010c)->flags &= ~UI_NOTICE_PENDING;
        } else {
            ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_PENDING;
            ((UiNotificationState *)data_0216010c)->pendingKind=kind;
        }
        break;
        case UI_NOTICE_DISMISS:
        ((UiNotificationState *)data_0216010c)->slideStartX=((UiNotificationState *)data_0216010c)->x;
        ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_VISIBLE;
        ((UiNotificationState *)data_0216010c)->flags |= UI_NOTICE_SLIDING;
        ((UiNotificationState *)data_0216010c)->flags &= ~UI_NOTICE_ENTERING;
        ((UiNotificationState *)data_0216010c)->flags &= ~UI_NOTICE_PERSISTENT;
        ((UiNotificationState *)data_0216010c)->timer=0;
        break;
        case UI_NOTICE_HIDE:
        ((UiNotificationState *)data_0216010c)->flags &= ~UI_NOTICE_VISIBLE;
        ((UiNotificationState *)data_0216010c)->timer=0;
        break;
    }
}

void func_02092190(void) {
}

#pragma opt_propagation off
void func_02092194(s32 textureId, s32 x, s32 y, s32 width, s16 height, s16 textureWidth, s16 textureHeight, s16 z, s32 borderWidth, s16 centerSourceX) {
    /* Draw a horizontally stretched panel from left, center, and right atlas slices. */
    TexturedQuadCommand quad = data_02140f2c;
    s32 borderAdjustment;
    func_020a3bbc(textureId);
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = quad.data[QUAD_WIDTH];
    quad.data[QUAD_SOURCE_HEIGHT] = textureHeight;
    quad.data[QUAD_HEIGHT] = height;
    quad.data[QUAD_X] = x;
    quad.data[QUAD_Y] = y;
    quad.data[QUAD_Z] = z;
    func_021098ac(&quad);
    quad.data[QUAD_SOURCE_X] = centerSourceX;
    borderAdjustment = -2 * borderWidth;
    quad.data[QUAD_WIDTH] = borderAdjustment + width;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_HEIGHT] = textureHeight;
    quad.data[QUAD_HEIGHT] = height;
    quad.data[QUAD_X] = x + borderWidth;
    quad.data[QUAD_Y] = y;
    quad.data[QUAD_Z] = z;
    func_021098ac(&quad);
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_X] = (s16)textureWidth - borderWidth;
    quad.data[QUAD_SOURCE_WIDTH] = quad.data[QUAD_WIDTH];
    quad.data[QUAD_SOURCE_HEIGHT] = textureHeight;
    quad.data[QUAD_HEIGHT] = height;
    quad.data[QUAD_X] = x + width - borderWidth;
    quad.data[QUAD_Y] = y;
    quad.data[QUAD_Z] = z;
    func_021098ac(&quad);
}
#pragma opt_propagation reset
/* Draw a horizontally stretched panel using the default five-pixel atlas borders. */
void func_020922bc(s32 textureId, s32 x, s32 y, s32 width, s16 height, s16 textureWidth, s16 textureHeight, s16 z) {
    func_02092194(textureId, x, y, width, height, textureWidth, textureHeight, z, UI_PANEL_DEFAULT_BORDER_WIDTH, UI_PANEL_DEFAULT_CENTER_SOURCE_X);
}

#pragma opt_propagation off
/* Draw a stretched textured panel, omitting its left or right border according to mode. */
void func_020922f8(s32 textureId, s32 mode, s32 x, s32 y, s16 width, s16 height, s16 textureWidth, s16 textureHeight, s16 borderWidth, s16 centerSourceWidth, s16 borderHeight, s16 centerSourceHeight, s16 z)
{
  TexturedQuadCommand quad = data_02141224;
  TexturedQuadCommand *quadCommand;
  func_020a3bbc(textureId);
  quad.data[QUAD_Z] = z;
  quadCommand = &quad;
  if (mode != 1)
  {
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_HEIGHT] = borderHeight;
    quad.data[QUAD_SOURCE_X] = (quad.data[QUAD_SOURCE_Y] = 0);
    quad.data[QUAD_SOURCE_WIDTH] = quad.data[QUAD_WIDTH];
    quad.data[QUAD_SOURCE_HEIGHT] = quad.data[QUAD_HEIGHT];
    quad.data[QUAD_X] = x;
    quad.data[QUAD_Y] = y;
    func_021098ac(quadCommand);
    quad.data[QUAD_HEIGHT] = height - (borderHeight * 2);
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = centerSourceHeight;
    quad.data[QUAD_SOURCE_WIDTH] = centerSourceWidth;
    quad.data[QUAD_SOURCE_HEIGHT] = centerSourceHeight;
    quad.data[QUAD_X] = x;
    quad.data[QUAD_Y] = y + borderHeight;
    func_021098ac(&quad);
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_HEIGHT] = borderHeight;
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = textureHeight - borderHeight;
    quad.data[QUAD_SOURCE_WIDTH] = quad.data[QUAD_WIDTH];
    quad.data[QUAD_SOURCE_HEIGHT] = quad.data[QUAD_HEIGHT];
    quad.data[QUAD_X] = x;
    quad.data[QUAD_Y] = (y + height) - borderHeight;
    func_021098ac(&quad);
  }
  quad.data[QUAD_SOURCE_X] = centerSourceWidth;
  quad.data[QUAD_SOURCE_Y] = centerSourceHeight;
  quad.data[QUAD_SOURCE_WIDTH] = centerSourceWidth;
  quad.data[QUAD_SOURCE_HEIGHT] = centerSourceHeight;
  quad.data[QUAD_WIDTH] = width - (borderWidth * 2);
  quad.data[QUAD_HEIGHT] = height;
  quad.data[QUAD_X] = x + borderWidth;
  if (mode == 1)
  {
    quad.data[QUAD_X] = x;
  }
  quad.data[QUAD_Y] = y;
  func_021098ac(quadCommand);
  if (mode != 2)
  {
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = 0;
    quad.data[QUAD_SOURCE_WIDTH] = -borderWidth;
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_HEIGHT] = textureHeight;
    quad.data[QUAD_HEIGHT] = borderHeight;
    quad.data[QUAD_X] = (x + width) - borderWidth;
    quad.data[QUAD_Y] = y;
    func_021098ac(quadCommand);
    quad.data[QUAD_SOURCE_WIDTH] = -borderWidth;
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = textureHeight - borderHeight;
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_SOURCE_HEIGHT] = borderHeight;
    quad.data[QUAD_HEIGHT] = borderHeight;
    quad.data[QUAD_X] = (x + width) - borderWidth;
    quad.data[QUAD_Y] = (y + height) - borderHeight;
    func_021098ac(quadCommand);
    quad.data[QUAD_SOURCE_X] = 0;
    quad.data[QUAD_SOURCE_Y] = centerSourceHeight;
    quad.data[QUAD_SOURCE_WIDTH] = centerSourceWidth;
    quad.data[QUAD_SOURCE_HEIGHT] = centerSourceHeight;
    quad.data[QUAD_WIDTH] = borderWidth;
    quad.data[QUAD_HEIGHT] = height - (borderHeight * 2);
    quad.data[QUAD_X] = (x + width) - borderWidth;
    quad.data[QUAD_Y] = y + borderHeight;
    func_021098ac(&quad);
  }
}
#pragma opt_propagation on
/* Draw a textured frame from corners, stretched edges, and an optional separate center. */
void func_0209250c(s32 textureId, s32 fillMode, s16 x, s16 y, s16 width, s16 height, s16 textureWidth, s16 textureHeight, s16 borderWidth, s16 centerWidth, s16 borderHeight, s16 centerHeight, s16 z) {
    TexturedQuadCommand quad=data_02140f18;
    s16 edge;
    s16 innerX;
    func_020a3bbc(textureId);
    quad.data[QUAD_Z]=z;
    for(edge=0;edge<2;edge++){
        quad.data[QUAD_SOURCE_X]=0;
        quad.data[QUAD_SOURCE_Y]=edge*(textureHeight-borderWidth);
        quad.data[QUAD_SOURCE_WIDTH]=quad.data[QUAD_WIDTH]=borderWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=quad.data[QUAD_HEIGHT]=borderHeight;
        quad.data[QUAD_X]=x;
        quad.data[QUAD_Y]=y+edge*(height-borderHeight);
        func_021098ac(&quad);
        quad.data[QUAD_SOURCE_X]=textureWidth-borderWidth;
        quad.data[QUAD_SOURCE_Y]=edge*(textureHeight-borderWidth);
        quad.data[QUAD_SOURCE_WIDTH]=quad.data[QUAD_WIDTH]=borderWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=quad.data[QUAD_HEIGHT]=borderHeight;
        quad.data[QUAD_X]=x+width-borderWidth;
        quad.data[QUAD_Y]=y+edge*(height-borderHeight);
        func_021098ac(&quad);
        quad.data[QUAD_SOURCE_X]=edge*(textureWidth-borderWidth);
        quad.data[QUAD_SOURCE_Y]=centerHeight;
        quad.data[QUAD_SOURCE_WIDTH]=borderWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=borderHeight;
        quad.data[QUAD_WIDTH]=borderWidth;
        quad.data[QUAD_HEIGHT]=height-borderHeight*2;
        quad.data[QUAD_X]=x+edge*(width-borderWidth);
        quad.data[QUAD_Y]=y+borderHeight;
        func_021098ac(&quad);
    }
    innerX=x+borderWidth;
    if(fillMode==0){
        quad.data[QUAD_SOURCE_X]=borderWidth;
        quad.data[QUAD_SOURCE_Y]=0;
        quad.data[QUAD_SOURCE_WIDTH]=centerWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=textureHeight;
        quad.data[QUAD_X]=innerX;
        quad.data[QUAD_Y]=y;
        quad.data[QUAD_WIDTH]=width-borderWidth*2;
        quad.data[QUAD_HEIGHT]=height;
        func_021098ac(&quad);
    }
    else{
        quad.data[QUAD_SOURCE_X]=centerWidth;
        quad.data[QUAD_SOURCE_Y]=0;
        quad.data[QUAD_SOURCE_WIDTH]=borderWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=borderHeight;
        quad.data[QUAD_X]=innerX;
        quad.data[QUAD_Y]=y;
        quad.data[QUAD_WIDTH]=width-borderWidth*2;
        quad.data[QUAD_HEIGHT]=borderHeight;
        func_021098ac(&quad);
        if(width>borderWidth*2&&height>borderHeight*2){
            quad.data[QUAD_SOURCE_X]=quad.data[QUAD_SOURCE_WIDTH]=centerWidth;
            quad.data[QUAD_SOURCE_Y]=quad.data[QUAD_SOURCE_HEIGHT]=centerHeight;
            quad.data[QUAD_X]=innerX;
            quad.data[QUAD_Y]=y+borderHeight;
            quad.data[QUAD_WIDTH]=width-borderWidth*2;
            quad.data[QUAD_HEIGHT]=height-borderHeight*2;
            func_021098ac(&quad);
        }
        quad.data[QUAD_SOURCE_X]=centerWidth;
        quad.data[QUAD_SOURCE_Y]=textureHeight-borderHeight;
        quad.data[QUAD_SOURCE_WIDTH]=borderWidth;
        quad.data[QUAD_SOURCE_HEIGHT]=borderHeight;
        quad.data[QUAD_X]=innerX;
        quad.data[QUAD_Y]=y+height-borderHeight;
        quad.data[QUAD_WIDTH]=width-borderWidth*2;
        quad.data[QUAD_HEIGHT]=borderHeight;
        func_021098ac(&quad);
    }
}

void func_02092814(s32 textureIndex, s32 capMode, s16 x, s16 y, s16 width, s16 height, s16 z) {
    /* Draw a stretched panel with optional left and right rounded caps. */
    TexturedQuadCommand capQuad = data_021412ec;
    TexturedQuadCommand fillQuad = data_021413dc;

    func_020a3bbc(textureIndex);
    capQuad.data[QUAD_Z] = z;
    fillQuad.data[QUAD_Z] = z;
    if (capMode != UI_PANEL_LEFT_CAP_ONLY) {
        capQuad.data[QUAD_Y] = y;
        capQuad.data[QUAD_X] = x + width;
        func_021098ac(&capQuad);

        fillQuad.data[QUAD_X] = x + width;
        fillQuad.data[QUAD_Y] = y + UI_PANEL_CAP_SIZE;
        fillQuad.data[QUAD_WIDTH] = UI_PANEL_CAP_SIZE;
        fillQuad.data[QUAD_HEIGHT] = height - UI_PANEL_CAPS_HEIGHT;
        func_021098ac(&fillQuad);

        capQuad.data[QUAD_Y] = (y + height) - UI_PANEL_CAP_SIZE;
        capQuad.data[QUAD_SOURCE_HEIGHT] = -UI_PANEL_CAP_SIZE;
        func_021098ac(&capQuad);
    }
    if (capMode != UI_PANEL_RIGHT_CAP_ONLY) {
        capQuad.data[QUAD_SOURCE_WIDTH] = UI_PANEL_CAP_SIZE;
        capQuad.data[QUAD_SOURCE_HEIGHT] = UI_PANEL_CAP_SIZE;
        capQuad.data[QUAD_X] = x;
        capQuad.data[QUAD_Y] = y;
        func_021098ac(&capQuad);

        fillQuad.data[QUAD_X] = x;
        fillQuad.data[QUAD_Y] = y + UI_PANEL_CAP_SIZE;
        fillQuad.data[QUAD_WIDTH] = UI_PANEL_CAP_SIZE;
        fillQuad.data[QUAD_HEIGHT] = height - UI_PANEL_CAPS_HEIGHT;
        func_021098ac(&fillQuad);

        capQuad.data[QUAD_Y] = (y + height) - UI_PANEL_CAP_SIZE;
        capQuad.data[QUAD_SOURCE_HEIGHT] = -UI_PANEL_CAP_SIZE;
        func_021098ac(&capQuad);
    }
    fillQuad.data[QUAD_X] = x + UI_PANEL_CAP_SIZE;
    fillQuad.data[QUAD_Y] = y;
    fillQuad.data[QUAD_WIDTH] = width - UI_PANEL_CAP_SIZE;
    fillQuad.data[QUAD_HEIGHT] = height;
    if (capMode == UI_PANEL_RIGHT_CAP_ONLY) {
        fillQuad.data[QUAD_X] = x;
        fillQuad.data[QUAD_WIDTH] = width;
    }
    func_021098ac(&fillQuad);
}

s32 func_02092994(u8 *reader, s32 defaultValue) {
    /* Read and advance a CSV integer field, retaining the default if it is missing or invalid. */
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (!func_021093f0(reader)) {
        return defaultValue;
    }
    if (*field == '\0') {
        return defaultValue;
    }
    func_02012590(field, (const char *)data_0214874c, &defaultValue);
    return defaultValue;
}

const char *func_020929f4(u8 *reader, s32 advanceField) {
    /* Save the current CSV field, optionally advance the reader, and return the saved nonempty field. */
    const char *field = (const char *)((CsvReader *)reader)->cur;
    if (advanceField == 1 && !func_021093f0(reader)) {
        return NULL;
    }
    if (*field == '\0') {
        return NULL;
    }
    return field;
}

extern u8 data_02148750[4];
extern s32 func_020123f0(const char *, const char *);
extern s32 func_02109444(void *);
BOOL func_02092a28(const char *arg0, const char *arg1) {
    return func_020123f0(arg0, arg1) == 0;
}

/* Consume the current CSV field, using the default when it is empty or cannot advance. */
const char *func_02092a40(u8 *reader, const char *defaultText) {
    const char *fieldText = *(const char **)(reader + 8);
    if (!func_021093f0(reader)) {
        return defaultText;
    }
    if (*fieldText == '\0') {
        fieldText = defaultText;
    }
    return fieldText;
}

s32 func_02092a70(const char *text, s32 defaultValue) {
    /* Parse a decimal integer, retaining the default for empty or invalid text. */
    if (*text == '\0') {
        return defaultValue;
    }
    func_02012590(text, (const char *)data_02148750, &defaultValue);
    return defaultValue;
}

/* Scan CSV rows until the first integer field matches the requested key. */
s32 func_02092ab0(u8 *reader, s32 rowKey) {
    s32 value = func_02092994(reader, 0);
    while (value != rowKey) {
        if (func_02109444(reader)) {
            value = func_02092994(reader, 0);
        } else {
            return -1;
        }
    }
    return value;
}

void func_02092b04(void) {
    u8 *battleUi;
    /* Create the battle UI, initialize its object lists, and load its graphics and text resources. */
    if (data_02160110 != NULL) {
        return;
    }
    battleUi = func_0210c594(0x10c, data_02155c3c);
    data_02160110 = battleUi;
    func_02094700();
    func_021167ac(battleUi + 0x84, 0x3c);
    func_021167ac(battleUi + 0x90, 0x18);
    func_021167ac(battleUi + 0x9c, 0);
    func_020949f4();
    *(u32 *)(battleUi + 0x6c) = 0;
    *(u16 *)(battleUi + 0x70) = 0;
    *(s16 *)(battleUi + 0xce) = -1;
    func_02094aec();
    *(void **)battleUi = func_02094cc0;
    *(u32 *)(battleUi + 4) = 0x3fa;
    func_0210d9e4(battleUi);
    func_02092cec();
    func_02096e94();
    func_020947e8();
}

void func_02092bac(void) {
    /* Release battle UI resources and object lists, unregister its update task, and free its state. */
    if (data_02160110 == NULL) {
        return;
    }
    func_02094774();
    func_020951b4();
    if (*(void **)(data_02160110 + BATTLE_OVERLAY_ACTIVE_GROUP) != NULL) {
        func_020934ac();
    }
    func_02092c54();
    func_02092ca0();
    func_020948ac();
    if (data_02160110 != NULL) {
        func_0210da14(data_02160110);
        if (data_02160110 != NULL) {
            func_0210c5dc(data_02160110);
            data_02160110 = NULL;
        }
    }
}

extern void *data_02155c3c;
extern void *func_0210c594(u32, void *);
extern void func_02094700(void);
extern void func_021167ac(void *, s32);
extern void func_020949f4(void);
extern void func_02094aec(void);
extern void func_02094cc0(void);
extern void func_0210d9e4(void *);
extern void func_02092cec(void);
extern void func_02096e94(void);
extern void func_020947e8(void);
extern void func_02094774(void);
extern void func_020951b4(void);
extern void func_020934ac(void);
extern void func_02092c54(void);
extern void func_02092ca0(void);
extern void func_020948ac(void);
extern void func_0210da14(void *);
u32 func_02092c1c(void) {
    if (data_02160110 != NULL) {
        return *(u32 *)(data_02160110 + 0x84);
    }
    return 0;
}

u32 func_02092c38(void) {
    if (data_02160110 != NULL) {
        return *(u32 *)(data_02160110 + 0x90);
    }
    return 0;
}

extern u8 *data_02160110;
extern void linked_list_remove(void *, void *);
extern void func_0210c5dc(void *);
void func_02092c54(void) {
    /* Unlink and free all entries in the battle UI's list at offset 0x84. */
    u8 *battleUi = data_02160110;
    void *entry = *(void **)(battleUi + 0x84);
    while (entry != NULL) {
        linked_list_remove(battleUi + 0x84, entry);
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
        battleUi = data_02160110;
        entry = *(void **)(battleUi + 0x84);
    }
}

