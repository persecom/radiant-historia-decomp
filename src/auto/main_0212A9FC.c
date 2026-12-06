/* 10 functions from 0x0212A9FC to 0x0212B8E0 (main), found by ds-decomp. */
#include "common.h"
#include "adx_decode.h"
#include "adx_header.h"
extern f64 func_02020058(f64);
extern f64 func_0201dea0(f64);
extern f32 func_0201f884(s32);
extern f32 func_020201f4(f32,f32), func_02020888(f32,f32), func_02020604(f32,f32), func_020203d4(f32,f32);
extern f64 func_0201f800(f32);
extern f32 func_0201f114(f64);
extern s32 func_0201ff0c(f32);

extern s32 data_0217397c;
extern s32 data_02173980;
extern const s32 data_02145888[];

s32 func_0212abac(s8 *, s32, s16 *, s16 *, s16 *, s16 *, s16, s16, s16 *, s16, s16);
#pragma push
#pragma opt_instruction_scheduling off
s32 func_0212a9fc(s8 *src, s32 nblk, s16 *dst, s16 *dly, s16 coef1, s16 coef2, s16 *xor_key, s16 mult, s16 inc)
{
  s32 s0;
  s32 predictor;
  s32 s1;
  s32 d;
  s32 s2;
  s32 i;
  s32 j;
  s16 scale;
  s1 = dly[0];
  s2 = dly[1];
  for (i = 0; i < nblk; i++)
  {
    scale = *((s16 *) src);
    scale = (s16) (((scale >> 8) & 0xff) | ((scale << 8) & 0xff00));
    if (scale & 0x8000)
    {
      return i;
    }
    src += 2;
    scale = (s16) (((scale ^ (*xor_key)) & 0x1fff) + 1);
    *xor_key = ((*xor_key) * mult) + inc;
    *xor_key &= 0x7fff;
    for (j = 0; j < 32; j += 2)
    {
      s0 = (coef1 * s1) + (coef2 * s2);
      d = *(src++);
      s2 = ((d >> 4) * scale) + (s0 >> 12);
      s2 += data_02173980;
      if ((s2 > 0x7fff) || (s2 < (-0x8000)))
      {
        if (s2 < (-0x8000))
        {
          s2 = -0x8000;
        }
        else
          if (s2 > 0x7fff)
        {
          s2 = 0x7fff;
        }
      }
      *(dst++) = s2;
      predictor = (s1 * coef2) + (coef1 * s2);
      s1 = (data_02145888[d & 0xf] * scale) + (predictor >> 12);
      s1 += data_02173980;
      if ((s1 > 0x7fff) || (s1 < (-0x8000)))
      {
        if (s1 < (-0x8000))
        {
          s1 = -0x8000;
        }
        else
          if (s1 > 0x7fff)
        {
          s1 = 0x7fff;
        }
      }
      *(dst++) = s1;
    }

  }

  dly[0] = s1;
  dly[1] = s2;
  return nblk;
}
#pragma pop
/* Decode encrypted stereo ADX block pairs and write their saturated mono mix to both outputs. */
s32 func_0212abac(s8 *encoded, s32 blockCount, s16 *outputLeft, s16 *historyLeft, s16 *outputRight, s16 *historyRight, s16 predictorCoef1, s16 predictorCoef2, s16 *scaleKey, s16 keyMultiplier, s16 keyIncrement)
{
  s32 lowNibbleRight;
  s32 mixedLowSample;
  s16 *writtenSample;
  register s32 olderLeft;
  register s32 recentRight;
  register s32 recentLeft;
  register s32 mixedHighSample;
  register s32 olderRight;
  s32 sampleIndex;
  s32 blockPairIndex;
  s32 packedLeft;
  s32 packedRightOrNextKey;
  s32 blockPairs = blockCount / 2;
  recentLeft = historyLeft[0];
  olderLeft = historyLeft[1];
  recentRight = historyRight[0];
  olderRight = historyRight[1];
  for (blockPairIndex = 0; blockPairIndex < blockPairs; blockPairIndex++)
  {
    register s16 scaleLeft = *((s16 *) encoded);
    register s16 scaleRight;
    scaleLeft = (s16) (((scaleLeft >> 8) & 255) | ((scaleLeft << 8) & 0xff00));
    if (scaleLeft & ADX_END_MARKER)
    {
      return blockPairIndex * 2;
    }
    scaleLeft = (s16) (((scaleLeft ^ (*scaleKey)) & ADX_SCALE_MASK) + 1);
    *scaleKey = ((*scaleKey) * keyMultiplier) + keyIncrement;
    *((volatile s16 *) scaleKey) &= ADX_PCM_MAX;
    scaleRight = *((s16 *) (encoded + ADX_BLOCK_BYTES));
    scaleRight = (s16) (((scaleRight >> 8) & 255) | ((scaleRight << 8) & 0xff00));
    if (scaleRight & ADX_END_MARKER)
    {
      return blockPairIndex * 2;
    }
    packedRightOrNextKey = ((*scaleKey) * keyMultiplier) + keyIncrement;
    encoded += 2;
    scaleRight = (s16) (((scaleRight ^ (*scaleKey)) & ADX_SCALE_MASK) + 1);
    *scaleKey = packedRightOrNextKey;
    *((volatile s16 *) scaleKey) &= ADX_PCM_MAX;
    for (sampleIndex = 0; sampleIndex < ADX_SAMPLES_PER_BLOCK; sampleIndex += 2)
    {
      s32 minimumSample = ADX_PCM_MIN;
      packedLeft = *encoded;
      packedRightOrNextKey = encoded[ADX_BLOCK_BYTES];
      encoded++;
      olderLeft = ((packedLeft >> 4) * scaleLeft) + (((predictorCoef1 * recentLeft) + (predictorCoef2 * olderLeft)) >> 12);
      if ((olderLeft > ADX_PCM_MAX) || (olderLeft < minimumSample))
      {
        if (olderLeft < minimumSample)
        {
          olderLeft = minimumSample;
        }
        else
          if (olderLeft > ADX_PCM_MAX)
        {
          olderLeft = ADX_PCM_MAX;
        }
      }
      olderRight = ((packedRightOrNextKey >> 4) * scaleRight) + (((predictorCoef1 * recentRight) + (predictorCoef2 * olderRight)) >> 12);
      if ((olderRight > ADX_PCM_MAX) || (olderRight < minimumSample))
      {
        if (olderRight < minimumSample)
        {
          olderRight = minimumSample;
        }
        else
          if (olderRight > ADX_PCM_MAX)
        {
          olderRight = ADX_PCM_MAX;
        }
      }
      mixedHighSample = ((olderLeft + olderRight) * 7) / 10;
      if ((mixedHighSample > ADX_PCM_MAX) || (mixedHighSample < minimumSample))
      {
        if (mixedHighSample < minimumSample)
        {
          mixedHighSample = minimumSample;
        }
        else
          if (mixedHighSample > ADX_PCM_MAX)
        {
          mixedHighSample = ADX_PCM_MAX;
        }
      }
      *(outputRight++) = mixedHighSample;
      {
        packedLeft = data_02145888[packedLeft & 15];
        lowNibbleRight = data_02145888[packedRightOrNextKey & 15];
        *(outputLeft++) = *((volatile s16 *) (outputRight - 1));
        recentLeft = (packedLeft * scaleLeft) + (((predictorCoef1 * olderLeft) + (predictorCoef2 * recentLeft)) >> 12);
        if ((recentLeft > ADX_PCM_MAX) || (recentLeft < minimumSample))
        {
          if (recentLeft < minimumSample)
          {
            recentLeft = minimumSample;
          }
          else
            if (recentLeft > ADX_PCM_MAX)
          {
            recentLeft = ADX_PCM_MAX;
          }
        }
        recentRight = (lowNibbleRight * scaleRight) + (((predictorCoef1 * olderRight) + (predictorCoef2 * recentRight)) >> 12);
        if ((recentRight > ADX_PCM_MAX) || (recentRight < minimumSample))
        {
          if (recentRight < minimumSample)
          {
            recentRight = minimumSample;
          }
          else
            if (recentRight > ADX_PCM_MAX)
          {
            recentRight = ADX_PCM_MAX;
          }
        }
        mixedLowSample = ((recentLeft + recentRight) * 7) / 10;
        mixedLowSample += data_02173980;
        if ((mixedLowSample > ADX_PCM_MAX) || (mixedLowSample < minimumSample))
        {
          if (mixedLowSample < minimumSample)
          {
            mixedLowSample = minimumSample;
          }
          else
            if (mixedLowSample > ADX_PCM_MAX)
          {
            mixedLowSample = ADX_PCM_MAX;
          }
        }
        writtenSample = outputRight++;
        *writtenSample = mixedLowSample;
        *(outputLeft++) = *((volatile s16 *) writtenSample);
      }
    }

    encoded += ADX_BLOCK_BYTES;
  }

  historyLeft[0] = recentLeft;
  historyLeft[1] = olderLeft;
  historyRight[0] = recentRight;
  historyRight[1] = olderRight;
  return blockCount;
}

