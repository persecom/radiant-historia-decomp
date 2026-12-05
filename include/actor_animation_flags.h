#ifndef ACTOR_ANIMATION_FLAGS_H
#define ACTOR_ANIMATION_FLAGS_H
/* Shared animation-backend flags; bit 1 is controlled by the actor wrapper. */
typedef struct UnkStruct_020ddfd0 {
    u8 unk00[0x70];
    u8 unk70_0 : 1;
    u8 unk70_1 : 1;
} UnkStruct_020ddfd0;
/* Actor model families select one of two animation resource layouts. */
enum ActorAnimationResourceLayout {
    ACTOR_ANIM_RESOURCE_MODEL = 0, ACTOR_ANIM_RESOURCE_SPECIAL_MODEL = 8,
    ACTOR_ANIM_RESOURCE_PENDING = 0x14, ACTOR_ANIM_RESOURCE_SPECIAL_PENDING = 0x20,
    ACTOR_ANIM_SPECIAL_KIND_LAST = 99,
    ACTOR_ANIM_SPECIAL_KIND_BASE = 5000,
    ACTOR_ANIM_NO_MODEL_FIRST = 900, ACTOR_ANIM_NO_MODEL_LAST = 999
};
/* Horizontal motion derives rounded Q12 velocity from heading and scaled speed. */
enum ActorHorizontalMotionLayout {
    ACTOR_HORIZONTAL_HEADING = 0x92, ACTOR_HORIZONTAL_SPEED = 0x4c,
    ACTOR_HORIZONTAL_VELOCITY_X = 0x30, ACTOR_HORIZONTAL_VELOCITY_Z = 0x38
};
/* Distance attenuation uses Q12 actor coordinates and the DS square-root unit. */
enum {
    ACTOR_POSITION_Y = 0x04,
    ACTOR_DISTANCE_FACTOR = 0x54,
    ACTOR_DISTANCE_RANGE = 0xa00,
    ACTOR_DISTANCE_FACTOR_MIN = 0xc00,
    ACTOR_DISTANCE_FACTOR_LOW_MIN = 0x800,
    ACTOR_DISTANCE_FACTOR_MAX = 0x2000,
    ACTOR_DISTANCE_FACTOR_BIAS = 0x600,
    DS_SQRT_CONTROL = 0x040002b0,
    DS_SQRT_RESULT = 0x040002b4,
    DS_SQRT_MODE_64 = 1,
    DS_SQRT_BUSY = 0x8000
};
/* Battle actor lookup walks the manager's list and filters by side and eligibility. */
enum ActorBattleLookupLayout {
    ACTOR_MANAGER_BATTLE_LIST = 0xac,
    ACTOR_BATTLE_STATS = 0x118, ACTOR_BATTLE_NEXT = 0x16c,
    ACTOR_BATTLE_SIDE = 0, ACTOR_BATTLE_FIELD_04 = 4,
    ACTOR_BATTLE_STATUS_FLAGS = 0x78,
    ACTOR_BATTLE_LOOKUP_EXCLUDED = 0x20
};
/* Actor ID lookup uses the manager's list at 0xb8 and its matching link. */
enum ActorIdLookupLayout {
    ACTOR_MANAGER_ID_LIST = 0xb8,
    ACTOR_LOOKUP_ID = 0x90,
    ACTOR_ID_LIST_NEXT = 0x174
};
/* Battle animation setup clears byte 0x9c and mirrors unit status bit 4 at 0xf8. */
enum BattleActorAnimationStatusLayout {
    BATTLE_ANIMATION_FIELD_9C = 0x9c,
    BATTLE_ANIMATION_STATUS_BIT4 = 0xf8,
    BATTLE_UNIT_ANIMATION_STATUS_BIT4 = 0x10
};
#endif
