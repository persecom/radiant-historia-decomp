/* 12 functions from 0x02130300 to 0x021312A4 (main), found by ds-decomp. */
#include "common.h"
#include "audio_synthesis.h"
extern u8 data_0215b120[], data_0215b148[], data_0215b174[];
extern void (*data_02173588)(u8 *);
extern void (*data_0217357c)(void), (*data_02173580)(void), (*data_02173584)(void), (*data_021735a0)(void);
extern void (*data_0217359c)(void *, u32, u32);
extern void func_0213273c(void), func_02132ad8(void), func_021324b4(void);
extern void func_02132aac(void *, u32, u32);
extern void *func_021325d4(u32, int, void *, void *, int);

extern u32 data_0215a0d8[];
extern void (*data_02173434[])(u32);
extern u8 data_0215b1a4[];

extern void func_0212bda8(void *);
extern void func_0212824c(void);
extern void func_0212e61c(void);
extern void func_02132770(void *);
extern void func_021326e4(void *);
extern void func_0212e628(void);
extern void func_02132568(void);

extern void func_02132ae8(void);
extern s32 data_0215a07c[];
extern s32 func_0212f3fc(void *, s32);
#pragma push
#pragma opt_common_subs off
#pragma scheduling off
#pragma peephole off
#pragma opt_strength_reduction off
void func_02130300(void *bs, u8 *hdr, s32 bit_alloc[][32], s32 scalefactor[][3][32], unsigned long gr, s16 samples[][3][32], s32 *sf_table)
{
  s32 sb;
  s32 ch;
  int new_var;
  s32 j;
  s32 sblimit = *((s32 *) (hdr + 0x10));
  s32 nch = *((s32 *) (hdr + 0x4));
  s32 jsbound = *((s32 *) (hdr + 0x14));
  u8 *alloc_tbl = *((u8 **) (hdr + 0x18));
  int new_var5;
  int new_var6;
  int new_var10;
  int new_var11;
  s32 *new_var3;
  s32 *new_var7;
  s32 *new_var9;
  s32 *new_var12;
  s32 new_var4;
  s32 new_var8;
  s32 new_var2;
  for (sb = 0; sb < sblimit; sb++)
  {
    for (ch = 0; (ch < ((sb < jsbound) ? (nch) : (1))) != 0; ch++)
    {
      s32 ba = bit_alloc[ch][sb];
      new_var2 = ba;
      if (ba != 0)
      {
        s32 *entry = (s32 *) ((alloc_tbl + (sb * 0x180)) + (new_var2 * 0x18));
        s32 d = entry[5];
        s32 c = entry[4];
        s32 sf = sf_table[scalefactor[ch][gr][sb]];
        if (entry[2] == 3)
        {
          s32 bits = entry[1];
          new_var3 = &c;
          if (bits <= 8)
          {
            s32 code = func_0212f3fc(bs, bits * 3);
            s32 mask = data_0215a07c[bits];
            s32 tmp = ((c * (code & mask)) + new_var2) >> 2;
            new_var2 = d;
            tmp = tmp * sf;
            samples[ch][2][sb] = (s16) (tmp >> 16);
            code >>= bits;
            samples[ch][1][sb] = (s16) ((((((*new_var3) * (mask & (code >> bits))) + d) >> 2) * sf) >> 16);
            samples[ch][0][sb] = (s16) (((((((sblimit = code) >> bits) * (*(new_var7 = new_var3))) + d) >> 2) * sf) >> 16);
          }
          else
          {
            s16 *row;
            new_var9 = new_var7;
            new_var5 = func_0212f3fc(bs, bits);
            new_var5 = ((new_var5 * (*new_var7)) + d) >> 2;
            samples[ch][0][sb] = (s16) ((new_var5 * sf) >> 16);
            row = &samples[ch][0][sb];
            new_var8 = func_0212f3fc(bs, bits);
            row[0x20] = (s16) (((((new_var8 * (*new_var9)) + d) >> 2) * sf) >> 16);
            new_var4 = func_0212f3fc(bs, bits);
            row[0x40] = (s16) (((((new_var4 * (*new_var7)) + d) >> 2) * sf) >> 16);
          }
        }
        else
        {
          s32 steps = entry[0];
          s32 code = func_0212f3fc(bs, entry[1]);
          new_var12 = &code;
          if (steps == 3)
          {
            samples[ch][0][sb] = (s16) ((((((code % 3) * (*new_var7)) + d) >> 2) * sf) >> 16);
            code /= 3;
            samples[ch][1][sb] = (s16) ((((((code % 3) * c) + d) >> 2) * sf) >> 16);
            code /= 3;
            samples[ch][2][sb] = (s16) ((((((code % 3) * (*new_var7)) + d) >> 2) * sf) >> 16);
          }
          else
            if (steps == 5)
          {
            samples[ch][0][sb] = (s16) (((((((*new_var12) % 5) * c) + d) >> 2) * sf) >> 16);
            code /= 5;
            samples[ch][1][sb] = (s16) ((((((code % 5) * c) + d) >> 2) * sf) >> 16);
            code /= 5;
            samples[ch][2][sb] = (s16) (new_var = (((((code % 5) * c) + d) >> 2) * sf) >> 16);
          }
          else
            if (steps == 9)
          {
            new_var6 = ((((code % 9) & 0xFF) & 0xFF) & 0xFF) & 0xFF;
            new_var11 = ((new_var6 * (*new_var7)) + d) >> 2;
            samples[ch][0][sb] = (s16) ((new_var11 * sf) >> 16);
            new_var9 = &c;
            code /= 9;
            samples[ch][1][sb] = (s16) ((((((code % 9) * (*new_var9)) + d) >> 2) * sf) >> 16);
            code /= 9;
            samples[ch][2][sb] = (s16) ((((((code % 9) * (*new_var9)) + d) >> 2) * sf) >> 16);
          }
          else
          {
            for (j = 0; j < 3; j++)
            {
              new_var10 = (0, code % steps);
              samples[ch][j][sb] = (s16) (((((new_var10 * (*new_var7)) + d) >> 2) * sf) >> 16);
              code /= steps;
            }

          }
        }
      }
      else
      {
        samples[ch][0][sb] = 0;
        samples[ch][1][sb] = 0;
        samples[ch][2][sb] = 0;
      }
      if ((nch == 2) && (sb >= jsbound))
      {
        for (j = 0; j < 3; j++)
        {
          samples[1][j][sb] = samples[0][j][sb];
        }

      }
    }

  }

  for (sb = sblimit; sb < 32; sb++)
  {
    for (ch = 0; ch < nch; ch++)
    {
      for (j = 0; j < 3; j++)
      {
        samples[ch][j][sb] = 0;
      }

    }

  }

}
#pragma pop
void func_02130858(u32 *tableAddress, u32 *tableSize) {
    /* Return the built-in AHX initialization table address and byte size when requested. */
    if (tableAddress != NULL) {
        *tableAddress = data_0215a0d8[0];
    }
    if (tableSize != NULL) {
        *tableSize = data_0215a0d8[1];
    }
}

