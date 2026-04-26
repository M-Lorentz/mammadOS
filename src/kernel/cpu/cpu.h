#pragma once 
#include <stdint.h>

#define EBX_FEATURE_NUM 4
#define ECX_FEATURE_NUM 31
#define EDX_FEATURE_NUM 30

typedef struct {
    int ebx;
    int ecx;
    int edx;
} __attribute__((packed)) CPU_FEAT;

void list_cpu_features(CPU_FEAT* features);
