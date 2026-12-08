/* 34 functions from 0x020101F8 to 0x020111D4 (main), found by ds-decomp. */
#include "common.h"
#include "card_rom_read.h"
#include "card_transfer.h"
extern u32 data_0215cdf0[4];
extern void func_0201088c(void);

extern s32 func_0200a6e4(s32, s32, s32);
extern void WaitByLoop(s32);

extern u8 data_0215f78c[148];
extern void func_01ff8000(void);
extern u32 func_02007490(void);
extern u32 func_020108d8(u32, void *, u32, u32);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern s32 func_02005df8(void);
extern void func_0200f9b0(u16);
extern void func_0200fa20(u16);
extern void func_02005e50(u16);

extern void func_0201076c(void);
extern void func_02010f58();
extern void func_02010f20(void);
extern void func_0200fc34(u32, u32);
extern void func_0200e8a8(void);
extern void func_02010fa8(s32, s32);
extern void func_0201082c(u32);
extern void func_0200fddc();
typedef struct { u32 field_0; } ZeroTarget_0215f120;
typedef struct {
    u16 field_0;
    u8 pad_2[3];
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad_6[2];
    u32 field_8;
} CtrdgInfo_02011054;
typedef struct {
    u8 pad_0[0xac];
    u32 field_ac;
    u8 pad_b0[2];
    u8 field_b2;
    u8 pad_b3[0xb];
    u16 field_be;
} CtrdgRom_02011054;
static inline void set_zero_0210b10(ZeroTarget_0215f120 *p, u32 v) { p->field_0 = v; }
extern u8 data_0215f120[1312];
static inline void set_status_020101f8(u32 status) { (*(ZeroTarget_0215f120 **)data_0215f120)->field_0 = status; }
extern void func_020059e4(u32);
extern void func_02005a14(u32);
extern void func_020059b4(u32);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_020057e8(u32, void *);
extern u8 data_0215f760[16];
extern u8 data_0215f770[28];
extern void *func_0200fe28(u32);
extern void func_0200fe64(u32, u32, u32);
extern void func_0200fe80(u32, u32, u32);
extern void func_02010e40(void);

extern u32 data_0215fa20[3];
extern u8 data_0215f660[256];
extern u8 data_0215f120[1312];
extern void func_0200ff10(void *, s32, s32);
extern void func_02000b64(void *);
extern void func_0200f95c(void);
extern u32 func_0200fb6c(void);
extern void func_02008414(void);
extern void func_0200fd64(void *, s32, u32, u32);
extern void func_02010060(void);
extern void func_0200fca4(void (*)(void), u32);
extern void func_020101f8(void *);

extern void func_0200fb84(void);
#pragma push
#pragma opt_lifetimes off

#pragma pop

/* Query cartridge state, then read one byte into the shared transfer buffer. */
void func_02010540(u32 **context) {
    func_0200ff10(context, 2, 1);
    (*context)[CARD_REQUEST_SOURCE_WORD] = 0;
    (*context)[CARD_REQUEST_DESTINATION_WORD] = (u32)data_0215f660;
    (*context)[CARD_REQUEST_LENGTH_WORD] = 1;
    func_0200ff10(context, CARD_COMMAND_READ, 1);
}

void func_02010590(u32 requiredCapabilities, u32 callback, u32 callbackArg) {
    /* Check cartridge access and reserve the transfer completion callback. */
    func_02000b64((void *)0x02000bac);
    func_0200f95c();
    if ((requiredCapabilities & func_0200fb6c()) != requiredCapabilities) {
        func_02008414();
    }
    func_0200fd64(data_0215f120, 1, callback, callbackArg);
}

void func_020105e0(u32 sourceAddress, u32 destinationAddress, u32 byteCount, u32 callback, u32 callbackArg, u32 asynchronous, u32 command, u32 retries, u32 mode) {
    /* Configure a cartridge transfer and dispatch it synchronously or on the worker thread. */
    u32 requiredCapabilities = 1;
    if (mode != 0) {
        requiredCapabilities = 2;
    }
    func_02010590(requiredCapabilities, callback, callbackArg);
    ((CardTransferContext *)data_0215f120)->source = sourceAddress;
    ((CardTransferContext *)data_0215f120)->destination = destinationAddress;
    ((CardTransferContext *)data_0215f120)->remaining = byteCount;
    ((CardTransferContext *)data_0215f120)->command = command;
    ((CardTransferContext *)data_0215f120)->retries = retries;
    ((CardTransferContext *)data_0215f120)->mode = mode;
    func_0200fca4(func_02010060, asynchronous);
}

