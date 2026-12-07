/* 15 functions from 0x020A47C8 to 0x020A56CC (main), found by ds-decomp. */
#include "common.h"
extern s32 data_02162884;
extern s32 data_02162814;
extern void func_0210d27c(s32);
#include "sliding_display.h"
typedef struct { s16 v[110]; } Flat110_020a4c98;
extern const Buf220_020a4c98 data_021434a0;
extern const Buf220_020a4c98 data_021433c4;
extern void func_021167ac(void *, s32);
extern void func_021167f0(void *, void *);

typedef struct UnkStruct_020a4f04 {
    u8 unk00[0x48];
    void *unk48;
} UnkStruct_020a4f04;

typedef struct UnkStruct_02160134 {
    UnkStruct_020a4f04 *unk00;
    void *unk04;
} UnkStruct_02160134;

typedef struct UnkStruct_02160200 {
    u8 unk00[0x15c];
    s32 unk15c;
    s32 unk160;
} UnkStruct_02160200;

extern UnkStruct_02160134 data_02160134;
extern u8 *data_02160130;
extern u32 data_02155c3c;
extern UnkStruct_02160200 *data_02160200;
extern void func_0210c5dc(void *);
extern void *func_0210c594(s32, u32);
typedef struct UnkStruct_020a48d0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unka;
    s16 unkc;
    s16 unke;
} UnkStruct_020a48d0;

typedef struct Unk20 {
    u16 unk[10];
} Unk20;

typedef struct Unk18 {
    u16 unk[9];
} Unk18;

typedef struct S16x10_020a49a4 { s16 m[10]; } S16x10_020a49a4;

extern const Unk20 data_02143388;
extern const Unk20 data_0214339c;
extern const S16x10_020a49a4 data_02143360;
extern u8 *gFieldMgr;
extern s32 func_02109754(s32);
extern void func_02109840(void),func_020a56cc(void);
extern void func_02109884(s32,s32),func_02108cc8(s32);

extern const Unk18 data_02143374;
extern const UnkStruct_020a48d0 data_02143350;
extern void func_021098ac(void *);
extern void linked_list_remove(void *, void *);

extern u32 (*data_02156150)(u32, s32, s32);
extern u32 (*data_02156158)(u32, s32, s32);
extern void func_0200439c(void);
extern void func_020043f8(void *, u32, u32);
extern void func_02004544(void);
extern void func_02004588(void);
extern void func_020045bc(void *, u32, u32);
extern void func_0200462c(void);
extern void func_020a4898(u32);

#pragma push
#pragma opt_reorder off

#pragma pop

