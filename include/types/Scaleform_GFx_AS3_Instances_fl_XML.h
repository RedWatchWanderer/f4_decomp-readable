// Scaleform::GFx::AS3::Instances::fl::XML: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_Instances_fl_Object.h"

namespace Scaleform { class StringBuffer; }
namespace Scaleform { namespace GFx { class ASString; }}
namespace Scaleform { namespace GFx { namespace AS3 { class Multiname; class NamespaceArray; class Value; }}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl { class Namespace; class XMLList; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl {
class XML : public Scaleform::GFx::AS3::Instances::fl::Object
{
public:
    // src: PC_PDB_2019
    enum Kind
    {
        kNone,
        kElement,
        kText,
        kComment,
        kInstruction,
        kAttr,
    };

    virtual void *GetInScopeNamespaces() const;   // returns const Scaleform::ArrayLH<Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Namespace>,2,Scaleform::ArrayDefaultPolicy> *
    virtual void AddInScopeNamespace(const Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void AppendChild(void *);   // const Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::XML> &
    virtual void *AppendChild(void *, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void ToString(Scaleform::StringBuffer &, long);
    virtual void ToXMLString(Scaleform::StringBuffer &, long, const Scaleform::GFx::AS3::NamespaceArray *, const Scaleform::GFx::AS3::NamespaceArray *);
    virtual int GetKind() const;
    virtual int EqualsInternal(const Scaleform::GFx::AS3::Instances::fl::XML &);
    virtual bool HasSimpleContent() const;
    virtual bool HasOwnProperty(const Scaleform::GFx::ASString &);
    virtual const Scaleform::GFx::ASString &GetName() const;
    virtual const Scaleform::GFx::AS3::Instances::fl::Namespace &GetNamespace() const;
    virtual void SetNamespace(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual void SetNamespace2(Scaleform::GFx::AS3::Instances::fl::Namespace &);
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace &GetCurrNamespace() const;
    virtual void *DeepCopy(void *, Scaleform::GFx::AS3::Instances::fl::XML *);   // returns Scaleform::Pickable<Scaleform::GFx::AS3::Instances::fl::XML>
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, const Scaleform::GFx::AS3::Multiname &);
    virtual void GetChildren(Scaleform::GFx::AS3::Instances::fl::XMLList &, int, const Scaleform::GFx::ASString *);
    virtual void *GetChildIndex(void *, unsigned __int64 &) const;   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *InsertChildAt(void *, unsigned __int64, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *InsertChildAfter(void *, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *InsertChildBefore(void *, const Scaleform::GFx::AS3::Value &, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void DeleteChildren(Scaleform::GFx::AS3::Instances::fl::XML *);
    virtual void DeleteByIndex(unsigned __int64);
    virtual void GetAttributes(Scaleform::GFx::AS3::Instances::fl::XMLList &);
    virtual void *GetQName(void *);   // returns Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::QName>
    virtual void Normalize();
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace *FindNamespaceByPrefix(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual Scaleform::GFx::AS3::Instances::fl::Namespace *FindNamespaceByURI(const Scaleform::GFx::ASString &, Scaleform::GFx::AS3::Instances::fl::XML *) const;
    virtual void ResolveNamespaces(void *, Scaleform::GFx::AS3::Instances::fl::XML *) const;   // Scaleform::HashSetDH<Scaleform::GFx::ASString,Scaleform::FixedSizeHash<Scaleform::GFx::ASString>,Scaleform::FixedSizeHash<Scaleform::GFx::ASString>,2,Scaleform::HashsetCachedEntry<Scaleform::GFx::ASString,Scaleform::FixedSizeHash<Scaleform::GFx::ASString> > > &
    virtual Scaleform::GFx::AS3::Instances::fl::XML *RemoveNamespace(const Scaleform::GFx::AS3::Value &);
    virtual void *Replace(void *, const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void *AS3Replace(void *, const Scaleform::GFx::AS3::Multiname &, const Scaleform::GFx::AS3::Value &);   // returns Scaleform::GFx::AS3::CheckResult
    virtual void SetChildren(const Scaleform::GFx::AS3::Value &);
    virtual void *GetProperty(void *, const Scaleform::GFx::AS3::Multiname &, Scaleform::GFx::AS3::Instances::fl::XMLList &);   // returns Scaleform::GFx::AS3::CheckResult
};
}}}}}   // namespace Scaleform::GFx::AS3::Instances::fl
