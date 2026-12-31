// Scaleform::Event: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Waitable.h"

namespace Scaleform {
class Event : public Scaleform::Waitable
{
public:
    virtual ~Event();
};
}   // namespace Scaleform
