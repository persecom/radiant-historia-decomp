/* 40 functions from 0x02001D9C to 0x02002D9C (main), found by ds-decomp. */
#include "common.h"
#include "fx_matrix44.h"
#include "gx_registers.h"

typedef struct {
    s32 x, y, z;
} Vec3;

typedef struct {
    s32 x, y;
} Vec2;


typedef struct {
    Vec2 xy;
    s32 z;
} Vec3n;

extern u16 data_02145ba0;
extern u16 data_0215cd20;
extern void func_0200f1bc(void);
void func_02002058(s32 arg0, s32 arg1);
void func_02002028(u32 arg0);
s32 func_02001ff4(void);
s64 func_02001fd0(void);
/* Build a scaled Q20.12 orthographic projection using the hardware divider. */
void func_02001d9c(s32 top, s32 bottom, s32 left, s32 right, s32 near, s32 far, s32 scale, s32 *matrix) {
    s64 inverseWidth, inverseHeight, inverseDepth;
    func_02002028(right-left);
    matrix[1]=0; matrix[2]=0; matrix[3]=0;
    matrix[4]=0; matrix[6]=0; matrix[7]=0;
    matrix[8]=0; matrix[9]=0; matrix[11]=0;
    matrix[15]=scale;
    inverseWidth = func_02001fd0();
    FX_DIV_NUMERATOR = (u64)FX_PROJECTION_ONE << 32;
    FX_DIV_DENOMINATOR = (u32)(top-bottom);
    if (scale != FX_PROJECTION_ONE) inverseWidth = inverseWidth*scale / FX_PROJECTION_ONE;
    matrix[0] = ((inverseWidth << 13) + 0x80000000LL) >> 32;
    inverseHeight = func_02001fd0();
    FX_DIV_NUMERATOR = (u64)FX_PROJECTION_ONE << 32;
    FX_DIV_DENOMINATOR = (u32)(near-far);
    if (scale != FX_PROJECTION_ONE) inverseHeight = inverseHeight*scale / FX_PROJECTION_ONE;
    matrix[5] = ((inverseHeight << 13) + 0x80000000LL) >> 32;
    inverseDepth = func_02001fd0();
    if (scale != FX_PROJECTION_ONE) inverseDepth = inverseDepth*scale / FX_PROJECTION_ONE;
    matrix[10] = ((inverseDepth << 13) + 0x80000000LL) >> 32;
    matrix[12] = (inverseWidth * -(right+left) + 0x80000000LL) >> 32;
    matrix[13] = (inverseHeight * -(top+bottom) + 0x80000000LL) >> 32;
    matrix[14] = (inverseDepth * (far+near) + 0x80000000LL) >> 32;
}

s32 func_02001fb0(s32 arg0, s32 arg1) {
    func_02002058(arg0, arg1);
    return func_02001ff4();
}

s32 func_02001fc0(u32 arg0) {
    func_02002028(arg0);
    return func_02001ff4();
}

/* Wait for hardware division to finish and return the signed 64-bit quotient. */
s64 func_02001fd0(void) {
    while (FX_DIV_CONTROL & FX_DIV_BUSY) {
    }
    return *(s64 *)FX_DIV_QUOTIENT_ADDRESS;
}

/* Wait for the divider and return its rounded Q12 quotient. */
s32 func_02001ff4(void) {
    while (FX_DIV_CONTROL & FX_DIV_BUSY) {
    }
    return (s32)((*(u64 *)FX_DIV_QUOTIENT_ADDRESS + FX_DIV_RESULT_ROUND) >> FX_DIV_RESULT_SHIFT);
}

/* Start the hardware division that computes a Q32 reciprocal of a Q12 value. */
void func_02002028(u32 denominator) {
    FX_DIV_CONTROL = FX_DIV_MODE_64_32;
    FX_DIV_NUMERATOR = (u64)FX_PROJECTION_ONE << 32;
    FX_DIV_DENOMINATOR = denominator;
}

