/* 52 functions from 0x02008BF4 to 0x02009B24 (main), found by ds-decomp. */
#include "common.h"
#include "sound_command_pool.h"
#include "dma_setup.h"
extern u8 data_0215d480[];
extern u8 data_0215e480[];
extern u32 data_0215ec68[];
extern u32 data_0215d200[];
extern u32 *data_0215ece0;
extern void func_02009e60(void);
extern void func_0200a08c(void);
extern void func_02009b24(s32);

extern u16 data_0215d1a0;
extern s32 data_0215d19c;
extern u32 *data_0215d1b8[9];
extern s32 func_02006afc(u16 *);
extern s32 func_02006b4c(u16 *);
typedef GxFifoDmaState Data_215d17c;
extern Data_215d17c data_0215d17c;
extern void func_020058fc(u32, u32, u32);
extern void func_01ff845c(u32, u32, u32, u32, u32);
extern void func_02005a14(u32);
extern void func_020059e4(u32);
extern void func_020057e8(u32, u32);
extern void func_02008a28(u32, u32);
extern void func_02008ab4(u32, u32, u32, u32);
extern void func_0200893c(u32);
extern void func_02008ca8(void);
extern void func_02008dc4(void);
typedef void (*Fn_U32)(u32);
extern void func_02008558(s32);
extern void func_02008998(s32);
extern void func_020097a8(u32, s32, s32, s32);
extern void func_020097f0(u32, u32, u32, u32, u32);
extern u32 *func_02009a64(s32);
extern void func_02009aec(u32 *);
typedef struct { u32 a[8]; } Copy32B;
typedef struct { u32 a[9]; } Copy36B;
typedef struct { u32 a[12]; } Copy48B;
typedef struct { u32 f0, f4, f8, fc; } Queue;

void func_02008bf4(void) {
    /* Submit the next geometry FIFO DMA chunk and install the final completion callback when done. */
    u32 source;
    u32 chunkBytes;
    u32 remainingBytes;
    chunkBytes = *(volatile u32 *)&data_0215d17c.remainingBytes;
    if (chunkBytes == 0) {
        return;
    }
    if (chunkBytes >= GX_DMA_CHUNK_BYTES) {
        chunkBytes = GX_DMA_CHUNK_BYTES;
    }
    source = data_0215d17c.source;
    remainingBytes = data_0215d17c.remainingBytes - chunkBytes;
    data_0215d17c.remainingBytes = remainingBytes;
    data_0215d17c.source = source + chunkBytes;
    if (remainingBytes == 0) {
        func_020058fc(data_0215d17c.channel, (u32)func_02008ca8, 0);
        func_01ff845c(data_0215d17c.channel, source, GEOMETRY_FIFO_REGISTER, GX_DMA_FINAL_CHUNK_CONTROL | (chunkBytes >> 2), 0);
        func_02005a14(GX_DMA_FIFO_IRQ);
        return;
    }
    func_01ff845c(data_0215d17c.channel, source, GEOMETRY_FIFO_REGISTER, GX_DMA_CHUNK_CONTROL | (chunkBytes >> 2), 0);
    func_02005a14(GX_DMA_FIFO_IRQ);
}

void func_02008ca8(void) {
    /* Restore geometry FIFO interrupt state and notify the caller that DMA completed. */
    Fn_U32 callback;
    u32 callbackArg;
    func_020059e4(GX_DMA_FIFO_IRQ);
    *(volatile u32 *)0x04000600 = (data_0215d17c.savedFifoIrqMode << 30) | (*(volatile u32 *)0x04000600 & ~0xc0000000);
    func_020057e8(GX_DMA_FIFO_IRQ, data_0215d17c.savedIrqHandler);
    data_0215d17c.busy = 0;
    callback = (Fn_U32)data_0215d17c.callback;
    callbackArg = data_0215d17c.callbackArg;
    if (callback != NULL) {
        callback(callbackArg);
    }
}

