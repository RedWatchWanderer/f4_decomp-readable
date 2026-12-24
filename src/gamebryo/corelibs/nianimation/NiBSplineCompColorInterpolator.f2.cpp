// Functions of gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c36cb0
namespace ns_NiBSplineCompColorInterpolator_IsEqual {
// Compares a compressed color B-spline interpolator with another: equal when their base data are equal and both
// compression scalars match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
// src: RTTI (NiBSplineColorInterpolator)
class NiBSplineColorInterpolator : public NiObject
{
public:
    bool NiBSplineColorInterpolator_IsEqual(NiObject* object);   // NiBSplineColorInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompColorInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompColorInterpolator : public NiBSplineColorInterpolator
{
public:
    bool NiBSplineCompColorInterpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x38];
    float compressionScalars[2];
};

bool NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator_IsEqual(NiObject* object)
{
    if (!NiBSplineColorInterpolator::NiBSplineColorInterpolator_IsEqual(object))
        return false;
    NiBSplineCompColorInterpolator* other = static_cast<NiBSplineCompColorInterpolator*>(object);
    for (uint32_t i = 0; i < 2; ++i)
    {
        if (compressionScalars[i] != other->compressionScalars[i])
            return false;
    }
    return true;
}
}   // namespace ns_NiBSplineCompColorInterpolator_IsEqual

// @f4 0x141c36e50
namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiColorA {
struct Color {float r,g,b,a;};
struct Spline {
    void NiBSplineData_GetCompactedValueDegree3(float time,Color* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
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
    int field44;
    float bias,multiplier;
    bool NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiColorA(float time,void* object,Color* output);
};
bool Interpolator::NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiColorA(float time,void*,Color* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        Color values;
        Color sampled;
        spline->NiBSplineData_GetCompactedValueDegree3((time-startTime)/(endTime-startTime),&values,4,controlData,startIndex,bias,multiplier);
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
}   // namespace ns_NiBSplineCompColorInterpolator_Update_float_NiObjectNET_NiColorA
