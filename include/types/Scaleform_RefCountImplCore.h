// Scaleform::RefCountImplCore: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"



namespace Scaleform {
class RefCountImplCore
{
public:
    // virtual functions of this class in vftable order
    virtual ~RefCountImplCore();
    RefCountImplCore(const Scaleform::RefCountImplCore &);
    RefCountImplCore();
    int GetRefCount() const;
    static void checkInvalidDelete(Scaleform::RefCountImplCore *);
    void operator=(const Scaleform::RefCountImplCore &);
    volatile int RefCount;   // 0x8
};   // size 0x10
}

static_assert(sizeof(Scaleform::RefCountImplCore) == 0x10, "sizeof(Scaleform::RefCountImplCore)");
static_assert(offsetof(Scaleform::RefCountImplCore, RefCount) == 0x8, "offsetof(Scaleform::RefCountImplCore, RefCount)");
