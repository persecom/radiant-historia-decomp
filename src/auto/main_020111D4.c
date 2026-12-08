/* 22 functions from 0x020111D4 to 0x02011EF4 (main), found by ds-decomp. */
#include "common.h"
#include "sha1_context.h"
typedef struct { u16 x; u8 bytes[3]; u8 pad; u16 y; u32 z; } Unk_020113e4_Info;
extern u8 data_0215fa60[],data_0215fa64[];
extern u32 func_02005988(u32);
extern void func_02011158(void *),func_020111a0(void *);
extern void func_02006d8c(void *,u32);
extern void func_02008690(u32,void *,void *,u32,u32);
extern s32 func_02011054(void);
extern void func_02008e38(void *,void *,u32);
#include "hmac_context.h"
typedef HmacContext Unk_02011c70;

extern u32 data_0215fa34[11];
extern u32 func_02008128(void);
extern u32 func_02005df0(void *);
extern s32 func_02005d38(s32);
extern void func_0200813c(u32);
extern void WaitByLoop(s32);
extern void func_02005d2c(s32);
extern s32 func_0200a6e4(s32, s32, s32);
extern void func_02008414(void);
extern u32 data_0215fa2c;
extern s32 func_02010ff8(void);
extern void func_02007504(u32, u32);
extern void func_02006d58(void);
extern void func_02006de8(void);
extern void func_020074d4(s32);
extern void func_020074f4(s32);
extern void func_02007528(s32);
extern void func_020074c4(s32);
extern void func_020074e4(s32);
extern void func_02007518(s32);
extern void func_0201101c(void);
extern void func_0200a56c(void);
extern s32 func_0200a6c0(s32, s32);
extern void func_0200a674(s32, void *);
extern void func_020113e4(void);
extern void func_02011674(void *);
extern u8 data_0215fb20[232];
extern u16 data_0215fa30;
extern void func_020115c8(u32, u32);
extern void func_020115f0(u32, u32);
extern void func_0201164c(void);
extern void func_02011700(void *);
extern void func_02011660(void);
extern void *data_02145c24;
extern void func_02009008(void *, void *, s32);
extern void func_02008f74(void *, s32, s32);
extern void func_020062d8(void *, void *, void *, void *, s32, s32);
extern void func_020065c8(void *);
extern void func_02011ef4(void *);
extern void func_02011714(void *);
extern void *data_0215fc08;
extern u8 data_0215fc0c[1060];
extern u32 data_02160030;
extern u8 data_0213ea6c[];
extern u8 data_0213ea6d[];
void func_020111d4(s32 lockId, u32 *lockState) {
    /* Wait for cartridge bus ownership, preserving the interrupt mask for the matching release. */
    for (;;) {
        lockState[1] = func_02008128();
        lockState[0] = func_02005df0((void *)0x02ffffe8) & 0x40;
        if (lockState[0] != 0) {
            break;
        }
        if (func_02005d38(lockId) == 0) {
            break;
        }
        func_0200813c(lockState[1]);
        WaitByLoop(1);
    }
}

void func_02011230(s32 lockId, u32 *lockState) {
    /* Release cartridge bus ownership acquired here and restore the saved interrupt mask. */
    if (lockState[0] == 0) {
        func_02005d2c(lockId);
    }
    func_0200813c(lockState[1]);
}

void func_02011254(s32 payload) {
    /* Retry sending the cartridge FIFO payload until the send succeeds. */
    while (func_0200a6e4(PXI_FIFO_TAG_CTRDG, payload, 0) != 0) {
        WaitByLoop(1);
    }
}

