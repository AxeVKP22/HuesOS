#include "drivers/vbe/vbe.h"
#include "include/lib/stdio.h"
#include "drivers/vbe/fonts/font8x8.h"

void drawChar(uint32_t x, uint32_t y, char c, uint32_t color) {
    const uint8_t* bitmap = font8x8_basic[(uint8_t)c];
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            if (bitmap[row] & (1 << col)) {
                putPixel(x + col, y + row, color);
            }
        }
    }
}
uint16_t drawString(uint32_t x, uint32_t y, const char* str, uint32_t color) {
    int count = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        drawChar(x + i * 8, y, str[i], color);
        count++;
    }
    return count;
}

void drawInt(uint32_t x, uint32_t y, int value, uint32_t color) {
    char buffer[12];
    int isNegative = 0;
    if (value < 0) {
        isNegative = 1;
        value = -value;
    }
    int i = 0;
    do {
        buffer[i++] = (value % 10) + '0';
        value /= 10;
    } while (value > 0);
    if (isNegative) {
        buffer[i++] = '-';
    }
    buffer[i] = '\0';

    for (int j = 0; j < i / 2; j++) {
        char temp = buffer[j];
        buffer[j] = buffer[i - j - 1];
        buffer[i - j - 1] = temp;
    }

    drawString(x, y, buffer, color);
}

void clearChar(int x, int y, uint32_t color) {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            putPixel(x + col, y + row, color);
        }
    }
}