#pragma push
#pragma opt_strength_reduction off
s32 func_0212afc0(s8 *src, s32 nblk, s16 *dst, s16 *dly, s16 *dstR, s16 *dlyR, s16 coef1, s16 coef2, s16 *xor_key, s16 mult, s16 inc) {
    register s32 c2;
    register s32 c1;
    register s32 s2;
    register s32 t1;
    register s32 s1;
    register s32 t2;
    register s16 *dstRp = dstR;
    register s16 *dlyRp = dlyR;
    s32 j;
    s32 i;
    s32 d;
    s32 e;
    s32 blocks = nblk / 2;
    s1 = dly[0];
    s2 = dly[1];
    t1 = dlyRp[0];
    t2 = dlyRp[1];
    i = 0;
    if (blocks > 0) {
    s32 keyMult=mult; s32 keyInc=inc;
    c1 = coef1; c2 = coef2;
    do {
        register s16 scale = *(s16 *)src, scaleR;
        s32 min = -0x8000;
        scale = (s16)(((scale >> 8) & 255) | ((scale << 8) & 0xff00));
        if (scale & 0x8000) return i * 2;
        scale = (s16)(((scale ^ *xor_key) & 0x1fff) + 1);
        *xor_key = *xor_key * keyMult + keyInc;
        *(volatile s16 *)xor_key &= 0x7fff;
        scaleR = *(s16 *)(src + 18);
        scaleR = (s16)(((scaleR >> 8) & 255) | ((scaleR << 8) & 0xff00));
        if (scaleR & 0x8000) return i * 2;
        s32 bits = scaleR ^ *xor_key;
        e = *xor_key * keyMult + keyInc;
        *xor_key = e;
        *(volatile s16 *)xor_key &= 0x7fff;
        src += 2;
        scaleR = (s16)((bits & 0x1fff) + 1);
        for (j = 0; j < 32; j += 2) {
            d = *src; e = src[18]; src++;
            s2 = ((d >> 4) * scale) + ((c1 * s1 + c2 * s2) >> 12);
            s2 += data_02173980;
            if (s2 > 0x7fff || s2 < min) { if (s2 < min) s2 = min; else if (s2 > 0x7fff) s2 = 0x7fff; }
            t2 = ((e >> 4) * scaleR) + ((c1 * t1 + c2 * t2) >> 12);
            t2 += data_02173980;
            if (t2 > 0x7fff || t2 < min) { if (t2 < min) t2 = min; else if (t2 > 0x7fff) t2 = 0x7fff; }
            d = data_02145888[d & 15]; e = data_02145888[e & 15];
            *dst++ = s2; *dstRp++ = t2;
            s1 = d * scale + ((c1 * s2 + c2 * s1) >> 12);
            s1 += data_02173980;
            if (s1 > 0x7fff || s1 < min) { if (s1 < min) s1 = min; else if (s1 > 0x7fff) s1 = 0x7fff; }
            t1 = e * scaleR + ((c1 * t2 + c2 * t1) >> 12);
            t1 += data_02173980;
            if (t1 > 0x7fff || t1 < min) { if (t1 < min) t1 = min; else if (t1 > 0x7fff) t1 = 0x7fff; }
            *dst++ = s1; *dstRp++ = t1;
        }
        src += 18;
    } while (++i < blocks);
    }
    dly[0] = s1; dly[1] = s2; dlyRp[0] = t1; dlyRp[1] = t2;
    return nblk;
}
#pragma pop
/* Decode encrypted stereo ADX blocks, selecting separate channels or a duplicated mono mix. */
s32 func_0212b354(s32 encoded, s32 blockCount, s32 outputLeft, s32 historyLeft, s32 outputRight, s32 historyRight, s16 predictorCoef1, s16 predictorCoef2, s32 scaleKey, s16 keyMultiplier, s16 keyIncrement) {
    if (data_0217397c == 0) {
        return func_0212afc0(encoded, blockCount, outputLeft, historyLeft, outputRight, historyRight, predictorCoef1, predictorCoef2, scaleKey, keyMultiplier, keyIncrement);
    }
    return func_0212abac(encoded, blockCount, outputLeft, historyLeft, outputRight, historyRight, predictorCoef1, predictorCoef2, scaleKey, keyMultiplier, keyIncrement);
}

