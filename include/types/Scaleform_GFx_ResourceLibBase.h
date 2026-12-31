// Scaleform::GFx::ResourceLibBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx { class Resource; }}

namespace Scaleform { namespace GFx {
class ResourceLibBase
{
public:
    virtual ~ResourceLibBase();
    virtual void RemoveResourceOnRelease(Scaleform::GFx::Resource *);
    virtual void PinResource(Scaleform::GFx::Resource *);
    virtual void UnpinResource(Scaleform::GFx::Resource *);
};
}}   // namespace Scaleform::GFx
