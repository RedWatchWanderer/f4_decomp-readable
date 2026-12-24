// Functions of bsshader/ImageSpaceEffectDepthOfField in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1428d0e10
namespace ns_ImageSpaceEffectDepthOfField_IsActive {
template<class T> class NiTPrimitiveArray {
public:
    virtual ~NiTPrimitiveArray();
    T* pData;
    unsigned short usMaxSize, usSize, usESize, usGrowBy;
};
template<class T> class NiPointer { public: T* pObject; };
class BSTriShape;
class NiTexture;
class ImageSpaceEffect;
namespace BSGraphics { class Texture; }
struct ImageSpaceBaseData {
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float fTintDataA[4];
    float fDOFDataA[6];
};
struct ImageSpaceModData { float fDataA[20]; };
class ImageSpaceData {
public:
    ImageSpaceBaseData kBaseData;
    ImageSpaceModData kModData;
    float fHighestTintAmount, fHighestFadeAmount;
};
class ImageSpaceLUTData {
public:
    BSFixedString pFilenameA[4];
    float fWeightA[4];
    NiPointer<NiTexture> spTextureA[4];
    BSGraphics::Texture* pTextureA[4];
};
class ImageSpaceManager {
public:
    int ScissorRect[4];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiPointer<BSTriShape> spScreenTriShape;
    NiPointer<BSTriShape> spScreenTriShapeColors;
    NiPointer<BSTriShape> spDynamicScreenTriShape;
    NiPointer<BSTriShape> spPartialScreenTriShape;
    bool bEnablePartialRender;
    int iMainTarget;
    float kRefractionTint[4];
    const ImageSpaceBaseData* pBaseData;
    const ImageSpaceBaseData* pOverRideBaseData;
    const ImageSpaceBaseData* pUnderwaterBaseData;
    ImageSpaceBaseData* pConsoleBaseData;
    ImageSpaceData kCurrentEOFData;
    ImageSpaceLUTData LUTData;
    ImageSpaceLUTData* pOverrideLUTData;
    float MotionBlurIntensity, MotionBlurMaxBlur;
    unsigned int ForceNoBokehDepthOfField;
    bool bIsReady, bSaveTarget, UseBokehDepthOfField;
};
class ImageSpaceEffectDepthOfField {
public:
    virtual bool IsActive() const;
};
extern bool bScreenSpaceBokeh_uValue_str;
extern bool ImageSpaceEffectHDR_UsePipboyScreenMask;
extern bool bDoDepthOfField_uValue_str;
extern unsigned int BSShaderManager_St_uiCameraInWaterState;
extern ImageSpaceManager* ImageSpaceManager_pInstance;

// src: PC_PDB_2019 0x1428d0e10
bool ImageSpaceEffectDepthOfField::IsActive() const {
    ImageSpaceManager* manager = ImageSpaceManager_pInstance;
    if (bScreenSpaceBokeh_uValue_str && manager->UseBokehDepthOfField &&
        manager->ForceNoBokehDepthOfField == 0 && ImageSpaceEffectHDR_UsePipboyScreenMask)
        return false;

    const bool inRange = BSShaderManager_St_uiCameraInWaterState - 1 <= 1;
    const bool positive = 0.0f < manager->kCurrentEOFData.kModData.fDataA[13];
    const ImageSpaceBaseData* underwater = manager->pUnderwaterBaseData;
    const bool underwaterPositive = underwater ? 0.0f < underwater->fDOFDataA[0] : false;
    return (positive || underwaterPositive) && bDoDepthOfField_uValue_str && !inRange;
}
}   // namespace ns_ImageSpaceEffectDepthOfField_IsActive

// @f4 0x1428d0e90
namespace ns_ImageSpaceEffectDepthOfField_DoDepth {
// Only the one field this function reads is known.
struct TimedState {
    uint8_t unknown_000[0x10c];
    float remaining;
};

extern TimedState* ImageSpaceManager_pInstance;

// True while the value at +0x10c of the global state is above zero.
bool ImageSpaceEffectDepthOfField_DoDepth()
{
    return ImageSpaceManager_pInstance->remaining > 0.0f;
}
}   // namespace ns_ImageSpaceEffectDepthOfField_DoDepth
