/* 1 function from 0x02062578 to 0x020637E4 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 x, y; } Vec2_02062578;

extern u8 *data_02160244;
extern u8 *data_02160258;
extern u8 *data_02160a74;
extern volatile u32 gLcgState[3];
extern u8 *data_02160080;
extern u8 *data_02160a6c;
extern void func_020d3c98(s32);
extern void func_020a5ce4(void *);
extern void func_02062530(void);
extern void func_020d2e98(void);
extern void func_020d9ea8(s32, s32);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202b6ec(void);
extern void func_0202b754(void);
extern void func_0202b928(void);
extern void func_0202b864(void);
extern void func_020de888(void);
extern u8 *func_02032240(void);
extern s32 func_020d3160(s32, s32, s32, s32);
extern void func_02096504(void *, s32, u16, s32);
extern void func_020d91bc(s32);
extern u8 *func_02062568(void *);
extern void func_020223bc(void *, void *, s16);
extern u8 *func_020e1ccc(void *);
extern void func_020d9058(void *);
extern void func_020d907c(void *);
extern void func_020d2c8c(void *, s8);
extern void func_020d612c(s32, s32, s32);
extern void func_020de0a8(void *);
extern void func_020d9e08(s32);
extern u8 *data_0216011c;
extern u8 *data_02160090;
extern u8 *data_02160260;
extern const s16 gSinCosTable[];
extern s32 data_02151fcc;
extern s32 func_02062570(s32 *);
extern void actor_set_anim_state(void *, s32, s32);
extern void *func_020ddb90(u16);
extern void *func_020ddb00(u8);
extern void *func_020ddab4(u8);
extern void *func_020dda2c(u16);
extern void func_020d9090(void);
extern s32 func_0205a83c(void);
extern s32 func_020981fc(u16);
extern void func_020db56c(void);
extern void func_020d6048(s32);
extern void func_02031498(void);
extern void func_02031fbc(void *, s32, s32);
extern void func_020b52f4(u32);
extern void func_020db4fc(void);
extern void func_020637e4(void);
extern void func_0205b2ac(void);
extern s32 func_020db630(void);
extern void func_020db680(void);
extern void func_0210d27c(s32);
extern void func_020c3020(void *);
extern void func_020d0a40(s32);
extern void func_02032a1c(void);
extern s32 func_020d2e14(s32, s32);
extern void func_02030748(s32);
extern s32 func_020329a0(void);
extern void func_0205a8c8(void);
extern void func_0205b6bc(void);
extern void func_0205b4e0(void);
extern void func_0205b524(void);
extern void func_0205b01c(void);
extern void *func_020d3fac(u8);
extern void func_020e26f0(u32, s32, s32);
#pragma push
#pragma optimization_level 3
#pragma opt_register_coloring off
void func_02062578(void) {
#include "main_02062578_impl.h"
}
#pragma pop
