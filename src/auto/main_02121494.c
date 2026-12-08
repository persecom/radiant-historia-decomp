/* 6 functions from 0x02121494 to 0x021221E4 (main), found by ds-decomp. */
#include "common.h"
typedef struct { s32 _00,_01,_02,_10,_11,_12,_20,_21,_22; } Mtx33_02121;
extern void func_02002274(void *,void *);
typedef struct { s16 x,y; } Pair16_02121;
typedef struct { s32 x,y; } Pair32_02121;

extern u8 *data_02170460;
void func_02121938(s32 *, s32, u32 *, u8 *);
void func_021217e8(s32 *, s32, u32 *, u8 *);
void func_021211f0(void *);
void func_021221e4(void *, u32, void *, void *);
void func_02121de0(void *, u32, void *, void *);
s32 func_0212251c(void *, void *, void *, u32);
void func_02121314(void *);
void func_02121c60(s32 *, s32, u32 *, u8 *);
void func_02121a8c(s32 *, s32, u32 *, u8 *);
void func_02121284(void *);
/* Sample a joint's translation, rotation and scale tracks at a fixed-point frame. */
void func_02121494(u8 *animation, u32 nodeIndex, u32 frameFx12, u8 *result) {
    struct JointAnimationHeader {
        u8 unk_00[0x14];
        u16 nodeOffsets[1];
    };
    struct RotationMatrix33 {
        s32 _00, _01, _02;
        s32 _10, _11, _12;
        s32 _20, _21, _22;
    };
    struct {
        s32 s[3];
        s32 inverse[3];
    } scale;
    s32 scaleX[2];
    s32 scaleY[2];
    s32 scaleZ[2];
    u16 nodeOffset = ((struct JointAnimationHeader *)animation)->nodeOffsets[nodeIndex];
    u8 *nodeTrack = animation + nodeOffset;
    u32 flags = *(u32 *)nodeTrack;

    if (flags & 1) {
        *(u32 *)result = JOINT_SCALE_ONE | JOINT_ROTATION_IDENTITY | JOINT_TRANSLATION_ZERO;
    } else {
        u8 *trackData = nodeTrack + 4;
        s32 interpolate;
        if ((frameFx12 & 0xfff) && (*(u32 *)(animation + 8) & 1)) {
            interpolate = 1;
        } else {
            interpolate = 0;
        }
        *(u32 *)result = 0;

        if (!(flags & 6)) {
            if (!(flags & 8)) {
                if (interpolate) {
                    func_02121938((s32 *)(result + 0x4c), frameFx12, (u32 *)trackData, animation);
                } else {
                    func_021217e8((s32 *)(result + 0x4c), frameFx12, (u32 *)trackData, animation);
                }
                trackData += 8;
            } else {
                *(u32 *)(result + 0x4c) = *(u32 *)trackData;
                trackData += 4;
            }
            if (!(flags & 0x10)) {
                if (interpolate) {
                    func_02121938((s32 *)(result + 0x50), frameFx12, (u32 *)trackData, animation);
                } else {
                    func_021217e8((s32 *)(result + 0x50), frameFx12, (u32 *)trackData, animation);
                }
                trackData += 8;
            } else {
                *(u32 *)(result + 0x50) = *(u32 *)trackData;
                trackData += 4;
            }
            if (!(flags & 0x20)) {
                if (interpolate) {
                    func_02121938((s32 *)(result + 0x54), frameFx12, (u32 *)trackData, animation);
                } else {
                    func_021217e8((s32 *)(result + 0x54), frameFx12, (u32 *)trackData, animation);
                }
                trackData += 8;
            } else {
                *(u32 *)(result + 0x54) = *(u32 *)trackData;
                trackData += 4;
            }
        } else if (flags & 2) {
            *(u32 *)result |= JOINT_TRANSLATION_ZERO;
        } else {
            func_021211f0(result);
        }

        if (!(flags & 0xc0)) {
            if (!(flags & 0x100)) {
                if (interpolate) {
                    func_021221e4(result + 0x28, frameFx12, trackData, animation);
                } else {
                    func_02121de0(result + 0x28, frameFx12, trackData, animation);
                }
                trackData += 8;
            } else {
                if (func_0212251c(result + 0x28, animation + *(u32 *)(animation + 0xc), animation + *(u32 *)(animation + 0x10), *(u32 *)trackData)) {
                    struct RotationMatrix33 *rotation = (struct RotationMatrix33 *)(result + 0x28);
                    s32 _12 = rotation->_12;
                    s32 _00 = rotation->_00;
                    s32 _10 = rotation->_10;
                    s32 _02 = rotation->_02;
                    s32 _01 = rotation->_01;
                    s32 _11 = rotation->_11;
                    rotation->_20 = (_01 * _12 - _02 * _11) >> 12;
                    rotation->_21 = (_02 * _10 - _00 * _12) >> 12;
                    rotation->_22 = (_00 * _11 - _01 * _10) >> 12;
                }
                trackData += 4;
            }
        } else if (flags & 0x40) {
            *(u32 *)result |= JOINT_ROTATION_IDENTITY;
        } else {
            func_02121314(result);
        }

        if (!(flags & 0x600)) {
            {
                s32 inverseX, valueX;
                if (!(flags & 0x800)) {
                    if (interpolate) {
                        func_02121c60(scaleX, frameFx12, (u32 *)trackData, animation);
                    } else {
                        func_02121a8c(scaleX, frameFx12, (u32 *)trackData, animation);
                    }
                    valueX = scaleX[0];
                    inverseX = scaleX[1];
                } else {
                    valueX = *(s32 *)(trackData + 0);
                    inverseX = *(s32 *)(trackData + 4);
                }
                scale.s[0] = valueX;
                scale.inverse[0] = inverseX;
            }
            {
                s32 inverseY, valueY;
                if (!(flags & 0x1000)) {
                    if (interpolate) {
                        func_02121c60(scaleY, frameFx12, (u32 *)(trackData + 8), animation);
                    } else {
                        func_02121a8c(scaleY, frameFx12, (u32 *)(trackData + 8), animation);
                    }
                    valueY = scaleY[0];
                    inverseY = scaleY[1];
                } else {
                    valueY = *(s32 *)(trackData + 8);
                    inverseY = *(s32 *)(trackData + 12);
                }
                scale.s[1] = valueY;
                scale.inverse[1] = inverseY;
            }
            {
                s32 inverseZ, valueZ;
                if (!(flags & 0x2000)) {
                    if (interpolate) {
                        func_02121c60(scaleZ, frameFx12, (u32 *)(trackData + 16), animation);
                    } else {
                        func_02121a8c(scaleZ, frameFx12, (u32 *)(trackData + 16), animation);
                    }
                    valueZ = scaleZ[0];
                    inverseZ = scaleZ[1];
                store_z:
                    scale.s[2] = valueZ;
                    scale.inverse[2] = inverseZ;
                } else {
                    valueZ = *(s32 *)(trackData + 16);
                    inverseZ = *(s32 *)(trackData + 20);
                    goto store_z;
                }
            }
        } else if (flags & 0x200) {
            *(u32 *)result |= JOINT_SCALE_ONE;
        } else {
            func_02121284(result);
            return;
        }
    }

    ((void (*)(void *, void *, u32, s32))(*(void **)(data_02170460 + 0xe8)))(result, &scale, *(u32 *)data_02170460, (*(u32 *)result & 1) ? 4 : 0);
}

