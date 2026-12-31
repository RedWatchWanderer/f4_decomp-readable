#pragma once
#include "f4_common.h"

// src: PC_PDB_2019 (base of ScrapHeap)
class IMemoryTracker;
struct MemoryStats;
class IMemoryStore {
public:
    virtual ~IMemoryStore();
    virtual unsigned __int64 Size(const void *) const;
    virtual void GetMemoryStats(MemoryStats *);
    virtual bool ContainsBlockImpl(const void *) const;
    virtual void *AllocateAlignImpl(unsigned __int64, unsigned int);
    virtual void DeallocateAlignImpl(void *&);
    virtual void *TryAllocateImpl(unsigned __int64, unsigned int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void DeallocateAlign(IMemoryTracker *, bool, void *&);
};
