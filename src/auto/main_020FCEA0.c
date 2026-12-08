/* 4 functions from 0x020FCEA0 to 0x020FDC0C (main), found by ds-decomp. */
#include "common.h"
#include "field_actor_reset.h"
extern u8 data_02152ae0[];
extern u8 data_02152ae8[];
extern u8 data_02152af0[];
extern u8 data_02152af8[];
extern u8 data_02152b00[];
extern u8 data_02152b08[];
extern u8 data_02152b10[];
extern u8 data_02152b18[];
extern u8 data_02152b28[];
extern u8 data_02152b44[];
extern u8 *data_02160c74[2];

extern u8 *data_02160200;
extern u8 *gFieldMgr;
extern void func_02009008(void *, void *, u32);
extern void func_02008f74(void *, s32, u32);
extern void func_02052240(void *);
extern void func_020a8810(void *,s32);
extern void func_020a9830(void *,void *,s32,s32,s32,s32);
extern void func_020a9610(void *,void *,s32,void *,s32,s32);
extern void func_020c83f4(void *,void *,s32,s32);
extern void func_020c738c(void *,s32,s32);
extern void func_020c85bc(void *,s32);
extern s32 func_020a96f0(void *);
extern s32 func_020fd8bc(s32, void *, s32, s32, s8);
extern void func_020fd9f4(s32, u32);
extern void func_020a9544(void *);
extern void func_020a994c(void *);
extern void func_020a98a0(void *);
extern void func_020a899c(void *);
#pragma push
#pragma scheduling off
void func_020fcea0(void) {
    s8 digits[6];
    s32 i;
    s32 ndigits;
    s32 x;
    if (data_02160c74[1] == NULL) {
        return;
    }
    switch (*(s8 *)(data_02160c74[1] + 0x2f0)) {
    case 0:
        break;
    case 1:
        switch (*(s32 *)(data_02160c74[1] + 0x2f4)) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 5: {
            s32 msg;
            u8 cnt;
            if (*(s32 *)(data_02160c74[1] + 0x2f4) == 5) {
                s32 v = *(s32 *)(data_02160c74[1] + 0x2fc);
                if (v > 0 && v <= 100) {
                    func_020fd9f4(0, 0);
                } else if (v > 200 && v <= 300) {
                    func_020fd9f4(0, 9);
                } else if (v > 300 && v <= 500) {
                    func_020fd9f4(0, 1);
                } else if (v > 500 && v <= 700) {
                    func_020fd9f4(0, 2);
                } else if (v > 700 && v <= 800) {
                    func_020fd9f4(0, 3);
                }
            } else {
                func_020fd9f4(0, *(s32 *)(data_02160c74[1] + 0x2f4));
            }
            func_020fd9f4(1, 4);
            if (*(s8 *)(data_02160c74[1] + 0x301) == 1) {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 4, (s16)0, (u16)0);
            } else {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 1, (s16)0, (u16)0);
            }
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), *(s32 *)(data_02160c74[1] + 0x2fc), x, 0);
            if (data_02160c74[1][0x2f8] <= 1) {
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 7, x, 0);
            } else if (data_02160c74[1][0x2f8] > 1) {
                u8 cnt;
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 0x12, x, 0);
                cnt = data_02160c74[1][0x2f8];
                if (cnt >= 100) {
                    digits[0] = cnt / 100;
                    digits[1] = (cnt - digits[0] * 100) / 10;
                    digits[2] = (cnt - digits[0] * 100) - digits[1] * 10;
                    ndigits = 3;
                } else if (cnt >= 10) {
                    s8 d = cnt / 10;
                    digits[0] = d;
                    digits[1] = cnt - d * 10;
                    ndigits = 2;
                } else {
                    digits[0] = cnt;
                    ndigits = 1;
                }
                for (i = 0; i < ndigits; i++) {
                    x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), digits[i] + 8, x, 0);
                }
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 7, x, 0);
            }
            break;
        }
        case 4: {
            s32 val = *(s32 *)(data_02160c74[1] + 0x2fc);
            if (val >= 100000) {
                digits[0] = val / 100000;
                digits[1] = (val - digits[0] * 100000) / 10000;
                digits[2] = ((val - digits[0] * 100000) - digits[1] * 10000) / 1000;
                digits[3] = (((val - digits[0] * 100000) - digits[1] * 10000) - digits[2] * 1000) / 100;
                digits[4] = ((((val - digits[0] * 100000) - digits[1] * 10000) - digits[2] * 1000) - digits[3] * 100) / 10;
                digits[5] = ((((val - digits[0] * 100000) - digits[1] * 10000) - digits[2] * 1000) - digits[3] * 100) - digits[4] * 10;
                ndigits = 6;
            } else if (val >= 10000) {
                digits[0] = val / 10000;
                digits[1] = (val - digits[0] * 10000) / 1000;
                digits[2] = ((val - digits[0] * 10000) - digits[1] * 1000) / 100;
                digits[3] = (((val - digits[0] * 10000) - digits[1] * 1000) - digits[2] * 100) / 10;
                digits[4] = (((val - digits[0] * 10000) - digits[1] * 1000) - digits[2] * 100) - digits[3] * 10;
                ndigits = 5;
            } else if (val >= 1000) {
                digits[0] = val / 1000;
                digits[1] = (val - digits[0] * 1000) / 100;
                digits[2] = ((val - digits[0] * 1000) - digits[1] * 100) / 10;
                digits[3] = ((val - digits[0] * 1000) - digits[1] * 100) - digits[2] * 10;
                ndigits = 4;
            } else if (val >= 100) {
                digits[0] = val / 100;
                digits[1] = (val - digits[0] * 100) / 10;
                digits[2] = (val - digits[0] * 100) - digits[1] * 10;
                ndigits = 3;
            } else if (val >= 10) {
                s8 d = val / 10;
                digits[0] = d;
                digits[1] = val - d * 10;
                ndigits = 2;
            } else {
                digits[0] = val;
                ndigits = 1;
            }
            func_020fd9f4(0, 4);
            if (*(s8 *)(data_02160c74[1] + 0x301) == 0) {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 3, (s16)0, (u16)0);
            } else {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 6, (s16)0, (u16)0);
            }
            for (i = 0; i < ndigits; i++) {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), digits[i] + 8, x, 0);
            }
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x1b, x, 0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 7, x, 0);
            break;
        }
        case 6: {
            func_020fd9f4(0, 6);
            func_020fd9f4(1, 4);
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), *(s32 *)(data_02160c74[1] + 0x2fc), (s16)0, (u16)0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), *(s8 *)(data_02160c74[1] + 0x301) + 0x13, x, 0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 0x15, 0, 1);
            break;
        }
        case 7:
            func_020fd9f4(0, 6);
            func_020fd9f4(1, 4);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), 0x1d, (s16)0, (u16)0);
            break;
        case 8: {
            func_020fd9f4(0, 4);
            func_020fd9f4(1, 8);
            if (*(s8 *)(data_02160c74[1] + 0x301) == 0) {
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), *(s32 *)(data_02160c74[1] + 0x2fc), (s16)0, (u16)0);
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x17, 0, 1);
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x1e, x, 1);
            } else {
                x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x1c, (s16)0, (u16)0);
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), *(s32 *)(data_02160c74[1] + 0x2fc), x, 0);
                func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x18, 0, 1);
            }
            break;
        }
        case 9: {
            func_020fd9f4(0, 4);
            func_020fd9f4(1, 7);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x2c), *(s32 *)(data_02160c74[1] + 0x2fc), (s16)0, (u16)0);
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x17, 0, 1);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x19, x, 1);
            break;
        }
        case 10: {
            func_020fd9f4(0, 4);
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x1f, (s16)0, (u16)0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x20, x, 0);
            break;
        }
        case 11: {
            func_020fd9f4(0, 4);
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x21, (s16)0, (u16)0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x22, x, 0);
            break;
        }
        case 12: {
            func_020fd9f4(0, 4);
            x = func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x23, (s16)0, (u16)0);
            func_020fd8bc(*(s8 *)(data_02160c74[1] + 0x300), *(void **)(data_02160c74[1] + 0x28), 0x24, x, 0);
            break;
        }
        }
        (*(s8 *)(data_02160c74[1] + 0x2f0))++;
        break;
    case 2:
        for (i = 0; i < *(s8 *)(data_02160c74[1] + 0x300); i++) {
            void *obj = *(void **)(data_02160c74[1] + 0x2c8 + i * 4);
            ((void (*)(void *))(*(void **)((u8 *)obj + 8)))(obj);
        }
        break;
    case 3:
        for (i = 0; i < 8; i++) {
            if (*(void **)(data_02160c74[1] + 0x28 + i * 4) != NULL) {
                func_020a9544(*(void **)(data_02160c74[1] + 0x28 + i * 4));
                *(void **)(data_02160c74[1] + 0x28 + i * 4) = NULL;
            }
        }
        for (i = 0; i < *(s8 *)(data_02160c74[1] + 0x300); i++) {
            func_020a994c(data_02160c74[1] + 0x4c + i * 0x50);
            func_020a98a0(data_02160c74[1] + 0x4c + i * 0x50);
            {
                void *obj = *(void **)(data_02160c74[1] + 0x48 + i * 0x50);
                ((void (*)(void *))(*(void **)((u8 *)obj + 4)))(obj);
            }
            func_020a899c(*(void **)(data_02160c74[1] + 0x48 + i * 0x50));
        }
        (*(s8 *)(data_02160c74[1] + 0x2f0))++;
        break;
    }
}
#pragma pop
s32 func_020fd8bc(s32 runIndex, void *messageBank, s32 messageId, s32 x, s8 line) {
    /* Configure and position a message text run, then return the next horizontal offset. */
    s32 runOffset = runIndex * FIELD_MESSAGE_RUN_STRIDE;
    u8 *textObject;
    func_020a8810(*(void **)(data_02160c74[1] + runOffset + FIELD_MESSAGE_RUN_FONT), 7);
    func_020a9830(data_02160c74[1] + FIELD_MESSAGE_RUN_TASK + runOffset, data_02160c74[1] + FIELD_MESSAGE_RUN_TEXT + runOffset, FIELD_MESSAGE_TEXT_WIDTH, FIELD_MESSAGE_TEXT_HEIGHT, 0, 0);
    func_020a9610(data_02160c74[1] + FIELD_MESSAGE_RUN_TEXT + runOffset, messageBank, messageId, *(void **)(data_02160c74[1] + runOffset + FIELD_MESSAGE_RUN_FONT), 0, 0);
    textObject = *(u8 **)(data_02160c74[1] + runIndex * 4 + FIELD_MESSAGE_TEXT_OBJECTS);
    func_020c83f4(textObject, messageBank, messageId, 0);
    func_020c738c(textObject, 0, 1);
    ((void (*)(void *, s16))*(void **)(textObject + 0x10))(textObject, x + FIELD_MESSAGE_TEXT_LEFT);
    ((void (*)(void *, s16))*(void **)(textObject + 0x14))(textObject, line * FIELD_MESSAGE_LINE_HEIGHT + FIELD_MESSAGE_TEXT_TOP);
    func_020c85bc(textObject, FIELD_MESSAGE_TEXT_DEPTH);
    x += func_020a96f0(*(void **)(data_02160c74[1] + runOffset + FIELD_MESSAGE_RUN_STRING));
    ++*(s8 *)(data_02160c74[1] + FIELD_MESSAGE_RUN_COUNT);
    return x;
}