/* Configure the backup device type and synchronously probe it with a one-byte read. */
void func_0201064c(void *backupType) {
    if (backupType == NULL) {
        func_02008414();
    }
    func_02010590(0, 0, 0);
    func_020101f8(backupType);
    func_0200fca4((void (*)(void))func_02010540, 0);
}

extern void func_020101f8(void *);
u32 func_0201068c(void) {
    return *(u32 *)(*(u8 **)data_0215f120 + 0x1c);
}

void func_020106a0(void) {
    func_0200fb84();
}

extern void func_0200fba4(void);
void func_020106ac(void) {
    func_0200fba4();
}

/* Wait for the cartridge bus and write an opcode with its big-endian address argument. */
void func_020106b8(u32 opcode, u32 address) {
    u32 commandFirst = (address >> 8) | (opcode << 24);
    u32 commandSecond = address << 24;
    while (*(volatile u32 *)CARD_ROMCTRL_REGISTER & CARD_ROMCTRL_BUSY) {
    }
    *(volatile u16 *)CARD_AUXSPICNT_REGISTER = (*(volatile u16 *)CARD_AUXSPICNT_REGISTER & ~CARD_AUXSPICNT_SPI_MODE) | CARD_AUXSPICNT_ROM_ENABLE_IRQ;
    *(volatile u32 *)CARD_COMMAND_REGISTER = ((commandFirst & 0xff000000) >> 24) | ((commandFirst & 0x00ff0000) >> 8) | ((commandFirst & 0x0000ff00) << 8) | (commandFirst << 24);
    *(volatile u32 *)CARD_COMMAND_SECOND_REGISTER = ((commandSecond & 0xff000000) >> 24) | ((commandSecond & 0x00ff0000) >> 8) | ((commandSecond & 0x0000ff00) << 8) | (commandSecond << 24);
}

/* Issue a 512-byte ROM read with the boot header's cartridge timing settings. */
void func_02010738(u32 romAddress) {
    func_020106b8(CARD_ROM_READ_OPCODE, romAddress);
    *(volatile u32 *)CARD_ROM_READ_CONTROL_REGISTER = (*(volatile u32 *)CARD_BOOT_ROM_CONTROL_ADDRESS & ~CARD_ROM_BLOCK_SIZE_MASK) | CARD_ROM_READ_START_512;
}

/* Issue a ROM-ID read and discard the returned word. */
void func_0201076c(void) {
    u32 zero = 0;
    func_020106b8(0xb8, zero);
    {
        u32 control = *(volatile u32 *)0x2fffae0;
        control = (control & ~CARD_ROMCTRL_BLOCK_SIZE_MASK) | 0xa7000000;
        *(volatile u32 *)CARD_ROMCTRL_REGISTER = control & (zero - 0x2000);
    }
    while ((*(volatile u32 *)CARD_ROMCTRL_REGISTER & CARD_ROMCTRL_DATA_READY) == 0) {
    }
    (void)*(volatile u32 *)CARD_DATA_REGISTER;
}

u32 func_020107c4(void) {
    /* Read the cartridge's D6 status word when supported by the boot card flags. */
    u32 zero = 0;
    u32 bootCardFlagsAddress = 0x2fffc00;
    if ((*(volatile u32 *)bootCardFlagsAddress & 0x20000000) == 0) {
        return 0x20;
    }
    func_020106b8(0xd6, zero);
    {
        u32 control = *(volatile u32 *)(bootCardFlagsAddress - 0x120);
        control = (control & ~CARD_ROMCTRL_BLOCK_SIZE_MASK) | 0xa7000000;
        *(volatile u32 *)CARD_ROMCTRL_REGISTER = control & (zero - 0x2000);
    }
    while ((*(volatile u32 *)CARD_ROMCTRL_REGISTER & CARD_ROMCTRL_DATA_READY) == 0) {
    }
    return *(volatile u32 *)CARD_DATA_REGISTER;
}

