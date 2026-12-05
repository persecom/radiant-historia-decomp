#ifndef FALLING_FIELD_HAZARDS_H
#define FALLING_FIELD_HAZARDS_H

/* Falling field hazards cycle through waiting, falling and impact animation. */
enum FallingHazardFlags {
    FALLING_HAZARD_WAITING = 1,
    FALLING_HAZARD_ACTIVE = 2,
    FALLING_HAZARD_IMPACT = 4
};
enum FallingHazardLayout {
    FALLING_HAZARD_SIZE = 0x34,
    FALLING_HAZARD_SPEED = 0x18,
    FALLING_HAZARD_FLAGS = 0x1c,
    FALLING_HAZARD_STATE = 0x20,
    FALLING_HAZARD_MANAGER_LIST = 0x7c,
    FALLING_HAZARD_MANAGER_COUNT = 0x84,
    FALLING_HAZARD_COUNT = 24,
    FALLING_HAZARD_ACTOR = 0x28,
    FALLING_HAZARD_NEXT = 0x30,
    FALLING_HAZARD_MAX_SHADOW = 6
};

/* Partial views used when releasing hazards and their owned actor objects. */
typedef struct FallingHazardNode {
    unsigned char unk_00[0x28];
    void *actor;
} FallingHazardNode;
typedef struct FallingHazardManagerView {
    unsigned char unk_00[0x7c];
    FallingHazardNode *hazards;
} FallingHazardManagerView;

/* Ambient effect spawning makes eight independent one-in-four attempts per update. */
enum FieldAmbientEffectConstants {
    FIELD_AMBIENT_SPAWN_ATTEMPTS = 8,
    FIELD_AMBIENT_EFFECT_77_ID = 0x77,
    FIELD_AMBIENT_EFFECT_77_ROLL_RANGE = 8,
    FIELD_AMBIENT_EFFECT_77_SPAWN_ROLL = 4,
    FIELD_AMBIENT_EFFECT_ID = 0x78,
    FIELD_AMBIENT_EFFECT_7D_ID = 0x7d,
    FIELD_AMBIENT_EFFECT_7D_ROLL_RANGE = 5,
    FIELD_AMBIENT_EFFECT_7D_OFFSET_RANGE = 0x180000,
    FIELD_AMBIENT_EFFECT_7D_X_BIAS = 0x100000,
    FIELD_AMBIENT_EFFECT_7D_Z_BIAS = 0xc0000,
    FIELD_AMBIENT_EFFECT_7D_Z_SHIFT = 0x40000,
    FIELD_AMBIENT_COPY_POSITION = 2
};
#endif
