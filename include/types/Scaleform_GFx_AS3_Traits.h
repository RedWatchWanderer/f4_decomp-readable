// Scaleform::GFx::AS3::Traits: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_GASRefCountBase.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VMAbcFile; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class GlobalObjectScript; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class Traits : public Scaleform::GFx::AS3::GASRefCountBase
{
public:
    virtual bool IsGlobal() const;
    virtual void *GetName(void *) const;   // returns Scaleform::GFx::ASString
    virtual void *GetQualifiedName(void *, int) const;   // returns Scaleform::GFx::ASString
    virtual unsigned int GetFixedMemSize() const;
    virtual Scaleform::GFx::AS3::VMAbcFile *GetFilePtr() const;
    virtual void *SetupSlotValues(void *, Scaleform::GFx::AS3::Object &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual Scaleform::GFx::AS3::Instances::fl::GlobalObjectScript *GetGlobalObjectScript() const;
    virtual void InitOnDemand() const;
};
}}}   // namespace Scaleform::GFx::AS3