void func_021309e8(void *);
void func_02130a5c(u8 *);
void func_02130a50(void);
void func_02130a44(void);
void func_021309c8(u32);
/* Create an AHXSJD decoder in the supplied work area and install its playback callbacks. */
void func_02130880(u8 *player, void *workBuffer, int workSize) {
    void *decoder;
    u8 *playerConfig;
    u8 *playbackState;
    if (!player || !workBuffer) {
        func_0212bda8(data_0215b120);
        return;
    }
    if (workSize < AUDIO_DECODER_MIN_WORK_SIZE) {
        func_0212bda8(data_0215b148);
        return;
    }
    func_0212824c();
    func_021309c8((u32)player);
    func_021324b4();
    playerConfig = *(u8 **)(player + 4);
    playbackState = *(u8 **)(playerConfig + 4);
    decoder = func_021325d4(*(u32 *)(player + 0x10), 1, player + 0x18, workBuffer, workSize);
    if (!decoder) {
        func_0212bda8(data_0215b174);
        return;
    }
    func_0212e61c();
    *(void **)(playbackState + 0xb8) = decoder;
    data_02173434[0] = (void (*)(u32))func_021309e8;
    data_02173588 = func_02130a5c;
    data_0217357c = func_02130a50;
    data_02173580 = func_02130a44;
    data_02173584 = func_0213273c;
    data_021735a0 = func_02132ad8;
    data_0217359c = func_02132aac;
    func_02132aac(decoder, *(u32 *)(playerConfig + 0x58), *(u32 *)(playerConfig + 0x5c));
    func_0212e628();
}

