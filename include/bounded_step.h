#ifndef BOUNDED_STEP_H
#define BOUNDED_STEP_H
/* Nonzero modes handle a crossed bound; modes other than clamp use the replacement. */
enum BoundedStepMode {
    BOUNDED_STEP_UNCHECKED = 0,
    BOUNDED_STEP_CLAMP = 1,
    BOUNDED_STEP_REPLACE = 2
};
#endif
