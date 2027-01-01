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

// @f4 0x141c36cb0  gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator.cpp:176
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

bool NiBSplineCompColorInterpolator::NiBSplineCompColorInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBSplineColorInterpolator::NiBSplineColorInterpolator_IsEqual(pkObject))
        return false;
    NiBSplineCompColorInterpolator* other = static_cast<NiBSplineCompColorInterpolator*>(pkObject);
    for (uint32_t ui = 0; ui < 2; ++ui)
    {
        if (compressionScalars[ui] != other->compressionScalars[ui])
            return false;
    }
    return true;
}

// @f4 0x141c36e50  gamebryo/corelibs/nianimation/NiBSplineCompColorInterpolator.cpp:46
struct NiBSplineData {
    void NiBSplineData_GetCompactedValueDegree3(float time,NiColorA* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
};
struct Interpolator {
    virtual void slot0();
    void* field08;
    float m_fLastTime;
    int field14;
    float m_fStartTime,m_fEndTime;
    NiBSplineData* m_spData;
    void* m_spBasisData;
    NiColorA m_kColorAValue;
    unsigned int m_kColorACPHandle;
    int m_kBasisHandle;
    float bias,multiplier;
    bool NiBSplineCompColorInterpolator_Update_NiColorA(float time,void* object,NiColorA* output);
};
bool Interpolator::NiBSplineCompColorInterpolator_Update_NiColorA(float fTime,void*,NiColorA* kValue)
{
    if(m_fLastTime==fTime){*kValue=m_kColorAValue;return true;}
    if(m_kColorACPHandle!=0xffff) {
        NiColorA afValues;
        NiColorA sampled;
        m_spData->NiBSplineData_GetCompactedValueDegree3((fTime-m_fStartTime)/(m_fEndTime-m_fStartTime),&afValues,4,m_spBasisData,m_kColorACPHandle,bias,multiplier);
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