/* Start an asynchronous DMA transfer to the geometry FIFO and save its completion callback. */
void func_02008d08(u32 dmaChannel, u32 source, u32 byteCount, u32 callback, u32 callbackArg) {
    if (byteCount == 0) {
        if (callback) ((Fn_U32)callback)(callbackArg);
        return;
    }
    while (*(volatile u32 *)&data_0215d17c.busy) {}
    *(volatile u32 *)&data_0215d17c.busy = 1;
    *(volatile u32 *)&data_0215d17c.channel = dmaChannel;
    data_0215d17c.callback = callback;
    data_0215d17c.callbackArg = callbackArg;
    func_02008a28(dmaChannel, GEOMETRY_FIFO_DMA_TIMING);
    func_02008ab4(dmaChannel, source, byteCount, 0);
    func_0200893c(dmaChannel);
    func_020058fc(dmaChannel, (u32)func_02008dc4, 0);
    func_01ff845c(dmaChannel, source, GEOMETRY_FIFO_REGISTER, GEOMETRY_FIFO_DMA_CONTROL | (byteCount >> 2), 0);
}

/* Mark geometry FIFO DMA idle and invoke the saved completion callback. */
void func_02008dc4(void) {
    void (*callback)(u32);
    u32 callbackArg;
    data_0215d17c.busy = 0;
    callback = (void (*)(u32))data_0215d17c.callback;
    callbackArg = data_0215d17c.callbackArg;
    if (callback != NULL) {
        callback(callbackArg);
    }
}

void func_02008df0(u16 val, u8 *dst, s32 size) {
 s32 i=0;
again:
 if (i < size) { *(u16 *)(dst+i)=val; i+=2; goto again; }
}

void func_02008e08(u8 *src, u8 *dst, s32 size) {
 s32 i=0;
again:
 if(i<size) { *(u16 *)(dst+i)=*(u16 *)(src+i); i+=2; goto again; }
}

void func_02008e24(u32 value,u32 *dst,u32 bytes) { u32 *end=(u32*)((u8*)dst+bytes); again: if((s32)dst<(s32)end) { *dst++=value; goto again; } }

void func_02008e38(const u32 *src, u32 *dst, u32 size) { u32 *end=(u32 *)((u8 *)dst+size); again: if ((s32)dst < (s32)end) { *dst++=*src++; goto again; } }

void func_02008e50(u32 *src, u32 *dst, s32 size) {
    u32 *end = (u32 *)((u8 *)src + size);
    while (1) {
        if ((s32)src >= (s32)end) {
            return;
        }
        *dst = *src++;
    }
}

void func_02008e68(u32 value,u32 *start,u32 size) {
 s32 end=(s32)start+size;
 s32 end32=(s32)start+((size>>5)<<5);
 while((s32)start<end32){
 start[0]=value;start[1]=value;start[2]=value;start[3]=value;
 start[4]=value;start[5]=value;start[6]=value;start[7]=value;
 start+=8;
 }
 while((s32)start<end)*start++=value;
}

void func_02008eb4(u32 *src, u32 *dst, u32 bytes) {
    u32 *end = (u32 *)((u8 *)dst + bytes);
    while (dst < end) {
        *dst++ = *src++;
    }
}

void func_02008eec(const Copy32B *src, Copy32B *dst) {
    *dst = *src;
}

void func_02008f08(const Copy36B *src, Copy36B *dst)
{
    typedef struct {
        u32 words[3];
    } Copy12B;

    const Copy12B *s = (const Copy12B *)src;
    Copy12B *d = (Copy12B *)dst;

    *d++ = *s++;
    *d++ = *s++;
    *d++ = *s++;
}

void func_02008f24(const Copy48B *src, Copy48B *dst) {
    *dst = *src;
}

void func_02008f48(const void *src, void *dst) {
    typedef struct { u32 a[16]; } Copy64B;
    const Copy64B *s = (const Copy64B *)src;
    Copy64B *d = (Copy64B *)dst;
    *d = *s;
}

