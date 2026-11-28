/* 20 functions from 0x0200A980 to 0x0200B8FC (main), found by ds-decomp. */
#include "common.h"
typedef struct CmdPair_0200a980 { u32 a,b; } CmdPair_0200a980;
typedef struct CmdTriple_0200a980 { u32 a,b,c; } CmdTriple_0200a980;
extern s32 func_0200a85c(s32);
extern s32 func_0200a928(void *, s32);

void func_0200b888(u32 *arg0);
u8 *func_0200b6b8(u8 *arg0);
extern s32 func_0200a980(void *, s32);
extern u32 func_02008128(void);
extern void func_02006560(void *);
extern void func_0200813c(u32);
extern void func_0200a884();
extern s32 func_0200ad00(void *, s32);
extern void func_0200aeac();
extern void func_02008f74(void *, s32, s32);
extern s32 func_020124a8(s32, u8 *, s8 *);
extern u8 *data_0215ed68;
extern char data_02145c00[];
s32 func_0200b810(const char *str, s32 pos);
s32 func_0200b844(char *str);
extern s8 data_0215ed78[0x100];
extern s32 func_02012348(const char *);
s32 func_0200b77c(const char *str, s32 pos);

void func_0200aeac(u8 *arg0) {
    u8 *r4;
    u8 *cur;
    s32 r6;
    u8 *next;
    cur = arg0;
    r4 = *(u8 **)(cur + 8);
    if (cur == NULL) {
        return;
    }
    next = NULL;
    r6 = 1;
    for (;;) {
        u32 r8 = func_02008128();
        u32 t = *(u32 *)(cur + 0xc);
        t |= 0x40;
        *(u32 *)(cur + 0xc) = t;
        if (t & 4) {
            func_02006560(cur + 0x18);
            cur = next;
        }
        func_0200813c(r8);
        if (cur == NULL) {
            return;
        }
        if (func_0200a980(cur, (*(u32 *)(cur + 0xc) >> 8) & 0xff) == 0x100) {
            return;
        }
        cur = (u8 *)func_0200ad00(r4, r6);
        if (cur == NULL) {
            return;
        }
    }
}

void func_0200af30(u8 *s) {
    u32 r4 = func_02008128();
    while (!(*(u32 *)(s + 0xc) & 0x40) && (*(u32 *)(s + 0xc) & 1)) {
        func_02006510(s + 0x18);
    }
    func_0200813c(r4);
    if (!(*(u32 *)(s + 0xc) & 0x40)) {
        return;
    }
    u8 *r4b = *(u8 **)(s + 8);
    func_0200a884(s, func_0200a980(s, (*(volatile u32 *)(s + 0xc) >> 8) & 0xff));
    s32 next = func_0200ad00(r4b, 1);
    if (next == 0) {
        return;
    }
    func_0200aeac((void *)next);
}

s32 func_0200afb4(void *arg0,s32 arg1,s32 arg2) {
u8 *p=arg0;
u8 *arc;
u32 irq;
u32 zero=0;
s32 ret=zero;
arc=*(u8 **)(p+8);
u32 busy=(*(u32 *)(p+12)&1)?1:ret;
u8 *next;
if(busy) func_02008414();
if(!arc){*(s32 *)(p+20)=6; return 0;}
*(s32 *)(p+20)=2;
*(u32 *)(p+12)=(*(u32 *)(p+12)&~0xff00)|(arg1<<8);
*(u32 *)(p+12)|=1;
*(u32 *)p=zero;
if(arg2) *(u32 *)(p+12)|=4;
irq=func_02008128();
if(*(u32 *)(arc+20)&0x80) func_0200a884(p,3);
else {
u8 **tail=(u8 **)(arc+8);
while(*tail) tail=(u8 **)*tail;
*tail=p;
}
zero=0;
if(*(u8 **)(arc+8)==p && !(*(u32 *)(arc+20)&0x10)) zero=1;
func_0200813c(irq);
if(*(s32 *)(p+20)!=3) {
next=(u8 *)func_0200ad00(arc,zero);
if(arg2) {
func_0200af30(p);
ret=1;
if(*(s32 *)(p+20)!=0) ret=0;
} else {
if(next) func_0200aeac(next);
ret=1;
}
}
return ret;
}

