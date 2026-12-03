/* 6 functions from 0x020D655C to 0x020D708C (main), found by ds-decomp. */
#include "common.h"

extern const char data_021513a8[];
extern u8 *data_02160204;

extern void func_02005e80(char *, const char *, ...);
extern void *func_021092d8(char *);
extern s32 func_02092994(void *, s32);
extern void func_020bd2fc(u32, u16, u8, u8);
extern void func_021093b0(void *);
extern void func_020bd574(void);

/* Identify actor/motion pairs that suppress the target-851 attached battle effect. */
s32 func_020d655c(u8 *actor, u8 *action)
{
  int actorId = *((u16 *) (actor + 0x8e));
  switch (actorId)
  {
    case 1:
      switch (*((u16 *) (action + 0x18)))
    {
      case 7:
      case 0xa:
      case 0x18:
        return 1;
    }
      break;
    case 0x15:
      if ((*((u16 *) (action + 0x18))) == 4)
    {
      return 1;
    }
      break;
    case 0x51:
      switch (*((u16 *) (action + 0x18)))
    {
      case 3:
      case 0xa:
      case 0xb:
      case 0xc:
      case 0xe:
      case 0x12:
      case 0x15:
        return 1;
    }
      break;
    case 0x1f:
    case 0x20:
      switch (*((u16 *) (action + 0x18)))
    {
      case 2:
      case 4:
      case 6:
      case 7:
      case 0xe:
      case 0xf:
      case 0x14:
        return 1;
    }
      break;
    case 0x29:
      if ((*((u16 *) (action + 0x18))) == 0x12)
    {
      return 1;
    }
      break;
    case 0xb:
      switch (*((u16 *) (action + 0x18)))
    {
      case 2:
      case 9:
      case 0x15:
        return 1;
    }
      break;
    case 0x5b:
      if ((*((u16 *) (action + 0x18))) == 0xb)
    {
      return 1;
    }
      break;
  }
  return 0;
}
