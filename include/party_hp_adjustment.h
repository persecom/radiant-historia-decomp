#ifndef PARTY_HP_ADJUSTMENT_H
#define PARTY_HP_ADJUSTMENT_H

/* Positive amounts damage; negative amounts heal. Damage cannot reduce HP below one. */
enum PartyHpAdjustment {
    PARTY_HP_ADJUST_FIXED = 0,
    PARTY_HP_ADJUST_SLOT_COUNT = 7,
    PARTY_HP_ADJUST_SLOT_ACTIVE = 1,
    PARTY_HP_ADJUST_SLOT_CHARACTER = 2,
    PARTY_HP_ADJUST_PERCENT_SCALE = 100
};
#endif
