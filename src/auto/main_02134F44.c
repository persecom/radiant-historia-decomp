/* 35 functions from 0x02134F44 to 0x02135F40 (main), found by ds-decomp. */
#include "common.h"
#include "adx_header.h"

extern u8 data_021759b4[256];
extern u32 data_021759ac[2];
extern void func_02013878(void *, s32, u32);
extern void func_0213689c(void *);
extern s32 func_02134c94(u8 *);
extern void func_02134f44(u8 *);
extern s32 func_02134edc(u8 *);
extern s32 func_02136930(void *);
extern void func_02134cb4(u8 *, s32, s32);
extern s32 func_02135920();
extern s32 func_02135960(u8 *, s32, s32);
extern void func_02135984(u8 *, s32, s32);
extern u32 data_02175ab8[104];
extern void func_021147e8(void *, s32, s32);
extern void func_0211470c(void *);
extern void func_02135f0c(void *, u16 *, u16 *);

extern RnaPlaybackSlot data_021756d8[RNA_PLAYBACK_SLOT_COUNT];

extern void func_0213807c(void);
void func_02013858(void *,void *,s32);
void func_0212761c(s16 *,s32,s16 *,s32);
u16 func_02135f7c(u8 *,u32,u16 *);
void func_02136138(void *,void *,u16);
void func_02135abc(u8 *,s16 *,s32);
void func_02135b1c(u8 *,s16 *,s32,s16 **);
void func_02137f80(void *,s32,void *,void *);
#pragma push
#pragma opt_strength_reduction off
void func_02134f44(u8 *arg0){
struct {s16 *ptr;s32 len;} buf[2],rem[2];
s16 *out[2];
u16 count,ca,cb;
register u32 used;
register u32 samples;
register s32 len;
register u32 consumed;
register s16 *src=0;
register s32 n;
register u8 *p=arg0;
u32 ua,ub;
u16 i;
if(*(s8 *)(p+3)==1){
len=*(u16 *)(p+0x2c);
if((u32)len>=6){buf[0].ptr=0;src=*(s16 **)(p+0x28)+*(u16 *)(p+0x2e);}
else {
n=(*( s32 (**)(void *, s32))(*(u8 **)(*(void **)(p+0x10+0*4))+0x24))(*(void **)(p+0x10+0*4),1);
if(n>0){
(*( void (**)(void *, s32, s32, void *))(*(u8 **)(*(void **)(p+0x10+0*4))+0x18))(*(void **)(p+0x10+0*4),1,n,&buf[0]);
src=buf[0].ptr;len=buf[0].len;
if(p[5]){
if(n>=*(u16 *)(p+0x32)*2){
samples=*(u16 *)(p+0x32);
if(len>=(s32)(samples<<1))consumed=(u16)(samples*2);
else{
func_02013858(*(void **)((u8 *)data_021756d8+0x2b0),src,len);
(*( void (**)(void *, s32, void *))(*(u8 **)(*(void **)(p+0x10+0*4))+0x20))(*(void **)(p+0x10+0*4),0,&buf[0]);
consumed=(u16)((u32)samples*2-len);
(*( void (**)(void *, s32, s32, void *))(*(u8 **)(*(void **)(p+0x10+0*4))+0x18))(*(void **)(p+0x10+0*4),1,consumed,&buf[0]);
func_02013858(*(s16 **)((u8 *)data_021756d8+0x2b0)+len/2,buf[0].ptr,buf[0].len);
src=*(s16 **)((u8 *)data_021756d8+0x2b0);len=buf[0].len;
}
}else if(p[1]&4){samples=len/2;consumed=(u16)len;}else{src=0;len=0;consumed=0;}
if(len){
s32 size=((s32)(samples*p[5])/100)&~3;
len=size*2;
func_0212761c(src,samples,*(s16 **)(p+0x28)+*(u16 *)(p+0x30),size);
src=(s16 *)((u32)*(s16 **)(p+0x28)+2*(u32)*(u16 *)(p+0x2e));
*(u16 *)(p+0x30)+=(u16)size;
*(u16 *)(p+0x2c)+=(u16)len;

}
}
}else{
len=*(u16 *)(p+0x2c);if(len==0)return;
src=*(s16 **)(p+0x28)+*(u16 *)(p+0x2e);buf[0].ptr=0;
}
}
if(*(s8 *)(p+2)==2 && *(s8 *)(p+4)>=1){
used=func_02135f7c(*(u8 **)(p+0x20),len,&ca);
ub=func_02135f7c(*(u8 **)(p+0x24),len,&cb);
if(used>ub){used=ub;count=cb;}else{count=ca;}
if(count){
if(*(u16 *)(p+0x98)){
func_02135abc(p,src,used>>1);func_02135b1c(p,src,used>>1,out);
func_02136138(*(void **)(p+0x20),out[0],count);func_02136138(*(void **)(p+0x24),out[1],count);
}else{func_02136138(*(void **)(p+0x20),src,count);func_02136138(*(void **)(p+0x24),src,count);}
}
}else{
used=func_02135f7c(*(u8 **)(p+0x20),len,&count);
if(count)func_02136138(*(void **)(p+0x20),src,count);
}
if(p[5]){
if(*(u16 *)(p+0x2c)){
*(u16 *)(p+0x2c)-=used;*(u16 *)(p+0x2e)+=(u16)(used>>1);
if(*(u16 *)(p+0x2c)<6){
if(*(u16 *)(p+0x2c))func_02013858(*(void **)(p+0x28),*(s16 **)(p+0x28)+*(u16 *)(p+0x2e),*(u16 *)(p+0x2c));
*(u16 *)(p+0x2e)=0;*(u16 *)(p+0x30)=(u32)*(u16 *)(p+0x2c)>>1;
}
}
}else consumed=used;
}else{
n=(*( s32 (**)(void *, s32))(*(u8 **)(*(void **)(p+0x10+0*4))+0x24))(*(void **)(p+0x10+0*4),1);
len=(*( s32 (**)(void *, s32))(*(u8 **)(*(void **)(p+0x10+1*4))+0x24))(*(void **)(p+0x10+1*4),1);
(*( void (**)(void *, s32, s32, void *))(*(u8 **)(*(void **)(p+0x10+0*4))+0x18))(*(void **)(p+0x10+0*4),1,n,&buf[0]);
(*( void (**)(void *, s32, s32, void *))(*(u8 **)(*(void **)(p+0x10+1*4))+0x18))(*(void **)(p+0x10+1*4),1,len,&buf[1]);
ua=func_02135f7c(*(u8 **)(p+0x20),buf[0].len,&ca);
ub=func_02135f7c(*(u8 **)(p+0x24),buf[1].len,&cb);
if(ua>ub){consumed=ub;count=cb;}else{consumed=ua;count=ca;}
if(count){func_02136138(*(void **)(p+0x20),buf[0].ptr,count);func_02136138(*(void **)(p+0x24),buf[1].ptr,count);}
}
if(buf[0].ptr){
for(i=0;i<*(s8 *)(p+3);i++){
if(consumed==buf[i].len){(*( void (**)(void *, s32, void *))(*(u8 **)(*(void **)(p+(u32)i*4+0x10))+0x20))(*(void **)(p+(u32)i*4+0x10),0,&buf[i]);}
else if(consumed==0){(*( void (**)(void *, s32, void *))(*(u8 **)(*(void **)(p+(u32)i*4+0x10))+0x1c))(*(void **)(p+(u32)i*4+0x10),1,&buf[i]);}
else{
func_02137f80(&buf[i],consumed,&buf[i],&rem[i]);
(*( void (**)(void *, s32, void *))(*(u8 **)(*(void **)(p+(u32)i*4+0x10))+0x20))(*(void **)(p+(u32)i*4+0x10),0,&buf[i]);
(*( void (**)(void *, s32, void *))(*(u8 **)(*(void **)(p+(s32)i*4+0x10))+0x1c))(*(void **)(p+(s32)i*4+0x10),1,&rem[i]);
}
}
}
}
#pragma pop
/* Silence pending output on each channel, including duplicated mono output in stereo mode. */
void func_0213545c(u8 *playback) {
    s32 channelIndex = 0;
    s32 outputCount = ((s8)playback[RNA_MONO_STEREO_MODE] >= 1 && (s8)playback[RNA_SOURCE_COUNT] == 1 && (s8)playback[RNA_CHANNEL_COUNT] == 2) ? 2 : (s8)playback[RNA_SOURCE_COUNT];
    for (; channelIndex < outputCount; channelIndex++) {
        func_0213689c(((void **)(playback + RNA_CHANNELS))[channelIndex]);
    }
}

