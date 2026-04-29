#include "irq.h"
#include "pic/pic.h"
#include "isr.h"
#include "irq_handlers/handlers.h"
#include <video/vbe.h>
#include <stddef.h>

IRQHandler Handlers[16];

void Common_Handler(Pushed_Regs* regs) {
    uint8_t irq = regs->interrupt - 0x20;
    if(Handlers[irq] != NULL)
        Handlers[irq](regs);
    else
        printf("Unhandled IRQ %d\n", irq);

    send_eoi(irq);
}

void IRQ_Init() {
    pic_init();
    for (int i = 0;i < 16;i++)
        Set_Interrupt_Handler(0x20 + i, Common_Handler);

    Handlers_Init();

    __asm__ volatile ("sti");
}

void IRQ_Set_Handler(int irq, IRQHandler handler) {
    Handlers[irq] = handler;
}
