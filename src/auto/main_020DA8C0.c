/* 15 functions from 0x020D9E48 to 0x020DAA60 (main), found by ds-decomp. */
#include "common.h"
extern s32 func_020db864(void *,void *,s32),func_0202c668(void *,s32,s32);
extern u8 *func_02023108(void *);
u8 *func_02064cb8(u32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
extern u8 *data_02160080;

extern u8 *data_02160258;
extern s32 data_02151fcc;
extern u32 gLcgState[3];
extern s32 func_02002404(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160080;
extern void func_020d626c(void *, void *);
extern void func_020223f8(void *, s32);
extern void func_02026ddc(void *);

BOOL func_020da008(s32);

extern s32 func_020d2e14(s32, s32);
extern void func_0202b6ec(void);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202e4cc(void);
extern s32 func_020981fc(u16);
extern void func_02108ffc(void);
extern u16 func_020329d8(void *);
extern void func_020d0a40(s32);
extern u8 *data_0216011c;
extern u8 *data_02160244;
extern u8 *data_02160090;

#pragma opt_propagation off

#pragma opt_propagation on
void func_0202b950(u8 *);
u8 *func_0202c7d8(s32);

void func_0202ba04(u8 *);
void func_020de4ec(void);
u8 *func_020defcc(u32);
u8 *func_02064cb8(u32, s32);
u8 *func_02065298(u32,u32,s32,s32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
void func_020de4b4(u8 *);

void func_02030468(void *,s32);
s32 func_02030528(void *,s32);
void func_020e26f0(s32,s32,s32);

/* Refresh the battle actor's animation from its unit status and queued action. */
void func_020da8c0(u8 *actor,s32 defaultAnimState) {
 u8 *actionContext=*(u8 **)(actor+BATTLE_ACTOR_ACTION_CONTEXT);
 s32 zero=0;
 func_02030468(*(void **)(actor+BATTLE_ACTOR_UNIT),zero);
 if (**(u8 **)(actor+BATTLE_ACTOR_UNIT)==0) {
  s32 nextActionState=*(s32 *)(actionContext+BATTLE_ACTION_NEXT_STATE);
  if(nextActionState!=0x38b && nextActionState!=0x38e) {
   if(func_02030528(*(void **)(actor+BATTLE_ACTOR_UNIT),32)) {
    *(u32 *)(actionContext+0x18)=(*(u32 *)(actionContext+0x18)|8)&~2;
    *(u16 *)(actor+0x8a)=0x109e;
    func_020da870(actor,19,14);
   } else if(func_02030528(*(void **)(actor+BATTLE_ACTOR_UNIT),16)) {
    *(u32 *)(actionContext+0x18)=(*(u32 *)(actionContext+0x18)|8)&~2;
    func_020da870(actor,7,14);
   } else if(*(u32 *)(actionContext+0x18)&2) {
    actor[0x9c]=zero;
    *(u16 *)(actor+0x8a)=0x109e;
   } else {
    *(u16 *)(actor+0x8a)=0x109e;
    func_020da870(actor,3,14);
   }
  }
  func_020e26f0(1<<*(u16 *)(actor+BATTLE_ACTOR_ID_OFFSET),999,10);
 } else if(**(u8 **)(actor+BATTLE_ACTOR_UNIT)==1) {
  if(func_02030528(*(void **)(actor+BATTLE_ACTOR_UNIT),32)) {
   *(u32 *)(actionContext+0x18)|=8;
   *(u16 *)(actor+0x8a)=0x109e;
   func_020da870(actor,19,14);
   *(u16 *)(actor+0x98)=zero;
   actor[0xa2]&=~4;
  } else if(func_02030528(*(void **)(actor+BATTLE_ACTOR_UNIT),16)) {
   *(u32 *)(actionContext+0x18)|=8;
   func_020da870(actor,zero,14);
   *(u16 *)(actor+0x98)=zero;
   actor[0xa2]&=~4;
  } else {
   *(u16 *)(actor+0x8a)=0x109e;
   func_020da870(actor,defaultAnimState,15);
  }
 }
}

