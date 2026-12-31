// Scaleform::GFx::Clipboard: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_State.h"

namespace Scaleform { class WStringBuffer; }
namespace Scaleform { namespace Render { namespace Text { class StyledText; }}}

namespace Scaleform { namespace GFx {
class Clipboard : public Scaleform::GFx::State
{
public:
    virtual ~Clipboard();
    virtual unsigned long GetSupportedFormats();
    virtual unsigned long GetAvailableFormats();
    virtual bool HasFormat(int);
    virtual const Scaleform::WStringBuffer &GetText();
    virtual Scaleform::Render::Text::StyledText *GetStyledText();
    virtual bool ContainsRichText() const;
    virtual void OnTextStore(const wchar_t *, unsigned __int64);
    virtual void Clear();
    virtual void ClearData(int);
};
}}   // namespace Scaleform::GFx
