#pragma once
#include <stdint.h>

#define ALIGN_UP(addr, val)         (__typeof__(addr)) (((uintptr_t)(addr) + val - 1) & ~(val - 1))
#define ALIGN_DOWN(addr, val)       (__typeof__(addr)) ((uintptr_t)(addr) & ~(val - 1))
#define MIN(a, b)                   (a > b ? b : a)
#define MAX(a, b)                   (a > b ? a : b)
