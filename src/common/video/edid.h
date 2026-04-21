#pragma once
#include <stdint.h>

typedef struct {
    uint8_t seperate_sync:1;
    uint8_t composite_sync:1;
    uint8_t sync_on_green:1;
    uint8_t unused:2;
    uint8_t voltage_level:2;        // 00 = 0.700V/0.300V, 01 = 0.714V/0.286V, 10 = 0.100V/0.400V, 11 = reserved 
    uint8_t signal_type:1;          // 0 = Analog, 1 = Digital
} __attribute__((packed)) Video_Input_Type;

typedef struct {
    uint8_t unused1:3;
    uint8_t display_type:1;         // 0 = Non-RGB, 1 = RGB
    uint8_t unused2:1;
    uint8_t active_off_supported:1;
    uint8_t suspend_supported:1;
    uint8_t standby_supported:1;
} __attribute__((packed)) DPMS_Flags;

typedef struct {
    uint8_t green_red_xy;
    uint8_t white_blue_xy;
    uint8_t red_y;
    uint8_t red_x;
    uint8_t green_y;
    uint8_t green_x;
    uint8_t blue_y;
    uint8_t blue_x;
    uint8_t white_y;
    uint8_t white_x;
} __attribute__((packed)) Chroma_Information;

typedef struct {            // I guess this is wrong but whatever
    uint8_t vertical_refresh_frequency:6;
    uint8_t aspect_ration:2;
    uint8_t dunno_wtf;
} __attribute__((packed)) Standard_Timing;

typedef struct  {
    uint8_t horz_freq;
    uint8_t vert_freq;
    uint8_t horz_active_time;
    uint8_t horz_blanking_time;
    uint8_t horz_time_extentions;
    uint8_t vert_active_time;
    uint8_t vert_blanking_time;
    uint8_t vert_time_extensions;
    uint8_t horz_sync_off;
    uint8_t horz_sync_pulsewidth;
    uint8_t horz_sync_off_pulsewidth;
    uint8_t unknow_sync_off_pulsewidth;
    uint8_t horz_img_size;
    uint8_t vert_img_size;
    uint8_t img_size_extensions;
    uint8_t horz_border;
    uint8_t vert_border;
    uint8_t display_type;
} __attribute__((packed)) EDID_Detiled_Timing;

typedef struct {
    uint8_t padding[8];
    uint16_t manufaturerID;
    uint16_t monitor_EDID_ID;
    uint32_t serial_num;
    uint8_t manufatureWeek;
    uint8_t manufatureYear;
    uint8_t EDID_version;
    uint8_t EDID_revision;
    Video_Input_Type video_input_type;
    uint8_t max_horz_size;
    uint8_t max_vert_size;
    uint8_t gamma_factor;
    DPMS_Flags dpms_flags;
    Chroma_Information chroma_information;
    uint8_t established_timings;
    uint8_t established_timings2;
    Standard_Timing standarad_timing[8];
    EDID_Detiled_Timing detailed_timing_description[4];
    uint8_t unused;
    uint8_t checksum;
} __attribute__((packed)) EDID;