/* Allocate ten display pieces from either template and initialize their slide-in state. */
void func_020a4c98(s32 variant)
{
  int slideOffset;
  DisplayPieceTemplateSet firstTemplates;
  u8 *thirdParameter;
  DisplayPieceTemplateSet secondTemplates;
  s16 pieceIndex;
  int thirdParameterIndex;
  s16 templateIndex;
  UnkStruct_020a4f04 **stateSlot;
  u8 *piece;
  s16 *unusedRecord;
  if (data_02160134.unk00 != NULL)
  {
    return;
  }
  data_02160134.unk00 = func_0210c594(DISPLAY_STATE_BYTES, data_02155c3c);
  func_021167ac(&data_02160134.unk00->unk48, DISPLAY_PIECE_LINK_OFFSET);
  if (variant == 0)
  {
    firstTemplates = data_021434a0;
    for (pieceIndex = 0; pieceIndex < DISPLAY_PIECE_COUNT; pieceIndex++)
    {
      piece = func_0210c594(DISPLAY_PIECE_BYTES, data_02155c3c);
      templateIndex = pieceIndex;
      templateIndex = templateIndex * DISPLAY_PIECE_TEMPLATE_WORDS;
      ;
      *((s16 *) (piece + 0x4)) = (&firstTemplates.rec[0].v[templateIndex])[0];
      *((s16 *) (piece + 0x6)) = (&firstTemplates.rec[0].v[templateIndex])[1];
      *((s16 *) (piece + 0x8)) = (&firstTemplates.rec[0].v[templateIndex])[2];
      *((s16 *) (piece + 0xa)) = (&firstTemplates.rec[0].v[templateIndex])[3];
      *((s16 *) (piece + 0x2)) = (&firstTemplates.rec[0].v[templateIndex])[4];
      *((s16 *) (piece + 0xc)) = (&firstTemplates.rec[0].v[templateIndex])[5];
      *((s16 *) (piece + 0x10)) = (&firstTemplates.rec[0].v[templateIndex])[6];
      *((s16 *) (piece + 0xe)) = (&firstTemplates.rec[0].v[templateIndex])[7];
      *((s16 *) (piece + 0x12)) = (&firstTemplates.rec[0].v[templateIndex])[8];
      *((s16 *) (piece + 0x14)) = (&firstTemplates.rec[0].v[templateIndex])[9];
      *((u8 *) (piece + 0x0)) = (&firstTemplates.rec[0].v[templateIndex])[10];
      stateSlot = &data_02160134.unk00;
      func_021167f0(&(*stateSlot)->unk48, piece);
    }

    *((s32 *) (((u8 *) data_02160134.unk00) + DISPLAY_SLIDE_OFFSET)) = -180;
    *((s16 *) (((u8 *) data_02160134.unk00) + 0x2)) = 0;
    *((u16 *) data_02160134.unk00) = 0;
    return;
  }
  if (variant != 1)
  {
    return;
  }
  slideOffset = DISPLAY_SLIDE_OFFSET;
  secondTemplates = data_021433c4;
  for (pieceIndex = 0; pieceIndex < DISPLAY_PIECE_COUNT; pieceIndex++)
  {
    piece = func_0210c594(DISPLAY_PIECE_BYTES, data_02155c3c);
    templateIndex = pieceIndex * DISPLAY_PIECE_TEMPLATE_WORDS;
    ;
    thirdParameter = piece + 0x8;
    *((s16 *) (piece + 0x4)) = (&secondTemplates.rec[0].v[templateIndex])[0];
    *((s16 *) (piece + 0x6)) = (&secondTemplates.rec[0].v[templateIndex])[1];
    thirdParameterIndex = 2;
    *((s16 *) thirdParameter) = (&secondTemplates.rec[0].v[templateIndex])[thirdParameterIndex];
    *((s16 *) (piece + 0xa)) = (&secondTemplates.rec[0].v[templateIndex])[3];
    *((s16 *) (piece + 0x2)) = (&secondTemplates.rec[0].v[templateIndex])[4];
    *((s16 *) (piece + 0xc)) = (&secondTemplates.rec[0].v[templateIndex])[5];
    *((s16 *) (piece + 0x10)) = (&secondTemplates.rec[0].v[templateIndex])[6];
    *((s16 *) (piece + 0xe)) = (&secondTemplates.rec[0].v[templateIndex])[7];
    *((s16 *) (piece + 0x12)) = (&secondTemplates.rec[0].v[templateIndex])[8];
    *((s16 *) (piece + 0x14)) = (&secondTemplates.rec[0].v[templateIndex])[9];
    *((u8 *) (piece + 0x0)) = (&secondTemplates.rec[0].v[templateIndex])[10];
    func_021167f0(&data_02160134.unk00->unk48, piece);
  }

  *((s32 *) (((u8 *) data_02160134.unk00) + slideOffset)) = -260;
  *((s16 *) (((u8 *) data_02160134.unk00) + 0x2)) = 0;
  *((u16 *) data_02160134.unk00) = 3;
}

void func_020a4f04(void) {
    /* Remove and free every sliding display piece, then free and clear the display state. */
    if (data_02160134.unk00 == NULL) {
        return;
    }
    if (data_02160134.unk00->unk48 != NULL) {
        while (data_02160134.unk00->unk48 != NULL) {
            void *displayPiece = data_02160134.unk00->unk48;
            linked_list_remove(&data_02160134.unk00->unk48, displayPiece);
            if (displayPiece != NULL) {
                func_0210c5dc(displayPiece);
            }
        }
    }
    if (data_02160134.unk00 == NULL) {
        return;
    }
    func_0210c5dc(data_02160134.unk00);
    data_02160134.unk00 = NULL;
}

