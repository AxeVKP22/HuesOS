#include "include/lib/memcpy.h"
#include "include/sys/io/io.h"
#include "include/sys/sti.h"

#include "include/type.h"

#include "drivers/vbe/vbe.h"

#include "drivers/usb/usb.h"
#include "drivers/ps2/ps2.h"

#include "kernel/ints/pic/pic.h"
#include "kernel/ints/idt/idt.h"

typedef struct {
    uint8_t bootDrive;
    uint16_t graphicsMode;
    uint16_t vbeStructPtr;
} kInfo;

void kmain(kInfo *info) {
    remapPic();
    initIDT();
    sti();
    initVBE();

    for (;;) {
        for (uint32_t y = 0; y < fb->height; y++) {
            for (uint32_t x = 0; x < fb->width; x++) {

                uint8_t r = (x * 255) / fb->width;
                uint8_t g = (y * 255) / fb->height;
                uint8_t b = 128;

                uint32_t color =
                    (r << 16) |
                    (g << 8) |
                    b;

                putPixel(x, y, color);
            }
        }
    }
}
/*
sudo --preserve-env=WAYLAND_DISPLAY,XDG_RUNTIME_DIR \
qemu-system-i386 -device nec-usb-xhci,id=xhci -drive file=/dev/sda,format=raw,if=ide -boot c -m 128M -display sdl -monitor stdio
sudo dd if=//home/axe/gitProjects/HuesOS/HuesOS32Bit/build/os.img of=/dev/sda bs=4M status=progress conv=fsync
qemu-system-i386 -device nec-usb-xhci,id=xhci -drive format=raw,file=build/os.img -monitor stdio
*/