#pragma push
#pragma opt_tail_merge off
void func_02008f74(u8 *p, u32 value, u32 size) {
u32 count;
if(size==0) return;
if((u32)p&1) {
u32 old=*(u16 *)(p-1)&255;
*(u16 *)(p-1)=old|(value<<8);
p++; if(--size==0) return;
}
if(size>=2) {
value|=value<<8;
if((u32)p&2) {
*(u16 *)p=value; p+=2; size-=2; if(size==0) return;
}
value|=value<<16;
count=size&~3;
if(count) {
u8 *end;
size-=count;
end=count+p;
do { *(u32 *)p=value; p+=4; } while(p<end);
}
if(size&2) { *(u16 *)p=value; p+=2; }
}
switch (size & 1) {
case 0: return;
default: {
u32 old=*(u16 *)p&0xff00;
value&=255;
*(u16 *)p=value|old;
}
}
}
#pragma pop
void func_02009008(u8 *src, u8 *dst, u32 size)
{
  u32 align;
  unsigned short new_var;
  u32 value;
  unsigned int new_var2;
  u32 n;
  u8 *new_var3;
  u8 *end;
  if (size == 0)
  {
    return;
  }
  if (((u32) dst) & 1)
  {
    value = (*((volatile u16 *) (dst - 1))) & 255;
    if (((u32) src) & 1)
    {
      *((volatile u32 *) dst) = value;
      size = ((u32) (*((volatile u16 *) (src - 1)))) >> 8;
    }
    else
    {
      size = *((volatile u16 *) src);
    }
    *((volatile u16 *) (dst - 1)) = value | (size << 8);
    src++;
    dst++;
    if ((--size) == 0)
    {
      return;
    }
  }
  align = ((u32) dst) ^ ((u32) src);
  new_var = 2;
  if (align & 1)
  {
    src = (u8 *) (((u32) src) & (~1));
    size = *((volatile u16 *) src);
    src += new_var;
    size >>= 8;
    while (size >= 2)
    {
      value = *((volatile u16 *) src);
      src += 2;
      new_var3 = (dst += new_var);
      value = (*((volatile u16 *) dst) = size | (value << 8));
      size = new_var3;
      size = value >> 16;
    }

    if (!(size & 1))
    {
      *((volatile u16 *) dst) = value;
      return;
    }
    *((volatile u16 *) dst) = ((*((volatile u16 *) dst)) & 0xff00) | size;
    return;
  }
  if (align & new_var)
  {
    n = size & (~1u);
    if (n == 0)
    {
      goto tail;
    }
    value = n;
    size -= n;
    end = (u8 *) (value + ((u32) dst));
    do
    {
      value = *((volatile u16 *) src);
      src += new_var;
      *((volatile u16 *) dst) = (u16) value;
      dst += new_var;
    }
    while (dst < end);
    goto tail;
  }
  new_var2 = *((volatile u16 *) src);
  if (size < new_var)
  {
    goto tail;
  }
  if ((((u32) dst) & new_var) != 0)
  {
    value = new_var2;
    src += new_var;
    *((volatile u16 *) dst) = (u16) value;
    dst += 2;
    if ((size -= new_var) == 0)
    {
      return;
    }
  }
  n = size & (~3u);
  if (n != 0)
  {
    size -= n;
    end = (u8 *) (n + ((u32) dst));
    do
    {
      value = *((volatile u32 *) src);
      src += 4;
      *((volatile u32 *) dst) = value;
      dst += 4;
    }
    while (dst < end);
  }
  if (size & new_var)
  {
    value = *((volatile u16 *) src);
    src += new_var;
    *((volatile u16 *) dst) = (u16) value;
    dst += new_var;
  }
  tail:
  if (!(size & 1))
  {
    return;
  }

  value = (*((volatile u16 *) dst)) & 0xff00u;
  size = (*((volatile u16 *) src)) & 255u;
  *((volatile u16 *) dst) = (u16) ((0, value | size));
}

void func_02009138(u32 *dst) {
    u32 i;
    for (i = 0; i < 9; i++) {
        dst[i] = 0;
    }
}

extern u32 __swp(u32, u32 *);
u32 func_02009148(u32 val, u32 *ptr) {
    return __swp(val, ptr);
}

void func_02009150(const u8 *src,u8 *dst) {
u32 header=*(const u32*)src; s32 remaining=header>>8; u32 extended=0;
src+=4; if(header&15)extended=1;
outer:
if(remaining<=0)return;
{u32 flags=*src++; s32 n=8;
inner:
if(--n<0)goto outer;
if(!(flags&128)){u8 value=*src++; *(volatile u8*)dst=value; dst++; remaining--;}
else {
s32 byte=*src; s32 base,length; u32 offset;
if(!extended)base=3;
else if(byte&224)base=1;
else {
src++; base=(byte&15)<<4;
if(byte&16){base<<=8; base+=*src++<<4; base+=256;}
base+=17; byte=*src;
}
length=base+(byte>>4); src++; offset=(byte&15)<<8; offset|=*src++; offset++;
remaining-=length;
do {u8 value=dst[-(s32)offset]; *(volatile u8*)dst=value; dst++;}while(--length>0);
}
if(remaining>0){flags<<=1;goto inner;}
goto outer;
}
}

