// Scaleform::RefCountVImpl: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountImplCore.h"

namespace Scaleform {
class RefCountVImpl : public Scaleform::RefCountImplCore
{
public:
    virtual ~RefCountVImpl();
    virtual void AddRef();
    virtual void Release();
};
}   // namespace Scaleform
