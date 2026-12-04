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
    BATTLE_TUTORIAL_STEP = 0x2c,
    BATTLE_TUTORIAL_SELECTION_GATE = 0x38,
    BATTLE_TUTORIAL_GATE_TIMER = 0x42
};
#endif
