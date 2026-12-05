#ifndef BATTLE_TUTORIAL_H
#define BATTLE_TUTORIAL_H

/* Tutorial overlay states and the battle UI flag used while its prompt is open. */
enum BattleTutorialState {
    BATTLE_TUTORIAL_INACTIVE = 0,
    BATTLE_TUTORIAL_PROMPT = 1,
    BATTLE_TUTORIAL_RUNNING = 2
};
#define BATTLE_TUTORIAL_PROMPT_VISIBLE 0x8000

/* Tutorial script step and the command-selection gate it currently enforces. */
enum BattleTutorialLayout {
    BATTLE_TUTORIAL_FLAGS = 0x28, BATTLE_TUTORIAL_GATE_ENABLED = 4,
    BATTLE_TUTORIAL_GATE_BLOCKED = 0x45,
    BATTLE_TUTORIAL_STEP = 0x2c,
    BATTLE_TUTORIAL_SELECTION_GATE = 0x38,
    BATTLE_TUTORIAL_GATE_TIMER = 0x42,
    BATTLE_TUTORIAL_STEP_VALUE_3A = 0x3a, BATTLE_TUTORIAL_STEP_VALUE_3C = 0x3c
};
/* Six tutorial steps each supply two signed configuration values. */
typedef struct BattleTutorialSixStepValues { s16 values[12]; } BattleTutorialSixStepValues;
/* Ten tutorial steps each supply two signed configuration values. */
typedef struct BattleTutorialTenStepValues { s16 values[20]; } BattleTutorialTenStepValues;
/* Eight tutorial steps each supply two signed configuration values. */
typedef struct BattleTutorialStepValues { s16 values[16]; } BattleTutorialStepValues;
/* Partial overlay layout: two scheduler nodes followed by owned UI buffers. */
typedef struct BattleTutorialOverlay {
    u8 updateTask[0x14];
    u8 *drawCallback;
    u8 unk_18[0x18];
    void *choices;
    void *messagePanel;
} BattleTutorialOverlay;
enum { BATTLE_TUTORIAL_DRAW_TASK = 0x14 };
#endif
