#include <Include/Linuxium.h>

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

// putchar in Kernel/Libc/stdio.c

int puts(const char *String) {
  while (*String) {
    putchar(*String++);
  }

  return LinuxiumOk;
}

static int PrintUnsigned(uint64_t Value, unsigned int Base, bool Uppercase,
                         int Width, char Padding) {
  char Buffer[32];
  int Length = 0;
  int Count = 0;

  const char *Digits = Uppercase ? "0123456789ABCDEF" : "0123456789abcdef";

  do {
    Buffer[Length++] = Digits[Value % Base];
    Value /= Base;
  } while (Value);

  while (Length < Width) {
    putchar(Padding);
    Count++;
    Width--;
  }

  while (Length) {
    putchar(Buffer[--Length]);
    Count++;
  }

  return Count;
}

int vprintf(const char *Format, va_list Arguments) {
  int Count = 0;

  while (*Format) {
    if (*Format != '%') {
      putchar(*Format++);
      Count++;
      continue;
    }

    Format++;

    if (*Format == '%') {
      putchar('%');
      Format++;
      Count++;
      continue;
    }

    char Padding = ' ';
    int Width = 0;

    if (*Format == '0') {
      Padding = '0';
      Format++;
    }

    while (*Format >= '0' && *Format <= '9') {
      Width = Width * 10 + (*Format++ - '0');
    }

    bool Long = false;
    bool LongLong = false;
    bool Size = false;

    if (*Format == 'l') {
      Format++;

      if (*Format == 'l') {
        LongLong = true;
        Format++;
      } else {
        Long = true;
      }
    } else if (*Format == 'z') {
      Size = true;
      Format++;
    }

    switch (*Format) {
    case 'c':
      putchar(va_arg(Arguments, int));
      Count++;
      break;

    case 's': {
      const char *String = va_arg(Arguments, const char *);

      if (!String) {
        String = "(null)";
      }

      while (*String) {
        putchar(*String++);
        Count++;
      }

      break;
    }

    case 'd':
    case 'i': {
      int64_t Value;

      if (LongLong) {
        Value = va_arg(Arguments, long long);
      } else if (Long) {
        Value = va_arg(Arguments, long);
      } else if (Size) {
        Value = va_arg(Arguments, ptrdiff_t);
      } else {
        Value = va_arg(Arguments, int);
      }

      if (Value < 0) {
        putchar('-');
        Count++;
        Count += PrintUnsigned((uint64_t)(-(Value + 1)) + 1, 10, false, Width,
                               Padding);
      } else {
        Count += PrintUnsigned(Value, 10, false, Width, Padding);
      }

      break;
    }

    case 'u':
    case 'x':
    case 'X': {
      uint64_t Value;

      if (LongLong) {
        Value = va_arg(Arguments, unsigned long long);
      } else if (Long) {
        Value = va_arg(Arguments, unsigned long);
      } else if (Size) {
        Value = va_arg(Arguments, size_t);
      } else {
        Value = va_arg(Arguments, unsigned int);
      }

      Count += PrintUnsigned(Value, *Format == 'u' ? 10 : 16, *Format == 'X',
                             Width, Padding);
      break;
    }

    case 'p': {
      uintptr_t Value = (uintptr_t)va_arg(Arguments, void *);

      Count += puts("0x");
      Count += PrintUnsigned(Value, 16, false, sizeof(uintptr_t) * 2, '0');
      break;
    }

    default:
      putchar('%');
      if (*Format) {
        putchar(*Format);
        Count += 2;
      } else {
        Count++;
      }
      break;
    }

    if (*Format) {
      Format++;
    }
  }

  return Count;
}

int printf(const char *Format, ...) {
  va_list Arguments;
  va_start(Arguments, Format);

  int Count = vprintf(Format, Arguments);

  va_end(Arguments);
  return Count;
}
