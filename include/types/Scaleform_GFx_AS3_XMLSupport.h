// Scaleform::GFx::AS3::XMLSupport: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_GASRefCountBase.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Object; class VM; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace ClassTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace InstanceTraits { class Traits; }}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class QName; class XML; class XMLList; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class XMLSupport : public Scaleform::GFx::AS3::GASRefCountBase
{
public:
    virtual void *EqualsXML(void *, bool &, Scaleform::GFx::AS3::Instances::fl::XML &, Scaleform::GFx::AS3::Instances::fl::XML &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *EqualsXML(void *, bool &, bool &, Scaleform::GFx::AS3::Instances::fl::XML &, const Scaleform::GFx::AS3::Value &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *EqualsXMLList(void *, bool &, Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Value &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *EqualsQName(void *, bool &, Scaleform::GFx::AS3::Instances::fl::QName &, Scaleform::GFx::AS3::Instances::fl::QName &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual bool Add(Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Object &, Scaleform::GFx::AS3::Object &) const;
    virtual void *ToXMLString(void *, Scaleform::GFx::AS3::VM &, Scaleform::GFx::AS3::Value &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual void DescribeType(Scaleform::GFx::AS3::VM &, void *, const Scaleform::GFx::AS3::Value &) const;   // Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits *GetClassTraitsXML() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits *GetITraitsXML() const;
    virtual const Scaleform::GFx::AS3::ClassTraits::Traits *GetClassTraitsXMLList() const;
    virtual Scaleform::GFx::AS3::InstanceTraits::Traits *GetITraitsXMLList() const;
};
}}}   // namespace Scaleform::GFx::AS3
