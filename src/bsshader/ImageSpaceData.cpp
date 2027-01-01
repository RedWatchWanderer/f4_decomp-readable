// Functions of bsshader/ImageSpaceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14284c680  bsshader/ImageSpaceData.cpp:26
namespace ns_ImageSpaceBaseData_ctor {
#pragma pack(push, 1)
struct ImageSpaceBaseData
{
	unsigned int fHDRDataA[9]; // +0x0
	unsigned int fCinematicDataA_0;
	unsigned int fCinematicDataA_1;
	unsigned __int64 u2c;
	unsigned __int64 u34;
	unsigned __int64 u3c;
	unsigned __int64 u44;
	unsigned __int64 u4c;
	unsigned int u54;
};
#pragma pack(pop)

ImageSpaceBaseData* ImageSpaceBaseData_ctor(ImageSpaceBaseData* apThis)
{
	apThis->fHDRDataA[0] = 0x40400000;
	apThis->fHDRDataA[1] = 0x40e00000;
	apThis->u34 = 0;
	apThis->u3c = 0;
	apThis->u44 = 0;
	apThis->u54 = 0;
	apThis->fHDRDataA[2] = 0x3f19999a;
	apThis->fHDRDataA[3] = 0x3f000000;
	apThis->fHDRDataA[4] = 0x3e19999a;
	apThis->fHDRDataA[5] = 0x3e19999a;
	apThis->fHDRDataA[7] = 0x3fc00000;
	apThis->fHDRDataA[6] = 0x3fe66666;
	apThis->fHDRDataA[8] = 0x40600000;
	apThis->fCinematicDataA_0 = 0x3f666666;
	apThis->fCinematicDataA_1 = 0x3fc00000;
	apThis->u2c = 0x3f8ccccd;
	apThis->u4c = 0x40000000;
	return apThis;
}
}   // namespace ns_ImageSpaceBaseData_ctor

