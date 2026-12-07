/* 16 functions from 0x020447A4 to 0x020451FC (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 lo; s32 hi; } Bounds_02044c98;
extern u32 gLcgState[3];
  extern u8 *data_0216009c;
  extern u8 *data_02155984;
  extern void func_02108c24(s32,s32);
  extern void func_02077688(void);
  extern void func_02044cfc(void);
  extern void func_020a4c98(s32);
  extern void func_020468b0(s32);
  extern void func_02052904(s32);
  extern void func_0207c124(void);
  extern void func_0203d970(void *);
  extern void func_0203df40(void *);
      typedef struct { u32 seed, multiplier, increment; } RandomState_4487c;
static inline u32 random_4487c(u16 max) {
 RandomState_4487c *state = (RandomState_4487c *)gLcgState;
 u32 value;
 state->seed = state->multiplier * state->seed + state->increment;
 value = state->seed >> 16;
 if (max) value = (value * max) >> 16;
 return value;
}
extern s32 data_02162870[2], data_02162868[2], data_02162814[2], data_02162884[2];
static inline s32 abs_4487c(s32 x) { return x < 0 ? -x : x; }
static inline s32 random_signed_4487c(u8 **obj) {
 if((*obj)[13]) return (s32)random_4487c((*obj)[13]*2)-(*obj)[13];
 return 0;
}
extern u8 *data_021600ac;
extern u8 *func_020f52dc(void *, s32, s32);
extern void func_020f5364(void *, void *);

extern u32 data_021600b0[3];
extern void *data_021600b8;
extern u8 *data_021600a8[2];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
} S_02044a98;

extern S_02044a98 data_0213f2d0;
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_020a9610(void *, u32, u32, u32, u32, u32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void *func_02044aec(void *, u16);
extern u8 *data_02160200;
extern void *data_02155c3c;
extern void func_0205a3cc(void *);
extern void *func_0210c594(u32, void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_020ecaa4(void *);
extern void *func_020eca60(void);
extern void func_020ecd10(void *, u32, u32);
extern s16 data_02162908[2];
extern u8 *data_021600f0;
extern u32 data_0216bf84;
extern u8 *data_02160204;
extern u8 *gFieldMgr;
extern u32 func_02109754(u32);
extern void func_02059888(void);
/* Unlink a script runner, stop its callback, and release its loaded script resource. */
void func_020447a4(u8 *runner) {
    u8 *node;
    if (runner == NULL) {
        return;
    }
    node = *(u8 **)data_021600b8;
    while (node != NULL) {
        if (node == runner) {
            linked_list_remove(data_021600b8, node);
            break;
        }
        node = *(u8 **)(node + SCRIPT_RUNNER_NEXT);
    }
    if (*(void **)(runner + SCRIPT_RUNNER_RESOURCE) != NULL && **(void ***)(runner + SCRIPT_RUNNER_RESOURCE) != NULL) {
        (*(u32 *)(runner + SCRIPT_RUNNER_STOP_COUNT))++;
        func_020a994c(runner + SCRIPT_RUNNER_CALLBACK);
        func_020a98a0(runner + SCRIPT_RUNNER_CALLBACK);
        func_020a9544(*(void **)(runner + SCRIPT_RUNNER_RESOURCE));
    }
}

extern u8 data_02146334[];
/* Print a field HUD text entry and run its text task to completion. */
void func_02044820(u32 textId) {
    u32 textRenderer;
    u8 *hud = data_021600a8[1];
    textRenderer = *(u32 *)(hud + FIELD_HUD_TEXT_RENDERER);
    func_020a994c(hud + FIELD_HUD_TEXT_TASK);
    func_020a9610(hud + FIELD_HUD_TEXT_STATE, *(u32 *)(hud + FIELD_HUD_TEXT_RESOURCE), textId, textRenderer, 0, 0);
    func_020a98ac(hud + FIELD_HUD_TEXT_TASK);
    func_020a98f4(hud + FIELD_HUD_TEXT_TASK);
}

