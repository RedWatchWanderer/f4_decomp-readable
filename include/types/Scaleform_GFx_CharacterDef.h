// Scaleform::GFx::CharacterDef: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_GFx_Resource.h"

namespace Scaleform { namespace GFx { class DisplayObjectBase; }}

namespace Scaleform { namespace GFx {
class CharacterDef : public Scaleform::GFx::Resource
{
public:
    // src: PC_PDB_2019
    enum CharacterDefType
    {
        Unknown,
        Shape,
        MovieData,
        Sprite,
        TextField,
        StaticText,
        Button,
        Video,
        Bitmap,
        EmptySprite,
    };

    virtual ~CharacterDef();
    virtual int GetType() const;
    virtual void Display(void *, Scaleform::GFx::DisplayObjectBase *);   // Scaleform::GFx::DisplayContext &
    virtual bool DefPointTestLocal(void *, bool, const Scaleform::GFx::DisplayObjectBase *) const;   // const Scaleform::Render::Point<float> &
    virtual void *GetBoundsLocal(void *, float) const;   // returns Scaleform::Render::Rect<float>
    virtual void *GetRectBoundsLocal(void *, float) const;   // returns Scaleform::Render::Rect<float>
    virtual unsigned int GetVersion() const;
};
}}   // namespace Scaleform::GFx
