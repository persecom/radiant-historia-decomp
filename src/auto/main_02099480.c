/* 2 functions from 0x02098A28 to 0x020996E0 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 slot, value, gain, bonus; s16 level; } InitProgress_02098a28;
extern void func_0209a8d0(void),func_0209a548(void),func_020988c0(void);
extern u8 *func_020bd438(u32),*func_0209c888(s32,u32),*func_0209c14c(u32);
extern void *func_020a8604(s32,s32);
extern u32 data_02162830,data_02162834[],data_0216281c,data_02162820,data_0216bf84;
extern u32 data_02155c3c;
extern u8 data_021488d0[],data_021488d8[];
extern void *func_0210c594(u32,u32);
extern void *func_0209c0d0(void);
extern void *func_020a94b8(void *);
extern void *func_020a84b8(s32,s32);
extern void func_020eaaa0(s32),func_020f25b0(s32);
extern void func_020996e0(void),func_020996e4(void),func_020996e8(void);
extern u8 *data_02160120, *data_02160204;
extern u32 data_02162858[2], data_02162854;

extern void func_020a2c20(void);
extern void func_0210f6d4(void);
extern void func_020a31c8();
extern void func_020a2dd0(void);
extern void func_020a2e64(void);
extern void func_020eb180(u32, u32);
extern s32 func_020bd490(s32, u32);
extern void func_0209c510(u32, u8);
extern u8 *func_02021f10(s32);
extern u32 data_02162854;
extern u32 data_02162858[2];
extern u32 data_02160a6c;
extern u32 data_021488c4[3];
#pragma push
#pragma opt_common_subs off
#pragma opt_loop_invariants off

#pragma pop

void func_02099480(void) {
    /* Tear down battle results, release its owned UI resources, and restore scene state. */
s32 zero; u8 *entry; s32 resourceIndex;
func_020eaacc();func_020f25dc();func_020a3b84();func_02112ed8();func_020a2e24();
zero=0; func_020eb344(zero,zero);func_020dcca4();
if(data_02160120) {
func_0209c0fc(*(void **)(data_02160120+BATTLE_RESULTS_ENTRY_LIST)); *(s32 *)(data_02160120+BATTLE_RESULTS_ENTRY_LIST)=zero;
while((entry=*(u8 **)(data_02160120+BATTLE_RESULTS_PARTY_ENTRIES))!=0) {
u8 *widget;
func_0209c920(entry);linked_list_remove(data_02160120+BATTLE_RESULTS_PARTY_ENTRIES,entry);
widget=*(u8 **)(entry+BATTLE_RESULTS_PARTY_WIDGET); (*(void (**)(void *))(widget+UI_WIDGET_DESTROY_CALLBACK))(widget);
if(entry) func_0210c5dc(entry);
}
while((entry=*(u8 **)(data_02160120+BATTLE_RESULTS_LIST_708))!=0) {
linked_list_remove(data_02160120+BATTLE_RESULTS_LIST_708,entry); if(entry) func_0210c5dc(entry);
}
for(resourceIndex=0;resourceIndex<BATTLE_RESULTS_WIDGET_COUNT;resourceIndex++) {
u8 *widget=*(u8 **)(data_02160120+BATTLE_RESULTS_WIDGETS+4*resourceIndex);
if(widget) { (*(void (**)(void *))(widget+UI_WIDGET_DESTROY_CALLBACK))(widget); *(s32 *)(data_02160120+BATTLE_RESULTS_WIDGETS+4*resourceIndex)=zero; }
}
for(resourceIndex=0;resourceIndex<BATTLE_RESULTS_PANEL_COUNT;resourceIndex++) {
func_020a9544(*(void **)(data_02160120+BATTLE_RESULTS_PANELS_A+4*resourceIndex));
func_020a9544(*(void **)(data_02160120+BATTLE_RESULTS_PANELS_B+4*resourceIndex));
}
func_020a9544(*(void **)(data_02160120+BATTLE_RESULTS_MAIN_PANEL));
while((entry=*(u8 **)(data_02160120+BATTLE_RESULTS_REWARD_ENTRIES))!=0) {
linked_list_remove(data_02160120+BATTLE_RESULTS_REWARD_ENTRIES,entry); if(entry) func_0210c5dc(entry);
}
func_020a9544(*(void **)(data_02160120+BATTLE_RESULTS_PANEL_794));
func_020a9544(*(void **)(data_02160120+BATTLE_RESULTS_PANEL_798));
{u8 *widget=*(u8 **)(data_02160120+BATTLE_RESULTS_WIDGET_79C); (*(void (**)(void *))(widget+UI_WIDGET_DESTROY_CALLBACK))(widget);}
{u8 *widget=*(u8 **)(data_02160120+BATTLE_RESULTS_WIDGET_7A0); (*(void (**)(void *))(widget+UI_WIDGET_DESTROY_CALLBACK))(widget);}
{u8 *widget=*(u8 **)(data_02160120+BATTLE_RESULTS_WIDGET_7A4); (*(void (**)(void *))(widget+UI_WIDGET_DESTROY_CALLBACK))(widget);}
func_0210da14(data_02160120);func_0210dbe8(data_02160120+BATTLE_RESULTS_TASK_14);func_0210dba0(data_02160120+BATTLE_RESULTS_TASK_28);
if(data_02160120) {func_0210c5dc(data_02160120);data_02160120=0;}
}
func_0210e290(zero);
data_02162858[0]=zero;data_02162854=zero;
data_02160204[BATTLE_RESULTS_SAVED_FLAG]=zero;*(u16 *)(data_02160204+BATTLE_RESULTS_SAVED_142)=zero;*(u16 *)(data_02160204+BATTLE_RESULTS_SAVED_144)=zero;
func_0210f138();
}
