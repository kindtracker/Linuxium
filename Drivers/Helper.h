#pragma once

#define ToBigEndian16(Value) __builtin_bswap16((uint16_t)(Value))
#define ToBigEndian32(Value) __builtin_bswap32((uint32_t)(Value))
#define ToBigEndian64(Value) __builtin_bswap64((uint64_t)(Value))
#define ToLittleEndian32(Value) ((uint32_t)(Value))
#define ToLittleEndian64(Value) ((uint64_t)(Value))

#define MmioWrite32(Address, Value) (*(volatile uint32_t *)(Address) = (Value))
#define MmioWrite64(Address, Value) (*(volatile uint64_t *)(Address) = (Value))
#define MmioRead32(Address) (*(volatile uint32_t *)(Address))
#define MmioRead64(Address) (*(volatile uint64_t *)(Address))
