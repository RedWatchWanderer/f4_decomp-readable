// Scaleform::Render::DrawableImage: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_Image.h"

namespace Scaleform { namespace Render { class RenderTarget; }}

namespace Scaleform { namespace Render {
class DrawableImage : public Scaleform::Render::Image
{
public:
    virtual ~DrawableImage();
    virtual Scaleform::Render::RenderTarget *GetRenderTarget() const;
};
}}   // namespace Scaleform::Render
