// Scaleform::GFx::Resource: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx { class ResourceReport; }}

namespace Scaleform { namespace GFx {
class Resource
{
public:
    virtual ~Resource();
    virtual void *GetKey(void *);   // returns Scaleform::GFx::ResourceKey
    virtual unsigned int GetResourceTypeCode() const;
    virtual Scaleform::GFx::ResourceReport *GetResourceReport();
};
}}   // namespace Scaleform::GFx
