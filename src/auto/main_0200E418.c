/* 25 functions from 0x0200D63C to 0x0200E5E8 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u8 pad0[4]; void (*callback)(s32,s32,s32); u8 pad8[8]; u16 f10, f12; u8 *entries; u16 count; u8 pad1a[0x1a]; u16 f34, f36; volatile u16 f38, f3a; } State0200dcd4;

extern u8 data_0215f000[];
extern s32 data_0215f01c[];
typedef struct { u16 x,y,z,w; } Coord0200e138;
extern s32 func_0200a6e4(s32,u32,s32);
static inline s32 Send0200dcd4(u32 a, u32 b) {
 if(func_0200a6e4(6,(b&255)|0x02000100,0)<0) return 0;
 if(func_0200a6e4(6,a|0x01010000,0)<0) return 0;
 return 1;
}
extern u8 data_0215efa0[];
extern u32 data_0215effc;
extern void func_0200b988(void *, void *, u32, u32, u32);
extern void func_0200d63c();
extern void func_0200bc24(void);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_0200d868(void);
extern s32 func_0200df4c(void *, u16, u16, u8, u8, u16, u16, u8, u8);
typedef struct {
    u16 x;
    u16 y;
    u16 touch;
    u16 validity;
} TPData0200dddc;
extern void func_0200dddc();
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);
extern u8 data_0215f03c[];
extern void func_0200e320(u32);
extern void func_0200e418(u32, u32, u32);
extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern void func_0200e974(u32);

extern u32 data_0215ef98[];
extern u8 data_02145c0c[];
extern u8 data_02145c10[];
extern void func_0200f858(void);
extern u32 func_02005df8(void);
extern void func_0200b594(void *);
extern void func_0200b5b8(void *, void *, s32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern void func_0200d4e0(void *, void *, s32);
extern void func_0200d3f4(void *, u32, u32, u32, u32, u32, void *, void *);
extern void func_0200d634(void *);
extern void func_0200b178(void *);
extern void func_0200d5a0(void);
extern void func_0200d558(void);
extern void func_0200d610(void);
extern void func_0200d624(void);
extern void func_0200d62c(void);

s32 func_0200a6e4(s32,u32,s32);
#pragma opt_propagation off

#pragma opt_propagation on

#pragma optimization_level 3

#pragma optimization_level 4

extern s32 func_0200df4c(void *, u16, u16, u8, u8, u16, u16, u8, u8);
extern void func_0200e138(u32, u32);
extern u32 data_0215f068;
extern u32 data_02145c18;
extern s32 func_0200818c(void);
extern s32 func_02008180(void);
extern void func_0200a75c(void);

#pragma push
#pragma opt_dead_assignments off
void func_0200e418(u32 fifoTag, u32 responseWord, u32 fifoError)
{
  /* Complete a power-manager FIFO request and store a returned register value. */
  u32 responseCommand = ((responseWord & 0x7f00) << 8) >> 16;
  u16 result = (u16)(responseWord & 0xff);
  if (fifoError != 0)
  {
    func_0200e320(((responseCommand == 0x61) || (responseCommand == 0x62)) ? (1) : (2));
    return;
  }
  switch (responseCommand)
  {
    case 0x61:
    {
      u8 *registerResult = *((u8 **) (data_0215f03c + PM_REGISTER_RESULT));
      if (registerResult)
      {
        *((u16 *) registerResult) = result;
      }
      result = 0;
      break;
    }
    case 0x60:
      result = 0;
      break;
    case 0x62:
      break;
    case 0x63:
      *((u32 *) (data_0215f03c + 0xc)) = 1;
      break;
  }
  func_0200e320(result);
}
#pragma pop
extern s32 func_02008128(void);
extern void func_0200813c(s32);
extern void func_0200e974(u32);
/* Reserve the power-manager command slot and send its FIFO words with interrupts disabled. */
s32 func_0200e4a0(u32 *commandWords, s32 wordCount, u32 registerResult, u32 callback, u32 callbackArgument) {
    s32 interruptState = func_02008128();
    if (*(u32 *)(data_0215f03c + PM_COMMAND_BUSY) != 0) {
        func_0200813c(interruptState);
        return 1;
    }
    *(u32 *)(data_0215f03c + PM_COMMAND_BUSY) = 1;
    *(u32 *)(data_0215f03c + PM_REGISTER_RESULT) = registerResult;
    *(u32 *)(data_0215f03c + PM_COMPLETION_CALLBACK) = callback;
    *(u32 *)(data_0215f03c + PM_COMPLETION_ARGUMENT) = callbackArgument;
    {
        s32 wordIndex;
        for (wordIndex = 0; wordIndex < wordCount; wordIndex++) {
            func_0200e974(commandWords[wordIndex]);
        }
    }
    func_0200813c(interruptState);
    return 0;
}
