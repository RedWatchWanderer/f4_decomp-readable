// AbstractHeap: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/IMemoryHeap.h"

class HeapBlock;

class AbstractHeap : public IMemoryHeap
{
public:
    virtual ~AbstractHeap();
    virtual void *DoHeapAllocation(unsigned __int64, unsigned __int64);
    virtual void DoHeapFree(void *);
    virtual unsigned __int64 CreateMorePages(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 CleanExtraPages(void *, unsigned __int64, unsigned __int64);
    virtual void DecommitPages(HeapBlock *);
    virtual void CommitPages(HeapBlock *, unsigned int);
};
