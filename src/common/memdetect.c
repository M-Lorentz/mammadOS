#include "memdetect.h"

bool GetMemoryMap(MemoryInfo* memInfo) {
    Mem_Map mem;
    int16_t readSize, RegionCount = 0;
    uint32_t contID = 0;

    do {
        readSize = MemDetect(&mem, &contID);

        if (readSize < 20) {
            // printf("Memory map read failure");
            return false;
        }

        memInfo->map[RegionCount].acpi = mem.acpi;
        memInfo->map[RegionCount].base = mem.base;
        memInfo->map[RegionCount].length = mem.length;
        memInfo->map[RegionCount].type = mem.type;

        RegionCount++;
    }
    while (readSize > 0 && contID != 0);

    memInfo->region_count = RegionCount;
    return true;
}