/* Issue cartridge command B5 when requested status bits are set, then poll until status bit 0x20 is set. */
void func_0201082c(u32 statusMask)
{
    unsigned int zero;
    u32 status = func_020107c4();
    if ((statusMask & status) == 0) {
        return;
    }
    func_0201088c();
    status = func_020107c4();
    if (status & 0x20) {
        if (!data_0215cdf0) {
        }
        return;
    }
    {
        u32 sleepMilliseconds = 1;
        zero = 0;
        while (1) {
            do {
                if (data_0215cdf0[zero] == zero) { break; }
                if (func_02007a68() == zero) { break; }
                func_020066e0(sleepMilliseconds);
            } while (0);
            status = func_020107c4();
            if (status & 0x20) {
                break;
            }
        }
    }
}

void func_0201088c(void) {
    /* Issue cartridge command B5 without a data block and wait for the bus to become idle. */
    u32 zero = 0;
    func_020106b8(0xb5, zero);
    {
        u32 control = *(volatile u32 *)0x2fffae0;
        control = (control & ~CARD_ROMCTRL_BLOCK_SIZE_MASK) | 0xa0000000;
        *(volatile u32 *)CARD_ROMCTRL_REGISTER = control & (zero - 0x2000);
    }
    while (*(volatile u32 *)CARD_ROMCTRL_REGISTER & CARD_ROMCTRL_BUSY) {}
}

extern u32 data_02145c1c;
extern u32 data_0215f820[128];
extern void func_02010738(u32);
extern void func_02009008(const void *, void *, u32);
static inline void fifo_fill_020108d8(u32 *buf) {
    u32 word;
    u32 ctrl;
    u32 i;
    i = 0;
    do {
        ctrl = *(volatile u32 *)0x040001a4;
        if (ctrl & 0x800000) {
            word = *(volatile u32 *)0x04100010;
            if (i < 0x80) {
                buf[i] = word;
                i++;
            }
        }
    } while (ctrl & 0x80000000);
}
#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
#pragma peephole off
#pragma opt_register_coloring off
u32 func_020108d8(u32 arg0, void *arg1, u32 arg2, u32 arg3) {
u32 ret=arg3,cached_page=data_02145c1c;
u32 *buf;u32 page,chunk;
while(arg3>0) {
page=arg2&-0x200;buf=(u32 *)arg1;chunk=0x200;
if(page==cached_page) buf=data_0215f820;
else {
if(page!=arg2 || ((u32)arg1&3)!=0 || arg3<chunk) {buf=data_0215f820;cached_page=page;}
func_02010738(page);
{
u32 i=0,ctrl;do {
ctrl=*(volatile u32 *)0x040001a4;
if(ctrl&0x800000) {u32 word=*(volatile u32 *)0x04100010;if(i<0x80){buf[i]=word;i++;}}
}while(ctrl&0x80000000);}
}
if(buf==data_0215f820){u32 off=arg2-page;chunk=0x200-off;if(arg3<=chunk)chunk=arg3;func_02009008((u8 *)data_0215f820+off,arg1,chunk);}
arg1=(u8 *)arg1+chunk;arg2+=chunk;arg3-=chunk;
}
func_0201076c();func_02010f58();data_02145c1c=cached_page;return ret;
}
#pragma pop
/* Advance the ROM DMA by one page, then stop the transfer and invoke its completion callback. */
void func_020109f4(void) {
    u32 *request = *(u32 **)(data_0215f760 + CARD_DMA_ACTIVE_REQUEST);
    if (request == NULL) {
        return;
    }
    request[CARD_DMA_REQUEST_SOURCE] += CARD_DMA_PAGE_BYTES;
    request[CARD_DMA_REQUEST_DESTINATION] += CARD_DMA_PAGE_BYTES;
    request[CARD_DMA_REQUEST_REMAINING] -= CARD_DMA_PAGE_BYTES;
    if (request[CARD_DMA_REQUEST_REMAINING] != 0) {
        func_02010738(request[CARD_DMA_REQUEST_SOURCE]);
        return;
    }
    {
        void (**dmaOperations)(u32) = *(void (***)(u32))(data_0215f120 + CARD_READ_DMA_OPERATIONS);
        dmaOperations[CARD_DMA_OPERATION_STOP](*(u32 *)(data_0215f120 + CARD_READ_DMA_CHANNEL));
    }
    func_020059e4(CARD_TRANSFER_IRQ_MASK);
    func_02005a14(CARD_TRANSFER_IRQ_MASK);
    *(u32 **)(data_0215f760 + CARD_DMA_ACTIVE_REQUEST) = NULL;
    func_0201076c();
    func_02010f58();
    if (request[CARD_DMA_REQUEST_CALLBACK] != 0) {
        ((void (*)(u32))request[CARD_DMA_REQUEST_CALLBACK])(request[CARD_DMA_REQUEST_CALLBACK_ARGUMENT]);
    }
}