void func_02009230(u8 *src, u16 *dst) {
    u32 packed = 0, shift = 0;
    u32 header = *(u32 *)src;
    s32 remaining = header >> 8;
    int extended = (header & 15) != 0;
    src += 4;
    while (remaining > 0) {
        u32 flags = *src++;
        s32 bit = 8;
        while (--bit >= 0) {
            if (!(flags & 128)) {
                packed |= (u32)*src++ << shift;
                remaining--;
                shift ^= 8;
                if (!shift) {
                    *dst++ = packed;
                    packed = 0;
                }
            } else {
                s32 b = *src;
                s32 length;
                u32 distance, offset;
                if (!extended)
                    length = 3;
                else if (b & 0xe0)
                    length = 1;
                else {
                    src++;
                    length = (b & 15) << 4;
                    if (b & 16) {
                        length <<= 8;
                        length += *src++ << 4;
                        length += 0x111;
                    }
                    b = *src;
                }
                length += b >> 4;
                b = *src++;
                distance = ((b & 15) << 8) | *src++;
                distance++;
                offset = ((8 - shift) ^ ((distance & 1) << 3)) ^ 8;
                remaining -= length;
                do {
                    u32 back = ((distance + ((8 - shift) >> 3)) >> 1) << 1;
                    s32 value = *(u16 *)((u8 *)dst - back);
                    value = (value & (255 << offset)) >> offset;
                    packed |= value << shift;
                    shift ^= 8;
                    if (!shift) {
                        *dst++ = packed;
                        packed = 0;
                    }
                } while (--length > 0);
            }
            if (remaining <= 0)
                break;
            flags <<= 1;
        }
    }
}

void func_02009354(const u8 *src,u32 *dst) {
const u8 *table=src+4; const u8 *tree=table+1; const u8 *node;
u32 width=src[0]&15; u32 out=0,count=0; u32 limit=(width&7)+4;
s32 remaining=*(const u32*)src>>8;
const u32 *bits=(const u32*)(table+2*(table[0]+1));
node=tree;
outer:
if(remaining<=0)return;
{ s32 n=32; u32 word=*bits++;
inner:
if(--n<0)goto outer;
{ u32 right=(word>>31)&1; u32 leaf=*(const volatile u8*)node<<right;
node=(const u8*)(((u32)node>>1)<<1)+((*(const volatile u8*)node&63)+1)*2+right;
if(leaf&128) {
out>>=width; out|=(u32)*node<<(32-width); node=tree; count++;
if(count==limit){*dst++=out; remaining-=4; count=0;}
}
if(remaining>0){word<<=1;goto inner;}
goto outer;
}
}
}

/* Wait for the channel to become idle, then receive card data by DMA. */
void func_0200942c(u32 dmaChannel, u32 sourceAddress, u32 destinationAddress, u32 byteCount) {
    func_02008a28(dmaChannel, ~0u);
    func_02008ab4(dmaChannel, sourceAddress, byteCount, DMA_SOURCE_FIXED);
    if (byteCount == 0) {
        return;
    }
    {
        volatile u32 *controlRegister = (volatile u32 *)(DMA_IO_REGISTER_BASE + 0xb0 + ((dmaChannel * 3) + 2) * 4);
        while (*controlRegister & DMA_CONTROL_ENABLE_BUSY) {
        }
        func_01ff845c(dmaChannel, sourceAddress, destinationAddress, DMA_CARD_RECEIVE_CONTROL, 0);
    }
}

void func_020094a8(void) {
    func_02008558(3);
    func_02008998(0);
}

/* Enqueue a stop-sequence command for the selected sound player. */
void func_020094c0(u32 playerIndex) {
    func_020097f0(1, playerIndex, 0, 0, 0);
}

