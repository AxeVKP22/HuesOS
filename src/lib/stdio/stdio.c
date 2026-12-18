#include "include/lib/stdio.h"

void sys_printf(const char *str) {
    switch (*str)
    {
    case '\n':
        currentTerminal->cursorX = 0;
        currentTerminal->cursorY += 8;
        return;

    }
    int count = drawString(currentTerminal->cursorX, currentTerminal->cursorY, str, currentTerminal->textColor);
    currentTerminal->cursorX += (count*8);
    if (currentTerminal->cursorX >= currentTerminal->width) {
        currentTerminal->cursorX = 0;
        currentTerminal->cursorY += 8;
    }

}