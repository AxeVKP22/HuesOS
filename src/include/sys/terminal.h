#pragma once
#include "include/type.h"
#include "include/lib/stdio.h"
#include "drivers/vbe/fonts/font8x8.h"
#include "drivers/vbe/vbe.h"
#include "kernel/term/shell.h"

#define MAX_TERMINAL_BUFFER_SIZE 128
#define MAX_TERMINAL_COUNT 8

#define FREE 0x00
#define FOCUSED 0x01
#define USED 0x02

typedef struct {
    int cursorX;
    int cursorY;

    uint32_t width;
    uint32_t height;

    uint32_t textColor;
    uint32_t backgroundColor;

    char inputBuffer[MAX_TERMINAL_BUFFER_SIZE];
    uint32_t bufferCount;

    uint8_t flags;

} terminal_t;

extern terminal_t* currentTerminal;
extern terminal_t terminals[MAX_TERMINAL_COUNT];

extern void initTerminals();
extern terminal_t* newTerminal();
extern void setTerminal(terminal_t* term);
extern void destroyTerminal(terminal_t* term);

extern void updateTerminal(terminal_t* term);