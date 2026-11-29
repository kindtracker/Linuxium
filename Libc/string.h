#pragma once
#include <stddef.h>

void *memcpy(void *Destination, const void *Source, size_t Num);
void *memmove(void *Destination, const void *Source, size_t Num);
void *memset(void *Destination, int Value, size_t Num);
int memcmp(const void *Pointer1, const void *Pointer2, size_t Num);

size_t strlen(const char *String);
size_t strnlen(const char *String, size_t MaxLength);

char *strcpy(char *Destination, const char *Source);
char *strncpy(char *Destination, const char *Source, size_t Num);

char *strcat(char *Destination, const char *Source);
char *strncat(char *Destination, const char *Source, size_t Num);

int strcmp(const char *String1, const char *String2);
int strncmp(const char *String1, const char *String2, size_t Num);

char *strchr(const char *String, int Character);
char *strrchr(const char *String, int Character);

char *strstr(const char *String, const char *Substring);
