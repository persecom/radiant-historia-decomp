/* 6 functions from 0x02015994 to 0x02016018 (main), found by ds-decomp. */
#include "common.h"
#include "scan_02015.h"
#include "format_buffer.h"
extern const ScanSpec_02015 data_0213ec14;
extern const u16 data_0213eb14[128];

typedef struct {
    u32 field_0;
    u8 *field_4;
    u32 field_8;
    u32 field_c;
} Unk_02015994;

typedef struct {
    u8 *field_0;
    u32 field_4;
    u32 field_8;
} Unk_02015950;

extern s32 func_020150a4(s32 (*)(Unk_02015950 *, void *, u32), Unk_02015950 *, const char *, char *);
extern s32 func_02015950(Unk_02015950 *, void *, u32);
extern s32 func_02015994(u8 *, s32, const char *, char *);

/* Format into a bounded buffer and terminate it when capacity permits. */
s32 func_02015994(u8 *buffer, s32 capacity, const char *format, char *arguments) {
    BoundedFormatState state;
    s32 formattedLength;
    state.buffer = buffer;
    state.capacity = capacity;
    state.written = 0;
    state.reserved = 0;
    formattedLength = func_020150a4(func_02015950, (Unk_02015950 *)&state.buffer, format, arguments);
    if (buffer == NULL) return formattedLength;
    if ((u32)formattedLength < (u32)capacity) {
        buffer[formattedLength] = 0;
        return formattedLength;
    }
    if (capacity != 0) *(buffer + capacity - 1) = 0;
    return formattedLength;
}

void func_020159f8(s32 arg0, const char *arg1, char *arg2) {
    ((void (*)(s32, s32, const char *, char *))func_02015994)(arg0, -1, arg1, arg2);
}

/* Format variadic arguments into a caller-provided buffer without a size limit. */
void func_02015a10(s32 buffer, const char *format, ...) {
    char *arguments = (char *)((u32)&format & ~3) + 4;
    func_02015994((u8 *)buffer, -1, format, arguments);
}

/* Sort fixed-size elements in ascending comparator order using an in-place max heap. */
void func_02015a3c(void *base, u32 count, u32 elementSize, s32 (*compare)(const void *, const void *))
{
  u8 *array = base;
  u32 heapRootIndex;
  u8 *heapRoot;
  u8 *heapEnd;
  if (count < 2)
  {
    return;
  }
  heapRootIndex = (count >> 1) + 1;
  heapRoot = array + (elementSize * (heapRootIndex - 1));
  heapEnd = array + (elementSize * (count - 1));
  if (!heapRootIndex)
  {
  }
  for (;;)
  {
    u32 childIndex;
    u8 *childElement;
    u8 *parentElement;
    if (heapRootIndex > 1)
    {
      --heapRootIndex;
      heapRoot -= elementSize;
    }
    else
    {
      u32 bytesRemaining = elementSize;
      u8 *swapSource = heapEnd;
      u8 *swapDestination = heapRoot;
      while (bytesRemaining)
      {
        u8 sourceByte = *swapSource;
        u8 destinationByte = *swapDestination;
        --bytesRemaining;
        *(swapDestination++) = sourceByte;
        *(swapSource++) = destinationByte;
      }

      if ((--count) == 1)
      {
        return;
      }
      heapEnd -= elementSize;
    }
    childElement = array + (elementSize * (heapRootIndex - 1));
    childIndex = heapRootIndex;
    while (count >= (childIndex * 2))
    {
      childIndex *= 2;
      parentElement = childElement;
      childElement = array + (elementSize * (childIndex - 1));
      if ((count > childIndex) && (compare(childElement, childElement + elementSize) < 0))
      {
        ++childIndex;
        childElement += elementSize;
      }
      if (compare(parentElement, childElement) >= 0)
      {
        break;
      }
      {
        u32 bytesRemaining = elementSize;
        u8 *swapSource = childElement;
        u8 *swapDestination = parentElement;
        while (bytesRemaining)
        {
          u8 sourceByte = *swapSource;
          u8 destinationByte = *swapDestination;
          --bytesRemaining;
          *(swapDestination++) = sourceByte;
          *(swapSource++) = destinationByte;
        }

      }
    }

  }

}

