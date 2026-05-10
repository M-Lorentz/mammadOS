#include "vmm_util.h"

extern void kernel_end;
extern void kernel_end_phys;
#define kernel_off ((void*)&kernel_end - (void*)&kernel_end_phys)

void* v2p (void* vaddr, uint64_t* pml4) {
    uint32_t pml4t_index = ((uint64_t)vaddr >> 39) & 0x1FF;
    uint32_t pdpt_index = ((uint64_t)vaddr >> 30) & 0x1FF;
    uint32_t pdt_index = ((uint64_t)vaddr >> 21) & 0x1FF;
    uint32_t pt_index = ((uint64_t)vaddr >> 12) & 0x1FF;

    uint64_t* pdpt = (uint64_t*) (pml4[pml4t_index] & ADDR_MASK);
    uint64_t* pdt = (uint64_t*) (pdpt[pdpt_index] & ADDR_MASK);
    uint64_t* pt = (uint64_t*) (pdt[pdt_index] & ADDR_MASK);

    uint32_t* paddr = (uint32_t*) (pt[pt_index] & ADDR_MASK);
    return paddr;
}

void* p2v (void* paddr) {
    return (paddr + kernel_off);
}

void invlpgs (void* vaddr, size_t pg_count) {
    for (int i = 0;i < pg_count;i++) {
        invlpg (vaddr + i*PAGE_SIZE);
    }
}
