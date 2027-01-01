// Scaleform::Render::Texture: class
// src: PC_PDB_2019 (the virtual functions in the order of the table; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"

namespace Scaleform { namespace Render { class HAL; class Image; class ImageData; struct ImageFillMode; }}

namespace Scaleform { namespace Render {
class Texture
{
public:
    // src: PC_PDB_2019
    enum CreateState
    {
        State_InitPending,
        State_InitFailed,
        State_Valid,
        State_Lost,
        State_Dead,
    };

    virtual ~Texture();
    virtual bool Initialize();
    virtual bool IsValid() const;
    virtual Scaleform::Render::Image *GetImage() const;
    virtual int GetFormat() const;
    virtual int GetImageFormat() const;
    virtual void *GetTextureSize(void *, unsigned int) const;   // returns Scaleform::Render::Size<unsigned long>
    virtual void GetUVGenMatrix(void *) const;   // Scaleform::Render::Matrix2x4<float> *
    virtual void ImageLost();
    virtual void LoseManager();
    virtual void LoseTextureData();
    virtual void ReleaseHWTextures(bool);
    virtual void ApplyTexture(unsigned int, const Scaleform::Render::ImageFillMode &);
    virtual bool Map(Scaleform::Render::ImageData *, unsigned int, unsigned int);
    virtual bool Unmap();
    virtual bool UpdateRenderTargetData(void *, Scaleform::Render::HAL *);   // Scaleform::Render::RenderTargetData *
    virtual bool UpdateStagingData(void *);   // Scaleform::Render::RenderTargetData *
    virtual bool Update(void *, unsigned int, unsigned int);   // const Scaleform::Render::Texture::UpdateDesc *
    virtual bool Update();
    virtual unsigned __int64 GetBytes(int *) const;
    virtual void computeUpdateConvertRescaleFlags(bool, bool, int, int &, int &, bool &);
    virtual void uploadImage(Scaleform::Render::ImageData *);
};
}}   // namespace Scaleform::Render