/* Calculate the two Q12 ADX prediction coefficients from cutoff and sample rate. */
void func_0212b3f8(s32 cutoffFrequency, s32 sampleRate, s16 *coefficient1, s16 *coefficient2) {
    f64 sqrtTwo = func_02020058(2.0);
    f64 cutoffCosine = func_0201dea0(func_0201f800(func_02020888(func_020201f4(ADX_TWO_PI, func_0201f884(cutoffFrequency)), func_0201f884(sampleRate))));
    f32 numeratorBase = func_02020604(func_0201f114(sqrtTwo), func_0201f114(cutoffCosine));
    f32 denominator = func_02020604(func_0201f114(func_02020058(2.0)), 1.0f);
    f32 pole = func_02020888(func_02020604(numeratorBase, func_0201f114(func_02020058(func_0201f800(func_020201f4(func_020203d4(numeratorBase, denominator), func_02020604(numeratorBase, denominator)))))), denominator);
    *coefficient1 = func_0201ff0c(func_020201f4(ADX_PREDICTOR_SCALE, func_020201f4(2.0f, pole)));
    *coefficient2 = func_0201ff0c(func_020201f4(ADX_PREDICTOR_SCALE, func_020201f4(func_02020604(0.0f, pole), pole)));
}

s32 func_0212b550(u8 *stream, s32 byteCount, u16 *markerOffset) {
    /* Find the first aligned 0x0080 halfword and return its byte offset. */
    s32 byteOffset;
    s32 foundOffset = HALFWORD_STREAM_NOT_FOUND;

    for (byteOffset = 0; byteOffset < byteCount - 1; byteOffset += 2) {
        if (*(u16 *)(stream + byteOffset) == HALFWORD_STREAM_MARKER) {
            foundOffset = (byteOffset < HALFWORD_STREAM_NOT_FOUND) ? byteOffset : HALFWORD_STREAM_NOT_FOUND;
            break;
        }
    }
    if (foundOffset != HALFWORD_STREAM_NOT_FOUND) {
        *markerOffset = foundOffset;
        return 0;
    }
    *markerOffset = 0;
    return -1;
}

