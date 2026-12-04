#ifndef BATTLE_TUTORIAL_H
#define BATTLE_TUTORIAL_H

/* Tutorial overlay states and the battle UI flag used while its prompt is open. */
enum BattleTutorialState {
    BATTLE_TUTORIAL_INACTIVE = 0,
    BATTLE_TUTORIAL_PROMPT = 1,
    BATTLE_TUTORIAL_RUNNING = 2
};
#define BATTLE_TUTORIAL_PROMPT_VISIBLE 0x8000

#endif
