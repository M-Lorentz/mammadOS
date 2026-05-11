#include "paging.h"
#include <memdef.h>
#include <memory.h>
#include <video/vbe.h>

uint64_t* PML4T = (uint64_t*) PML4T_PADDR;
uint64_t* PDPT_HK = (uint64_t*) PDPT_ADDR;
uint64_t* PDT_HK = (uint64_t*) PDT_ADDR;
uint64_t (*PT_HK) [512] = (uint64_t (*) [512]) PT_ADDR;
uint64_t* fb_PT = (uint64_t*) fb_PT_ADDR;
uint64_t PDPT_LK[512] __attribute__((aligned(0x1000)));
uint64_t PDT_LK[512] __attribute__((aligned(0x1000)));
uint64_t PT_LK[512] __attribute__((aligned(0x1000)));
uint64_t fb_PDT[512] __attribute__((aligned(0x1000)));

uint32_t size_in_page;
uint32_t required_tables;

void map_framebuffer_page(uint64_t paddr, uint64_t vaddr) {
    uint32_t pml4t_index = (vaddr >> 39) & 0x1FF;
    uint32_t pdpt_index = (vaddr >> 30) & 0x1FF;
    uint32_t pdt_index = (vaddr >> 21) & 0x1FF;
    uint32_t pt_index = (vaddr >> 12) & 0x1FF;

    // PDPT_HK is already mapped in PML4T
    PDPT_HK[pdpt_index] = (((uint64_t) fb_PDT) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE;

    for (int i = 0;i < required_tables;i++) {
        fb_PDT[pdt_index + i] = (((uint64_t) fb_PT + (i*PAGE_SIZE)) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE;
    }

    for (int i = 0;i < required_tables;i++) {
        for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
            ((uint64_t*) ((uint64_t)fb_PT + (i*PAGE_SIZE)))[pt_index + j] = (((uint64_t)paddr + (j*PAGE_SIZE) + (i*PAGE_SIZE*ENTRIES_PER_PAGE)) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE | PT_PCD | PT_PWT;
        }
    }
}

uint32_t* V2P (uint64_t vaddr) {
    uint32_t pml4t_index = (vaddr >> 39) & 0x1FF;
    uint32_t pdpt_index = (vaddr >> 30) & 0x1FF;
    uint32_t pdt_index = (vaddr >> 21) & 0x1FF;
    uint32_t pt_index = (vaddr >> 12) & 0x1FF;

    uint64_t* pdpt = (uint64_t*) (PML4T[pml4t_index] & 0xFFFFF000);
    uint64_t* pdt = (uint64_t*) (pdpt[pdpt_index] & 0xFFFFF000);
    uint64_t* pt = (uint64_t*) (pdt[pdt_index] & 0xFFFFF000);

    uint32_t* paddr = (uint32_t*) (pt[pt_index] & 0xFFFFF000);
    return paddr;
}

void Paging_Init(uint32_t fb, uint32_t fb_size) {
    if(!check_A20()) {
        printf("--> [Error] A20 is not enabled!\n");
        return;
    }

    size_in_page = (fb_size / PAGE_SIZE) + 1;
    required_tables = (size_in_page / ENTRIES_PER_PAGE) + 1;

    memset(PML4T, 0, PAGE_SIZE);    // Clear the tables
    memset(PDPT_LK, 0, PAGE_SIZE);    // Clear the tables
    memset(PDPT_HK, 0, PAGE_SIZE);    // Clear the tables
    memset(PDT_LK, 0, PAGE_SIZE);    // Clear the tables
    memset(PDT_HK, 0, PAGE_SIZE);    // Clear the tables
    memset(PT_LK, 0, PAGE_SIZE);    // Clear the tables
    memset(fb_PDT, 0, PAGE_SIZE);    // Clear the tables
    memset(PT_HK, 0, 16 * PAGE_SIZE);    // Clear the tables
    memset(fb_PT, 0, required_tables * PAGE_SIZE);    // Clear the tables

    // Map bootloader page tables
    PML4T[0] = ((uint64_t) PDPT_LK & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDPT_LK[0] = ((uint64_t) PDT_LK & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDT_LK[0] = ((uint64_t) PT_LK & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;

    for (int i = 0;i < ENTRIES_PER_PAGE/2;i++) {
        PT_LK[i] = (i * PAGE_SIZE) | PT_PRESENT | PT_READ_WRITE;
    }

    // Map higher half page tables
    PML4T[511] = ((uint64_t) PDPT_HK & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDPT_HK[0] = ((uint64_t) PDT_HK & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;

    for (int i = 0;i < 16;i++) {
        PDT_HK[i] = ((uint64_t) PT_HK[i] & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    }

    // fill higher half for kernel
    for (int j = ENTRIES_PER_PAGE/2;j < ENTRIES_PER_PAGE;j++) {
        PT_HK[0][j] = (j * PAGE_SIZE) | PT_PRESENT | PT_READ_WRITE;
    }
    for (int i = 1;i < 16;i++) {
        for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
            PT_HK[i][j] = (0x200000 * i + j * PAGE_SIZE) | PT_PRESENT | PT_READ_WRITE;
        }
    }

    // map vesa frambuffer
    map_framebuffer_page(fb, fb + 0xffffff8000000000);

    // Finnaly set LME and enable paging
    load_mpl4t_addr(PML4T);     // Load the Page Map Level 4 Table into cr3
    enable_PAE();
    set_LME();
}
