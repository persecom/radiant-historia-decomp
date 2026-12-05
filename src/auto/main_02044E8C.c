/* 16 functions from 0x020447A4 to 0x020451FC (main), found by ds-decomp. */
#include "common.h"
#include "field_transition_request.h"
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

/* Allocate the field transition request and select its ID from the saved runtime flags. */
void func_02044e8c(void) {
    data_021600b0[1] = (u32)func_0210c594(FIELD_REQUEST_SIZE, data_02155c3c);
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_ID) = FIELD_REQUEST_NORMAL_ID;
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FIELD_08) = 0;
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FIELD_10) = 0;
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_ACTIVE) = 1;
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FLAGS) = 0;
    if (*(u32 *)(data_02160200 + 0x15c) & 0x80000000) {
        *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FLAGS) |= 1;
        if ((*(u32 *)(data_02160200 + 0x160) & 1) == 0) {
            *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FLAGS) |= 2;
        }
    }
    *(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_ID) = (*(u32 *)((u8 *)data_021600b0[1] + FIELD_REQUEST_FLAGS) == 0) ? FIELD_REQUEST_NORMAL_ID : FIELD_REQUEST_SPECIAL_ID;
}

/* Free the field transition request and clear its stored pointer. */
void func_02044f48(void) {
    if (data_021600b0[1] != 0) {
        func_0210c5dc((void *)data_021600b0[1]);
        data_021600b0[1] = 0;
    }
}

u32 func_02044f70(void) {
    return data_021600b0[1];
}

/* Set special transition exit flags and start the player's exit motion. */
void func_02044f80(void) {
    u8 *request = (u8 *)func_02044f70();
    if (*(u32 *)(data_02160200 + FIELD_REQUEST_RUNTIME_FLAGS) & FIELD_REQUEST_SPECIAL_RUNTIME_FLAG) {
        *(u32 *)(request + FIELD_REQUEST_FLAGS) = 0;
        *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_EXIT_FLAGS;
    }
    func_0205a3cc(request);
}

/* Select the special field opening variant and initialize it unless setup is deferred. */
void func_02044fb0(u32 openingVariant, u32 deferOpening) {
    u8 *request = (u8 *)func_02044f70();
    if (*(u32 *)(data_02160200 + FIELD_REQUEST_RUNTIME_FLAGS) & FIELD_REQUEST_SPECIAL_RUNTIME_FLAG) {
        *(u32 *)(request + FIELD_REQUEST_FLAGS) = 0;
        *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_OPENING_FLAGS;
        if (openingVariant == 1) {
            *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_OPENING_VARIANT_1;
            if (deferOpening != 0) *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_DEFER_OPENING;
        } else if (openingVariant == 2) {
            *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_OPENING_VARIANT_2;
            if (deferOpening != 0) *(u32 *)(request + FIELD_REQUEST_FLAGS) |= FIELD_REQUEST_DEFER_OPENING;
        }
    }
    if (!(*(u32 *)(request + FIELD_REQUEST_FLAGS) & FIELD_REQUEST_DEFER_OPENING)) func_02059888();
}

extern void func_02045800(void);
#pragma push
#pragma optimization_level 3