/* Arm the card-transfer IRQ and DMA for the first 512-byte page of a ROM read request. */
void func_02010a94(u8 *request) {
    u32 interruptState = func_02008128();
    *(u32 **)(data_0215f760 + CARD_DMA_ACTIVE_REQUEST) = request;
    func_020057e8(CARD_TRANSFER_IRQ_MASK, func_020109f4);
    func_02005a14(CARD_TRANSFER_IRQ_MASK);
    func_020059b4(CARD_TRANSFER_IRQ_MASK);
    func_0200813c(interruptState);
    {
        void (**dmaOperations)(u32, u32, u32, u32) = *(void (***)(u32, u32, u32, u32))(data_0215f120 + CARD_READ_DMA_OPERATIONS);
        dmaOperations[CARD_DMA_OPERATION_START](*(u32 *)(data_0215f120 + CARD_READ_DMA_CHANNEL), CARD_DMA_DATA_REGISTER, *(u32 *)(request + CARD_DMA_REQUEST_DESTINATION * 4), CARD_DMA_PAGE_BYTES);
    }
    func_02010738(*(u32 *)(request + CARD_DMA_REQUEST_SOURCE * 4));
}

#pragma peephole off
/* Check the card ID, wait for the backup status, and complete the request successfully. */
void func_02010b10(void) {
    func_0201076c();
    func_02010f58();
    func_0201082c(8);
    *(u32 *)*(u32 **)data_0215f120 = CARD_RESULT_SUCCESS;
    func_0200fddc(data_0215f120);
}
s32 func_02010b40(u32 dmaChannel, u32 destination, u32 sourceOffset, u32 size) {
    /* Validate direct ROM DMA alignment and reject destinations overlapping either TCM region. */
    s32 valid = 0;
    s32 outsideTcm = 0;
    s32 alignedDestination = 0;
    if ((dmaChannel <= CARD_DMA_MAX_CHANNEL) && (size != 0) && ((destination & CARD_DMA_DESTINATION_ALIGNMENT_MASK) == 0)) {
        s32 outsideItcm = 1;
        if ((destination + size > (u32)func_01ff8000) && (destination < CARD_DMA_ITCM_END)) {
            outsideItcm = 0;
        }
        if (outsideItcm) {
            alignedDestination = 1;
        }
    }
    if (alignedDestination) {
        s32 outsideDtcm = 1;
        if ((destination + size > func_02007490()) && (destination < func_02007490() + CARD_DMA_DTCM_SIZE)) {
            outsideDtcm = 0;
        }
        if (outsideDtcm) {
            outsideTcm = 1;
        }
    }
    if (outsideTcm) {
        if (((sourceOffset | size) & CARD_DMA_PAGE_ALIGNMENT_MASK) == 0) {
            valid = 1;
        }
    }
    return valid;
}

/* Run the pending ROM read, check card removal, and store successful completion. */
void func_02010bf4(u8 *cardCommon) {
    ((void (*)(u32, u32, u32, u32))((u32 *)data_0215f760)[CARD_ROM_READ_FUNCTION / 4])(0, *(u32 *)(cardCommon + CARD_READ_DESTINATION), *(u32 *)(cardCommon + CARD_READ_SOURCE), *(u32 *)(cardCommon + CARD_READ_SIZE));
    func_0201076c();
    func_02010f58();
    func_0201082c(8);
    **(u32 **)data_0215f120 = 0;
}

