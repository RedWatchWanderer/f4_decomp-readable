// Scaleform::GFx::AS3::Instances::fl_filters::BevelFilter: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_AS3_Instances_fl_filters_BitmapFilter.h"

namespace Scaleform { namespace Render { class BevelFilter; }}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Instances { namespace fl_filters {
class BevelFilter : public Scaleform::GFx::AS3::Instances::fl_filters::BitmapFilter
{
public:
    virtual Scaleform::Render::BevelFilter *GetBevelFilterData() const;
};
}}}}}   // namespace Scaleform::GFx::AS3::Instances::fl_filters
