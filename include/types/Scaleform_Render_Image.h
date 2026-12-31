// Scaleform::Render::Image: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/Scaleform_Render_ImageBase.h"

namespace Scaleform { class MemoryHeap; }
namespace Scaleform { namespace Render { class ImageData; class ImageUpdate; class MemoryBufferImage; class Texture; class TextureManager; }}

namespace Scaleform { namespace Render {
class Image : public Scaleform::Render::ImageBase
{
public:
    virtual ~Image();
    virtual Scaleform::Render::Image *CreateSubImage(void *, Scaleform::MemoryHeap *);   // const Scaleform::Render::Rect<unsigned long> &
    virtual unsigned int GetUse() const;
    virtual void SetMatrix(void *, Scaleform::MemoryHeap *);   // const Scaleform::Render::Matrix2x4<float> &
    virtual void GetMatrix(void *) const;   // Scaleform::Render::Matrix2x4<float> *
    virtual void SetMatrixInverse(void *, Scaleform::MemoryHeap *);   // const Scaleform::Render::Matrix2x4<float> &
    virtual bool GetMatrixInverse(void *) const;   // Scaleform::Render::Matrix2x4<float> *
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual bool Update();
    virtual bool Update(Scaleform::Render::ImageUpdate *);
    virtual Scaleform::Render::Texture *GetTexture(Scaleform::Render::TextureManager *);
    virtual void GetUVGenMatrix(void *, Scaleform::Render::TextureManager *);   // Scaleform::Render::Matrix2x4<float> *
    virtual void GetUVNormMatrix(void *, Scaleform::Render::TextureManager *);   // Scaleform::Render::Matrix2x4<float> *
    virtual void TextureLost(int);
    virtual Scaleform::Render::MemoryBufferImage *GetAsMemoryImage();
};
}}   // namespace Scaleform::Render