u8 *func_0200b0ec(u8 *arg0, s8 *arg1) {
    u32 r6 = func_02008128();
    u8 *r7 = data_0215ed68;
    u32 r4 = 0;
    u32 r5 = 1;
    while (r7 != NULL) {
        u32 hit = (*(u32 *)(r7 + 0x14) & 2) ? r5 : r4;
        if (hit != 0) {
            s32 r10 = (s32)func_0200b6b8(r7);
            if (func_020124a8(r10, arg0, arg1) == 0 && arg1[r10] == 0) {
                break;
            }
        }
        r7 = *(u8 **)(r7 + 4);
    }
    func_0200813c(r6);
    return r7;
}

extern s8 data_0215ee78[0x104];
extern u8 *func_0200b2ac(const char *, u32 *, u8 *);
extern void func_02012244(void *, void *, s32);
extern s32 func_0200afb4(void *, s32, s32);
s32 func_0200b178(const char *arg0) {
    s32 ret = 0;
    u8 path[0x104];
    u8 file[0x48];
    u32 sp4[4];
    u32 sp0 = 0;
    u8 *arc;

    arc = func_0200b2ac(arg0, &sp0, path);
    if (arc != NULL) {
        *(u8 **)((u8 *)&data_0215ed68 + 4) = arc;
        *(u16 *)((u8 *)&data_0215ed68 + 8) = 0;
        *(u16 *)((u8 *)&data_0215ed68 + 0xa) = 0;
        *(u32 *)((u8 *)&data_0215ed68 + 0xc) = 0;
        func_02012244(data_0215ee78, path, 0x104);
        if (*(u32 *)(*(u8 **)(arc + 0x24) + 0x10) != 0) {
            func_0200b888((u32 *)file);
            *(u8 **)(file + 8) = arc;
            *(u32 **)(file + 0x10) = sp4;
            sp4[0] = sp0;
            sp4[1] = (u32)path;
            sp4[3] = 1;
            if (func_0200afb4(file, 4, 1) != 0) {
                *(u16 *)((u8 *)&data_0215ed68 + 8) = sp4[2];
                func_02012244(data_0215ee78, path, 0x104);
            }
        }
        ret = 1;
    }
    return ret;
}

s32 func_0200b24c(char *dst, s32 dst_len, const char *src, s32 src_len, s32 *truncated) {
    s32 i;
    s32 max_len = (dst_len - 1 < src_len) ? (dst_len - 1) : src_len;
    for (i = 0; i < max_len && src[i] != '\0'; i++) {
        dst[i] = src[i];
    }
    if (i < src_len && src[i] != '\0') {
        *truncated = 1;
    }
    dst[i] = '\0';
    return i;
}

