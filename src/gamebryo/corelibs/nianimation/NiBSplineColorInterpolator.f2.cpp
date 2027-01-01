// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>
#include "shared/NiColorA.h"
#include "types/NiBSplineData.h"
#include "types/NiBSplineBasisData.h"

// @f4 0x141c36530  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:192

// src: RTTI (.?AVNiBSplineColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBSplineColorInterpolator {
public:
    virtual ~NiBSplineColorInterpolator();

    void* unk08;
    void* unk10;
    void* unk18;
    NiBSplineData* m_spData_m_pObject;
    NiBSplineBasisData* m_spBasisData_m_pObject;
    NiColorA m_kColorAValue;          // 30
    uint32_t m_kColorACPHandle;    // 40
};

bool NiBSplineInterpolator_IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other);  // NiBSplineInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiBSplineColorInterpolator) and RTTI. Equal when the
// B-spline base is equal, the constant colour matches and both use the same control-point handle.
bool IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* pkObject)
{
    if (!NiBSplineInterpolator_IsEqual(interpolator, pkObject)) {
        return false;
    }
    if (interpolator->m_kColorAValue.r != pkObject->m_kColorAValue.r || interpolator->m_kColorAValue.g != pkObject->m_kColorAValue.g ||
        interpolator->m_kColorAValue.b != pkObject->m_kColorAValue.b || interpolator->m_kColorAValue.a != pkObject->m_kColorAValue.a) {
        return false;
    }
    if (pkObject->m_kColorACPHandle != interpolator->m_kColorACPHandle) {
        return false;
    }
    return true;
}

// @f4 0x141c36710  gamebryo/corelibs/nianimation/NiBSplineColorInterpolator.cpp:49
struct Color {float r,g,b,a;};
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,Color* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float m_fLastTime;
    int field14;
    float m_fStartTime,m_fEndTime;
    Spline* m_spData;
    void* m_spBasisData;
    Color m_kColorAValue;
    unsigned int m_kColorACPHandle;


    bool NiBSplineColorInterpolator_Update_NiColorA(float time,void* object,Color* output);
};
bool Interpolator::NiBSplineColorInterpolator_Update_NiColorA(float fTime,void*,Color* kValue)
{
    if(m_fLastTime==fTime){*kValue=m_kColorAValue;return true;}
    if(m_kColorACPHandle!=0xffff) {
        Color afValues;
        Color sampled;
        m_spData->NiBSplineData_GetValueDegree3((fTime-m_fStartTime)/(m_fEndTime-m_fStartTime),&afValues,4,m_spBasisData,m_kColorACPHandle);
        sampled.r=afValues.r;
        sampled.g=afValues.g;
        sampled.b=afValues.b;
        sampled.a=afValues.a;
        m_kColorAValue=sampled;
    }
    *kValue=m_kColorAValue;
    m_fLastTime=fTime;
    return true;
}