void func_02002058(s32 numerator, s32 denominator) {
    /* Start division of a Q32 numerator by a 32-bit denominator. */
    FX_DIV_CONTROL = FX_DIV_MODE_64_32;
    *(volatile s32 *)FX_DIV_NUMERATOR_ADDRESS = 0;
    *(volatile s32 *)(FX_DIV_NUMERATOR_ADDRESS + 4) = numerator;
    *(volatile s32 *)FX_DIV_DENOMINATOR_ADDRESS = denominator;
    *(volatile s32 *)(FX_DIV_DENOMINATOR_ADDRESS + 4) = 0;
}

/* Divide signed 32-bit operands with the hardware divider and wait for the quotient. */
s32 func_02002080(s32 numerator, u32 denominator) {
    FX_DIV_CONTROL = FX_DIV_MODE_32_32;
    FX_DIV_NUMERATOR_32 = numerator;
    FX_DIV_DENOMINATOR = denominator;
    while (FX_DIV_CONTROL & FX_DIV_BUSY) {
    }
    return FX_DIV_QUOTIENT_32;
}

s32 func_020020bc(s32 numerator, u32 denominator) {
    /* Divide signed 32-bit operands with the hardware divider and return the remainder. */
    FX_DIV_CONTROL = FX_DIV_MODE_32_32;
    *(volatile u32 *)FX_DIV_NUMERATOR_ADDRESS = numerator;
    FX_DIV_DENOMINATOR = denominator;
    while (FX_DIV_CONTROL & FX_DIV_BUSY) {
    }
    return FX_DIV_REMAINDER_32;
}

#pragma optimization_level 1
void func_020020f8(s32 *arg0, s32 *arg1, s32 *arg2)
{
    u32 bx = (u32)arg1[0];
    u32 by = (u32)arg1[1];
    u64 a = *(const u64 *)arg0;
    u32 ax = (u32)a;
    u32 ay = (u32)(a >> 32);
    u32 az, bz;
    ay += by;
    ax += bx;
    az = (u32)arg0[2];
    bz = (u32)arg1[2];
    arg2[0] = (s32)ax;
    arg2[1] = (s32)ay;
    arg2[2] = (s32)(az + bz);
}
#pragma optimization_level 1
void func_02002128(s32 *arg0, s32 *arg1, s32 *arg2)
{
    u32 bx = (u32)arg1[0];
    u32 by = (u32)arg1[1];
    u64 a = *(const u64 *)arg0;
    u32 ax = (u32)a;
    u32 ay = (u32)(a >> 32);
    u32 az, bz;
    ay -= by;
    ax -= bx;
    az = (u32)arg0[2];
    bz = (u32)arg1[2];
    arg2[0] = (s32)ax;
    arg2[1] = (s32)ay;
    arg2[2] = (s32)(az - bz);
}
#pragma optimization_level 4
s32 func_02002158(const s32 *left, const s32 *right) {
    /* Return the rounded Q20.12 dot product of two three-dimensional vectors. */
    return (s32)(((s64)left[0] * right[0] + (s64)left[1] * right[1] + (s64)left[2] * right[2] + FX_PROJECTION_ROUND_12) >> FX_MATRIX_FRACTION_BITS);
}

/* Compute the rounded Q20.12 cross product, allowing output to alias either input. */
void func_02002194(const s32 *left, const s32 *right, s32 *crossProduct) {
    s32 x = (s32)(((s64)left[1] * right[2] - (s64)left[2] * right[1] + FX_PROJECTION_ROUND_12) >> 12);
    s32 y = (s32)(((s64)left[2] * right[0] - (s64)left[0] * right[2] + FX_PROJECTION_ROUND_12) >> 12);
    s32 z = (s32)(((s64)left[0] * right[1] - (s64)left[1] * right[0] + FX_PROJECTION_ROUND_12) >> 12);
    crossProduct[0] = x;
    crossProduct[1] = y;
    crossProduct[2] = z;
}

s32 func_02002214(const s32 *vector) {
    /* Return the rounded three-dimensional vector magnitude using the hardware square root unit. */
    s64 squaredLength = (s64)vector[0] * vector[0];
    squaredLength += (s64)vector[1] * vector[1];
    squaredLength += (s64)vector[2] * vector[2];
    *(volatile u16 *)HW_SQRT_CONTROL = HW_SQRT_MODE_64;
    *(volatile u64 *)HW_SQRT_OPERAND = (u64)squaredLength << 2;
    while (*(volatile u16 *)HW_SQRT_CONTROL & HW_SQRT_BUSY) {
    }
    return (*(volatile s32 *)HW_SQRT_RESULT + 1) >> 1;
}

