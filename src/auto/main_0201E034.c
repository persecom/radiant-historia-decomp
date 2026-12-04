/* 11 functions from 0x0201E034 to 0x0201EDB0 (main), found by ds-decomp. */
#include "common.h"

extern void func_02019c4c(void);
extern u64 _dmul(u64, u64);

typedef union {
    u64 d;
    struct { u32 lo, hi; } w;
} DoubleBits;
/* Round toward negative infinity, retaining signed zero and IEEE-754 exception behavior. */
double func_0201e034(double x) {
    s32 highWord = ((s32 *)&x)[1];
    s32 exponent = ((highWord>>DOUBLE_EXPONENT_SHIFT)&DBL_EXPONENT_SPECIAL)-DOUBLE_EXPONENT_BIAS;
    u32 lowWord = ((u32 *)&x)[0];
    s32 fractionMask;
    u32 oldLowWord;
    if (exponent < 20) {
        if (exponent < 0) {
            if (1.0e300+x > 0.0) {
                if (highWord >= 0) { lowWord=0; highWord=0; }
                else if (((highWord&DOUBLE_HIGH_ABS_MASK)|lowWord)!=0) {
                    lowWord=0; highWord=0xbff00000;
                }
            }
        } else {
            fractionMask=DOUBLE_HIGH_FRACTION_MASK;
            if (((highWord&(fractionMask>>exponent))|lowWord)==0) return x;
            if (1.0e300+x > 0.0) {
                if (highWord < 0) highWord += DOUBLE_HIGH_MIN_NORMAL>>exponent;
                highWord &= ~(fractionMask>>exponent); lowWord=0;
            }
        }
    } else if (exponent > 51) {
        if (exponent==1024) return x+x;
        return x;
    } else {
        u32 lowWordMask=0xffffffff;
        s32 fractionShift=exponent-20;
        oldLowWord=lowWord;
        if (!(lowWord&(lowWordMask>>fractionShift))) return x;
        if (1.0e300+x > 0.0) {
            if (highWord < 0) {
                if (exponent==20) highWord++;
                else {
                    lowWord += 1U<<(52-exponent);
                    if (lowWord < oldLowWord) highWord++;
                }
            }
            lowWord &= ~(lowWordMask>>fractionShift);
        }
    }
    ((s32 *)&x)[1]=highWord; ((u32 *)&x)[0]=lowWord;
    return x;
}

double func_0201e1f8(double value, s32 *exponent) {
    s32 highWord = ((s32 *)&value)[1];
    s32 lowWord = ((s32 *)&value)[0];
    s32 magnitudeHigh = highWord & DOUBLE_HIGH_ABS_MASK;
    s32 subnormalExponent = 0;
    /* Split value into a signed fraction in [0.5, 1) and a power-of-two exponent. */
    *exponent = subnormalExponent;
    if (magnitudeHigh >= DOUBLE_HIGH_INFINITY || (magnitudeHigh | lowWord) == 0) return value;
    if (magnitudeHigh < DOUBLE_HIGH_MIN_NORMAL) {
        value *= 18014398509481984.0;
        subnormalExponent -= DOUBLE_SUBNORMAL_SCALE_SHIFT;
        *exponent = subnormalExponent;
        highWord = ((s32 *)&value)[1];
        magnitudeHigh = highWord & DOUBLE_HIGH_ABS_MASK;
    }
    *exponent += (magnitudeHigh >> DOUBLE_EXPONENT_SHIFT) - DOUBLE_FREXP_EXPONENT_BIAS;
    ((u32 *)&value)[1] = (highWord & DOUBLE_HIGH_SIGN_FRACTION_MASK) | DOUBLE_HIGH_HALF;
    return value;
}

