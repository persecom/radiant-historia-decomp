    extern s32 func_02022fb0(u8 *);
    extern void func_020de0a8(u8 *);
    u8 *new_var;
    extern void func_020da8a4(u8 *);
    s32 new_var3;
    u8 **new_var4;
    u8 *new_var2;
    extern void func_02060328(u8 *);
    extern void func_02025f84(u8 *, u16);
    extern void func_020c3020(void *);
    extern void func_020db7ec(u8 *);
    extern s32 func_0205b710(u8 *, s32);
    extern void func_020bfd78(s32, s32, u16, s32, s32, u8 *, u16, u16);
    extern void *func_020bff74(u16, u16);
    extern void *func_020d3fac(u8);
    extern void *func_02022558(u8 *, u16);
    extern void func_02025f38(void *, void *, s32);
    extern void func_020226ec(u8 *, u32);
    extern void func_020306f8(u8 *, u16, s16, s16, s16);
    extern void *func_020d3e60(u32);
    extern void *func_020de2a8(u8 *, u16, u8);
    extern s32 func_020db864(u8 *, u8 *, s32);
    extern void func_020da8c0(u8 *, s32);
    extern void func_02060560(u8 *);
    extern void actor_set_anim_state(void *, s32, s32);
    extern void func_0202bfa8(u8 *, s32);
    extern void func_02032ff8(u8 *, s32);
    extern void func_02022584(u8 *, u16, s8, s16, s16, s16, s16);
    extern void func_020263b4(void *, u32);
    extern void func_0202647c(u8 *, s32);
    extern void func_020d0a40(u16);
    extern s32 func_0202e930(void);
    extern u16 func_020d708c(s32, s32, s32, u32);
    extern void func_020d09d8(u8 *);
    extern void func_020dde88(u8 *);
    extern u32 gLcgState[3];
    extern u8 *data_02160204;
    extern u8 *data_02160244;
    extern u8 *data_02160a6c;
    extern u8 *data_02160a74;
    u8 *a;
    u8 *b;
    u8 *other;
    u8 *src;
    s16 active;
    u8 *dst;
    s32 result;
    s32 op;
    a = 0;
    b = 0;
    other = 0;
    src = 0;
    dst = 0;
    active = 0;
    result = 0;
    if (!arg1)
    {
      return 0;
    }
    if (mode == 0)
    {
      a = arg2;
      b = arg3;
      dst = *((u8 **) (((u8 *) b) + 0x118));
      if ((*((s32 *) (((u8 *) dst) + 0x70))) != 0)
      {
        active = 1;
      }
      src = *((u8 **) (((u8 *) a) + 0x118));
    }
    else if (mode == 1)
    {
      other = arg3;
      if (((u8 *) other)[0x44] != 0)
      {
        active = 1;
      }
    }
    else if (mode == 2)
    {
      if ((*((s32 *) (((u8 *) arg2) + 0x70))) != 0)
      {
        active = 1;
      }
      src = arg2;
      dst = arg3;
    }
    op = arg1[0];
    new_var = (u8 *)arg1;
    new_var2 = (u8 *)arg1;
    new_var3 = 0x96;
    new_var4 = (u8 **)arg2;
    if (new_var && new_var2 && new_var3 && new_var4) { func_02022fb0(new_var); }
    switch (op)
    {
#include "fn_0202318c_p2.inc"
/* disabled helper leftover from func_0202318c frame experiments; not included by the build */