#pragma push
#pragma optimization_level 4
void func_02002274(const Vec3 *pSrc, Vec3 *pDst)
{
  s64 t = ((s64) pSrc->y) * pSrc->y;
  s32 s;
  s64 d;
  t += ((s64) pSrc->x) * *(volatile s32 *)&pSrc->x;
  t += ((s64) pSrc->z) * pSrc->z;
  *((volatile u16 *) 0x04000280) = 2;
  *((volatile u64 *) 0x04000290) = ((u64) 1) << 56;
  *((volatile u64 *) 0x04000298) = t;
  *((volatile u16 *) 0x040002b0) = 1;
  *((volatile u64 *) 0x040002b8) = t << 2;
  while ((*((volatile u16 *) 0x040002b0)) & 0x8000)
  {
  }

  s = *((volatile s32 *) 0x040002b4);
  while ((*((volatile u16 *) 0x04000280)) & 0x8000)
  {
  }

  d = (*((volatile s64 *) 0x040002a0)) * s;
  pDst->x = (s32) (((d * pSrc->x) + (((s64) 1) << 44)) >> 45);
  pDst->y = (s32) (((d * pSrc->y) + (((s64) 1) << 44)) >> 45);
  pDst->z = (s32) (((d * pSrc->z) + (((s64) 1) << 44)) >> 45);
}
#pragma pop
s32 func_02002388(s32 *pointA, s32 *pointB) {
    /* Return the rounded Euclidean distance using the hardware square-root unit. */
    s32 deltaX = pointA[0] - pointB[0];
    s32 deltaY = pointA[1] - pointB[1];
    s32 deltaZ = pointA[2] - pointB[2];
    s64 squaredDistance = (s64)deltaX * deltaX;
    squaredDistance += (s64)deltaY * deltaY;
    squaredDistance += (s64)deltaZ * deltaZ;
    *(volatile u16 *)HW_SQRT_CONTROL = HW_SQRT_MODE_64;
    *(volatile u64 *)HW_SQRT_OPERAND = (u64)squaredDistance << 2;
    while (*(volatile u16 *)HW_SQRT_CONTROL & HW_SQRT_BUSY) {}
    return (*(volatile s32 *)HW_SQRT_RESULT + 1) >> 1;
}

/* Return atan2(y, x) as a binary angle, with 0x10000 units per turn. */
u16 func_02002404(s32 y, s32 x)
{
    extern s32 func_02001fb0(s32, s32);
    extern const s16 data_0213e394[];

    u32 addTableAngle, quadrantAngle, denominator, numerator;

    if (y > 0) {
        if (x > 0) {
            if (x > y) {
                numerator = (u32)y;
                denominator = (u32)x;
                quadrantAngle = 0;
                addTableAngle = TRUE;
            } else if (x < y) {
                numerator = (u32)x;
                denominator = (u32)y;
                quadrantAngle = FX_ANGLE_90;
                addTableAngle = FALSE;
            } else {
                return FX_ANGLE_45;
            }
        } else if (x < 0) {
            x = -x;

            if (x < y) {
                numerator = (u32)x;
                denominator = (u32)y;
                quadrantAngle = FX_ANGLE_90;
                addTableAngle = TRUE;
            } else if (x > y) {
                numerator = (u32)y;
                denominator = (u32)x;
                quadrantAngle = FX_ANGLE_180;
                addTableAngle = FALSE;
            } else {
                return FX_ANGLE_135;
            }
        } else {
            return FX_ANGLE_90;
        }
    } else if (y < 0) {
        y = -y;

        if (x < 0) {
            x = -x;

            if (x > y) {
                numerator = (u32)y;
                denominator = (u32)x;
                quadrantAngle = (u32)-FX_ANGLE_180;
                addTableAngle = TRUE;
            } else if (x < y) {
                numerator = (u32)x;
                denominator = (u32)y;
                quadrantAngle = (u32)-FX_ANGLE_90;
                addTableAngle = FALSE;
            } else {
                return FX_ANGLE_225;
            }
        } else if (x > 0) {
            if (x < y) {
                numerator = (u32)x;
                denominator = (u32)y;
                quadrantAngle = (u32)-FX_ANGLE_90;
                addTableAngle = TRUE;
            } else if (x > y) {
                numerator = (u32)y;
                denominator = (u32)x;
                quadrantAngle = 0;
                addTableAngle = FALSE;
            } else {
                return FX_ANGLE_315;
            }
        } else {
            return FX_ANGLE_270;
        }
    } else {
        u16 angle = 0;

        if (x < 0) {
            angle = FX_ANGLE_180;
        }

        return angle;
    }

    if (denominator == 0) {
        return 0;
    }

    if (addTableAngle) {
        return (u16)(quadrantAngle + data_0213e394[
            func_02001fb0((s32)numerator, (s32)denominator) >> 5
        ]);
    } else {
        return (u16)(quadrantAngle - data_0213e394[
            func_02001fb0((s32)numerator, (s32)denominator) >> 5
        ]);
    }
}

