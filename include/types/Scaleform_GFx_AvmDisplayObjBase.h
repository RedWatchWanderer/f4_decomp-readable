// Scaleform::GFx::AvmDisplayObjBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class AvmButtonBase; class AvmDisplayObjContainerBase; class AvmInteractiveObjBase; class AvmSpriteBase; class AvmTextFieldBase; class EventId; }}

namespace Scaleform { namespace GFx {
class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase();
    virtual Scaleform::GFx::AvmInteractiveObjBase *ToAvmInteractiveObjBase();
    virtual Scaleform::GFx::AvmSpriteBase *ToAvmSpriteBase();
    virtual Scaleform::GFx::AvmButtonBase *ToAvmButttonBase();
    virtual Scaleform::GFx::AvmTextFieldBase *ToAvmTextFieldBase();
    virtual Scaleform::GFx::AvmDisplayObjContainerBase *ToAvmDispContainerBase();
    virtual const char *GetAbsolutePath(Scaleform::String *) const;
    virtual bool HasEventHandler(const Scaleform::GFx::EventId &) const;
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnUnloading(bool);
};
}}   // namespace Scaleform::GFx