#pragma push
#pragma optimization_level 4
void func_0204487c(u8 *obj) {
 u8 *p=data_021600a8[1];
 u8 *actor=*(u8 **)(p+0x68);
 s32 one=1,zero=0;
 *(s32 *)(p+0x10)=one;
 *(u16 *)(*(u8 **)(actor+0xb0)+4)=zero;
 if(*(u16 *)(*(u8 **)(obj+0xb0)+10)==0) {
 if(*(s8 *)(data_02160204+0xe0)==0) {
 func_02108c24(zero,zero);
 data_02160204[0x124]=one;
 func_02077688();func_02044cfc();
 } else if(*(s8 *)(data_02160204+0xe0)==1) {
 *(u16 *)(data_02160204+0x6a)=*(u16 *)(*(u8 **)(obj+0xb0)+8);
 if((*(u8 **)(obj+0xb0))[13]!=0) {
 s32 n=0;
 if((*(u8 **)(obj+0xb0))[13]) {
 u32 v=random_4487c((*(u8 **)(obj+0xb0))[13]*2);
 n=(long)(unsigned short)v-(*(u8 **)(obj+0xb0))[13];
 }
 *(u16 *)(data_02160204+0x6a)=*(u16 *)(*(u8 **)(obj+0xb0)+8)+abs_4487c(n);
 }
 *(u16 *)(data_021600a8[1]+0x88)=*(u16 *)(obj+0x90);
 }
 } else {
 data_02160204[0xe0]=one;data_02160204[0x89]=one;
 *(u16 *)(data_02160204+0xd4)=*(u16 *)(*(u8 **)(obj+0xb0)+10);
 *(u16 *)(data_02160204+0x8a)=*(u16 *)(*(u8 **)(obj+0xb0)+8);
 *(u16 *)(data_021600a8[1]+0x88)=*(u16 *)(obj+0x90);
 func_020a4c98(zero);
 *(s32 *)(data_021600a8[1]+0x10)=10;
 }
 *(u16 *)(data_02160204+0x74)=*(s32 *)(actor+0)>>12;
 *(u16 *)(data_02160204+0x76)=*(s32 *)(actor+8)>>12;
 data_02160204[0x7a]=1;
 func_020468b0(1);func_02052904(2);func_0207c124();
 func_0203d970(actor);func_0203df40(actor);
 if(*(u16 *)(data_0216009c+0x60)==0)return;
 if(*(u16 *)(data_0216009c+0x60)==5) {
 data_02160204[0x84]=0;
 *(s32 *)(data_02160204+0x80)=*(s32 *)(actor+8)-*(s32 *)(data_02155984+0x28);
 } else if(*(u16 *)(data_0216009c+0x60)==6) {
 data_02160204[0x84]=1;
 *(s32 *)(data_02160204+0x80)=*(s32 *)(actor+0)-*(s32 *)(data_02155984+0x20);
 }
 data_02160204[0x85]=5;
}
#pragma push
#pragma opt_schedule off
void func_02044a98(s32 arg0)
{
  volatile unsigned int new_var3;
  u16 *new_var;
  S_02044a98 *new_var2;
  S_02044a98 local[1];
  int new_var5;
  int new_var4;
  S_02044a98 *new_var6;
  new_var6 = &data_0213f2d0;
  local[0] = *new_var6;
  new_var4 = new_var5;
  new_var5 = 0xb4;
  new_var3 = new_var4;
  new_var3 = new_var4;
  new_var = (u16 *) (new_var3 + new_var);
  func_02044aec(new_var2 = &local[arg0], *new_var);
}
#pragma pop
void *func_02044aec(void *textureDefinition, u16 textureId) {
    /* Load texture and palette resources and register their texture parameters by ID. */
    u8 *texture;
    void *result;
    u8 *entry;
    texture = func_0210c594(0x1c, data_02155c3c);
    entry = func_0210c594(0x10, data_02155c3c);
    result = func_0203be60(texture, *(void **)textureDefinition, *(void **)textureDefinition);
    if (result != NULL) {
        *(s32 *)(texture + 0x10) = *(s32 *)((u8 *)textureDefinition + 0x8);
        *(s32 *)(texture + 0x14) = *(s32 *)((u8 *)textureDefinition + 0xc);
        *(s32 *)(texture + 0x18) = *(s32 *)((u8 *)textureDefinition + 0x10);
        *(void **)entry = texture;
        *(u16 *)(entry + 0x4) = textureId;
        func_021167f0(data_021600a8[1] + FIELD_SCENE_OWNED_LIST, entry);
    } else {
        if (texture != NULL) {
            func_0210c5dc(texture);
        }
        if (entry != NULL) {
            func_0210c5dc(entry);
        }
    }
    return result;
}

void func_02044ba0(u16 textureId) {
    /* Bind the scene texture and palette registered under this ID, using white vertex color. */
    u8 *scene;
    u8 *entry;

    scene = data_021600a8[1];
    if (scene == NULL) return;
    entry = *(u8 **)(scene + FIELD_SCENE_OWNED_LIST);
    if (entry == NULL) return;
    for (;;) {
        if (*(u16 *)(entry + TEXTURE_RESOURCE_NODE_ID) == textureId) {
            u8 *texture = *(u8 **)entry;
            *(volatile u32 *)FIELD_TEXTURE_IMAGE_PORT = (*(u32 *)(texture + TEXTURE_RESOURCE_VRAM_OFFSET) >> 3) | (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) << 26) |
                                          FIELD_TEXTURE_TRANSFORM_TEXCOORD | (*(u32 *)(texture + TEXTURE_RESOURCE_WIDTH_SHIFT) << 20) |
                                          (*(u32 *)(texture + TEXTURE_RESOURCE_HEIGHT_SHIFT) << 23) | FIELD_TEXTURE_COLOR_ZERO_TRANSPARENT;
            *(volatile u32 *)FIELD_TEXTURE_PALETTE_PORT = *(u32 *)(texture + TEXTURE_PALETTE_VRAM_OFFSET) >> (4 - (*(u32 *)(texture + TEXTURE_RESOURCE_FORMAT) == FIELD_TEXTURE_FORMAT_FOUR_COLOR));
            *(volatile u32 *)FIELD_TEXTURE_COLOR_PORT = FIELD_TEXTURE_COLOR_WHITE;
            return;
        }
        entry = *(u8 **)(entry + TEXTURE_RESOURCE_NODE_NEXT);
        if (entry == NULL) return;
    }
}

/* Recreate the player's sprite resource and load the requested character graphics. */
void func_02044c48(u32 characterId) {
    u8 *controller = data_021600a8[1];
    u8 *player;
    if (controller == NULL) return;
    player = *(u8 **)(controller + FIELD_CONTROLLER_PLAYER);
    if (player == NULL) return;
    if (*(void **)(player + ACTOR_ANIMATION_CONTROLLER) == NULL) return;
    func_020ecaa4(*(void **)(player + ACTOR_ANIMATION_CONTROLLER));
    *(void **)(player + ACTOR_ANIMATION_CONTROLLER) = NULL;
    *(void **)(player + ACTOR_ANIMATION_CONTROLLER) = func_020eca60();
    func_020ecd10(*(void **)(player + ACTOR_ANIMATION_CONTROLLER), characterId, 0);
}

#pragma push
#pragma optimization_level 4
