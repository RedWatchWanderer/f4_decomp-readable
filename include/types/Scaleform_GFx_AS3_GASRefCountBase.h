// Scaleform::GFx::AS3::GASRefCountBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace GFx { namespace AS3 {
class GASRefCountBase
{
public:
    virtual void ForEachChild_GC(void *, void *) const;   // Scaleform::GFx::AS3::RefCountCollector<328> *; void (*)(Scaleform::GFx::AS3::RefCountCollector<328> *, const Scaleform::GFx::AS3::RefCountBaseGC<328> **)
    virtual ~GASRefCountBase();
    virtual void Finalize_GC();
};
}}}   // namespace Scaleform::GFx::AS3
