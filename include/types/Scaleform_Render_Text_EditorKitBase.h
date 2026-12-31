// Scaleform::Render::Text::EditorKitBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { namespace Text { class CompositionStringBase; }}}

namespace Scaleform { namespace Render { namespace Text {
class EditorKitBase
{
public:
    virtual ~EditorKitBase();
    virtual void AddDrawCursorInfo(void *);   // Scaleform::Render::TextLayout::Builder &
    virtual bool IsReadOnly() const;
    virtual bool HasCompositionString() const;
    virtual unsigned __int64 TextPos2GlyphOffset(unsigned __int64);
    virtual unsigned __int64 TextPos2GlyphPos(unsigned __int64);
    virtual unsigned __int64 GlyphPos2TextPos(unsigned __int64);
    virtual Scaleform::Render::Text::CompositionStringBase *GetCompositionString();
};
}}}   // namespace Scaleform::Render::Text