/* Set cartridge access permissions and disable caching while access is enabled. */
void func_020112a4(s32 enable)
{
    int permissionMask;
    s32 accessEnabled = enable;
    u32 interruptState = func_02008128();
    s32 permissions;
    s32 cartridgeRegion = 8;
    data_0215fa2c = (u32)accessEnabled;
    if (func_02010ff8() == 0)
    {
        goto restoreInterrupts;
    }
    permissions = 0x1000;
    permissionMask = 0xf000;
    if (accessEnabled == 0)
    {
        permissions = 0x5000;
    }
    func_02007504(permissionMask, permissions);
    if (accessEnabled != 0)
    {
        func_02006d58();
        func_02006de8();
        func_020074d4(cartridgeRegion);
        func_020074f4(cartridgeRegion);
        func_02007528(cartridgeRegion);
    }
    else
    {
        func_020074c4(cartridgeRegion);
        func_020074e4(cartridgeRegion);
        func_02007518(cartridgeRegion);
    }
restoreInterrupts:
    func_0200813c(interruptState);
}

/* Initialize cartridge metadata, FIFO callbacks, and the worker thread once. */
void func_02011334(void) {
    u32 *cartridgeState = data_0215fa34;
    if (cartridgeState[2] != 0) return;
    cartridgeState[2] = 1;
    CTRDGi_InitLock();
    cartridgeState[3] = 0;
    func_0200a56c();
    {
        s32 fifoTag = 0xd;
        s32 handshakeValue = 1;
        while (func_0200a6c0(fifoTag, handshakeValue) == 0) {}
        func_0200a674(fifoTag, (void *)func_020115c8);
        func_020113e4();
        handshakeValue = 0;
        func_0200a674(fifoTag, (void *)handshakeValue);
        func_0200a674(fifoTag, (void *)func_020115f0);
        data_0215fa34[6] = handshakeValue;
        func_02011674(data_0215fb20);
        func_0200a674(0x11, (void *)func_02011660);
        func_020112a4(handshakeValue);
    }
}

#pragma push
#pragma optimization_level 2
#pragma opt_common_subs off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_dead_assignments off
#pragma opt_store_scheduling off
void func_020113e4(void)
{
  volatile u16 *reg;
  u32 irq;
  u32 ime;
  s32 bit;
  u32 lock[2];
  u32 state[2];
  if (data_0215fa34[0])
  {
    return;
  }
  {
    u16 power = *((volatile u16 *) 0x4000300);
    *((volatile u32 *)data_0215fa34) = 1;
    if (!((power << 31)))
    {
      return;
    }
  }
  irq = func_02005988(0x40000);
  ime = *((volatile u16 *) 0x4000208);
  *((volatile u16 *) 0x4000208) = 1;
  func_020111d4((&data_0215fa30)[1], lock);
  reg = (volatile u16 *) 0x4000204;
  bit = ((*reg) & 0x8000) >> 15;
  func_02011158(state);
  *reg &= ~0x8000;
  func_02006d8c((void *) (((u32) data_0215fa60) + 0x80), 0x40);
  func_02008690(1, (void *) 0x8000080, (void *) (((u32) data_0215fa60) + 0x80), 0x40, 1);
  *reg = ((*reg) & (~0x8000)) | (bit << 15);
  func_020111a0(state);
  func_02011230((&data_0215fa30)[1], lock);
  if ((*((u8 *) 0x2ffff9b)) || (!(*((u8 *) 0x2ffff9a))))
  {
    {
      s32 i;
      u8 *src = data_0215fa60;
      Unk_020113e4_Info *dest = (Unk_020113e4_Info *) 0x2fffc30;
      dest->x = *((u16 *) (src + 0xbe));
      for (i = 0; i < 3; i++)
      {
        dest->bytes[i] = *((u8 *) ((((u32) src) + i) + 0xb5));
      }

      dest->y = *((u16 *) (src + 0xb0));
      dest->z = *((u32 *) (src + 0xac));
    }
    *((u8 *) 0x2ffff9b) = func_02011054() != 0;
    *((u8 *) 0x2ffff9a) = 1;
  }
  func_02008e38((void *) 0xffff0020, data_0215fa64, 0x9c);
  func_02006d58();
  func_02011254((((((u32) data_0215fa60) - 0x2000000) >> 5) << 6) | 1);
  while ((*((volatile u16 *) (&data_0215fa30))) != 1)
  {
    WaitByLoop(1);
  }

  {
    u16 old = *((volatile u16 *) 0x4000208);
    *((volatile u16 *) 0x4000208) = ime;
  }
  func_02005988(irq);
}
#pragma pop
void func_020115c8(u32 fifoTag, u32 payload) {
    /* Accept the cartridge initialization acknowledgement; terminate on an unexpected command. */
    if ((payload & CTRDG_FIFO_COMMAND_MASK) != CTRDG_FIFO_INIT_ACK) {
        func_02008414();
        return;
    }
    data_0215fa30 = 1;
}

