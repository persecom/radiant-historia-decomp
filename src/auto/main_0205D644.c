/* 5 functions from 0x0205D644 to 0x0205DF48 (main), found by ds-decomp. */
#include "common.h"
#include "battle_hit_effect.h"
extern u8 *data_02160244;
extern u8 *func_0205bad4(u8 *);
extern void func_020d3fe8(u8 *,u8 *,u8 *);
extern u32 func_020d3160(s32,u8,void *,u8);
extern void func_02030468(void *,s32);
extern void func_0210d27c();
void func_02031498(void);
u8 *func_02023108(u32);
u8 *func_02022558(void *,int);
void func_020d4e54(void *,void *,int);
void func_020d6048(int);
void func_020d9da8(int);
void func_020d9ea8(int,int);
extern void func_0206e7a0(s32,void *,void *,s32);
extern void func_020d9e1c(u8 *);
extern void func_020daefc(u8 *,u8 *,u8 *,s32,u8 *,s32,s32);
extern void func_02060110(u8 *,u8 *,u8 *,s32,u8 *);


extern u8 *data_02160a6c;
extern u32 func_0205bcb0(u8 *, u16);
extern void func_020d56d8(u8 *, s32, s32, s32);
extern void func_020d5fd0(u8 *);
extern void func_020d4eb8(u8 *);
extern s32 func_02032c14(u8 *, u8 *);
extern void func_020de0a8(u8 *);
extern void func_020db35c(u8 *, s32);
#pragma scheduling off
void func_0205d644(u8 *actor, char mode, char force)
{
  /* Resolve a skill's hits against its target list (script op 0xBE). */
  u8 *target;
  u8 *ctx = *((u8 **) (actor + 0x128));
  u8 *node;
  u8 *skill_info;
  u8 *skill_arg;
  u32 timing;
  unsigned int hit_count;
  int should_run = 0;
  u32 *manual_flag;
  int one = 1;
  if (mode == 0)
  {
    timing = func_0205bcb0(actor, (u16) (*((u32 *) (ctx + 0x34))));
    if (timing & 1)
    {
      should_run = one;
    }
  }
  else
    if (mode == 1)
  {
    should_run = one;
  }
  if (force)
  {
    *((s16 *) (ctx + 0x1c)) = 0;
  }
  if (should_run && ((*((s16 *) (ctx + 0x1c))) == 0))
  {
    *((s16 *) (ctx + 0x1c)) = one;
    data_02160244[0x16c] = 0;
    if (!(*((u32 *) (ctx + 0x30))))
    {
      func_02031498();
    }
    node = func_0205bad4(ctx);
    skill_info = *((u8 **) (ctx + 8));
    skill_arg = *((u8 **) (ctx + 12));
    func_020d3fe8(actor, node, skill_info);
    func_020d3160(1, (u8) (*((s16 *) (skill_info + 0x16))), skill_arg, (u8) (*((u16 *) (actor + 0x90))));
    if (((u16) func_020d3160(8, 0, 0, 0)) >= 2)
    {
      func_02030468(*((void **) (actor + 0x118)), 5);
    }
    hit_count = 0;
    while (node)
    {
      int did_counter = 0;
      target = *((u8 **) node);
      func_020d9e1c(target);
      if (!(*((u32 *) (ctx + 0x30))))
      {
        *((u16 *) (node + 4)) |= 16;
      }
      func_020daefc(actor, target, skill_info, did_counter, node, did_counter, force);
      *((u32 *) (target + 0x80)) |= 128;
      if (*((s16 *) (ctx + 0x90)))
      {
        func_0210d27c(*((s16 *) (ctx + 0x90)));
        *((s16 *) (ctx + 0x90)) = 0;
      }
      if (mode == 0)
      {
        if (data_02160244[0x14d] == 1)
        {
          if (hit_count == 0)
          {
            func_020d56d8(actor, (s32) target, 0, 1);
            func_020d56d8(actor, (s32) target, 0, 2);
          }
        }
        else
        {
          func_020d56d8(actor, (s32) target, 0, 1);
          func_020d56d8(actor, (s32) target, 0, 2);
        }
      }
      skip:
      if (!(*((u32 *) (ctx + 0x30))))
      {
        did_counter = 0;
        if (((((!((*((u16 *) (ctx + 0x1e))) & 8)) && ((*((u16 *) (node + 0x10))) == 0)) && ((*((s8 *) (skill_info + 0x1a))) == 0)) && (!((*((u32 *) ((*((u8 **) (target + 0x128))) + 0x18))) & 8))) && ((*((s32 *) ((*((u8 **) (target + 0x118))) + 4))) >= 1))
        {
          u8 *stats = *((u8 **) (target + 0x118));
          int amount;
          u8 *counter_skill = 0;
          amount = 1;
          u32 flags = *((u32 *) (stats + 0x8c));
          if (flags & 0x20)
          {
            counter_skill = func_02022558(*((void **) (stats + 0x60)), 166);
            did_counter = 1;
          }
          else
            if (flags & 0x200)
          {
            counter_skill = func_02022558(*((void **) (stats + 0x60)), 170);
            did_counter = 1;
          }
          else
            if (flags & 0x40)
          {
            u8 *item = func_02023108(*((u32 *) (skill_info + 0x2c)));
            if (item && ((*((u16 *) item)) == 211))
            {
              counter_skill = func_02022558(*((void **) ((*((u8 **) (target + 0x118))) + 0x60)), 167);
              did_counter = 1;
            }
          }
          else
            if (flags & 0x80)
          {
            u8 *item = func_02023108(*((u32 *) (skill_info + 0x2c)));
            if (item && ((*((u16 *) item)) == 212))
            {
              counter_skill = func_02022558(*((void **) ((*((u8 **) (target + 0x118))) + 0x60)), 168);
              did_counter = 1;
            }
          }
          else
            if (flags & 0x100)
          {
            u8 *item = func_02023108(*((u32 *) (skill_info + 0x2c)));
            if (item && ((*((u16 *) item)) == 213))
            {
              counter_skill = func_02022558(*((void **) ((*((u8 **) (target + 0x118))) + 0x60)), 169);
              did_counter = 1;
            }
          }
          if (did_counter)
          {
            u8 *party_actor;
            if (counter_skill)
            {
              amount = (*((s16 *) (counter_skill + 4))) + ((*((s32 *) (node + 8))) * ((*((s16 *) (counter_skill + 6))) / 100));
            }
            party_actor = *((u8 **) (data_02160a6c + 0xb8));
            while (party_actor)
            {
              if ((party_actor && (*((void **) (party_actor + 0x118)))) && ((*((s32 *) (party_actor + 0x1c0))) == 1))
              {
                break;
              }
              party_actor = *((u8 **) (party_actor + 0x174));
            }

            if (!party_actor)
            {
              if (!((*((u16 *) (ctx + 0x1e))) & 8))
              {
                func_020d4e54(target, actor, amount);
                ++(*((s8 *) (ctx + 0xac)));
                *((u16 *) (ctx + 0x1e)) |= 8;
              }
            }
            else
              if (party_actor == target)
            {
              if (!((*((u16 *) (ctx + 0x1e))) & 8))
              {
                func_020d4e54(target, actor, amount);
                ++(*((s8 *) (ctx + 0xac)));
                *((u16 *) (ctx + 0x1e)) |= 8;
              }
            }
            else
            {
              did_counter = 0;
            }
          }
        }
        if ((target && (did_counter == 0)) && ((*(*((u8 **) (target + 0x118)))) == 1))
        {
          if ((*((s8 *) (skill_info + 0x1a))) == 1)
          {
            func_02060110(target, skill_info, node, 1, ctx);
          }
          else
          {
            func_02060110(target, skill_info, node, 0, ctx);
          }
        }
      }

      hit_count = (u16)(hit_count + 1);
      node = *((u8 **) (node + 24));
    }

    manual_flag = (u32 *) (ctx + 0x30);
    if (mode == 0)
    {
      func_020d5fd0(actor);
    }
    if (!(*manual_flag))
    {
      if ((*((u16 *) (skill_arg + 0xe))) & 4)
      {
        *((u16 *) (ctx + 0x1e)) |= 0x20;
      }
      if (hit_count)
      {
        func_02030468(*((void **) (actor + 0x118)), 1);
      }
      *((u16 *) (ctx + 0x1e)) |= 0x40;
    }
    if (!(*manual_flag))
    {
      if (data_02160244[0x16c] & 1)
      {
        func_020d6048(70);
        data_02160244[0x16c] = 0;
        data_02160244[0x16d] = one;
      }
      else
        if (data_02160244[0x16c] & 2)
      {
        func_020d6048(72);
        data_02160244[0x16c] = 0;
        data_02160244[0x16d] = one;
      }
      else
        if (data_02160244[0x16c] & 4)
      {
        func_020d6048(71);
        data_02160244[0x16c] = 0;
        data_02160244[0x16d] = one;
      }
    }
    func_020d9da8(32);
    func_020d9ea8(8, 0);
  }
  data_02160244[0x14d] = 0;
  if ((mode == 0) && (timing & 2))
  {
    func_020d4eb8(actor);
  }
}
#pragma scheduling reset
    void func_0205db90(u8 *attacker,u8 *effectTarget,u16 hitMode,u16 effectKind) {
    /* Resolve the requested hit phase for every target, updating combo state and hit effects. */
    u8 effectParams[24];
    s32 effectPosition[3];
    u8 *defender;
    u8 *action=*(u8 **)(attacker+BATTLE_HIT_CONTEXT);
    u8 *hit,*skill;
    void *skillArgument;
    u16 targetCount;
    *(s16 *)(action+BATTLE_HIT_RESOLVED)=1;
    hit=func_0205bad4(action);
    skill=*(u8 **)(action+BATTLE_HIT_SKILL);
    skillArgument=*(void **)(action+BATTLE_HIT_SKILL_ARGUMENT);
    func_020d3fe8(attacker,hit,skill);
    func_020d3160(BATTLE_HIT_COMBO_ADD,(u8)*(s16 *)(skill+0x16),skillArgument,(u8)*(u16 *)(attacker+0x90));
    if((u16)func_020d3160(BATTLE_HIT_COMBO_COUNT,0,0,0)>=2)func_02030468(*(void **)(attacker+0x118),5);
    targetCount=0;
    while(hit) {
    defender=*(u8 **)hit;
    if(!*(u32 *)(action+BATTLE_HIT_MANUAL))*(u16 *)(hit+4)|=BATTLE_HIT_FIRST_FLAG;
    if(*(s16 *)(action+BATTLE_HIT_PENDING_SOUND) && targetCount==0) {
    func_0210d27c();*(s16 *)(action+BATTLE_HIT_PENDING_SOUND)=0;
    }
    if(defender==effectTarget && hitMode==BATTLE_HIT_MODE_ACCUMULATE && (effectKind==0 || effectKind==8)) {
    effectParams[12]=BATTLE_EFFECT_COPY_POSITION;
    *(u16 *)(effectParams+14)=0;effectParams[16]=0;effectParams[20]=0;
    *(s32 *)(effectParams)=0;*(s32 *)(effectParams+4)=0;*(s32 *)(effectParams+8)=0;
    effectPosition[0]=*(s32 *)effectTarget+*(s32 *)(action+BATTLE_HIT_EFFECT_X);
    effectPosition[1]=*(s32 *)(effectTarget+4)+*(s32 *)(action+BATTLE_HIT_EFFECT_Y);
    effectPosition[2]=*(s32 *)(effectTarget+8)+*(s32 *)(action+BATTLE_HIT_EFFECT_Z);
    func_0206e7a0(1,effectPosition,effectParams,0);
    }
    if(hitMode==BATTLE_HIT_MODE_NORMAL) {
    func_020d9e1c(defender);
    func_020daefc(attacker,defender,skill,0,hit,0,hitMode);
    *(u32 *)(defender+0x80)|=128;
    } else if(hitMode==BATTLE_HIT_MODE_ACCUMULATE) {
    func_020daefc(attacker,defender,skill,0,hit,0,hitMode);
    } else if(hitMode==BATTLE_HIT_MODE_APPLY_TOTAL) {
    func_020daefc(attacker,defender,skill,0,hit,0,hitMode);
    if(**(u8 **)(defender+0x118)==1)func_02060110(defender,skill,hit,1,action);
    *(s16 *)(defender+0x1c6)=0;
    }
    targetCount++;
    hit=*(u8 **)(hit+BATTLE_HIT_TARGET_NEXT);
    }
    if(!*(u32 *)(action+BATTLE_HIT_MANUAL) && targetCount)func_02030468(*(void **)(attacker+0x118),1);
    data_02160244[0x14d]=0;
    }