/* Invoke the installed AHX player-release callback when one is available. */
void func_021309c8(u32 player) {
    if (data_02173434[0] != NULL) {
        data_02173434[0](player);
    }
}

/* Stop and release the player's AHX decoder and its shared resources. */
void func_021309e8(void *player) {
    u8 *playback;
    void *decoder;
    if (player == NULL) {
        func_0212bda8(data_0215b1a4);
        return;
    }
    func_0212824c();
    playback = *(u8 **)(*(u8 **)((u8 *)player + 4) + 4);
    decoder = *(void **)(playback + AHX_PLAYBACK_PUMP);
    if (decoder == NULL) {
        return;
    }
    func_0212e61c();
    func_02132770(decoder);
    func_021326e4(decoder);
    *(void **)(playback + AHX_PLAYBACK_PUMP) = NULL;
    func_0212e628();
    func_02132568();
}

void func_02130a44(void) {
    func_02132ae8();
}

extern void func_02132af0(void);
void func_02130a50(void) {
    func_02132af0();
}

extern s32 func_02132734(void *);
extern void func_02132afc(void *, s32);
extern void func_02132744(void *);
extern void func_02132a6c(void *);
extern s32 func_02132a9c(void *);
extern s32 func_02132a94(void *);
/* Start or service the AHX decode pump and publish sample and input-byte progress. */
void func_02130a5c(u8 *playback) {
    void *pump = *(void **)(playback + AHX_PLAYBACK_PUMP);
    s32 zero = 0, step, newSamples, priorSamples;
    if (func_02132734(pump) == 0) {
        *(s32 *)(playback + AHX_PLAYBACK_NEW_SAMPLES) = zero;
        *(s32 *)(playback + AHX_PLAYBACK_OUTPUT_SAMPLES) = zero;
        func_02132770(pump);
    }
    if (*(s32 *)(playback + AHX_PLAYBACK_STATE) == AHX_PLAYBACK_START) {
        if (*(s32 *)(playback + AHX_PLAYBACK_LOOPING) == 0) func_02132afc(pump, 0);
        else func_02132afc(pump, 1);
        *(s32 *)(playback + AHX_PLAYBACK_OUTPUT_SAMPLES) = zero;
        func_02132744(pump);
        *(s32 *)(playback + AHX_PLAYBACK_STATE) = AHX_PLAYBACK_RUNNING;
    } else if (*(s32 *)(playback + AHX_PLAYBACK_STATE) == AHX_PLAYBACK_RUNNING) {
        for (step = 0; step < *(s32 *)(playback + AHX_PLAYBACK_PUMP_STEPS); step++) func_02132a6c(pump);
        newSamples = func_02132a9c(pump);
        priorSamples = *(s32 *)(playback + AHX_PLAYBACK_OUTPUT_SAMPLES);
        newSamples -= priorSamples;
        *(s32 *)(playback + AHX_PLAYBACK_NEW_SAMPLES) = newSamples;
        *(s32 *)(playback + AHX_PLAYBACK_OUTPUT_SAMPLES) = priorSamples + newSamples;
        *(s32 *)(playback + AHX_PLAYBACK_SOURCE_BYTES) = func_02132a94(pump);
        if (func_02132734(pump) == AUDIO_PUMP_FINISHED) {
            func_02132770(pump);
            *(s32 *)(playback + AHX_PLAYBACK_STATE) = zero;
        }
    }
}