/* Handle cartridge removal once, invoking the user callback and terminating if requested. */
void func_020115f0(u32 unusedTag, u32 fifoData) {
    if ((fifoData & CARTRIDGE_FIFO_COMMAND_MASK) == CARTRIDGE_FIFO_REMOVED) {
        s32 terminateRequested;
        if (data_0215fa34[CARTRIDGE_REMOVAL_HANDLED_WORD] != 0) {
            return;
        }
        terminateRequested = 0;
        if (data_0215fa34[CARTRIDGE_REMOVAL_CALLBACK_WORD] != 0) {
            terminateRequested = ((s32 (*)(void))data_0215fa34[CARTRIDGE_REMOVAL_CALLBACK_WORD])();
        }
        if (terminateRequested != 0) {
            func_0201164c();
        }
        data_0215fa34[CARTRIDGE_REMOVAL_HANDLED_WORD] = 1;
    } else {
        func_02008414();
    }
}

void func_0201164c(void) {
    func_02011254(2);
    func_02008414();
}

void func_02011660(void) {
    data_0215fa34[1] = 0;
}

void func_02011674(void *workerArgument) {
    /* Initialize and start the cartridge task worker once, with interrupts disabled. */
    u8 *worker = (u8 *)workerArgument;
    u32 interruptState = func_02008128();

    if (data_0215fc08 == NULL) {
        data_0215fc08 = workerArgument;
        func_02011700(worker + CARTRIDGE_WORKER_TASK_STORAGE);
        func_02011700(data_0215fc0c);
        *(u32 *)(worker + CARTRIDGE_WORKER_PENDING_TASK) = 0;
        func_020062d8(workerArgument, func_02011714, workerArgument, &data_02160030, CARTRIDGE_WORKER_STACK_BYTES, CARTRIDGE_WORKER_PRIORITY);
        func_020065c8(workerArgument);
    }
    func_0200813c(interruptState);
}

void func_02011700(void *arg0) {
    func_02008f74(arg0, 0, 0x24);
}

extern void func_02006510(void *);
extern void func_020063c8(void);
/* Run pending cartridge tasks and completion callbacks until the worker is stopped. */
void func_02011714(void *workerArgument)
{
    u8 *worker = workerArgument;
    s32 sleepQueue = 0;
    s32 noPendingTask = 0;
    s32 notBusy = 0;
    s32 clearValue = 0;
    CartridgeTask task;
    u32 dequeueInterruptState;
    u32 completionInterruptState;
    u32 completionCallback;

    for (;;) {
        func_02008f74(&task, clearValue, CARTRIDGE_TASK_BYTES);
        dequeueInterruptState = func_02008128();
        if (*(u32 *)(worker + CARTRIDGE_WORKER_PENDING_TASK) == 0) {
            do {
                func_02006510(sleepQueue);
            } while (*(u32 *)(worker + CARTRIDGE_WORKER_PENDING_TASK) == 0);
        }
        task = *(CartridgeTask *)*(u32 **)(worker + CARTRIDGE_WORKER_PENDING_TASK);
        func_0200813c(dequeueInterruptState);
        if (task.execute != 0) {
            task.result = ((u32 (*)(CartridgeTask *))task.execute)(&task);
        }
        completionInterruptState = func_02008128();
        completionCallback = task.complete;
        *(u8 *)((u8 *)&data_0215fc08 + CARTRIDGE_WORKER_BUSY_FROM_GLOBAL) = notBusy;
        if (completionCallback != 0) {
            ((void (*)(CartridgeTask *))completionCallback)(&task);
        }
        if (data_0215fc08 != 0) {
            *(u32 *)(worker + CARTRIDGE_WORKER_PENDING_TASK) = noPendingTask;
            func_0200813c(completionInterruptState);
        } else {
            break;
        }
    }
    func_020063c8();
}

