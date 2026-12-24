// Functions of shared/ai/BGSAIWorldLocationPrimitive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140008ff0
namespace ns_BGSAIWorldLocationPrimitive_GetOuterBoundRadius {
// src: PC_PDB_2019 0x140008ff0

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

struct SmartPtr
{
    TESObjectREFR* pObject;
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const unsigned int* apHandle, SmartPtr& arSmartPtr);

class NiPoint3
{
public:
    float Length() const
    {
        return sqrtf(x * x + y * y + z * z);
    }

    float x;
    float y;
    float z;
};

class BGSPrimitive
{
public:
    uint64_t unk00;
    uint32_t unk08;
    NiPoint3 kRadii;
};

class BGSAIWorldLocationPrimitive
{
public:
    virtual float GetOuterBoundRadius() const;

    unsigned int hRef;
    BGSPrimitive* pPrim;
};

float BGSAIWorldLocationPrimitive::GetOuterBoundRadius() const
{
    SmartPtr spref;
    spref.pObject = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&hRef, spref);
    TESObjectREFR* pRef = spref.pObject;
    if (pRef)
    {
        float fRadius = pPrim->kRadii.Length();
        pRef->handleRefObject.DecRefCount();
        return fRadius;
    }
    return 0.0f;
}
}   // namespace ns_BGSAIWorldLocationPrimitive_GetOuterBoundRadius

// @f4 0x14000af60
namespace ns_NiPoint3_Length {
float NiPoint3_Length(float* v)
{
    float a = v[0] * v[0];
    float b = v[1] * v[1];
    float c = v[2] * v[2];
    return sqrtf(a + b + c);
}
}   // namespace ns_NiPoint3_Length

// @f4 0x14000afa0
namespace ns_NiSqrt {
// Square root of a float.
float NiSqrt(float value)
{
    return sqrtf(value);
}
}   // namespace ns_NiSqrt

// @f4 0x14000b210
namespace ns_sqrt {
// sqrt_float: square root of a single-precision value (src: reasoned from sqrtss in disasm).
// Plain leaf: sqrtss xmm0, xmm0; ret.
float sqrt_float(float value)
{
    return sqrtf(value);
}
}   // namespace ns_sqrt
