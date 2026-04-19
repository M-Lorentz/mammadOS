#include <memdetect.h>
#include <disk/ata/device.h>

typedef struct {
    MemoryInfo mem_info;
    device dev;
} __attribute__((packed)) BootParams;