void func_02011804(u8 *context) {
    /* Compress with block words 6 and 14 zeroed, then restore the input block. */
    s32 savedWord6 = *(s32 *)(context + SHA1_ZEROED_WORD_6_OFFSET);
    s32 savedWord14;
    s32 zero;

    zero = 0;
    savedWord14 = *(s32 *)(context + SHA1_ZEROED_WORD_14_OFFSET);
    *(s32 *)(context + SHA1_ZEROED_WORD_6_OFFSET) = zero;
    *(s32 *)(context + SHA1_ZEROED_WORD_14_OFFSET) = zero;
    func_02011ef4(context);
    *(s32 *)(context + SHA1_ZEROED_WORD_6_OFFSET) = savedWord6;
    *(s32 *)(context + SHA1_ZEROED_WORD_14_OFFSET) = savedWord14;
}

/* Fill the SHA-1 buffer with a repeated byte, compressing full blocks and counting them. */
void func_02011830(u8 *context, u8 *fillValue, u32 remainingBytes) {
    u32 zero = 0;

    if (remainingBytes == 0) {
        return;
    }
    do {
        u32 bufferedBytes = *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4);
        u32 chunkBytes = SHA1_BLOCK_BYTES - bufferedBytes;
        if (chunkBytes > remainingBytes) {
            chunkBytes = remainingBytes;
        }
        func_02008f74(context + SHA1_DIGEST_BYTES + bufferedBytes, fillValue, chunkBytes);
        remainingBytes -= chunkBytes;
        *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) = *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) + chunkBytes;
        if (*(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) >= SHA1_BLOCK_BYTES) {
            ((void (*)(u8 *))data_02145c24)(context);
            *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) = zero;
            if (++*(u32 *)(context + SHA1_BLOCK_COUNT_LOW_WORD * 4) == 0) {
                ++*(u32 *)(context + SHA1_BLOCK_COUNT_HIGH_WORD * 4);
            }
        }
    } while (remainingBytes != 0);
}

u32 func_020118c0(u32 zeroBlockWordsEnabled) {
    /* Select SHA-1 compression with block words 6 and 14 temporarily zeroed, returning the previous mode. */
    u32 previousMode = data_02160030;
    data_02160030 = zeroBlockWordsEnabled;
    if (zeroBlockWordsEnabled != 0) {
        data_02145c24 = (void *)func_02011804;
    } else {
        data_02145c24 = (void *)func_02011ef4;
    }
    return previousMode;
}

void func_020118fc(Sha1Context *context) {
    /* Reset the SHA-1 counters and initialize the five chaining words. */
    context->blockCountLow = 0;
    context->blockCountHigh = 0;
    context->bufferedBytes = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
    context->state[4] = 0xc3d2e1f0;
}

/* Feed bytes into SHA-1, compressing full blocks and updating the 64-bit block count. */
void func_02011950(u8 *context, u8 *input, u32 remainingBytes) {
    u32 zero = 0;

    if (remainingBytes == 0) {
        return;
    }
    do {
        u32 bufferedBytes = *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4);
        u32 chunkBytes = SHA1_BLOCK_BYTES - bufferedBytes;
        if (chunkBytes > remainingBytes) {
            chunkBytes = remainingBytes;
        }
        func_02009008(input, context + SHA1_DIGEST_BYTES + bufferedBytes, chunkBytes);
        input += chunkBytes;
        remainingBytes -= chunkBytes;
        *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) = *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) + chunkBytes;
        if (*(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) >= SHA1_BLOCK_BYTES) {
            ((void (*)(u8 *))data_02145c24)(context);
            *(u32 *)(context + SHA1_BUFFERED_BYTES_WORD * 4) = zero;
            if (++*(u32 *)(context + SHA1_BLOCK_COUNT_LOW_WORD * 4) == 0) {
                ++*(u32 *)(context + SHA1_BLOCK_COUNT_HIGH_WORD * 4);
            }
        }
    } while (remainingBytes != 0);
}