/* Queue sequence preparation with its data address, start offset, and bank. */
void func_020094e0(u32 playerIndex, u32 sequenceData, u32 sequenceOffset, u32 bank) {
    func_020097f0(SOUND_COMMAND_PREPARE_SEQUENCE, playerIndex, sequenceData, sequenceOffset, bank);
}

void func_02009508(u32 playerIndex) {
    /* Enqueue playback of the sequence already prepared for this player. */
    func_020097f0(SOUND_COMMAND_START_PREPARED_SEQUENCE, playerIndex, 0, 0, 0);
}

void func_02009528(u32 arg0, s32 arg1) {
    func_020097a8(arg0, 6, arg1, 2);
}

void func_02009540(u32 arg0, u32 arg1) {
    func_020097a8(arg0, 4, arg1, 1);
}

void func_02009558(u32 playerIndex, u32 trackMask, u32 channelMask) {
    /* Set which hardware channels the selected sequence tracks may allocate. */
    func_020097f0(SOUND_COMMAND_SET_TRACK_ALLOCATABLE_CHANNEL, playerIndex, trackMask, channelMask, 0);
}

void func_02009580(u32 channelMask, u32 captureMask, u32 alarmMask, u32 flags) {
    /* Queue simultaneous starts for the selected channels, captures, and alarms. */
    func_020097f0(SOUND_COMMAND_START_TIMER, channelMask, captureMask, alarmMask, flags);
}

extern void func_02009fac(s32);
void func_020095a8(u32 channelMask, u32 captureMask, u32 alarmMask, u32 flags) {
    /* Invalidate selected alarm callbacks before queuing the timer-stop command. */
    s32 alarmIndex;
    u32 remainingAlarms = alarmMask;
    for (alarmIndex = 0; alarmIndex < SOUND_ALARM_SLOT_COUNT && remainingAlarms != 0; alarmIndex++, remainingAlarms >>= 1) {
        if (remainingAlarms & 1) {
            func_02009fac(alarmIndex);
        }
    }
    func_020097f0(SOUND_COMMAND_STOP_TIMER, channelMask, captureMask, alarmMask, flags);
}

/* Register the alarm callback and queue its initial delay, period, and generation. */
void func_0200960c(u32 alarmIndex, u32 initialTick, u32 period, u32 callback, u32 callbackArgument) {
    u32 generation = func_02009fcc(alarmIndex, callback, callbackArgument);
    func_020097f0(SOUND_COMMAND_SETUP_ALARM, alarmIndex, initialTick, period, generation);
}

/* Queue reservation of the selected sound channels with the supplied lock flags. */
void func_0200964c(u32 channelMask, u32 flags) {
    func_020097f0(SOUND_COMMAND_LOCK_CHANNEL, channelMask, flags, 0, 0);
}

/* Queue release of the selected sound channels with the supplied lock flags. */
void func_0200966c(u32 channelMask, u32 flags) {
    func_020097f0(0x1b, channelMask, flags, 0, 0);
}

void func_0200968c(u32 channelMask, u32 volume, u32 volumeDivider) {
    /* Queue volume and divider settings for the selected sound channels. */
    func_020097f0(SOUND_COMMAND_SET_CHANNEL_VOLUME, channelMask, volume, volumeDivider, 0);
}

void func_020096b4(u32 channelMask, u32 pan) {
    /* Enqueue a stereo pan setting for the selected sound channels. */
    func_020097f0(SOUND_COMMAND_SET_CHANNEL_PAN, channelMask, pan, 0, 0);
}

void func_020096d4(u32 channel, u32 format, u32 dataAddress, u32 loopMode, u32 loopStart, u32 loopLength, u32 volume, u32 volumeDivider, u32 timer, u32 pan) {
    /* Pack PCM channel playback parameters into an ARM7 sound command. */
    u32 playbackParameters = (loopMode << 26) | (format << 24) | (pan << 16) | loopStart;
    u32 lengthAndVolume = (volume << 24) | (volumeDivider << 22) | loopLength;
    u32 channelAndTimer = channel | (timer << 16);
    func_020097f0(SOUND_COMMAND_SETUP_CHANNEL_PCM, channelAndTimer, dataAddress, lengthAndVolume, playbackParameters);
}

