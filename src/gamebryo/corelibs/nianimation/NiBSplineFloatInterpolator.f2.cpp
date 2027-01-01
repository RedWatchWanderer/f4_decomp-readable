// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38790  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:189
struct NiBSplineFloatInterpolator { char pad0[0x30]; float m_fFloatValue; int m_kFloatCPHandle; };
bool NiBSplineInterpolator_IsEqual(const NiBSplineFloatInterpolator* a, const NiBSplineFloatInterpolator* b);
bool NiBSplineFloatInterpolator_IsEqual(NiBSplineFloatInterpolator* self, const NiBSplineFloatInterpolator* pkObject)
{
    if (!NiBSplineInterpolator_IsEqual(self, pkObject))
        return false;
    if (self->m_fFloatValue != pkObject->m_fFloatValue)
        return false;
    return (pkObject->m_kFloatCPHandle == self->m_kFloatCPHandle) ? true : false;
}

// @f4 0x141c38930  gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator.cpp:49
struct NiBSplineData {
    void NiBSplineData_GetValueDegree3(float time,float* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float m_fLastTime;
    int field14;
    float m_fStartTime,m_fEndTime;
    NiBSplineData* m_spData;
    void* m_spBasisData;
    float m_fFloatValue;
    unsigned int m_kFloatCPHandle;


    bool NiBSplineFloatInterpolator_Update(float time,void* object,float* output);
};
bool Interpolator::NiBSplineFloatInterpolator_Update(float fTime,void*,float* fValue)
{
    if(m_fLastTime==fTime){*fValue=m_fFloatValue;return true;}
    if(m_kFloatCPHandle!=0xffff) {
        m_spData->NiBSplineData_GetValueDegree3((fTime-m_fStartTime)/(m_fEndTime-m_fStartTime),&m_fFloatValue,1,m_spBasisData,m_kFloatCPHandle);
    }
    *fValue=m_fFloatValue;
    m_fLastTime=fTime;
    return true;
}