void func_02002594(void) {
}

void func_020055f0(void);
s32 func_02005df8(void);
void func_02008414(void);
void func_02008568(s32,void *,s32,s32,s32);
void func_02008e24(s32,void *,s32);
/* Power on the graphics engines, reserve a lock ID, and reset display registers. */
void func_02002598(void) {
    *(volatile u16 *)GX_REG_POWER |= GX_POWER_DISPLAY_SWAP;
    *(volatile u16 *)GX_REG_POWER = (*(volatile u16 *)GX_REG_POWER & ~GX_POWER_ENGINES) | GX_POWER_ENGINES;
    *(volatile u16 *)GX_REG_POWER |= GX_POWER_LCD;
    func_020055f0();
    while ((&data_0215cd20)[1] == 0) {
        s32 lockId = func_02005df8();
        if (lockId == GX_LOCK_ID_UNAVAILABLE) func_02008414();
        (&data_0215cd20)[1] = lockId;
    }
    *(volatile u16 *)GX_REG_DISPSTAT = 0;
    *(volatile u32 *)GX_REG_DISPCNT = 0;
    if (((s32 *)&data_02145ba0)[1] != -1) {
        func_02008568(((s32 *)&data_02145ba0)[1], (void *)GX_REG_BG_CONTROL, 0, 0x60, 1);
        *(volatile u16 *)GX_REG_MASTER_BRIGHT = 0;
        func_02008568(((s32 *)&data_02145ba0)[1], (void *)GXS_REG_DISPCNT, 0, 0x70, 1);
    } else {
        func_02008e24(0, (void *)GX_REG_BG_CONTROL, 0x60);
        *(volatile u16 *)GX_REG_MASTER_BRIGHT = 0;
        func_02008e24(0, (void *)GXS_REG_DISPCNT, 0x70);
    }
    *(volatile u16 *)GX_REG_BG2PA = GX_AFFINE_ONE;
    *(volatile u16 *)GX_REG_BG2PD = GX_AFFINE_ONE;
    *(volatile u16 *)GX_REG_BG3PA = GX_AFFINE_ONE;
    *(volatile u16 *)GX_REG_BG3PD = GX_AFFINE_ONE;
    *(volatile u16 *)GXS_REG_BG2PA = GX_AFFINE_ONE;
    *(volatile u16 *)GXS_REG_BG2PD = GX_AFFINE_ONE;
    *(volatile u16 *)GXS_REG_BG3PA = GX_AFFINE_ONE;
    *(volatile u16 *)GXS_REG_BG3PD = GX_AFFINE_ONE;
}

/* Set the nine-bit scanline comparison value while preserving status and IRQ enables. */
void func_020026e0(s32 scanline) {
    u32 compareLowBits = (u32)scanline << 24;
    *(volatile u16 *)GX_REG_DISPSTAT = (*(volatile u16 *)GX_REG_DISPSTAT & GX_DISPSTAT_STATUS_IRQ_MASK) | (compareLowBits >> 16) | ((scanline & GX_VCOUNT_COMPARE_HIGH_BIT) >> 1);
}
