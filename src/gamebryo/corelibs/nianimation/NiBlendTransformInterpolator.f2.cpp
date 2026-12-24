// Functions of gamebryo/corelibs/nianimation/NiBlendTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <cmath>

// @f4 0x141c24930
namespace ns_NiBlendTransformInterpolator_StoreSingleValue {
class NiObjectNET;

// src: Gamebryo (NiSqrt, SSE form)
inline float NiSqrt(float fValue)
{
    return sqrtf(fValue);
}

// src: Gamebryo (NiQuaternion)
class NiQuaternion
{
public:
    NiQuaternion() {}
    NiQuaternion(float fW, float fX, float fY, float fZ) : m_fW(fW), m_fX(fX), m_fY(fY), m_fZ(fZ) {}

    friend NiQuaternion operator*(float fScalar, const NiQuaternion& q)
    {
        return NiQuaternion(fScalar * q.m_fW, fScalar * q.m_fX, fScalar * q.m_fY, fScalar * q.m_fZ);
    }

    __forceinline void Normalize()
    {
        float fLength = m_fX * m_fX + m_fW * m_fW + m_fY * m_fY + m_fZ * m_fZ;
        float fInvLength = 1.0f / NiSqrt(fLength);
        m_fW = m_fW * fInvLength;
        m_fX = m_fX * fInvLength;
        m_fY = m_fY * fInvLength;
        m_fZ = m_fZ * fInvLength;
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

// src: Gamebryo (NiQuatTransform)
class NiQuatTransform
{
public:
    const NiQuaternion& GetRotate() const { return m_kRotate; }
    void SetRotate(const NiQuaternion& kRotate) { m_kRotate = kRotate; }

    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }

    void MakeInvalid()
    {
        m_kTranslate.x = -FLT_MAX;
        m_kRotate.m_fX = -FLT_MAX;
        m_fScale = -FLT_MAX;
    }

    NiPoint3 m_kTranslate;      // 00
    NiQuaternion m_kRotate;     // 0c
    float m_fScale;             // 1c
};

// NiInterpolator::INVALID_TIME
extern const float NiBlendInterpolator_INVALID_TIME;

// src: Gamebryo (NiRefObject + NiObject virtuals; slots unnamed where the game's layout is not known)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    virtual void GetRTTI() const;
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void CreateClone(void* arCloning);
    virtual void LoadBinary(void* arStream);
    virtual void LinkObject(void* arStream);
    virtual void RegisterStreamables(void* arStream);
    virtual void SaveBinary(void* arStream);
    virtual void IsEqual(void* apObject);
    virtual void ProcessClone(void* arCloning);
    virtual void PostLinkObject(void* arStream);
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI() const;
    virtual void GetBlockAllocationSize() const;
    virtual void GetGroup() const;
    virtual void SetGroup(void* apGroup);
    virtual void IsNiControllerManager() const;

    unsigned int m_uiRefCount;  // 08
};

// src: Gamebryo (NiInterpolator, reduced)
class NiInterpolator : public NiRefObject
{
public:
    virtual bool Update(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);   // slot 40

    float m_fLastTime;          // 10
};

// src: Gamebryo (NiBlendInterpolator, reduced to the fields used here)
class NiBlendInterpolator : public NiInterpolator
{
public:
    enum { MANAGER_CONTROLLED_MASK = 0x01 };

    bool GetManagerControlled() const { return (m_uFlags & MANAGER_CONTROLLED_MASK) != 0; }

    bool GetSingleUpdateTime(float& fTime)
    {
        if (GetManagerControlled())
            fTime = m_fSingleTime;
        return fTime != NiBlendInterpolator_INVALID_TIME;
    }

    unsigned char m_uFlags;                     // 18
    unsigned char m_ucArraySize;                // 19
    void* m_pkInterpArray;                      // 20
    NiInterpolator* m_pkSingleInterpolator;     // 28
    float m_fWeightThreshold;                   // 30
    float m_fSingleTime;                        // 34
};

// src: PC_PDB_2019 0x141c24930
class NiBlendTransformInterpolator : public NiBlendInterpolator
{
public:
    bool StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue);
};

// src: PC_PDB_2019 0x141c24930
bool NiBlendTransformInterpolator::StoreSingleValue(float fTime, NiObjectNET* pkInterpTarget, NiQuatTransform& kValue)
{
    if (!GetSingleUpdateTime(fTime))
    {
        kValue.MakeInvalid();
        return false;
    }

    if (m_pkSingleInterpolator->Update(fTime, pkInterpTarget, kValue))
    {
        if (kValue.IsRotateValid())
        {
            NiQuaternion kRotate = kValue.GetRotate();
            kRotate.Normalize();
            kValue.SetRotate(kRotate);
        }
        return true;
    }

    kValue.MakeInvalid();
    return false;
}
}   // namespace ns_NiBlendTransformInterpolator_StoreSingleValue

// @f4 0x141c25010
namespace ns_NiBlendInterpolator_GetSingleUpdateTime {
extern float NiBlendInterpolator_INVALID_TIME;

uint8_t NiBlendInterpolator_GetSingleUpdateTime(uint64_t arg1, uint64_t arg2)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    if (!((value1 & 1) == 0)) {
        const uint32_t value61 = *reinterpret_cast<const uint32_t*>(arg1 + 0x34);
        *reinterpret_cast<uint32_t*>(arg2) = value61;
    }
    const float value111 = NiBlendInterpolator_INVALID_TIME;
    const float value191 = *reinterpret_cast<const float*>(arg2);
    if (!(value111 != value191)) {
        return 0;
    } else {
        return 1;
    }
}
}   // namespace ns_NiBlendInterpolator_GetSingleUpdateTime

// @f4 0x141c25030
namespace ns_NiBlendInterpolator_GetUpdateTimeForItem {
extern float NiBlendInterpolator_INVALID_TIME;

uint8_t NiBlendInterpolator_GetUpdateTimeForItem(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg3);
    if (!(value1 == 0)) {
        const float value91 = *reinterpret_cast<const float*>(arg3 + 0xc);
        if (!(_mm_cvtss_f32(_mm_setzero_ps()) == value91)) {
            const uint8_t value161 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
            if (!((value161 & 1) == 0)) {
                const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg3 + 0x18);
                *reinterpret_cast<uint32_t*>(arg2) = value221;
            }
            const float value281 = NiBlendInterpolator_INVALID_TIME;
            const float value361 = *reinterpret_cast<const float*>(arg2);
            if (!(value281 == value361)) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace ns_NiBlendInterpolator_GetUpdateTimeForItem

// @f4 0x142af0bc0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiBlendTransformInterpolator

// @f4 0x142af0be0
namespace ns_init_ISQRT_FACTOR_NiBlendTransformInterpolator {
extern float real_3f758559;
extern float real_bf000000;
extern float real_3f800a31;
extern float ISQRT_FACTOR_NiBlendTransformInterpolator;

void init_ISQRT_FACTOR_NiBlendTransformInterpolator()
{
    float value = real_3f758559;
    float numerator = real_bf000000;
    float denominator = sqrtf(value) * value;
    ISQRT_FACTOR_NiBlendTransformInterpolator = (numerator / denominator) * real_3f800a31;
}
}   // namespace ns_init_ISQRT_FACTOR_NiBlendTransformInterpolator
