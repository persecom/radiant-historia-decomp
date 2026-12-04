/* 36 functions from 0x0200F244 to 0x020101F8 (main), found by ds-decomp. */
#include "common.h"
#include "card_transfer.h"
extern u8 data_0215f660[256];
extern void func_02000b64(void *);
extern u32 func_0201068c(void);
extern void func_02009008(void *,void *,u32);

extern u32 data_0215f0a0[4];
extern void func_0200fa74(void *, s32);
extern u8 data_0215f120[1312];
extern void func_02006df4(void);
extern void func_02006e00(u32, u32);
extern s32 func_02006638(void *, s32);
extern void func_020065c8(void *);
extern u32 data_0213ea64[];
extern void func_02006d58(void);
extern void func_02006da8(u32, u32);
extern void func_02006d8c(u32, u32);
extern void func_02006de8(void);
extern void func_0200fddc(u8 *);
extern s32 func_0200fca4(void (*)(void *), s32);
extern u16 func_020081e0(void);
extern u32 func_02008128(void);
extern void func_0200813c(u32);
extern void func_02006510(void *);
extern void func_02006560(void *);
extern s32 func_0200fd64(u8 *, s32, u32, u32);
extern s32 func_02005da4(u16);
extern void func_0200851c(void *, s32);
extern void func_02007e58(void *, s32, s32, void *, void *);

extern void func_02008414(void);
extern void func_02008460(void *);
extern void func_02007e44(void *);
extern s32 func_0200f83c(u16 *);
extern void func_0200f7e4(u8 *);
extern void func_02008474(void *, s32, s32, s32);
extern void func_02005d88(void);
extern void func_0200faec(u32, s32);
extern s32 func_020106ac(void);
extern void func_020106a0(void);

extern s32 func_0200a6e4(s32, s32, s32);
s32 func_0200f6fc(s32 arg0);

extern void func_0200fa74(void *, s32);

extern u8 data_0215f0c0[];
extern void *data_0215f640[];
extern void func_02008e68(s32, void *, s32);
extern void func_02006dc4(void *, s32);
extern void func_0200a674(s32, void *);
extern void func_0200fedc(u32, u32, u32);

#pragma peephole off

typedef struct {
    u8 pad0[4];
    volatile u32 flag;
    u8 pad1[0x51c - 8];
    void *payload;
} RH0215f120;

extern u32 data_0215ce00[];
extern s32 func_0200a6c0(s32, s32);
extern void func_020081a4(s32);

/* Send a card request to ARM7, wait for completion and retry timeouts. */
s32 func_0200ff10(u8 *context, s32 command, s32 attempts) {
    u32 interruptState;
    u32 result;

    if ((*(volatile u32 *)(context + 4) & CARD_REQUEST_INITIALIZED) == 0) {
        *(volatile u32 *)(context + 4) |= CARD_REQUEST_INITIALIZED;
        while (!func_0200a6c0(CARD_PXI_TAG, 1)) {
            func_020081a4(0x32);
        }
        func_0200ff10(context, 0, 1);
    }
    func_02006dc4(*(void **)context, CARD_REQUEST_SIZE);
    func_02006de8();
    *(u32 *)(context + 0x51c) = data_0215ce00[1];
    do {
        *(volatile u32 *)(context + 4) |= CARD_REQUEST_PENDING;
        while (func_0200a6e4(CARD_PXI_TAG, command, 1) < 0) {
        }
        if (command == 0) {
            s32 requestAddress = *(s32 *)context;
            while (func_0200a6e4(CARD_PXI_TAG, requestAddress, 1) < 0) {
            }
        }
        interruptState = func_02008128();
        while ((*(volatile u32 *)(context + 4) & CARD_REQUEST_PENDING) != 0) {
            func_02006510(NULL);
        }
        func_0200813c(interruptState);
        func_02006d8c(*(u32 *)context, CARD_REQUEST_SIZE);
        result = **(u32 **)context;
    } while (result == CARD_RESULT_TIMEOUT && --attempts > 0);
    return result == CARD_RESULT_SUCCESS;
}

#pragma peephole on
/* Transfer card data in bounded chunks, honoring cancellation and optional verification. */
void func_02010060(u8 *worker)
{
  u8 *transfer_buffer;
  s32 command = ((CardTransferContext *)worker)->command;
  s32 mode = ((CardTransferContext *)worker)->mode;
  s32 retries = ((CardTransferContext *)worker)->retries;
  u32 chunk_limit = CARD_TRANSFER_BUFFER_SIZE;
  s32 chunk_size;
  func_02000b64((void *) 0x02000bac);
  if (command == CARD_COMMAND_PROGRAM)
  {
    chunk_limit = func_0201068c();
  }
  else
    if (command == CARD_COMMAND_SECTOR_ERASE)
  {
    chunk_limit = (*((u32 **) data_0215f120))[8];
  }
  do
  {
    chunk_size = ((CardTransferContext *)worker)->remaining;
    if (chunk_limit < ((u32) chunk_size))
    {
      chunk_size = chunk_limit;
    }
    (((CardTransferContext *)worker)->request)[5] = chunk_size;
    if ((((CardTransferContext *)worker)->flags) & CARD_TRANSFER_CANCEL)
    {
      ((CardTransferContext *)worker)->flags &= ~CARD_TRANSFER_CANCEL;
      (((CardTransferContext *)worker)->request)[0] = CARD_RESULT_CANCELLED;
      return;
    }
    transfer_buffer = data_0215f660;
    switch (mode)
    {
      case CARD_TRANSFER_READ:
        func_02006d8c((u32) transfer_buffer, chunk_size);
        (((CardTransferContext *)worker)->request)[3] = ((CardTransferContext *)worker)->source;
        (((CardTransferContext *)worker)->request)[4] = (u32) transfer_buffer;
        break;

      case CARD_TRANSFER_WRITE:

      case CARD_TRANSFER_WRITE_VERIFY:
        func_02009008(*((void **) (worker + 0x4fc)), transfer_buffer, chunk_size);
        func_02006dc4(transfer_buffer, chunk_size);
        func_02006de8();
        (((CardTransferContext *)worker)->request)[3] = (u32) transfer_buffer;
        (((CardTransferContext *)worker)->request)[4] = ((CardTransferContext *)worker)->destination;
        break;

      case CARD_TRANSFER_DIRECT:
        (((CardTransferContext *)worker)->request)[3] = ((CardTransferContext *)worker)->source;
        (((CardTransferContext *)worker)->request)[4] = ((CardTransferContext *)worker)->destination;
        break;

    }

    if (!func_0200ff10(worker, command, retries))
    {
      return;
    }
    if (mode == CARD_TRANSFER_WRITE_VERIFY)
    {
      if (!func_0200ff10(worker, CARD_COMMAND_VERIFY, 1))
      {
        break;
      }
    }
    else
      if (mode == CARD_TRANSFER_READ)
    {
      func_02009008(transfer_buffer, *((void **) (worker + 0x500)), chunk_size);
    }
    ((CardTransferContext *)worker)->source += chunk_size;
    ((CardTransferContext *)worker)->destination += chunk_size;
    ((CardTransferContext *)worker)->remaining -= chunk_size;
  }
  while (((CardTransferContext *)worker)->remaining);
}
#pragma peephole off
