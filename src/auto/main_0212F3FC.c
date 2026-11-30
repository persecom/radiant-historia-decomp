/* 58 functions from 0x0212E764 to 0x0212F760 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 words[9]; } Config_0212e860;
typedef struct { s32 ptr, len; } Buffer_0212f178;
typedef struct { s32 f0, f4, f8, fc, f10; } S_0212f3fc;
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

void func_0212ea64(void);
void func_0212ea90(void);
void func_0212e764(void);
#pragma push
#pragma optimization_level 4

#pragma push
#pragma optimization_level 2

#pragma pop

extern u32 data_021744d8[4];

extern void func_02134748(void);

extern void func_021347e8(void);

extern void func_0213473c(void);

extern void func_02134908(void);

extern void func_021359e4(void *);
extern void func_02134b34(void *);

extern void func_02134c00(void);

extern s32 func_02134cb4(void *, void *, s32);

extern void func_02134efc(void);

extern void func_02134f18(void);

extern void func_02134f34(void);

extern void func_0213551c(void);

extern void func_02135558(void);

extern void func_02135564(void);

extern void func_02135650(void);

extern void func_02135698(void);

extern void func_02135724(void);

extern void func_02135730(void);

extern void func_02135744(void);

extern void func_0213575c(void);

#pragma opt_common_subs off

#pragma opt_common_subs on

void func_0212f384(s32 *, s32, s32 *, s32 *);

extern void func_0212f178();
extern u32 data_02145914[];
#pragma push
#pragma opt_lifetimes on

#pragma push
#pragma opt_schedule off
s32 func_0212f3fc(u8 *arg0, s32 arg1) {
    s32 rem;
    s32 result;
    if (*(s32 *)(arg0 + 0xc) < arg1) {
        func_0212f178(arg0);
    }
    if (arg1 > *(s32 *)(arg0 + 0xc)) {
        *(s32 *)(arg0 + 0x10) += *(s32 *)(arg0 + 0xc);
        *(s32 *)(arg0 + 0xc) = 0;
        return 0;
    }
    rem = *(s32 *)(arg0 + 0xc) - arg1;
    result = data_02145914[arg1] & (*(s32 *)(arg0 + 8) >> rem);
    *(s32 *)(arg0 + 0xc) = rem;
    *(s32 *)(arg0 + 0x10) += arg1;
    return result;
}
#pragma pop
void *func_0212f468(void *arg0) {
    return *(void **)((u8 *)arg0 + 0x10);
}

BOOL func_0212f470(u8 *arg0) {
    void *obj = *(void **)(arg0 + 4);
    Unk_0212f038 *vtbl = *(Unk_0212f038 **)obj;
    BOOL one = TRUE;
    if (vtbl->method(obj, one) == 0 && *(u32 *)(arg0 + 0xc) == 0 && *(u32 *)(arg0 + 0x24) == 0) {
        return one;
    }
    return 0;
}

s32 func_0212f4b0(void *arg0) {
    u32 a;
    u32 v;
    a = (u32)func_0212f468(arg0) & 7;
    if (a != 0) {
        func_0212f3fc(arg0, 8 - a);
    }
    v = func_0212f3fc(arg0, 12);
    while (func_0212f470(arg0) == 0) {
        if ((v & 0xfff) == 0xfff) {
            return 1;
        }
        if (v == 0x8001000c) {
            return 2;
        }
        v = func_0212f3fc(arg0, 4) | (v << 4);
    }
    return -1;
}

extern u32 data_0217479c;
extern u32 data_02174524[0x100];
extern u32 data_021744ec[5];
extern s32 func_02138500(void);
extern void func_0213807c(void);
extern void func_0212eaa4(void);
extern void func_0213808c(void);
extern void func_02006510(s32);
extern void func_0212c4b8(s32);
extern void func_0212e860(void *);
void func_0212f548(u32 arg0) {
    data_0217479c = arg0;
}

s32 func_0212f558(void *arg0, u32 *arg1) {
    *arg1 = data_0217479c;
    return 0x1e;
}

extern u32 data_021747a0[3];
s32 func_0212f570(void) {
    data_021747a0[1]++;
    return 0;
}

s32 func_0212f58c(s8 *buf, s32 len, s16 *out1, s16 *out2, s16 *out3) {
int i; s16 a,b,c;
if(data_021747a0[1]==0)func_0212f570();
*out1=0;*out2=0;*out3=0;
if(!buf && len<=0)return 0;
a=data_02145288[0];
for(i=0;i<len;i++)a=data_02145088[(a*data_02145088[buf[i]+128])%1024];
b=data_02145488[0];
for(i=0;i<len;i++)b=data_02145088[(b*data_02145088[buf[i]+128])%1024];
c=data_02145688[0];
for(i=0;i<len;i++)c=data_02145088[(c*data_02145088[buf[i]+128])%1024];
*out1=a;*out2=b;*out3=c;return 0;
}

s32 func_0212f6e4(void *arg0, void *arg1, void *arg2) {
    if (*(u32 *)((u8 *)data_021747a0 + 4) == 0) {
        func_0212f570();
    }
    func_0212f58c(data_0215a0d0, 6, arg0, arg1, arg2);
    return 0;
}

extern void func_0212f548(u32);
void func_0212f738(u32 arg0) {
    func_0212f548(arg0);
}

extern u32 data_021747a0[3];
void func_0212f744(s32 arg0) {
    *(s32 *)((u8 *)data_021747a0 + 8) = arg0;
}

extern void func_0213234c(void);
void func_0212f754(void) {
    func_0213234c();
}