#pragma push
#pragma optimization_level 3
/* Parse one scanf conversion specifier after '%'; advance past it and fill out. */
const u8 *func_02015b74(const u8 *input, ScanSpec_02015 *out)
{
  ScanSpec_02015 spec = data_0213ec14;
  const u8 *format = input + 1;
  s32 next = *format;
  s32 modifier;

  if (next == '%')
  {
    spec.conversion = next;
    *out = spec;
    return format + 1;
  }
  if (next == '*')
  {
    next = *(++format);
    spec.suppress = 1;
  }
  if ((((u32) next) >= 128) ? (0) : (data_0213eb14[next] & CTYPE_DIGIT))
  {
    spec.width = 0;
    do
    {
      s32 width = (spec.width * 10) + (next - '0');
      next = *(++format);
      spec.width = width;
    }
    while ((((u32) next) >= 128) ? (0) : (data_0213eb14[next] & CTYPE_DIGIT));
    if (spec.width == 0)
    {
      spec.conversion = 255;
      *out = spec;
      return format + 1;
    }
    spec.hasWidth = 1;
  }
  modifier = 1;
  switch (next)
  {
    case 'h':
    {
      spec.length = 2;
      if (format[1] == 'h')
      {
        spec.length = 1;
        next = *(++format);
      }
      break;
    }

    case 'l':
    {
      spec.length = 3;
      if (format[1] == 'l')
      {
        spec.length = 7;
        next = *(++format);
      }
      break;
    }

    case 'L':
      spec.length = 9;
      break;

    case 'j':
      spec.length = 4;
      break;

    case 't':
      spec.length = 6;
      break;

    case 'z':
      spec.length = 5;
      break;

    default:
      modifier = 0;
      break;
  }

  if (modifier)
  {
    next = *(++format);
  }
  spec.conversion = next;
  switch (next)
  {
    case 'd':
    case 'i':
    case 'o':
    case 'u':
    case 'x':
    case 'X':
      if (spec.length == 9)
      {
        spec.conversion = 255;
      }
      break;

    case 'a':
    case 'A':
    case 'e':
    case 'E':
    case 'f':
    case 'F':
    case 'g':
    case 'G':
      if (((spec.length == 1) || (spec.length == 2)) || (((u8) (spec.length + 252)) <= 3))
      {
        spec.conversion = 255;
      }
      else if (spec.length == 3)
      {
        spec.length = 8;
      }
      break;

    case 'p':
      spec.length = 3;
      spec.conversion = 'x';
      break;

    case 'c':
      if (spec.length == 3)
      {
        spec.length = 10;
      }
      else if (spec.length != 0)
      {
        spec.conversion = 255;
      }
      break;

    case 's':
    {
      s32 n;
      u8 *p;
      if (spec.length == 3)
      {
        spec.length = 10;
      }
      else if (spec.length != 0)
      {
        spec.conversion = 255;
      }
      p = spec.set;
      n = 32;
      do
      {
        *(p++) = 255;
      }
      while ((--n) > 0);
      spec.set[1] = 0xc1;
      spec.set[4] = 0xfe;
      break;
    }

    case '[':
    {
      s32 invert;
      s32 end;
      s32 ch;
      s32 n;
      u8 *p;
      if (spec.length == 3)
      {
        spec.length = 10;
      }
      else if (spec.length != 0)
      {
        spec.conversion = 255;
      }
      ch = *(++format);
      invert = 0;
      if (ch == '^')
      {
        ch = *(++format);
        invert = 1;
      }
      if (ch == ']')
      {
        spec.set[']' >> 3] |= 1 << (']' & 7);
        ch = *(++format);
      }
      while (ch && (ch != ']'))
      {
        spec.set[((u8) ch) >> 3] |= (u8) (1 << (ch & 7));
        if (((format[1] == '-') && format[2]) && (format[2] != ']'))
        {
          end = format[2];
          for (ch++; ch <= end; ch++)
          {
            spec.set[((u8) ch) >> 3] |= (u8) (1 << (ch & 7));
          }
          format += 3;
          ch = *format;
        }
        else
        {
          ch = *(++format);
        }
      }

      if (!ch)
      {
        spec.conversion = 255;
      }
      else if (invert)
      {
        n = 32;
        p = spec.set;
        do
        {
          *p = (u8) (~(*p));
          p++;
        }
        while ((--n) > 0);
      }
      break;
    }

    case 'n':
      break;

    default:
      spec.conversion = 255;
      break;
  }

  *out = spec;
  return format + 1;
}
#pragma pop