extern s32 _s32_div_f(s32);
/* Parse the big-endian ADX base header and calculate samples per encoded block. */
s32 func_0212b5ac(u8 *header, s32 headerSize, u16 *headerBytes, s8 *encoding, s8 *sampleBits, s8 *blockBytes, s8 *channels, s32 *sampleRate, s32 *sampleCount, s32 *samplesPerBlock) {
    u16 magic;
    u32 decodedSampleRate;
    u32 decodedSampleCount;

    if (headerSize < ADX_BASE_HEADER_BYTES) {
        return ADX_ERROR_TRUNCATED;
    }
    magic = (header[0] << 8) | header[1];
    if (magic != ADX_HEADER_MAGIC) {
        return ADX_ERROR_FORMAT;
    }
    *headerBytes = (u16)(((header[2] << 8) | header[3]) + ADX_HEADER_PREFIX_BYTES);
    *encoding = *(s8 *)(header + 4);
    *blockBytes = *(s8 *)(header + 5);
    *sampleBits = *(s8 *)(header + 6);
    *channels = *(s8 *)(header + 7);
    decodedSampleRate = ((u32)header[8] << 24) | ((u32)header[9] << 16) | ((u32)header[10] << 8) | header[11];
    *sampleRate = decodedSampleRate;
    decodedSampleCount = ((u32)header[0xc] << 24) | ((u32)header[0xd] << 16) | ((u32)header[0xe] << 8) | header[0xf];
    *sampleCount = decodedSampleCount;
    if (*sampleBits != 0) {
        *samplesPerBlock = ((*blockBytes - ADX_BLOCK_SCALE_BYTES) << 3) / *sampleBits;
    } else {
        *samplesPerBlock = 0;
    }
    return 0;
}

