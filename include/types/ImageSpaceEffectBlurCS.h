// ImageSpaceEffectBlurCS: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/ImageSpaceEffect.h"

class ImageSpaceEffectParam;
class ImageSpaceManager;

class ImageSpaceEffectBlurCS : public ImageSpaceEffect
{
public:
    enum EffectListEnum
    {
        EFFECT_BLURY = 0,
        EFFECT_BLURX = 1,
        EFFECT_COUNT = 2,
    };
    enum TextureListEnum
    {
        TEXTURE_DEST = 0,
        TEXTURE_SRC = 1,
        TEXTURE_BLUR = 2,
        TEXTURE_LIGHT_ADAPT = 3,
        TEXTURE_COUNT = 4,
    };
    // virtual functions of this class in vftable order
    virtual ~ImageSpaceEffectBlurCS();
    virtual void Setup(ImageSpaceManager *, ImageSpaceEffectParam *);
    virtual bool UpdateParams(ImageSpaceEffectParam *);
    virtual void SetRadius(int);
    virtual void SetBrightPass(bool);
    virtual void SetHDRPass(bool);
    virtual void SetBlurWidth(int);
    virtual void SetBlurHeight(int);
    ImageSpaceEffectBlurCS();
    static void SetBlurRadius(float);
    static int iBlurTexSize;
    static float fSpecularMult;
    static float fEmmisiveMult;
    static float fBrightPassThresh;
    static float fBrightPassOffset;
    static int iMinWidthperGroup;
    static int iMinHeightperGroup;
    static float fBlurRadius;
    int iRadius;   // 0xb0
    bool bBrightPass;   // 0xb4
    bool bHDRPass;   // 0xb5
    int iBlurWidth;   // 0xb8
    int iBlurHeight;   // 0xbc
};   // size 0xc0

static_assert(sizeof(ImageSpaceEffectBlurCS) == 0xc0, "sizeof(ImageSpaceEffectBlurCS)");
static_assert(offsetof(ImageSpaceEffectBlurCS, iRadius) == 0xb0, "offsetof(ImageSpaceEffectBlurCS, iRadius)");
static_assert(offsetof(ImageSpaceEffectBlurCS, bBrightPass) == 0xb4, "offsetof(ImageSpaceEffectBlurCS, bBrightPass)");
static_assert(offsetof(ImageSpaceEffectBlurCS, bHDRPass) == 0xb5, "offsetof(ImageSpaceEffectBlurCS, bHDRPass)");
static_assert(offsetof(ImageSpaceEffectBlurCS, iBlurWidth) == 0xb8, "offsetof(ImageSpaceEffectBlurCS, iBlurWidth)");
static_assert(offsetof(ImageSpaceEffectBlurCS, iBlurHeight) == 0xbc, "offsetof(ImageSpaceEffectBlurCS, iBlurHeight)");