// @f4 0x14284c700  bsshader/ImageSpaceData.cpp:118
namespace ns_ImageSpaceBaseData_WeightedAdd {

struct ImageSpaceBaseData
{
    float fHDRDataA[9]; // +0x0
    float fCinematicDataA[3]; // +0x24
    float fTintDataA[4]; // +0x30
    float fDOFDataA[6]; // +0x40
};

void ImageSpaceBaseData_WeightedAdd(ImageSpaceBaseData* aOp1AndDest, ImageSpaceBaseData* aOp2, float afOp2Weigtht)
{
    aOp1AndDest->fHDRDataA[0] = (afOp2Weigtht * aOp2->fHDRDataA[0]) + aOp1AndDest->fHDRDataA[0];
    aOp1AndDest->fHDRDataA[1] = (afOp2Weigtht * aOp2->fHDRDataA[1]) + aOp1AndDest->fHDRDataA[1];
    aOp1AndDest->fHDRDataA[2] = (afOp2Weigtht * aOp2->fHDRDataA[2]) + aOp1AndDest->fHDRDataA[2];
    aOp1AndDest->fHDRDataA[3] = (afOp2Weigtht * aOp2->fHDRDataA[3]) + aOp1AndDest->fHDRDataA[3];
    aOp1AndDest->fHDRDataA[4] = (afOp2Weigtht * aOp2->fHDRDataA[4]) + aOp1AndDest->fHDRDataA[4];
    aOp1AndDest->fHDRDataA[5] = (afOp2Weigtht * aOp2->fHDRDataA[5]) + aOp1AndDest->fHDRDataA[5];
    aOp1AndDest->fHDRDataA[6] = (afOp2Weigtht * aOp2->fHDRDataA[6]) + aOp1AndDest->fHDRDataA[6];
    aOp1AndDest->fHDRDataA[7] = (afOp2Weigtht * aOp2->fHDRDataA[7]) + aOp1AndDest->fHDRDataA[7];
    aOp1AndDest->fHDRDataA[8] = (afOp2Weigtht * aOp2->fHDRDataA[8]) + aOp1AndDest->fHDRDataA[8];
    aOp1AndDest->fCinematicDataA[0] = (afOp2Weigtht * aOp2->fCinematicDataA[0]) + aOp1AndDest->fCinematicDataA[0];
    aOp1AndDest->fCinematicDataA[1] = (afOp2Weigtht * aOp2->fCinematicDataA[1]) + aOp1AndDest->fCinematicDataA[1];
    aOp1AndDest->fCinematicDataA[2] = (afOp2Weigtht * aOp2->fCinematicDataA[2]) + aOp1AndDest->fCinematicDataA[2];
    aOp1AndDest->fTintDataA[0] = (afOp2Weigtht * aOp2->fTintDataA[0]) + aOp1AndDest->fTintDataA[0];
    aOp1AndDest->fTintDataA[1] = (afOp2Weigtht * aOp2->fTintDataA[1]) + aOp1AndDest->fTintDataA[1];
    aOp1AndDest->fTintDataA[2] = (afOp2Weigtht * aOp2->fTintDataA[2]) + aOp1AndDest->fTintDataA[2];
    aOp1AndDest->fTintDataA[3] = (afOp2Weigtht * aOp2->fTintDataA[3]) + aOp1AndDest->fTintDataA[3];
    aOp1AndDest->fDOFDataA[0] = (afOp2Weigtht * aOp2->fDOFDataA[0]) + aOp1AndDest->fDOFDataA[0];
    aOp1AndDest->fDOFDataA[1] = (afOp2Weigtht * aOp2->fDOFDataA[1]) + aOp1AndDest->fDOFDataA[1];
    aOp1AndDest->fDOFDataA[2] = (afOp2Weigtht * aOp2->fDOFDataA[2]) + aOp1AndDest->fDOFDataA[2];
    aOp1AndDest->fDOFDataA[4] = (afOp2Weigtht * aOp2->fDOFDataA[4]) + aOp1AndDest->fDOFDataA[4];
    aOp1AndDest->fDOFDataA[5] = (afOp2Weigtht * aOp2->fDOFDataA[5]) + aOp1AndDest->fDOFDataA[5];

    uint32_t uiDst = (uint32_t)(__int64)(&aOp1AndDest->fDOFDataA[3])[0];
    uint32_t uiSrc = (uint32_t)(__int64)(&aOp2->fDOFDataA[3])[0];
    (&aOp1AndDest->fDOFDataA[3])[0] = (float)(__int64)((((uint32_t)((float)(__int64)(uiSrc >> 3) * afOp2Weigtht + (float)(__int64)(uiDst >> 3)) << 3) | ((uiSrc | uiDst) & 0xffffff87u)));
}
}   // namespace ns_ImageSpaceBaseData_WeightedAdd

// @f4 0x14284c8d0  bsshader/ImageSpaceData.cpp:151
struct ImageSpaceBaseData {
  struct HDR {
    float eyeAdaptSpeed, bloomBlurRadius, bloomThreshold, bloomScale;
    float receiveBloomThreshold, white, sunlightScale, skyScale,
        eyeAdaptStrength;
  } fHDRDataA;

  struct Cinematic {
    float saturation, brightness, contrast;
  } fCinematicDataA;

  struct Tint {
    float amount;
    struct Color {
      float red, green, blue;
    } color;
  } fTintDataA;

  float fDOFDataA[6];
};

