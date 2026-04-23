#include "memdetect.h"
#include "video/vbe.h"
#include "video/edid.h"

typedef struct {
    vbe_mode_info_structure vmis;
    uint32_t x;
} __attribute__((packed)) BP;

typedef struct {
    MemoryInfo mem_info;
    // vbe_info_structure vis;
    PSFU_Header psfu_header;
    vbe_mode_info_structure vmis;
} __attribute__((packed)) BootParams;
