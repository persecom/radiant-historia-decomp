#pragma push
#pragma optimization_level 3
#pragma opt_peephole off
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
            u8 *q = p + 0x100;
            *((s16 *) ((p + 0x100) + 0xce)) = ((*((s16 *) ((p + 0x100) + 0xee))) * 0x1c) + 0x57;
            *((s16 *) ((p + 0x100) + 0xc6)) = ((*((s16 *) ((p + 0x100) + 0xcc))) - (*((s16 *) ((p + 0x100) + 0xe0)))) / 40;
            *((s16 *) (q + 0xc8)) = ((*((s16 *) ((p + 0x100) + 0xce))) - ((*((s16 *) ((p + 0x100) + 0xe2))) + 28)) / 28;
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
                                    else
                if (!(p[0x1f3] & 2))
              {
                u16 *touch = data_02162908;
                u8 *q = p + 0x100;
                s32 dx = touch[0] - (*((s16 *) (q + 0xe0)));
                s32 dy = touch[1] - ((*((s16 *) (q + 0xe2))) + 28);
                s16 cx = dx / 40;
                s16 cy = dy / 28;
                if (((s16) ((cx * 5) + cy)) == (*((s16 *) (p + 0x1e8))))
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
            else
              if (!(p[0x1f3] & 2))
            {
              u8 *q = p + 0x100;
              u16 *touch = data_02162908;
              s32 dx = touch[0] - (*((s16 *) (q + 0xe0)));
              s32 dy = touch[1] - ((*((s16 *) (q + 0xe2))) + 28);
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
            if ((((s16) ((-(*((s16 *) (p + 0x1e0)))) / 40)) + 6) >= ((s16) (*((s16 *) (p + 0x1f8))))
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
            ty = data_02162908[1];
            extra = data_02162908[3];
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
          else
            if ((data_021626a8 & 0x100) && ((*((s32 *) (p + 0x230))) == 1))
