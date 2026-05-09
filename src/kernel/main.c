#include <stdint.h>
#include <video/vbe.h>
#include <bootparams.h>
#include <memory.h>
#include "arch/x86_64/idt.h"
#include "arch/x86_64/isr.h"
#include "arch/x86_64/irq.h"
#include "arch/x86_64/irq_handlers/handlers.h"
#include "arch/x86_64/apic/apic.h"
#include <memdef.h>
#include <memdetect.h>
#include <cpu/cpu.h>
#include <mm/pmm.h>

extern vbe_mode_info_structure vmis;
extern uintptr_t framebuffer;
extern PSFU_Header psfu_header;
extern uint8_t* glyph_data;
extern uintptr_t kernel_end;
extern uintptr_t kernel_end_phys;
extern uintptr_t kernel_start;
extern uintptr_t kernel_start_phys;

uint32_t print_mem_map(MemoryInfo mem_info);

void __attribute__((sysv_abi)) kmain() {
    // get boot parameteres
    BootParams* bp = (BootParams*) BOOT_PARAMS_ADDR;

    // setup vbe_mode_info_structure and psfu_header
    framebuffer = bp->vmis.framebuffer + 0xffffff8000000000;
    memcpy(&vmis, &(bp->vmis), sizeof(vmis));
    memcpy(&psfu_header, &(bp->psfu_header), sizeof(psfu_header));

    // set up screen
    clear_screen();
    printf("!!!!!! Hello from \"MAMMAD OS\" 64-bit kernel !!!!!!\n\n");
    printf("Selected highest resolution:   %dx%d\n", vmis.width, vmis.height);

    printf("kernel_start: %llp\n", &kernel_start);
    printf("kernel_end: %llp\n\n", &kernel_end);

    // set up IDT, ISR, IRQ
    IDT_Init();
    ISR_Init();
    IRQ_Init();
    printf("Kernel IDT, ISR, IRQ initialized\n");

    // print memory map that we got from bios
    printf("\nUsable memory map:\n");
    uint32_t total_mem = print_mem_map(bp->mem_info);
    printf("Total usable memory: %d MB\n\n", total_mem);
   
    // list cpu features
    printf("CPU vendor: \"%s\"\n", bp->cpu_vendor);
    list_cpu_features(&(bp->cpu_features));   
    if (is_apic_supported(&(bp->cpu_features))) {
        uintptr_t apic_addr = (uintptr_t) get_apic_addr();
        printf("APIC base: %p\n", (void*) apic_addr);
        // uint32_t* svt = (uint32_t*) ((uint64_t) apic_addr + 0xF0);
        // printf("SVT: %x\n", *svt);
    }

    printf("\n");
    pmm_init(&(bp->mem_info));
    printf("PMM Initialized\n");
    void* x = pmm_alloc(1);
    void* y = pmm_alloc(50);
    void* z = pmm_alloc(1);

    printf("Allocated 1 block at : %llp\n", x);
    printf("Allocated 100 blocks at : %llp\n", y);
    printf("Allocated 1 blocks at : %llp\n", z);
    // print_frees();
    pmm_free(x);
    // print_frees();
    pmm_free(y);
    void* c = pmm_alloc(10);
    pmm_free(z);
    void* f = pmm_alloc(30);
    void* w = pmm_alloc(1);
    printf("Allocated 10 blocks at : %llp\n", c);
    printf("Allocated 300 blocks at : %llp\n", f);
    printf("Allocated 1 blocks at : %llp\n", w);
    pmm_free(w);
    pmm_free(f);
    pmm_free(c);
    void* a = pmm_alloc(1024);
    printf("Allocated 1024 blocks at : %llp\n", a);
    pmm_free(a);

    while(1)
        __asm__ volatile ("hlt");
}

uint32_t print_mem_map(MemoryInfo mem_info) {
    uint64_t total = 0;
    for(int i = 0;i < mem_info.region_count;i++) {
        if(mem_info.map[i].type == MEM_USABLE) {
            total += mem_info.map[i].length;
            printf("\tBase: %llp\tSize: %llp\n", mem_info.map[i].base, mem_info.map[i].length/*, mem_info.map[i].Type*/);
        } else if (mem_info.map[i].type == MEM_BAD) {
            printf("!!!!!!!! Found BAD memory at: \tBase: %llp\tSize: %llp\n", mem_info.map[i].base, mem_info.map[i].length);
        }
    }
    return total / 0x100000;
}

