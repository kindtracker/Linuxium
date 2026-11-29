#include <stdio.h>

#include <Include/Linuxium.h>

// putchar in Kernel/Libc/stdio.c

int puts(const char *String) {
  while (*String) {
    putchar(*String);
    String++;
  }
  return LinuxiumOk;
}
