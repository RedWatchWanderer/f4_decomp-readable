// Scaleform::GFx::TimelineDef: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_CharacterDef.h"

namespace Scaleform { class String; }

namespace Scaleform { namespace GFx {
class TimelineDef : public Scaleform::GFx::CharacterDef
{
public:
    virtual ~TimelineDef();
    virtual unsigned int GetFrameCount() const;
    virtual void *GetPlaylist(void *, int) const;   // returns const Scaleform::GFx::TimelineDef::Frame
    virtual bool GetInitActions(void *, int) const;   // Scaleform::GFx::TimelineDef::Frame *
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool) const;
    virtual const Scaleform::String *GetFrameLabel(unsigned int, unsigned int *) const;
    virtual void *GetFrameLabels(unsigned int, void *) const;   // returns Scaleform::Array<Scaleform::String,2,Scaleform::ArrayDefaultPolicy> *; Scaleform::Array<Scaleform::String,2,Scaleform::ArrayDefaultPolicy> *
};
}}   // namespace Scaleform::GFx
