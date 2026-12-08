/* leftover cleared; safe to delete this file */
#if 0
void func_020a18f8_UNUSED_EXTRACT(void)
{
  u8 *p = data_021600b0;
  s32 zero = 0;
  switch (*((u16 *) (p + 0xde)))
  {
    case 12:
    {
      s32 v0;
      s32 v1;
      *((u16 *) (p + 0x1a8)) += 1;
      if ((*((u16 *) (p + 0x1a8))) > 2)
      {
        func_020a1750(*((u16 *) (p + 0x1a6)));
        *((u16 *) (p + 0x1a8)) = zero;
      }
      v0 = (*(s32 *)(p + 0xd0)) + 1;
      v0 %= 10;
      *(s32 *)(p + 0xd0) = v0;
      v1 = (*(s32 *)(p + 0xd4)) + 1;
      v1 %= 10;
      *(s32 *)(p + 0xd4) = v1;
      return;
    }

    case 2:
    {
      s32 v = 4;
      if (func_0209f424(zero) == 0)
      {
        return;
      }
      func_020a1750(v);
      {
        if ((*((s16 *) (p + 0x1ec))) <= 4)
        {
          *((s16 *) (p + 0x1e0)) = zero;
          *((s16 *) (p + 0x1cc)) = ((*((s16 *) (p + 0x1ec))) * 0x28) + 0x19;
        }
        else
        {
          *((s16 *) (p + 0x1e0)) = ((*((s16 *) (p + 0x1ec))) - 3) * (v - 0x2c);
          *((s16 *) (p + 0x1cc)) = 0x91;
          if ((*((s16 *) (p + 0x1ec))) == 0x58)
          {
            *((s16 *) (p + 0x1e0)) = ((*((s16 *) (p + 0x1ec))) - 4) * (0x91 - 0xb9);
            *((s16 *) (p + 0x1cc)) = 0xb9;
          }
        }
        {
          u8 *q = p;
          *((s16 *) ((p + 0x100) + 0xce)) = ((*((s16 *) ((p + 0x100) + 0xee))) * 0x1c) + 0x57;
          *((s16 *) ((p + 0x100) + 0xc6)) = ((*((s16 *) ((p + 0x100) + 0xcc))) - (*((s16 *) ((p + 0x100) + 0xe0)))) / 40;
          *((s16 *) (q + 0x1c8)) = ((*((s16 *) ((p + 0x100) + 0xce))) - ((*((s16 *) ((p + 0x100) + 0xe2))) + 28)) / 28;
          p[0x1fa] = 3;
          if ((*((s16 *) ((p + 0x100) + 0xf8))) == 0x58)
          {
            p[0x1fa] = 4;
          }
          *((u16 *) ((p + 0x100) + 0xe8)) = zero;
        }
      }
      return;
    }

    case 5:
      if (func_0209f424(1) == 0)
    {
      return;
    }
      func_020a1750(zero);
      return;

    case 4:
    {
      s8 *fp = (s8 *) p;
      volatile u16 pos[4];
      s32 flag = 1;
      s32 x6 = zero;
      s32 x7 = zero;
      s32 moved = zero;
      s16 ix = zero;
      s16 iy = zero;
      fp[0x21e] &= ~2;
      if (data_021626b0[0] & 2)
      {
        fp[0x21e] |= 2;
        func_020a25fc(1, 1);
        func_020a18c8(5);
        func_0210d27c(5);
        return;
      }
      if (data_02162908[2] != 0)
      {
        if (func_020a2754(0xe8, -10, 30, 30) == 1)
        {
          fp[0x21e] |= 2;
          func_020a25fc(1, 1);
          func_020a18c8(5);
          func_0210d27c(5);
          return;
        }
        fp[0x212] &= ~2;
        if ((fp[0x212] & 1) != 0)
        {
          if (func_020a2754(0xa3, 0x9c, 0x50, 0x14) == 1)
          {
            fp[0x212] |= 2;
            flag = zero;
          }
          else if (!(p[0x1f3] & 2))
          {
            u16 *touch = data_02162908;
            u8 *q = p;
            s32 dx = touch[0] - (*((s16 *) (q + 0x1e0)));
            s32 dy = touch[1] - ((*((s16 *) (q + 0x1e2))) + 28);
            s16 cy = dy / 28;
            s16 cx = dx / 40;
            s16 idx = (cx * 5) + cy;
            if (idx == (*((s16 *) (p + 0x1e8))))
            {
              fp[0x212] |= 2;
              flag = zero;
            }
          }
        }
        if ((fp[0x206] & 1) != 0)
        {
          if (func_02064b84(0xa3, 0xae, 0x50, 0x14) != 0)
          {
            fp[0x206] |= 4;
          }
          else if (!(p[0x1f3] & 2))
          {
            u8 *q = p;
            u16 *touch = data_02162908;
            s32 dx = touch[0] - (*((s16 *) (q + 0x1e0)));
            s32 dy = touch[1] - ((*((s16 *) (q + 0x1e2))) + 28);
            s16 cy = dy / 28;
            s16 cx = dx / 40;
            s16 idx = (cx * 5) + cy;
            if (idx == (*((s16 *) (p + 0x1e8))))
            {
              fp[0x206] |= 4;
              flag = zero;
            }
          }
        }
        fp[0x22a] &= ~2;
        if (((*((s32 *) (p + 0x224))) == 1) && (func_020a2754(0xa, 0x50, 0xe, 0xe) == 1))
        {
          fp[0x22a] |= 2;
          flag = zero;
        }
        fp[0x236] &= ~2;
        if (((*((s32 *) (p + 0x230))) == 1) && (func_020a2754(0xe9, 0x50, 0xe, 0xe) == 1))
        {
          fp[0x236] |= 2;
          flag = zero;
        }
      }
      else
      {
        p[0x1f3] &= ~2;
        if ((fp[0x212] & 2) != 0)
        {
          fp[0x212] &= ~2;
          x7 = flag;
          flag = zero;
        }
        if ((fp[0x22a] & 2) != 0)
        {
          *((s16 *) (p + 0x1e0)) += 0xc8;
          if ((*((s16 *) (p + 0x1e0))) > 0)
          {
            *((s16 *) (p + 0x1e0)) = zero;
          }
          flag = zero;
          fp[0x22a] &= ~2;
          func_0210d27c(2);
        }
        if ((fp[0x236] & 2) != 0)
        {
          *((s16 *) (p + 0x1e0)) -= 0xc8;
          if ((((s16) ((-(*((s16 *) (p + 0x1e0)))) / 40)) + 6) >= ((s16) (*((s16 *) (p + 0x1f8)))))
          {
            *((s16 *) (p + 0x1e0)) = ((s16) ((*((s16 *) (p + 0x1f8))) - ((s8) p[0x1fa]))) * (-40);
          }
          flag = 0;
          fp[0x236] &= ~2;
          func_0210d27c(2);
        }
      }
      if (((flag == 1) && ((fp[0x212] & 1) != 0)) && (data_021626a8 & 0x800))
      {
        fp[0x212] |= 4;
        flag = zero;
        x7 = 1;
      }
      fp[0x206] &= ~2;
      if (((fp[0x206] & 1) != 0) && ((data_021626b0[0] & 1) || (fp[0x206] & 4)))
      {
        fp[0x206] |= 2;
        func_020a25fc(1, 0x10);
        func_020a18c8(6);
        flag = zero;
        func_0210d27c(0xb);
      }
      fp[0x206] &= ~4;
      {
        s32 sound;
        u16 touchState;
        u16 tx;
        u16 ty;
        u16 extra;
        if (flag != 1)
        {
          goto selection;
        }
        touchState = data_02162908[2];
        tx = data_02162908[0];
        pos[0] = tx;
        pos[2] = touchState;
        ty = data_02162908[1];
        extra = data_02162908[3];
        pos[1] = ty;
        pos[3] = extra;
        if (touchState == 1)
        {
          p[0x1f3] |= 2;
          ix = (s16) tx;
          iy = (s16) ty;
          x6 = 1;
        }
        else if ((data_021626a8 & 0x100) && ((*((s32 *) (p + 0x230))) == 1))
        {
          *((s16 *) (p + 0x1e0)) -= 0xc8;
          if ((((s16) ((-(*((s16 *) (p + 0x1e0)))) / 40)) + 6) >= ((s16) (*((s16 *) (p + 0x1f8)))))
          {
            *((s16 *) (p + 0x1e0)) = ((s16) ((*((s16 *) (p + 0x1f8))) - ((s8) p[0x1fa]))) * (-40);
          }
          sound = 2;
          fp[0x236] |= 4;
          goto scroll_sound;
        }
        else if ((data_021626a8 & 0x200) && ((*((s32 *) (p + 0x224))) == 1))
        {
          *((s16 *) (p + 0x1e0)) += 0xc8;
          if ((*((s16 *) (p + 0x1e0))) > 0)
          {
            *((s16 *) (p + 0x1e0)) = zero;
          }
          sound = 2;
          fp[0x22a] |= 4;
          scroll_sound:
          func_0210d27c(sound);
        }
        else
        {
          s16 oldx = *((s16 *) (p + 0x1cc));
          s16 oldy = *((s16 *) (p + 0x1ce));
          u16 keys = data_021626b0[0];
          ix = oldx;
          iy = oldy;
          if (keys & 0x10)
          {
            x6 = 1;
            moved = x6;
            ix = oldx + p[0x238];
          }
          if (keys & 0x20)
          {
            x6 = 1;
            moved = x6;
            ix = oldx - p[0x238];
          }
          if (keys & 0x40)
          {
            x6 = 1;
            moved = x6;
            iy = oldy - p[0x238];
          }
          if (keys & 0x80)
          {
            x6 = 1;
            moved = x6;
            iy = oldy + p[0x238];
          }
        }
      }
      if (moved == 1)
      {
        p[0x239] = (p[0x239] + 1) & 0xff;
        if (p[0x239] >= 0x1e)
        {
          p[0x238] = (p[0x238] + 1) & 0xff;
          p[0x239] = zero;
          if (p[0x238] >= 0xf)
          {
            p[0x238] = 0xf;
          }
        }
      }
      else
      {
        p[0x239] = zero;
        p[0x238] = 8;
      }
      if (func_020a2664(ix, iy, x6) == 0)
      {
        s32 a[2];
        s32 b[2];
        a[0] = *((s16 *) (p + 0x1cc));
        a[1] = *((s16 *) (p + 0x1ce));
        b[0] = ix;
        b[1] = iy;
        if (func_0210c28c(a, b) <= 2)
        {
          ix = *((s16 *) (p + 0x1cc));
          iy = *((s16 *) (p + 0x1ce));
        }
        *((s16 *) (p + 0x1cc)) = ix;
        *((s16 *) (p + 0x1ce)) = iy;
        if ((iy >= 0x12) && (iy <= 0x9e))
        {
          *((s16 *) (p + 0x1c6)) = ((*((s16 *) (p + 0x1cc))) - (*((s16 *) (p + 0x1e0)))) / 40;
          *((s16 *) (p + 0x1c8)) = ((*((s16 *) (p + 0x1ce))) - ((*((s16 *) (p + 0x1e2))) + 28)) / 28;
        }
      }
      if ((*((s16 *) (p + 0x1ce))) < 4)
      {
        *((s16 *) (p + 0x1ce)) = 4;
      }
      else if ((*((s16 *) (p + 0x1ce))) > 0xbc)
      {
        *((s16 *) (p + 0x1ce)) = 0xbc;
      }
      if ((*((s16 *) (p + 0x1cc))) < 0x20)
      {
        *((s16 *) (p + 0x1cc)) = 0x20;
      }
      else if ((*((s16 *) (p + 0x1ce))) > 0xe6)
      {
        *((s16 *) (p + 0x1cc)) = 0xe6;
      }
      if (((*((s16 *) (p + 0x1ce))) >= 0x12) && ((*((s16 *) (p + 0x1ce))) <= 0x9e))
      {
        *((s16 *) (p + 0x1c6)) = ((*((s16 *) (p + 0x1cc))) - (*((s16 *) (p + 0x1e0)))) / 40;
        *((s16 *) (p + 0x1c8)) = ((*((s16 *) (p + 0x1ce))) - ((*((s16 *) (p + 0x1e2))) + 28)) / 28;
      }
      if ((*((s32 *) (p + 0x224))) == 1)
      {
        func_02064b84(0xa, 0x50, 0xe, 0xe);
      }
      selection:
      {
        s16 val;
        s32 idx;
        s32 off;
        s32 changed = zero;
        u8 *types;
        u8 *entry;
        idx = (*((s16 *) (p + 0x1c8))) + ((*((s16 *) (p + 0x1c6))) * 5);
        val = idx;
        off = val * 40;
        entry = p + off;
        *((u32 *) (p + 0x200)) = zero;
        *((u32 *) (p + 0x20c)) = zero;
        *((s16 *) ((p + 0x24e) + off)) &= ~0x100;
        if (!((*((s16 *) ((p + 0x24e) + off))) & 0x40))
        {
          return;
        }
        types = p + 0x23a;
        if (func_020a1734(types[off]) != 1)
        {
          return;
        }
        if ((*((s16 *) ((p + 0x254) + off))) != 0)
        {
          *((u32 *) (p + 0x20c)) = 1;
        }
        if (x7 == 1)
        {
          s8 v = *((s8 *) (p + 0x1e6));
          if (v == 2)
          {
            p[0x1e6] = zero;
          }
          else
          {
            entry = p + off;
            s32 vv = v + 1;
            if ((*((s16 *) ((entry + 0x250) + (vv * 4)))) != 0)
            {
              p[0x1e6] = vv;
            }
            else
            {
              p[0x1e6] = zero;
            }
          }
          changed = 1;
          func_0210d27c(0xb);
        }
        if ((*((s16 *) (p + 0x1e8))) != val)
        {
          *((s16 *) (p + 0x1e8)) = val;
          changed = 1;
          p[0x1e6] = zero;
        }
        if (changed == 1)
        {
          s8 v = *((s8 *) (p + 0x1e6));
          s32 v2 = v * 2;
          u16 *items = (u16 *) ((p + 0x250) + off);
          entry = p + off;
          func_0209ebec(entry[0x248], *((u16 *) (entry + 0x24a)), items[v2], *((s8 *) ((entry + 0x25c) + v2)), items[v2 + 1]);
        }
        if (((u8) ((s8) ((*((s8 *) (types + off))) - 1))) > 1)
        {
          return;
        }
        *((s16 *) (data_021600b0 + 0xc0)) = *((s16 *) ((p + 0x24c) + off));
        *((u32 *) (p + 0x200)) = 1;
      }

      return;
    }

    case 6:
    {
      u8 *obj;
      func_0210eb98(data_02148aa8, *((s16 *) (p + 0xc0)));
      obj = func_020f57e8();
      {
        u8 *entry = p + ((*((s16 *) (p + 0x1e8))) * 40);
        data_02160124 = func_020a27a8(entry[0x248]);
      }
      *((u32 *) (p + 0x200)) = zero;
      *((u32 *) (p + 0x20c)) = zero;
      if (obj == NULL)
      {
        func_020a1750(4);
      }
      else
      {
        obj[0x1c1] = 5;
        func_020a1750(1);
      }
      return;
    }

  }

}
/* cleared: temp compile extract leftover */
#pragma optimization_level 3
#pragma opt_lifetimes on
#pragma opt_coalescing on
#pragma opt_dead_code off
void func_020a18f8(void)
{
  u8 *p = data_021600b0;
  s32 zero = 0;
  switch (*((u16 *) (p + 0xde)))
  {
    case 12:
    {
      s32 v0;
      s32 v1;
      *((u16 *) (p + 0x1a8)) += 1;
      if ((*((u16 *) (p + 0x1a8))) > 2)
      {
        func_020a1750(*((u16 *) (p + 0x1a6)));
        *((u16 *) (p + 0x1a8)) = zero;
      }
      v0 = (*(s32 *)(p + 0xd0)) + 1;
      v0 %= 10;
      *(s32 *)(p + 0xd0) = v0;
      v1 = (*(s32 *)(p + 0xd4)) + 1;
      v1 %= 10;
      *(s32 *)(p + 0xd4) = v1;
      return;
    }
    case 2:
    {
      s32 v = 4;
      if (func_0209f424(zero) == 0) return;
      func_020a1750(v);
      {
        if ((*((s16 *) (p + 0x1ec))) <= 4)
        {
          *((s16 *) (p + 0x1e0)) = zero;
          *((s16 *) (p + 0x1cc)) = ((*((s16 *) (p + 0x1ec))) * 0x28) + 0x19;
        }
        else
        {
          *((s16 *) (p + 0x1e0)) = ((*((s16 *) (p + 0x1ec))) - 3) * (v - 0x2c);
          *((s16 *) (p + 0x1cc)) = 0x91;
          if ((*((s16 *) (p + 0x1ec))) == 0x58)
          {
            *((s16 *) (p + 0x1e0)) = ((*((s16 *) (p + 0x1ec))) - 4) * (0x91 - 0xb9);
            *((s16 *) (p + 0x1cc)) = 0xb9;
          }
        }
        {
          u8 *q = p;
          *((s16 *) ((p + 0x100) + 0xce)) = ((*((s16 *) ((p + 0x100) + 0xee))) * 0x1c) + 0x57;
          *((s16 *) ((p + 0x100) + 0xc6)) = ((*((s16 *) ((p + 0x100) + 0xcc))) - (*((s16 *) ((p + 0x100) + 0xe0)))) / 40;
          *((s16 *) (q + 0x1c8)) = ((*((s16 *) ((p + 0x100) + 0xce))) - ((*((s16 *) ((p + 0x100) + 0xe2))) + 28)) / 28;
          p[0x1fa] = 3;
          if ((*((s16 *) ((p + 0x100) + 0xf8))) == 0x58) p[0x1fa] = 4;
          *((u16 *) ((p + 0x100) + 0xe8)) = zero;
        }
      }
      return;
    }
    case 5:
      if (func_0209f424(1) == 0) return;
      func_020a1750(zero);
      return;
    case 4:
    {
      s8 *fp = (s8 *) p;
      volatile u16 pos[4];
      s32 flag = 1;
      s32 x6 = zero;
      s32 x7 = zero;
      s32 moved = zero;
      s16 ix = zero;
      s16 iy = zero;
      fp[0x21e] &= ~2;
      if (data_021626b0[0] & 2)
      {
        fp[0x21e] |= 2;
        func_020a25fc(1, 1);
        func_020a18c8(5);
        func_0210d27c(5);
        return;
      }
      if (data_02162908[2] != 0)
      {
        if (func_020a2754(0xe8, -10, 30, 30) == 1)
        {
          fp[0x21e] |= 2;
          func_020a25fc(1, 1);
          func_020a18c8(5);
          func_0210d27c(5);
          return;
        }
        fp[0x212] &= ~2;
        if ((fp[0x212] & 1) != 0)
        {
          if (func_020a2754(0xa3, 0x9c, 0x50, 0x14) == 1)
          {
            fp[0x212] |= 2;
            flag = zero;
          }
          else if (!(p[0x1f3] & 2))
          {
            u16 *touch = data_02162908;
            u8 *q = p;
            s32 dx = touch[0] - (*((s16 *) (q + 0x1e0)));
            s32 dy = touch[1] - ((*((s16 *) (q + 0x1e2))) + 28);
            s16 cy = dy / 28;
            s16 cx = dx / 40;
            s16 idx = (cx * 5) + cy;
            if (idx == (*((s16 *) (p + 0x1e8))))
            {
              fp[0x212] |= 2;
              flag = zero;
            }
          }
        }
        if ((fp[0x206] & 1) != 0)
        {
          if (func_02064b84(0xa3, 0xae, 0x50, 0x14) != 0)
          {
            fp[0x206] |= 4;
          }
          else if (!(p[0x1f3] & 2))
          {
            u8 *q = p;
            u16 *touch = data_02162908;
            s32 dx = touch[0] - (*((s16 *) (q + 0x1e0)));
            s32 dy = touch[1] - ((*((s16 *) (q + 0x1e2))) + 28);
            s16 cy = dy / 28;
            s16 cx = dx / 40;
            s16 idx = (cx * 5) + cy;
            if (idx == (*((s16 *) (p + 0x1e8))))
            {
              fp[0x206] |= 4;
              flag = zero;
            }
          }
        }
        fp[0x22a] &= ~2;
        if (((*((s32 *) (p + 0x224))) == 1) && (func_020a2754(0xa, 0x50, 0xe, 0xe) == 1))
        {
          fp[0x22a] |= 2;
          flag = zero;
        }
        fp[0x236] &= ~2;
        if (((*((s32 *) (p + 0x230))) == 1) && (func_020a2754(0xe9, 0x50, 0xe, 0xe) == 1))
        {
          fp[0x236] |= 2;
          flag = zero;
        }
      }
      else
      {
        p[0x1f3] &= ~2;
        if ((fp[0x212] & 2) != 0)
        {
          fp[0x212] &= ~2;
          x7 = flag;
          flag = zero;
        }
        if ((fp[0x22a] & 2) != 0)
        {
          *((s16 *) (p + 0x1e0)) += 0xc8;
          if ((*((s16 *) (p + 0x1e0))) > 0) *((s16 *) (p + 0x1e0)) = zero;
          flag = zero;
          fp[0x22a] &= ~2;
          func_0210d27c(2);
        }
        if ((fp[0x236] & 2) != 0)
        {
          *((s16 *) (p + 0x1e0)) -= 0xc8;
          if ((((s16) ((-(*((s16 *) (p + 0x1e0)))) / 40)) + 6) >= ((s16) (*((s16 *) (p + 0x1f8)))))
          {
            *((s16 *) (p + 0x1e0)) = ((s16) ((*((s16 *) (p + 0x1f8))) - ((s8) p[0x1fa]))) * (-40);
          }
          flag = 0;
          fp[0x236] &= ~2;
          func_0210d27c(2);
        }
      }
      if (((flag == 1) && ((fp[0x212] & 1) != 0)) && (data_021626a8 & 0x800))
      {
        fp[0x212] |= 4;
        flag = zero;
        x7 = 1;
      }
      fp[0x206] &= ~2;
      if (((fp[0x206] & 1) != 0) && ((data_021626b0[0] & 1) || (fp[0x206] & 4)))
      {
        fp[0x206] |= 2;
        func_020a25fc(1, 0x10);
        func_020a18c8(6);
        flag = zero;
        func_0210d27c(0xb);
      }
      fp[0x206] &= ~4;
      {
        s32 sound;
        u16 touchState;
        u16 tx;
        u16 ty;
        u16 extra;
        if (flag != 1) goto selection;
        {
          u16 *touch = data_02162908;
          touchState = touch[2];
          tx = touch[0];
          ty = touch[1];
          extra = touch[3];
        }
        pos[0] = tx;
        pos[1] = ty;
        pos[2] = touchState;
        pos[3] = extra;
        if (touchState == 1)
        {
          p[0x1f3] |= 2;
          ix = (s16) tx;
          iy = (s16) ty;
          x6 = 1;
        }
        else if ((data_021626a8 & 0x100) && ((*((s32 *) (p + 0x230))) == 1))
        {
          *((s16 *) (p + 0x1e0)) -= 0xc8;
          if ((((s16) ((-(*((s16 *) (p + 0x1e0)))) / 40)) + 6) >= ((s16) (*((s16 *) (p + 0x1f8)))))
          {
            *((s16 *) (p + 0x1e0)) = ((s16) ((*((s16 *) (p + 0x1f8))) - ((s8) p[0x1fa]))) * (-40);
          }
          sound = 2;
          fp[0x236] |= 4;
          goto scroll_sound;
        }
        else if ((data_021626a8 & 0x200) && ((*((s32 *) (p + 0x224))) == 1))
        {
          *((s16 *) (p + 0x1e0)) += 0xc8;
          if ((*((s16 *) (p + 0x1e0))) > 0) *((s16 *) (p + 0x1e0)) = zero;
          sound = 2;
          fp[0x22a] |= 4;
          scroll_sound:
          func_0210d27c(sound);
        }
        else
        {
          s16 oldx = *((s16 *) (p + 0x1cc));
          s16 oldy = *((s16 *) (p + 0x1ce));
          u16 keys = data_021626b0[0];
          ix = oldx;
          iy = oldy;
          if (keys & 0x10) { x6 = 1; moved = x6; ix = oldx + p[0x238]; }
          if (keys & 0x20) { x6 = 1; moved = x6; ix = oldx - p[0x238]; }
          if (keys & 0x40) { x6 = 1; moved = x6; iy = oldy - p[0x238]; }
          if (keys & 0x80) { x6 = 1; moved = x6; iy = oldy + p[0x238]; }
        }
      }
      if (moved == 1)
      {
        p[0x239] = (p[0x239] + 1) & 0xff;
        if (p[0x239] >= 0x1e)
        {
          p[0x238] = (p[0x238] + 1) & 0xff;
          p[0x239] = zero;
          if (p[0x238] >= 0xf) p[0x238] = 0xf;
        }
      }
      else
      {
        p[0x239] = zero;
        p[0x238] = 8;
      }
      if (func_020a2664(ix, iy, x6) == 0)
      {
        s32 a[2];
        s32 b[2];
        a[0] = *((s16 *) (p + 0x1cc));
        a[1] = *((s16 *) (p + 0x1ce));
        b[0] = ix;
        b[1] = iy;
        if (func_0210c28c(a, b) <= 2)
        {
          ix = *((s16 *) (p + 0x1cc));
          iy = *((s16 *) (p + 0x1ce));
        }
        *((s16 *) (p + 0x1cc)) = ix;
        *((s16 *) (p + 0x1ce)) = iy;
        if ((iy >= 0x12) && (iy <= 0x9e))
        {
          *((s16 *) (p + 0x1c6)) = ((*((s16 *) (p + 0x1cc))) - (*((s16 *) (p + 0x1e0)))) / 40;
          *((s16 *) (p + 0x1c8)) = ((*((s16 *) (p + 0x1ce))) - ((*((s16 *) (p + 0x1e2))) + 28)) / 28;
        }
      }
      if ((*((s16 *) (p + 0x1ce))) < 4) *((s16 *) (p + 0x1ce)) = 4;
      else if ((*((s16 *) (p + 0x1ce))) > 0xbc) *((s16 *) (p + 0x1ce)) = 0xbc;
      if ((*((s16 *) (p + 0x1cc))) < 0x20) *((s16 *) (p + 0x1cc)) = 0x20;
      else if ((*((s16 *) (p + 0x1ce))) > 0xe6) *((s16 *) (p + 0x1cc)) = 0xe6;
      if (((*((s16 *) (p + 0x1ce))) >= 0x12) && ((*((s16 *) (p + 0x1ce))) <= 0x9e))
      {
        *((s16 *) (p + 0x1c6)) = ((*((s16 *) (p + 0x1cc))) - (*((s16 *) (p + 0x1e0)))) / 40;
        *((s16 *) (p + 0x1c8)) = ((*((s16 *) (p + 0x1ce))) - ((*((s16 *) (p + 0x1e2))) + 28)) / 28;
      }
      if ((*((s32 *) (p + 0x224))) == 1) func_02064b84(0xa, 0x50, 0xe, 0xe);
      selection:
      {
        s16 val;
        s32 idx;
        s32 off;
        s32 changed = zero;
        u8 *types;
        u8 *entry;
        idx = (*((s16 *) (p + 0x1c8))) + ((*((s16 *) (p + 0x1c6))) * 5);
        val = idx;
        off = val * 40;
        entry = p + off;
        *((u32 *) (p + 0x200)) = zero;
        *((u32 *) (p + 0x20c)) = zero;
        *((s16 *) ((p + 0x24e) + off)) &= ~0x100;
        if (!((*((s16 *) ((p + 0x24e) + off))) & 0x40)) return;
        types = p + 0x23a;
        if (func_020a1734(types[off]) != 1) return;
        if ((*((s16 *) ((p + 0x254) + off))) != 0) *((u32 *) (p + 0x20c)) = 1;
        if (x7 == 1)
        {
          s8 v = *((s8 *) (p + 0x1e6));
          if (v == 2) p[0x1e6] = zero;
          else
          {
            entry = p + off;
            s32 vv = v + 1;
            if ((*((s16 *) ((entry + 0x250) + (vv * 4)))) != 0) p[0x1e6] = vv;
            else p[0x1e6] = zero;
          }
          changed = 1;
          func_0210d27c(0xb);
        }
        if ((*((s16 *) (p + 0x1e8))) != val)
        {
          *((s16 *) (p + 0x1e8)) = val;
          changed = 1;
          p[0x1e6] = zero;
        }
        if (changed == 1)
        {
          s8 v = *((s8 *) (p + 0x1e6));
          s32 v2 = v * 2;
          u16 *items = (u16 *) ((p + 0x250) + off);
          entry = p + off;
          func_0209ebec(entry[0x248], *((u16 *) (entry + 0x24a)), items[v2], *((s8 *) ((entry + 0x25c) + v2)), items[v2 + 1]);
        }
        if (((u8) ((s8) ((*((s8 *) (types + off))) - 1))) > 1) return;
        *((s16 *) (data_021600b0 + 0xc0)) = *((s16 *) ((p + 0x24c) + off));
        *((u32 *) (p + 0x200)) = 1;
      }
      return;
    }
    case 6:
    {
      u8 *obj;
      func_0210eb98(data_02148aa8, *((s16 *) (p + 0xc0)));
      obj = func_020f57e8();
      {
        u8 *entry = p + ((*((s16 *) (p + 0x1e8))) * 40);
        data_02160124 = func_020a27a8(entry[0x248]);
      }
      *((u32 *) (p + 0x200)) = zero;
      *((u32 *) (p + 0x20c)) = zero;
      if (obj == NULL) func_020a1750(4);
      else { obj[0x1c1] = 5; func_020a1750(1); }
      return;
    }
  }
}
