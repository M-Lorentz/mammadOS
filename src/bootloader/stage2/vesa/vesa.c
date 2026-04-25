#include "vesa.h"
#include <fs/mlfs.h>
#include <memory.h>

int biggest = 0;
extern PSFU_Header psfu_header;
extern PSF1_Header psf1_header;
extern vbe_mode_info_structure vmis;
extern uint8_t* glyph_data;

extern uint8_t* glyph_data;
extern vbe_mode_info_structure vmis;
 
void VESA_init (EDID* edid, uint8_t drive_num) {
    Entry* entry = OpenFile("/Greek-TerminusBold22x11.psf", drive_num);
    ReadFile(entry, glyph_data, drive_num);
    memcpy(&psfu_header, glyph_data, sizeof(psfu_header));
    glyph_data += sizeof(psfu_header);

    CloseFile(entry);
    if(!edid_check()) {
        printf("--> <*ERR*> EDID Installaion check error!\n");
        panic();
    }
    edid_read(edid);
}

void get_VESA_modes (vbe_info_structure* vis) {
    int i = 1;
    while (vis->video_modes[i] & 0xFFFF) {
        if(get_VESA_mode_info(vis->video_modes[i], &vmis)) {
            if (vmis.height == 800 && vmis.width == 1280 && vmis.bpp == 32) {
                biggest = vis->video_modes[i];
                return;
            }
        }
        i++;
    }
    printf("There is no 32 bit mode!\n");
    panic();
}

void change_VESA_mode() {
    set_VESA_mode(biggest | 0x4000);
    uint32_t color = 0x001B1922;
    uint32_t total_pixels = vmis.width * vmis.height;
    fill_screen(color, (uint32_t*) vmis.framebuffer, total_pixels);
}

