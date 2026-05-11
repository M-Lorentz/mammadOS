#include "vmm_util.h"

extern void kernel_end;
extern void kernel_end_phys;
#define kernel_off ((void*)&kernel_end - (void*)&kernel_end_phys)

void* v2p (void* vaddr) {
    return (vaddr - kernel_off);
}

void* p2v (void* paddr) {
    return (paddr + kernel_off);
}

void invlpgs (void* vaddr, size_t pg_count) {
    for (int i = 0;i < pg_count;i++) {
        invlpg (vaddr + i*PAGE_SIZE);
    }
}