// src: modding community, ImageSpaceBaseData layout; interpolation inferred
// from the caller.
void ImageSpaceBaseData_Blend(ImageSpaceBaseData &aDest, const ImageSpaceBaseData &aOp1,
                   const ImageSpaceBaseData &aOp2, float afWeigtht) {
  const float finvweight = 1.0f - afWeigtht;
  aDest.fHDRDataA.eyeAdaptSpeed = finvweight * aOp1.fHDRDataA.eyeAdaptSpeed +
                                 afWeigtht * aOp2.fHDRDataA.eyeAdaptSpeed;
  aDest.fHDRDataA.bloomBlurRadius = finvweight * aOp1.fHDRDataA.bloomBlurRadius +
                                   afWeigtht * aOp2.fHDRDataA.bloomBlurRadius;
  aDest.fHDRDataA.bloomThreshold = finvweight * aOp1.fHDRDataA.bloomThreshold +
                                  afWeigtht * aOp2.fHDRDataA.bloomThreshold;
  aDest.fHDRDataA.bloomScale =
      finvweight * aOp1.fHDRDataA.bloomScale + afWeigtht * aOp2.fHDRDataA.bloomScale;
  aDest.fHDRDataA.receiveBloomThreshold =
      finvweight * aOp1.fHDRDataA.receiveBloomThreshold +
      afWeigtht * aOp2.fHDRDataA.receiveBloomThreshold;
  aDest.fHDRDataA.white =
      finvweight * aOp1.fHDRDataA.white + afWeigtht * aOp2.fHDRDataA.white;
  aDest.fHDRDataA.sunlightScale = finvweight * aOp1.fHDRDataA.sunlightScale +
                                 afWeigtht * aOp2.fHDRDataA.sunlightScale;
  aDest.fHDRDataA.skyScale =
      finvweight * aOp1.fHDRDataA.skyScale + afWeigtht * aOp2.fHDRDataA.skyScale;
  aDest.fHDRDataA.eyeAdaptStrength = finvweight * aOp1.fHDRDataA.eyeAdaptStrength +
                                    afWeigtht * aOp2.fHDRDataA.eyeAdaptStrength;
  aDest.fCinematicDataA.saturation = finvweight * aOp1.fCinematicDataA.saturation +
                                    afWeigtht * aOp2.fCinematicDataA.saturation;
  aDest.fCinematicDataA.brightness = finvweight * aOp1.fCinematicDataA.brightness +
                                    afWeigtht * aOp2.fCinematicDataA.brightness;
  aDest.fCinematicDataA.contrast = finvweight * aOp1.fCinematicDataA.contrast +
                                  afWeigtht * aOp2.fCinematicDataA.contrast;
  aDest.fTintDataA.amount =
      finvweight * aOp1.fTintDataA.amount + afWeigtht * aOp2.fTintDataA.amount;
  aDest.fTintDataA.color.red =
      finvweight * aOp1.fTintDataA.color.red + afWeigtht * aOp2.fTintDataA.color.red;
  aDest.fTintDataA.color.green = finvweight * aOp1.fTintDataA.color.green +
                                afWeigtht * aOp2.fTintDataA.color.green;
  aDest.fTintDataA.color.blue =
      finvweight * aOp1.fTintDataA.color.blue + afWeigtht * aOp2.fTintDataA.color.blue;
  for (unsigned i = 0; i < 6; ++i)
    aDest.fDOFDataA[i] = finvweight * aOp1.fDOFDataA[i] + afWeigtht * aOp2.fDOFDataA[i];
}

// @f4 0x14284cb20  bsshader/ImageSpaceData.cpp:185
// src: PDB 1.10.155 name ImageSpaceData::ClearModData; description (ours): initializes the selected object fields to their observed default values.
struct ImageSpaceData
{
    char pad0[0x70];
    uint32_t kModData_fDataA_6; // +0x70
    char pad74[0x18];
    uint32_t kModData_fDataA_13; // +0x8C
    char pad90[0x14];
    uint32_t kModData_fDataA_19; // +0xA4
    char padA8[0x4];
    uint32_t fHighestFadeAmount; // +0xAC
};

void ImageSpaceData_ClearModData(uint8_t* fields) {
    ImageSpaceData* pThis = reinterpret_cast<ImageSpaceData*>(fields);
    pThis->fHighestFadeAmount = 0;
    *reinterpret_cast<uint64_t*>(fields + 88) = 0;
    *reinterpret_cast<uint64_t*>(fields + 96) = 0;
    *reinterpret_cast<uint64_t*>(fields + 104) = 0;
    pThis->kModData_fDataA_6 = 0;
    pThis->kModData_fDataA_13 = 0;
    pThis->kModData_fDataA_19 = 0;
    *reinterpret_cast<uint64_t*>(fields + 152) = 0;
}

// @f4 0x14284cb60  bsshader/ImageSpaceData.cpp:170
namespace ns_ImageSpaceData_SetBaseData {
struct ImageSpaceBaseData {
    uint32_t values[22];
};

struct Color {
    __forceinline void operator*=(const float& scale) {
        red *= scale;
        green *= scale;
        blue *= scale;
    }

    float red;
    float green;
    float blue;
};

struct ImageSpaceData {
    void ImageSpaceData_SetBaseData(const ImageSpaceBaseData& params);