/* Advance the display slide and fade, returning one when its eight-frame motion completes. */
s32 func_020a4f70(void) {
    u8 *displayState = (u8 *)data_02160134.unk00;
    s32 zero = 0;
    s32 soundTimer;
    switch (*(u16 *)displayState) {
    case 0:
        *(s32 *)(displayState + DISPLAY_SLIDE_OFFSET) = -180;
        *(s16 *)(displayState + 2) = zero;
        *(u16 *)displayState = 1;
        *(s16 *)(displayState + 0x54) = zero;
        break;
    case 1:
        *(s16 *)(displayState + 2) = (s16)(*(s16 *)(displayState + 2) + 1);
        if (*(volatile s16 *)(displayState + 2) > 8) *(s16 *)(displayState + 2) = 8;
        *(s32 *)(displayState + DISPLAY_SLIDE_OFFSET) = *(s16 *)(displayState + 2) * 440 / 8 - 180;
        if (data_02162884 != -16) data_02162884 = -(*(s16 *)(displayState + 2) * 16) / 8;
        if ((u16)(s16)(*(s16 *)(displayState + 2) - 7) <= 1) data_02162814 = -16;
        *(s16 *)(displayState + 0x54) = (s16)(*(s16 *)(displayState + 0x54) + 1);
        soundTimer = *(volatile s16 *)(displayState + 0x54);
        switch (soundTimer) {
        case 1: func_0210d27c(78); break;
        default: if (soundTimer > 20) func_0210d27c(61); break;
        }
        if (*(s16 *)(displayState + 2) == 8) {
            *(s16 *)(displayState + 2) = zero;
            return 1;
        }
        break;
    case 3:
        *(s16 *)(displayState + 2) = zero;
        *(u16 *)displayState = 4;
        break;
    case 4:
        data_02162814 = zero;
        *(s16 *)(displayState + 2) = (s16)(*(s16 *)(displayState + 2) + 1);
        if (*(volatile s16 *)(displayState + 2) > 8) *(s16 *)(displayState + 2) = 8;
        data_02162884 = (*(s16 *)(displayState + 2) * 16) / 8 - 16;
        *(s32 *)(displayState + DISPLAY_SLIDE_OFFSET) = *(s16 *)(displayState + 2) * 420 / 8 - 260;
        if (*(s16 *)(displayState + 2) == 8) {
            *(s16 *)(displayState + 2) = zero;
            return 1;
        }
        break;
    }
    return 0;
}

extern void func_020a3bbc(u16);
extern void func_021099f8(void *);
void func_020a5138(void) {
    /* Draw the display's linked textured and untextured quads with its slide offset. */
    u8 *node;
    u8 *displayState = (u8 *)data_02160134.unk00;
    Unk20 texturedQuad = data_02143388;
    Unk18 untexturedQuad = data_02143374;

    if (displayState == NULL) {
        return;
    }
    node = *(u8 **)(displayState + DISPLAY_DRAW_LIST);
    if (node == NULL) {
        return;
    }
    while (node != NULL) {
        if (*(u16 *)(node + DISPLAY_DRAW_TEXTURE) != 0) {
            func_020a3bbc(*(u16 *)(node + DISPLAY_DRAW_TEXTURE));
            texturedQuad.unk[1] = *(s16 *)(node + DISPLAY_DRAW_SOURCE_X);
            texturedQuad.unk[2] = *(s16 *)(node + DISPLAY_DRAW_SOURCE_Y);
            texturedQuad.unk[3] = *(s16 *)(node + DISPLAY_DRAW_WIDTH);
            texturedQuad.unk[4] = *(s16 *)(node + DISPLAY_DRAW_HEIGHT);
            texturedQuad.unk[5] = *(s16 *)(node + DISPLAY_DRAW_X) + *(s32 *)(displayState + DISPLAY_SLIDE_OFFSET);
            texturedQuad.unk[6] = *(s16 *)(node + DISPLAY_DRAW_Y);
            texturedQuad.unk[7] = *(s16 *)(node + DISPLAY_DRAW_Z);
            texturedQuad.unk[8] = *(s16 *)(node + DISPLAY_DRAW_SCALE_X);
            texturedQuad.unk[9] = *(s16 *)(node + DISPLAY_DRAW_SCALE_Y);
            func_021098ac(&texturedQuad);
        } else {
            untexturedQuad.unk[1] = *(s16 *)(node + DISPLAY_DRAW_X) + *(s32 *)(displayState + DISPLAY_SLIDE_OFFSET);
            untexturedQuad.unk[2] = *(s16 *)(node + DISPLAY_DRAW_Y);
            untexturedQuad.unk[3] = *(s16 *)(node + DISPLAY_DRAW_Z);
            untexturedQuad.unk[4] = *(s16 *)(node + DISPLAY_DRAW_SCALE_X);
            untexturedQuad.unk[5] = *(s16 *)(node + DISPLAY_DRAW_SCALE_Y);
            untexturedQuad.unk[6] = 0;
            untexturedQuad.unk[7] = *(s16 *)(node + DISPLAY_DRAW_SCALE_X);
            untexturedQuad.unk[8] = *(s16 *)(node + DISPLAY_DRAW_SCALE_Y);
            func_021099f8(&untexturedQuad);
        }
        node = *(u8 **)(node + DISPLAY_DRAW_NEXT);
    }
}

