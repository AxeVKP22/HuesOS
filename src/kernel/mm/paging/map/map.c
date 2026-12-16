#include "kernel/mm/paging/map/map.h"

void mapVirtualPage(addrSpace* space, uint32_t virtAddr, uint32_t physAddr) {
    uint8_t pdptIndex = (virtAddr >> 30) & 0x3;
    uint16_t pdIndex = (virtAddr >> 21) & 0x1ff;
    uint16_t ptIndex = (virtAddr >> 12) & 0x1ff;
    uint16_t offset = (virtAddr) & 0xfff;

    


}

void freeVirtualPage(addrSpace* space, uint32_t virtAddr) {

}