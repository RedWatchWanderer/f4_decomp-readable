// Functions of gamebryo/corelibs/nianimation/NiBSplineColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c36530
namespace ns_NiBSplineColorInterpolator_IsEqual {
// src: modding community (NiColorA)
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: RTTI (.?AVNiBSplineColorInterpolator@@); fields from this function, names from the modding community (Gamebryo)
class NiBSplineColorInterpolator {
public:
    virtual ~NiBSplineColorInterpolator();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    NiColorA color;          // 30
    uint32_t colorHandle;    // 40
};

bool NiBSplineInterpolator_IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other);  // NiBSplineInterpolator::IsEqual

// src: modding community (NiObject::IsEqual, overridden by NiBSplineColorInterpolator) and RTTI. Equal when the
// B-spline base is equal, the constant colour matches and both use the same control-point handle.
bool IsEqual(NiBSplineColorInterpolator* interpolator, NiBSplineColorInterpolator* other)
{
    if (!NiBSplineInterpolator_IsEqual(interpolator, other)) {
        return false;
    }
    if (interpolator->color.r != other->color.r || interpolator->color.g != other->color.g ||
        interpolator->color.b != other->color.b || interpolator->color.a != other->color.a) {
        return false;
    }
    if (other->colorHandle != interpolator->colorHandle) {
        return false;
    }
    return true;
}
}   // namespace ns_NiBSplineColorInterpolator_IsEqual

// @f4 0x141c36710
namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiColorA {
struct Color {float r,g,b,a;};
struct Spline {
    void NiBSplineData_GetValueDegree3(float time,Color* output,int dimension,void* data,unsigned int start);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    Spline* spline;
    void* controlData;
    Color cached;
    unsigned int startIndex;


    bool NiBSplineColorInterpolator_Update_float_NiObjectNET_NiColorA(float time,void* object,Color* output);
};
bool Interpolator::NiBSplineColorInterpolator_Update_float_NiObjectNET_NiColorA(float time,void*,Color* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Color values;
        Color sampled;
        spline->NiBSplineData_GetValueDegree3((time-startTime)/(endTime-startTime),&values,4,controlData,startIndex);
        sampled.r=values.r;
        sampled.g=values.g;
        sampled.b=values.b;
        sampled.a=values.a;
        cached=sampled;
    }
    *output=cached;
    lastTime=time;
    return true;
}
}   // namespace ns_NiBSplineColorInterpolator_Update_float_NiObjectNET_NiColorA
