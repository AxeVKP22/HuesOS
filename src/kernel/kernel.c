#include "include/sys/io/io.h"
#include "include/sys/sti.h"

#include "kernel/ints/pic/pic.h"
#include "kernel/ints/idt/idt.h"

#include "include/lib/stdio.h"
#include "drivers/vbe/vbe.h"
#include "include/sys/terminal.h"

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
    initTerminals();
    terminal_t* kTerm = newTerminal();
    setTerminal(kTerm);

    sys_printf("HuesOS kernel v0.10!!, most unstable os ever");
    sys_printf("AxeVKP22 2026");
    sys_printf("type help for command list");

    sys_printf("\n");

    sys_printf(">");

    for (;;) {
        updateTerminal(kTerm);
    }
}
/*
sudo --preserve-env=WAYLAND_DISPLAY,XDG_RUNTIME_DIR \
qemu-system-i386 -device nec-usb-xhci,id=xhci -drive file=/dev/sda,format=raw,if=ide -boot c -m 128M -display sdl -monitor stdio
sudo dd if=//home/axe/gitProjects/HuesOS/HuesOS32Bit/build/os.img of=/dev/sda bs=4M status=progress conv=fsync
qemu-system-i386 -device nec-usb-xhci,id=xhci -drive format=raw,file=build/os.img -monitor stdio
*/