void func_021354ac(u8 *playback) {
    /* Feed enabled playback, or drain paused playback before clearing its pause state. */
    if (func_02134c94(playback) == 1) {
        func_02134f44(playback);
        return;
    }
    if (func_02134edc(playback) != 1) {
        return;
    }
    if (*(u16 *)(playback + RNA_PLAYBACK_BUFFER_BYTES) != 0) {
        func_02134f44(playback);
    } else {
        func_0213545c(playback);
    }
    if (func_02136930(*(void **)(playback + RNA_CHANNELS)) != 0) {
        return;
    }
    playback[RNA_PLAYBACK_STATE] = 0;
    func_02134cb4(playback, 0, 0);
}

void func_0213551c(void) {
    /* Service each allocated RNA playback slot. */
    s32 slotIndex;
    for (slotIndex = 0; slotIndex < RNA_PLAYBACK_SLOT_COUNT; slotIndex++) {
        if (data_021756d8[slotIndex].inUse == 1) {
            func_021354ac((u8 *)&data_021756d8[slotIndex]);
        }
    }
}

void func_02135558(u8 *arg0, u8 arg1) {
    if (arg0 != 0) {
        arg0[3] = arg1;
    }
}

extern u8 data_0215be8c[];
extern s16 func_02135d94(u8 *);
extern void func_02135c8c(void *);
extern s32 func_02135e18(void *, s32);
/* Set each voice's sample rate and record the playback rate-conversion step. */
void func_02135564(u8 *playback, s32 sampleRate) {
    s32 channel;
    if (playback == NULL) {
        return;
    }
    if (func_02135d94(*(u8 **)(playback + RNA_CHANNELS)) == 0) {
        playback[RNA_PLAYBACK_RATE_STEP] = 0;
    } else if (sampleRate == RNA_DEFAULT_SAMPLE_RATE) {
        playback[RNA_PLAYBACK_RATE_STEP] = 0;
    } else if (sampleRate == RNA_VOICE_RATE_UNIT || sampleRate == RNA_VOICE_RATE_UNIT * 2 || sampleRate == RNA_VOICE_RATE_UNIT * 4 || sampleRate == RNA_VOICE_RATE_UNIT * 3 || sampleRate == RNA_VOICE_RATE_UNIT * 6 || sampleRate == RNA_VOICE_RATE_UNIT * 5) {
        playback[RNA_PLAYBACK_RATE_STEP] = sampleRate / RNA_VOICE_RATE_UNIT;
    } else if (sampleRate == RNA_SPECIAL_SAMPLE_RATE) {
        playback[RNA_PLAYBACK_RATE_STEP] = RNA_SPECIAL_RATE_STEP;
    } else {
        playback[RNA_PLAYBACK_RATE_STEP] = 0;
        func_02135c8c(data_0215be8c);
    }
    for (channel = 0; channel < *(s8 *)(playback + RNA_CHANNEL_COUNT); channel++) {
        *(u16 *)(playback + RNA_PLAYBACK_SAMPLE_RATE) = func_02135e18(*(void **)(playback + RNA_CHANNELS + channel * 4), sampleRate);
    }
}

