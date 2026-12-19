#include "include/sys/terminal.h"

terminal_t* currentTerminal = 0;
terminal_t terminals[MAX_TERMINAL_COUNT] = {0};

void initTerminals() {
    for (int i = 0; i < MAX_TERMINAL_COUNT; i++) {
        terminals[i].flags = FREE;
    }
}

terminal_t* newTerminal() {
    for (int i = 0;i < MAX_TERMINAL_COUNT;i++) {
        if (!(terminals[i].flags & USED)) {
            terminals[i] = (terminal_t) {
                .backgroundColor = 0x000000,
                .textColor = 0xFFFFFF,

                .cursorX = 0,
                .cursorY = 0,

                .width = fb->width/8,
                .height = fb->height/8,
                .flags = USED
            };
            return &terminals[i];
        }
    }
    return 0;
}

void setTerminal(terminal_t* term) {
    if (term == 0 || !(term->flags & USED))
        return;

    if (currentTerminal != 0)
        currentTerminal->flags &= ~FOCUSED;

    term->flags |= FOCUSED;
    currentTerminal = term;
}

void destroyTerminal(terminal_t* term) {
    if (term == 0)
        return;

    if (currentTerminal == term)
        currentTerminal = 0;

    term->flags = FREE;
}

void updateTerminal(terminal_t* term) {
    if (!term || !(term->flags & USED))
        return;

    const Key* key = sys_ps2ReadKey();
    if (!key) {
        return;
    }

    switch (key->scancode) {
        case 0x1C:
            term->inputBuffer[term->bufferCount] = '\0';

            term->cursorX = 0;
            term->cursorY += 8;

            execCommand(term->inputBuffer);

            term->bufferCount = 0;
            term->inputBuffer[0] = '\0';

            sys_printf(">");
            break;
        case 0x0E:
            if (term->bufferCount > 0) {
                term->bufferCount--;
                term->inputBuffer[term->bufferCount] = '\0';

                term->cursorX -= 8;

                clearChar(
                    term->cursorX,
                    term->cursorY,
                    term->backgroundColor
                );
            }
            break;
        default:
            if (term->bufferCount < MAX_TERMINAL_BUFFER_SIZE - 1) {
                term->inputBuffer[term->bufferCount] = key->ascii;
                term->bufferCount++;
                sys_printf(&key->ascii);
                break;
            }
    }
    return;
}