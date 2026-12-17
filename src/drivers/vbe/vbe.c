#include "drivers/vbe/vbe.h"

framebuffer_t* fb = (framebuffer_t*)0x5200;

void initVBE(void) {
    if (!(fb->attributes & (1 << 7)))
        return;

    if (fb->bpp != 32)
        return;

}

void putPixel(uint32_t x, uint32_t y, uint32_t color) {
    if (x >= fb->width || y >= fb->height)
        return;

    volatile uint32_t* pixels =
        (volatile uint32_t*)fb->framebuffer;

    pixels[(y * fb->pitch / 4) + x] = color;
}