#include "gdt.h"

GDTEntry g_gdts[3];
GDT_Descriptor g_gdt_desc;

void set_gate(int index, uint32_t base, uint32_t limit, uint8_t flags, uint8_t access) {
    g_gdts[index].LimitLow = (limit & 0xFFFF);
    g_gdts[index].BaseLow = (base & 0xFFFF);
    g_gdts[index].BaseMiddle = ((base >> 16) & 0xFF);
    g_gdts[index].AccessBytes = access;
    g_gdts[index].LimitHi_Flags = (((limit >> 16) & 0xF) | (flags & 0xF0));
    g_gdts[index].BaseHi = ((base >> 24) & 0xFF);
}

void GDT_Init() {
    set_gate(0, 0, 0, 0, 0);
    set_gate(1, 0, 0xFFFFF, 0xC0, 0x9A);
    set_gate(2, 0, 0xFFFFF, 0xC0, 0x92);
    set_gate(3, 0, 0xFFFFF, 0x00, 0x9A);
    set_gate(4, 0, 0xFFFFF, 0x00, 0x92);
    g_gdt_desc.Size = (sizeof(g_gdts) - 1);
    g_gdt_desc.Base = (uint32_t*) g_gdts;
    x86_GDT_Load(&g_gdt_desc, 0x08, 0x10);
}

