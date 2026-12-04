/* 14 functions from 0x0202C328 to 0x0202CD5C (main), found by ds-decomp. */
#include "common.h"

extern u8 **data_02160244;
extern void *func_0205bad4(void *);
extern void func_02032b98(void *, void *, s32);

s32 func_0202c668(u8 *actor, s32 modifierKind, s32 scaledValue) {
    /* Apply the actor's grid-row modifier in tenths, then round the scaled result upward. */
u8 *placement = *(u8 **)(actor+BATTLE_GRID_SCALE_ACTOR_PLACEMENT);
s8 *cellIndexPtr = *(s8 **)(placement+BATTLE_GRID_SCALE_CELL_INDEX_PTR);
s8 cellIndex = *cellIndexPtr;
u8 *battleGrid = (u8 *)data_02160244;
s16 *rowModifiers = *(s16 **)(battleGrid+BATTLE_GRID_SCALE_PARAMETERS);
u8 *cell = *(u8 **)(battleGrid+cellIndex*4+BATTLE_GRID_SCALE_CELL_TABLE);
switch(modifierKind) {
case 0: switch(cell[BATTLE_GRID_SCALE_CELL_ROW]) {
case 1: scaledValue = scaledValue * rowModifiers[0] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 2: scaledValue = scaledValue * rowModifiers[1] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 3: scaledValue = scaledValue * rowModifiers[2] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
} break;
case 1: switch(cell[BATTLE_GRID_SCALE_CELL_ROW]) {
case 1: scaledValue = scaledValue * rowModifiers[6] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 2: scaledValue = scaledValue * rowModifiers[7] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 3: scaledValue = scaledValue * rowModifiers[8] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
} break;
case 2: switch(cell[BATTLE_GRID_SCALE_CELL_ROW]) {
case 1: scaledValue = scaledValue * rowModifiers[3] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 2: scaledValue = scaledValue * rowModifiers[4] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 3: scaledValue = scaledValue * rowModifiers[5] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
} break;
case 3: switch(cell[BATTLE_GRID_SCALE_CELL_ROW]) {
case 1: scaledValue = scaledValue * rowModifiers[9] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 2: scaledValue = scaledValue * rowModifiers[10] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
case 3: scaledValue = scaledValue * rowModifiers[11] / BATTLE_GRID_SCALE_DECIMAL_UNIT; break;
} break;
}
if(scaledValue%BATTLE_GRID_SCALE_DECIMAL_UNIT != 0) return scaledValue/BATTLE_GRID_SCALE_DECIMAL_UNIT+1;
return scaledValue/BATTLE_GRID_SCALE_DECIMAL_UNIT;
}