void func_02010c40(u32 dmaId, u32 sourceOffset, u32 destination, u32 byteCount, u32 completionCallback, u32 completionArgument, u32 asynchronous) {
    /* Submit completionCallback ROM read through aligned DMA when possible, otherwise use the worker read path. */
    u8 *cardCommon = data_0215f120;
    u32 one = 1;
    u32 sourceAddress;
    u32 interruptState;
    func_0200f95c();
    if (!(func_0200fb6c() & 4)) func_02008414();
    func_0200fd64(cardCommon, one, completionCallback, completionArgument);
    *(void **)(cardCommon + CARD_READ_DMA_OPERATIONS) = func_0200fe28(dmaId);
    *(u32 *)(cardCommon + CARD_READ_DMA_CHANNEL) = *(void **)(cardCommon + CARD_READ_DMA_OPERATIONS) ? (dmaId & 3) : (one - 2);
    if (*(u32 *)(cardCommon + CARD_READ_DMA_CHANNEL) <= 3) {
        ((void (**)(u32))*(void **)(cardCommon + CARD_READ_DMA_OPERATIONS))[1](*(u32 *)(cardCommon + CARD_READ_DMA_CHANNEL));
    }
    *(u32 *)(cardCommon + CARD_READ_DESTINATION) = destination;
    sourceAddress = sourceOffset + *(u32 *)data_0215f760;
    *(u32 *)(cardCommon + CARD_READ_SOURCE) = sourceAddress;
    *(u32 *)(cardCommon + CARD_READ_SIZE) = byteCount;
    *(void (**)(void))(data_0215f760 + CARD_ROM_COMPLETION) = func_02010b10;
    *(u32 *)(data_0215f760 + CARD_ROM_PROGRESS) = 0;
    *(u32 *)(data_0215f760 + CARD_ROM_SOURCE) = sourceAddress;
    *(u32 *)(data_0215f760 + CARD_ROM_DESTINATION) = destination;
    *(u32 *)(data_0215f760 + CARD_ROM_SIZE) = byteCount;
    *(u32 *)(data_0215f760 + CARD_ROM_TRANSFERRED) = 0;
    if (*(u32 *)(data_0215f760 + CARD_ROM_READ_FUNCTION) == (u32)func_020108d8 && func_02010b40(*(u32 *)(cardCommon + CARD_READ_DMA_CHANNEL), destination, sourceAddress, byteCount)) {
        interruptState = func_02008128();
        if (*(u32 *)(data_0215f760 + CARD_ROM_CACHE_ENABLED)) func_0200fe64(*(u32 *)(cardCommon + CARD_READ_DESTINATION), *(u32 *)(cardCommon + CARD_READ_SIZE), *(u32 *)(cardCommon + 0xc));
        if (((u32 *)&data_02145c1c)[1]) func_0200fe80(*(u32 *)(cardCommon + CARD_READ_DESTINATION), *(u32 *)(cardCommon + CARD_READ_SIZE), *(u32 *)(cardCommon + 0x10));
        func_0200813c(interruptState);
        func_02010a94(data_0215f770);
        if (!asynchronous) func_02010e40();
    } else {
        if (*(u32 *)(data_0215f760 + CARD_ROM_CACHE_ENABLED)) func_0200fe64(*(u32 *)(cardCommon + CARD_READ_DESTINATION), *(u32 *)(cardCommon + CARD_READ_SIZE), *(u32 *)(cardCommon + 0xc));
        func_0200fca4((void (*)(void))func_02010bf4, asynchronous);
    }
}

void func_02010dc8(void) {
    /* Install the CPU ROM reader and load the block following the used ROM image. */
    ((u32 *)data_0215f760)[3] = (u32)func_020108d8;
    if (func_020081e0() == 1) {
        if (*(u32 *)(func_0200f9a4() + 0x80) != 0) {
            u16 lockId = (u16)func_02005df8();
            func_0200f9b0(lockId);
            func_020108d8(0, data_0215f78c, *(u32 *)(func_0200f9a4() + 0x80), 0x88);
            func_0200fa20(lockId);
            func_02005e50(lockId);
        }
    }
}

