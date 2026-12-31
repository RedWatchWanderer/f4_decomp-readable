// Functions of bsshader/shaders/BSParticleShaderEmitter in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"

// @f4 0x14284c240  bsshader/shaders/BSParticleShaderEmitter.cpp:47
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#define NIPOINT3_SPECIAL_MEMBERS

extern const float real_3f800000;
extern const float real_bf800000;
extern const float real_3f000000;

extern "C" float BSRandom_Float(float fMin, float fMax);
extern "C" unsigned int BSRandom_UnsignedInt_uint_2(unsigned int uiMin, unsigned int uiMax);

inline NiPoint3 operator+(const NiPoint3& a, const NiPoint3& b) { return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z); }
inline NiPoint3 operator*(const NiPoint3& a, float f) { return NiPoint3(a.x * f, a.y * f, a.z * f); }

class BSParticleShaderProperty {
public:
    char pad000[0xa0];
    float fInitialSpeed;
    float fSpeedVariance;
    char pad0a8[0xbc - 0xa8];
    unsigned int uiAnimStartFrame;
    unsigned int uiAnimStartFrameVariance;
    char pad0c4[0xd0 - 0xc4];
    unsigned int uiTextureFrame;
    unsigned int uiTextureFrameVariance;
};

class BSParticleShaderEmitter : public NiRefObject {
public:
    struct TextureAnimInfo {
        float fCurrentFrame;
        unsigned int uiTotalFrames;
    };

    struct ParticleData {
        NiPoint3 kPosition;
        float fAge;
        NiPoint3 kVelocity;
        char pad1c[0x30 - 0x1c];
    };

private:
    void InitParticle(unsigned int auiIndex, NiPoint3& arPos, NiPoint3& arVel);

public:
    BSParticleShaderProperty* pProperty;
    unsigned short uiEmitterType;
    unsigned short uiParticleCount;
    float fAlpha;
    float fGenerateRemainder;
    float fMaxParticleRatio;
    TextureAnimInfo* pTextureAnims;
    ParticleData InstanceDataA[78];
};

// src: PC_PDB_2019 0x14284c240
void BSParticleShaderEmitter::InitParticle(unsigned int auiIndex, NiPoint3& arPos, NiPoint3& arVel)
{
    ParticleData& rparticle = InstanceDataA[auiIndex];
    float fRandom = BSRandom_Float(real_bf800000, real_3f800000);
    float fSpeed = fRandom * pProperty->fSpeedVariance * real_3f000000 + pProperty->fInitialSpeed;
    NiPoint3 birthOffset = arVel * fSpeed;
    rparticle.kPosition.x = birthOffset.x + arPos.x;
    rparticle.kPosition.y = birthOffset.y + arPos.y;
    rparticle.kPosition.z = birthOffset.z + arPos.z;
    rparticle.fAge = 0.0f;
    rparticle.kVelocity.x = arVel.x;
    rparticle.kVelocity.y = arVel.y;
    rparticle.kVelocity.z = arVel.z;

    if (pTextureAnims) {
        unsigned __int64 uiFrame = pProperty->uiTextureFrame;
        unsigned int uiRandom = BSRandom_UnsignedInt_uint_2(0, pProperty->uiTextureFrameVariance);
        TextureAnimInfo* pAnims = pTextureAnims;
        pAnims[auiIndex].uiTotalFrames = (unsigned int)(uiFrame + uiRandom);
        unsigned int uiStart = pProperty->uiAnimStartFrame;
        float fRandomFrame = BSRandom_Float(0.0f, static_cast<float>(pProperty->uiAnimStartFrameVariance));
        pTextureAnims[auiIndex].fCurrentFrame = static_cast<float>(uiStart) + fRandomFrame;
    }
}
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
