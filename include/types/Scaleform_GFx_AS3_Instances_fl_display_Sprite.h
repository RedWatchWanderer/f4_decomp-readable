// Scaleform::GFx::AS3::Instances::fl_display::Sprite: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_Instances_fl_display_DisplayObjectContainer.h"

namespace Scaleform { namespace GFx { namespace AS3 { class Value; }}}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_display {
class Sprite : public Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer
{
public:
    virtual bool HasFrameScript() const;
    virtual bool GetFrameScript(unsigned int, Scaleform::GFx::AS3::Value *);
    virtual bool IsMovieClip() const;
};
}}}}}   // namespace Scaleform::GFx::AS3::Instances::fl_display