/* Invalidate sequences whose data lies in the specified address range. */
void func_02009720(u32 startAddress, u32 endAddress) {
    func_020097f0(0x1e, startAddress, endAddress, 0, 0);
}

void func_02009740(u32 startAddress, u32 endAddress) {
    /* Enqueue invalidation of bank data in the half-open memory range. */
    func_020097f0(SOUND_COMMAND_INVALIDATE_BANK_DATA, startAddress, endAddress, 0, 0);
}

/* Invalidate wave archives whose data lies in the specified address range. */
void func_02009760(u32 startAddress, u32 endAddress) {
    func_020097f0(0x20, startAddress, endAddress, 0, 0);
}

void func_02009780(u32 leftOutput, u32 rightOutput, u32 channel1Output, u32 channel3Output) {
    /* Queue mixer output and channel bypass selections. */
    func_020097f0(SOUND_COMMAND_SET_OUTPUT_SELECTOR, leftOutput, rightOutput, channel1Output, channel3Output);
}

void func_020097a8(u32 playerIndex, s32 parameterOffset, s32 value, s32 parameterSize) {
    /* Queue a sequence player parameter write at the specified offset and width. */
    func_020097f0(SOUND_COMMAND_SET_PLAYER_PARAMETER, playerIndex, parameterOffset, value, parameterSize);
}

/* Queue the surround-decay setting for the sound processor. */
void func_020097d0(u32 decay) {
    func_020097f0(0x16, decay, 0, 0, 0);
}

void func_020097f0(u32 commandId, u32 parameter0, u32 parameter1, u32 parameter2, u32 parameter3) {
    /* Allocate and enqueue a sound command with four parameter words. */
    u32 *command = func_02009a64(SOUND_COMMAND_WAIT);
    if (command == NULL) {
        return;
    }
    command[1] = commandId;
    command[2] = parameter0;
    command[3] = parameter1;
    command[4] = parameter2;
    command[5] = parameter3;
    func_02009aec(command);
}

extern void func_02006ad8(u16 *);
extern void func_02009894(void);
extern void func_02009f74(void);
extern s32 func_02009f34(void);
extern u32 *func_02009eec(void);
extern s32 func_02009e20(void);
extern s32 func_02009964(s32);
extern void func_02009b24(s32);
extern void func_02009ec4(void);
extern s32 func_02008128(void);
extern void func_0200813c(s32);
/* Initialize the sound command queue, alarm callbacks, and synchronization state once. */
void func_02009834(void) {
    if (data_0215d19c != 0) {
        return;
    }
    data_0215d19c = 1;
    func_02006ad8(&data_0215d1a0);
    func_02009894();
    func_02009f74();
}

s32 func_0200986c(void) {
    return func_02006afc(&data_0215d1a0);
}

s32 func_02009880(void) {
    return func_02006b4c(&data_0215d1a0);
}

