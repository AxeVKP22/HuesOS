#include "drivers/vga/vga.h"

int cursorX = 0;
int cursorY = 0;

void putChar(Key key, uint8_t color) {
    uint16_t pos = cursorY * 80 + cursorX;

    uint8_t data[] = {key.ascii, color};
    uint32_t address = FRAMEBUFFER + pos * 2;

    memcpy(data, (void*)address, 2);
    switch (key.scancode) {
        case 0x0E:
            cursorX--;
            break;
        case 0x1C:
            newLine();
            break;
        default:
            cursorX++;
            break;
    }


    if (cursorX >= 80) {
        cursorX = 0;
        cursorY++;
    }
    else if (cursorX < 0) {
        cursorX = 79;
        cursorY--;
    }
    else if (cursorY >= 25) {
        cursorY = 0;
    }
    setCursorPos(cursorX, cursorY);
}


void putString(const char* str, uint8_t color) {
    while (*str) {
        putChar((Key){.ascii = *str++, .scancode = 0}, color);
    }
}

void setCursorPos(uint8_t x, uint8_t y) {
    cursorX = x;
    cursorY = y;

    uint16_t pos = cursorY * 80 + cursorX;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void newLine() {
    cursorX = 0;
    cursorY++;
    if (cursorY >= 25) {
        cursorY = 0;
    }
    uint16_t pos = cursorY * 80 + cursorX;

    outb(0x3D4, 0x0F);
    outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E);
    outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
}

void clearScreen(uint8_t color) {
    uint16_t blank = (color << 8) | ' ';
    for (int i = 0; i < 80 * 25; i++) {
        memcpy(&blank, (void*)(FRAMEBUFFER + i * 2), 2);
    }
    cursorX = 0;
    cursorY = 0;
    setCursorPos(cursorX, cursorY);
}