#include <stdint.h>
#include <video/vbe.h>
#include <bootparams.h>
#include <memory.h>

extern vbe_mode_info_structure vmis;
extern PSFU_Header psfu_header;
extern uint8_t* glyph_data;

void __attribute__((sysv_abi)) kmain() {
    BootParams* bp = (BootParams*) 0x60000;

    // setup vbe_mode_info_structure and psfu_header
    memcpy(&vmis, &(bp->vmis), sizeof(vmis));
    memcpy(&psfu_header, &(bp->psfu_header), sizeof(psfu_header));


    uint32_t color = 0x001B1922;
    uint32_t total_pixels = vmis.width * vmis.height;
    glyph_data += psfu_header.headersize;
    fill_screen64(color, (uint32_t*) vmis.framebuffer, total_pixels);

    printf("!!!!!! Hello from MAMMAD OS 64 bit !!!!!!");
    while(1);
}