void func_020a5290(void) {
    /* Allocate the display transition in its idle phase and clear its rendering control flags. */
    UnkStruct_02160134 *display = &data_02160134;
    if (display->unk04 != NULL) {
        return;
    }
    display->unk04 = func_0210c594(DISPLAY_TRANSITION_STATE_BYTES, data_02155c3c);
    data_02160200->unk160 &= ~0x8;
    data_02160200->unk160 &= ~0x4;
    data_02160200->unk15c &= ~0x8000000;
    data_02160200->unk160 &= ~0x2;
    data_02160200->unk160 &= ~0x10;
    data_02160200->unk160 &= ~0x20;
    *(u16 *)display->unk04 = DISPLAY_TRANSITION_IDLE;
}

void func_020a5338(void) {
    /* Free the sliding display's prompt state and clear its pointer. */
    if (data_02160134.unk04 == NULL) {
        return;
    }
    if (data_02160134.unk04 != NULL) {
        func_0210c5dc(data_02160134.unk04);
    }
    data_02160134.unk04 = NULL;
}

#pragma push
#pragma optimization_level 4
void func_020a5368(void) {
    /* Advance the display transition, draw its background, and restore fades on completion. */
Unk20 backgroundQuad=data_0214339c;

switch(*(u16 *)data_02160134.unk04){
case DISPLAY_TRANSITION_START:
*(u16 *)data_02160134.unk04=1;

if(func_02109754(3)==1)func_02109840();

*(s32 *)((u8 *)data_02160134.unk04+0x10)=0;

if(data_02162884<0)*(s32 *)((u8 *)data_02160134.unk04+0x10)=1;

break;

case 1:
data_02162814-=4;

if(data_02162814>=-16)return;

data_02162884=-16;

data_02162814=0;

data_02160200->unk160|=4;

data_02160200->unk160&=~DISPLAY_TRANSITION_REQUESTED;

func_020a3bbc(0x26);
func_021098ac(&backgroundQuad);

*(u16 *)data_02160134.unk04=2;

*(s16 *)((u8 *)data_02160134.unk04+0xa)|=0x10;

*(s16 *)((u8 *)data_02160134.unk04+0xa)|=8;

*(s16 *)((u8 *)data_02160134.unk04+0xc)=0;

*((u8 *)data_02160134.unk04+4)=0;

*((u8 *)data_02160134.unk04+5)=0;

{
u8 *actor=*(u8 **)(gFieldMgr+0x40);

if(!actor)return;

do{
if(*(u32 *)(actor+FIELD_ACTOR_FLAGS)&0x2000000){
actor[0x104]=2;
*(u32 *)(actor+FIELD_ACTOR_FLAGS)&=~0x2000000;
}
actor=*(u8 **)(actor+0x13c);

}
while(actor);

}
break;

case 2:func_020a3bbc(0x26);
func_021098ac(&backgroundQuad);
func_020a56cc();
break;

case 7:func_020a3bbc(0x26);
func_021098ac(&backgroundQuad);
break;

case 3:case 5:
func_020a3bbc(0x26);
func_021098ac(&backgroundQuad);

*(u16 *)data_02160134.unk04=4;

data_02162814=-16;
data_02162884=-16;

data_02160200->unk160&=~DISPLAY_TRANSITION_REQUESTED;

break;

case 4:case 6:
{
 s32 fadeValue=data_02162814+4;
 data_02162814=fadeValue;
 if(fadeValue>0){
data_02162814=0;
func_02109884(1,0);
}
else return;
 }
if(*(s32 *)((u8 *)data_02160134.unk04+0x10)==0){
data_02162884=0;
func_02109884(2,0);
}
func_02108cc8(0);
func_02108cc8(1);

data_02160200->unk160&=~DISPLAY_TRANSITION_REQUESTED;

data_02160200->unk160&=~4;

*(u16 *)data_02160134.unk04=8;

break;

case DISPLAY_TRANSITION_IDLE:break;

}
}
#pragma pop
/* Set the transition phase and flag a newly requested transition. */
void func_020a5644(u16 phase) {
    u8 *transitionState = data_02160134.unk04;
    if (transitionState == NULL) {
        return;
    }
    *(u16 *)transitionState = phase;
    if (phase == DISPLAY_TRANSITION_START) {
        data_02160200->unk160 |= DISPLAY_TRANSITION_REQUESTED;
    }
}

u16 func_020a567c(void) {
    u8 *p = data_02160134.unk04;
    if (p == NULL) {
        return 8;
    }
    return *(u16 *)p;
}

void func_020a5698(void) {
    u8 *p = data_02160134.unk04;
    if (p != NULL) {
        *(s32 *)(p + 0x10) = 0;
    }
}

void func_020a56b4(s32 arg0) {
    u8 *p = data_02160134.unk04;
    if (p != NULL) {
        *(s32 *)(p + 0x10) = arg0;
    }
}

