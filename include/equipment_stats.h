#ifndef EQUIPMENT_STATS_H
#define EQUIPMENT_STATS_H
#include "common.h"
/* Equipment slots are weapon, armor, then three accessories. */
enum CharacterEquipmentSlot {
    EQUIPMENT_SLOT_WEAPON = 0, EQUIPMENT_SLOT_ARMOR = 1,
    EQUIPMENT_SLOT_ACCESSORY_FIRST = 2, EQUIPMENT_SLOT_COUNT = 5
};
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
/* Shop classification uses half-open ID ranges; gaps are invalid. */
enum ShopItemKind {
    SHOP_ITEM_KIND_INVALID = -1, SHOP_ITEM_KIND_CONSUMABLE = 0,
    SHOP_ITEM_KIND_OTHER = 4
};
enum ShopItemIdRange {
    SHOP_ITEM_ID_LIMIT = 0x385,
    SHOP_CONSUMABLE_FIRST = 1, SHOP_CONSUMABLE_END = 0x33,
    SHOP_OTHER_FIRST = 0xc9, SHOP_OTHER_END = 0x10f,
    SHOP_WEAPON_FIRST = 0x12d, SHOP_WEAPON_END = 0x1a9,
    SHOP_ARMOR_FIRST = 0x208, SHOP_ARMOR_END = 0x26c,
    SHOP_ACCESSORY_FIRST = 0x2bd, SHOP_ACCESSORY_END = 0x31e
};
/* Inventory sort view: signed CSV display order at offset 0x2a. */
typedef struct {
    u32 unk_00[10];
    u16 unk_28;
    s16 sortOrder;
    u32 unk_2c[14];
} InventorySortEntry;
#endif