/* Apply the output volume and reset each channel's attenuation to zero. */
void func_02135650(u8 *output) {
    s32 channelIndex;
    if (output == NULL) {
        return;
    }
    func_02135920();
    for (channelIndex = 0; channelIndex < *(s8 *)(output + ADX_OUTPUT_CHANNEL_COUNT); channelIndex++) {
        func_02135960(output, channelIndex, 0);
    }
}

/* Store a clamped channel pan, forcing left/right separation for mono-to-stereo routing. */
void func_02135698(u8 *output, s32 channel, s32 pan) {
    s32 clampedPan;
    if (output == NULL || channel >= *(s8 *)(output + ADX_OUTPUT_CHANNEL_COUNT)) return;
    if (pan >= ADX_OUTPUT_PAN_RIGHT) pan = ADX_OUTPUT_PAN_RIGHT;
    clampedPan = (s16)pan;
    if (ADX_OUTPUT_PAN_LEFT >= clampedPan) clampedPan = ADX_OUTPUT_PAN_LEFT;
    ((s16 *)(output + ADX_OUTPUT_CHANNEL_PAN))[channel] = clampedPan;
    if (*(volatile s8 *)(output + ADX_OUTPUT_STEREO_ROUTING) >= 1 && *(s8 *)(output + ADX_OUTPUT_SOURCE_CHANNEL_COUNT) == ADX_OUTPUT_MONO_CHANNELS && *(s8 *)(output + ADX_OUTPUT_CHANNEL_COUNT) == ADX_OUTPUT_STEREO_CHANNELS) {
        func_02135984(output, 0, ADX_OUTPUT_PAN_LEFT);
        func_02135984(output, 1, ADX_OUTPUT_PAN_RIGHT);
    } else {
        func_02135984(output, channel, *(s16 *)(output + channel * 2 + ADX_OUTPUT_CHANNEL_PAN));
    }
}

