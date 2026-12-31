// ImageSpaceEffectRefraction: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"
#include "types/ImageSpaceTexture.h"

class BSTriShape;
class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectRefraction : public ImageSpaceEffect
{
public:
    virtual ~ImageSpaceEffectRefraction();
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
    virtual void Dispatch(ImageSpaceEffectParam *, bool, unsigned int, void *);   // ImageSpaceEffect::EffectDesc *
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual void Shutdown();
    virtual void BorrowTextures(ImageSpaceEffectParam *);
    virtual void ReturnTextures();
    virtual void UpdateComputeShaderParam(unsigned int);
    virtual bool IsActive() const;
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual bool SetRenderStates(ImageSpaceEffectParam *);
    virtual bool RestoreRenderStates(ImageSpaceEffectParam *);
    static void SetActive();

    ImageSpaceTexture spRefractionNormalBuffer;   // 0xb0
};   // 0xd8
