#include "include/lib/stdio.h"

void sys_printf(const char *str) {
    if (!currentTerminal || !str)
        return;

    while (*str) {
        if (*str == '\n') {
            currentTerminal->cursorX = 0;
            currentTerminal->cursorY += 8;
            str++;
            continue;
        }

        char c[2] = {*str, '\0'};

        drawString(
            currentTerminal->cursorX,
            currentTerminal->cursorY,
            c,
            currentTerminal->textColor
        );

        currentTerminal->cursorX += 8;

        if (currentTerminal->cursorX >= currentTerminal->width * 8) {
            currentTerminal->cursorX = 0;
            currentTerminal->cursorY += 8;
        }

        str++;
    }
}

int cmpstr(const char* str1, const char* str2) {
    int i = 0;

    while (str1[i] != '\0' && str2[i] != '\0')
    {
        if (str1[i] != str2[i])
            return -1;

        i++;
    }

    if (str1[i] == str2[i])
        return 0;

    return -1;
}

int length(const char* str) {
    int len = 0;
    while (str[len] != '\0') {
        len++;
    }
    return len;
}