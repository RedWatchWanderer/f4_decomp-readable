// Scaleform::Ptr<Scaleform::Render::DashArray>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 1 x function: function text.
#pragma once
#include "f4_common.h"
#include "enums/Scaleform_PickType.h"

namespace Scaleform { template<class T0> class Pickable; }
namespace Scaleform { namespace Render { struct DashArray; }}

namespace Scaleform {
// An instance as the record shows it; the template itself has no header yet.
template<class T0> class Ptr;
template<>
class Ptr<Scaleform::Render::DashArray>
{
public:
    Ptr(const Scaleform::Ptr<Scaleform::Render::DashArray> &);
    Ptr(Scaleform::Render::DashArray *);
    Ptr(Scaleform::Ptr<Scaleform::Render::DashArray> &, Scaleform::PickType);
    Ptr(Scaleform::Pickable<Scaleform::Render::DashArray>);
    Ptr(Scaleform::Render::DashArray &);
    Ptr();
    ~Ptr();
    bool operator==(Scaleform::Render::DashArray *) const;
    bool operator==(const Scaleform::Ptr<Scaleform::Render::DashArray> &) const;
    bool operator!=(Scaleform::Render::DashArray *) const;
    bool operator!=(const Scaleform::Ptr<Scaleform::Render::DashArray> &) const;
    bool operator<(const Scaleform::Ptr<Scaleform::Render::DashArray> &) const;
    Scaleform::Ptr<Scaleform::Render::DashArray> & operator=(Scaleform::Pickable<Scaleform::Render::DashArray>);
    const Scaleform::Ptr<Scaleform::Render::DashArray> & operator=(Scaleform::Render::DashArray &);
    const Scaleform::Ptr<Scaleform::Render::DashArray> & operator=(Scaleform::Render::DashArray *);
    const Scaleform::Ptr<Scaleform::Render::DashArray> & operator=(const Scaleform::Ptr<Scaleform::Render::DashArray> &);
    Scaleform::Ptr<Scaleform::Render::DashArray> & SetPtr(Scaleform::Pickable<Scaleform::Render::DashArray>);
    Scaleform::Ptr<Scaleform::Render::DashArray> & SetPtr(Scaleform::Render::DashArray &);
    Scaleform::Ptr<Scaleform::Render::DashArray> & SetPtr(Scaleform::Render::DashArray *);
    Scaleform::Ptr<Scaleform::Render::DashArray> & SetPtr(const Scaleform::Ptr<Scaleform::Render::DashArray> &);
    void NullWithoutRelease();
    void Clear();
    Scaleform::Render::DashArray *& GetRawRef();
    Scaleform::Render::DashArray * GetPtr() const;
    Scaleform::Render::DashArray & operator*() const;
    Scaleform::Render::DashArray * operator->() const;
    Scaleform::Ptr<Scaleform::Render::DashArray> & Pick(Scaleform::Render::DashArray *);
    Scaleform::Ptr<Scaleform::Render::DashArray> & Pick(Scaleform::Pickable<Scaleform::Render::DashArray>);
    Scaleform::Ptr<Scaleform::Render::DashArray> & Pick(Scaleform::Ptr<Scaleform::Render::DashArray> &);
    Scaleform::Render::DashArray * pObject;   // 0x0
};   // size 0x8
}

typedef Scaleform::Ptr<Scaleform::Render::DashArray> inst_Scaleform_Ptr_Scaleform_Render_DashArray;
static_assert(sizeof(inst_Scaleform_Ptr_Scaleform_Render_DashArray) == 0x8, "sizeof(inst_Scaleform_Ptr_Scaleform_Render_DashArray)");
static_assert(offsetof(inst_Scaleform_Ptr_Scaleform_Render_DashArray, pObject) == 0x0, "offsetof(inst_Scaleform_Ptr_Scaleform_Render_DashArray, pObject)");
