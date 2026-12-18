#include "ps2Keyboard.h"

volatile uint8_t ps2KeyBuffer = 0x00;

const Key* sys_ps2ReadKey(void) {
    while (ps2KeyBuffer == 0x00) {}

    uint8_t scanCode = ps2KeyBuffer;
    ps2KeyBuffer = 0x00;

    return &keyboard[scanCode];
}

void ps2KeyboardHandler(void) {
    uint8_t scanCode = inb(0x60);

    if (!(scanCode & 0x80)) {
        ps2KeyBuffer = scanCode;
    }

    outb(0x20, 0x20);
}