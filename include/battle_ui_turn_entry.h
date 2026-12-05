#ifndef BATTLE_UI_TURN_ENTRY_H
#define BATTLE_UI_TURN_ENTRY_H
/* Battle UI entry associated with a turn node; its list link begins at 0x0c. */
typedef struct BattleUiTurnEntry {
    u32 turnNodeAddress;
    u16 unk_04;
    s16 unk_06;
    u16 unk_08;
    u16 unk_0a;
    void *previous;
    void *next;
    u32 unk_14;
} BattleUiTurnEntry;
enum { BATTLE_UI_TURN_ENTRY_INITIAL_06 = -0x11 };
#endif
