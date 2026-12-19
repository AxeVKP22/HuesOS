#pragma once
#include "include/lib/stdio.h"


#define MAX_ARGS 8
#define MAX_ARG_LENGTH 64

typedef struct {
    char name[MAX_ARG_LENGTH];
    char args[MAX_ARGS][MAX_ARG_LENGTH];
    int argc;
} command_t;

extern int parseCommand(const char* input, command_t* cmd);
extern void execCommand(const char* input);