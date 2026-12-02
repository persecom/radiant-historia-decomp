/* 25 functions from 0x0210A7E4 to 0x0210B7A4 (main), found by ds-decomp. */
#include "common.h"
typedef struct { u32 flags; u8 pad4[0x30]; u32 field34, field38; } Header_0210b4cc;
static inline void Set34_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field34=value;
if(!p->field38)p->flags &= ~1;
}
static inline void Set38_0210b4cc(Header_0210b4cc *p, u32 value) {
p->field38=value;
if(!p->field38)p->flags &= ~1;
}
extern u8 data_02155c00[];
extern void (*data_02156154)(u32);
extern void func_02005e80(void *,void *,...);
extern void *func_0210ab44(void *,s32,s32);
extern u32 func_0210f20c(void *,u32,u32,u32);
extern void func_0210e3dc(void);
extern s32 func_0211860c(void *,s32);
extern u32 func_02118600(void *,s32);

extern u8 data_02155c08[8];
extern u8 data_02155c10[8];
extern void *data_0215615c;
extern void func_0210c5dc(void *);
extern void *func_02109b14(s32, s32);
extern s32 func_02109f84(void *);
extern s32 func_02117774(void *, void *);
extern s32 func_021178d4(void *, void *);
extern void *func_02117904(void *, u32);
extern void *func_0210eb98(void *, s32);
extern s32 func_0210f3ec(void *, s32);
extern void *func_0210a7b4(void);
extern s32 func_0210a7e4(void *, s32, s32);
extern void func_0210f3ac(void *, void *, s32);
extern u32 data_02155c3c;
extern void *func_0210c518(u32, u32);
void func_0210b0ac(u8 *);
extern void func_0210b848(void *);
extern void func_02006dc4(u32, u32);
extern u32 *func_0210a4b4(void);
extern u32 *func_0210a4c0(void);
extern void func_0211883c(void *, u32, s32, u32);
extern void func_02118624(void *, u32, s32, u32);
extern s32 func_02117878(void *, u32 *);
extern void func_02118d0c(void *, u32, s32, s32, u32);
extern void func_02118c14(void *, s32, s32, u32);
extern void func_02008e68(s32, void *, u32);
extern void func_0210afcc(void *);
extern void func_021167ac(void *, s32);
extern void func_0210dae0(void *);
extern u32 data_02155c18[];
extern u8 data_02162618[];
extern u8 data_02162624[];
extern u8 data_02162648[];
extern void func_02120bb0(void *);
static inline void call_bb0_0210b27c(u8 *field, void *data) { func_02120bb0(data); }
extern u8 *func_02120fe4(s32, s32);
extern u8 *func_02120b8c(void *, u8 *, u32);

typedef struct {
    u16 bit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 bit4 : 1;
    u16 bit5 : 1;
    u16 bit6 : 1;
    u16 bit7 : 1;
    u16 bit8 : 1;
    u16 pad9 : 7;
} Flags_0210afcc;

typedef struct {
    u8 pad[0x80];
    u16 arr[0x10];
    u16 pad_a0;
    u16 unkA2;
    Flags_0210afcc flags;
} Unk_0210afcc;
typedef struct { u8 pad[0x100]; Unk_0210afcc sub; } Unk_0210b300;

extern void func_0210b300();
extern u8 data_02170248[];
extern void func_02120754(void *,s32,s32,u32);
extern void func_021205ec(u32,const void *,u32);
extern void func_0211e078(void *);
s32 func_0210a7e4(void *arg0,s32 arg1,s32 arg2) {
void *allocation; u32 *p=arg0; u32 zero; u32 *info; u32 extra; u32 size; u8 name[256];
func_02005e80(name,data_02155c00,arg1);
zero=0;info=0;extra=0;
allocation=func_0210ab44(&info,(s32)name,(s32)&size);
if(!allocation)return zero;
if(!func_02117878(allocation,&extra))extra=zero;
func_02006dc4(info[3],info[2]);
if(arg2==0) {
p[5]=func_0210f20c(name,(size+3)&~3,size<=8,zero);
if(p[5]==0) {
data_02156154(p[5]);
if(allocation)func_0210c5dc(allocation);
return 0;
}
p[6]=(u16)p[5]*8;
func_0210e3dc();
if(extra)func_02118d0c(info,extra,p[6],zero,(u32)p);
else func_02118c14(info,p[6],zero,(u32)p);
if(func_0211860c(p,zero))p[7]=func_02118600(p,zero);
} else {
if(extra)func_02118d0c(info,extra,0,arg2,(u32)p);
else func_02118c14(info,0,arg2,(u32)p);
}
if(allocation)func_0210c5dc(allocation);
return 1;
}