void func_02135724(u16 *arg0, u16 arg1) {
    if (arg0 != 0) {
        arg0[7] = arg1;
    }
}

void func_02135730(u8 *arg0) {
    if (arg0 != NULL) {
        arg0[1] |= 4;
    }
}

s32 func_02135744(u8 *arg0) {
    return (arg0[1] & 8) == 8;
}

extern void func_0212a9dc(void);
extern void func_0212a9e8(void);
extern void func_02114728(u8 *, s16);
/* Change the pause-blocking flag and resume or pause an active RNA playback. */
void func_0213575c(u8 *playback, s32 pauseBlocked) {
    u8 playbackState;
    if (playback == NULL) {
        return;
    }
    playbackState = playback[RNA_PLAYBACK_STATE];
    if (pauseBlocked == ((playback[RNA_PLAYBACK_FLAGS] & RNA_PLAYBACK_PAUSE_BLOCKED) == RNA_PLAYBACK_PAUSE_BLOCKED)) {
        return;
    }
    func_0212a9dc();
    playback[RNA_PLAYBACK_FLAGS] = (playback[RNA_PLAYBACK_FLAGS] & ~RNA_PLAYBACK_PAUSE_BLOCKED) | (pauseBlocked << 3);
    func_0212a9e8();
    if (playbackState != RNA_PLAYBACK_STARTED_STATE) {
        return;
    }
    if (pauseBlocked == 1) {
        func_02134cb4(playback, 0, 0);
    } else {
        func_02134cb4(playback, 1, 0);
    }
}

void func_021357dc(u8 **arg0, u8 arg1) {
    arg0[3][4] = arg1;
}

#pragma push
#pragma opt_lifetimes on
#pragma opt_register_coloring off
void func_021357e8(s32 arg0, s32 count, s32 arg2, u32 arg3, s32 arg4, u8 **arg5) {
    register s32 i = 0;
    s32 flag = 0;

    while (i < count) {
        if (arg0 == 1) {
            *(u32 *)(arg5[i + 8] + 0xc) += arg3;
            if (*(u16 *)(arg5[i + 8] + 0x1c) != 0) {
                if (arg3 > *(u16 *)(arg5[i + 8] + 0x1c)) {
                    arg3 = *(u16 *)(arg5[i + 8] + 0x1c);
                }
                *(u16 *)(arg5[i + 8] + 0x1c) -= (u16)arg3;
                *(u32 *)(arg5[i + 8] + 0x14) += arg3 >> 1;
            }
            if ((*(u16 *)(arg5[i + 8] + 0) & 2) == 0) {
                u32 a = *(u32 *)(arg5[i + 8] + 0xc);
                u32 b = *(u32 *)(arg5[i + 8] + 0x10);
                if (a > b) {
                    if (a - b < 0x80000000U) {
                        flag = 1;
                    }
                } else {
                    if (b - a >= 0x80000000U) {
                        flag = 1;
                    }
                }
                if (flag != 0) {
                    *(u16 *)(arg5[i + 8] + 0x1a) = (u16)(*(u32 *)(arg5[i + 8] + 0xc) % 0x1800U);
                    *(u32 *)(arg5[i + 8] + 0x10) = a;
                }
            }
        } else {
            *(u32 *)(arg5[i + 8] + 0xc) += arg3;
            *(u16 *)(arg5[i + 8] + 0x1a) = (u16)(*(u32 *)(arg5[i + 8] + 0xc) % 0x1800U);
            *(u32 *)(arg5[i + 8] + 0x10) = *(u32 *)(arg5[i + 8] + 0xc);
        }
        *(u16 *)(arg5[i + 8] + 0x1e) = 0x1800 - *(u16 *)(arg5[i + 8] + 0x1c);
        i++;
    }
}
#pragma pop
/* Clamp output attenuation, apply it to the hardware stream, and return the requested value. */
s32 func_02135920(u8 *output, s32 requestedVolume) {
    s16 volume = (requestedVolume >= ADX_OUTPUT_VOLUME_MAX) ? ADX_OUTPUT_VOLUME_MAX : requestedVolume;
    volume = (ADX_OUTPUT_VOLUME_MIN >= volume) ? ADX_OUTPUT_VOLUME_MIN : volume;
    *(s16 *)(output + ADX_OUTPUT_VOLUME) = volume;
    func_02114728(output + ADX_OUTPUT_RNA, volume);
    return requestedVolume;
}

