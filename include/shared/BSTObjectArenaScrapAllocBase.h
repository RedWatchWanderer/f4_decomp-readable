#pragma once
#include "f4_common.h"

class ScrapHeap;

// src: PC_PDB_2019 (BSTObjectArenaScrapAllocBase)
// The part of the scrap allocators of an arena that knows the heap: the one of the current thread, or a given one.
struct BSTObjectArenaScrapAllocBase
{
    BSTObjectArenaScrapAllocBase() throw();
    BSTObjectArenaScrapAllocBase(ScrapHeap* apScrapHeap) throw();
    ~BSTObjectArenaScrapAllocBase() throw();

    ScrapHeap* pScrapHeap;
};
