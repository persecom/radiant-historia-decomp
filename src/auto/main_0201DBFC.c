/* 5 functions from 0x0201D04C to 0x0201E034 (main), found by ds-decomp. */
#include "common.h"

double _dsub(double,double);
int func_0201ff80(double);
double _dmul(double,double);
double _dadd(double,double);
double _dflt(s32);
int _deq(double,double);
double func_02019c20(double,s32);
double func_0201e034(double);
int func_0201f294(double,double);
extern const s32 data_0213ee08[4];
extern const double data_0213ee18[8];

double func_0201dbfc(double angle, double tail, int hasTail)
{
    /* Evaluate sine on the reduced interval, including the argument reduction tail when present. */
    double angleSquared, angleCubed, remainder;
    s32 absHighWord = ((s32 *)&angle)[1] & 0x7fffffff;
    if (absHighWord < DBL_KERNEL_SIN_TINY_HIGH_WORD) {
        if (func_0201ff80(angle) == 0) return angle;
    }
    angleSquared = angle * angle;
    angleCubed = angleSquared * angle;
    remainder = 0.00833333333332249 + angleSquared * (-0.0001984126982985795 + angleSquared * (0.0000027557313707070068 + angleSquared * (-2.5050760253406863e-8 + angleSquared * 1.58969099521155e-10)));
    if (hasTail == 0) return angle + angleCubed * (-0.16666666666666632 + angleSquared * remainder);
    return _dsub(angle, _dsub(_dsub(angleSquared * _dsub(0.5 * tail, angleCubed * remainder), tail), -0.16666666666666632 * angleCubed));
}

double dbl_copysign(double magnitude, double signSource) {
    /* Copy the sign bit while preserving the magnitude's remaining bits. */
    ((u32 *)&magnitude)[1] = (((u32 *)&magnitude)[1] & ~DBL_HIGH_WORD_SIGN_MASK) | (((u32 *)&signSource)[1] & DBL_HIGH_WORD_SIGN_MASK);
    return magnitude;
}

double func_0201cd34(double, double);
double func_0201dbfc(double, double, int);
double _dsub(double, double);
int func_0201c654(double, double *);
double func_0201dea0(double angle) {
    /* Compute cosine using a pi/2 reduction and the appropriate sine or cosine kernel. */
    double reducedAngle[2];
    double zero = 0.0;
    s32 absHighWord = ((s32 *)&angle)[1] & 0x7fffffff;
    if (absHighWord <= DBL_TRIG_PI_OVER_4_HIGH_WORD) return func_0201cd34(angle, zero);
    if (absHighWord >= 0x7ff00000) return _dsub(angle, angle);
    switch (func_0201c654(angle, reducedAngle) & 3) {
    case 0: return func_0201cd34(reducedAngle[0], reducedAngle[1]);
    case 1: return _dsub(zero, func_0201dbfc(reducedAngle[0], reducedAngle[1], 1));
    case 2: return _dsub(zero, func_0201cd34(reducedAngle[0], reducedAngle[1]));
    default: return func_0201dbfc(reducedAngle[0], reducedAngle[1], 1);
    }
}

/* Return the absolute value by clearing the double's sign bit. */
double func_0201e014(double value) {
    ((u32 *)&value)[1] &= ~DBL_HIGH_WORD_SIGN_MASK;
    return value;
}
