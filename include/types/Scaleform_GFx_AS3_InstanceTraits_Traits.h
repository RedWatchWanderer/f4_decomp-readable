// Scaleform::GFx::AS3::InstanceTraits::Traits: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_Traits.h"

namespace Scaleform { namespace GFx { namespace AS3 { class VMAbcFile; class Value; }}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits {
class Traits : public Scaleform::GFx::AS3::Traits
{
public:
    virtual void MakeObject(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::InstanceTraits::Traits &);
    virtual void AS3Constructor(const Scaleform::GFx::AS3::Traits &, const Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *) const;
    virtual bool SupportsInterface(const Scaleform::GFx::AS3::InstanceTraits::Traits &) const;
    virtual void AddInterfaceSlots2This(Scaleform::GFx::AS3::VMAbcFile *, Scaleform::GFx::AS3::InstanceTraits::Traits &);
};
}}}}   // namespace Scaleform::GFx::AS3::InstanceTraits