/* Sample one translation component at an integer frame, interpolating sparse keys. */
void func_021217e8(s32 *out, s32 frameFx12, u32 *track, u8 *animation) {
 s32 sampleIndex = frameFx12 >> 12;
 u8 *samples = animation + track[JOINT_TRACK_DATA_OFFSET_WORD];
 u32 flags = track[JOINT_TRACK_FLAGS_WORD];
 u32 lastSampledFrame, frameRemainder; s32 weightedSampleIndex;
 if (!(flags & ANIMATION_TRACK_STEP_MASK)) goto direct;
 {
  lastSampledFrame = (flags & ANIMATION_TRACK_LAST_FRAME_MASK) >> 16;
  if (flags & ANIMATION_TRACK_STEP_2) {
   if (sampleIndex & 1) {
    if ((u32)sampleIndex > lastSampledFrame) {sampleIndex = (lastSampledFrame >> 1) + 1; goto direct;}
    sampleIndex = (u32)sampleIndex >> 1; goto half;
   }
   sampleIndex = (u32)sampleIndex >> 1; goto direct;
  }
  frameRemainder = sampleIndex & 3;
  if (frameRemainder) {
   if ((u32)sampleIndex > lastSampledFrame) {sampleIndex = (lastSampledFrame >> 2) + frameRemainder; goto direct;}
   if (sampleIndex & 1) {
    if (sampleIndex & 2) {sampleIndex = (u32)sampleIndex >> 2; weightedSampleIndex = sampleIndex + 1;}
    else {weightedSampleIndex = (u32)sampleIndex >> 2; sampleIndex = weightedSampleIndex + 1;}
    if (flags & ANIMATION_TRACK_S16_SAMPLES) { s32 weightedValue=((s16 *)samples)[weightedSampleIndex]*3; s32 value=((s16 *)samples)[sampleIndex]; *out=(weightedValue+value)>>2; }
    else { s64 weightedValue=(s64)((s32 *)samples)[weightedSampleIndex]*3; s64 value=((s32 *)samples)[sampleIndex]; *out=(weightedValue+value)>>2; }
    return;
   }
   sampleIndex = (u32)sampleIndex >> 2; goto half;
  }
  sampleIndex = (u32)sampleIndex >> 2; goto direct;
 }
 goto direct;
half:
 { s32 value;
 if (flags & ANIMATION_TRACK_S16_SAMPLES) value = (((s16 *)samples)[sampleIndex] + ((s16 *)samples + sampleIndex)[1]) >> 1;
 else value = (((s32 *)samples)[sampleIndex] >> 1) + (((s32 *)samples + sampleIndex)[1] >> 1);
 *out=value;
 }
 return;
direct:
 if (flags & ANIMATION_TRACK_S16_SAMPLES) { *out = ((s16 *)samples)[sampleIndex]; }
 else { *out = ((s32 *)samples)[sampleIndex]; }
 return;
}

