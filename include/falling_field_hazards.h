#ifndef FALLING_FIELD_HAZARDS_H
#define FALLING_FIELD_HAZARDS_H

/* Falling field hazards cycle through waiting, falling and impact animation. */
enum FallingHazardFlags {
    FALLING_HAZARD_WAITING = 1,
    FALLING_HAZARD_ACTIVE = 2,
    FALLING_HAZARD_IMPACT = 4
};
enum FallingHazardLayout {
    FALLING_HAZARD_FLAGS = 0x1c,
    FALLING_HAZARD_ACTOR = 0x28,
    FALLING_HAZARD_NEXT = 0x30,
    FALLING_HAZARD_MAX_SHADOW = 6
};

#endif
