#pragma once
#include <stdint.h>
#include "../../../cpu/cpu.h"

#define IA32_APIC_BASE_MSR 0x1B
#define IA32_APIC_BASE_MSR_ENABLE 0x800

uintptr_t get_apic_addr ();
void set_apic_addr (uintptr_t apic_addr);
