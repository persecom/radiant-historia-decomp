/* 55 functions from 0x02004CD4 to 0x02005C90 (main), found by ds-decomp. */
#include "common.h"
#include "gx_registers.h"
#include "os_irq_stack.h"


extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];
extern u32 func_020059e4(u32);
extern u32 func_020059b4(u32);
typedef struct {
    u32 unk0;
    u32 unk4;
    u32 unk8;
} UnkCD;
extern UnkCD data_0215cdac[];
extern UnkCD data_0215cdb0[];
extern UnkCD data_0215cdb4[];

extern u16 data_0215cd68;
extern u16 data_0215cd70;
extern u16 data_0215cd76;
extern u16 data_0215cd78;
extern u16 data_0215cd60[];
extern u16 data_0215cd22;
extern void func_02008390(u16, u16);
extern void func_02005bb0(s32, s32, s32, s32);
extern s32 func_02005398(u16 *);
extern void func_02004810(s32);
extern void func_020056c8(s32);
extern s32 func_0200a6e4(s32, u32, s32);
extern u16 data_0215cddc;
extern void func_02008414(void);
extern s32 func_02005c90(s32, s32, s32, s32);
extern void WaitByLoop(s32);
void func_02004cd4(s32 bankMask) {
    /* Assign bank F or G to main OBJ extended palettes and return released banks to LCDC. */
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_MAIN_OBJ_EXT_PALETTE]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_MAIN_OBJ_EXT_PALETTE] = bankMask;
    switch (bankMask) {
    case VRAM_BANK_F:
        *(volatile u32 *)GX_REG_DISPCNT |= GX_OBJ_EXT_PALETTE_ENABLE;
        *(volatile u8 *)VRAM_CONTROL_F = VRAM_MAIN_OBJ_EXT_PALETTE;
        break;
    case VRAM_BANK_G:
        *(volatile u32 *)GX_REG_DISPCNT |= GX_OBJ_EXT_PALETTE_ENABLE;
        *(volatile u8 *)VRAM_CONTROL_G = VRAM_MAIN_OBJ_EXT_PALETTE;
        break;
    case 0:
        *(volatile u32 *)GX_REG_DISPCNT &= ~GX_OBJ_EXT_PALETTE_ENABLE;
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

void func_02004d70(s32 bankMask) {
    /* Assign the selected VRAM banks to texture slots and return released banks to LCDC. */
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_TEXTURE]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_TEXTURE] = bankMask;
    if (bankMask == 0) {
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL &= GX_TEXTURE_DISABLE_MASK;
    } else {
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL = (*(volatile u16 *)GX_DISPLAY_3D_CONTROL & ~GX_TEXTURE_OFFSET_MASK) | 1;
        switch (bankMask) {
        case 5:
            *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_0;
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_1;
            break;
        case 9:
            *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_0;
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_1;
            break;
        case 10:
            *(volatile u8 *)VRAM_CONTROL_B = VRAM_TEXTURE_SLOT_0;
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_1;
            break;
        case 11:
            *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_0;
            *(volatile u8 *)VRAM_CONTROL_B = VRAM_TEXTURE_SLOT_1;
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_2;
            break;
        case 13:
            *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_0;
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_1;
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_2;
            break;
        case 8:
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_0;
            break;
        case 12:
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_1;
        case 4:
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_0;
            break;
        case 14:
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_2;
        case 6:
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_1;
        case 2:
            *(volatile u8 *)VRAM_CONTROL_B = VRAM_TEXTURE_SLOT_0;
            break;
        case 15:
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_3;
        case 7:
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_2;
        case 3:
            *(volatile u8 *)VRAM_CONTROL_B = VRAM_TEXTURE_SLOT_1;
        case 1:
            *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_0;
            break;
        }
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

#pragma optimization_level 2
void func_02004ee8(s32 bankMask) {
    /* Assign texture palette banks and return released banks to LCDC. */
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_TEXTURE_PALETTE]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_TEXTURE_PALETTE] = bankMask;
    switch (bankMask) {
    case 0:
        break;
    case VRAM_BANK_G:
        *(volatile u8 *)VRAM_CONTROL_G = VRAM_TEXTURE_SLOT_0;
        break;
    case VRAM_BANK_FG:
        *(volatile u8 *)VRAM_CONTROL_G = VRAM_TEXTURE_SLOT_1;
    case VRAM_BANK_F:
        *(volatile u8 *)VRAM_CONTROL_F = VRAM_TEXTURE_SLOT_0;
        break;
    case VRAM_BANK_E | VRAM_BANK_F | VRAM_BANK_G:
        *(volatile u8 *)VRAM_CONTROL_G = VRAM_TEXTURE_SLOT_3;
    case VRAM_BANK_E | VRAM_BANK_F:
        *(volatile u8 *)VRAM_CONTROL_F = VRAM_TEXTURE_SLOT_2;
    case VRAM_BANK_E:
        *(volatile u8 *)VRAM_CONTROL_E = VRAM_TEXTURE_SLOT_0;
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}
#pragma optimization_level 4
void func_02004fc4(s32 bankMask) {
    /* Assign VRAM banks to the 3D clear image and return released banks to LCDC. */
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[6]) & ~bankMask;
    data_0215cd60[6] = bankMask;
    switch (bankMask) {
    case 3:
        *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_2;
    case 2:
        *(volatile u8 *)VRAM_CONTROL_B = VRAM_TEXTURE_SLOT_3;
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL |= 0x4000;
        break;
    case 12:
        *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_2;
    case 8:
        *(volatile u8 *)VRAM_CONTROL_D = VRAM_TEXTURE_SLOT_3;
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL |= 0x4000;
        break;
    case 0:
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL &= 0xbfff;
        break;
    case 1:
        *(volatile u8 *)VRAM_CONTROL_A = VRAM_TEXTURE_SLOT_3;
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL |= 0x4000;
        break;
    case 4:
        *(volatile u8 *)VRAM_CONTROL_C = VRAM_TEXTURE_SLOT_3;
        *(volatile u16 *)GX_DISPLAY_3D_CONTROL |= 0x4000;
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

#pragma opt_common_subs on
void func_020050c4(s32 bankMask) {
    /* Assign banks C and D to ARM7 memory and return released banks to LCDC. */
    data_0215cd60[VRAM_STATE_LCDC] = (data_0215cd60[VRAM_STATE_LCDC] | data_0215cd60[VRAM_STATE_ARM7]) & ~bankMask;
    data_0215cd60[VRAM_STATE_ARM7] = bankMask;
    if (bankMask <= VRAM_BANK_D) {
        if (bankMask >= VRAM_BANK_D) {
            goto bank_d;
        }
        if (bankMask <= VRAM_BANK_C) {
            if (bankMask >= 0 && bankMask != 0) {
                if (bankMask == VRAM_BANK_C) {
                    *(volatile u8 *)VRAM_CONTROL_C = VRAM_ARM7_SLOT_0;
                }
            }
        }
    } else {
        if (bankMask == (VRAM_BANK_C | VRAM_BANK_D)) {
            *(volatile u8 *)VRAM_CONTROL_D = VRAM_ARM7_SLOT_1;
            *(volatile u8 *)VRAM_CONTROL_C = VRAM_ARM7_SLOT_0;
        }
    }
    goto done;
bank_d:
    *(volatile u8 *)VRAM_CONTROL_D = VRAM_ARM7_SLOT_0;
done:
    func_02004810(data_0215cd60[VRAM_STATE_LCDC]);
}

/* Track the selected VRAM banks as LCDC memory and enable their LCDC mapping. */
void func_02005168(s32 bankMask) {
    data_0215cd60[VRAM_ALLOCATION_LCDC] |= (u16)bankMask;
    func_02004810(bankMask);
}

/* Assign C or H/I to sub-engine backgrounds and return released banks to LCDC. */
void func_0200518c(unsigned long bankMask)
{
 data_0215cd60[VRAM_ALLOCATION_LCDC]=(data_0215cd60[VRAM_ALLOCATION_LCDC]|data_0215cd60[VRAM_ALLOCATION_SUB_BG])&~bankMask;
 data_0215cd60[VRAM_ALLOCATION_SUB_BG]=bankMask;
 if((s32)bankMask<=VRAM_BANK_H) {
 if((s32)bankMask>=VRAM_BANK_H) goto bank_h;
 if((s32)bankMask<=VRAM_BANK_C) {
 if((s32)bankMask>=0 && bankMask!=0) {
 if(bankMask==VRAM_BANK_C) *(volatile u8 *)VRAM_CONTROL_C=VRAM_SUB_BG_BANK_C;
 }
 }
 } else {
 if(bankMask==(VRAM_BANK_H|VRAM_BANK_I)) {
 *(volatile u8 *)VRAM_CONTROL_I=VRAM_SUB_BG_BANK_HI;
 goto bank_h;
 }
 }
 goto done;
 bank_h: *(volatile u8 *)VRAM_CONTROL_H=VRAM_SUB_BG_BANK_HI;
 done: func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

/* Assign sub-engine OBJ graphics banks and return released banks to LCDC. */
void func_02005228(s32 bankMask) {
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_SUB_OBJ]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_SUB_OBJ] = bankMask;
    switch (bankMask) {
    case VRAM_BANK_D:
        *(volatile u8 *)VRAM_CONTROL_D = VRAM_SUB_OBJ_BANK_D;
        break;
    case VRAM_BANK_I:
        *(volatile u8 *)VRAM_CONTROL_I = VRAM_SUB_OBJ_BANK_I;
        break;
    case 0:
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

/* Assign bank H to sub-engine BG extended palettes and return released banks to LCDC. */
void func_02005298(s32 bankMask) {
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_SUB_BG_EXT_PALETTE]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_SUB_BG_EXT_PALETTE] = bankMask;
    switch (bankMask) {
    case VRAM_BANK_H:
        *(volatile u32 *)GXS_REG_DISPCNT |= GX_BG_EXT_PALETTE_ENABLE;
        *(volatile u8 *)VRAM_CONTROL_H = VRAM_SUB_BG_EXT_PALETTE;
        break;
    case 0:
        *(volatile u32 *)GXS_REG_DISPCNT &= ~GX_BG_EXT_PALETTE_ENABLE;
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

void func_02005318(s32 bankMask) {
    /* Assign bank I to sub-engine OBJ extended palettes and return released banks to LCDC. */
    data_0215cd60[VRAM_ALLOCATION_LCDC] = (data_0215cd60[VRAM_ALLOCATION_LCDC] | data_0215cd60[VRAM_ALLOCATION_SUB_OBJ_EXT_PALETTE]) & ~bankMask;
    data_0215cd60[VRAM_ALLOCATION_SUB_OBJ_EXT_PALETTE] = bankMask;
    switch (bankMask) {
    case VRAM_BANK_I:
        *(volatile u32 *)GXS_REG_DISPCNT |= GX_OBJ_EXT_PALETTE_ENABLE;
        *(volatile u8 *)VRAM_CONTROL_I = VRAM_SUB_OBJ_EXT_PALETTE;
        break;
    case 0:
        *(volatile u32 *)GXS_REG_DISPCNT &= ~GX_OBJ_EXT_PALETTE_ENABLE;
        break;
    }
    func_02004810(data_0215cd60[VRAM_ALLOCATION_LCDC]);
}

/* Release an allocation's VRAM banks to LCDC and return the released bank mask. */
s32 func_02005398(u16 *allocation) {
    s32 bankMask = *allocation;
    *allocation = 0;
    data_0215cd60[VRAM_ALLOCATION_LCDC] |= (u16)bankMask;
    func_02004810(bankMask);
    return bankMask;
}

extern u16 data_0215cd6e;
/* Disable main BG extended palettes and return their VRAM banks to LCDC. */
s32 func_020053d0(void) {
    *(volatile u32 *)GX_REG_DISPCNT &= ~GX_BG_EXT_PALETTE_ENABLE;
    return func_02005398(&data_0215cd6e);
}

s32 func_020053f4(void) {
    /* Disable main OBJ extended palettes and return their VRAM banks to LCDC. */
    *(volatile u32 *)GX_REG_DISPCNT &= ~GX_OBJ_EXT_PALETTE_ENABLE;
    return func_02005398(&data_0215cd70);
}

s32 func_02005418(void) {
    return func_02005398(&data_0215cd68);
}

extern u16 data_0215cd6a;
s32 func_0200542c(void) {
    return func_02005398(&data_0215cd6a);
}

extern u16 data_0215cd6c;
s32 func_02005440(void) {
    return func_02005398(&data_0215cd6c);
}

extern u16 data_0215cd72;
s32 func_02005454(void) {
    return func_02005398(&data_0215cd72);
}

extern u16 data_0215cd74;
s32 func_02005468(void) {
    return func_02005398(&data_0215cd74);
}

s32 func_0200547c(void) {
    /* Disable sub-engine BG extended palettes and return their VRAM banks to LCDC. */
    *(volatile u32 *)0x04001000 &= ~0x40000000;
    return func_02005398(&data_0215cd76);
}

s32 func_020054a4(void) {
    /* Disable sub-engine OBJ extended palettes and return their VRAM banks to LCDC. */
    *(volatile u32 *)GXS_REG_DISPCNT &= ~GX_OBJ_EXT_PALETTE_ENABLE;
    return func_02005398(&data_0215cd78);
}

s32 func_020054cc(u16 *allocation) {
    /* Disable and unlock each VRAM bank in this allocation, then clear its mask. */
    u32 bankMask = *allocation;
    *allocation = 0;
    if (bankMask & VRAM_BANK_A) {
        *(volatile u8 *)VRAM_CONTROL_A = 0;
    }
    if (bankMask & VRAM_BANK_B) {
        *(volatile u8 *)VRAM_CONTROL_B = 0;
    }
    if (bankMask & VRAM_BANK_C) {
        *(volatile u8 *)VRAM_CONTROL_C = 0;
    }
    if (bankMask & VRAM_BANK_D) {
        *(volatile u8 *)VRAM_CONTROL_D = 0;
    }
    if (bankMask & VRAM_BANK_E) {
        *(volatile u8 *)VRAM_CONTROL_E = 0;
    }
    if (bankMask & VRAM_BANK_F) {
        *(volatile u8 *)VRAM_CONTROL_F = 0;
    }
    if (bankMask & VRAM_BANK_G) {
        *(volatile u8 *)VRAM_CONTROL_G = 0;
    }
    if (bankMask & VRAM_BANK_H) {
        *(volatile u8 *)VRAM_CONTROL_H = 0;
    }
    if (bankMask & VRAM_BANK_I) {
        *(volatile u8 *)VRAM_CONTROL_I = 0;
    }
    func_02008390((u16)bankMask, data_0215cd22);
    return bankMask;
}

u32 func_0200558c(void) {
    return func_020054cc(data_0215cd60);
}

u16 func_020055a0(void) {
    return data_0215cd60[7];
}

void func_020055b0(const u32 *src, volatile u32 *dst) {
    s32 i;
    for (i = 0; i < 12; i++) {
        *dst = src[i];
    }
}

void func_020055d4(const u32 *src, volatile u32 *dst) {
    s32 i;
    for (i = 0; i < 16; i++) {
        *dst = src[i];
    }
}

void func_020055f0(void) {
    /* Clear cached VRAM bank allocations and disable banks A through I. */
    data_0215cd60[0] = 0;
    data_0215cd60[1] = 0;
    data_0215cd60[2] = 0;
    data_0215cd60[3] = 0;
    data_0215cd60[4] = 0;
    data_0215cd60[5] = 0;
    data_0215cd60[6] = 0;
    data_0215cd60[7] = 0;
    data_0215cd60[8] = 0;
    data_0215cd60[9] = 0;
    data_0215cd60[10] = 0;
    data_0215cd60[11] = 0;
    data_0215cd60[12] = 0;
    *(volatile u32 *)VRAM_CONTROL_A = 0;
    *(volatile u8 *)VRAM_CONTROL_E = 0;
    *(volatile u8 *)VRAM_CONTROL_F = 0;
    *(volatile u8 *)VRAM_CONTROL_G = 0;
    *(volatile u16 *)VRAM_CONTROL_H = 0;
}

/* Sleep on the IRQ wait queue until a requested interrupt is recorded, optionally clearing old flags. */
void func_02005650(s32 clearPending, u32 irqMask) {
    u32 savedInterrupts = func_02008128();
    if (clearPending) {
        *(volatile u32 *)((u32)data_027e0000 + TICK_ALARM_IRQ_CHECK_OFFSET) &= ~irqMask;
    }
    func_0200813c(savedInterrupts);
    while (!(irqMask & *(volatile u32 *)((u32)data_027e0000 + TICK_ALARM_IRQ_CHECK_OFFSET))) {
        func_02006510(data_027e0060);
    }
}

void func_020056c4(void) {
}

/* Dispatch a one-shot DMA/timer callback and disable its IRQ unless retained. */
void func_020056c8(s32 callbackIndex) {
    u32 irqMask = 1 << data_02145ba8[callbackIndex];
    void (*callback)(void *) = *(void (**)(void *))(data_0215cd7c + callbackIndex * IRQ_CALLBACK_RECORD_BYTES);
    *(void (**)(void *))(data_0215cd7c + callbackIndex * IRQ_CALLBACK_RECORD_BYTES) = NULL;
    if (callback != NULL) {
        callback(*(void **)(data_0215cd84 + callbackIndex * IRQ_CALLBACK_RECORD_BYTES));
    }
    *(volatile u32 *)((u32)data_027e0000 + TICK_ALARM_IRQ_CHECK_OFFSET) |= irqMask;
    if (*(u32 *)(data_0215cd80 + callbackIndex * IRQ_CALLBACK_RECORD_BYTES) == 0) {
        func_020059e4(irqMask);
    }
}

void func_02005750(void) {
    func_020056c8(0);
}

extern void func_020056c8(s32);
void func_02005760(void) {
    func_020056c8(1);
}

void func_02005770(void) {
    func_020056c8(2);
}

void func_02005780(void) {
    func_020056c8(3);
}

extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern u8 data_027e0000[];
extern u8 data_027e0060[];
extern u8 data_0215cd7c[];
extern u16 data_02145ba8[];
extern u8 data_0215cd84[];
extern u8 data_0215cd80[];
void func_02005790(void) {
    func_020056c8(4);
}

void func_020057a0(void) {
    func_020056c8(5);
}

void func_020057b0(void) {
    func_020056c8(6);
}

void func_020057c0(void) {
    func_020056c8(7);
}

void func_020057d0(void) {
    *(u32 *)(data_027e0060 + 4) = 0;
    *(u32 *)data_027e0060 = 0;
}

/* Install the handler for selected IRQs, resetting DMA and timer callback records. */
void func_020057e8(u32 irqMask, u32 handler) {
    s32 irqIndex;
    for (irqIndex = 0; irqIndex < 0x16; irqIndex++) {
        if (irqMask & 1) {
            u8 *callbackRecord = NULL;
            if (irqIndex >= 8 && irqIndex <= 0xb) {
                callbackRecord = ((u8 (*)[12])data_0215cd7c)[irqIndex - 8];
            } else if (irqIndex >= 3 && irqIndex <= 6) {
                callbackRecord = ((u8 (*)[12])data_0215cd7c)[irqIndex + 1];
            } else {
                *(u32 *)(data_027e0000 + irqIndex * 4) = handler;
            }
            if (callbackRecord != NULL) {
                *(u32 *)(callbackRecord + 0) = handler;
                *(u32 *)(callbackRecord + 8) = 0;
                *(u32 *)(callbackRecord + 4) = 1;
            }
        }
        irqMask >>= 1;
    }
}

u32 func_02005870(u32 irqMask) {
    /* Return the installed handler for the first IRQ selected by the mask. */
    s32 irqIndex;
    u32 *handler = (u32 *)data_027e0000;
    for (irqIndex = 0; irqIndex < IRQ_HANDLER_COUNT; irqIndex++) {
        if (irqMask & 1) {
            if (irqIndex >= IRQ_DMA_FIRST_INDEX && irqIndex <= IRQ_DMA_LAST_INDEX) {
                return *(u32 *)(data_0215cd7c + (irqIndex - IRQ_DMA_FIRST_INDEX) * IRQ_CALLBACK_RECORD_BYTES);
            }
            if (irqIndex >= IRQ_TIMER_FIRST_INDEX && irqIndex <= IRQ_TIMER_LAST_INDEX) {
                return *(u32 *)(data_0215cd7c + (irqIndex + IRQ_TIMER_CALLBACK_INDEX_BIAS) * IRQ_CALLBACK_RECORD_BYTES);
            }
            return *handler;
        }
        irqMask >>= 1;
        handler++;
    }
    return 0;
}

#pragma push
#pragma scheduling off
/* Register a DMA completion callback, enable its IRQ, and save its previous enable bit. */
void func_020058fc(s32 dmaChannel, u32 callback, u32 callbackArg) {
    s32 recordOffset = dmaChannel * IRQ_CALLBACK_RECORD_BYTES;
    *(volatile u32 *)(data_0215cd7c + recordOffset) = callback;
    *(volatile u32 *)(data_0215cd84 + recordOffset) = callbackArg;
    *(volatile u32 *)(data_0215cd80 + recordOffset) = func_020059b4(1 << (dmaChannel + IRQ_DMA_FIRST_INDEX)) & (1 << (dmaChannel + IRQ_DMA_FIRST_INDEX));
}
#pragma pop
/* Register a timer completion callback and argument, enable its IRQ, and arm the callback. */
void func_02005944(s32 timerIndex, u32 callback, u32 callbackArgument) {
    s32 recordOffset = timerIndex * IRQ_CALLBACK_RECORD_BYTES;
    *(volatile u32 *)((u8 *)data_0215cdac + recordOffset) = callback;
    *(volatile u32 *)((u8 *)data_0215cdb4 + recordOffset) = callbackArgument;
    func_020059b4(1 << (timerIndex + IRQ_TIMER_FIRST_INDEX));
    *(volatile u32 *)((u8 *)data_0215cdb0 + recordOffset) = 1;
}
#pragma optimization_level 4
u32 func_02005988(u32 interruptMask) {
    /* Replace the enabled IRQ mask with master interrupts disabled, returning the old mask. */
    u16 masterEnable = *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = 0;
    u32 previousMask = *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET);
    *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET) = interruptMask;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = masterEnable;
    return previousMask;
}

