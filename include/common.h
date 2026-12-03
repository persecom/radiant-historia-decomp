/* Basic types for this decompilation (CodeWarrior for DS conventions). Agents add structs and prototypes here or
 * in new headers next to it. */
#ifndef COMMON_H
#define COMMON_H

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef int BOOL;

typedef struct Unk_020895a0 {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkc;
    s32 unk10;
} Unk_020895a0;

typedef struct Elem_02089220 {
    s16 field;
    u8 pad[0x3e];
} Elem_02089220;
#define TRUE 1
extern void func_0200e314();
#define FALSE 0
#ifndef NULL
#define NULL ((void*)0)
#endif

/* Radiant Historia 3x3 battle grid (cells 0-8). */
#define BATTLE_GRID_FREE       (-1)
#define BATTLE_GRID_TAKEN      1
#define BATTLE_GRID_PLACED     (-1) /* unit status: successfully occupied */
#define BATTLE_GRID_BLOCKED    26   /* unit status: needs free-slot search */

enum BattleGridShape {
    BATTLE_GRID_SHAPE_1x1 = 0,
    BATTLE_GRID_SHAPE_2H  = 1, /* two cells horizontal */
    BATTLE_GRID_SHAPE_2V  = 2, /* two cells vertical (anchor + cell-3) */
    BATTLE_GRID_SHAPE_2x2 = 3,
    BATTLE_GRID_SHAPE_NONE = 4
};

/* Skill/move AoE pattern ids used by battle_grid_aoe_mask (arg0[6]). */
enum BattleAoePattern {
    BATTLE_AOE_COL          = 2,  /* anchor + same column down */
    BATTLE_AOE_ROW_NEIGHBOR = 3,  /* horizontal neighbors */
    BATTLE_AOE_PLUS         = 4,  /* orthogonal neighbors */
    BATTLE_AOE_SIDE         = 5,  /* whole player or enemy side */
    BATTLE_AOE_CUSTOM_BITS  = 7,  /* bits from skill +0x38 */
    BATTLE_AOE_L_SHAPE      = 8,
    BATTLE_AOE_RING         = 9,
    BATTLE_AOE_FORWARD_FAN  = 10,
    BATTLE_AOE_RIGHT        = 11, /* cell to the right */
    BATTLE_AOE_ENEMY_SIDE   = 12, /* bits 0xe00 */
    BATTLE_AOE_FULL_COL     = 13,
    BATTLE_AOE_FULL_ROW     = 14,
    BATTLE_AOE_TWO_ROWS     = 15,
    BATTLE_AOE_CROSS        = 16
};

/* Battle-script "cr" condition kinds (digits after cr). */
enum BattleScriptCrKind {
    BATTLE_CR_PARTY_HAS_STATUS   = 1,
    BATTLE_CR_ENEMY_HAS_STATUS   = 2,
    BATTLE_CR_PARTY_HP_PCT       = 3,
    BATTLE_CR_ENEMY_HP_PCT_STUB  = 4,
    BATTLE_CR_NO_PARTY_SPECIES   = 5,
    BATTLE_CR_DEAD_ENEMY_COUNT   = 6,
    BATTLE_CR_SELF_HP_PCT        = 7,
    BATTLE_CR_SELF_HAS_STATUS    = 8,
    BATTLE_CR_PARTY_LACKS_STATUS = 9,
    BATTLE_CR_ENEMY_LACKS_STATUS = 10,
    BATTLE_CR_SELF_LACKS_STATUS  = 11,
    BATTLE_CR_ENEMY_MP_PCT       = 13,
    BATTLE_CR_PARTY_HAS_SPECIES  = 14
};

/* Status index that checks actor flag 0x20000 instead of stats status bits. */
#define BATTLE_CR_SPECIAL_STATUS_INDEX 0x20
#define BATTLE_ACTOR_FLAG_SPECIAL_STATUS 0x20000

/* Battle actor derived-stat ids for actor_calc_battle_stat. */
enum BattleStatId {
    BATTLE_STAT_ATK = 0,
    BATTLE_STAT_MAG = 1,
    BATTLE_STAT_DEF = 2,
    BATTLE_STAT_MDF = 3
};

#endif
