// Scaleform::GFx::DisplayObjContainer: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_InteractiveObject.h"

namespace Scaleform { namespace GFx { class ASString; class CharPosInfo; struct CharacterCreateInfo; class DisplayObjectBase; class MovieDef; class Sprite; }}

namespace Scaleform { namespace GFx {
class DisplayObjContainer : public Scaleform::GFx::InteractiveObject
{
public:
    virtual ~DisplayObjContainer();
    virtual Scaleform::GFx::DisplayObjectBase *AddDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, void *, const void *, unsigned int, unsigned long, Scaleform::GFx::CharacterCreateInfo *, Scaleform::GFx::InteractiveObject *);   // const Scaleform::ArrayLH<Scaleform::GFx::SwfEvent *,260,Scaleform::ArrayDefaultPolicy> *
    virtual void ExecuteImportedInitActions(Scaleform::GFx::MovieDef *);
    virtual Scaleform::GFx::Sprite *GetHitArea() const;
    virtual Scaleform::GFx::Sprite *GetHitAreaHolder() const;
    virtual void OnInsertionAsLevel(int);
    virtual void CreateAndReplaceDisplayObject(const Scaleform::GFx::CharPosInfo &, const Scaleform::GFx::ASString &, Scaleform::GFx::DisplayObjectBase **);
};
}}   // namespace Scaleform::GFx
