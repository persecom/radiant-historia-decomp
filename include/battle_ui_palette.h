#ifndef BATTLE_UI_PALETTE_H
#define BATTLE_UI_PALETTE_H

/* Byte offsets in battle display-list entries and their combatants. */
enum BattlePaletteOffset {
    BATTLE_PALETTE_ENTRY_DISPLAY = 0x14,
    BATTLE_PALETTE_ENTRY_NEXT = 0x1c,
    BATTLE_PALETTE_COMBATANT_SLOT = 0x114,
    BATTLE_PALETTE_COMBATANT_DATA = 0x118
};
enum BattlePaletteMode {
    BATTLE_PALETTE_PARTY_DIM = 0,
    BATTLE_PALETTE_NORMAL = 1,
    BATTLE_PALETTE_SELECTED_DIM = 2
};

#endif
