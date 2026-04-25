#pragma once
#include <stdint.h>

typedef struct {
    uint64_t cr2, rdi, rsi, rbp, rsp_cp, rbx, rdx, rcx, rax;        // getting those shit regs from stack
    uint64_t interrupt, error;                                  // no need for comment, It's obvious
    uint64_t rip, cs, rflags, rsp, ss;                          // It's pushed to the stack by stupid CPU
} __attribute__((packed)) Pushed_Regs;

typedef void (*ISRHandler)(Pushed_Regs* regs);
void ISR_SetGates();
void ISR_Init();
void Set_Interrupt_Handler(int interrupt, ISRHandler handler);