#pragma push
#pragma optimization_level 2
#pragma scheduling on
/* Initialize the sound command free list and queue its shared-work setup command. */
void func_02009894(void) {
    s32 commandIndex;
    u32 *command;
    volatile u32 *queueState;
    func_02009e60();
    data_0215d1b8[SOUND_COMMAND_FREE_HEAD] = (u32)data_0215d480;
    for (commandIndex = 0; commandIndex < SOUND_COMMAND_POOL_LAST; commandIndex++) {
        *(u32 *)(data_0215d480 + commandIndex * SOUND_COMMAND_RECORD_BYTES) = (u32)(data_0215d480 + (commandIndex + 1) * SOUND_COMMAND_RECORD_BYTES);
    }
    *(volatile u32 *)(data_0215e480 + SOUND_COMMAND_LAST_LINK_OFFSET) = 0;
    ((volatile u32 *)data_0215d1b8)[SOUND_COMMAND_FREE_TAIL] = (u32)data_0215ec68;
    queueState = (volatile u32 *)data_0215d1b8;
    queueState[SOUND_COMMAND_PENDING_HEAD] = 0;
    queueState[SOUND_COMMAND_PENDING_TAIL] = 0;
    queueState[SOUND_COMMAND_IN_FLIGHT] = 0;
    queueState[SOUND_COMMAND_RECLAIM_INDEX] = 0;
    queueState[SOUND_COMMAND_SEND_INDEX] = 0;
    queueState[SOUND_COMMAND_NEXT_TAG] = 1;
    queueState[SOUND_COMMAND_COMPLETED_COUNT] = 0;
    data_0215ece0 = (u32)data_0215d200;
    func_0200a08c();
    command = (u32 *)func_02009a64(SOUND_COMMAND_BLOCK);
    if (!command) {
        return;
    }
    command[1] = SOUND_COMMAND_SET_SHARED_WORK;
    command[2] = data_0215ece0;
    func_02009aec(command);
    func_02009b24(SOUND_COMMAND_BLOCK);
}
#pragma pop
extern void *data_0215d1dc[];
extern void func_020081a4(u32);
extern u32 func_0200a068(void);
s32 func_02009964(s32 flags) {
    /* Reclaim one completed sound command list, optionally waiting for ARM7 completion. */
    s32 irqState = func_02008128();
    u32 *completedList;
    u32 *listTail;
    s32 ringIndex;
    if (flags & SOUND_COMMAND_WAIT) {
        while ((u32)data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT] == func_0200a068()) {
            func_0200813c(irqState);
            func_020081a4(50);
            irqState = func_02008128();
        }
    } else {
        if ((u32)data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT] == func_0200a068()) {
            func_0200813c(irqState);
            return 0;
        }
    }
    ringIndex = (s32)data_0215d1b8[SOUND_COMMAND_RECLAIM_INDEX];
    completedList = (u32 *)data_0215d1dc[ringIndex];
    ringIndex++;
    data_0215d1b8[SOUND_COMMAND_RECLAIM_INDEX] = (u32 *)ringIndex;
    if (ringIndex > SOUND_COMMAND_RING_LAST) {
        data_0215d1b8[SOUND_COMMAND_RECLAIM_INDEX] = (u32 *)0;
    }
    listTail = completedList;
    while (*listTail != 0) {
        listTail = (u32 *)*listTail;
    }
    if (data_0215d1b8[SOUND_COMMAND_FREE_TAIL] != NULL) {
        *data_0215d1b8[SOUND_COMMAND_FREE_TAIL] = (u32)completedList;
    } else {
        data_0215d1b8[SOUND_COMMAND_FREE_HEAD] = completedList;
    }
    data_0215d1b8[SOUND_COMMAND_FREE_TAIL] = listTail;
    data_0215d1b8[SOUND_COMMAND_PENDING_COUNT] = (u32 *)((s32)data_0215d1b8[SOUND_COMMAND_PENDING_COUNT] - 1);
    data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT] = (u32 *)((s32)data_0215d1b8[SOUND_COMMAND_COMPLETED_COUNT] + 1);
    func_0200813c(irqState);
    return (s32)completedList;
}

/* Allocate a sound command, optionally flushing and waiting for completed lists to free space. */
u32 *func_02009a64(s32 flags) {
    u32 *command;
    if (!func_02009f34()) {
        return NULL;
    }
    command = func_02009eec();
    if (command != NULL) {
        return command;
    }
    if (!(flags & SOUND_COMMAND_WAIT)) {
        return NULL;
    }
    if (func_02009e20() > 0) {
        while (func_02009964(0) != 0);
        command = func_02009eec();
        if (command != NULL) {
            return command;
        }
    } else {
        func_02009b24(SOUND_COMMAND_WAIT);
    }
    func_02009ec4();
    do {
        func_02009964(SOUND_COMMAND_WAIT);
        command = func_02009eec();
    } while (command == NULL);
    return command;
}

/* Append a sound command to the pending batch with interrupts disabled. */
void func_02009aec(u32 *command)
{
  s32 interruptState = func_02008128();
  if (data_0215d1b8[SOUND_COMMAND_PENDING_TAIL] == NULL)
  {
    data_0215d1b8[SOUND_COMMAND_PENDING_HEAD] = command;
    data_0215d1b8[SOUND_COMMAND_PENDING_TAIL] = command;
  }
  else
  {
    data_0215d1b8[SOUND_COMMAND_PENDING_TAIL][0] = (u32) command;
    data_0215d1b8[SOUND_COMMAND_PENDING_TAIL] = command;
  }
  command[0] = 0;
  func_0200813c(interruptState);
}

