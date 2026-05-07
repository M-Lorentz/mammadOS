#include "memdetect.h"
#include "video/vbe.h"
#include "video/edid.h"
#include "cpu/cpu.h"

typedef struct {
    MemoryInfo mem_info;
    PSFU_Header psfu_header;
    vbe_mode_info_structure vmis;
    CPU_FEAT cpu_features;
    char cpu_vendor[13];
} __attribute__((packed)) BootParams;