s32 func_0200b24c(char *dst, s32 dst_len, const char *src, s32 src_len, s32 *truncated);
u8 *func_0200b0ec(u8 *arg0, s8 *arg1);
u8 *func_0200b2ac(const char *str, u32 *arg1, u8 *arg2)
{
  u32 cur = *((u32 *) (((u8 *) (&data_0215ed68)) + 4));
  s32 len = 0;
  u32 *argp = arg1;
  const char *p = str;
  u8 *buf = arg2;
  s32 truncated = 0;
  s32 one = 1;
  s32 zero = 0;
  u8 *sp4;
  u8 c;
  short new_var;
  s32 pos;
  s32 step;
  if (cur == 0)
  {
    *((u8 **) (((u8 *) (&data_0215ed68)) + 4)) = data_0215ed68;
    *((u16 *) (((u8 *) (&data_0215ed68)) + 8)) = 0;
    *((u32 *) (((u8 *) (&data_0215ed68)) + 0xc)) = 0;
    *((u16 *) (((u8 *) (&data_0215ed68)) + 0xa)) = 0;
    data_0215ee78[0] = 0;
  }
  c = *p;
  if ((c == '/') || (c == '\\'))
  {
    sp4 = *((u8 **) (((u8 *) (&data_0215ed68)) + 4));
    p += 1;
    if (arg1 != 0)
    {
      *arg1 = zero;
    }
  }
  else
  {
    pos = 0;
    for (;;)
    {
      c = p[pos];
      if (((c == 0) || (c == '/')) || (c == '\\'))
      {
        sp4 = *((u8 **) (((u8 *) (&data_0215ed68)) + 4));
        if (argp != 0)
        {
          *argp = *((u16 *) (((u8 *) (&data_0215ed68)) + 8));
        }
        if (((buf != 0) && ((*((u16 *) (((u8 *) (&data_0215ed68)) + 8))) == 0)) && (data_0215ee78[0] != 0))
        {
          len += func_0200b24c(buf, 0x104, data_0215ee78, 0x104, &truncated);
          len += func_0200b24c(buf + len, 0x104 - len, data_02145c00, 1, &truncated);
        }
        break;
      }
      if (c == ':')
      {
        sp4 = (u8 *) func_0200b0ec((u8 *) p, (s8 *) pos);
        c = *(p += pos + 1);
        if ((c == '/') || (c == '\\'))
        {
          p += 1;
        }
        if (argp != 0)
        {
          *argp = zero;
        }
        break;
      }
      step = (((u32) ((c ^ 0x20) - 0xa1)) < 0x3c) ? (one) : (zero);
      pos = (pos + 1) + step;
    }

  }
  if (buf != 0)
  {
    s32 one2 = 1;
    s32 pos2 = 0;
    s32 sep;
    s32 step2;
    s8 c2;
    if (truncated == 0)
    {
      for (;;)
      {
        c2 = p[pos2];
        new_var = c2;
        if (new_var != 0)
        {
          sep = one2;
          if ((((u8) c2) != '/') && (((u8) c2) != '\\'))
          {
            sep = zero;
          }
          if (sep != 0)
          {
            goto comp_end;
          }
          step2 = zero;
          if (((u32) ((((u8) new_var) ^ 0x20) - 0xa1)) < 0x3c)
          {
            s8 next = p[pos2 + 1];
            if ((next != 0x7f) && (((u8) (next - 0x40)) <= 0xbc))
            {
              step2 = one2;
            }
          }
          pos2 += (step2 != 0) ? (2) : (one2);
          goto tail_check;
        }
        comp_end:
        if (pos2 != 0)
        {
          if ((pos2 == 1) && (p[0] == '.'))
          {
            goto shared;
          }
          if (((pos2 == 2) && (p[0] == '.')) && (p[1] == '.'))
          {
            if (len > 0)
            {
              len--;
            }
            len = func_0200b810(buf, len) + 1;
            goto shared;
          }
          len += func_0200b24c(buf + len, 0x104 - len, p, pos2, &truncated);
          if (c2 != 0)
          {
            len += func_0200b24c(buf + len, 0x104 - len, data_02145c00, 1, &truncated);
          }
        }

        shared:
        if (new_var == 0)
        {
          break;
        }

        p += pos2 + 1;
        pos2 = zero;
        tail_check:
        if (truncated != 0)
        {
          break;
        }

      }

    }
    buf[len] = 0;
    func_0200b844(buf);
  }
  if (truncated != 0)
  {
    sp4 = 0;
  }
  return sp4;
}

void func_0200b594(u8 *arg0) {
    u32 r4 = 0;
    u8 *r5 = arg0;
    func_02008f74(arg0, r4, 0x5c);
    *(u32 *)(r5 + 0x10) = r4;
    *(u32 *)(r5 + 0xc) = r4;
}

#pragma optimization_level 4
