#pragma once

typedef __builtin_va_list va_list;

#define va_start(Arguments, Last) __builtin_va_start(Arguments, Last)
#define va_end(Arguments) __builtin_va_end(Arguments)
#define va_arg(Arguments, Type) __builtin_va_arg(Arguments, Type)
#define va_copy(Destination, Source) __builtin_va_copy(Destination, Source)
