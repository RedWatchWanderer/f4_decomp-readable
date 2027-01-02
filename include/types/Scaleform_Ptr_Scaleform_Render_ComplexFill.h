// Scaleform::Ptr<Scaleform::Render::ComplexFill>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 1 x function: function text.
#pragma once
#include "f4_common.h"
#include "enums/Scaleform_PickType.h"

namespace Scaleform { template<class T0> class Pickable; }
namespace Scaleform { namespace Render { struct ComplexFill; }}

namespace Scaleform {
// An instance as the record shows it; the template itself has no header yet.
template<class T0> class Ptr;
template<>
class Ptr<Scaleform::Render::ComplexFill>
{
public:
    Ptr(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &);
    Ptr(Scaleform::Render::ComplexFill *);
    Ptr(Scaleform::Ptr<Scaleform::Render::ComplexFill> &, Scaleform::PickType);
    Ptr(Scaleform::Pickable<Scaleform::Render::ComplexFill>);
    Ptr(Scaleform::Render::ComplexFill &);
    Ptr();
    ~Ptr();
    bool operator==(Scaleform::Render::ComplexFill *) const;
    bool operator==(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &) const;
    bool operator!=(Scaleform::Render::ComplexFill *) const;
    bool operator!=(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &) const;
    bool operator<(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &) const;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & operator=(Scaleform::Pickable<Scaleform::Render::ComplexFill>);
    const Scaleform::Ptr<Scaleform::Render::ComplexFill> & operator=(Scaleform::Render::ComplexFill &);
    const Scaleform::Ptr<Scaleform::Render::ComplexFill> & operator=(Scaleform::Render::ComplexFill *);
    const Scaleform::Ptr<Scaleform::Render::ComplexFill> & operator=(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & SetPtr(Scaleform::Pickable<Scaleform::Render::ComplexFill>);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & SetPtr(Scaleform::Render::ComplexFill &);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & SetPtr(Scaleform::Render::ComplexFill *);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & SetPtr(const Scaleform::Ptr<Scaleform::Render::ComplexFill> &);
    void NullWithoutRelease();
    void Clear();
    Scaleform::Render::ComplexFill *& GetRawRef();
    Scaleform::Render::ComplexFill * GetPtr() const;
    Scaleform::Render::ComplexFill & operator*() const;
    Scaleform::Render::ComplexFill * operator->() const;
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & Pick(Scaleform::Render::ComplexFill *);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & Pick(Scaleform::Pickable<Scaleform::Render::ComplexFill>);
    Scaleform::Ptr<Scaleform::Render::ComplexFill> & Pick(Scaleform::Ptr<Scaleform::Render::ComplexFill> &);
    Scaleform::Render::ComplexFill * pObject;   // 0x0
};   // size 0x8
}

typedef Scaleform::Ptr<Scaleform::Render::ComplexFill> inst_Scaleform_Ptr_Scaleform_Render_ComplexFill;
static_assert(sizeof(inst_Scaleform_Ptr_Scaleform_Render_ComplexFill) == 0x8, "sizeof(inst_Scaleform_Ptr_Scaleform_Render_ComplexFill)");
static_assert(offsetof(inst_Scaleform_Ptr_Scaleform_Render_ComplexFill, pObject) == 0x0, "offsetof(inst_Scaleform_Ptr_Scaleform_Render_ComplexFill, pObject)");