/* Interpolate one translation component, including the final frame's optional loop seam. */
void func_02121938(s32 *out, s32 frameFx12, u32 *track, u8 *animation) {
    u8 *samples = animation + track[1];
    u32 keyIndex = frameFx12 >> 12;
    u32 flags = track[0];
    u32 lastSampledFrame;
    s32 interval, intervalShift, fraction, value, nextValue;
    if (*(u16 *)(animation + 4) - 1 == (frameFx12 >> 12)) {
        if (flags & ANIMATION_TRACK_STEP_MASK) {
            if (flags & ANIMATION_TRACK_STEP_2) keyIndex = (keyIndex & 1) + (keyIndex >> 1);
            else keyIndex = (keyIndex & 3) + (keyIndex >> 2);
        }
        if (*(u32 *)(animation + 8) & ANIMATION_LOOP_INTERPOLATION) {
            fraction = frameFx12 & 0xfff;
            if (flags & ANIMATION_TRACK_S16_SAMPLES) { value = ((s16 *)samples)[keyIndex]; nextValue = ((s16 *)samples)[0]; }
            else { value = ((s32 *)samples)[keyIndex]; nextValue = ((s32 *)samples)[0]; }
            *out = value + ((fraction * (nextValue - value)) >> 12);
        } else {
            if (flags & ANIMATION_TRACK_S16_SAMPLES) value = ((s16 *)samples)[keyIndex];
            else value = ((s32 *)samples)[keyIndex];
            *out = value;
        }
        return;
    }
    if (flags & ANIMATION_TRACK_STEP_MASK) {
        lastSampledFrame = (flags & ANIMATION_TRACK_LAST_FRAME_MASK) >> 16;
        if (flags & ANIMATION_TRACK_STEP_2) {
            if (keyIndex >= lastSampledFrame) { keyIndex = lastSampledFrame >> 1; goto fullRate; }
            keyIndex >>= 1; frameFx12 &= 0x1fff; interval = 2; intervalShift = 1; goto interpolate;
        } else {
            if (keyIndex >= lastSampledFrame) { keyIndex = (keyIndex & 3) + (keyIndex >> 2); goto fullRate; }
            keyIndex >>= 2; frameFx12 &= 0x3fff; interval = 4; intervalShift = 2; goto interpolate;
        }
    }
fullRate:
    frameFx12 &= 0xfff; interval = 1; intervalShift = 0;
interpolate:
    if (flags & ANIMATION_TRACK_S16_SAMPLES) { value = ((s16 *)samples)[keyIndex]; s16 *key = (s16 *)samples + keyIndex; nextValue = key[1]; }
    else { s32 *key = (s32 *)samples + keyIndex; value = *key++; nextValue = *key; }
    *out = (value * interval + ((frameFx12 * (nextValue - value)) >> 12)) >> intervalShift;
}

