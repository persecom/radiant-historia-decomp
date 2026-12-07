/* 4 functions from 0x020D708C to 0x020D7E7C (main), found by ds-decomp. */
#include "common.h"
extern u8 *func_0202fb50(s32,s32);
extern void func_0202fad8(void*);
extern s32 func_02092a28(void*,void*);
extern char data_021513f4[],data_0215141c[],data_02151420[],data_02151428[];
extern u32 data_02155c3c;
extern u8 *data_02160a6c;
extern void *func_02092a40(void*,s32);
extern s32 func_02092a70(void*,s32);
extern u8 *func_02065298(void*,u16,s32,s32,void*);
extern u32 func_020deaf0(void*,s32,s32);
extern u8 *func_0202e548(u8);
extern u8 *func_0210c594(s32,u32);
extern void func_02022fb0(void*);
extern void func_02030878(void*,void*,void*,u32,u32,s32);
extern void func_0202c7d8(s8);
extern void func_02064c80(void*);
extern u8 *func_020ddbcc(u16);
extern void func_0202e874(void*);
extern u32 func_0202e98c(u8,s16);
extern u8 *func_020dce1c(s32,s32,s32);
extern void *func_020ddc44(u16);
extern void *func_020de160(void);
extern void func_020de190(void*,u16);
extern void func_020ddd5c(void*);
extern void actor_set_anim_state(void*,s32,s32);
extern void *func_020d413c(void);
extern void *func_02064be8(void);
extern void *func_02026e40(u16);
extern void *func_02026548(void);
extern void func_021167f0(void*,void*);
extern void linked_list_remove(void*,void*);
extern char data_02151454[],data_0215147c[],data_02151484[];
extern char data_0215142c[];
extern u32 gLcgState[3];
extern void func_02005e80(void *, const char *, ...);
extern void *func_021092d8(void *);
extern int func_02092ab0(void *, int);
extern int func_02092994(void *, int);
extern void func_02109444(void *);
extern void func_021093b0(void *);

extern void *func_02021f10(u32);
#pragma optimization_level 4

extern s32 func_02092a28(void *,void *);
extern s32 func_021094a4(void *,void *);
extern u8 *func_0202fb50(s32,s32);
extern void func_0202fad8(void *);
#pragma optimization_level 3

#pragma push
#pragma opt_deadcode off
s32 func_020d7c8c(u16 areaId,s32 setupId,s8 rowKind,s16 groupId,u16 entryIndex,s16 *entryParameter,s32 *sourceLine) {
 /* Find an enemy setup entry, return its unit value, and report its parameter and CSV line. */
 char csvPath[64];
 s32 zero;
 u8 *setupCsv;
 s32 searching;
 s32 matchingEntries;
 s32 rowKey;
 s32 setupValue;
 s32 unitId;
 func_02005e80(csvPath,data_02151454,areaId,setupId);
 setupCsv=func_021092d8(csvPath);
 unitId=-1;
 rowKey=0;
 matchingEntries=0;
 *entryParameter=-1;
 searching=1;
 while(rowKey<512) {
 while(searching) {
 zero=0;
 rowKey=func_02092ab0(setupCsv,rowKind);
 if(rowKey!=-1) {
 if(groupId==(u16)func_02092994(setupCsv,zero)) {
 if(func_02092a28(((CsvReader *)setupCsv)->cur,data_0215147c)) {
 if(entryIndex==matchingEntries) {
 setupValue=99;
 searching=zero;
 rowKey=513;
 *sourceLine=func_021094a4(setupCsv,((CsvReader *)setupCsv)->cur);
 }
 } else if(func_02092a28(((CsvReader *)setupCsv)->cur,data_02151484)) {
 if(entryIndex==matchingEntries) {
 setupValue=99;
 searching=zero;
 rowKey=513;
 *sourceLine=func_021094a4(setupCsv,((CsvReader *)setupCsv)->cur);
 }
 } else {
 s32 entryUnitId=func_02092994(setupCsv,zero);
 if(entryIndex==matchingEntries) {
 unitId=entryUnitId;
 *entryParameter=func_02092994(setupCsv,zero);
 *entryParameter=func_02092994(setupCsv,zero);
 searching=zero;
 *sourceLine=func_021094a4(setupCsv,((CsvReader *)setupCsv)->cur);
 rowKey=513;
 }
 }
 matchingEntries++;
 }
 } else {
 rowKey=513;
 searching=0;
 }
 if(rowKey<512)func_02109444(setupCsv);
 }
 }
 if(setupCsv)func_021093b0(setupCsv);
 if(unitId!=-1 && unitId>100) {
 u8 *unit=func_0202fb50(unitId,1);
 setupValue=unit[0x54];
 if(unit)func_0202fad8(unit);
 }
 return setupValue;
}
#pragma pop