extern void func_02114794(u8 *, s32, s32);
/* Store a voice's attenuation and apply it to the corresponding hardware stream channel. */
s32 func_02135960(u8 *output, s32 channelIndex, s32 attenuation) {
    u8 *voice = *(u8 **)(output + RNA_OUTPUT_VOICES + channelIndex * 4);
    *(s16 *)(voice + RNA_VOICE_ATTENUATION) = attenuation;
    func_02114794(output + RNA_OUTPUT_SOUND_STREAM, channelIndex, attenuation);
    return attenuation;
}

void func_02135984(u8 *output, s32 channel, s32 pan) {
    /* Convert ADX pan to hardware pan and apply it to the output voice. */
    if (pan == 0) pan = ADX_HARDWARE_PAN_CENTER;
    else if (pan == ADX_OUTPUT_PAN_LEFT) pan = 0;
    else if (pan == ADX_OUTPUT_PAN_RIGHT) pan = ADX_HARDWARE_PAN_MAX;
    else pan = (pan + 15) * 128 / 30;
    u8 *voice = *(u8 **)(output + channel * 4 + ADX_OUTPUT_VOICES);
    *(u16 *)(voice + ADX_VOICE_PAN) = pan;
    func_021147e8(output + ADX_OUTPUT_RNA, channel, pan);
}

#pragma opt_common_subs off
/* Acknowledge ready channel buffers and advance each cursor by its available halfword count. */
void func_021359e4(u8 *stream) {
    s32 channel;
    u16 freeCount;
    u16 availableCount;
    func_0211470c(stream + 0x34);
    for (channel = 0; channel < *(s8 *)(stream + 2); channel++) {
        u16 flags = *(u16 *)(*(void **)(stream + channel * 4 + 0x20));
        if ((flags & 8) == 0) return;
        *(u16 *)(*(void **)(stream + channel * 4 + 0x20)) = flags & 0xfff7;
        func_02135f0c(*(void **)(stream + channel * 4 + 0x20), &freeCount, &availableCount);
        if (availableCount != 0) {
            *(u32 *)(*(void **)(stream + channel * 4 + 0x20) + 0x14) += (u32)availableCount >> 1;
        }
    }
}
#pragma opt_common_subs on
/* Reset each output voice's measured level and playback position. */
void func_02135a80(u8 *output)
{
    s32 channel = 0;
    for (; channel < *(s8 *)(output + ADX_OUTPUT_CHANNEL_COUNT); channel++) {
        *(u16 *)(((u8 **)(output + ADX_OUTPUT_VOICES))[channel] + PCM_STATE_MEAN_ABSOLUTE_LEVEL) = 0;
        *(s32 *)(((u8 **)(output + ADX_OUTPUT_VOICES))[channel] + ADX_VOICE_PLAYBACK_POSITION) = 0;
    }
}

void func_02135abc(u8 *stream, s16 *samples, s32 sampleCount) {
    /* Queue samples ahead of the stereo filter's read position in its delay ring. */
    s32 sampleIndex;
    s32 writePosition = *(u16 *)(stream + RNA_FILTER_READ_POSITION) + *(u16 *)(stream + RNA_FILTER_LENGTH);
    if (writePosition >= *(s32 *)(stream + RNA_FILTER_CAPACITY)) {
        writePosition -= *(s32 *)(stream + RNA_FILTER_CAPACITY);
    }
    for (sampleIndex = 0; sampleIndex < sampleCount; sampleIndex++) {
        (*(s16 **)(stream + RNA_FILTER_BUFFER))[writePosition] = samples[sampleIndex];
        writePosition++;
        if (writePosition == *(s32 *)(stream + RNA_FILTER_CAPACITY)) {
            writePosition = 0;
        }
    }
}

