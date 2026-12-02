/* 1 function from 0x02103DC8 to 0x02104B04 (main), found by ds-decomp. */
#include "common.h"

typedef struct { s32 x, y, z; } Vec3_02103dc8;
typedef struct {
    s32 pad;
    u8 sp_4[8];
    u8 sp_c[0x28];
    Vec3_02103dc8 tmp2;
    Vec3_02103dc8 tmp;
    Vec3_02103dc8 v;
} Frame_02103dc8;

extern u8 *data_021626e8;
extern u32 data_02155c3c;
extern u8 *data_021600bc;
extern u8 *data_02160204;
extern char data_021556cc[];
extern char data_021556d4[];
extern char data_021556d8[];
extern char data_021556dc[];
extern char data_021556e0[];
extern char data_021556e4[];
extern char data_021556ec[];
extern char data_021556f0[];
extern char data_021556f4[];
extern char data_021556f8[];
extern char data_021556fc[];
extern char data_02155700[];
extern char data_02155704[];
extern char data_02155708[];
extern char data_0215570c[];
extern char data_02155710[];
extern char data_02155714[];
extern char data_02155718[];

extern s32 func_0210cc54(char *);
extern void func_02108ffc(void);
extern s32 func_0210ce5c(void);
extern void func_020ee6c8(s32);
extern void func_020eed30(s32);
extern void func_020f0154(u16);
extern u8 *func_020f0a5c(u16);
extern void func_020efc54(s32);
extern void func_02124e68(void *);
extern void func_0212501c(void *);
extern void func_021091b4(void);
extern void func_020eec70(void);
extern void func_020f0984(u8 *);
extern s32 func_020f5948(void);
extern s32 func_020ef4c8(Vec3_02103dc8 *);
extern void func_020f07b0(Vec3_02103dc8, u16, u16);
extern u8 *func_020f0aa4(u16);
extern void func_020f1dd4(u8 *, s32);
extern u8 *func_02046f90(u16, u16);
extern u8 *func_02047820(u16);
extern void func_020f09d4(u8 *);
extern void func_02047490(u8 *);
extern u8 *func_0204785c(u16, u16);
extern u8 *func_0210c594(s32, u32);
extern void func_0210c3f8(u8 *);
extern void func_021167f0(u8 *, u8 *);