void func_02010e40(void) {
    func_0200fb84();
}

extern u8 data_0215f78c[148];
extern void func_0200a56c(void);
extern void func_0200a674(s32, void (*)(void));
extern void func_02010e80();
extern void func_01ff8000(void);
extern u32 func_02007490(void);
extern s32 func_020081e0(void);
extern u8 *func_0200f9a4(void);
extern s32 func_02005df8(void);
extern void func_0200f9b0(u16);
extern void func_0200fa20(u16);
extern void func_02005e50(u16);
void func_02010e4c(void) {
    /* Clear card-removal state and register the ARM7 notification handler. */
    func_0200a56c();
    data_0215fa20[CARD_REMOVAL_RESET_COUNT] = 0;
    data_0215fa20[CARD_REMOVAL_DETECTED] = 0;
    func_0200a674(CARD_REMOVAL_FIFO_TAG, func_02010e80);
    data_0215fa20[CARD_REMOVAL_CALLBACK] = 0;
}

void func_02010e80(u32 fifoTag, u32 message, u32 fifoError) {
    /* Latch card removal and terminate unless the registered callback vetoes it. */
    s32 shouldTerminate;
    u32 code = message & CARD_REMOVAL_MESSAGE_MASK;
    if (code == CARD_REMOVAL_MESSAGE_PULLED_OUT) {
        if (data_0215fa20[CARD_REMOVAL_DETECTED] != 0) {
            return;
        }
        shouldTerminate = 1;
        data_0215fa20[CARD_REMOVAL_DETECTED] = 1;
        func_0200fc34(1, 0);
        if (data_0215fa20[CARD_REMOVAL_CALLBACK] != 0) {
            shouldTerminate = ((s32 (*)(void))data_0215fa20[CARD_REMOVAL_CALLBACK])();
        }
        if (shouldTerminate == 0) {
            return;
        }
        func_02010f20();
    } else if (code == CARD_REMOVAL_MESSAGE_RESET) {
        data_0215fa20[CARD_REMOVAL_RESET_COUNT] += 1;
        data_0215fa20[CARD_REMOVAL_DETECTED] = 0;
        func_0200fc34(2, 0);
    } else {
        func_02008414();
    }
}

extern u32 data_0215fa20[3];
extern u8 data_0215f660[256];
extern u8 data_0215f120[1312];
extern void func_0200ff10(void *, s32, s32);
extern void func_02000b64(void *);
extern void func_0200f95c(void);
extern u32 func_0200fb6c(void);
extern void func_02008414(void);
extern void func_0200fd64(void *, s32, u32, u32);
extern void func_02010060(void);
extern void func_0200fca4(void (*)(void), u32);
u32 func_02010f10(void) {
    return data_0215fa20[1];
}

/* Power off if the lid is closed; otherwise notify ARM7 of card removal, stop DMA, and terminate. */
void func_02010f20(void) {
    if ((*(volatile u16 *)LID_SHARED_KEY_STATE & LID_CLOSED_MASK) >> 15) {
        func_0200e8a8();
    }
    func_02010fa8(1, 1);
    func_02008a00();
    func_02008414();
}

/* Report card removal under interrupt protection if the read card ID differs from the boot ID. */
void func_02010f58(u32 cardId) {
    volatile u32 bootCardId = *(u32 *)CARD_REMOVAL_BOOT_CARD_ID_ADDRESS;
    if (cardId == bootCardId) {
        return;
    }
    {
        u32 interruptState = func_02008128();
        func_02010e80(CARD_REMOVAL_FIFO_TAG, CARD_REMOVAL_MESSAGE_PULLED_OUT, 0);
        func_0200813c(interruptState);
    }
}

/* Retry the card-removal FIFO message, delaying between unsuccessful sends. */
void func_02010fa8(s32 message, s32 retryDelay) {
    while (func_0200a6e4(CARD_REMOVAL_FIFO_TAG, message, 0) != 0) {
        WaitByLoop(retryDelay);
    }
}