#pragma push
#pragma optimization_level 3
void func_02121a8c(s32 *out, s32 pos, u32 *desc, u8 *data)
{
  u32 offset = ((volatile u32 *) desc)[1];
  u32 flags = desc[0];
  int new_var2;
  u32 index = pos >> 12;
  u8 *p = data + offset;
  u32 end;
  u8 *new_var = p;
  u32 rem;
  u32 a;
  u32 b;
  b = flags;
  new_var2 = 1;
  if (!(b & 0xc0000000))
  {
    goto direct;
  }
  end = (b & 0x1fff0000) >> 16;
  if (b & 0x40000000)
  {
    if (index & new_var2)
    {
      if (index > end)
      {
        index = (end >> 1) + 1;
        goto direct;
      }
      a = index >> new_var2;
      goto half;
    }
    index >>= 1;
    goto direct;
  }
  rem = index & 3;
  if (rem)
  {
    if (index > end)
    {
      index = rem + (end >> 2);
      goto direct;
    }
    if (index & 1)
    {
      if (index & 2)
      {
        a = index >> 2;
        b = a + 1;
      }
      else
      {
        b = index >> 2;
        a = b + new_var2;
      }
      new_var = p;
      if (flags & 0x20000000)
      {
        Pair16_02121 *q = (Pair16_02121 *) new_var;
        s32 bx = ((volatile Pair16_02121 *) q)[b].x;
        s32 ax;
        s32 by = q[b].y;
        s32 ay = q[a].y;
        s32 x = ((volatile Pair16_02121 *) q)[a].x + (bx * 3);
        s32 y = ay + (by * 3);
        out[0] = x >> 2;
        ay = y >> 2;
        out[new_var2] = ay;
        return;
      }
      else
      {
        Pair32_02121 *q = (Pair32_02121 *) new_var;
        Pair32_02121 *pb = q + b;
        Pair32_02121 *pa = q + a;
        s32 bx = pb->x;
        s32 by = pb->y;
        s64 x = (((s64) bx) * 3) + pa->x;
        s64 y = (((s64) by) * 3) + pa->y;
        if (pb->y != 0)
        {
          ((volatile s32 *) out)[new_var2] = y >> 2;
          out[0] = x >> 2;
        }
        else
        {
          ((volatile s32 *) out)[new_var2] = y >> 2;
          out[0] = x >> 2;
        }
      }
      return;
    }
    a = index >> 2;
    goto half;
  }
  flags = b;
  index >>= 2;
  direct:
  {
    s32 x;
    s32 y;
    if (flags & 0x20000000)
    {
      Pair16_02121 *q = ((Pair16_02121 *) new_var) + index;
      x = q->x;
      y = q->y;
    }
    else
    {
      Pair32_02121 *q = ((Pair32_02121 *) new_var) + index;
      x = q->x;
      y = q->y;
    }
    out[0] = x;
    out[new_var2] = y;
  }

  return;
  half:
  if (flags & 0x20000000)
  {
    Pair16_02121 *q = ((Pair16_02121 *) p) + a;
    s32 x = (0, (((Pair16_02121 *) p) + a)[0].x + (((Pair16_02121 *) p) + a)[1].x);
    s32 y = (((Pair16_02121 *) p) + a)[0].y + (((Pair16_02121 *) p) + a)[new_var2].y;
    out[0] = x >> new_var2;
    out[new_var2] = y >> 1;
  }
  else
  {
    Pair32_02121 *q = ((Pair32_02121 *) new_var) + a;
    s32 x = q[0, 0].x + q[new_var2].x;
    s32 y = q[0].y + q[new_var2].y;
    q = ((Pair32_02121 *) new_var) + a;
    out[0] = x >> 1;
    out[new_var2] = y >> 1;
  }

}
#pragma pop
/* Interpolate a joint scale and its inverse, including sparse keys and loop wraparound. */
void func_02121c60(s32 *result, s32 frameFx12, u32 *track, u8 *animation) {
    u8 *keys = animation + track[1];
    s32 keyIndex = frameFx12 >> 12;
    u32 flags = track[0];
    s32 nextIndex, frameStep, stepShift;
    s32 scale0, inverse0, scale1, inverse1;
    u32 lastFrame;
    if (*(u16 *)(animation + 4) - 1 == keyIndex) {
        if (flags & ANIMATION_TRACK_STEP_MASK) {
            if (flags & ANIMATION_TRACK_STEP_2) keyIndex = (keyIndex & 1) + ((u32)keyIndex >> 1);
            else keyIndex = (keyIndex & 3) + ((u32)keyIndex >> 2);
        }
        if (*(u32 *)(animation + 8) & 2) { nextIndex = 0; goto single; }
        {
            s32 scale, inverse;
            if (flags & 0x20000000) {
                inverse = ((s16 (*)[2])keys)[keyIndex][1]; scale = ((s16 (*)[2])keys)[keyIndex][0];
            } else { scale = ((s32 (*)[2])keys)[keyIndex][0]; inverse = ((s32 (*)[2])keys)[keyIndex][1]; }
            result[0] = scale; result[1] = inverse; return;
        }
    }
    if (flags & ANIMATION_TRACK_STEP_MASK) {
        lastFrame = (flags & ANIMATION_TRACK_LAST_FRAME_MASK) >> 16;
        if (flags & ANIMATION_TRACK_STEP_2) {
            if ((u32)keyIndex >= lastFrame) { keyIndex = lastFrame >> 1; nextIndex = keyIndex + 1; goto single; }
            keyIndex = (u32)keyIndex >> 1; nextIndex = keyIndex + 1; frameFx12 &= 0x1fff; frameStep = 2; stepShift = 1; goto interpolate;
        }
        if ((u32)keyIndex >= lastFrame) { keyIndex = (keyIndex & 3) + ((u32)keyIndex >> 2); nextIndex = keyIndex + 1; goto single; }
        keyIndex = (u32)keyIndex >> 2; nextIndex = keyIndex + 1; frameFx12 &= 0x3fff; frameStep = 4; stepShift = 2; goto interpolate;
    }
    nextIndex = keyIndex + 1;
single:
    frameFx12 &= 0xfff; frameStep = 1; stepShift = 0;
interpolate:
    if (flags & 0x20000000) {
        scale0 = ((s16 (*)[2])keys)[keyIndex][0]; inverse0 = ((s16 (*)[2])keys)[keyIndex][1];
        scale1 = ((s16 (*)[2])keys)[nextIndex][0]; inverse1 = ((s16 (*)[2])keys)[nextIndex][1];
    } else {
        scale0 = ((s32 (*)[2])keys)[keyIndex][0]; inverse0 = ((s32 (*)[2])keys)[keyIndex][1];
        scale1 = ((s32 (*)[2])keys)[nextIndex][0]; inverse1 = ((s32 (*)[2])keys)[nextIndex][1];
    }
    result[0] = (scale0 * frameStep + ((frameFx12 * (scale1 - scale0)) >> 12)) >> stepShift;
    result[1] = (inverse0 * frameStep + ((frameFx12 * (inverse1 - inverse0)) >> 12)) >> stepShift;
}

