#pragma once
#include "f4_common.h"

struct MemoryStats;
class IMemoryStoreBase
{
public:
    virtual ~IMemoryStoreBase();
    virtual unsigned __int64 Size(const void *) const;
    virtual void GetMemoryStats(MemoryStats *);
    virtual bool ContainsBlockImpl(const void *) const;
};
