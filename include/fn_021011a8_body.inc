#error "fn_021011a8_body.inc should not be included; delete this file"
#if 0
#endif
#if 0
    typedef struct { s32 x, y, z; } Vec11a8;
    extern void *data_021626e8[];
    extern u8 *data_02160204;
    extern u32 data_02155c3c;
    extern u8 *gFieldMgr;
    extern u8 *data_021600ac;
    extern u8 *data_02160200;
    extern u8 *data_02160078;
    extern const char data_021555c8[];
    extern const char data_021555d0[];
    extern const char data_021555d8[];
    extern const char data_021555e0[];
    extern const char data_021555e8[];
    extern const char data_021555f0[];
    extern const char data_021555f4[];
    extern const char data_021555fc[];
    extern const char data_02155600[];
    extern const char data_02155608[];
    extern const char data_0215560c[];
    extern const char data_02155614[];
    extern const char data_02155618[];
    extern const char data_02155620[];
    extern const char data_02155628[];
    extern const char data_0215562c[];
    extern const char data_02155634[];
    extern const char data_02155638[];
    extern const char data_02155640[];
    extern const char data_02155644[];
    extern const char data_0215564c[];
    extern const char data_02155654[];
    extern const char data_0215565c[];
    extern const char data_02155664[];
    extern const char data_0215566c[];
    extern const char data_02155674[];
    extern const char data_0215567c[];
    extern const char data_02155684[];
    extern const char data_0215568c[];
    extern const char data_02155690[];
    extern const char data_02155694[];
    extern const char data_02155698[];
    extern const char data_021556a0[];
    extern const char data_021556a8[];
    extern const char data_021556b0[];
    extern s32 func_0210cc54(const char *);
    extern s32 func_0210cc88(const char *);
    extern s32 func_0210ce5c(void);
    extern s32 func_0210ce6c(void);
    extern void func_0210cef8(void);
    extern void *func_02046f90(u32, u32);
    extern void *func_020e9fe8(void *, u16);
    extern s32 func_020ef4c8(void *);
    extern void func_02052240(u8 *);
    extern void func_020477dc(void *, s32, s32);
    extern void *func_02047820(u16);
    extern s32 func_020ddc8c(void *, void *);
    extern void *func_02117630(u8 *, u32);
    extern s32 func_020f5704(s32);
    extern void func_02052844(u8 *, s32, s32);
    extern void linked_list_remove(void *, void *);
    extern void func_02047490(void *);
    extern s32 func_0210c2f4(void *, void *);
    extern void func_0206e8f0(u32, void *, u8);
    extern u32 *func_020f0aa4(s32);
    extern void func_020f09d4(void *);
    extern s32 func_020f5948(void);
    extern void *func_0210c594(u32, u32);
    extern void func_021167ac(void *, s32);
    extern void func_021167f0(void *, void *);
    extern void *func_0210957c(s32);
    extern s32 func_020f685c(u8 *, s32);
    extern s32 func_02109444(void *);
    extern void func_0210c970(void *);
    extern void *func_0204785c(u32, u32);
    extern void func_0207cbfc(u32, u32);
    extern void func_0205440c(u8 *, s32);
    extern s32 func_020bd490(s32, u8);
    extern u8 *func_02021f10(s32);
    u8 *context;
    s32 node_size, zero, one, two;

    context = (*(u8 **)((u8 *)data_021626e8[0] + 0x10));
    node_size = 0x18;
    two = 2;
    zero = 0;
    one = 1;
    if (func_0210cc54(data_021555c8)) {
        s32 scale, v, instance, id;
        u8 *secondary, *obj;
        scale = 0x1000;
        id = func_0210ce5c();
        instance = func_0210ce5c();
        obj = func_02046f90((u16)id, (u16)instance);
        secondary = func_020e9fe8((void *)6001, (u16)(instance + 3001));
        (*(s32 *)(secondary + 0x1c)) = zero;
        (*(s32 *)(secondary + 0x20)) = zero;
        (*(s32 *)(secondary + 0x24)) = 0x32000;
        (*(u32 *)(secondary + 0x18)) &= ~1U;
        (*(u16 *)((*(u8 **)(obj + 0xb0)) + 0x8)) = func_0210ce5c();
        (*(u16 *)((*(u8 **)(obj + 0xb0)) + 0xa)) = func_0210ce5c();
        (*(u16 *)(obj + 0x92)) = (*(u16 *)(context + 0x28));
        (*(s32 *)(obj + 0)) = (*(s32 *)(context + 0x1c));
        (*(s32 *)(obj + 8)) = (*(s32 *)(context + 0x24));
        v = func_020ef4c8(context + 0x1c);
        (*(s32 *)(obj + 4)) = v;
        (*(s32 *)(obj + 0x50)) = v;
        func_02052240(obj);
        if ((*(u8 *)(data_02160204 + 0x7e)) == zero) (*(u8 **)(obj + 0xc4)) = context;
        if (func_0210ce6c() != zero) (*(u32 *)(obj + 0xac)) |= 0x200;
        (*(s32 *)(obj + 0x58)) = scale;
        (*(s32 *)(obj + 0x78)) = 3;
        func_020477dc(obj, two, zero);
        return one;
    }
    if (func_0210cc54(data_021555d0)) {
        s32 v, id;
        u8 *obj;
        id = func_0210ce5c();
        func_0210ce6c();
        obj = func_02047820((u16)id);
        if (obj != NULL) {
            (*(u16 *)(obj + 0x92)) = func_020ddc8c(obj, context + 0x1c);
            (*(s32 *)(obj + 0)) = (*(s32 *)(context + 0x1c));
            (*(s32 *)(obj + 8)) = (*(s32 *)(context + 0x24));
            v = func_020ef4c8(context + 0x1c);
            (*(s32 *)(obj + 4)) = v;
            (*(s32 *)(obj + 0x50)) = v;
        }
        return one;
    }
    if (func_0210cc54(data_021555d8)) {
        s32 v, id;
        u8 *obj;
        id = func_0210ce5c();
        func_0210ce6c();
        obj = func_02047820((u16)id);
        if (obj != NULL) {
            (*(u16 *)(obj + 0x92)) = func_020ddc8c(obj, context + 0x1c);
            (*(s32 *)(obj + 0)) = (*(s32 *)(context + 0x1c));
            (*(s32 *)(obj + 8)) = (*(s32 *)(context + 0x24));
            v = func_020ef4c8(context + 0x1c);
            (*(s32 *)(obj + 4)) = v;
            (*(s32 *)(obj + 0x50)) = v;
        }
        return one;
    }
    if (func_0210cc54(data_021555e0)) {
        s32 v, id;
        u8 *obj;
        id = func_0210ce5c();
        func_0210ce6c();
        obj = func_02047820((u16)id);
        if (obj != NULL) {
            (*(u16 *)(obj + 0x92)) = func_020ddc8c(obj, context + 0x1c);
            (*(s32 *)(obj + 0)) = (*(s32 *)(context + 0x1c));
            (*(s32 *)(obj + 8)) = (*(s32 *)(context + 0x24));
            v = func_020ef4c8(context + 0x1c);
            (*(s32 *)(obj + 4)) = v;
            (*(s32 *)(obj + 0x50)) = v;
        }
        return one;
    }
    if (func_0210cc54(data_021555e8)) {
        s32 v, id;
        u8 *obj;
        id = func_0210ce5c();
        func_0210ce6c();
        obj = func_02047820((u16)id);
        if (obj != NULL) {
            (*(u16 *)(obj + 0x92)) = func_020ddc8c(obj, context + 0x1c);
            (*(s32 *)(obj + 0)) = (*(s32 *)(context + 0x1c));
            (*(s32 *)(obj + 8)) = (*(s32 *)(context + 0x24));
            v = func_020ef4c8(context + 0x1c);
            (*(s32 *)(obj + 4)) = v;
            (*(s32 *)(obj + 0x50)) = v;
        }
        return one;
    }
#endif
PLACEHOLDER