void func_0205de08(u8 *actor) {
    /* Run motion effects once at the trigger frame, then dispatch pending animation commands. */
    u8 *actionContext = *(u8 **)(actor + 0x128);
    u32 timingFlags = battle_get_animation_timing_flags(actor, (u16)*(u32 *)(actionContext + 0x34));
    if ((timingFlags & 1) && *(s16 *)(actionContext + 0x1c) == 0) {
        *(s16 *)(actionContext + 0x1c) = 1;
        func_020d56d8(actor, 0, 0, 1);
        func_020d5fd0(actor);
    }
    if (timingFlags & 2) {
        func_020d4eb8(actor);
    }
}

/* Count enabled units in the battle scene's B8 actor list. */
s16 func_0205de70(void) {
    s16 enabledCount = 0;
    u8 *actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT_OFFSET) + BATTLE_UNIT_STATUS_ENABLED) != 0) {
            enabledCount++;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
    return enabledCount;
}

void func_0205deb4(u8 *action) {
    /* Refresh defeat or idle state for active actors outside this action's target list, stopping at one survivor. */
    u8 *actor;
    if (func_0205de70() < 2) {
        return;
    }
    actor = *(u8 **)(data_02160a6c + BATTLE_SCENE_ACTORS_B8);
    while (actor != NULL) {
        if (*(u32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + ACTOR_ANIMATION_UNIT_ENABLED) != 0 && func_02032c14(action, actor) != 0) {
            if (*(s32 *)(*(u8 **)(actor + BATTLE_ACTOR_UNIT) + BATTLE_UNIT_HP) <= 0) {
                func_020db35c(actor, 0);
            } else {
                func_020de0a8(actor);
            }
        }
        if (func_0205de70() <= 1) {
            return;
        }
        actor = *(u8 **)(actor + BATTLE_ACTOR_NEXT_B8);
    }
}

