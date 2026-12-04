/* 8 functions from 0x01FF8000 to 0x01FF852C (itcm), found by ds-decomp. */
#include "common.h"

typedef struct {
    u32 x;
} Word_01ff82b4;

extern u32 func_02005a74(void);
extern void func_01ff82c8();
extern void func_01ff81e4(void);
extern void (*data_027e0000[])(void);

void func_01ff8000(void) {
    volatile u32 *p = (volatile u32 *)0x4000210;
    u32 flags, bit, n;
    if (p[-2] == 0) return;
    flags = p[0] & p[1];
    if (flags == 0) return;
    do {
        n = __builtin_clz(flags);
        bit = 0x80000000U >> n;
        flags &= ~bit;
    } while (flags != 0);
    p[1] = bit;
    data_027e0000[31 - n]();
}

void func_01ff81b8(void) {
    while (func_02005a74() == 0) {
    }
    *(volatile u16 *)0x4000208 = 0;
    func_01ff82c8(0);
    func_01ff81e4();
}

void func_01ff82b4(u32 val,s32 dst,s32 size) { s32 end=dst+size; again: if(dst<end) { *(u32*)dst=val;dst+=4;goto again; } }

extern u32 data_02fffe60;
/* Read ROM sectors by polling the card bus, copying only the requested word range. */
void func_01ff8388(u32 romOffset, u8 *destination, s32 byteCount) {
    u32 control = (*(u32 *)CARD_BOOT_ROMCTRL & ~CARD_ROMCTRL_BLOCK_SIZE_MASK) | CARD_ROMCTRL_READ_512;
    s32 position = -(s32)(romOffset & CARD_ROM_SECTOR_MASK);
    u32 status;

    while (*(volatile u32 *)CARD_ROMCTRL_REGISTER & CARD_ROMCTRL_BUSY) {}
    *(volatile u8 *)CARD_AUXSPICNT_HIGH = CARD_BUS_ENABLE;
    for (romOffset += position; position < byteCount; romOffset += CARD_ROM_SECTOR_BYTES) {
        *(volatile u8 *)CARD_COMMAND_REGISTER = CARD_READ_COMMAND;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 1) = romOffset >> 24;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 2) = romOffset >> 16;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 3) = romOffset >> 8;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 4) = romOffset;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 5) = 0;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 6) = 0;
        *(volatile u8 *)(CARD_COMMAND_REGISTER + 7) = 0;
        *(volatile u32 *)CARD_ROMCTRL_REGISTER = control;
        do {
            status = *(volatile u32 *)CARD_ROMCTRL_REGISTER;
            if (status & CARD_ROMCTRL_DATA_READY) {
                u32 word = *(volatile u32 *)CARD_DATA_REGISTER;
                if (position >= 0 && position < byteCount) {
                    *(u32 *)(destination + position) = word;
                }
                position += 4;
            }
        } while (status & CARD_ROMCTRL_BUSY);
    }
}

extern void func_02008128(void);
extern void func_0200813c(void);
typedef struct {
    volatile u32 src;
    volatile u32 dest;
    volatile u32 ctrl;
} Dma_01ff845c;
unsigned long func_01ff845c(u32 dmaNo,u32 src,u32 dest,u32 ctrl,u32 flags) {
 volatile u32 *p;
 u32 noWait=flags&1;
 u32 fix;
 if(!noWait) func_02008128();
 p=(volatile u32 *)(0x040000b0+dmaNo*12);
 if(flags&0x10) {
 *(volatile u32 *)(0x040000e0+dmaNo*4)=src;
 src=0x040000e0+((dmaNo*2)*2);
 } else if(flags&0x20) {
 *(volatile u16 *)(0x040000e0+dmaNo*4)=(u16)src;
 src=0x040000e0+dmaNo*4;
 }
 ((volatile u32 *)(0x040000b0+dmaNo*12))[0]=src;
 p[1]=dest; p[2]=ctrl;
 fix=flags&2;
 if(fix) {
 (void)*(volatile u32 *)0x040000b0;
 (void)*(volatile u32 *)0x040000b0;
 if(!(flags&4)&&dmaNo==0) {
 ((volatile u32 *)(0x040000b0+dmaNo*12))[0]=0;
 ((volatile u32 *)(0x040000b0+dmaNo*12))[1]=0;
 ((volatile u32 *)(0x040000b0+dmaNo*12))[2]=0x81400001;
 }
 }
 if(!noWait) func_0200813c();
 if(fix) {
 (void)*(volatile u32 *)0x040000b0;
 return *(volatile u32 *)0x040000b0;
 }
}