#pragma push
#pragma optimization_level 3
#pragma scheduling off
void func_02135b1c(u8 *arg0, s16 *arg1, s32 count, s16 **out)
{
  s16 *new_var2;
  s16 *left = *((s16 **) (((u8 *) data_021756d8) + 0x2b4));
  s16 *right;
  u8 *new_var;
  u16 pos;
  s32 i;
  out[0] = left;
  new_var2 = (*((s16 **) (((u8 *) data_021756d8) + 0x2b4))) + (*((s32 *) (arg0 + 0xa4)));
  right = new_var2;
  out[1] = right;
  pos = *((u16 *) (arg0 + ((unsigned long) 0xa8)));
  new_var = arg0 + 0xa8;
  for (i = 0; ((0, i)) < count; i++)
  {
    s32 v = ((3 * arg1[i]) + (2 * (*((s16 **) (arg0 + 0x9c)))[pos])) >> 2;
    if (v > 32767)
    {
      v = 32767;
    }
    else
      if (v < (-32768))
    {
      v = -32768;
    }
    left[i] = v;
    if ((arg0 && arg0) != 0)
    {
    }
    v = ((3 * arg1[i]) - (2 * (*((s16 **) (arg0 + 0x9c)))[pos])) >> 2;
    if (v > 32767)
    {
      v = 32767;
    }
    else
      if (v < (-32768))
    {
      v = -32768;
    }
    right[i] = v;
    pos++;
    if ((*((s32 *) (arg0 + 0xa4))) == pos)
    {
      pos = 0;
    }
  }

  *((u16 *) new_var) = pos;
}
#pragma pop
void func_02135c00(void) {
    func_0213807c();
}

extern void func_0213808c(void);
void func_02135c0c(void) {
    func_0213808c();
}

/* Initialize RNA error reporting by clearing its message and callback registration. */
void func_02135c18(void) {
    func_02013878(data_021759b4, 0, RNA_ERROR_MESSAGE_BUFFER_BYTES);
    data_021759ac[RNA_ERROR_CALLBACK_FUNCTION_WORD] = 0;
    data_021759ac[RNA_ERROR_CALLBACK_CONTEXT_WORD] = 0;
}

void func_02135c48(void) {
    /* Clear the retained RNA error message and unregister its callback and context. */
    func_02013878(data_021759b4, 0, RNA_ERROR_MESSAGE_BUFFER_BYTES);
    data_021759ac[RNA_ERROR_CALLBACK_FUNCTION_WORD] = 0;
    data_021759ac[RNA_ERROR_CALLBACK_CONTEXT_WORD] = 0;
}

void func_02135c78(u32 arg0, u32 arg1) {
    data_021759ac[1] = arg0;
    data_021759ac[0] = arg1;
}

extern void func_02016e88(void *, void *, s32);
extern void func_02135d4c(s32, u16);
extern void func_02135d24(u16);
extern s32 data_02175ab4;
/* Retain the RNA error message and notify the registered error callback. */
void func_02135c8c(void *message) {
    func_02016e88(data_021759b4, message, RNA_ERROR_MESSAGE_COPY_BYTES);
    if (data_021759ac[1] != 0) {
        ((void (*)(u32, void *))data_021759ac[1])(data_021759ac[0], data_021759b4);
    }
}

extern void *memset(void *, int, unsigned long);
void func_02135ccc(void) {
    /* Reset the eight RNA voices and restore their default rate conversion and mode. */
    __clear(data_02175ab8, RNA_VOICE_COUNT * RNA_VOICE_SIZE);
    data_02175ab4 = 0;
    func_02135d4c(0, 1);
    func_02135d24(2);
}
void func_02135d20(void) {
}

void func_02135d24(u16 voiceSetting) {
    /* Set the shared halfword setting at offset 0x2c in all RNA voices. */
    s32 voiceIndex;
    for (voiceIndex = 0; voiceIndex < RNA_VOICE_COUNT; voiceIndex++) {
        *(u16 *)((u8 *)data_02175ab8 + voiceIndex * RNA_VOICE_SIZE + 0x2c) = voiceSetting;
    }
}

#pragma push
#pragma opt_propagation off
