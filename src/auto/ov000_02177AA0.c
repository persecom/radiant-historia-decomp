/* 15 functions from 0x02177AA0 to 0x02178598 (ov000), found by ds-decomp. */
#include "common.h"

extern s32 func_ov000_021781fc(void *, void *, u32, u32);

typedef struct {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u8 s[0x100];
} Rc4State;


extern s32 func_02005df8(void);
extern void func_0200f9b0(u32);
extern u32 func_ov000_02177ad0(void *, u32);
extern void func_02010c40(s32, u32, void *, u32, s32, s32, s32);
extern void func_0200fa20(u32);
extern void func_02005e50(u32);
#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
/* Compare fingerprints of raw card sectors and SDK reads, preserving the card command registers. */
u32 func_ov000_02177b0c(void) {
    u32 sectorBuffer[0x80];
    u32 fingerprints[7];
    u8 savedCommand[8];
 u8 *savedByte;
    u32 cardLockId;
    u32 romAddress = 0x1000;
    s32 sectorIndex, index;
    u8 *destination;
    u32 verificationCode;

    cardLockId = (u16)func_02005df8();
    func_0200f9b0(cardLockId);

    destination = (u8 *)sectorBuffer;
    sectorIndex=0;
 do {
        u32 ioBaseUnit = 1;
        u32 alignmentBias = 5;
        volatile u8 *ioRegisters = (volatile u8 *)(ioBaseUnit << 26);
        u16 savedExmemcnt = *(volatile u16 *)0x04000204;
        u32 headerControlAddress;
        u32 transferControl;
        s32 byteOffset;
        u32 transferAddress;


        *(volatile u16 *)0x04000204 &= ~0x800;
        headerControlAddress = ((((*(volatile u8 *)(ioRegisters + 0x4000) & 1) + 5) << 18) - 13) << 5;
        transferControl = (*(volatile u32 *)headerControlAddress & ~0x07000000) | 0xa1000000;
        byteOffset = -(s32)(romAddress & (0x204 - alignmentBias));
        while (*(volatile u32 *)(ioRegisters + CARD_ROMCTRL_OFFSET) & 0x80000000) {}
        *(volatile u8 *)(ioRegisters + 0x1a1) = 0x80;
        savedByte=savedCommand;
 index=0;
 do {
            *savedByte++ = ((volatile u8 *)0x040001a8)[index];
        } while (++index < 8);
        transferAddress = romAddress + byteOffset;
        while (byteOffset < CARD_VERIFY_SECTOR_BYTES) {
 u8 command = CARD_READ_COMMAND;
 volatile u8 *commandRegisters=(volatile u8 *)0x04000000;
            commandRegisters[CARD_COMMAND_OFFSET] = command;
            commandRegisters[0x1a9] = (u8)(transferAddress >> 24);
            commandRegisters[0x1aa] = (u8)(transferAddress >> 16);
            commandRegisters[0x1ab] = (u8)(transferAddress >> 8);
            commandRegisters[0x1ac] = (u8)transferAddress;
            commandRegisters[0x1ad] = 0;
            commandRegisters[0x1ae] = 0;
            commandRegisters[0x1af] = 0;
            *(volatile u32 *)(ioRegisters + CARD_ROMCTRL_OFFSET) = transferControl;
            do {
                if (*(volatile u32 *)(ioRegisters + CARD_ROMCTRL_OFFSET) & 0x00800000) {
                    u32 word = *(volatile u32 *)(ioRegisters + CARD_DATA_OFFSET);
                    if (byteOffset >= 0 && byteOffset < CARD_VERIFY_SECTOR_BYTES) {
                        *(u32 *)(destination + byteOffset) = word;
                    }
                    byteOffset += 4;
                }
            } while (*(volatile u32 *)(ioRegisters + CARD_ROMCTRL_OFFSET) & 0x80000000);
            transferAddress += CARD_VERIFY_SECTOR_BYTES;
        }
        savedByte=savedCommand;
 index=0;
 do {
            ((volatile u8 *)0x040001a8)[index] = *savedByte++;
        } while (++index < 8);
        *(volatile u16 *)(ioRegisters + 0x204) = savedExmemcnt;
        fingerprints[0 + sectorIndex] = func_ov000_02177ad0(sectorBuffer, CARD_VERIFY_SECTOR_BYTES);
        func_02010c40(-1, romAddress + 0x7000, sectorBuffer, CARD_VERIFY_SECTOR_BYTES, 0, 0, 0);
        fingerprints[3 + sectorIndex] = func_ov000_02177ad0(sectorBuffer, CARD_VERIFY_SECTOR_BYTES);
        romAddress += CARD_VERIFY_SECTOR_BYTES;
    } while (++sectorIndex < 3);

    func_0200fa20(cardLockId);
    func_02005e50(cardLockId);

    index=0;
 do {
        if (fingerprints[3 + 0] != fingerprints[0 + index]) {
            verificationCode = 0xfb;
            goto clear;
        }
    } while (++index < 3);
    if (fingerprints[3 + 0] == fingerprints[3 + 1] && fingerprints[3 + 0] == fingerprints[3 + 2]) {
        verificationCode = 0xfb;
    } else {
        verificationCode = 0xf1;
    }

clear:
    index=0;
 do {
        sectorBuffer[index] = index;
    } while (++index < 0x80);
    return verificationCode * 0xb3;
}
#pragma push
#pragma opt_propagation off
#pragma opt_loop_invariants off
u32 func_ov000_02177d4c(void) {
    u32 buf[0x80];
    u32 hash[7];
    u8 saved_cmd[8];
 u8 *saved;
    u32 lock_id;
    u32 addr = 0x1000;
    s32 i, j;
    u8 *dst;
    u32 res;

    lock_id = (u16)func_02005df8();
    func_0200f9b0(lock_id);

    dst = (u8 *)buf;
    i=0;
 do {
        u32 c1 = 1;
        u32 c5 = 5;
        volatile u8 *io = (volatile u8 *)(c1 << 26);
        u16 exmem = *(volatile u16 *)0x04000204;
        u32 hdr_addr;
        u32 ctrl;
        s32 pos;
        u32 cur_addr;


        *(volatile u16 *)0x04000204 &= ~0x800;
        hdr_addr = ((((*(volatile u8 *)(io + 0x4000) & 1) + 5) << 18) - 13) << 5;
        ctrl = (*(volatile u32 *)hdr_addr & ~0x07000000) | 0xa1000000;
        pos = -(s32)(addr & (0x204 - c5));
        while (*(volatile u32 *)(io + 0x1a4) & 0x80000000) {}
        *(volatile u8 *)(io + 0x1a1) = 0x80;
        saved=saved_cmd;
 j=0;
 do {
            *saved++ = ((volatile u8 *)0x040001a8)[j];
        } while (++j < 8);
        cur_addr = addr + pos;
        while (pos < 0x200) {
 u8 command = 0xb7;
 volatile u8 *cmd=(volatile u8 *)0x04000000;
            cmd[0x1a8] = command;
            cmd[0x1a9] = (u8)(cur_addr >> 24);
            cmd[0x1aa] = (u8)(cur_addr >> 16);
            cmd[0x1ab] = (u8)(cur_addr >> 8);
            cmd[0x1ac] = (u8)cur_addr;
            cmd[0x1ad] = 0;
            cmd[0x1ae] = 0;
            cmd[0x1af] = 0;
            *(volatile u32 *)(io + 0x1a4) = ctrl;
            do {
                if (*(volatile u32 *)(io + 0x1a4) & 0x00800000) {
                    u32 word = *(volatile u32 *)(io + 0x100010);
                    if (pos >= 0 && pos < 0x200) {
                        *(u32 *)(dst + pos) = word;
                    }
                    pos += 4;
                }
            } while (*(volatile u32 *)(io + 0x1a4) & 0x80000000);
            cur_addr += 0x200;
        }
        saved=saved_cmd;
 j=0;
 do {
            ((volatile u8 *)0x040001a8)[j] = *saved++;
        } while (++j < 8);
        *(volatile u16 *)(io + 0x204) = exmem;
        hash[0 + i] = func_ov000_02177ad0(buf, 0x200);
        func_02010c40(-1, addr + 0x7000, buf, 0x200, 0, 0, 0);
        hash[3 + i] = func_ov000_02177ad0(buf, 0x200);
        addr += 0x200;
    } while (++i < 3);

    func_0200fa20(lock_id);
    func_02005e50(lock_id);

    j=0;
 do {
        if (hash[3 + 0] != hash[0 + j]) {
            res = 0xf1;
            goto clear;
        }
    } while (++j < 3);
    if (hash[3 + 0] == hash[3 + 1] && hash[3 + 0] == hash[3 + 2]) {
        res = 0xf1;
    } else {
        res = 0xfb;
    }

clear:
    j=0;
 do {
        buf[j] = j;
    } while (++j < 0x80);
    return res * 0xbf;
}
#pragma pop
u32 func_ov000_02178004(void) {
    return 0xaa65;
}

u32 func_ov000_02178010(void) {
    return 0xa99f;
}

#pragma opt_propagation on
