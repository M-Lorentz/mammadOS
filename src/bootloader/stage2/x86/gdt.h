#pragma once
#include <stdint.h>

typedef struct {
    uint16_t LimitLow;
    uint16_t BaseLow;
    uint8_t BaseMiddle;
    uint8_t AccessBytes;
    uint8_t LimitHi_Flags;
    uint8_t BaseHi;
    uint64_t BaseHier;
    uint64_t Reserved;
} __attribute__((packed)) GDT64Entry;

typedef struct {
    uint16_t limit;
    uint64_t* Base;
} __attribute__((packed)) GDT64_Descriptor;

typedef struct {
    uint16_t LimitLow;
    uint16_t BaseLow;
    uint8_t BaseMiddle;
    uint8_t AccessBytes;
    uint8_t LimitHi_Flags;
    uint8_t BaseHi;
} __attribute__((packed)) GDTEntry;

typedef struct {
    uint16_t Size;
    uint32_t* Base;
} __attribute__((packed)) GDT_Descriptor;

void __attribute__((cdecl)) x86_GDT_Load(GDT_Descriptor* descriptor, uint16_t codeSegment, uint16_t dataSegment);
void set_gate(int index, uint32_t base, uint32_t limit, uint8_t flags, uint8_t access);
void GDT_Init();
