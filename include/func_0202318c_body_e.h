/* emptied */
#if 0
      case 0x94:case 0x95:case 0x12d:case 0x130:case 0x132:case 0x133:case 0x134:case 0x135: {
          u8 * node; u8 * list; s32 bits; u16 id; u32 mask;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          switch(op){case 0x94:id=0xa2;mask=1;break;case 0x95:id=0xa3;mask=2;break;case 0x12d:id=0xa4;mask=0x10;break;case 0x130:id=0xa6;mask=0x20;break;case 0x132:id=0xa7;mask=0x40;break;case 0x133:id=0xa8;mask=0x80;break;case 0x134:id=0xa9;mask=0x100;break;case 0x135:id=0xaa;mask=0x200;break;}
          list=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x60)));bits=1;{if(bits&1){if(((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x8c))))&mask){node=func_02022558(list,id);if(node && (*(s8 *)((u8 *)(node)+(2)))<=(*(s16 *)((u8 *)(arg1)+(2)))){func_020263b4(b,id);bits|=2;}}else bits|=2;}};if(bits==3){func_02025f38(b,arg1,id);(*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x8c)))|=mask;}break;
      }
      case 0x197:case 0x198:case 0x19b:case 0x19c:case 0x19f:case 0x1a0: {
          u8 * node; u8 * list; s32 bits; u16 id; u32 mask;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          switch(op){case 0x197:case 0x19f:id=0xab;mask=8;break;case 0x198:case 0x1a0:id=0xac;mask=0x10;break;case 0x19b:case 0x19c:id=0xaf;mask=0x20;break;}
          bits=1;list=(*(u8 **)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x60)));{if(bits&1){if(((*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x90))))&mask){node=func_02022558(list,id);if(node && (*(s8 *)((u8 *)(node)+(2)))<=(*(s16 *)((u8 *)(arg1)+(2)))){func_0202647c(b,id);bits|=2;}}else bits|=2;}};if(bits!=3)break;func_02025f38(b,arg1,id);(*(u32 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x90)))|=mask;
          switch(op){case 0x197:case 0x19f:(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x94)))=((s16)(((*(s16 *)((u8 *)(arg1)+(8)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/99+5)/100));(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x96)))=((s16)((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/20+50));break;case 0x198:case 0x1a0:(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x98)))=((s16)(((*(s16 *)((u8 *)(arg1)+(8)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/99+5)/100));(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x9a)))=((s16)((*(s16 *)((u8 *)(arg1)+(6)))+(*(s16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x118))))+(0x2c)))/20+50));break;case 0x19b:case 0x19c:(*(s16 *)((u8 *)((*(u8 **)((u8 *)(b)+(0x118))))+(0x9c)))=(*(s16 *)((u8 *)(arg1)+(8)));break;}break;
      }
      case 0x96: {
          if((func_02022fb0((u8 *)arg1)&&active)){func_020d0a40(0x13);(*(u8 **)((u8 *)((*(u8 **)((u8 *)(data_02160244)+(0))))+(0x70)))=b;(*(u16 *)((u8 *)((*(u8 **)((u8 *)(a)+(0x128))))+(0x1e)))|=0x200;}break;
      }
      case 0x97: {
          u8 * node; u8 * list; s32 value;
          if(!(func_02022fb0((u8 *)arg1)&&active))break;
          value=func_0202e930();func_020d708c((*(u16 *)((u8 *)(arg1)+(6))),(*(u16 *)((u8 *)(arg1)+(8))),(*(u16 *)((u8 *)(arg1)+(0xa))),value);
          for(node=(*(u8 **)((u8 *)(data_02160a6c)+(0xb8)));node;node=(*(u8 **)((u8 *)(node)+(0x174)))){list=(*(u8 **)((u8 *)(node)+(0x128)));if((*(s32 *)((u8 *)(list)+(0x54)))==0){((u8 *)(data_02160a74))[(0x1e3)]=1;func_020d09d8(node);func_020dde88(node);((u8 *)(node))[(0x114)]=3;func_02032ff8(node,0);((u8 *)(list))[(0x92)]=1;(*(s32 *)((u8 *)(node)+(0)))+=0x12c000;}}func_020d0a40(0x14);break;
      }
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
#endif
