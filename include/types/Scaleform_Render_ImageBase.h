// Scaleform::Render::ImageBase: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class Image; class ImageData; }}

namespace Scaleform { namespace Render {
class ImageBase
{
public:
    // src: PC_PDB_2019
    enum ImageType
    {
        Type_ImageBase,
        Type_Image,
        Type_RawImage,
        Type_GradientImage,
        Type_TextureImage,
        Type_SubImage,
        Type_DrawableImage,
        Type_Other,
    };

    virtual ~ImageBase();
    virtual void AddRef();
    virtual void Release();
    virtual int GetImageType() const;
    virtual int GetFormat() const;
    virtual void *GetSize(void *) const;   // returns Scaleform::Render::Size<unsigned long>
    virtual void *GetRect(void *) const;   // returns Scaleform::Render::Rect<unsigned long>
    virtual unsigned int GetMipmapCount() const;
    virtual bool Decode(Scaleform::Render::ImageData *, void *, void *) const;   // void (*)(unsigned char *, const unsigned char *, unsigned __int64, Scaleform::Render::Palette *, void *)
    virtual Scaleform::Render::Image *GetAsImage();
    virtual bool IsDelegate() const;
};
}}   // namespace Scaleform::Render
