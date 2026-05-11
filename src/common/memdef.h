#pragma once

// MLFS headers
#define ROOT_ENTRIES_ADDR    0x40000
#define BOOT_HEADER_ADDR     0x40200

// Kernel ELF Load Address
#define KERNEL_ELF_ADDR      0x40400

// Boot parameters
#define BOOT_PARAMS_ADDR     0x70000

// PSF font buffer
#define GLYPH_DATA_ADDR      0x71000

// paging and vesa memory map
#define PML4T_PADDR           0x108000
#define PDPT_ADDR            0x109000
#define PDT_ADDR             0x10a000
#define PT_ADDR              0x10b000
#define fb_PT_ADDR           0x130000

