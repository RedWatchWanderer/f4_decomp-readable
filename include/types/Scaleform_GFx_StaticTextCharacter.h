// Scaleform::GFx::StaticTextCharacter: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_DisplayObject.h"

namespace Scaleform { namespace Render { namespace Text { struct TextFilter; }}}

namespace Scaleform { namespace GFx {
class StaticTextCharacter : public Scaleform::GFx::DisplayObject
{
public:
    virtual ~StaticTextCharacter();
    virtual void SetTextFilters(const Scaleform::Render::Text::TextFilter &);
};
}}   // namespace Scaleform::GFx
