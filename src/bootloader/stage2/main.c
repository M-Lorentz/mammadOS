#include <fs/mlfs.h>
#include <memdetect.h>
#include <bootparams.h>
#include <disk/ahci/ahci.h>
#include <x86/gdt.h>
#include <x86/idt.h>
#include <x86/isr.h>
#include <cpu/cpu.h>
#include <paging/paging.h>
#include <elf/elf.h>
#include <memory.h>
#include <video/vbe.h>
#include <memdef.h>

void set_gate_64(int index, uint64_t base, uint32_t limit, uint8_t flags, uint8_t access);

uint32_t* KernelLoadAddr;
uint32_t* ELFLoadAddr = (uint32_t*) KERNEL_ELF_ADDR; // Free memory
BootParams* boot_params = (BootParams*) BOOT_PARAMS_ADDR;

typedef void (*Kernel)(GDT64_Descriptor* gdt_desc);

GDT64_Descriptor g_gdt64_desc;
GDTEntry g_gdt64[3];

extern vbe_mode_info_structure vmis;
extern uintptr_t framebuffer;
extern PSFU_Header psfu_header;
EDID edid;

int __attribute__((cdecl)) main(uint32_t drive_num, vbe_info_structure* vbe) {
    // Initialize MLFS+ with BIOS   (I'll use drivers for ATA, AHCI and other in kernel)
    MLFS_init(drive_num);

    VESA_init(&edid, drive_num);
    get_VESA_modes(vbe);
    change_VESA_mode();
    framebuffer = vmis.framebuffer;

    // Get memory map
    MemoryInfo mem_info;
    if(!GetMemoryMap(&mem_info)) {
        printf("couldn't get memory map!\n");
        goto suicide;
    }

    // Initializing paging
    Paging_Init(vmis.framebuffer, (vmis.width * vmis.height * (vmis.bpp/8)));
    printf("--> IA32e Paging is Initialized\n");

    // Load the kernel with beautiful MLFS+
    LoadKernelELF("/kernel.elf", drive_num, ELFLoadAddr, (void**) &KernelLoadAddr);

    // CPU Identification
    char vendor[13] = {0};
    cpuid_vendor(vendor);
    CPU_FEAT cpu_features;
    cpuid_features(&cpu_features);

    // check for long mode
    if (!check_long_mode()) {
        printf("##### > 64 bit long mode is not supported!\n");
        goto suicide;
    }

    // ISR, IDT, GDT for bootloader
    GDT_Init();
    IDT_Init();
    ISR_Init();
    printf("--> booloader GDT & IDT & ISR Initialized\n");

    // Setting up 64 bit GDT for LM
    set_gate_64(0, 0, 0, 0, 0);
    set_gate_64(1, 0, 0xFFFFF, 0xA0, 0x9A);
    set_gate_64(2, 0, 0xFFFFF, 0xC0, 0x92);

    g_gdt64_desc.Base = (uint64_t*) g_gdt64;
    g_gdt64_desc.limit = (sizeof(g_gdt64) - 1);

    // fill the boot parameters
    memcpy(&(boot_params->mem_info), &mem_info, sizeof(MemoryInfo));
    memcpy(&(boot_params->vmis), &vmis, sizeof(vbe_mode_info_structure));
    memcpy(&(boot_params->psfu_header), &psfu_header, sizeof(PSFU_Header));
    memcpy(&(boot_params->cpu_features), &cpu_features, sizeof(CPU_FEAT));
    memcpy(&(boot_params->cpu_vendor), vendor, sizeof(vendor));

    // call kernel entry
    Kernel Kmain = (Kernel) KernelLoadAddr;
    Kmain(&g_gdt64_desc);

suicide:
    while(1)
        __asm__ volatile ("hlt");
}

void set_gate_64(int index, uint64_t base, uint32_t limit, uint8_t flags, uint8_t access) {
    g_gdt64[index].LimitLow = (limit & 0xFFFF);
    g_gdt64[index].BaseLow = (base & 0xFFFF);
    g_gdt64[index].BaseMiddle = ((base >> 16) & 0xFF);
    g_gdt64[index].AccessBytes = access;
    g_gdt64[index].LimitHi_Flags = (((limit >> 16) & 0xF) | (flags & 0xF0));
    g_gdt64[index].BaseHi = ((base >> 24) & 0xFF);
}
