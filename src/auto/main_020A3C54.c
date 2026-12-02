/* 10 functions from 0x020A3814 to 0x020A47C8 (main), found by ds-decomp. */
#include "common.h"
extern void *func_0203be10(s32);
extern void func_0210fe1c(void *, u32, char *, s32);
extern void func_02108ffc(void);
extern void func_020a37f0(void *, void *, u32);
extern void func_0210e9e8(void *, s32, u32, void *);
extern void func_0210ea6c(void *, s32, u32, void *);

typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkc;
    u32 unk10;
    u32 unk14;
    u32 unk18;
} UnkStruct_020a3bbc;

extern void **data_0216012c;
extern void func_0203c168(void *);
extern void func_0210c5dc(void *);
extern void func_021098ac(void *);

typedef struct {
    u16 unk0;
    u16 unk2;
} UnkPair_021430cc;

typedef struct {
    void *unk0;
    u32 unk4;
    void *unk8;
    u32 unkc;
} UnkStruct_020a473c;

extern UnkPair_021430cc data_021430cc[5];
extern u32 data_02155c3c;
extern UnkStruct_020a473c *data_02160130;
extern char data_0214fe18[];
extern char data_0214fe38[];
extern char data_0214fe40[];
extern void *func_0210c594(s32, u32);
extern void *func_02109c60(char *, u32 *);
extern void func_02005e80(char *, const char *, ...);
extern u16 data_021430c8[2];
extern u8 *data_02160204;
extern void func_020a3ce8(s16 *);
extern void func_020a48d0(s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    u32 unk0, unk4, unk8, unkc, unk10, unk14, unk18;
} Fmt_020a3c54;

static inline void draw_quad_020a3d8c(s16 a0, s16 a1, s16 a2, s16 a3, s16 a4, s16 a5, s16 a6, s16 a7, s16 a8) {
    s16 buf[9];
    buf[0] = a0;
    buf[1] = a1;
    buf[2] = a2;
    buf[3] = a3;
    buf[4] = a4;
    buf[5] = a5;
    buf[6] = a6;
    buf[7] = a7;
    buf[8] = a8;
    func_020a3ce8(buf);
}

extern void func_0203be60(void *, u32, u32);
extern void func_021091b4(void);

#pragma push
#pragma optimization_level 3

#pragma push
#pragma optimize 3

#pragma push
#pragma optimization_level 3
#pragma scheduling off
#pragma opt_propagation off
void func_020a3c54(s32 arg0) {
    UnkStruct_020a3bbc *base = *(UnkStruct_020a3bbc **)((u8 *)*data_0216012c + 0x30);
    *(volatile u32 *)0x040004a8 = (base[arg0].unk4 >> 3) | (base[arg0].unk18 << 26) |
                                  0x40000000 | (base[arg0].unk10 << 20) |
                                  (base[arg0].unk14 << 23);
    *(volatile u32 *)0x040004ac = base[arg0].unkc >> (4 - (base[arg0].unk18 == 2));
    *(volatile u32 *)0x04000480 = 0x7fff;
}
#pragma pop