void func_02130b48(const s32 *a,const s32 *b,s16 *out) {
 const s32 *original=b;
 s16 *last=out+48,*mid=out+16,*hi=out+63,*lo=out+33,*neg=out+32;
 u32 n=16;
 do {s32 sum=(s16)a[0]*(s16)b[0]; sum+=(s16)(a[0]>>16)*(s16)(b[0]>>16);
sum+=(s16)a[1]*(s16)b[1];sum+=(s16)(a[1]>>16)*(s16)(b[1]>>16);
sum+=(s16)a[2]*(s16)b[2];sum+=(s16)(a[2]>>16)*(s16)(b[2]>>16);
sum+=(s16)a[3]*(s16)b[3];sum+=(s16)(a[3]>>16)*(s16)(b[3]>>16);
sum+=(s16)a[4]*(s16)b[4];sum+=(s16)(a[4]>>16)*(s16)(b[4]>>16);
sum+=(s16)a[5]*(s16)b[5];sum+=(s16)(a[5]>>16)*(s16)(b[5]>>16);
sum+=(s16)a[6]*(s16)b[6];sum+=(s16)(a[6]>>16)*(s16)(b[6]>>16);
sum+=(s16)a[7]*(s16)b[7];sum+=(s16)(a[7]>>16)*(s16)(b[7]>>16);
sum+=(s16)a[8]*(s16)b[8];sum+=(s16)(a[8]>>16)*(s16)(b[8]>>16);
sum+=(s16)a[9]*(s16)b[9];sum+=(s16)(a[9]>>16)*(s16)(b[9]>>16);
sum+=(s16)a[10]*(s16)b[10];sum+=(s16)(a[10]>>16)*(s16)(b[10]>>16);
sum+=(s16)a[11]*(s16)b[11];sum+=(s16)(a[11]>>16)*(s16)(b[11]>>16);
sum+=(s16)a[12]*(s16)b[12];sum+=(s16)(a[12]>>16)*(s16)(b[12]>>16);
sum+=(s16)a[13]*(s16)b[13];sum+=(s16)(a[13]>>16)*(s16)(b[13]>>16);
sum+=(s16)a[14]*(s16)b[14];sum+=(s16)(a[14]>>16)*(s16)(b[14]>>16);
sum+=(s16)a[15]*(s16)b[15];sum+=(s16)(a[15]>>16)*(s16)(b[15]>>16);
 s32 value=sum>>12; *out++=value;*neg--=-value;b+=16;}while(--n != 0);
 *mid=0;b=original+528;n=15;
 do {s32 sum=(s16)a[0]*(s16)b[0]+(s16)(a[0]>>16)*(s16)(b[0]>>16);
sum+=(s16)a[1]*(s16)b[1];sum+=(s16)(a[1]>>16)*(s16)(b[1]>>16);
sum+=(s16)a[2]*(s16)b[2];sum+=(s16)(a[2]>>16)*(s16)(b[2]>>16);
sum+=(s16)a[3]*(s16)b[3];sum+=(s16)(a[3]>>16)*(s16)(b[3]>>16);
sum+=(s16)a[4]*(s16)b[4];sum+=(s16)(a[4]>>16)*(s16)(b[4]>>16);
sum+=(s16)a[5]*(s16)b[5];sum+=(s16)(a[5]>>16)*(s16)(b[5]>>16);
sum+=(s16)a[6]*(s16)b[6];sum+=(s16)(a[6]>>16)*(s16)(b[6]>>16);
sum+=(s16)a[7]*(s16)b[7];sum+=(s16)(a[7]>>16)*(s16)(b[7]>>16);
sum+=(s16)a[8]*(s16)b[8];sum+=(s16)(a[8]>>16)*(s16)(b[8]>>16);
sum+=(s16)a[9]*(s16)b[9];sum+=(s16)(a[9]>>16)*(s16)(b[9]>>16);
sum+=(s16)a[10]*(s16)b[10];sum+=(s16)(a[10]>>16)*(s16)(b[10]>>16);
sum+=(s16)a[11]*(s16)b[11];sum+=(s16)(a[11]>>16)*(s16)(b[11]>>16);
sum+=(s16)a[12]*(s16)b[12];sum+=(s16)(a[12]>>16)*(s16)(b[12]>>16);
sum+=(s16)a[13]*(s16)b[13];sum+=(s16)(a[13]>>16)*(s16)(b[13]>>16);
sum+=(s16)a[14]*(s16)b[14];sum+=(s16)(a[14]>>16)*(s16)(b[14]>>16);
sum+=(s16)a[15]*(s16)b[15];sum+=(s16)(a[15]>>16)*(s16)(b[15]>>16);
 s16 value=sum>>12;*lo++=value;*hi--=value;b+=16;}while(--n != 0);
 *last=-(((const s16 *)a)[0]+((const s16 *)a)[1]+((const s16 *)a)[2]+((const s16 *)a)[3]+((const s16 *)a)[4]+((const s16 *)a)[5]+((const s16 *)a)[6]+((const s16 *)a)[7]+((const s16 *)a)[8]+((const s16 *)a)[9]+((const s16 *)a)[10]+((const s16 *)a)[11]+((const s16 *)a)[12]+((const s16 *)a)[13]+((const s16 *)a)[14]+((const s16 *)a)[15]+((const s16 *)a)[16]+((const s16 *)a)[17]+((const s16 *)a)[18]+((const s16 *)a)[19]+((const s16 *)a)[20]+((const s16 *)a)[21]+((const s16 *)a)[22]+((const s16 *)a)[23]+((const s16 *)a)[24]+((const s16 *)a)[25]+((const s16 *)a)[26]+((const s16 *)a)[27]+((const s16 *)a)[28]+((const s16 *)a)[29]+((const s16 *)a)[30]+((const s16 *)a)[31]);
}

