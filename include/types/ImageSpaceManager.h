// ImageSpaceManager: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/ImageSpaceEffect.h"
#include "shared/NiColorA.h"
#include "shared/NiRect.h"
#include "shared/NiTPrimitiveArray.h"
#include "types/ImageSpaceData.h"
#include "types/ImageSpaceLUTData.h"

class BSFixedString;
class BSTriShape;
struct ImageSpaceBaseData;
class ImageSpaceEffect;
class ImageSpaceEffectParam;
struct ImageSpaceLUTData;
class NiBound;
class NiPoint2;
class NiTexture;

struct ImageSpaceModData;
class NiPoint3;
class ImageSpaceManager
{
public:
    void Initialize();
    ImageSpaceEffect *GetEffect(int) const;
    void RenderEffectRange(int, int, int, int);
    void RenderEffect(ImageSpaceEffect *, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(int, NiTexture *, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(int, NiTexture *, int, ImageSpaceEffectParam *);
    void RenderEffect(ImageSpaceEffect *, int, int, int, ImageSpaceEffectParam *);
    void RenderEffect(ImageSpaceEffect *, int, int, ImageSpaceEffectParam *);
    void RenderEffect(int, int, ImageSpaceEffectParam *);
    void RenderEffect(int, int, int, ImageSpaceEffectParam *);
    static void Copy(int, int);
    static void Gamma(int, int, bool);
    void UpdateDynamicGeometry();
    void SetBaseData(const ImageSpaceBaseData *);
    void SetOverrideBaseData(const ImageSpaceBaseData *);
    ImageSpaceBaseData *GetConsoleBaseData();
    void ResetToBaseData();
    void SetLUTData(const ImageSpaceLUTData *);
    static void GetRadialBlurCenterFromWorldBound(const NiBound &, NiPoint2 &);
    BSTriShape *CreatePartialScreenGeometry(unsigned int, unsigned int);
    BSTriShape *CreatePartialScreenGeometry(float, float);
    static int GetOrCreateLUTDataTexture(NiPointer<NiTexture> &, const BSFixedString &);
    void InitGeometry();
    void ShutdownEffects();
    static void UpdateLUTData(ImageSpaceLUTData &, const ImageSpaceLUTData &);

    NiRect<int> ScissorRect;   // 0x0
    NiTPrimitiveArray<ImageSpaceEffect *> pEffectList;   // 0x10
    NiPointer<BSTriShape> spScreenTriShape;   // 0x28
    NiPointer<BSTriShape> spScreenTriShapeColors;   // 0x30
    NiPointer<BSTriShape> spDynamicScreenTriShape;   // 0x38
    NiPointer<BSTriShape> spPartialScreenTriShape;   // 0x40
    bool bEnablePartialRender;   // 0x48
    int iMainTarget;   // 0x4c
    NiColorA kRefractionTint;   // 0x50
    const ImageSpaceBaseData *pBaseData;   // 0x60
    const ImageSpaceBaseData *pOverRideBaseData;   // 0x68
    const ImageSpaceBaseData *pUnderwaterBaseData;   // 0x70
    ImageSpaceBaseData *pConsoleBaseData;   // 0x78
    ImageSpaceData kCurrentEOFData;   // 0x80
    ImageSpaceLUTData LUTData;   // 0x130
    ImageSpaceLUTData *pOverrideLUTData;   // 0x1a0
    float MotionBlurIntensity;   // 0x1a8
    float MotionBlurMaxBlur;   // 0x1ac
    unsigned int ForceNoBokehDepthOfField;   // 0x1b0
    bool bIsReady;   // 0x1b4
    bool bSaveTarget;   // 0x1b5
    bool UseBokehDepthOfField;   // 0x1b6

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    void Shutdown();
    void AddEffect(int, ImageSpaceEffect *);
    bool IsEffectActive(int) const;
    void SetupEffects();
    void ReloadShaders();
    void RenderEndOfFrameEffects(int, int);
    void SetUnderwaterBaseData(const ImageSpaceBaseData *);
    void PushEOFData();
    void RestoreEOFData();
    void ApplyModifier(const ImageSpaceBaseData &, const ImageSpaceBaseData &, const ImageSpaceModData &, float);
    void ApplyModData(const ImageSpaceModData &);
    void ApplyModDataLimited(const ImageSpaceModData &);
    void FinishApplyModifiers();
    const ImageSpaceLUTData *GetLUTData() const;
    void SetOverrideLUTData(const ImageSpaceLUTData *);
    static void GetDepthOfFieldParamsFromPoint(const NiPoint3 &, NiPoint2 &);
    static void GetDepthOfFieldParamsFromWorldBound(const NiBound &, NiPoint2 &);
    const ImageSpaceBaseData &QInitBaseData();
    BSTriShape *QScreenTriShape() const;
    BSTriShape *QPartialScreenTriShape() const;
    void InitEffects();
    void ShutdownGeometry();
    void PrepareEndOfFrameEffects();
    void PrepareEffectRange(int, int);
};   // 0x1b8
