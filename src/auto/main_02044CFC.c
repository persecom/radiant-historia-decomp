/* 16 functions from 0x020447A4 to 0x020451FC (main), found by ds-decomp. */
#include "common.h"
extern u32 gLcgState[3];
extern u8 *data_0216009c;
extern u8 *data_02155984;
extern void func_02108c24(s32,s32);
extern void func_02077688(void);
extern void func_02044cfc(void);
extern void func_020a4c98(s32);
extern void func_020468b0(s32);
extern void func_02052904(s32);
extern void func_0207c124(void);
extern void func_0203d970(void *);
extern void func_0203df40(void *);
static inline u16 random_4487c(u16 max) {
 u32 seed=gLcgState[1]*gLcgState[0]+gLcgState[2];
 u32 value;
 gLcgState[0]=seed;
 value=seed>>16;
 if(max) value=(value*max)>>16;
 return value;
}
extern s32 data_02162870[2], data_02162868[2], data_02162814[2], data_02162884[2];
static inline s32 abs_4487c(s32 x) { return x < 0 ? -x : x; }
static inline s32 random_signed_4487c(u8 **obj) {
 if((*obj)[13]) return (s32)random_4487c((*obj)[13]*2)-(*obj)[13];
 return 0;
}
extern u8 *data_021600ac;
extern u8 *func_020f52dc(void *, s32, s32);
extern void func_020f5364(void *, void *);

extern u32 data_021600b0[3];
extern void *data_021600b8;
extern u8 *data_021600a8[2];

typedef struct {
    u32 a;
    u32 b;
    u32 c;
    u32 d;
    u32 e;
} S_02044a98;

extern S_02044a98 data_0213f2d0;
extern void func_0210c5dc(void *);
extern void linked_list_remove(void *, void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a9544(void *);
extern void func_020a9610(void *, u32, u32, u32, u32, u32);
extern void func_020a98ac(void *);
extern void func_020a98f4(void *);
extern void *func_02044aec(void *, u16);
extern u8 *data_02160200;
extern void *data_02155c3c;
extern void func_0205a3cc(void *);
extern void *func_0210c594(u32, void *);
extern void *func_0203be60(void *, void *, void *);
extern void func_021167f0(void *, void *);
extern void func_020ecaa4(void *);
extern void *func_020eca60(void);
extern void func_020ecd10(void *, u32, u32);
extern s16 data_02162908[2];
extern u8 *data_021600f0;
extern u32 data_0216bf84;
extern u8 *data_02160204;
extern u8 *gFieldMgr;
extern u32 func_02109754(u32);
extern void func_02059888(void);

extern u8 data_02146334[];

#pragma opt_peephole off

#pragma opt_peephole on

#pragma opt_propagation off

#pragma opt_propagation on
extern void func_020544d8(void *, s32);
extern void func_020a4c98(s32);

#pragma push
#pragma opt_lifetimes off
void func_02044cfc(void)
{
    s32 one = 1;
    s32 one2 = 1;
    s32 zero = 0;
    u8 *r6 = *(u8 **)(gFieldMgr + 0x40);
    u8 *node;
    s32 flag;

    if (r6 != NULL) {
        do {
            volatile s16 barrier = zero;
            u8 *base = data_02160204;
            flag = barrier;
            for (node = **(u8 ***)(base + 0x6c); node != NULL; node = *(u8 **)(node + 0xc)) {
                if (*(u16 *)(r6 + 0x90) == *(u16 *)(node + 4)) {
                    flag = one;
                    break;
                }
            }
            if (flag == 0) {
                u16 v = *(u16 *)(r6 + 0x8e);
                if (v > 100 && v < 700) {
                    *(u32 *)(r6 + 0x84) = *(u32 *)(r6 + 0x80);
                    *(u32 *)(r6 + 0x80) = (*(u32 *)(r6 + 0x80) & ~2) | 0x400;
                    func_020544d8(r6, one2);
                }
            }
            r6 = *(u8 **)(r6 + 0x13c);
        } while (r6 != NULL);
    }
    func_020a4c98(0);
    *(u32 *)(data_021600a8[1] + 0x10) = 10;
}
#pragma pop
/* Check whether player state and field blockers permit a field action. */
u32 func_02044dd0(void) {
    u8 *playerControl;
    u8 *player = data_021600a8[1];
    u8 *objectGroups = data_021600f0;
    u32 actionsEnabled = data_0216bf84;
    playerControl = *(u8 **)(player + FIELD_ACTION_PLAYER_CONTROL);
    u8 *group0 = *(u8 **)(objectGroups + 4);
    if (actionsEnabled != 1) return 0;
    if ((*(u32 *)(playerControl + FIELD_ACTION_CONTROL_FLAGS) & FIELD_ACTION_NEEDS_GROUP_0) && *group0 == 0) return 0;
    if (func_02109754(FIELD_ACTION_CHANNEL_MASK) == 1) return 0;
    switch (*(u32 *)(player + FIELD_ACTION_PLAYER_STATE)) {
    case 0: case 8:
        if (*(u8 *)(data_02160204 + FIELD_ACTION_SCENE_BLOCKED) != 0 || (*(u32 *)(playerControl + FIELD_ACTION_CONTROL_FLAGS) & FIELD_ACTION_CONTROL_BLOCKED)) return 0;
        return 1;
    default: return 0;
    }
}
