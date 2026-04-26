#include "memdetect.h"
#include "video/vbe.h"
#include "video/edid.h"
#include "cpu/cpu.h"

typedef struct {
    MemoryInfo mem_info;
    uint16_t mem_map_count;
    PSFU_Header psfu_header;
    vbe_mode_info_structure vmis;
    CPU_FEAT cpu_features;
} __attribute__((packed)) BootParams;
