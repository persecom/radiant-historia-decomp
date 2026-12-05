/* 15 functions from 0x020D9E48 to 0x020DAA60 (main), found by ds-decomp. */
#include "common.h"
#include "actor_animation_flags.h"
extern s32 func_020db864(void *,void *,s32),func_0202c668(void *,s32,s32);
extern u8 *func_02023108(void *);
u8 *func_02064cb8(u32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
extern u8 *data_02160080;

extern u8 *data_02160258;
extern s32 data_02151fcc;
extern u32 gLcgState[3];
extern s32 func_02002404(s32, s32);
extern void actor_set_anim_state(void *, s32, s32);
extern u8 *data_02160080;
extern void func_020d626c(void *, void *);
extern void func_020223f8(void *, s32);
extern void func_02026ddc(void *);

BOOL func_020da008(s32);

extern s32 func_020d2e14(s32, s32);
extern void func_0202b6ec(void);
extern void func_0202b398(void);
extern void func_0202b41c(void);
extern void func_0202e4cc(void);
extern s32 func_020981fc(u16);
extern void func_02108ffc(void);
extern u16 func_020329d8(void *);
extern void func_020d0a40(s32);
extern u8 *data_0216011c;
extern u8 *data_02160244;
extern u8 *data_02160090;

#pragma push
#pragma opt_propagation off

#pragma pop
void func_0202b950(u8 *);
u8 *func_0202c7d8(s32);

/* Queue selected battle actors' action entries and report blocked or unavailable participants. */
void func_020da2c8(u8 *actor) {
    u8 *participant;
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    s32 queueStatus;
    s8 slot;
    *(u16 *)(data_02160080 + 0x14) = 1;
    func_0202b950(actor);
    queueStatus = 0;
    for (slot = 0; slot < 9; slot++) {
        if (*(u16 *)(data_02160080 + 2 + slot * 2) != 0) {
            participant = func_0202c7d8(slot);
            if (participant != NULL && !(*(u32 *)(*(u8 **)(participant + 0x118) + 0x78) & 0x30)) {
                if (*(u32 *)(*(u8 **)(participant + BATTLE_ACTOR_ACTION_CONTEXT) + 0x24) == 0 || actor == participant) {
                    if (*(u32 *)(*(u8 **)(participant + 0x12c) + 0x10) & 2) {
                        u8 *actionEntry = func_02064cb8(*(u32 *)(participant + 0x11c), *(u16 *)(data_02160080 + 2 + slot * 2));
                        u8 *queuedAction = func_02026d70(participant, actionEntry, *(s32 *)actionContext);
                        if (participant == actor) queuedAction[0x12] |= 1;
                        *(u32 *)(*(u8 **)(participant + BATTLE_ACTOR_ACTION_CONTEXT) + 0x24) = 0;
                    }
                } else { queueStatus = 1; }
            } else { queueStatus = 3; break; }
        }
    }
    if (queueStatus == 0) { *(u32 *)(actionContext + 0x24) = 0x1771; return; }
    if (queueStatus == 3) *(u32 *)(actionContext + 0x24) = 0x1774;
}

void func_0202ba04(u8 *);
void func_020de4ec(void);
u8 *func_020defcc(u32);
u8 *func_02064cb8(u32, s32);
u8 *func_02065298(u32,u32,s32,s32,s32);
u8 *func_02026d70(u8 *,u8 *,s32);
void func_020de4b4(u8 *);
/* Queue the selected enemies' default actions and mark the initiating actor. */
void func_020da3e4(u8 *actor) {
    u8 *actionContext = *(u8 **)(actor + BATTLE_ACTOR_ACTION_CONTEXT);
    u8 *enemy;
    u8 slot;
    func_0202ba04(actor);
    *(u16 *)(data_02160080 + 0x42) = *(u16 *)(*(u8 **)(actionContext + 8) + 0x20);
    *(u16 *)(data_02160080 + 0x14) = 1;
    func_020de4ec();
    for (slot = 0; slot < 9; slot++) {
        u32 enemyId = *(u16 *)(data_02160080 + 0x24 + slot * 2);
        if (enemyId != 0) {
            enemy = func_020defcc(enemyId);
            if (enemy != NULL) {
                u8 *trick = func_02064cb8(*(u32 *)(enemy + 0x11c), 1);
                u8 *queuedAction;
                if (trick == NULL) trick = func_02065298(*(u32 *)(enemy + 0x11c), *(u16 *)(*(u8 **)(enemy + 0x118) + 0x4c), 1, 1, 0);
                (*(u8 **)(enemy + BATTLE_ACTOR_ACTION_CONTEXT))[0x74] = slot;
                queuedAction = func_02026d70(enemy, trick, 0);
                if (enemy == actor) queuedAction[0x12] |= 1;
                func_020de4b4(enemy);
                *(u32 *)(*(u8 **)(enemy + BATTLE_ACTOR_ACTION_CONTEXT) + 0x24) = 0;
            }
        }
    }
    func_020de4ec();
    *(u32 *)(actionContext + 0x24) = 0x1773;
}

/* Roll for a critical hit using the unit's bonuses and the supplied chance modifier. */
BOOL func_020da4f0(u8 *actor, s32 chanceBonus) {
    u8 *unit = *(u8 **)(actor + BATTLE_ACTOR_UNIT);
    s32 criticalChance;
    u32 randomState;
    u16 roll;
    if (*unit != 0) {
        criticalChance = 0;
    } else {
        criticalChance = *(s16 *)(unit + BATTLE_UNIT_STAT_BA) / BATTLE_CRITICAL_STAT_DIVISOR + *(s8 *)(unit + BATTLE_CRITICAL_UNIT_BONUS) + chanceBonus + BATTLE_CRITICAL_BASE_CHANCE;
    }
    if (criticalChance >= BATTLE_CRITICAL_CHANCE_LIMIT) {
        criticalChance = BATTLE_CRITICAL_MAX_CHANCE;
    }
    randomState = gLcgState[1] * gLcgState[0] + gLcgState[2];
    gLcgState[0] = randomState;
    roll = ((randomState >> 16) * 100) >> 16;
    return criticalChance >= roll;
}

/* Calculate damage modifiers and divide damage between the first and subsequent skill hits. */
void func_020da574(u8 *attacker,u8 *defender,u8 *skill,s32 *hitDamage,s32 damageType){
    register u8 *targetUnit=*(u8 **)(defender+BATTLE_ACTOR_UNIT);
    register s32 attack,defense,damage;
    s32 damagePercent;
    if(damageType == BATTLE_DAMAGE_PHYSICAL){
        s32 zero=0;
        attack=func_020db864(attacker,skill,zero);
        defense=func_020db864(defender,(void *)zero,BATTLE_STAT_DEF);
    }
    else if(damageType == BATTLE_DAMAGE_MAGICAL){
        attack=func_020db864(attacker,skill,BATTLE_STAT_MAG);
        defense=func_020db864(defender,0,BATTLE_STAT_MDF);
    }
    damagePercent=100;
    if((*(u8 **)(attacker+BATTLE_ACTOR_UNIT))[0]==0){
        void *skillEffects=*(void **)(skill+BATTLE_SKILL_EFFECTS);
        if(skillEffects&&targetUnit[0x3f]){
            u8 *typeBonusEffect=func_02023108(skillEffects);
            if(typeBonusEffect){
                switch(*(u16 *)typeBonusEffect){
                    case 0xd3:if(targetUnit[0x3f]!=1)break;
                    goto apply_type_bonus;
                    case 0xd4:if(targetUnit[0x3f]!=2)break;
                    apply_type_bonus:damagePercent=125+*(s16 *)(typeBonusEffect+2)*25;
                    break;
                    case 0xd5:if(targetUnit[0x3f]==3)damagePercent=125+*(s16 *)(typeBonusEffect+2)*25;
                    break;
                }
            }
        }
    }
    if(attack<0)attack=0;
    if(defense<0)defense=0;
    if(defense<attack)damage=((attack-defense)*damagePercent)/100;
    else if(defense>=attack)damage=1;
    {
        s32 one=1;
        if((*(u8 **)(attacker+BATTLE_ACTOR_UNIT))[0]==1){
            if(damageType == BATTLE_DAMAGE_PHYSICAL)damage=func_0202c668(attacker,0,damage);
            else if(damageType == BATTLE_DAMAGE_MAGICAL)damage=func_0202c668(attacker,one,damage);
            if(*(u32 *)(*(u8 **)(defender+BATTLE_ACTOR_UNIT)+0x78)&4)damage=(damage*125)/100;
        }
        else if((*(u8 **)(attacker+BATTLE_ACTOR_UNIT))[0]==0){
            if(damageType == BATTLE_DAMAGE_PHYSICAL)damage=func_0202c668(defender,0,damage);
            else if(damageType == BATTLE_DAMAGE_MAGICAL)damage=func_0202c668(defender,one,damage);
            if(*(u32 *)(*(u8 **)(defender+BATTLE_ACTOR_UNIT)+0x78)&4)damage=(damage*125)/100;
        }
        if((*(u8 **)(attacker+BATTLE_ACTOR_UNIT))[0]==1&&(*(u8 **)(defender+BATTLE_ACTOR_UNIT))[0]==0){
            s16 incomingBonus=*(s16 *)(*(u8 **)(defender+BATTLE_ACTOR_UNIT)+0xbc);
            if(incomingBonus)damage=(damage*(100+incomingBonus*25))/100;
        }
        hitDamage[BATTLE_DAMAGE_FIRST_HIT]=one;
        hitDamage[BATTLE_DAMAGE_LATER_HIT]=one;
        if(damage<2)return;
        if(skill[BATTLE_SKILL_HIT_COUNT]==1){
            hitDamage[BATTLE_DAMAGE_FIRST_HIT]=damage;
            return;
        }
        if(skill[BATTLE_SKILL_HIT_COUNT]>=2){
            hitDamage[BATTLE_DAMAGE_FIRST_HIT]=(damage*70)/100;
            hitDamage[BATTLE_DAMAGE_LATER_HIT]=((damage*30)/100)/(skill[BATTLE_SKILL_HIT_COUNT]-1);
        }
    }
}

/* Set the battle animation and mirror unit status bit 4 into the actor. */
void func_020da870(u8 *actor, s32 animationState, s32 unused) {
    *(u8 *)(actor + BATTLE_ANIMATION_FIELD_9C) = 0;
    actor_set_anim_state(actor, animationState, 0);
    if (*(u32 *)(*(u8 **)(actor + ACTOR_BATTLE_STATS) + ACTOR_BATTLE_STATUS_FLAGS) & BATTLE_UNIT_ANIMATION_STATUS_BIT4) {
        *(volatile s32 *)(actor + BATTLE_ANIMATION_STATUS_BIT4) = 1;
    } else {
        *(volatile s32 *)(actor + BATTLE_ANIMATION_STATUS_BIT4) = 0;
    }
}

void func_020da8a4(u8 *arg0) {
    u8 *p = *(u8 **)(arg0 + 0x118);
    *(s32 *)(arg0 + 0xf8) = (*(u32 *)(p + 0x78) & 0x10) ? 1 : 0;
}

void func_02030468(void *,s32);
s32 func_02030528(void *,s32);
void func_020e26f0(s32,s32,s32);
