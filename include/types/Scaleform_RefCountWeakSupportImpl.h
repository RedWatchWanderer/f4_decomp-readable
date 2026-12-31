// Scaleform::RefCountWeakSupportImpl: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_RefCountNTSImpl.h"

namespace Scaleform {
class RefCountWeakSupportImpl : public Scaleform::RefCountNTSImpl
{
public:
    virtual ~RefCountWeakSupportImpl();
};
}   // namespace Scaleform
