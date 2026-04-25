#include <stdint.h>
#include <video/vbe.h>
#include <bootparams.h>
#include <memory.h>
#include "arch/x86_64/idt.h"
#include "arch/x86_64/isr.h"
#include "arch/x86_64/irq.h"
#include "arch/x86_64/irq_handlers/handlers.h"

extern vbe_mode_info_structure vmis;
extern PSFU_Header psfu_header;
extern uint8_t* glyph_data;

void __attribute__((sysv_abi)) kmain() {
    BootParams* bp = (BootParams*) 0x60000;

    // setup vbe_mode_info_structure and psfu_header
    memcpy(&vmis, &(bp->vmis), sizeof(vmis));
    memcpy(&psfu_header, &(bp->psfu_header), sizeof(psfu_header));

    clear_screen();
    printf("!!!!!! Hello from \"MAMMAD OS\" 64-bit kernel !!!!!!\n\n");

    IDT_Init();
    ISR_Init();
    IRQ_Init();

    while(1);
}
