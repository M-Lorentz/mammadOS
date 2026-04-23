#include "cpu.h"
#include <video/vbe.h>

const char* CPU_FEATURES_EBX[] = {
    "BRAND_INDEX",
    "CFLUSH_LINE_SIZE",
    "APIC_ID_SPACE",
    "INITIAL_APIC_ID"
};

const char* CPU_FEATURES_ECX[] = {
    "SSE3",
    "PCLMUL",
    "DTES64",
    "MONITOR",
    "DS_CPL",
    "VMX",
    "SMX",
    "EST",
    "TM2",
    "SSSE3",
    "CID",
    "SDBG",
    "FMA",
    "CX16",
    "XTPR",
    "PDCM",
    "PCID",
    "DCA",
    "SSE4_1",
    "SSE4_2",
    "X2APIC",
    "MOVBE",
    "POPCNT",
    "ECX_TSC",
    "AES",
    "XSAVE",
    "OSXSAVE",
    "AVX",
    "F16C",
    "RDRAND",
    "HYPERVISOR"
};

const char* CPU_FEATURES_EDX[] = {
    "FPU",
    "VME",
    "DE",
    "PSE",
    "EBX_TSC",
    "MSR",
    "PAE",
    "MCE",
    "CX8",
    "APIC",
    "SEP",
    "MTRR",
    "PGE",
    "MCA",
    "CMOV",
    "PAT",
    "PSE36",
    "PSN",
    "CLFLUSH",
    "DS",
    "ACPI",
    "MMX",
    "FXSR",
    "SSE",
    "SSE2",
    "SS",
    "HTT",
    "TM",
    "IA64",
    "PBE"
};

void get_cpu_vendor(char* vendor) {
    cpuid_vendor(vendor);
}

void get_cpu_features(CPU_FEAT* features) {
   cpuid_features(features);
}

#define EBX_FEATURE_NUM 4
#define ECX_FEATURE_NUM 31
#define EDX_FEATURE_NUM 30
void list_cpu_features(CPU_FEAT* features) {
    printf("CPU features: ");
    for (int i = 0;i < EBX_FEATURE_NUM;i++)
        if (features->ebx & (0xFF << (i*8)))
            printf("%s, ", CPU_FEATURES_EBX[i]);
    for (int i = 0;i < ECX_FEATURE_NUM;i++)
        if (features->ecx & (1 << i))
            printf("%s, ", CPU_FEATURES_ECX[i]);
    for (int i = 0;i < EDX_FEATURE_NUM;i++)
        if (features->edx & (1 << i))
            printf("%s, ", CPU_FEATURES_EDX[i]);
    printf("\n");
}