/* Apply the unwrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02130ecc(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
 int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
 do {
  s16 *sampleBase = samples;
  s32 windowSum = 0;
  windowSum += *windowCoefficients++ * *samples++;
  windowSum += *windowCoefficients++ * sampleBase[96];
  windowSum += *windowCoefficients++ * sampleBase[128];
  windowSum += *windowCoefficients++ * sampleBase[224];
  windowSum += *windowCoefficients++ * sampleBase[256];
  windowSum += *windowCoefficients++ * sampleBase[352];
  windowSum += *windowCoefficients++ * sampleBase[384];
  windowSum += *windowCoefficients++ * sampleBase[480];
  windowSum += *windowCoefficients++ * sampleBase[512];
  windowSum += *windowCoefficients++ * sampleBase[608];
  windowSum += *windowCoefficients++ * sampleBase[640];
  windowSum += *windowCoefficients++ * sampleBase[736];
  windowSum += *windowCoefficients++ * sampleBase[768];
  windowSum += *windowCoefficients++ * sampleBase[864];
  windowSum += *windowCoefficients++ * sampleBase[896];
  windowSum += *windowCoefficients++ * sampleBase[992];
  if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = AUDIO_PCM16_MAX;
  else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = AUDIO_PCM16_MIN;
  else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
 } while (--samplesRemaining > 0);
}

/* Window a wrapped synthesis-buffer phase into 32 saturated PCM16 samples. */
void func_02131014(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples; windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[352];
        windowSum += *windowCoefficients++ * sampleBase[384];
        windowSum += *windowCoefficients++ * sampleBase[480];
        windowSum += *windowCoefficients++ * sampleBase[512];
        windowSum += *windowCoefficients++ * sampleBase[608];
        windowSum += *windowCoefficients++ * sampleBase[640];
        windowSum += *windowCoefficients++ * sampleBase[736];
        windowSum += *windowCoefficients++ * sampleBase[768];
        windowSum += *windowCoefficients++ * sampleBase[864];
        windowSum += *windowCoefficients++ * sampleBase[896];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Window 32 synthesis samples with 16 coefficients each and saturate to PCM16. */
void func_0213115c(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    do {
        s16 *sampleBase = samples;
        s32 windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[352];
        windowSum += *windowCoefficients++ * sampleBase[384];
        windowSum += *windowCoefficients++ * sampleBase[480];
        windowSum += *windowCoefficients++ * sampleBase[512];
        windowSum += *windowCoefficients++ * sampleBase[608];
        windowSum += *windowCoefficients++ * sampleBase[640];
        windowSum += *windowCoefficients++ * sampleBase[736];
        windowSum += *windowCoefficients++ * sampleBase[768];
        windowSum += *windowCoefficients++ * sampleBase[864];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = AUDIO_PCM16_MAX;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = AUDIO_PCM16_MIN;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

