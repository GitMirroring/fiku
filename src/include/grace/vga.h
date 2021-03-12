/*  vga.h - VGA related C functions

    This file is a part of Grace.
    Copyright (C) 2021 Akib Azmain Turja

    Grace is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    Grace is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#pragma once

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C"
{
#endif

struct vga_curpos
{
    uint8_t y;
    uint8_t x;
};

enum vga_color
{
    vga_color_black           = 0x0,
    vga_color_blue            = 0x1,
    vga_color_green           = 0x2,
    vga_color_cyan            = 0x3,
    vga_color_red             = 0x4,
    vga_color_magenta         = 0x5,
    vga_color_brown           = 0x6,
    vga_color_light_grey      = 0x7,
    vga_color_dark_grey       = 0x8,
    vga_color_light_blue      = 0x9,
    vga_color_light_green     = 0xa,
    vga_color_light_cyan      = 0xb,
    vga_color_light_red       = 0xc,
    vga_color_light_magenta   = 0xd,
    vga_color_light_brown     = 0xe,
    vga_color_white           = 0xf
};

struct vga_color_pair
{
    vga_color fg;
    vga_color bg;
};

void vga_init();

void vga_clear();

void vga_putc(char ch);

void vga_flush();

void vga_curmove(uint8_t y, uint8_t x);

vga_curpos vga_getcurpos();

void vga_write(const char* data, size_t count);

void vga_setcolor(vga_color fg, vga_color bg);

vga_color_pair vga_getcolor();

#ifdef __cplusplus
}
#endif
