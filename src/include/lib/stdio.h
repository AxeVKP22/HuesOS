#pragma once
#include "drivers/ps2/ps2.h"
#include "drivers/ps2/keyboard/key.h"
#include "include/type.h"
#include "include/lib/memcpy.h"
#include "drivers/vbe/vbe.h"

extern const Key* sys_ps2ReadKey(void);
extern void sys_printf(const char *str, uint32_t color);