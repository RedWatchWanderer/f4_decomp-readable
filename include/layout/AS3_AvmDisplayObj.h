// Scaleform::GFx::AS3::AvmDisplayObj: the members that the source uses, at their places (src: PDB 1.10.155). Everything else is padding.
#pragma once
#include "f4_common.h"
#include "layout/AS3_SPtr_DisplayObject.h"

namespace layout {
struct DisplayObject;
struct fl_display_DisplayObject;

struct AS3_AvmDisplayObj
{
    char pad00[0x8];
    AS3_SPtr_DisplayObject pAS3CollectiblePtr;   // 0x08
    fl_display_DisplayObject* pAS3RawPtr;   // 0x10
    DisplayObject* pDispObj;   // 0x18
    char pad20[0x18];
};   // 0x38
}
