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
    Entry* entry = OpenFile("/Greek-TerminusBold20x10.psf", drive_num);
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
    uint16_t biggest_width = 0;
    vbe_mode_info_structure vmis_check;
    while (vis->video_modes[i] != 0xFFFF) {
        if(get_VESA_mode_info(vis->video_modes[i], &vmis_check)) {
            if (vmis_check.width > biggest_width && vmis_check.bpp == 32) {
                biggest = vis->video_modes[i];
                biggest_width = vmis_check.width;
            }
        } else {
            panic();
        }
        i++;
    }
    get_VESA_mode_info(biggest, &vmis);
}

void change_VESA_mode() {
    set_VESA_mode(biggest | 0x4000);
    uint32_t color = 0x001B1922;
    uint32_t total_pixels = vmis.width * vmis.height;
    fill_screen(color, (uint32_t*) vmis.framebuffer, total_pixels);
}

