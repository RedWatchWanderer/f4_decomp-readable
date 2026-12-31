// Scaleform::SysMemMapper: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform {
class SysMemMapper
{
public:
    virtual unsigned __int64 GetPageSize() const;
    virtual void *ReserveAddrSpace(unsigned __int64);
    virtual bool ReleaseAddrSpace(void *, unsigned __int64);
    virtual void *MapPages(void *, unsigned __int64);
    virtual bool UnmapPages(void *, unsigned __int64);
    virtual ~SysMemMapper();
};
}   // namespace Scaleform
