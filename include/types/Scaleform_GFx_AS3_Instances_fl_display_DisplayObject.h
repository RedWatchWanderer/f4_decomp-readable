// Scaleform::GFx::AS3::Instances::fl_display::DisplayObject: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_Instances_fl_events_EventDispatcher.h"

namespace Scaleform { namespace GFx { class DisplayObject; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
class DisplayObject : public Scaleform::GFx::AS3::Instances::fl_events::EventDispatcher
{
public:
    virtual Scaleform::GFx::DisplayObject *CreateStageObject();
};
}}}}}   // namespace Scaleform::GFx::AS3::Instances::fl_display
