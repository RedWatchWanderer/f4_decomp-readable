// Scaleform::AcquireInterface: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform {
class AcquireInterface
{
public:
    virtual ~AcquireInterface();
    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};
}   // namespace Scaleform
