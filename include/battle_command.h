#ifndef BATTLE_COMMAND_H
#define BATTLE_COMMAND_H

/* Byte offsets used while filtering the active combatant's command menu. */
enum BattleCommandOffset {
    BATTLE_COMMAND_ENABLED_MASK = 0x1b0,
    BATTLE_COMMAND_CONFIGURED_MASK = 0x1b6,
    BATTLE_COMMAND_ACTOR_ID = 0x90,
    BATTLE_COMMAND_ACTOR_DATA = 0x118,
    BATTLE_COMMAND_STATUS_FLAGS = 0x78
};
enum BattleCommandMask {
    BATTLE_COMMAND_SKILLS = 2,
    BATTLE_COMMAND_ITEMS = 8
};

#endif