    union {
        ImageSpaceBaseData kBaseData;
        struct {
            uint8_t unk00[0x30];
            float intensity;
            Color color;
        };
    };
    uint8_t unk58[0x50];
    float fHighestTintAmount;
};

// Copies the parameters and premultiplies the colour by the intensity.
void ImageSpaceData::ImageSpaceData_SetBaseData(const ImageSpaceBaseData& apBaseData) {
    kBaseData = apBaseData;
    fHighestTintAmount = intensity;
    color *= fHighestTintAmount;
}
}   // namespace ns_ImageSpaceData_SetBaseData

// @f4 0x14284cd30  bsshader/ImageSpaceData.cpp:255
extern __declspec(thread) unsigned int etMemContextS;

struct BlendParameters
{
    float fHDRDataA[9];
    float fCinematicDataA[3];
    float weight;
    float weightedColor[3];
};

struct BlendState : BlendParameters
{
    float otherParameters[26];
    float maximumWeight;
};

void ImageSpaceData_ApplyBaseModifier(BlendState& state, const BlendParameters& scale,
                   const BlendParameters& offset, float amount)
{
    const unsigned int previousContext = etMemContextS;
    etMemContextS = 31;

    for (int i = 0; i < 9; ++i)
        state.fHDRDataA[i] -= (state.fHDRDataA[i] - (state.fHDRDataA[i] * scale.fHDRDataA[i] + offset.fHDRDataA[i])) * amount;
    for (int i = 0; i < 3; ++i)
        state.fCinematicDataA[i] -= (state.fCinematicDataA[i] - (state.fCinematicDataA[i] * scale.fCinematicDataA[i] + offset.fCinematicDataA[i])) * amount;

    if (scale.weight > state.maximumWeight)
        state.maximumWeight = scale.weight;
    const float falpha = scale.weight;
    state.weight += falpha;
    for (int i = 0; i < 3; ++i)
        state.weightedColor[i] += falpha * scale.weightedColor[i];

    etMemContextS = previousContext;
}

// @f4 0x14284cf90  bsshader/ImageSpaceData.cpp:292
struct Src {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    uint32_t u1c;
    uint32_t u20;
    uint32_t u24;
    uint32_t u28;
    uint32_t u2c;
    uint32_t u30;
    float f34;
    uint32_t u38;
    uint32_t u3c;
    float f40;
    float f44;
    uint32_t u48;
    float f4c;
};

struct Dst {
    uint8_t unk00[0x58];
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    float f6c;
    float f70;
    uint32_t u74;
    uint32_t u78;
    uint32_t u7c;
    uint32_t u80;
    uint32_t u84;
    uint32_t u88;
    float f8c;
    uint32_t u90;
    uint32_t u94;
    float f98;
    float f9c;
    uint32_t ua0;
    float fa4;
    float fHighestTintAmount;
    float fHighestFadeAmount;
};

extern "C" void ImageSpaceData_ApplyModifierData(Dst* self, Src* aData)
{
    float v = aData->f00;
    if (v > self->fHighestFadeAmount) {
        self->fHighestFadeAmount = v;
    }

    float falpha = aData->f00;
    self->f58 = falpha + self->f58;
    self->f5c = falpha * aData->f04 + self->f5c;
    self->f60 = falpha * aData->f08 + self->f60;
    self->f64 = falpha * aData->f0c + self->f64;

    float f102 = aData->f10;
    if (f102 > self->f68) {
        self->f68 = f102;
    }

    float f142 = aData->f14;
    if (f142 > self->f6c) {
        self->f6c = f142;
    }

    float f182 = aData->f18;
    if (f182 > self->f70) {
        self->f70 = f182;
        self->u74 = aData->u1c;
        self->u78 = aData->u20;
        self->u7c = aData->u24;
        self->u80 = aData->u28;
        self->u84 = aData->u2c;
        self->u88 = aData->u30;
    }

    float f342 = aData->f34;
    if (f342 > self->f8c) {
        self->f8c = f342;
        self->u90 = aData->u38;
        self->u94 = aData->u3c;
        self->ua0 = aData->u48;
    }

    float f982 = self->f98;
    float v40 = aData->f40;
    if (!(v40 > f982)) {
        v40 = f982;
    }
    self->f98 = v40;

    float v9c = self->f9c;
    float v44 = aData->f44;
    if (!(v44 > v9c)) {
        v44 = v9c;
    }
    self->f9c = v44;

    self->fa4 = aData->f4c * self->fa4;
}
