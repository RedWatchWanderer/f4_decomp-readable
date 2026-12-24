// Functions of gamebryo/corelibs/nianimation/NiBSplineFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x141c38790
namespace ns_NiBSplineFloatInterpolator_IsEqual {
struct NiBSplineFloatInterpolator { char pad0[0x30]; float m_fValue; int m_nValue; };
bool NiBSplineInterpolator_IsEqual(const NiBSplineFloatInterpolator* a, const NiBSplineFloatInterpolator* b);
bool NiBSplineFloatInterpolator_IsEqual(const NiBSplineFloatInterpolator* self, const NiBSplineFloatInterpolator* other)
{
    if (!NiBSplineInterpolator_IsEqual(self, other))
        return false;
    if (self->m_fValue != other->m_fValue)
        return false;
    return (other->m_nValue == self->m_nValue) ? true : false;
}
}   // namespace ns_NiBSplineFloatInterpolator_IsEqual

// @f4 0x141c38930
namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_float {
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,float* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    float cached;
    unsigned int startIndex;


    bool NiBSplineFloatInterpolator_Update_float_NiObjectNET_float(float time,void* object,float* output);
};
bool Interpolator::NiBSplineFloatInterpolator_Update_float_NiObjectNET_float(float time,void*,float* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        spline->NiBSplineData_GetValueDegree3((time-startTime)/(endTime-startTime),&cached,1,controlData,startIndex);
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace ns_NiBSplineFloatInterpolator_Update_float_NiObjectNET_float
