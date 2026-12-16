#include "kernel/mm/paging/page/page.h"

uint8_t pageMap[MAP_SIZE] = {0};

uint64_t findPhysPage() {
    for (uint32_t i = 0;i<MAP_SIZE;i++) {
        if (pageMap[i] != 0xff) {
            for (uint32_t bit = 0; bit < 8; bit++) {
                if (!(pageMap[i] & (1 << bit))) {
                    return ((i * 8) + bit) * PAGE_SIZE;
                }
            }
        }
    }
}

void freePhysPage(uint32_t physAddr) {
    uint64_t page = physAddr / PAGE_SIZE;
    uint32_t i = page / 8;
    uint32_t bit = page % 8;

    pageMap[i] |= (0 << bit);
}

void usePhysPage(uint32_t physAddr) {
    uint64_t page = physAddr / PAGE_SIZE;
    uint32_t i = page / 8;
    uint32_t bit = page % 8;

    pageMap[i] |= (1 << bit);
}

uint64_t allocatePhysPage() {
    uint64_t addr = findPage();
    usePage(addr);
    return addr;
}