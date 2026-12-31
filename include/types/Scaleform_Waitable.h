// Scaleform::Waitable: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class AcquireInterface; }

namespace Scaleform {
class Waitable
{
public:
    virtual ~Waitable();
    virtual bool IsSignaled() const;
    virtual Scaleform::AcquireInterface *GetAcquireInterface();
};
}   // namespace Scaleform