/* Validate the ADX header and read its big-endian high-pass cutoff frequency. */
s32 func_0212b69c(s16 *header, s32 headerBytes, u16 *cutoffFrequency) {
    u16 rawMagic;
    s16 swapped;
    s16 rawDataOffset;
    u16 rawCutoff;

    if (headerBytes < ADX_CUTOFF_HEADER_BYTES) {
        return ADX_ERROR_TRUNCATED;
    }
    rawMagic = (u16)header[0];
    swapped = ((rawMagic >> 8) & 0xff) | ((rawMagic << 8) & 0xff00);
    if ((u16)swapped != ADX_HEADER_MAGIC) {
        return ADX_ERROR_FORMAT;
    }
    rawDataOffset = header[1];
    swapped = ((rawDataOffset >> 8) & 0xff) | ((rawDataOffset << 8) & 0xff00);
    if (swapped < ADX_CUTOFF_MIN_DATA_OFFSET) {
        return ADX_ERROR_TRUNCATED;
    }
    rawCutoff = (u16)header[ADX_CUTOFF_HALFWORD_INDEX];
    *cutoffFrequency = ((rawCutoff >> 8) & 0xff) | ((rawCutoff << 8) & 0xff00);
    return 0;
}

/* Validate the ADX header prefix and extract its version and revision bytes. */
s32 func_0212b72c(u8 *header, s32 headerBytes, u8 *version, u8 *revision) {
    u16 rawMagic;
    s16 swapped;
    s16 rawDataOffset;
    s32 result;

    if (headerBytes < ADX_VERSION_HEADER_BYTES) {
        return ADX_ERROR_TRUNCATED;
    }
    rawMagic = *(u16 *)header;
    swapped = ((rawMagic >> 8) & 0xff) | ((rawMagic << 8) & 0xff00);
    if ((u16)swapped != ADX_HEADER_MAGIC) {
        return ADX_ERROR_FORMAT;
    }
    rawDataOffset = *(s16 *)(header + 2);
    swapped = ((rawDataOffset >> 8) & 0xff) | ((rawDataOffset << 8) & 0xff00);
    if (swapped < ADX_VERSION_MIN_DATA_OFFSET) {
        result = ADX_ERROR_TRUNCATED;
    } else {
        *version = header[ADX_HEADER_VERSION_OFFSET];
        *revision = header[ADX_HEADER_REVISION_OFFSET];
        result = 0;
    }
    return result;
}

/* Read each channel's initial predictor history, or zero it for older ADX versions. */
s32 func_0212b7ac(u8 *header, s32 headerBytes, u16 *recentSamples, u16 *olderSamples) {
    u8 version, revision;
    u16 rawValue;
    s16 swapped, rawDataOffset;
    if (func_0212b72c(header, headerBytes, &version, &revision) != 0) return ADX_ERROR_TRUNCATED;
    if (version >= ADX_HEADER_VERSION_4) {
        if (headerBytes < ADX_HISTORY_HEADER_BYTES) return ADX_ERROR_TRUNCATED;
        rawValue = *(u16 *)header;
        swapped = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
        if ((u16)swapped != ADX_HEADER_MAGIC) return ADX_ERROR_FORMAT;
        rawDataOffset = *(s16 *)(header + 2);
        swapped = ((rawDataOffset >> 8) & 255) | ((rawDataOffset << 8) & 0xff00);
        if (swapped < ADX_HISTORY_MIN_DATA_OFFSET) return ADX_ERROR_TRUNCATED;
        rawValue = *(u16 *)(header + ADX_HISTORY_RECENT_LEFT);
        recentSamples[0] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
        rawValue = *(u16 *)(header + ADX_HISTORY_OLDER_LEFT);
        olderSamples[0] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
        rawValue = *(u16 *)(header + ADX_HISTORY_RECENT_RIGHT);
        recentSamples[1] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
        rawValue = *(u16 *)(header + ADX_HISTORY_OLDER_RIGHT);
        olderSamples[1] = ((rawValue >> 8) & 255) | ((rawValue << 8) & 0xff00);
    } else {
        recentSamples[0] = olderSamples[0] = recentSamples[1] = olderSamples[1] = 0;
    }
    return 0;
}

