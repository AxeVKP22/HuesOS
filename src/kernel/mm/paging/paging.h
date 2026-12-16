#pragma once 

#include "include/type.h"

/*
bits 0-11:
    present
    RW
    ring mode acsess
    PWT
    caching
    acsessed
    reserved = 0
    size
    gloabal

    reserved
    reserved
    reserved

    40 bits for PD addr
    12 bit reserved
1

*/
typedef uint64_t PDPTE;


//same layout as PDPTE
//but 40 bits for PT addr
typedef uint64_t PDE;


/*
bits 0-11:
    present
    RW
    ring mode acsess
    PWT
    caching
    acsessed
    dirty
    size
    gloabal

    reserved
    reserved
    reserved

    then 40 bits for starting addr of mapped 4 kib

    and 12 bits reserved
*/
typedef uint64_t PTE;


//__attribute__((aligned(4096)))



typedef struct addrSpace {
    PDPTE* PDPT;
    PDE* PDE;

    uint64_t PDPTAddr;
} addrSpace;

extern void setupPaging();
extern addrSpace createAddrSpace();