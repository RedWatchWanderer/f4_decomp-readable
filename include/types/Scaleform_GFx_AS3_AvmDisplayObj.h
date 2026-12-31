// Scaleform::GFx::AS3::AvmDisplayObj: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AvmDisplayObjBase.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class DisplayObject; class DisplayObjectBase; }}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_events { class Event; }}}}}

namespace Scaleform { namespace GFx { namespace AS3 {
class AvmDisplayObj : public Scaleform::GFx::AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObj();
    virtual void Bind(Scaleform::GFx::DisplayObject *);
    virtual void OnRemoved(bool);
    virtual unsigned int CreateASInstance(bool);
    virtual const char *GetDefaultASClassName() const;
    virtual Scaleform::String &GetASClassName(Scaleform::String *) const;
    virtual void ForceShutdown();
    virtual void PropagateEvent(const Scaleform::GFx::AS3::Instances::fl_events::Event &, bool);
    virtual void OnAdded(bool);
    virtual bool GetObjectsUnderPoint(void *, void *) const;   // Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::DisplayObjectBase>,2,Scaleform::ArrayDefaultPolicy> *; const Scaleform::Render::Point<float> &
    virtual bool DetachChild(Scaleform::GFx::DisplayObjectBase *);
};
}}}   // namespace Scaleform::GFx::AS3
