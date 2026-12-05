#ifndef BATTLE_TURN_CONDITIONS_H
#define BATTLE_TURN_CONDITIONS_H

/* Occupied battle-grid cells and the cell assigned to each actor. */
typedef struct BattleGridOccupancy {
    u8 pad[0x70];
    u32 occupiedCells;
} BattleGridOccupancy;
typedef struct BattleActorGridWork {
    u8 pad[0x74];
    u8 cell;
} BattleActorGridWork;
typedef struct BattleGridActor {
    u8 pad[0x128];
    BattleActorGridWork *work;
} BattleGridActor;

/* Turn-order condition IDs dispatched by the battle script evaluator.
 * Side values are the byte at actor battle-stats +0; unknown counters
 * retain their offsets until their gameplay meaning is established. */
enum BattleTurnCondition {
    BATTLE_TURN_PREV_SIDE1_BEFORE_SELF = 3,
    BATTLE_TURN_PREV_SIDE1_COUNT = 4,
    BATTLE_TURN_NEXT_SIDE0_RUN_COUNT = 5,
    BATTLE_TURN_NEXT_SIDE1_BEFORE_SELF = 8,
    BATTLE_TURN_NEXT_SIDE1_COUNT = 9,
    BATTLE_TURN_PREV_EMPTY_OR_SIDE0 = 19,
    BATTLE_TURN_NEXT_EMPTY_OR_SIDE0 = 20,
    BATTLE_TURN_COUNTER20_MULTIPLE = 21,
    BATTLE_TURN_COUNTER20_EQUALS = 22,
    BATTLE_TURN_SELF_IN_NEXT_SIDE1_RUN = 23,
    BATTLE_TURN_SELF_OUTSIDE_NEXT_SIDE1_RUN = 24,
    BATTLE_TURN_FLAG40_SET = 25,
    BATTLE_TURN_FLAG40_CLEAR = 26,
    BATTLE_TURN_COUNTER24_EQUALS = 27,
    BATTLE_TURN_COUNTER24_AT_LEAST = 28
};

/* Action-context ("ac") conditions; numeric action kinds remain unidentified. */
enum BattleActionCondition {
    BATTLE_AC_PRESENT = 1,
    BATTLE_AC_KIND1 = 2,
    BATTLE_AC_KIND7 = 3,
    BATTLE_AC_KIND8 = 4,
    BATTLE_AC_FIELD7_IS8_SLOT_FIELD1C_CLEAR = 5
};

/* Enemy footprints use a nine-cell grid and the actor's battle-stat shape byte. */
enum BattleGridLayout {
    BATTLE_GRID_CELL_COUNT = 9,
    BATTLE_GRID_ACTOR_STATS = 0x118,
    BATTLE_GRID_STATS_FOOTPRINT = 0x54
};
#endif
