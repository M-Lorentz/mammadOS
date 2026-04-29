#include "apic.h"

uintptr_t get_apic_addr () {
    uintptr_t apic_addr = read_msr(IA32_APIC_BASE_MSR);
    return (apic_addr & 0x000FFFFFF000);
}

void set_apic_addr (uintptr_t apic_addr) {
    uint64_t rax, rdx;
    rax = ((apic_addr & 0xFFFFF000) | IA32_APIC_BASE_MSR_ENABLE);
    rdx = ((apic_addr >> 32) & 0x0F);
    write_msr(IA32_APIC_BASE_MSR, rax, rdx);
}
