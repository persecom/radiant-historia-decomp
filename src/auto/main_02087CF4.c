/* 5 functions from 0x02087754 to 0x02087F70 (main), found by ds-decomp. */
#include "common.h"
extern u32 gLcgState[3];

extern const u16 data_02140d10[10],data_02140cfc[10],data_02140ce8[10],data_02140d24[10];
extern void func_0210d27c(s32);


typedef struct {
    u8 pad[0x44];
    void *field_44;
    void *field_48;
    void *field_4c;
    u8 pad2[8];
    void *field_58;
} G_02085f50;

extern G_02085f50 *data_0216010c;
extern u32 func_02085110(u32);
extern void *func_02021f10(u32);

extern void func_02087f70(void);

#pragma push
#pragma opt_loop_invariants off
#pragma scheduling off

#pragma pop

/* Test whether the selected target or any party member needs HP/MP recovery. */
s32 func_02087cf4(s32 actionIndex, s16 targetIndex) {
 
 s32 zero = 0;
 s16 partyIndex = targetIndex;
 s32 recoveryNeeded = 1;
 u8 *character = func_02021f10(func_02085110(((u8 *)data_0216010c)[0x50dc]));
 s16 recoveryCondition = *(s16 *)((u8 *)data_0216010c + (actionIndex << 6) + 0x4878);
 if (recoveryCondition == MENU_RECOVERY_HP) {
  if (partyIndex == MENU_RECOVERY_ALL_TARGETS) {
   for (partyIndex = 0; partyIndex < ((u8 *)data_0216010c)[0x614]; partyIndex++) {
    character = func_02021f10(func_02085110((u8)partyIndex));
    if (((struct InventoryHealingCharacter *)character)->hp != ((struct InventoryHealingCharacter *)character)->maxHp + ((struct InventoryHealingCharacter *)character)->bonusHp) recoveryNeeded = zero;
   }
   if (recoveryNeeded == 1) return 0; else return 1;
  }
  character = func_02021f10(func_02085110(((u8 *)data_0216010c)[0x50de]));
  if (((struct InventoryHealingCharacter *)character)->hp == ((struct InventoryHealingCharacter *)character)->maxHp + ((struct InventoryHealingCharacter *)character)->bonusHp) recoveryNeeded = zero;
  return recoveryNeeded;
 }
 if (recoveryCondition == MENU_RECOVERY_MP) {
  if (partyIndex == MENU_RECOVERY_ALL_TARGETS) {
   for (partyIndex = 0; partyIndex < ((u8 *)data_0216010c)[0x614]; partyIndex++) {
    character = func_02021f10(func_02085110((u8)partyIndex));
    if (((struct InventoryHealingCharacter *)character)->mp != ((struct InventoryHealingCharacter *)character)->maxMp + ((struct InventoryHealingCharacter *)character)->bonusMp) recoveryNeeded = zero;
   }
   if (recoveryNeeded == 1) return 0; else return 1;
  }
  character = func_02021f10(func_02085110(((u8 *)data_0216010c)[0x50de]));
  if (((struct InventoryHealingCharacter *)character)->mp == ((struct InventoryHealingCharacter *)character)->maxMp + ((struct InventoryHealingCharacter *)character)->bonusMp) recoveryNeeded = zero;
  return recoveryNeeded;
 }
 return zero;
}

void func_02087e84(void) {
    func_02087f70();
}

extern u32 data_02155c3c;
extern G_02085f50 *data_0216010c;
extern u8 data_021485cc[8];
extern u8 data_021485d4[12];
extern u8 data_021485e0[16];
extern void *func_0210c594(u32, u32);
extern void func_020a9544(void *);
extern void *func_020a94b8(void *);
void func_02087e90(void) {
    /* Allocate menu text state and reload name, skill-name and skill-description tables. */
    G_02085f50 **menuState;
    data_0216010c->field_44 = func_0210c594(0x2c, data_02155c3c);
    if (data_0216010c->field_58 != NULL && *(void **)data_0216010c->field_58 != NULL) {
        func_020a9544(data_0216010c->field_58);
    }
    data_0216010c->field_58 = func_020a94b8(data_021485cc);
    menuState = &data_0216010c;
    if ((*menuState)->field_48 != NULL && *(void **)(*menuState)->field_48 != NULL) {
        func_020a9544((*menuState)->field_48);
        (*menuState)->field_48 = NULL;
    }
    data_0216010c->field_48 = func_020a94b8(data_021485d4);
    menuState = &data_0216010c;
    if ((*menuState)->field_4c != NULL && *(void **)(*menuState)->field_4c != NULL) {
        func_020a9544((*menuState)->field_4c);
        (*menuState)->field_4c = NULL;
    }
    data_0216010c->field_4c = func_020a94b8(data_021485e0);
}

