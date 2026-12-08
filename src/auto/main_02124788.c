/* 45 functions from 0x021241A4 to 0x021251A0 (main), found by ds-decomp. */
#include "common.h"
#include "texture_matrix_commands.h"

typedef struct { u32 f[6]; } Row24;
extern Row24 data_0215617c[];
extern u32 data_02156160[];
extern u16 data_02173170;
extern u32 data_02156150;
extern u32 data_02156154;
extern void func_021205ec(u32, void *, s32);
extern void (*data_02156130[8])(s32 *, u8 *);
extern void (*data_02156110[8])(s32 *, u8 *);

extern void func_02003c78(void);
extern void func_02002058(s32, s32);
extern s32 func_02001ff4(void);
extern void func_02124c78(void);
extern u32 func_02124cf8();
extern Row24 data_02156194, data_021561ac;
extern Row24 *data_02156168[];

extern int func_02124e60(void);

#pragma push
#pragma opt_strength_reduction off

#pragma pop

#pragma scheduling off

#pragma scheduling on

#pragma push
#pragma scheduling off

#pragma push
#pragma opt_register_coloring off
#pragma scheduling off
void func_02124788(s32 *__restrict arg0, u8 *__restrict arg1) {
    s32 ty = *(s32 *)(arg1 + 0x28);
    s32 sx = *(s32 *)(arg1 + 0x18);
    s32 sy = *(s32 *)(arg1 + 0x1c);
    s32 tx = *(s32 *)(arg1 + 0x24);
    s64 p1 = (s64)(-ty) * sy;
    s64 p2 = (s64)tx * sx;
    s32 h = *(u16 *)(arg1 + 0x2e);
    s32 w = *(u16 *)(arg1 + 0x2c);
    arg0[0] = sx;
    arg0[5] = sy;
    arg0[1] = 0;
    arg0[12] = (w * -(s32)(p2 >> 12)) << 4;
    arg0[13] = (-h * (sy + (s32)(p1 >> 12) - 0x1000)) << 4;
    arg0[4] = 0;
}
#pragma pop
