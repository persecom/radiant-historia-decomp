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
    if (func_0210cc54(data_021555f0)) {
        u8 *obj;
        obj = func_02047820((u16)func_0210ce6c());
        if (obj != NULL) {
            *(Vec11a8 *)obj = *(Vec11a8 *)(context + 0x1c);
            (*(u16 *)(obj + 0x92)) = (*(u16 *)(context + 0x28));
            (*(s32 *)(obj + 0x50)) = (*(s32 *)(context + 0x20));
        }
        return one;
    }
    if (func_0210cc54(data_021555f4)) {
        u8 *obj;
        obj = func_02047820((u16)func_0210ce6c());
        if (obj != NULL && (*(s8 *)(obj + 0x1a0)) == zero) {
            *(Vec11a8 *)obj = *(Vec11a8 *)(context + 0x1c);
            (*(u16 *)(obj + 0x92)) = (*(u16 *)(context + 0x28));
            (*(s32 *)(obj + 0x50)) = (*(s32 *)(context + 0x20));
            (*(u8 *)(obj + 0x1a0)) = one;
        }
        return one;
    }
    if (func_0210cc54(data_021555fc)) {
        u8 *obj;
        obj = func_02047820((u16)func_0210ce6c());
        if (obj != NULL) (*(u16 *)(obj + 0x92)) = (*(u16 *)(context + 0x28));
        return one;
    }
    if (func_0210cc54(data_02155600)) {
        s32 d, v;
        u8 *obj;
        obj = func_02047820((u16)func_0210ce5c());
        if (obj == NULL) goto error_11a8;
        v = func_0210ce6c();
        d = v - (*(s32 *)(obj + 4));
        if (d < zero) d = -d;
        (*(s32 *)(obj + 0x5c)) = d;
        (*(s32 *)(obj + 4)) = v;
        return one;
    }
    if (func_0210cc54(data_02155608)) {
        u8 *obj;
        u8 anim;
        obj = func_02047820((u16)func_0210ce5c());
        if (obj != NULL) {
            anim = func_0210ce6c();
            func_020477dc(obj, anim, one);
            (*(s32 *)((*(u8 **)((*(u8 **)(obj + 0x108)) + 0)) + 0x18)) = two;
        }
        return one;
    }
    /*__REST2__*/
