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
    // src: PC_PDB_2019
    enum ChannelBits
    {
        Channel_Red = 1,
        Channel_Green,
        Channel_Blue = 4,
        Channel_Alpha = 8,
        Channel_RGB = 7,
    };

    virtual ~DrawableImage();
    virtual Scaleform::Render::RenderTarget *GetRenderTarget() const;
};
}}   // namespace Scaleform::Render
