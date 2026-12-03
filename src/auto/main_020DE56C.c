/* 14 functions from 0x020DE56C to 0x020DF56C (main), found by ds-decomp. */
#include "common.h"
typedef BattleTargetOrder TargetOrder;
extern const TargetOrder data_02144948,data_02144934,data_0214495c;
extern s32 func_0202c658(void *);
extern u8 *func_0202c920(u8);
extern u8 *data_02160244,*data_02160260;
extern u32 gLcgState[3];
static inline u16 RandomRange_020de56c(u16 max) {
 u32 *state=gLcgState;
 u32 value=state[1]*state[0]+state[2];
 state[0]=value;
 if(max==0)return (u16)(value>>16);
 else return (u16)(((value>>16)*max)>>16);
}
extern u8 *func_02032240(void);

extern u8 *func_0202c7d8(s32);
extern void *func_020de534(void *);
extern u8 *data_02160a6c;
extern u8 *data_02160a74;

void func_020220b0(u32, u32);
s32 func_02065c44(void *);
void *func_020de56c(void *);
void func_020df224(void *, u8 *);
void func_020e2788(u32);
void *func_020de56c(void *actorObject) {
    /* Reuse an eligible target, then choose by grid preference or random party member. */
    u8 *actor=actorObject;
    u8 *previousTarget=*(u8 **)(*(u8 **)(actor+BATTLE_ACTOR_ACTION_CONTEXT)+4);
    if(previousTarget && *(u32 *)(*(u8 **)(previousTarget+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return previousTarget;
    switch(**(u8 **)(actor+BATTLE_ACTOR_UNIT)){
        case 0:
        switch(func_0202c658(actor)){
            default:goto finish;
            case 9:{
                BattleTargetOrder slot9Order=data_02144948;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot9Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
            case 10:{
                BattleTargetOrder slot10Order=data_02144934;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot10Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
            case 11:{
                BattleTargetOrder slot11Order=data_0214495c;
                s32 targetIndex;
                for(targetIndex=0;targetIndex<9;targetIndex++){
                    u8 *candidate=func_0202c920(slot11Order.ids[targetIndex]);
                    if(candidate && *(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))return candidate;
                }
                break;
            }
        }
        previousTarget=0;
        finish:return previousTarget;
        case 1:{
            u8 *battleScene=data_02160a6c;
            s32 eligibleCount=0;
            u8 *candidate=*(u8 **)(battleScene+BATTLE_SCENE_ACTORS_AC);
            s32 targetIndex;
            u16 chosenIndex;
            while(candidate){
                if(*(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY))eligibleCount++;
                candidate=*(u8 **)(candidate+BATTLE_ACTOR_NEXT_AC);
            }
            if(eligibleCount==0)return 0;
            chosenIndex=0;
            if(eligibleCount!=1){
                chosenIndex=RandomRange_020de56c(eligibleCount);
            }
            candidate=*(u8 **)(battleScene+BATTLE_SCENE_ACTORS_AC);
            for(targetIndex=0;candidate;candidate=*(u8 **)(candidate+BATTLE_ACTOR_NEXT_AC)){
                if(*(u32 *)(*(u8 **)(candidate+BATTLE_ACTOR_UNIT)+BATTLE_UNIT_TARGET_ELIGIBILITY)){
                    if(chosenIndex==targetIndex)return candidate;
                    targetIndex++;
                }
            }
            break;
        }
    }
    return 0;
}

u8 *func_020de810(void) {
    u8 i;
    for (i = 0; i < 9; i++) {
        u8 *res = func_0202c7d8((s8)i);
        if (res != NULL) {
            return res;
        }
    }
    return NULL;
}

u8 *func_020de844(s32 arg0) {
    if (arg0 == 0) {
        u8 i = 0;
        do {
            u8 *res = func_0202c7d8((s8)(u8)(i + 9));
            if (res != NULL) {
                return res;
            }
            i++;
        } while (i < 3);
    }
    return NULL;
}

#pragma opt_propagation off
void func_020de888(void)
{
  u8 *node;
  u8 *info;
  u8 *base;
  u8 *obj;
  u8 *state;
  s32 index = 0;
  base = *((u8 **) data_02160244);
  node = func_02032240();
  while (node)
  {
    if (index == 0)
    {
      *((u8 **) ((base + 0x10) + (index * 4))) = node;
      obj = *((u8 **) node);
      base[0x38] = *(*((u8 **) (obj + 0x118)));
      info = *((u8 **) (node + 8));
      if (((info[0] == 4) && ((*((s32 *) (data_02160260 + 0x88))) == 0)) != 0)
      {
        s32 sum = 0;
        s32 other;
        u8 *root = data_02160a6c;
        u16 random;
        u8 *p = *((u8 **) (root + 0xac));
        while (p)
        {
          sum += *((s16 *) ((*((u8 **) (p + 0x118))) + 0xba));
          p = *((u8 **) (p + 0x16c));
        }
        other = 0;
        p = *((u8 **) (root + 0xb8));
        while (p)
        {
          other += *((s16 *) ((*((u8 **) (p + 0x118))) + 0xba));
          p = *((u8 **) (p + 0x174));
        }
        other /= *((u16 *) (root + 0xc0));
        {
          u32 tmp = ((gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2]) >> 16);
          random = (u16) ((tmp * 100) >> 16);
        }
        if ((((sum / 3) - (other * 5)) + 60) >= random)
        {
          *((u32 *) ((*((u8 **) (obj + 0x128))) + 0x18)) |= 4;
        }
      }
      if ((*((u16 *) (node + 0xe))) & 2)
      {
        return;
      }
      state = *((u8 **) (obj + 0x128));
      (*((s8 *) (state + 0x50)))++;
      *((u32 *) (state + 0x18)) |= 1;
      *((u32 *) (state + 0x18)) &= ~0x10;
      if (info[0] == 3)
      {
        *((u32 *) (state + 0x18)) |= 0x10;
      }
    }
    else
      if (index >= 1)
    {
      u8 *state2;
      s32 valid;
      s32 i;
      u8 kind;
      info = *((u8 **) node);
      obj = *((u8 **) (node + 8));
      kind = *(*((u8 **) (info + 0x118)));
      if (kind != base[0x38])
      {
        return;
      }
      if ((kind == 1) && (obj[0x14] == 1))
      {
        return;
      }
      if ((*((u16 *) (node + 0xe))) & 2)
      {
        return;
      }
      valid = 1;
      if (kind == 1)
      {
        for (i = 0; i < (*((s8 *) (base + 0x39))); i++)
        {
          if (info == (*(*((u8 ***) ((base + 0x10) + (i * 4))))))
          {
            valid = 0;
          }
        }
      }
      if (!valid)
      {
        return;
      }
      if (kind == base[0x38])
      {
        state2 = *((u8 **) (info + 0x128));
        (*((s8 *) (state2 + 0x50)))++;
        *((u32 *) (state2 + 0x18)) |= 1;
        *((u32 *) (state2 + 0x18)) &= ~0x10;
        if (obj[0] == 3)
        {
          *((u32 *) (state2 + 0x18)) |= 0x10;
        }
        (*((s8 *) (base + 0x39)))++;
        *((u8 **) ((base + 0x10) + (index * 4))) = node;
      }
    }
    index++;
    if (*((s8 *) (base + 0x39)) >= 10)
    {
      return;
    }
    node = *((u8 **) (node + 0x24));
  }
}
#pragma opt_propagation on
/* Build a 3x3(+sides) cell bitmask for a skill's AoE pattern around anchor cell. */
u32 func_020deaf0(u8 *skill, s32 cell, s32 side) {
    s32 neighbor;
    u32 mask = 1u << cell;
    if (skill == NULL) return 0;
    switch (skill[6]) {
    case BATTLE_AOE_COL:
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        neighbor = cell + 6;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_ROW_NEIGHBOR:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_PLUS:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_CUSTOM_BITS: {
        u16 i;
        u16 bits = *(u16 *)(skill + 0x38);
        for (i = 0; i < 12; i++) {
            if (bits & (1u << i)) mask |= 1u << i;
        }
        break;
    }
    case BATTLE_AOE_L_SHAPE:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell - 2;
        if (neighbor / 3 == (cell / 3) - 1 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_RING:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && cell - 3 >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3) mask |= 1u << neighbor;
        if (cell % 3 <= 1 && cell / 3 >= 1) mask |= 1u << (cell - 2);
        if (cell % 3 <= 1 && cell / 3 <= 1) mask |= 1u << (cell + 4);
        if (cell % 3 >= 1 && cell / 3 <= 1) mask |= 1u << (cell + 2);
        if (cell % 3 >= 1 && cell / 3 >= 1) mask |= 1u << (cell - 4);
        break;
    case BATTLE_AOE_FORWARD_FAN:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3 && cell + 3 < 9) mask |= 1u << neighbor;
        if (cell % 3 <= 1 && cell / 3 <= 1) mask |= 1u << (cell + 4);
        if (cell % 3 >= 1 && cell / 3 <= 1) mask |= 1u << (cell + 2);
        break;
    case BATTLE_AOE_SIDE:
        if (side == 0) mask |= 0xe00;
        else if (side == 1) mask |= 0x1ff;
        break;
    case BATTLE_AOE_RIGHT:
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3 && neighbor < 9) mask |= 1u << neighbor;
        break;
    case BATTLE_AOE_ENEMY_SIDE:
        mask |= 0xe00;
        break;
    case BATTLE_AOE_FULL_COL: {
        s32 q = cell % 3;
        if (q == 0) mask |= 0x49;
        else if (q == 1) mask |= 0x92;
        else if (q == 2) mask |= 0x124;
        break;
    }
    case BATTLE_AOE_FULL_ROW:
        if (cell / 3 == 0) mask |= 0x7;
        else if (cell / 3 == 1) mask |= 0x38;
        else if (cell / 3 == 2) mask |= 0x1c0;
        break;
    case BATTLE_AOE_TWO_ROWS:
        if (cell / 3 == 0) mask |= 0x3f;
        else mask |= 0x1f8;
        break;
    case BATTLE_AOE_CROSS:
        mask |= 1u << cell;
        neighbor = cell + 1;
        if (neighbor / 3 == cell / 3) mask |= 1u << neighbor;
        neighbor = cell - 1;
        if (neighbor / 3 == cell / 3 && neighbor >= 0) mask |= 1u << neighbor;
        neighbor = cell + 3;
        if (neighbor % 3 == cell % 3 && cell + 3 < 9) mask |= 1u << neighbor;
        neighbor = cell - 3;
        if (neighbor % 3 == cell % 3 && neighbor >= 0) mask |= 1u << neighbor;
        break;
    }
    return mask;
}

void *func_020defcc(u16 arg0) {
    u8 *root = data_02160a6c;
    u8 *node;
    if (root == NULL) {
        return NULL;
    }
    node = *(u8 **)(root + 0x70);
    while (node != NULL) {
        if (*(void **)(*(u8 **)(node + 0x118) + 0x70) != NULL) {
            if (*(u16 *)(node + 0x8c) == arg0) {
                if (func_020de534(node) == NULL) {
                    return node;
                }
            }
        }
        node = *(u8 **)(node + 0x13c);
    }
    return NULL;
}

BOOL func_020df03c(s32 arg0) {
    u8 *ptr = data_02160a74;
    volatile s16 *v = (volatile s16 *)(ptr + 0xae);
    if (arg0 == 0) {
        *v = *v + 0x10;
        if (*v <= 0x1e) {
            goto fail;
        }
        *v = 0x1e;
        return TRUE;
    }
    if (arg0 == 1) {
        *v = *v - 0x10;
        if (*v >= 0) {
            goto fail;
        }
        *v = 0;
        *(u32 *)(ptr + 0x58) &= ~0x2;
        *(u32 *)(ptr + 0x58) &= ~0x800;
        return TRUE;
    }
fail:
    return FALSE;
}

void func_020df0c0(void) {
    u8 **pp = &data_02160a74;
    u8 *base = *pp;
    *(s16 *)(base + 0xa4) = (s16)(*(s16 *)(base + 0xae) * 0x18 / 30 + 0x32);
    *(s16 *)(base + 0xa6) = (s16)(0x6 - *(s16 *)(base + 0xae) * 0x6 / 30);
    *(s16 *)(base + 0xaa) = (s16)(*(s16 *)(base + 0xae) * 0xb4 / 30);
    *(s16 *)(base + 0xac) = (s16)(*(s16 *)(base + 0xae) * 0x8e / 30);
}

void func_020df164(void) {
    u8 **pp = &data_02160a74;
    u8 *base = *pp;
    u8 *a;
    u8 *b;
    void *c;
    u32 *arr;
    *(s16 *)(base + 0xca) = -1;
    arr = **(u32 ***)(base + 0xa0);
    a = (u8 *)arr[0];
    b = (u8 *)arr[1];
    if (*(u8 *)(*(u8 **)(a + 0x118)) != 0) {
        return;
    }
    c = (void *)arr[2];
    if (b != NULL) {
        if (func_02065c44(c) == 0 && *(u8 *)(*(u8 **)(b + 0x118)) == 1) {
            arr[1] = (u32)a;
            return;
        }
        if (*(u8 *)(*(u8 **)(b + 0x118)) != 0) {
            return;
        }
        if (func_02065c44(c) == 0) {
            return;
        }
        arr[1] = (u32)func_020de56c(a);
    } else {
        if (func_02065c44(c) == 0) {
            arr[1] = (u32)a;
            return;
        }
        if (func_02065c44(c) == 0) {
            return;
        }
        arr[1] = (u32)func_020de56c(a);
    }
}

void func_020df224(void *arg0, u8 *arg1) {
    s16 delta;
    u8 *p;
    s16 max;
    if (arg1 != NULL && arg0 != NULL && *(s16 *)(arg1 + 0x1c) != 0) {
        delta = *(s16 *)(arg1 + 0x1c);
        p = *(u8 **)((u8 *)arg0 + 0x118);
        *(s16 *)(p + 0xc) += delta;
        p = *(u8 **)((u8 *)arg0 + 0x118);
        max = *(s16 *)(p + 0xe);
        if (*(s16 *)(p + 0xc) > max) {
            *(s16 *)(p + 0xc) = max;
        }
    }
}

void func_020df260(u8 *arg0, u8 *arg1) {
    u8 v;
    u8 *p;
    func_020df224(arg0, arg1);
    if (arg1[0] == 5) {
        func_020220b0(arg1[1], 1);
        return;
    }
    v = (u8)((s8)(*(s8 *)(arg1 + 0x1a) - 2));
    if (v > 1) {
        return;
    }
    p = *(u8 **)(arg0 + 0x118);
    *(s16 *)(p + 0x5a) += 100;
    p = *(u8 **)(arg0 + 0x118);
    if (*(s16 *)(p + 0x5a) <= 100) {
        return;
    }
    *(s16 *)(p + 0x5a) = 100;
    func_020e2788((s16)(1U << *(u16 *)(arg0 + 0x90)));
}

BOOL func_020df2ec(u8 *arg0, u8 *arg1) {
u8 v; u8 *p;
if(arg1[0]==5){if((u32)func_02022068(arg1[1])<1)return FALSE;func_020220b0(arg1[1],-1);return TRUE;}
v=(u8)(s8)(*(s8 *)(arg1+0x1a)-2);
if(v<=1){
u32 one=1;
p=*(u8 **)(arg0+0x118);
if(*(s16 *)(p+0x5a)<100)return FALSE;
*(s16 *)(p+0x5a)-=100;
((void (*)(u32,s32))func_020e2788)((s16)(one << *(u16 *)(arg0+0x90)),0);
return one;
}
return TRUE;
}

extern void func_020220b0(u32, u32);
extern void func_020e2788(u32);
s32 func_020df38c(s32 arg0, u32 arg1) {
    u8 *base = data_02160a74;
    if (arg0 == 0) {
        *(u32 *)(base + 0x144) = 0;
        goto end;
    }
    if (arg0 == 1) {
        *(u32 *)(base + 0x144) |= arg1;
        goto end;
    }
    if (arg0 == 2) {
        *(u32 *)(base + 0x144) &= ~arg1;
        goto end;
    }
    if (arg0 == 3) {
        if (*(u32 *)(base + 0x144) & arg1) {
            return 1;
        }
    }
end:
    return 0;
}

extern u8 *func_020ddb90(u16);
void func_020df3f4(u8 *arg0, s32 arg1) {
    u8 *node;
    u8 *other;

    if (arg1 == 0) {
        for (node = *(u8 **)(data_02160a6c + 0xac); node != NULL; node = *(u8 **)(node + 0x16c)) {
            *(u32 *)(node + 0x80) |= 2;
            other = func_020ddb90((u16)(*(u16 *)(node + 0x90) + 0x190));
            if (other != NULL) {
                *(u32 *)(other + 0x80) &= ~0x2000;
            }
        }
    } else if (arg1 == 1) {
        for (node = *(u8 **)(data_02160a6c + 0xac); node != NULL; node = *(u8 **)(node + 0x16c)) {
            if (arg0 != node) {
                *(u32 *)(node + 0x80) &= ~2;
                other = func_020ddb90((u16)(*(u16 *)(node + 0x90) + 0x190));
                if (other != NULL) {
                    *(u32 *)(other + 0x80) |= 0x2000;
                }
            }
        }
    } else if (arg1 == 2) {
        for (node = *(u8 **)(data_02160a6c + 0xac); node != NULL; node = *(u8 **)(node + 0x16c)) {
            *(u32 *)(node + 0x80) &= ~2;
            other = func_020ddb90((u16)(*(u16 *)(node + 0x90) + 0x190));
            if (other != NULL) {
                *(u32 *)(other + 0x80) |= 0x2000;
            }
        }
    } else if (arg1 == 3) {
        for (node = *(u8 **)(data_02160a6c + 0xac); node != NULL; node = *(u8 **)(node + 0x16c)) {
            other = func_020ddb90((u16)(*(u16 *)(node + 0x90) + 0x190));
            if (other != NULL) {
                *(u32 *)(other + 0x80) |= 0x2000;
            }
        }
    }
}

