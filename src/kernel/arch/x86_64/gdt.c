// #include "gdt.h"
// GDTEntry g_gdts[5];
//
// void set_gate(int index, uint32_t base, uint32_t limit, uint8_t flags, uint8_t access) {
//     g_gdts[index].LimitLow = (limit & 0xFFFF);
//     g_gdts[index].BaseLow = (base & 0xFFFF);
//     g_gdts[index].BaseMiddle = ((base >> 16) & 0xFF);
//     g_gdts[index].AccessBytes = access;
//     g_gdts[index].LimitHi_Flags = (((limit >> 16) & 0xF) | (flags & 0xF0));
//     g_gdts[index].BaseHi = ((base >> 24) & 0xFF);
// }
//
// GDT_Descriptor g_gdt_desc;
// void x86_GDT_Load(GDT_Descriptor* descriptor, uint16_t codeSegment, uint16_t dataSegment);
//
// void GDT_Init() {
//     set_gate(0, 0, 0, 0, 0);
//     set_gate(1, 0, 0xFFFFF, 0x9A, 0xAF);
//     set_gate(2, 0, 0xFFFFF, 0x92, 0xAF);
//     set_gate(3, 0, 0xFFFFF, 0xF2, 0xAF);
//     set_gate(4, 0, 0xFFFFF, 0xF2, 0xAF);
//     g_gdt_desc.Size = (sizeof(g_gdts) - 1);
//     g_gdt_desc.Base = (uint32_t*) &g_gdt_desc;
//     x86_GDT_Load(&g_gdt_desc, 0x08, 0x10);
// }


// #define GDT_LIMIT_LOW(limit)                (limit & 0xFFFF)
// #define GDT_BASE_LOW(base)                  (base & 0xFFFF)
// #define GDT_BASE_MIDDLE(base)               ((base >> 16) & 0xFF)
// #define GDT_FLAGS_LIMIT_HI(limit, flags)    (((limit >> 16) & 0xF) | (flags & 0xF0))
// #define GDT_BASE_HIGH(base)                 ((base >> 24) & 0xFF)
// #define GDT_BASE_HIGHER(base)               ((base >> 32) & 0xFFFFFFFF)

// #define GDT_ENTRY(base, limit, flags, access) {              \
//     GDT_LIMIT_LOW(limit),                                    \
//     GDT_BASE_LOW(base),                                      \
//     GDT_BASE_MIDDLE(base),                                   \
//     access,                                                  \
//     GDT_FLAGS_LIMIT_HI(limit, flags),                        \
//     GDT_BASE_HIGH(base),                                     \
//     GDT_BASE_HIGHER(base),                                   \
//     0ULL                                                     \   
// }

// #define GDT_null set_gate(0, 0, 0, 0),
// #define GDT_Kernel_Code set_gate(0, 0xFFFFFFFF, 0x9A, 0xAF),
// #define GDT_Kernel_Data set_gate(0, 0xFFFFFFFF, 0x92, 0xAF),
// #define GDT_User_Code set_gate(0, 0xFFFFFFFF, 0xF2, 0xAF),
// #define GDT_User_Data set_gate(0, 0xFFFFFFFF, 0xF2, 0xAF)

// GDTEntry g_gdts[] = {
//     [0] = set_gate(0, 0, 0, 0),
//     [1] = set_gate(0, 0xFFFFFFFF, 0x9A, 0xAF),
//     [2] = set_gate(0, 0xFFFFFFFF, 0x92, 0xAF),
//     [3] = set_gate(0, 0xFFFFFFFF, 0xF2, 0xAF),
//     [4] = set_gate(0, 0xFFFFFFFF, 0xF2, 0xAF)
// };