/* Pad the SHA-1 message, append its bit length, and emit the big-endian digest. */
void func_020119e4(u32 *context, void *digest) {
    u32 bigEndianBitLength[2];
    u32 bitLengthLow = (context[SHA1_BLOCK_COUNT_LOW_WORD] << 9) + (context[SHA1_BUFFERED_BYTES_WORD] << 3);
    u32 bitLengthHigh;

    bigEndianBitLength[1] = ((bitLengthLow >> 24) & 0xff) | ((bitLengthLow >> 8) & 0xff00) | ((bitLengthLow << 8) & 0xff0000) | ((bitLengthLow << 24) & 0xff000000);
    bitLengthHigh = (context[SHA1_BLOCK_COUNT_HIGH_WORD] << 9) + (context[SHA1_BLOCK_COUNT_LOW_WORD] >> 23);
    bigEndianBitLength[0] = ((bitLengthHigh >> 24) & 0xff) | ((bitLengthHigh >> 8) & 0xff00) | ((bitLengthHigh << 8) & 0xff0000) | ((bitLengthHigh << 24) & 0xff000000);

    func_02011950((u8 *)context, data_0213ea6c, 1);
    if (SHA1_BLOCK_BYTES - context[SHA1_BUFFERED_BYTES_WORD] < 8) {
        func_02011950((u8 *)context, data_0213ea6d, SHA1_BLOCK_BYTES - context[SHA1_BUFFERED_BYTES_WORD]);
    }
    func_02011830((u8 *)context, 0, SHA1_LENGTH_OFFSET - context[SHA1_BUFFERED_BYTES_WORD]);
    func_02011950((u8 *)context, (u8 *)bigEndianBitLength, 8);

    context[0] = ((context[0] >> 24) & 0xff) | ((context[0] >> 8) & 0xff00) | ((context[0] << 8) & 0xff0000) | ((context[0] << 24) & 0xff000000);
    context[1] = ((context[1] >> 24) & 0xff) | ((context[1] >> 8) & 0xff00) | ((context[1] << 8) & 0xff0000) | ((context[1] << 24) & 0xff000000);
    context[2] = ((context[2] >> 24) & 0xff) | ((context[2] >> 8) & 0xff00) | ((context[2] << 8) & 0xff0000) | ((context[2] << 24) & 0xff000000);
    context[3] = ((context[3] >> 24) & 0xff) | ((context[3] >> 8) & 0xff00) | ((context[3] << 8) & 0xff0000) | ((context[3] << 24) & 0xff000000);
    context[4] = ((context[4] >> 24) & 0xff) | ((context[4] >> 8) & 0xff00) | ((context[4] << 8) & 0xff0000) | ((context[4] << 24) & 0xff000000);

    func_02009008(context, digest, SHA1_DIGEST_BYTES);
}

extern void func_020119e4(u32 *, void *);
extern s32 func_02011c70(s32, s32, s32, s32, s32, void *);
s32 func_02011bdc(s32 output, s32 message, s32 messageSize, s32 key, s32 keySize) {
    /* Compute HMAC-SHA1 using stack storage for the hash context and inner digest. */
    u8 hashContext[SHA1_CONTEXT_BYTES];
    u8 innerDigest[SHA1_DIGEST_BYTES];
    u32 descriptor[HMAC_DESCRIPTOR_WORDS] = { SHA1_DIGEST_BYTES, SHA1_BLOCK_BYTES };
    descriptor[HMAC_DESCRIPTOR_CONTEXT] = (u32)hashContext;
    descriptor[HMAC_DESCRIPTOR_DIGEST] = (u32)innerDigest;
    descriptor[HMAC_DESCRIPTOR_INIT] = (u32)func_020118fc;
    descriptor[HMAC_DESCRIPTOR_UPDATE] = (u32)func_02011950;
    descriptor[HMAC_DESCRIPTOR_FINISH] = (u32)func_020119e4;
    return func_02011c70(output, message, messageSize, key, keySize, descriptor);
}