extern int func_020136ec(double);
extern double dbl_copysign(double, double);
double func_0201e2b8(double x, int scaleExponent) {
    /* Scale x by 2^scaleExponent, preserving signed zero and handling subnormal and overflow results. */
    int biasedExponent, highWord, lowWord;
    if (func_020136ec(x) <= DBL_CLASS_INFINITY || x == 0.0) {
        return x;
    }
    highWord = ((int *)&x)[1];
    lowWord = ((int *)&x)[0];
    biasedExponent = (highWord & DBL_HIGH_EXPONENT_MASK) >> DBL_EXPONENT_SHIFT;
    if (biasedExponent == 0) {
        if ((lowWord | (highWord & DBL_HIGH_MAGNITUDE_MASK)) == 0) return x;
        x *= 1.80143985094819840000e+16;
        highWord = ((int *)&x)[1];
        biasedExponent = ((highWord & DBL_HIGH_EXPONENT_MASK) >> DBL_EXPONENT_SHIFT) - DBL_SUBNORMAL_SCALE;
        if (scaleExponent < -DBL_SCALE_EXTREME) return 1.0e-300 * x;
    }
    if (biasedExponent == DBL_EXPONENT_SPECIAL) return x + x;
    biasedExponent = biasedExponent + scaleExponent;
    if (biasedExponent > DBL_EXPONENT_MAX_FINITE) return 1.0e300 * dbl_copysign(1.0e300, x);
    if (biasedExponent > 0) {
        ((int *)&x)[1] = (highWord & DBL_HIGH_SIGN_FRACTION_MASK) | (biasedExponent << DBL_EXPONENT_SHIFT);
        return x;
    }
    if (biasedExponent <= -DBL_SUBNORMAL_SCALE) {
        if (scaleExponent > DBL_SCALE_EXTREME) return 1.0e300 * dbl_copysign(1.0e300, x);
        else return 1.0e-300 * dbl_copysign(1.0e-300, x);
    }
    biasedExponent += DBL_SUBNORMAL_SCALE;
    ((int *)&x)[1] = (highWord & DBL_HIGH_SIGN_FRACTION_MASK) | (biasedExponent << DBL_EXPONENT_SHIFT);
    return x * 5.55111512312578270212e-17;
}

double func_0201dbfc(double, double, int);
double func_0201cd34(double, double);
double _dsub(double, double);
int func_0201c654(double, double *);
double func_0201e518(double angle) {
    /* Evaluate sine using pi/2 argument reduction and the quadrant's sine or cosine kernel. */
    double reducedAngle[2];
    double zero = 0.0;
    int absHighWord = ((int *)&angle)[1] & DOUBLE_HIGH_ABS_MASK;
    if (absHighWord <= DBL_TRIG_PI_OVER_4_HIGH_WORD) return func_0201dbfc(angle, zero, 0);
    if (absHighWord >= DOUBLE_HIGH_INFINITY) return _dsub(angle, angle);
    switch (func_0201c654(angle, reducedAngle) & 3) {
    case 0: return func_0201dbfc(reducedAngle[0], reducedAngle[1], 1);
    case 1: return func_0201cd34(reducedAngle[0], reducedAngle[1]);
    case 2: return _dsub(zero, func_0201dbfc(reducedAngle[0], reducedAngle[1], 1));
    default: return _dsub(zero, func_0201cd34(reducedAngle[0], reducedAngle[1]));
    }
}

void func_0201e690(void) {
    func_02019c4c();
}

extern void func_0201a460(void);
void func_0201e69c(void) {
    func_0201a460();
}

extern void func_0201abc4(void);
void func_0201e6a8(void) {
    func_0201abc4();
}

extern void func_0201b2f4(void);
void func_0201e6b4(void) {
    func_0201b2f4();
}

extern void func_0201b4cc(void);
void func_0201e6c0(void) {
    func_0201b4cc();
}

double _dadd(double a, double b) { return a + b; }

double _dsub(double aa,double bb) {
 DoubleBits a,b,r;
 u64 sign,x,y,lost,result;
 s32 ex,ey,shift;
 a.d=*(u64 *)&aa;b.d=*(u64 *)&bb;
 sign=a.d&0x8000000000000000ULL;
 x=a.d&0x7fffffffffffffffULL;y=b.d&0x7fffffffffffffffULL;
 if((a.d^b.d)&0x8000000000000000ULL){b.d^=0x8000000000000000ULL;return _dadd(aa,*(double *)&b.d);}
 if(x<y){u64 t=x;x=y;y=t;sign^=0x8000000000000000ULL;}
 ex=x>>52;ey=y>>52;
 if(ex==2047) {
 if((x&0xfffffffffffffULL)||(ey==2047))r.d=0x7fffffffffffffffULL;
 else r.d=sign|0x7ff0000000000000ULL;
 return *(double *)&r.d;
 }
 if(x==y){r.d=0;return *(double *)&r.d;}
 x=(x&0xfffffffffffffULL)|(ex?0x10000000000000ULL:0);
 y=(y&0xfffffffffffffULL)|(ey?0x10000000000000ULL:0);
 if(!ex)ex=1;if(!ey)ey=1;
 x<<=11;y<<=11;shift=ex-ey;
 if(shift>=64)y=y!=0;
 else if(shift){lost=y<<(64-shift);y=(y>>shift)|(lost!=0);}
 result=x-y;
 while(!(result&0x8000000000000000ULL)&&ex>1){result<<=1;ex--;}
 if(ex==1 && !(result&0x8000000000000000ULL))ex=0;
 lost=result&2047;result>>=11;
 if(lost>1024 || (lost==1024 && (result&1)))result++;
 if(result&0x20000000000000ULL){result>>=1;ex++;}
 if(!ex && (result&0x10000000000000ULL))ex=1;
 r.d=sign|((u64)ex<<52)|(result&0xfffffffffffffULL);
 return *(double *)&r.d;
}