/* Sample a compressed rotation track, blending skipped frames and rebuilding the third row when needed. */
void func_02121de0(void *rotationOut, u32 frameFx12, void *trackArg, void *animationArg){
    s32 *rotation=rotationOut;
    AnimationRotationTrack *track=trackArg;
    u8 *animation=animationArg;
    u32 flags=track->flags,keyIndicesOffset=track->keyIndicesOffset;
    s32 keyIndex=(s32)frameFx12>>12;
    u32 packedTableOffset,pivotTableOffset;
    u16 *keyIndices=(u16 *)(animation+keyIndicesOffset);
    pivotTableOffset=*(u32 *)(animation+12);
    packedTableOffset=*(u32 *)(animation+16);
    u32 lastSampledFrame,frameRemainder,otherKeyIndex;
    if(!(flags&ANIMATION_TRACK_STEP_MASK))goto decodeDirect;
    lastSampledFrame=(flags&ANIMATION_TRACK_LAST_FRAME_MASK)>>16;
    if(flags&ANIMATION_TRACK_STEP_2){
        if(keyIndex&1){
            if((u32)keyIndex>lastSampledFrame){
                keyIndex=(lastSampledFrame>>1)+1;
                goto decodeDirect;
            }
            otherKeyIndex=(u32)keyIndex>>1;
            goto blendHalf;
        }
        keyIndex=(u32)keyIndex>>1;
        goto decodeDirect;
    }
    frameRemainder=keyIndex&3;
    if(frameRemainder){
        if((u32)keyIndex>lastSampledFrame){
            keyIndex=(lastSampledFrame>>2)+frameRemainder;
            goto decodeDirect;
        }
        if(keyIndex&1){
            s32 otherRotation[9];
            u32 needsCrossProduct=0;
            if(keyIndex&2){
                otherKeyIndex=(u32)keyIndex>>2;
                keyIndex=otherKeyIndex+1;
            }
            else{
                keyIndex=(u32)keyIndex>>2;
                otherKeyIndex=keyIndex+1;
            }
            needsCrossProduct|=func_0212251c(rotation,animation+pivotTableOffset,animation+packedTableOffset,keyIndices[keyIndex]);
            needsCrossProduct|=func_0212251c(otherRotation,animation+pivotTableOffset,animation+packedTableOffset,keyIndices[otherKeyIndex]);
            rotation[0]=otherRotation[0]+rotation[0]*3;
            rotation[1]=otherRotation[1]+rotation[1]*3;
            rotation[2]=otherRotation[2]+rotation[2]*3;
            rotation[3]=otherRotation[3]+rotation[3]*3;
            rotation[4]=otherRotation[4]+rotation[4]*3;
            rotation[5]=otherRotation[5]+rotation[5]*3;
            func_02002274(rotation,rotation);
            func_02002274(rotation+3,rotation+3);
            if(!needsCrossProduct){
                rotation[6]=otherRotation[6]+rotation[6]*3;
                rotation[7]=otherRotation[7]+rotation[7]*3;
                rotation[8]=otherRotation[8]+rotation[8]*3;
                func_02002274(rotation+6,rotation+6);
            }
            else {
                Mtx33_02121 *matrix=(Mtx33_02121 *)rotation;
                s32 _12=matrix->_12,_00=matrix->_00,_10=matrix->_10,_02=matrix->_02,_01=matrix->_01,_11=matrix->_11;
                matrix->_20=(_01*_12-_02*_11)>>12;
                matrix->_21=(_02*_10-_00*_12)>>12;
                matrix->_22=(_00*_11-_01*_10)>>12;
            }
            return;
        }
        otherKeyIndex=(u32)keyIndex>>2;
        goto blendHalf;
    }
    keyIndex=(u32)keyIndex>>2;
    goto decodeDirect;
    blendHalf:{
        s32 otherRotation[9];
        u32 needsCrossProduct=0;
        needsCrossProduct|=func_0212251c(rotation,animation+pivotTableOffset,animation+packedTableOffset,keyIndices[otherKeyIndex]);
        needsCrossProduct|=func_0212251c(otherRotation,animation+pivotTableOffset,animation+packedTableOffset,(keyIndices+otherKeyIndex)[1]);
        rotation[0]=rotation[0]+otherRotation[0];
        rotation[1]=rotation[1]+otherRotation[1];
        rotation[2]=rotation[2]+otherRotation[2];
        rotation[3]=rotation[3]+otherRotation[3];
        rotation[4]=rotation[4]+otherRotation[4];
        rotation[5]=rotation[5]+otherRotation[5];
        func_02002274(rotation,rotation);
        func_02002274(rotation+3,rotation+3);
        if(!needsCrossProduct){
            rotation[6]=rotation[6]+otherRotation[6];
            rotation[7]=rotation[7]+otherRotation[7];
            rotation[8]=rotation[8]+otherRotation[8];
            func_02002274(rotation+6,rotation+6);
        }
        else {
            Mtx33_02121 *matrix=(Mtx33_02121 *)rotation;
            s32 _12=matrix->_12,_00=matrix->_00,_10=matrix->_10,_02=matrix->_02,_01=matrix->_01,_11=matrix->_11;
            matrix->_20=(_01*_12-_02*_11)>>12;
            matrix->_21=(_02*_10-_00*_12)>>12;
            matrix->_22=(_00*_11-_01*_10)>>12;
        }
        return;
    }
    decodeDirect:
    if(func_0212251c(rotation,animation+pivotTableOffset,animation+packedTableOffset,keyIndices[keyIndex])){
        Mtx33_02121 *matrix=(Mtx33_02121 *)rotation;
        s32 _12=matrix->_12,_00=matrix->_00,_10=matrix->_10,_02=matrix->_02,_01=matrix->_01,_11=matrix->_11;
        matrix->_20=(_01*_12-_02*_11)>>12;
        matrix->_21=(_02*_10-_00*_12)>>12;
        matrix->_22=(_00*_11-_01*_10)>>12;
    }
    else func_02002274(rotation+6,rotation+6);
}

