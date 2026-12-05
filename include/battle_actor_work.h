#ifndef BATTLE_ACTOR_WORK_H
#define BATTLE_ACTOR_WORK_H
/* Owned resources in the battle actor work block. */
enum BattleActorWorkLayout {
    BATTLE_WORK_REGISTERED_RESOURCE = 0x54,
    BATTLE_WORK_OWNED_NODES = 0x58,
    BATTLE_WORK_AUXILIARY_RESOURCE = 0x8c
};
/* Auxiliary action state: halfword control fields, then six word-sized scratch fields. */
typedef struct BattleActionAuxiliaryState {
    u16 state;
    u16 unk_02;
    u16 unk_04;
    u16 unk_06;
    u16 flags;
    u8 unk_0a[0x0e];
    u32 unk_18;
    u32 unk_1c;
    u32 unk_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
} BattleActionAuxiliaryState;
#endif
