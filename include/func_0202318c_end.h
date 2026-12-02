      case 0x98: {
          u8 * node; u8 * list; s32 value;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=func_0202e930();func_020d708c((*(u16 *)((u8 *)(arg1)+(6))),(*(u16 *)((u8 *)(arg1)+(8))),(*(u16 *)((u8 *)(arg1)+(0xa))),value);
          for(node=(*(u8 **)((u8 *)(data_02160a6c)+(0xb8)));node;node=(*(u8 **)((u8 *)(node)+(0x174)))){list=(*(u8 **)((u8 *)(node)+(0x128)));if((*(s32 *)((u8 *)(list)+(0x54)))==0){((u8 *)(data_02160a74))[(0x1e3)]=1;func_020d09d8(node);func_020dde88(node);((u8 *)(node))[(0x114)]=3;func_02032ff8(node,0);((u8 *)(list))[(0x92)]=1;(*(s32 *)((u8 *)(node)+(4)))+=0x12c000;}}func_020d0a40(0x15);break;
      }
      case 0x9f: {
          u8 * node;
          if((func_02022fb0((u8 *)arg1)&&active)){node=(*(u8 **)((u8 *)(a)+(0x118)));result=(*(s16 *)((u8 *)(arg1)+(6)));if(result>=(*(s32 *)((u8 *)(node)+(4))))result=(*(s32 *)((u8 *)(node)+(4)))-1;(*(s32 *)((u8 *)(node)+(4)))-=result;func_020bfd78(0x80,0x60,1,1,result,a,(*(u16 *)((u8 *)(a)+(0x90))),0);}break;
      }
      default:break;
      }
      return 0;
/* emptied */
