#include "vbe.h"
#include <stdio.h>

int biggest = 0;
void list_VESA_modes (vbe_info_structure* vis, vbe_mode_info_structure* vmis_p) {
    vbe_mode_info_structure vmis;
    // uint16_t highest_res = 0;
    int i = 1;
    while (vis->video_modes[i] & 0xFFFF) {
        if(get_VESA_mode_info(vis->video_modes[i], &vmis)) {
            // if (vmis.height * vmis.width * vmis.bpp > highest_res && (vmis.width * 10) == (vmis.height * 16)) {
            if (vmis.height == 800 && vmis.width == 1280) {
                // highest_res = vmis.bpp * vmis.height * vmis.width;
                biggest = vis->video_modes[i];
            }
        }
        i++;
    }
    printf("Highest resolution-->  mode: %x\n", biggest);
    get_VESA_mode_info(biggest, vmis_p);
}

void change_VESA_mode() {
    printf("ret: %d\n", set_VESA_mode(biggest | 0x4000));
}

