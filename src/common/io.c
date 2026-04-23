#include "io.h"

void NMI_enable() {
    x86_outb(0x70, x86_inb(0x70) & 0x7F);
    x86_inb(0x71);
}

void NMI_disable() {
    x86_outb(0x70, x86_inb(0x70) | 0x80);
    x86_inb(0x71);
}
