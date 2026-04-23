#pragma once
#include <stdint.h>
#include <video/vbe.h>
#include <video/edid.h>

int get_VESA_mode_info (uint16_t mode, vbe_mode_info_structure* vbis);
int set_VESA_mode (uint16_t mode);
int edid_check();
int edid_read(EDID* edid);
