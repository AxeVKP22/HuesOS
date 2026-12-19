#pragma once
#include "drivers/ps2/keyboard/key.h"
#include "include/type.h"
#include "include/sys/terminal.h"
#include "drivers/vbe/vbe.h"
#include "include/sys/io/io.h"

extern const Key* sys_ps2ReadKey(void);
extern void sys_printf(const char *str);
extern int cmpstr(const char* str1, const char* str2);
extern int length(const char* str);