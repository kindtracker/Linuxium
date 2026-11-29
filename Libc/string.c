#include <stddef.h>
#include <string.h>

void *memcpy(void *Destination, const void *Source, size_t Num) {
  unsigned char *Dest = Destination;
  const unsigned char *Src = Source;

  for (size_t i = 0; i < Num; i++)
    Dest[i] = Src[i];

  return Destination;
}

void *memmove(void *Destination, const void *Source, size_t Num) {
  unsigned char *Dest = Destination;
  const unsigned char *Src = Source;

  if (Dest < Src) {
    for (size_t i = 0; i < Num; i++)
      Dest[i] = Src[i];
  } else if (Dest > Src) {
    for (size_t i = Num; i > 0; i--)
      Dest[i - 1] = Src[i - 1];
  }

  return Destination;
}

void *memset(void *Destination, int Value, size_t Num) {
  unsigned char *Dest = Destination;

  for (size_t i = 0; i < Num; i++)
    Dest[i] = (unsigned char)Value;

  return Destination;
}

int memcmp(const void *Pointer1, const void *Pointer2, size_t Num) {
  const unsigned char *Ptr1 = Pointer1;
  const unsigned char *Ptr2 = Pointer2;

  for (size_t i = 0; i < Num; i++) {
    if (Ptr1[i] != Ptr2[i])
      return Ptr1[i] - Ptr2[i];
  }

  return 0;
}

size_t strlen(const char *String) {
  size_t Length = 0;

  while (String[Length])
    Length++;

  return Length;
}

size_t strnlen(const char *String, size_t MaxLength) {
  size_t Length = 0;

  while (Length < MaxLength && String[Length])
    Length++;

  return Length;
}

char *strcpy(char *Destination, const char *Source) {
  char *Original = Destination;

  while ((*Destination++ = *Source++))
    ;

  return Original;
}

char *strncpy(char *Destination, const char *Source, size_t Num) {
  size_t i = 0;

  for (; i < Num && Source[i]; i++)
    Destination[i] = Source[i];

  for (; i < Num; i++)
    Destination[i] = '\0';

  return Destination;
}

char *strcat(char *Destination, const char *Source) {
  char *Original = Destination;

  while (*Destination)
    Destination++;

  while ((*Destination++ = *Source++))
    ;

  return Original;
}

char *strncat(char *Destination, const char *Source, size_t Num) {
  char *Original = Destination;

  while (*Destination)
    Destination++;

  size_t i = 0;

  while (i < Num && Source[i]) {
    Destination[i] = Source[i];
    i++;
  }

  Destination[i] = '\0';

  return Original;
}

int strcmp(const char *String1, const char *String2) {
  while (*String1 && *String1 == *String2) {
    String1++;
    String2++;
  }

  return (unsigned char)*String1 - (unsigned char)*String2;
}

int strncmp(const char *String1, const char *String2, size_t Num) {
  for (size_t i = 0; i < Num; i++) {
    unsigned char C1 = (unsigned char)String1[i];
    unsigned char C2 = (unsigned char)String2[i];

    if (C1 != C2)
      return C1 - C2;

    if (!C1)
      return 0;
  }

  return 0;
}

char *strchr(const char *String, int Character) {
  char C = (char)Character;

  while (*String) {
    if (*String == C)
      return (char *)String;

    String++;
  }

  return C == '\0' ? (char *)String : NULL;
}

char *strrchr(const char *String, int Character) {
  char C = (char)Character;
  const char *Last = NULL;

  while (*String) {
    if (*String == C)
      Last = String;

    String++;
  }

  if (C == '\0')
    return (char *)String;

  return (char *)Last;
}

char *strstr(const char *String, const char *Substring) {
  if (!*Substring)
    return (char *)String;

  while (*String) {
    const char *S1 = String;
    const char *S2 = Substring;

    while (*S1 && *S2 && *S1 == *S2) {
      S1++;
      S2++;
    }

    if (!*S2)
      return (char *)String;

    String++;
  }

  return NULL;
}
