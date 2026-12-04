/* 12 functions from 0x021312A4 to 0x02132204 (main), found by ds-decomp. */
#include "common.h"
#include "audio_synthesis.h"

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_021312a4(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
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
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Window a wrapped synthesis-buffer phase into 32 saturated PCM16 samples. */
void func_021313ec(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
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
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Window this wrapped synthesis-buffer phase into 32 saturated PCM16 samples. */
void func_02131534(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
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
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Apply the wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_0213167c(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    s32 maximumSample = AUDIO_PCM16_MAX;
    s32 minimumSample = AUDIO_PCM16_MIN;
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
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Window this wrapped synthesis-buffer phase into 32 saturated PCM16 samples. */
void func_021317c4(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[352];
        windowSum += *windowCoefficients++ * sampleBase[384];
        windowSum += *windowCoefficients++ * sampleBase[480];
        windowSum += *windowCoefficients++ * sampleBase[512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Window this wrapped synthesis-buffer phase into 32 saturated PCM16 samples. */
void func_0213190c(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[352];
        windowSum += *windowCoefficients++ * sampleBase[384];
        windowSum += *windowCoefficients++ * sampleBase[480];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) {
            *pcmOutput++ = maximumSample;
        } else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) {
            *pcmOutput++ = minimumSample;
        } else {
            *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
        }
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02131a54(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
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
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02131b9c(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[352];
        windowSum += *windowCoefficients++ * sampleBase[-640];
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) {
            *pcmOutput++ = maximumSample;
        } else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) {
            *pcmOutput++ = minimumSample;
        } else {
            *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
        }
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02131ce4(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[256];
        windowSum += *windowCoefficients++ * sampleBase[-672];
        windowSum += *windowCoefficients++ * sampleBase[-640];
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02131e2c(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[224];
        windowSum += *windowCoefficients++ * sampleBase[-768];
        windowSum += *windowCoefficients++ * sampleBase[-672];
        windowSum += *windowCoefficients++ * sampleBase[-640];
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_02131f74(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    s32 maximumSample = AUDIO_PCM16_MAX;
    s32 minimumSample = AUDIO_PCM16_MIN;
    s32 samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    do {
        s16 *sampleBase = samples;
        s32 windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[128];
        windowSum += *windowCoefficients++ * sampleBase[-800];
        windowSum += *windowCoefficients++ * sampleBase[-768];
        windowSum += *windowCoefficients++ * sampleBase[-672];
        windowSum += *windowCoefficients++ * sampleBase[-640];
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) {
            *pcmOutput++ = maximumSample;
        } else if (windowSum < (s32)AUDIO_SYNTHESIS_MIN_SUM) {
            *pcmOutput++ = minimumSample;
        } else {
            *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
        }
    } while (--samplesRemaining > 0);
}

/* Apply a wrapped synthesis window to produce 32 saturated PCM16 samples. */
void func_021320bc(s16 *samples, s16 *windowCoefficients, s16 *pcmOutput) {
    int samplesRemaining = AUDIO_SYNTHESIS_SAMPLES;
    int windowSum;
    s16 *sampleBase;
    int minimumSample = AUDIO_PCM16_MIN, maximumSample = AUDIO_PCM16_MAX;
    do {
        sampleBase = samples;
        windowSum = 0;
        windowSum += *windowCoefficients++ * *samples++;
        windowSum += *windowCoefficients++ * sampleBase[96];
        windowSum += *windowCoefficients++ * sampleBase[-896];
        windowSum += *windowCoefficients++ * sampleBase[-800];
        windowSum += *windowCoefficients++ * sampleBase[-768];
        windowSum += *windowCoefficients++ * sampleBase[-672];
        windowSum += *windowCoefficients++ * sampleBase[-640];
        windowSum += *windowCoefficients++ * sampleBase[-544];
        windowSum += *windowCoefficients++ * sampleBase[-512];
        windowSum += *windowCoefficients++ * sampleBase[-416];
        windowSum += *windowCoefficients++ * sampleBase[-384];
        windowSum += *windowCoefficients++ * sampleBase[-288];
        windowSum += *windowCoefficients++ * sampleBase[-256];
        windowSum += *windowCoefficients++ * sampleBase[-160];
        windowSum += *windowCoefficients++ * sampleBase[-128];
        windowSum += *windowCoefficients++ * sampleBase[-32];
        if (windowSum > AUDIO_SYNTHESIS_MAX_SUM) *pcmOutput++ = maximumSample;
        else if (windowSum < AUDIO_SYNTHESIS_MIN_SUM) *pcmOutput++ = minimumSample;
        else *pcmOutput++ = windowSum >> AUDIO_SYNTHESIS_SHIFT;
    } while (--samplesRemaining > 0);
}

