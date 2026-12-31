// Scaleform::GFx::Translator: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_State.h"

namespace Scaleform { namespace GFx {
class Translator : public Scaleform::GFx::State
{
public:
    virtual ~Translator();
    virtual unsigned int GetCaps() const;
    virtual void Translate(void *);   // Scaleform::GFx::Translator::TranslateInfo *
    virtual bool OnWordWrapping(void *);   // Scaleform::GFx::Translator::LineFormatDesc *
    virtual bool OnBidirectionalText(const wchar_t *, unsigned __int64, wchar_t *, unsigned int *, bool *);
};
}}   // namespace Scaleform::GFx
