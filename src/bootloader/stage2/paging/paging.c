#include "paging.h"
#include <memdef.h>
#include <memory.h>
#include <video/vbe.h>

uint64_t* PML4T = (uint64_t*) PML4T_ADDR;
uint64_t* PDPT = (uint64_t*) PDPT_ADDR;
uint64_t* PDT = (uint64_t*) PDT_ADDR;
uint64_t* PT = (uint64_t*) PT_ADDR;
uint64_t* fb_PDT = (uint64_t*) fb_PDT_ADDR;
uint64_t* fb_PT = (uint64_t*) fb_PT_ADDR;

uint32_t size_in_page;
uint32_t required_tables;

void map_page(uint64_t paddr, uint64_t vaddr) {
    uint32_t pdpt_index = (vaddr >> 30) & 0x1FF;
    uint32_t pdt_index = (vaddr >> 21) & 0x1FF;
    uint32_t pt_index = (vaddr >> 12) & 0x1FF;

    // printf("pdpt_index: %x\tpdt_index: %x\t pt_index: %x\n", pdpt_index, pdt_index, pt_index);

    // printf("required_tables: %u \t size_in_page: %u\n", required_tables, size_in_page);

    PDPT[pdpt_index] = ((uint64_t) fb_PDT & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE;
    
    for (int i = 0;i < required_tables;i++) {
        fb_PDT[pdt_index + i] = (((uint64_t) fb_PT + (i*PAGE_SIZE)) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE;
    }

    for (int i = 0;i < required_tables;i++) {
        for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
            ((uint64_t*) ((uint64_t)fb_PT + (i*PAGE_SIZE)))[pt_index + j] = (((uint64_t)paddr + (j*PAGE_SIZE) + (i*PAGE_SIZE*ENTRIES_PER_PAGE)) & ADDR_MASK) | PT_PRESENT | PT_READ_WRITE | PT_PCD | PT_PWT;
        }
    }
}


void Paging_Init(uint32_t fb, uint32_t fb_size) {
    if(!check_A20()) {
        printf("--> [Error] A20 is not enabled!\n");
        return;
    }

    size_in_page = (fb_size / PAGE_SIZE) + 1;
    required_tables = (size_in_page / ENTRIES_PER_PAGE) + 1;

    memset(PML4T, 0, PAGE_SIZE);    // Clear the tables
    memset(PDPT, 0, PAGE_SIZE);    // Clear the tables
    memset(PDT, 0, PAGE_SIZE);    // Clear the tables
    memset(PT, 0, PAGE_SIZE);    // Clear the tables
    memset(fb_PDT, 0, PAGE_SIZE);    // Clear the tables
    memset(fb_PT, 0, required_tables * PAGE_SIZE);    // Clear the tables

    // Map page tables
    PML4T[0] = ((uint64_t) PDPT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDPT[0] = ((uint64_t) PDT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;
    PDT[0] = ((uint64_t) PT & ADDR_MASK) | PT_READ_WRITE | PT_PRESENT;

    // Fill the first page table for first 2 MiB
    for (int j = 0;j < ENTRIES_PER_PAGE;j++) {
        PT[j] = (j * PAGE_SIZE) | PT_PRESENT | PT_READ_WRITE;
    }
    map_page(fb, fb);

    // Finnaly set LME and enable paging
    load_mpl4t_addr(PML4T);     // Load the Page Map Level 4 Table into cr3
    enable_PAE();
    set_LME();
}