extern char data_0215571c[], data_02155720[], data_02155724[], data_02155728[], data_0215572c[], data_02155730[], data_02155734[];
extern void func_021168f8(void *, void *), func_0210c5dc(void *);
extern s32 func_020f5e70(s32);
extern u8 *func_020efbe4(s32, s32);
extern void func_020efc58(void *, s32, s32);
#pragma push
#pragma optimization_level 3
#pragma opt_lifetimes off
#pragma opt_scheduling off
s32 func_02103dc8(void) {
    Vec3_02103dc8 v;
    Vec3_02103dc8 tmp;
    Vec3_02103dc8 tmp2;
    u8 sp_c[0x28];
    u8 sp_4[8];
    u8 *r9 = *(u8 **)(data_021626e8 + 0x10);
    s32 zero = 0;
    s32 one = 1;
    s32 lo = 0x2710;
    if (func_0210cc54(data_021556cc) != 0) {
        s32 id;
        func_02108ffc();
        func_020ee6c8(func_0210ce5c());
        func_020eed30(0);
        id = func_0210ce5c();
        if (id != 0) {
            u8 *p;
            func_020f0154((u16)id);
            p = func_020f0a5c((u16)id);
            if (p != NULL) {
                u8 *q = *(u8 **)p;
                *(u32 *)(p + 0x14) |= 1;
                *(u32 *)(q + 0x6c) = 0;
                *(u32 *)(q + 0x70) = -0x4000;
                *(u32 *)(q + 0x74) = 0;
                *(u32 *)(q + 0xf4) = 1;
            }
            func_020efc54(id);
        }
        func_02124e68(sp_c);
        func_0212501c(sp_4);
        return one;
    }
    if (func_0210cc54(data_021556d4) != 0) {
        func_021091b4();
        func_020efc54(func_0210ce5c());
        return one;
    }
    if (func_0210cc54(data_021556d8) != 0) {
        func_020eec70();
        return one;
    }
    if (func_0210cc54(data_021556dc) != 0) {
        func_020eed30(1);
        return one;
    }
    if (func_0210cc54(data_021556e0) != 0) {
        func_020eed30(0);
        return one;
    }
    if (func_0210cc54(data_021556e4) != 0) {
        if (func_0210cc54(data_021556ec) != 0) {
            u8 *p = func_020f0a5c((u16)(func_0210ce5c() + 100));
            if (p == NULL) return zero;
            {
                u8 *q = *(u8 **)p;
                *(u32 *)(p + 0x14) |= 1;
                *(u32 *)(q + 0x6c) = *(u32 *)(p + 4);
                *(u32 *)(q + 0x70) = *(u32 *)(p + 8);
                *(u32 *)(q + 0x74) = *(u32 *)(p + 0xc);
                *(u32 *)(q + 0xf4) = 1;
            }
            return one;
        }
        if (func_0210cc54(data_021556f0) != 0) {
            u8 *p = func_020f0a5c((u16)(func_0210ce5c() + 100));
            if (p == NULL) return zero;
            {
                u8 *q = *(u8 **)p;
                *(u32 *)(p + 0x14) &= ~1U;
                *(u32 *)(q + 0x6c) = *(u32 *)(p + 4);
                *(u32 *)(q + 0x70) = *(u32 *)(p + 8);
                *(u32 *)(q + 0x74) = *(u32 *)(p + 0xc);
                *(u32 *)(q + 0xf4) = 1;
            }
            return one;
        }
        if (func_0210cc54(data_021556f4) != 0) {
            u8 *p = func_020f0a5c((u16)(func_0210ce5c() + 100));
            if (p != NULL) { func_020f0984(p); return one; }
        }
        return zero;
    }
    if (func_0210cc54(data_021556f8) != 0) {
        if (data_02160204[0x12a] & 0x10) return one;
        if (data_02160204[0x7a] == 0) {
            u16 id = (u16)func_0210ce5c();
            u16 arg = (u16)func_0210ce5c();
            if ((s32)id > lo && (s32)id < 0x2b01) {
                s32 x = func_020f5948();
                s32 z = func_020f5948();
                u8 *p;
                if ((s32)id > lo && (s32)id < 0x2b01 - 9) {
                    s32 y;
                    tmp.x = x;
                    tmp.z = z;
                    y = func_020ef4c8(&tmp);
                    v.x = x;
                    v.y = y;
                    v.z = z;
                } else {
                    v.x = 0;
                    v.y = 0;
                    v.z = 0;
                }
                func_020f0154(id);
                func_02108ffc();
                ((void (*)(Vec3_02103dc8, u32, u16))func_020f07b0)(v, id, arg);
                func_02108ffc();
                p = func_020f0aa4(arg);
                if (p != NULL) {
                    u8 *q = *(u8 **)p;
                    *(u32 *)(p + 0x14) |= 1;
                    *(u32 *)(q + 0x6c) = *(u32 *)(p + 4);
                    *(u32 *)(q + 0x70) = *(u32 *)(p + 8);
                    *(u32 *)(q + 0x74) = *(u32 *)(p + 0xc);
                    *(u32 *)(q + 0xf4) = 1;
                    *(s16 *)(p + 0x30) = (s16)func_0210ce5c();
                }
                func_02108ffc();
                if (id == 0x2711 && p != NULL) func_020f1dd4(p, 0);
                if (data_02160204[0x7a] == 0) {
                    u8 *e = func_02046f90(id, arg);
                    if ((s32)id > lo && (s32)id < lo + 1000) {
                        if (p != NULL) *(Vec3_02103dc8 *)e = *(Vec3_02103dc8 *)(p + 4);
                    } else {
                        tmp2.x = x;
                        tmp2.z = z;
                        func_020ef4c8(&tmp2);
                        *(Vec3_02103dc8 *)e = tmp2;
                    }
                    if (p != NULL) *(u16 *)(*(u8 **)(e + 0xb0) + 0x2a) = *(u16 *)(p + 0x30);
                }
            }
        }
        return one;
    }
    if (func_0210cc54(data_021556fc) != 0) {
        s32 id = func_0210ce5c();
        if (id > lo && id < 0x2b01) {
            s32 arg = func_0210ce5c();
            u8 *p = func_020f0aa4((u16)arg);
            u8 *e = func_02047820((u16)arg);
            if (p != NULL && e != NULL) {
                func_020f09d4(p);
                func_02047490(e);
                return one;
            }
            return zero;
        }
        return zero;
    }
    if (func_0210cc54(data_02155700) != 0) {
        s32 id = func_0210ce5c();
        if (id > lo && id < lo + 1000) {
            s32 arg = func_0210ce5c();
            u8 *p = func_020f0aa4((u16)arg);
            u8 *e;
            if (p != NULL) {
                u8 *q;
                *(Vec3_02103dc8 *)(p + 4) = *(Vec3_02103dc8 *)(r9 + 0x1c);
                q = *(u8 **)p;
                *(u32 *)(q + 0x6c) = *(u32 *)(p + 4);
                *(u32 *)(q + 0x70) = *(u32 *)(p + 8);
                *(u32 *)(q + 0x74) = *(u32 *)(p + 0xc);
                *(u32 *)(q + 0xf4) = 1;
            } else return zero;
            e = func_0204785c((u16)id, (u16)arg);
            if (e != NULL) { *(Vec3_02103dc8 *)e = *(Vec3_02103dc8 *)(r9 + 0x1c); return one; }
            return zero;
        }
        return zero;
    }
    if (func_0210cc54(data_02155704) != 0) {
        s32 id = func_0210ce5c();
        if (id > lo && id < lo + 1000) {
            u8 *p = func_020f0aa4((u16)func_0210ce5c());
            if (p != NULL) {
                *(s32 *)(p + 0x34) = func_020f5948();
                *(s32 *)(p + 0x3c) = func_020f5948();
                *(u8 *)(p + 0x44) = (u8)func_0210ce5c();
                *(u32 *)(p + 0x14) |= 8;
                *(Vec3_02103dc8 *)(p + 0x20) = *(Vec3_02103dc8 *)(p + 4);
                return one;
            }
        }
        return zero;
    }
    if (func_0210cc54(data_02155708) != 0) {
        s32 id = func_0210ce5c();
        if (id > lo && id < lo + 1000) {
            u8 *p = func_020f0aa4((u16)func_0210ce5c());
            if (p != NULL) {
                *(s32 *)(p + 0x38) = func_020f5948();
                *(s32 *)(p + 0x40) = func_020f5948();
                *(u32 *)(p + 0x14) |= 4;
                *(Vec3_02103dc8 *)(p + 0x20) = *(Vec3_02103dc8 *)(p + 4);
                return one;
            }
        }
        return zero;
    }
    if (func_0210cc54(data_0215570c) != 0) {
        if (data_02160204[0x7a] == 0 && data_02160204[0x7e] == 0) {
            u8 *p = func_0210c594(0x2c, data_02155c3c);
            *(s32 *)(p + 0) = func_020f5948();
            *(s32 *)(p + 4) = func_020f5948();
            *(s32 *)(p + 8) = func_020f5948();
            *(s32 *)(p + 0xc) = func_020f5948();
            func_0210c3f8(p);
            *(s16 *)(p + 0x14) = (s16)func_0210ce5c();
            *(s32 *)(p + 0x18) = func_020f5948() >> 12;
            *(s32 *)(p + 0x1c) = func_020f5948() >> 12;
            *(s16 *)(p + 0x12) = (s16)func_0210ce5c();
            func_021167f0(data_021600bc + 0x88, p);
        }
        return one;
    }
    if (func_0210cc54(data_02155710) != 0) {
        if (data_02160204[0x7a] == 0 && data_02160204[0x7e] == 0) {
            u8 *p = func_0210c594(0x1c, data_02155c3c);
            *(s32 *)(p + 0) = func_020f5948();
            *(s32 *)(p + 4) = func_020f5948();
            *(s32 *)(p + 8) = func_020f5948();
            *(s32 *)(p + 0xc) = func_020f5948();
            func_0210c3f8(p);
            *(u8 *)(p + 0x10) = (u8)func_0210ce5c();
            func_021167f0(data_021600bc + 0x94, p);
        }
        return one;
    }
    if (func_0210cc54(data_02155714) != 0) {
        if (data_02160204[0x7a] == 0) {
            u8 *p = func_0210c594(0x1c, data_02155c3c);
            *(s32 *)(p + 0) = func_020f5948();
            *(s32 *)(p + 4) = func_020f5948();
            *(s32 *)(p + 8) = func_020f5948();
            *(s32 *)(p + 0xc) = func_020f5948();
            func_0210c3f8(p);
            *(u8 *)(p + 0x10) = (u8)func_0210ce5c();
            *(u16 *)(p + 0x12) = (u16)func_0210ce5c();
            func_021167f0(data_021600bc + 0xac, p);
        }
        return one;
    }
    if (func_0210cc54(data_02155718) != 0) {
        u8 *node;
        s32 key0 = func_0210ce5c();
        s32 key1 = func_0210ce5c();
        u8 *list = data_021600bc + 0xac;
        node = *(u8 **)list;
        if (node == NULL) return zero;
        for (;;) {
            if (*(u8 *)(node + 0x10) == key0 && *(u16 *)(node + 0x12) == key1) {
                func_021168f8(list, node);
                if (node != NULL) func_0210c5dc(node);
                return one;
            }
            node = *(u8 **)(node + 0x18);
            if (node == NULL) return zero;
        }
    }
    if (func_0210cc54(data_0215571c) != 0) {
        u8 *p = func_0210c594(0x34, data_02155c3c);
        *(s32 *)(p + 0) = func_020f5948();
        *(s32 *)(p + 4) = func_020f5948();
        *(s32 *)(p + 8) = func_020f5948();
        *(s32 *)(p + 0xc) = func_020f5948();
        func_0210c3f8(p);
        *(u16 *)(p + 0x10) = (u16)func_0210ce5c();
        *(u8 *)(p + 0x12) = (u8)func_0210ce5c();
        *(u16 *)(p + 0x14) = (u16)func_0210ce5c();
        *(u16 *)(p + 0x16) = (u16)func_0210ce5c();
        *(u8 *)(p + 0x18) = (u8)func_0210ce5c();
        switch (*(u8 *)(p + 0x12)) {
        case 0: case 1: break;
        case 2: case 3: case 4:
            *(s32 *)(p + 0x20) = func_020f5948();
            if (*(s32 *)(p + 0x20) != 0) *(s32 *)(p + 0x28) = func_020f5948();
            break;
        case 5:
            *(s32 *)(p + 0x20) = func_020f5948();
            *(s32 *)(p + 0x28) = func_020f5948();
            break;
        default: break;
        }
        func_021167f0(data_021600bc + 0xb8, p);
        return one;
    }
    if (func_0210cc54(data_02155720) != 0) {
        if (data_02160204[0x7a] == 0 && data_02160204[0x7e] == 0) {
            u8 *p = func_0210c594(0x20, data_02155c3c);
            *(s32 *)(p + 0) = func_020f5948();
            *(s32 *)(p + 8) = func_020f5948();
            *(u8 *)(p + 0xc) = (u8)func_0210ce5c();
            *(u16 *)(p + 0xe) = (u16)func_0210ce5c();
            *(u16 *)(p + 0x10) = (u16)func_0210ce5c();
            *(u16 *)(p + 0x12) = (u16)func_0210ce5c();
            func_021167f0(data_021600bc + 0xc4, p);
        }
        return one;
    }
    if (func_0210cc54(data_02155724) != 0) {
        if (data_02160204[0x7a] == 0 && data_02160204[0x7e] == 0) {
            u8 *p = func_0210c594(0x14, data_02155c3c);
            *(s32 *)(p + 0) = func_020f5948();
            *(s32 *)(p + 4) = func_020f5948();
            *(u8 *)(p + 0x8) = (u8)func_0210ce5c();
            func_021167f0(data_021600bc + 0xdc, p);
        }
        return one;
    }
    if (func_0210cc54(data_02155728) != 0) return one;
    if (func_0210cc54(data_0215572c) != 0) {
        if (func_0210cc54(data_02155730) != 0) {
            s32 a = func_020f5e70(2);
            s32 b, id;
            u8 *cell;
            if (data_02160204[0x146] == 1) a <<= 1;
            b = func_020f5e70(2);
            if (data_02160204[0x146] == 1) b <<= 1;
            id = func_0210ce5c();
            cell = func_020efbe4(a, b);
            if (cell != NULL) {
                *(u8 *)cell = (u8)id;
                func_020efc58(cell, a, b);
                return one;
            }
        }
    } else if (func_0210cc54(data_02155734) != 0) {
        s32 x0 = func_020f5e70(2);
        s32 y0, x1, y1, i, j, t, val;
        s32 i2, j2;
        if (data_02160204[0x146] == 1) x0 <<= 1;
        y0 = func_020f5e70(2);
        if (data_02160204[0x146] == 1) y0 <<= 1;
        x1 = func_020f5e70(2);
        if (data_02160204[0x146] == 1) x1 <<= 1;
        y1 = func_020f5e70(2);
        if (data_02160204[0x146] == 1) y1 <<= 1;
        val = func_0210ce5c();
        if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
        if (y0 > y1) { t = y0; y0 = y1; y1 = t; }
        for (j = y0; j <= y1; j++) {
            for (i = x0; i <= x1; i++) {
                u8 *cell = func_020efbe4(i, j);
                if (cell != NULL) *(u8 *)cell = (u8)val;
            }
        }
        for (j2 = y0; j2 <= y1; j2++) {
            for (i2 = x0; i2 <= x1; i2++) {
                u8 *cell = func_020efbe4(i2, j2);
                if (cell != NULL) func_020efc58(cell, i2, j2);
            }
        }
        return one;
    }
    return zero;
}
#pragma pop
