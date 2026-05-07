#pragma once
#include <stdint.h>
#include <stdbool.h>

#define MAX_MEM_SHIT 64

enum {
    MEM_USABLE = 1,
    MEM_RESERVED = 2,
    MEM_ACPI_RECLAIMABLE = 3,
    MEM_ACPI_NVS = 4,
    MEM_BAD = 5
};

typedef struct {
    uint64_t base;
    uint64_t length;
    uint32_t type;
    uint32_t acpi;
} __attribute__((packed)) Mem_Map;

typedef struct {
    Mem_Map map[MAX_MEM_SHIT];
    uint32_t region_count;
} MemoryInfo;

int MemDetect(Mem_Map* map, uint32_t* ContId);
bool GetMemoryMap(MemoryInfo* memInfo);
