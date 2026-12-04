/* 58 functions from 0x0212E764 to 0x0212F760 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 words[9]; } Config_0212e860;
typedef struct { s32 ptr, len; } Buffer_0212f178;
static inline u32 stack_top_0212e860(u32 size,u32 base) { return ((size+3)&~3)+base; }
extern const u32 data_0214590c;
extern u8 data_02156e0c[], data_02156e4c[];
extern u32 data_0215ce00[], data_02156dd8;
extern Config_0212e860 data_02174500;
extern u8 data_02174548[],data_02174608[],data_021746c8[];
extern void func_021380bc(void *);
extern void func_021385d4(void);
extern void func_021383f4(void (*)(void),s32);
extern void func_02138408(void (*)(void),s32);
extern s32 func_02132ba4(void *,u32 *);
extern void func_0212e634(void),func_0212e670(void),func_0212e69c(void),func_0212e70c(void);
extern void func_020062d8(void *,void (*)(void),s32,u32,u32,u32);
extern const s16 data_02145088[], data_02145288[], data_02145488[], data_02145688[];
extern u32 data_02145910;
extern s32 data_02174798;
extern u8 data_02156e68[], data_02156eb8[], data_02156f08[], data_02156f38[], data_02156f3c[], data_02156f44[];
extern void func_021336a0(void);
extern void func_02133df8(void);

extern u32 data_02156f4c[4];
extern u8 data_0215a0d0[8];
extern u32 data_02174524[0x100];
extern u32 data_021744ec[5];
extern u32 data_021744d8[4];
extern s32 func_02138500(void);
extern void func_0213807c(void);
extern void func_0212eaa4(void);
extern void func_0213808c(void);
extern void func_02006510(s32);
extern void func_0212c4b8(s32);
extern void func_0212e860(void *);
extern u32 func_0212ea54(void);
extern void func_02013878(void *, s32, u32);
extern void func_0212f178();
extern u32 data_02145914[];

typedef struct {
    u8 pad[0x24];
    s32 (*method)(void *, s32);
} Unk_0212f038;

typedef struct {
    u8 pad[0x24];
    s32 (*method)(void *, s32);
} Vtable_0212f038;

extern void func_021383cc(void);
/* Run SVM server callbacks until shutdown, invoking the startup callback once. */
void func_0212e764(void) {
    while (data_02174524[SVM_WORKER_RUNNING] == 1) {
        if (func_02138500() == 0) {
            func_0213807c();
            if (data_021744d8[SVM_STARTUP_CALLBACK_CALLED] == 0) {
                data_021744d8[SVM_STARTUP_CALLBACK_CALLED] = 1;
                func_0212eaa4();
            }
            func_0213808c();
            func_02006510(0);
        }
        data_02174524[SVM_WORKER_LOOP_COUNT]++;
    }
    data_02174524[SVM_WORKER_STOPPED] = 1;
}

void func_0212e7e4(void) {
    func_021383cc();
}

s32 func_0212e7f0(u32 threadMode, void *threadConfig) {
    /* Select the SVM execution mode and initialize service threads when requested. */
    s32 success = 1;
    data_02174524[SVM_THREAD_MODE] = threadMode;
    __clear(data_021744ec, SVM_INITIALIZATION_RESET_BYTES);
    if (threadMode <= SVM_NONTHREADED_MODE_MAX) {
        func_0212c4b8(success);
        return success;
    }
    if (threadMode == SVM_THREADED_MODE)
        func_0212c4b8(SVM_THREADED_MODE);
    func_0212e860(threadConfig);
    return success;
}

void func_0212ea64(void);
void func_0212ea90(void);
void func_0212e764(void);
#pragma push
#pragma optimization_level 4