void *func_0210a984(s32 arg0) {
    void *r5 = func_0210f3ec(func_0210eb98(data_02155c08, arg0), 1);
    if (r5 == NULL) {
        r5 = func_0210a7b4();
        if (r5 == NULL) {
            return NULL;
        }
        if (!func_0210a7e4(r5, arg0, 0)) {
            if (r5 != NULL) {
                func_0210c5dc(r5);
            }
            return NULL;
        }
        func_0210f3ac(func_0210eb98(data_02155c10, arg0), r5, 1);
        *(s32 *)((u8 *)r5 + 0x20) = 1;
    }
    return r5;
}

void func_0210aa14(void *arg0) {
    void *p;
    if (arg0 == NULL) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x20) != 0) {
        return;
    }
    p = *(void **)((u8 *)arg0 + 0x14);
    if (p != NULL) {
        ((void (*)(void *))data_0215615c)(p);
    }
    if (arg0 != NULL) {
        func_0210c5dc(arg0);
    }
}

void *func_0210aa5c(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_021178d4(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x4e534352) + 8;
        }
    }
    return p;
}

void *func_0210aad0(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_02117774(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x43484152) + 8;
        }
    }
    return p;
}

void *func_0210ab44(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_0211783c(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x504c5454) + 8;
        }
    }
    return p;
}

void *func_0210abb8(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_02117674(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x4345424b) + 8;
        }
    }
    return p;
}

void *func_0210ac2c(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_021174e4(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x41424e4b) + 8;
        }
    }
    return p;
}

void *func_0210aca0(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_02117774(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x43484152) + 8;
        }
    }
    return p;
}

extern s32 func_021177c0(void *, void *);
void *func_0210ad14(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    p = func_02109b14(arg1, arg2);
    if (p != NULL) {
        if (func_02109f84(p) == 0) {
            if (func_021177c0(p, arg0) == 0) {
                if (p != NULL) {
                    func_0210c5dc(p);
                    p = NULL;
                }
            }
        } else {
            *(void **)arg0 = (u8 *)func_02117904(p, 0x43484152) + 8;
        }
    }
    return p;
}

s32 func_0210ad88(u32 arg0, u32 *arg1, s32 arg2) {
    u32 *vram;
    if ((u32)(arg2 == 0) == 0) {
        func_02006dc4(arg1[5], arg1[4]);
        if (arg2 == 1) {
            vram = func_0210a4b4();
        } else {
            vram = func_0210a4c0();
        }
        if (arg1[2] == 0) {
            func_0211883c(arg1, *vram, arg2, arg0);
        } else {
            func_02118624(arg1, *vram, arg2, arg0);
        }
        *vram += arg1[4];
    }
    return 1;
}

extern u32 func_0210f170(void *, u32, s32, s32);
extern void func_0210e3dc(void);
extern s32 func_021185c0(void *, s32);
extern u32 func_021185b8(void *, s32);
s32 func_0210ae0c(u32 *arg0, u32 *arg1, void *arg2) {
    u32 val;
    func_02006dc4(arg1[5], arg1[4]);
    val = func_0210f170(arg2, arg1[4], 0, 0);
    arg0[9] = val;
    if (val == 0) {
        return 0;
    }
    arg0[10] = (u16)val << 3;
    func_0210e3dc();
    if (arg1[2] == 0) {
        u32 addr = 0;
        func_0211883c(arg1, arg0[10], 0, (u32)arg0);
        if (func_021185c0(arg0, 0) != 0) {
            addr = func_021185b8(arg0, 0);
        }
        arg0[11] = (addr >> 3) | (arg0[5] << 26) | 0x40000000 | (arg0[3] << 20) | (arg0[4] << 23) | (arg0[7] << 29);
    } else {
        func_02118624(arg1, arg0[10], 0, (u32)arg0);
    }
    return 1;
}

s32 func_0210aee0(u32 arg0, u32 *arg1, s32 arg2, void *arg3) {
    if ((u32)(arg2 == 0) == 0) {
        u32 sp4 = 0;
        if (func_02117878(arg3, &sp4) == 0) {
            sp4 = 0;
        }
        func_02006dc4(arg1[3], arg1[2]);
        if (sp4 != 0) {
            func_02118d0c(arg1, sp4, 0, arg2, arg0);
        } else {
            func_02118c14(arg1, 0, arg2, arg0);
        }
    }
    if (arg3 != NULL) {
        func_0210c5dc(arg3);
    }
    return 1;
}

void func_0210af80(void) {
    func_0210b300();
}

void *func_0210af8c(void) {
    void *p = func_0210c518(0x1bc, data_02155c3c);
    func_02008e68(0, p, 0x1bc);
    func_0210afcc(p);
    return p;
}

extern void func_0210af80(void);
#pragma push
#pragma peephole off
