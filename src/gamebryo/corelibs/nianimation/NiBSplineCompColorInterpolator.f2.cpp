// Functions of gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>
#include "types/NiRTTI.h"
#include "types/NiNode.h"
#include "types/NiSwitchNode.h"
#include "types/BSFadeNode.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSGeometry.h"
#include "types/NiTriStrips.h"
#include "types/BSTriShape.h"
#include "types/BSDynamicTriShape.h"
#include "types/BSSegmentedTriShape.h"
#include "types/BSSubIndexTriShape.h"
#include "types/NiGeometry.h"
#include "types/NiTriBasedGeom.h"
#include "types/NiTriShape.h"
#include "types/NiParticles.h"
#include "types/NiParticleSystem.h"
#include "types/BSLines.h"
#include "types/bhkNPCollisionObject.h"
#include "types/NiCloningProcess.h"
#include "types/NiStream.h"
#include "shared/NiColorA.h"

// @f4 0x141c36cb0
// Compares a compressed color B-spline interpolator with another: equal when their base data are equal and both
// compression scalars match.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;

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

// @f4 0x141c36e50
struct NiBSplineData {
    void NiBSplineData_GetCompactedValueDegree3(float time,NiColorA* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float lastTime;
    int field14;
    float startTime,endTime;
    NiBSplineData* spline;
    void* controlData;
    NiColorA cached;
    unsigned int startIndex;
    int field44;
    float bias,multiplier;
    bool NiBSplineCompColorInterpolator_Update_NiColorA(float time,void* object,NiColorA* output);
};
bool Interpolator::NiBSplineCompColorInterpolator_Update_NiColorA(float time,void*,NiColorA* output)
{
    if(lastTime==time){*output=cached;return true;}
    if(startIndex!=0xffff) {
        NiColorA values;
        NiColorA sampled;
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
