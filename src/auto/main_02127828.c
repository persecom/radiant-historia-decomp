/* 40 functions from 0x02126F50 to 0x02127E74 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"
static inline void init_playback_02127ad0(u8 *obj) {
    *(s16 *)(obj + 0x46) = 0;
    obj[0x6c] = 1;
    *(s32 *)(obj + 0x54) = 0;
    *(s32 *)(obj + 0x58) = 0;
    *(s32 *)(obj + 0x5c) = 0;
    *(s16 *)(obj + 0x60) = 0;
    *(s32 *)(obj + 0x64) = 0;
    *(s16 *)(obj + 0x68) = 0;
    *(s16 *)(obj + 0x6a) = 0;
    obj[0x6d] = 1;
    obj[0x72] = 0;
    *(s32 *)(obj + 0x88) = 0;

}

extern void func_0212a9f4(void);
extern void func_0212a9f8(void);

extern u8 data_0215665c[60];
extern void *func_02127dec(void *, s32);
extern void *func_02127a9c(void *, void *, s32);
extern void *func_02127ad0(void *, void *, s32);
extern void func_02127e58(void *);
extern void func_0212c3b0(void *);
extern void func_021277f4();
extern void func_02126c20(void *);
extern void func_02127600(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];
extern void (*data_02173428[])(void *);
extern void func_02127e74(void *);

extern void func_02127600(void *);
extern double func_0201e690(double);
extern double func_0201e518(double);
extern double func_0201dea0(double);
extern double func_0201e69c(double);
extern double func_0201e6b4(double);
extern double func_0201e6c0(double, double);

#pragma push
#pragma optimization_level 4

#pragma pop

extern void func_0212789c();
extern void func_02126c20(void *);
extern u8 data_021565f0[52];
extern u8 data_02156624[56];

extern void func_02139bbc(void *);
extern void func_021278d8();
extern void func_02127988();
extern void func_02127904(void *, u32, s32);
extern void func_021279b4(void *, u32, s32);
extern void func_0212824c(void *);

extern void func_0212879c(void *);
extern void func_021287d0(void *);

extern s32 func_021282cc(void *);
extern void func_021284bc(void *, s32);

extern s32 func_02128530(void *);

extern void func_0212869c(void *);

extern u8 data_02145040[];
extern u8 data_02156698[48];
extern void func_0212bda8(void *);
extern void func_02132bf8(void *, s32, void *);
extern void func_02128880();

extern void *func_02013858(void *, const void *, s32);

extern void func_02127828(void *, void *, s32, s32);
extern void func_021278c0(void *, void *);

#pragma push
#pragma optimization_level 4

#pragma push
#pragma opt_common_subs off
void func_02127828(void *playback, void *filename, s32 rangeStart, s32 rangeLength)
{
  /* Stop ADXT playback and prepare a copied filename with its requested input range. */
  u8 *playbackBytes;
  u8 *rangeLengthField;
  if ((playback == NULL) || (filename == NULL))
  {
    func_0212bda8(data_02156698);
    return;
  }
  func_0212824c(playback);
  func_02132bf8(*((void **) (((u8 *) playback) + ADXT_FILENAME_BUFFER)), ADXT_FILENAME_BUFFER_BYTES, filename);
  playbackBytes = (u8 *) playback;
  *((void **) (playbackBytes + ADXT_ACTIVE_FILENAME)) = *((void **) (playbackBytes + ADXT_FILENAME_BUFFER));
  *((s32 *) (playbackBytes + 0xb4)) = 0;
  *((s32 *) (((u8 *) playback) + 0xb8)) = rangeStart;
  rangeLengthField = ((u8 *) playback) + 0xbc;
  *((s32 *) rangeLengthField) = rangeLength;
  *(((u8 *) playback) + 1) = 1;
  *(((u8 *) playback) + 0xa8) = 1;
  *(((u8 *) playback) + 2) = 0;
  func_02128880(playback, 0);
}
#pragma pop
