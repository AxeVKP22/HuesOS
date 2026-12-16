#pragma once

#include "kernel/mm/paging/paging.h"

extern void mapVirtualPage(addrSpace* space, uint32_t virtAddr, uint32_t physAddr);
extern void freeVirtualPage(addrSpace* space, uint32_t virtAddr);