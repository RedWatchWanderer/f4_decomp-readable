// Scaleform::Render::D3D1x::TextureManager: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_TextureManager.h"

struct ID3D11Texture2D;
namespace Scaleform { namespace Render { class DepthStencilSurface; class ImageBase; class Texture; }}

namespace Scaleform { namespace Render { namespace D3D1x {
class TextureManager : public Scaleform::Render::TextureManager
{
public:
    virtual ~TextureManager();
    virtual Scaleform::Render::Texture *CreateTexture(ID3D11Texture2D *, void *, Scaleform::Render::ImageBase *);   // Scaleform::Render::Size<unsigned long> by value
    virtual Scaleform::Render::DepthStencilSurface *CreateDepthStencilSurface(ID3D11Texture2D *);
};
}}}   // namespace Scaleform::Render::D3D1x
