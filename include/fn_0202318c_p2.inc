      case 0x65:
      case 0x199:
      case 0x1a1:
      {
        s32 value;
        s32 cap;
        if (!(func_02022fb0((u8 *) arg1) && active))
        {
          break;
        }
        value = ((((*((s16 *) (((u8 *) arg1) + 6))) + (((*((s16 *) (((u8 *) src) + 0x2c))) * 150) / 100)) + ((*((s16 *) (((u8 *) src) + 0x34))) * 5)) * (((s32) ((u16) ((((gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2]) >> 16) * 4) >> 16))) + 98)) / 100;
        cap = *((s16 *) (((u8 *) arg1) + 8));
        if (value >= cap)
        {
          value = (cap * (((s32) ((u16) ((((gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2]) >> 16) * 4) >> 16))) + 98)) / 100;
        }
        else
        {
          value = (value * (((s32) ((u16) ((((gLcgState[0] = (gLcgState[1] * gLcgState[0]) + gLcgState[2]) >> 16) * 4) >> 16))) + 98)) / 100;
        }
        *((s32 *) (((u8 *) dst) + 4)) += value;
        if ((*((s32 *) (((u8 *) dst) + 8))) < (*((s32 *) (((u8 *) dst) + 4))))
        {
          *((s32 *) (((u8 *) dst) + 4)) = *((s32 *) (((u8 *) dst) + 8));
        }
        if (mode == 0)
        {
          if ((((u8 *) (*((u8 **) (((u8 *) b) + 0x118))))[0] == 0) && (b != a))
          {
            func_020de0a8(b);
          }
          func_020bfd78(0x80, 0x60, 1, 7, value, b, *((u16 *) (((u8 *) b) + 0x90)), 0);
        }
        break;
      }
      default:
        break;
      }
      return 0;
/* disabled helper leftover from func_0202318c frame experiments; not included by the build */