extern void *func_020a94b8(void *);
void func_020fd9f4(s32 resourceSlot,u32 resourceType) {
    /* Lazily load the requested text resource into an empty message resource slot. */
if(*(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)) return;
switch(resourceType) {
case FIELD_MESSAGE_TEXT_ITEM: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152ae0); break;
case FIELD_MESSAGE_TEXT_WEAPON: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152ae8); break;
case FIELD_MESSAGE_TEXT_ARMOR: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152af0); break;
case FIELD_MESSAGE_TEXT_ACCESSORY: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152af8); break;
case FIELD_MESSAGE_TEXT_COMMON: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b00); break;
case FIELD_MESSAGE_TEXT_ITEM_ALT: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b08); break;
case FIELD_MESSAGE_TEXT_NAME_ID: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b10); break;
case FIELD_MESSAGE_TEXT_SELECT_TITLE: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b18); break;
case FIELD_MESSAGE_TEXT_EVENT_TITLE: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b28); break;
case FIELD_MESSAGE_TEXT_VALUABLES: *(void **)(data_02160c74[1]+resourceSlot*4+FIELD_MESSAGE_TEXT_RESOURCE_SLOTS)=func_020a94b8(data_02152b44); break;
}
}

/* Restore kind-5251 field actors to their home position, clear motion, and refresh ground height. */
void func_020fdb64(void) {
    u8 *actor;
    if (*(u32 *)(data_02160200 + FIELD_RESET_CONTROL_FLAGS) & FIELD_RESET_INHIBIT_BIT25) {
        return;
    }
    actor = *(u8 **)(gFieldMgr + FIELD_RESET_ACTOR_LIST);
    while (actor != NULL) {
        if (*(u16 *)(actor + FIELD_RESET_ACTOR_KIND) == FIELD_RESET_KIND_5251) {
            func_02009008(actor + FIELD_RESET_HOME_POSITION, actor, FIELD_RESET_VECTOR_BYTES);
            func_02009008(actor + FIELD_RESET_HOME_POSITION, actor + FIELD_RESET_PREVIOUS_POSITION, FIELD_RESET_VECTOR_BYTES);
            func_02009008(actor + FIELD_RESET_HOME_POSITION, actor + FIELD_RESET_TARGET_POSITION, FIELD_RESET_VECTOR_BYTES);
            func_02008f74(actor + FIELD_RESET_MOTION, 0, FIELD_RESET_VECTOR_BYTES);
            func_02052240(actor);
        }
        actor = *(u8 **)(actor + FIELD_RESET_NEXT_ACTOR);
    }
}
