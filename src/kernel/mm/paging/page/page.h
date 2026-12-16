#pragma once 

#include "kernel/mm/paging/paging.h"
#include "include/type.h"

#define PAGE_SIZE 4096
#define PAGE_COUNT 1048576
#define MAP_SIZE (PAGE_COUNT / 8)

extern uint64_t findPhysPage();
extern void freePhysPage(uint32_t physAddr);
extern void usePhysPage(uint32_t physAddr);

extern uint64_t allocatePhysPage();