/* Report whether the cached Slot-2 cartridge module ID is present. */
s32 func_02010ff8(void) {
    return (*(volatile u16 *)CTRDG_MODULE_ID_ADDRESS != CTRDG_MODULE_ID_NONE) ? 1 : 0;
}

extern u8 data_0215fa30[4];
extern u8 data_0215fa2c[4];
extern void CpuSet(const void *, void *, u32);
extern s32 func_0200a6e4(s32, s32, s32);
extern void WaitByLoop(s32);
/* Clear cartridge initialization state and reserve its Slot-2 lock ID. */
void func_0201101c(void) {
    u32 clearValue = 0;
    CpuSet(&clearValue, data_0215fa30, CTRDG_CPU_SET_CLEAR_WORD);
    *(u16 *)(data_0215fa2c + CTRDG_LOCK_ID_OFFSET) = func_02005df8();
}

extern u8 data_0215fa2c[];
extern BOOL func_02010ff8(void);
extern void func_020111d4(u16, void *);
extern void func_02011158(s32 *);
extern s32 func_020111a0(u32 *);
extern void func_02011230(u16, void *);
BOOL func_02011054(void) {
    /* Check that the inserted cartridge still matches the cached identity; latch removal on mismatch. */
    BOOL matches = TRUE;
    u32 savedLock[2];
    u32 savedTiming[2];
    u8 fixedValue;
    CtrdgInfo_02011054 *info = (CtrdgInfo_02011054 *)0x02fffc30;
    CtrdgRom_02011054 *rom = (CtrdgRom_02011054 *)0x08000000;

    if (!func_02010ff8()) {
        return FALSE;
    }
    if (info->b1 == 1) {
        return FALSE;
    }

    func_020111d4(*(u16 *)(data_0215fa2c + 6), savedLock);
    func_02011158((s32 *)savedTiming);

    fixedValue = rom->field_b2;
    if ((fixedValue == CTRDG_GBA_FIXED_VALUE && info->field_0 != rom->field_be) ||
        (fixedValue != CTRDG_GBA_FIXED_VALUE && info->field_0 != *(u16 *)0x0801fffe) ||
        (info->field_8 != rom->field_ac && info->b0 != 0)) {
        matches = FALSE;
        info->b1 = 1;
    }

    func_020111a0(savedTiming);
    func_02011230(*(u16 *)(data_0215fa2c + 6), savedLock);
    return matches;
}

/* Save Slot-2 ROM timing and select the slowest first and second access cycles. */
void func_02011158(s32 *savedTiming) {
    savedTiming[0] = (*(volatile u16 *)SLOT2_EXMEMCNT & SLOT2_ROM_FIRST_MASK) >> SLOT2_ROM_FIRST_SHIFT;
    savedTiming[1] = (*(volatile u16 *)SLOT2_EXMEMCNT & SLOT2_ROM_SECOND_MASK) >> SLOT2_ROM_SECOND_SHIFT;
    *(volatile u16 *)SLOT2_EXMEMCNT = (*(volatile u16 *)SLOT2_EXMEMCNT & ~SLOT2_ROM_FIRST_MASK) | SLOT2_ROM_FIRST_MASK;
    *(volatile u16 *)SLOT2_EXMEMCNT = *(volatile u16 *)SLOT2_EXMEMCNT & ~SLOT2_ROM_SECOND_MASK;
}

/* Restore the saved Slot-2 ROM access timings and return the updated EXMEMCNT value. */
s32 func_020111a0(u32 *savedTiming) {
    s32 exmemcntValue;
    volatile u16 *exmemcnt = (volatile u16 *)SLOT2_EXMEMCNT;
    *exmemcnt = (savedTiming[0] << SLOT2_ROM_FIRST_SHIFT) | (*exmemcnt & ~SLOT2_ROM_FIRST_MASK);
    exmemcntValue = (savedTiming[1] << SLOT2_ROM_SECOND_SHIFT) | (*exmemcnt & ~SLOT2_ROM_SECOND_MASK);
    *exmemcnt = exmemcntValue;
    return exmemcntValue;
}