/* Enable the requested interrupt sources atomically and return the previous mask. */
u32 func_020059b4(u32 interruptMask) {
    u16 savedMasterEnable = *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = 0;
    u32 previousMask = *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET);
    *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET) = previousMask | interruptMask;
    (void)*(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = savedMasterEnable;
    return previousMask;
}

/* Disable the requested interrupt sources atomically and return the previous mask. */
u32 func_020059e4(u32 interruptMask) {
    u16 savedMasterEnable = *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = 0;
    u32 previousMask = *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET);
    *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_ENABLE_OFFSET) = previousMask & ~interruptMask;
    (void)*(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = savedMasterEnable;
    return previousMask;
}

/* Acknowledge selected interrupt requests with interrupts disabled and return the prior flags. */
u32 func_02005a14(u32 requestMask) {
    u16 masterEnable = *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = 0;
    u32 previousRequests = *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_REQUEST_OFFSET);
    *(volatile u32 *)(OS_IRQ_MASTER_ENABLE_REGISTER + OS_IRQ_REQUEST_OFFSET) = requestMask;
    (void)*(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER;
    *(volatile u16 *)OS_IRQ_MASTER_ENABLE_REGISTER = masterEnable;
    return previousRequests;
}

extern u8 SDK_IRQ_STACKSIZE[];
/* Install the overflow and underflow guard words around the IRQ stack. */
void func_02005a40(void) {
    u32 dtcmBase = (u32)data_027e0000;
    *(volatile u32 *)(dtcmBase + OS_IRQ_STACK_HIGH_GUARD_OFFSET) = OS_IRQ_STACK_HIGH_GUARD;
    *(volatile u32 *)(dtcmBase + OS_IRQ_STACK_TOP_OFFSET - (u32)SDK_IRQ_STACKSIZE) = OS_IRQ_STACK_LOW_GUARD;
}

extern u16 data_0215cddc;
u16 func_02005a74(void) {
    return data_0215cddc;
}

/* Record the ARM7 reset notification, terminating on an unexpected OS FIFO command. */
void func_02005a84(u32 fifoTag, s32 message) {
    if ((u16)((message & 0x7f00) >> 8) == 0x10) {
        data_0215cddc = 1;
        return;
    }
    func_02008414();
}

/* Retry until the OS command has been sent to ARM7 through the PXI FIFO. */
void func_02005ab4(u32 command) {
    while (func_0200a6e4(PXI_FIFO_TAG_OS, command << OS_FIFO_COMMAND_SHIFT, 0) != 0) {}
}

extern s32 data_0215cde0;
extern void func_02005bfc(s32, s32, s32);
extern void func_02008e24(s32, void *, s32);
extern void func_02005c80(s32, s32, s32);
