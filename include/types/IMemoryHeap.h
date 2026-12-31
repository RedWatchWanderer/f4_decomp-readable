// IMemoryHeap: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "shared/IMemoryStore.h"

struct HeapStats;

class IMemoryHeap : public IMemoryStore
{
public:
    virtual ~IMemoryHeap();
    virtual const char *GetName() const;
    virtual void *Allocate(unsigned __int64, unsigned int);
    virtual void Deallocate(void *, unsigned int);
    virtual bool PointerInHeap(const void *) const;
    virtual unsigned __int64 TotalSize(const void *) const;
    virtual void GetHeapStats(HeapStats *, bool);
    virtual bool ShouldTrySmallBlockPools(unsigned __int64, int);
    virtual unsigned int GetPageSize() const;
};
