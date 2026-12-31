// Scaleform::MemoryHeap: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { struct AllocInfo; class StatBag; class SysAllocPaged; }
namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}

namespace Scaleform {
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(unsigned __int64, Scaleform::SysAllocPaged *);
    virtual void DestroyArena(unsigned __int64);
    virtual bool ArenaIsEmpty(unsigned __int64);
    virtual Scaleform::MemoryHeap *CreateHeap(const char *, void *);   // const Scaleform::MemoryHeap::HeapDesc &
    virtual void SetLimitHandler(void *);   // Scaleform::MemoryHeap::LimitHandler *
    virtual void SetLimit(unsigned __int64);
    virtual void AddRef();
    virtual void Release();
    virtual void *Alloc(unsigned __int64, const Scaleform::AllocInfo *);
    virtual void *Alloc(unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *);
    virtual void *Realloc(void *, unsigned __int64);
    virtual void Free(void *);
    virtual void *AllocAutoHeap(const void *, unsigned __int64, const Scaleform::AllocInfo *);
    virtual void *AllocAutoHeap(const void *, unsigned __int64, unsigned __int64, const Scaleform::AllocInfo *);
    virtual Scaleform::MemoryHeap *GetAllocHeap(const void *);
    virtual unsigned __int64 GetUsableSize(const void *);
    virtual void *AllocSysDirect(unsigned __int64);
    virtual void FreeSysDirect(void *, unsigned __int64);
    virtual bool GetStats(Scaleform::StatBag *);
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetTotalFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
    virtual unsigned __int64 GetTotalUsedSpace() const;
    virtual void GetRootStats(void *);   // Scaleform::MemoryHeap::RootStats *
    virtual void VisitMem(Scaleform::Heap::MemVisitor *, unsigned int);
    virtual void VisitRootSegments(Scaleform::Heap::SegVisitor *);
    virtual void VisitHeapSegments(Scaleform::Heap::SegVisitor *) const;
    virtual void SetTracer(void *);   // Scaleform::MemoryHeap::HeapTracer *
    virtual void destroyItself();
    virtual void ultimateCheck();
    virtual void releaseCachedMem();
    virtual bool dumpMemoryLeaks();
    virtual void checkIntegrity() const;
    virtual void getUserDebugStats(void *) const;   // Scaleform::MemoryHeap::RootStats *
};
}   // namespace Scaleform
