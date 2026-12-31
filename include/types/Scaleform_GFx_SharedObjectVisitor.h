// Scaleform::GFx::SharedObjectVisitor: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class String; }

namespace Scaleform { namespace GFx {
class SharedObjectVisitor
{
public:
    virtual ~SharedObjectVisitor();
    virtual void Begin();
    virtual void PushObject(const Scaleform::String &);
    virtual void PushArray(const Scaleform::String &);
    virtual void AddProperty(const Scaleform::String &, const Scaleform::String &, int);
    virtual void PopObject();
    virtual void PopArray();
    virtual void End();
};
}}   // namespace Scaleform::GFx
