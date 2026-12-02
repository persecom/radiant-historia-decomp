      case 0x9f: {
          u8 * node;
          if((func_02022fb0((u8 *)arg1)&&active)){node=(*(u8 **)((u8 *)(a)+(0x118)));result=(*(s16 *)((u8 *)(arg1)+(6)));if(result>=(*(s32 *)((u8 *)(node)+(4))))result=(*(s32 *)((u8 *)(node)+(4)))-1;(*(s32 *)((u8 *)(node)+(4)))-=result;func_020bfd78(0x80,0x60,1,1,result,a,(*(u16 *)((u8 *)(a)+(0x90))),0);}break;
      }
      default:break;
      }
      return 0;
