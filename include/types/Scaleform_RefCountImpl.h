// Scaleform::RefCountImpl: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountImplCore.h"



namespace Scaleform {
class RefCountImpl : public Scaleform::RefCountImplCore
{
public:
    // virtual functions of this class in vftable order
    virtual ~RefCountImpl();
    void AddRef();
    void Release();
};   // size 0x10
}

static_assert(sizeof(Scaleform::RefCountImpl) == 0x10, "sizeof(Scaleform::RefCountImpl)");
