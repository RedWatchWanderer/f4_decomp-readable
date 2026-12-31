// Scaleform::Render::RenderTarget: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_RenderBuffer.h"

namespace Scaleform { namespace Render { class Texture; }}

namespace Scaleform { namespace Render {
class RenderTarget : public Scaleform::Render::RenderBuffer
{
public:
    virtual ~RenderTarget();
    virtual Scaleform::Render::Texture *GetTexture() const;
    virtual int GetStatus() const;
    virtual void SetInUse(int);
};
}}   // namespace Scaleform::Render
