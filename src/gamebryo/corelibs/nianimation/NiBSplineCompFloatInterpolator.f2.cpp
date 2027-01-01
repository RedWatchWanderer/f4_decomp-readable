// Functions of gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>

// @f4 0x141c372d0  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:173
// Compares a compressed float B-spline interpolator with another: equal when their base data are equal and both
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
// src: RTTI (NiBSplineFloatInterpolator)
class NiBSplineFloatInterpolator : public NiObject
{
public:
    bool NiBSplineFloatInterpolator_IsEqual(NiObject* object);   // NiBSplineFloatInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompFloatInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompFloatInterpolator : public NiBSplineFloatInterpolator
{
public:
    bool NiBSplineCompFloatInterpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x28];
    float compressionScalars[2];
};

bool NiBSplineCompFloatInterpolator::NiBSplineCompFloatInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBSplineFloatInterpolator::NiBSplineFloatInterpolator_IsEqual(pkObject))
        return false;
    NiBSplineCompFloatInterpolator* other = static_cast<NiBSplineCompFloatInterpolator*>(pkObject);
    for (uint32_t ui = 0; ui < 2; ++ui)
    {
        if (compressionScalars[ui] != other->compressionScalars[ui])
            return false;
    }
    return true;
}

// @f4 0x141c37470  gamebryo/corelibs/nianimation/NiBSplineCompFloatInterpolator.cpp:46
struct NiBSplineData {
    void NiBSplineData_GetCompactedValueDegree3(float time,float* output,int dimension,void* data,unsigned int start,float bias,float multiplier);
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

    float bias,multiplier;
    bool NiBSplineCompFloatInterpolator_Update(float time,void* object,float* output);
};
bool Interpolator::NiBSplineCompFloatInterpolator_Update(float fTime,void*,float* fValue)
{
    if(m_fLastTime==fTime){*fValue=m_fFloatValue;return true;}
    if(m_kFloatCPHandle!=0xffff) {
        m_spData->NiBSplineData_GetCompactedValueDegree3((fTime-m_fStartTime)/(m_fEndTime-m_fStartTime),&m_fFloatValue,1,m_spBasisData,m_kFloatCPHandle,bias,multiplier);
    }
    *fValue=m_fFloatValue;
    m_fLastTime=fTime;
    return true;
}