/* Compute HMAC with hash callbacks, reducing an oversized key before the two hash passes. */
s32 func_02011c70(s32 output,s32 message,s32 messageSize,s32 key,s32 keySize,void *context){
u8 keyHash[HMAC_MAX_BLOCK_BYTES],innerPad[HMAC_MAX_BLOCK_BYTES],outerPad[HMAC_MAX_BLOCK_BYTES];
HmacContext *ctx;
u32 byteIndex;
u32 keyLength=keySize;
ctx=context;
u8 *keyBytes=(u8*)key;
if(!output||!message||!messageSize||!key||!keyLength||!ctx)return;
if(keyLength>ctx->blockSize){
ctx->init(ctx->ctx);ctx->update(ctx->ctx,keyBytes,keyLength);
keyBytes=keyHash;ctx->finish(ctx->ctx,keyBytes);keyLength=ctx->digestSize;
}
for(byteIndex=0;byteIndex<keyLength;byteIndex++)innerPad[byteIndex]=keyBytes[byteIndex]^HMAC_INNER_PAD_BYTE;
for(;byteIndex<ctx->blockSize;byteIndex++)innerPad[byteIndex]=HMAC_INNER_PAD_BYTE;
ctx->init(ctx->ctx);ctx->update(ctx->ctx,innerPad,ctx->blockSize);
ctx->update(ctx->ctx,(void*)message,messageSize);ctx->finish(ctx->ctx,ctx->digest);
for(byteIndex=0;byteIndex<keyLength;byteIndex++)outerPad[byteIndex]=keyBytes[byteIndex]^HMAC_OUTER_PAD_BYTE;
for(;byteIndex<ctx->blockSize;byteIndex++)outerPad[byteIndex]=HMAC_OUTER_PAD_BYTE;
ctx->init(ctx->ctx);ctx->update(ctx->ctx,outerPad,ctx->blockSize);
ctx->update(ctx->ctx,ctx->digest,ctx->digestSize);ctx->finish(ctx->ctx,(void*)output);
}

/* Accumulate a folded 16-bit one's-complement sum, handling unaligned input. */
void func_02011e20(u16 *checksum, const void *buffer, u32 byteCount) {
    s32 unaligned = 0;
    u32 sum = 0;
    const u8 *input = (const u8 *)buffer;
    if ((u32)input & 1) {
        sum += (*input++) << 8;
        byteCount--;
        unaligned = 1;
    }
    while ((byteCount >> 17) != 0) {
        u32 halfwordCount = 0x10000;
        byteCount -= 0x20000;
        do {
            sum += *(const u16 *)input;
            input += 2;
        } while (--halfwordCount != 0);
        sum = (sum >> 16) + (sum & 0xffff);
        sum = (u16)(sum + (sum >> 16));
    }
    {
        u32 halfwordCount = byteCount >> 1;
        if (halfwordCount != 0) {
            do {
                sum += *(const u16 *)input;
                input += 2;
            } while (--halfwordCount != 0);
        }
    }
    if (byteCount & 1) {
        sum += *input;
    }
    sum = (sum >> 16) + (sum & 0xffff);
    sum = (sum >> 16) + (sum & 0xffff);
    if (unaligned) {
        sum = ((sum << 24) | (sum << 8)) >> 16;
    }
    {
        u32 total = sum + *checksum;
        total += (total >> 16);
        *checksum = (u16)total;
    }
}

