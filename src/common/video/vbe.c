#include "vbe.h"
#include <memdef.h>

vbe_mode_info_structure vmis;
uintptr_t framebuffer;
PSFU_Header psfu_header;
PSF1_Header psf1_header;
uint8_t* glyph_data = (uint8_t*) GLYPH_DATA_ADDR;

uint16_t x_pos = 0;
uint16_t y_pos = 0;

void put_pixel(int x, int y, uint32_t color) {
    // uintptr_t fb = framebuffer;
//
    uint8_t* addr = (uint8_t*)framebuffer + (y * vmis.pitch) + (x * (vmis.bpp / 8));

    *(uint32_t*)addr = color;
}

void put_char(unsigned char c, int x, int y, uint32_t fg_color) {
    int bytes_per_line = (psfu_header.width + 7) / 8;
    uint8_t *glyph = glyph_data + (c * psfu_header.bytesperglyph);

    for (int cy = 0; cy < psfu_header.height; cy++) {
        uint8_t *row = glyph + (cy * bytes_per_line);

        for (int cx = 0; cx < psfu_header.width; cx++) {
            int byte_idx = cx / 8;
            int bit_idx = 7 - (cx % 8);
            if (row[byte_idx] & (1 << bit_idx))
                put_pixel(x + cx, y + cy, fg_color);
        }
    }
}

void clear_screen() {
    uint32_t color = 0x001B1922;
    uint32_t total_pixels = vmis.width * vmis.height;
    glyph_data += psfu_header.headersize;
    fill_screen64(color, (uint64_t*) framebuffer, total_pixels);
}

void putc(const char chr) {
    switch (chr) {
        case '\n':
            y_pos++;
            x_pos = 0;
            break;
        case '\t':
            x_pos += 4;
            break;
        default:
            if ((vmis.width / 11) == x_pos) {
                x_pos = 0;
                y_pos++;
            }
            put_char(chr, 11 * x_pos + 5, 22 * y_pos + 4, 0x00FFFFFF);
            x_pos++;
            break;
    }
}

void puts(const char* str) {
    while (*str) {
        putc(*str);
        str++;
    }
}

//
// The main function goes here which is printf!
//

#define PRINTF_STATE_NORMAL         0
#define PRINTF_STATE_LENGTH         1
#define PRINTF_STATE_LENGTH_SHORT   2
#define PRINTF_STATE_LENGTH_LONG    3
#define PRINTF_STATE_SPEC           4

#define PRINTF_LENGTH_DEFAULT       0
#define PRINTF_LENGTH_SHORT_SHORT   1
#define PRINTF_LENGTH_SHORT         2
#define PRINTF_LENGTH_LONG          3
#define PRINTF_LENGTH_LONG_LONG     4


const char g_HexChars[] = "0123456789abcdef";

void printf_unsigned(unsigned long long number, int radix) {
    char buffer[32];
    int pos = 0;

    do {
        unsigned long long rem = number % radix;
        number /= radix;
        buffer[pos++] = g_HexChars[rem];
    } while (number > 0);

    // print number in reverse order
    while (--pos >= 0)
        putc(buffer[pos]);
}

void printf_signed(long long number, int radix) {
    if (number < 0) {
        putc('-');
        printf_unsigned((unsigned long long)(-number), radix);
    }
    else {
        printf_unsigned((unsigned long long)number, radix);
    }
}

void print_buffer(const char* msg, const void* buffer, uint32_t count) {
    const uint8_t* u8Buffer = (const uint8_t*)buffer;
    
    puts(msg);
    for (uint16_t i = 0; i < count; i++)
    {
        putc(g_HexChars[u8Buffer[i] >> 4]);
        putc(g_HexChars[u8Buffer[i] & 0xF]);
    }
    puts("\n");
}

void printf(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    int state = PRINTF_STATE_NORMAL;
    int length = PRINTF_LENGTH_DEFAULT;
    bool number = false;
    bool sign = false;
    int radix = 10;

    while (*fmt) {
        switch (state) {
            case PRINTF_STATE_NORMAL:
                switch (*fmt) {
                    case '%':   state = PRINTF_STATE_LENGTH;
                                break;
                    default:    putc(*fmt);
                                break;
                }
                break;

            case PRINTF_STATE_LENGTH:
                switch (*fmt) {
                    case 'h':   length = PRINTF_LENGTH_SHORT;
                                state = PRINTF_STATE_LENGTH_SHORT;
                                break;
                    case 'l':   length = PRINTF_LENGTH_LONG;
                                state = PRINTF_STATE_LENGTH_LONG;
                                break;
                    default:    goto PRINTF_STATE_SPEC_;
                }
                break;

            case PRINTF_STATE_LENGTH_SHORT:
                if (*fmt == 'h') {
                    length = PRINTF_LENGTH_SHORT_SHORT;
                    state = PRINTF_STATE_SPEC;
                }
                else goto PRINTF_STATE_SPEC_;
                break;

            case PRINTF_STATE_LENGTH_LONG:
                if (*fmt == 'l') {
                    length = PRINTF_LENGTH_LONG_LONG;
                    state = PRINTF_STATE_SPEC;
                }
                else goto PRINTF_STATE_SPEC_;
                break;

            case PRINTF_STATE_SPEC:
            PRINTF_STATE_SPEC_:
                switch (*fmt) {
                    case 'c':   putc((char)va_arg(args, int));
                                break;

                    case 's':   puts(va_arg(args, const char*));
                                break;

                    case '%':   putc('%');
                                break;

                    case 'd':
                    case 'i':   number = true; radix = 10; sign = true;
                                break;

                    case 'u':   number = true; radix = 10; sign = false;
                                break;

                    case 'X':
                    case 'x':
                    case 'p':   number = true; radix = 16; sign = false;
                                puts("0x");
                                break;

                    case 'o':   number = true; radix = 8; sign = false;
                                puts("0o");
                                break;

                    // ignore invalid spec
                    default:    break;
                }

                // handle numbers
                if (number) {
                    if (sign) {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT:     printf_signed(va_arg(args, int), radix);
                                                            break;

                            case PRINTF_LENGTH_LONG:        printf_signed(va_arg(args, long), radix);
                                                            break;

                            case PRINTF_LENGTH_LONG_LONG:   printf_signed(va_arg(args, long long), radix);
                                                            break;
                        }
                    }
                    else {
                        switch (length) {
                            case PRINTF_LENGTH_SHORT_SHORT:
                            case PRINTF_LENGTH_SHORT:
                            case PRINTF_LENGTH_DEFAULT:     printf_unsigned(va_arg(args, unsigned int), radix);
                                                            break;

                            case PRINTF_LENGTH_LONG:        printf_unsigned(va_arg(args, unsigned long), radix);
                                                            break;

                            case PRINTF_LENGTH_LONG_LONG:   printf_unsigned(va_arg(args, unsigned long long), radix);
                                                            break;
                        }
                    }
                }

                // reset state
                state = PRINTF_STATE_NORMAL;
                length = PRINTF_LENGTH_DEFAULT;
                radix = 10;
                sign = false;
                number = false;
                break;
        }

        fmt++;
    }

    va_end(args);
}

