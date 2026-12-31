// hkMemoryAllocator: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void *blockAlloc(int);
    virtual void blockFree(void *, int);
    virtual void *bufAlloc(int &);
    virtual void bufFree(void *, int);
    virtual void *bufRealloc(void *, int, int &);
    virtual void blockAllocBatch(void **, int, int);
    virtual void blockFreeBatch(void **, int, int);
    virtual void getMemoryStatistics(void *) const;   // hkMemoryAllocator::MemoryStatistics &
    virtual int getAllocatedSize(const void *, int) const;
    virtual void resetPeakMemoryStatistics();
    virtual void *getExtendedInterface();   // returns hkMemoryAllocator::ExtendedInterface *
};
