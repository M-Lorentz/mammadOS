#pragma once

// MLFS headers
#define ROOT_ENTRIES_ADDR    0x20000
#define BOOT_HEADER_ADDR     0x20200

// Kernel ELF Load Address
#define KERNEL_ELF_ADDR      0x20400

// paging and vesa memory map
#define PML4T_ADDR           0x60000
#define PDPT_ADDR            0x61000
#define PDT_ADDR             0x62000
#define PT_ADDR              0x63000
#define fb_PDT_ADDR          0x64000
#define fb_PT_ADDR           0x65000

// PSF font buffer
#define GLYPH_DATA_ADDR      0x71000

// Boot parameters
#define BOOT_PARAMS_ADDR     0x70000


