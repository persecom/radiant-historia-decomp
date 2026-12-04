#ifndef EQUIPMENT_STATS_H
#define EQUIPMENT_STATS_H
#include "common.h"
/* Seventeen signed equipment attributes, stored in each character equipment slot. */
typedef struct { s16 value[17]; } Stats_020806e8;
/* Attribute order in each 0x22-byte equipment bonus record. */
enum EquipmentBonusIndex {
    EQUIPMENT_BONUS_HP, EQUIPMENT_BONUS_MP, EQUIPMENT_BONUS_ATTACK,
    EQUIPMENT_BONUS_MAGIC, EQUIPMENT_BONUS_DEFENSE,
    EQUIPMENT_BONUS_MAGIC_DEFENSE, EQUIPMENT_BONUS_SPEED, EQUIPMENT_BONUS_LUCK
};
/* Character view used by equipment previews; totals swap magic and defense order. */
typedef struct {
    u8 unk_00[0x24];
    s16 hpBonus, mpBonus, attackBonus, defenseBonus;
    s16 magicBonus, magicDefenseBonus, speedBonus, luckBonus;
    u8 unk_34[0x48];
    Stats_020806e8 weapon, armor, accessory1, accessory2, accessory3;
} CharacterEquipmentBonuses;
/* Paired character portraits share a decaying slide-in offset. */
enum EquipmentPortraitSlideLayout {
    EQUIP_SLIDE_LEFT_PORTRAIT = 0x5564,
    EQUIP_SLIDE_RIGHT_PORTRAIT = 0x5568,
    EQUIP_SLIDE_TICKS = 0x556c,
    EQUIP_SLIDE_SPRITE_X = 0x14,
    EQUIP_SLIDE_PIXELS_PER_TICK = 6,
    EQUIP_SLIDE_FINAL_X = 0x82,
    EQUIP_SLIDE_FRACTION_BITS = 12
};
#endif
