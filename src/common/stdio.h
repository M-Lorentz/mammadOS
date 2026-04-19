#pragma once

#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>

void setCurPos(int x, int y);
uint16_t getCurPos();
void clearScr();
void putc(const char chr);
void print_buffer(const char* msg, const void* buffer, uint32_t count);
void printf(const char* fmt, ...);
