#pragma once 

#include "include/type.h"
#include "include/sys/io/io.h"
#include "include/lib/memcpy.h"

#include "drivers/vga/vga.h"
#include "drivers/ps2/keyboard/key.h"

extern const Key* ps2ReadKey(void);
extern void ps2Init(void);