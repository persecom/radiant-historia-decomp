/* body extracted for compile_and_diff wrapper; safe to delete after claim */
    register s32 one asm("r11") = 1;
    register u8 **pw = &data_02160258;
    const s32 zero = 0;
    register u8 **pg = &data_02160244;
    register u8 *work asm("r7") = *(u8 **)*pg;
    s32 flag;
    s32 two;
    s32 i;
    s8 transition; s8 delay;

    if (*(u32 *)(work + 0xc) == 1) {
        register long index;
        func_020d3c98(zero);
        func_020a5ce4(*(void **)(data_02160a74 + 0x78));
        *(u32 *)(data_02160a74 + 0x58) &= ~0x4000;
        func_02062530();
        func_020d2e98();
        func_020d9ea8(8, 0x30);
        if ((*pg)[0x10e] == 1) {
            func_0202b398();
            func_0202b41c();
            func_0202b6ec();
            func_0202b754();
            func_0202b928();
            func_0202b864();
            work[0x39] = one;
        }
        func_020de888();
        flag = zero;
        if ((*pg)[0x10e] == 0) {
            u8 *o = func_02032240();
            if (o != NULL) {
                s8 v = *(s8 *)(*(u8 **)(o + 8) + 0x1a);
                if ((u8)(s8)(v - 2) <= 1) {
                    func_020d3160(5, flag, flag, flag);
                    flag = one;
                }
            }
        }
        if (flag == 0) {
            func_020d3160(7, zero, zero, zero);
            func_020d3160(zero, zero, zero, zero);
        }
        if (flag == 1 && func_020d3160(2, zero, zero, zero) == 0) {
            func_020d3160(one, one, zero, zero);
        }
        func_0202b398();
        func_0202b41c();
        index = 0;
        do {
            u8 *e = *(u8 **)(work + index * 4 + 0x10);
            if (e != NULL) {
                u8 *obj = *(u8 **)e;
                if ((*(u8 **)(obj + 0x118))[0] == 1) {
                    func_02096504(*(void **)(e + 0x14), zero, (u16)index, zero);
                    if (*(u32 *)(*(u8 **)(obj + 0x118) + 0x78) & 4) {
                        {
                            u32 *s2 = (u32 *)gLcgState;
                            u32 *s1 = (u32 *)gLcgState;
                            u32 mul = s1[1] * s1[0] + s2[2];
                            u32 *s0 = (u32 *)gLcgState;
                            s0[0] = mul;
                            if ((u16)(((mul >> 16) * 100) >> 16) < 0x19) {
                                *(u16 *)(e + 0xe) |= 0x200;
                                goto next_initial_actor;
                            }
                        }
                    }
                    *(u32 *)(*(u8 **)(obj + 0x128) + 0x18) &= ~8;
                }
            }
        next_initial_actor:
            index++;
        } while (index < 10);
        func_020d91bc(6);
        if (work[0x38] == 0) {
            if (data_02160080 != NULL) {
                data_02160080[0x40] = zero;
            }
            for (flag = 0; flag < *(s8 *)(work + 0x39); flag++) {
                func_02062568(*(void **)(work + flag * 4 + 0x10));
            }
        }
        for (index = 0; index < *(s8 *)(work + 0x39); index++) {
            u8 *e = *(u8 **)(work + index * 4 + 0x10);
            u8 *o = func_02062568(e);
            func_020223bc(*(void **)(o + 0x128), e, (s16)(index + 1));
            (*pg)[0x10e] = (*(u8 **)(o + 0x118))[0];
            *(u16 *)(*pg + 0x110) = (*(u8 **)(e + 8))[0];
        }
        {
            u8 *manager = data_02160244;
            if (manager[0x14c] == 0) {
                u8 *it = *(u8 **)(manager + 0x50);
                while (it != NULL) {
                    it[4] = zero;
                    it[3] = zero;
                    it[2] = *(s8 *)(it + 0);
                    it = *(u8 **)(it + 0x14);
                }
            } else {
                manager[0x14c] = zero;
            }
        }
        if ((*pg)[0x10e] == 1) {
            u8 *it = *(u8 **)(data_02160a6c + 0xac);
            while (it != NULL) {
                u8 *o = func_020e1ccc(it);
                if (o != NULL) {
                    *(u16 *)(o + 4) = zero;
                    *(u16 *)(o + 6) = zero;
                    *(u16 *)(o + 8) = zero;
                }
                it = *(u8 **)(it + 0x16c);
            }
        } else if ((*pg)[0x10e] == 0) {
            u8 *e = *(u8 **)(work + 0x10);
            if (*(s8 *)(*(u8 **)(e + 8) + 0x1a) != 0) {
                u8 *o = func_02062568(e);
                func_020d9058(o);
                func_020d907c(o);
            }
        }
        *(u32 *)(work + 0xc) = 0x18;
    }
