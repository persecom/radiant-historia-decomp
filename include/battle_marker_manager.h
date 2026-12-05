#ifndef BATTLE_MARKER_MANAGER_H
#define BATTLE_MARKER_MANAGER_H
/* The manager owns two scheduled callbacks and its intrusive marker list. */
enum BattleMarkerManagerConstants {
    BATTLE_MARKER_MANAGER_BYTES = 0x38,
BATTLE_MARKER_MANAGER_LIST = 0x2c,
    BATTLE_MARKER_UPDATE_PRIORITY = 0x3ea
};
/* Marker positions use 20.12 fixed point; callers of creation pass whole units. */
enum BattleMarkerLayout {
    BATTLE_MARKER_BYTES = 0x2c, BATTLE_MARKER_ID = 8,
    BATTLE_MARKER_X = 0xc, BATTLE_MARKER_Y = 0x10, BATTLE_MARKER_Z = 0x14,
    BATTLE_MARKER_VALUE = 0x20, BATTLE_MARKER_POSITION_SHIFT = 12,
    /* Cell value markers sit 64 units above their cell's position. */
    BATTLE_CELL_VALUE_MARKER_ID_BASE = 0xc,
    BATTLE_CELL_VALUE_MARKER_HEIGHT_FX = 0x40000
};
#endif
