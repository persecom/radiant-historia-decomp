#ifndef LINEAR_INTERPOLATION_H
#define LINEAR_INTERPOLATION_H
/* Four-word state used by the integer linear-interpolation helpers. */
enum LinearInterpolationWord {
    LINEAR_INTERPOLATION_START = 0,
    LINEAR_INTERPOLATION_END = 1,
    LINEAR_INTERPOLATION_ELAPSED = 2,
    LINEAR_INTERPOLATION_DURATION = 3
};
#endif
