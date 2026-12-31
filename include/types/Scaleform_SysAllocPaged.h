// Scaleform::SysAllocPaged: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_SysAllocBase.h"

namespace Scaleform { namespace Heap { class MemVisitor; class SegVisitor; }}

namespace Scaleform {
class SysAllocPaged : public Scaleform::SysAllocBase
{
public:
    virtual ~SysAllocPaged();
    virtual void GetInfo(void *) const;   // Scaleform::SysAllocPaged::Info *
    virtual void *Alloc(unsigned __int64, unsigned __int64);
    virtual bool Free(void *, unsigned __int64, unsigned __int64);
    virtual bool ReallocInPlace(void *, unsigned __int64, unsigned __int64, unsigned __int64);
    virtual void *AllocSysDirect(unsigned __int64, unsigned __int64, unsigned __int64 *, unsigned __int64 *);
    virtual bool FreeSysDirect(void *, unsigned __int64, unsigned __int64);
    virtual unsigned __int64 GetBase() const;
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetFootprint() const;
    virtual unsigned __int64 GetUsedSpace() const;
    virtual void VisitMem(Scaleform::Heap::MemVisitor *) const;
    virtual void VisitSegments(Scaleform::Heap::SegVisitor *, unsigned __int64, unsigned __int64) const;
};
}   // namespace Scaleform
