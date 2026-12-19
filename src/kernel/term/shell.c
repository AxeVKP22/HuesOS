#include "kernel/term/shell.h"

int parseCommand(const char* input, command_t* cmd) {
    int i = 0;

    cmd->argc = 0;
    cmd->name[0] = '\0';

    while (input[i] == ' ')
        i++;

    int j = 0;

    while (input[i] && input[i] != ' ' && j < MAX_ARG_LENGTH - 1)
        cmd->name[j++] = input[i++];

    cmd->name[j] = '\0';

    while (input[i]) {
        while (input[i] == ' ')
            i++;

        if (!input[i])
            break;

        if (cmd->argc >= MAX_ARGS)
            return -1;

        j = 0;

        while (input[i] && input[i] != ' ' &&
               j < MAX_ARG_LENGTH - 1) {
            cmd->args[cmd->argc][j++] = input[i++];
        }

        cmd->args[cmd->argc][j] = '\0';
        cmd->argc++;
    }

    return 0;
}

void execCommand(const char* input) {
    command_t cmd = {0};

    if (parseCommand(input, &cmd) != 0)
        return;

    if (cmpstr(cmd.name, "help") == 0) {
        sys_printf("Available commands:\n\n"
                   "help         shows this message\n"
                   "echo [text]  prints [text]\n"
                   "reboot       reboots the system\n\n");
    }
    else if (cmpstr(cmd.name, "reboot") == 0) {
        while (inb(0x64) & 0x02);

        outb(0x64, 0xfe);
    }
    else if (cmpstr(cmd.name, "echo") == 0) {
        for (int i = 0; i < cmd.argc; i++) {
            sys_printf(cmd.args[i]);
        }
        sys_printf("\n");
    }
}