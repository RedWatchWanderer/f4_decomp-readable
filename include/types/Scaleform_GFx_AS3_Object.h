// Scaleform::GFx::AS3::Object: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_GASRefCountBase.h"

namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Multiname; class SlotInfo; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; class XMLList; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class Object : public Scaleform::GFx::AS3::GASRefCountBase
{
public:
    virtual void *SetProperty(void *, const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *GetProperty(void *, const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void GetDynamicProperty(void *, Scaleform::GFx::AS3::Value &);   // Scaleform::GFx::AS3::AbsoluteIndex by value
    virtual bool HasProperty(const Scaleform::GFx::AS3::Multiname &, bool);
    virtual void GetDescendants(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual void *DeleteProperty(void *, const Scaleform::GFx::AS3::Multiname &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void Call(const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void *ExecutePropertyUnsafe(void *, const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void AS3Constructor(unsigned int, const Scaleform::GFx::AS3::Value *);
    virtual void Construct(Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *, bool);
    virtual void InitInstance(bool);
    virtual void AddDynamicSlotValuePair(const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &, int);
    virtual void GetNextPropertyName(Scaleform::GFx::AS3::Value &, void *) const;   // Scaleform::GFx::AS3::GlobalSlotIndex by value
    virtual void *GetNextDynPropIndex(void *, void *) const;   // returns Scaleform::GFx::AS3::GlobalSlotIndex; Scaleform::GFx::AS3::GlobalSlotIndex by value
    virtual void GetNextPropertyValue(Scaleform::GFx::AS3::Value &, void *);   // Scaleform::GFx::AS3::GlobalSlotIndex by value
    virtual void *FindDynamicSlot(void *, const Scaleform::GFx::AS3::Multiname &);   // returns Scaleform::GFx::AS3::PropRef
    virtual const Scaleform::GFx::AS3::SlotInfo *InitializeOnDemand(const Scaleform::GFx::AS3::SlotInfo *, const Scaleform::GFx::ASString &, const Scaleform::GFx::AS3::Instances::fl::Namespace &, unsigned __int64 &);
};
}}}   // namespace Scaleform::GFx::AS3
