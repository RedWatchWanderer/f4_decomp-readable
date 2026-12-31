// Scaleform::GFx::DisplayObject: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_DisplayObjectBase.h"

namespace Scaleform { namespace GFx { class DrawingContext; }}

namespace Scaleform { namespace GFx {
class DisplayObject : public Scaleform::GFx::DisplayObjectBase
{
public:
    virtual ~DisplayObject();
    virtual void *CreateNewInstanceName(void *) const;   // returns Scaleform::GFx::ASString
    virtual Scaleform::GFx::DrawingContext *GetDrawingContext();
    virtual void DoDisplayCallback();
};
}}   // namespace Scaleform::GFx
