// Functions of gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <cmath>
#include <math.h>

// @f4 0x141c37ef0  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:233
// Compares a compressed transform B-spline interpolator with another: equal when their base data are equal and
// all six compression scalars match.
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
// src: RTTI (NiBSplineTransformInterpolator)
class NiBSplineTransformInterpolator : public NiObject
{
public:
    bool NiBSplineTransformInterpolator_IsEqual(NiObject* object);   // NiBSplineTransformInterpolator::IsEqual, the base class's own
};

// src: RTTI (NiBSplineCompTransformInterpolator); a private stand-in until include/ has the type.
class NiBSplineCompTransformInterpolator : public NiBSplineTransformInterpolator
{
public:
    bool NiBSplineCompTransformInterpolator_IsEqual(NiObject* object);

    unsigned char unknown010[0x50];
    float compressionScalars[6];
};

bool NiBSplineCompTransformInterpolator::NiBSplineCompTransformInterpolator_IsEqual(NiObject* pkObject)
{
    if (!NiBSplineTransformInterpolator::NiBSplineTransformInterpolator_IsEqual(pkObject))
        return false;
    NiBSplineCompTransformInterpolator* other = static_cast<NiBSplineCompTransformInterpolator*>(pkObject);
    for (uint32_t ui = 0; ui < 6; ++ui)
    {
        if (compressionScalars[ui] != other->compressionScalars[ui])
            return false;
    }
    return true;
}

// @f4 0x141c38120  gamebryo/corelibs/nianimation/NiBSplineCompTransformInterpolator.cpp:48
// Source: FNV nibsplinetransforminterpolator.cpp; target handle layout and compressed spline parameters.
struct Vector {float x,y,z;Vector(float a,float b,float c):x(a),y(b),z(c){}};
struct Quaternion {float m_fW,m_fX,m_fY,m_fZ;Quaternion(float a,float b,float c,float d):m_fW(a),m_fX(b),m_fY(c),m_fZ(d){}void NiQuaternion_FastNormalize();};
struct Transform {Vector m_kTranslate;Quaternion m_kRotate;float m_fScale;void SetRotation(const Quaternion& q){m_kRotate.m_fW=q.m_fW;m_kRotate.m_fX=q.m_fX;m_kRotate.m_fY=q.m_fY;m_kRotate.m_fZ=q.m_fZ;}bool Valid() const {return m_fScale!=-3.4028234663852886e+38f||m_kRotate.m_fX!=-3.4028234663852886e+38f||m_kTranslate.x!=-3.4028234663852886e+38f;}};
struct Spline {void NiBSplineData_GetCompactedValueDegree3(float,float*,unsigned int,void*,unsigned int,float,float);};
struct Interpolator {virtual void slot0();void* field08;float m_fLastTime;int field14;float m_fStartTime,m_fEndTime;Spline* m_spData;void* m_spBasisData;Transform m_kTransformValue;unsigned int m_kTransCPHandle,m_kRotCPHandle,m_kScaleCPHandle;int field5c;float translationBias,translationMultiplier,rotationBias,rotationMultiplier,scaleBias,scaleMultiplier;bool NiBSplineCompTransformInterpolator_Update_NiQuatTransform(float,void*,Transform&);};
bool Interpolator::NiBSplineCompTransformInterpolator_Update_NiQuatTransform(float fTime,void*,Transform& kValue){
 if(m_fLastTime==fTime){kValue=m_kTransformValue;if(!m_kTransformValue.Valid())return false;return true;}
 float ratio=(fTime-m_fStartTime)/(m_fEndTime-m_fStartTime);float afValues[4];
 if(m_kTransCPHandle!=0xffff){m_spData->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,3,m_spBasisData,m_kTransCPHandle,translationBias,translationMultiplier);m_kTransformValue.m_kTranslate.x=afValues[0];m_kTransformValue.m_kTranslate.y=afValues[1];m_kTransformValue.m_kTranslate.z=afValues[2];}
 if(m_kRotCPHandle!=0xffff){m_spData->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,4,m_spBasisData,m_kRotCPHandle,rotationBias,rotationMultiplier);m_kTransformValue.SetRotation(Quaternion(afValues[0],afValues[1],afValues[2],afValues[3]));m_kTransformValue.m_kRotate.NiQuaternion_FastNormalize();}
 if(m_kScaleCPHandle!=0xffff){m_spData->NiBSplineData_GetCompactedValueDegree3(ratio,afValues,1,m_spBasisData,m_kScaleCPHandle,scaleBias,scaleMultiplier);m_kTransformValue.m_fScale=afValues[0];}
 kValue=m_kTransformValue;if(!m_kTransformValue.Valid())return false;m_fLastTime=fTime;return true;
}

// @f4 0x142af16b0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiBSplineCompTransformInterpolator = result;
}

// @f4 0x142af16d0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiBSplineCompTransformInterpolator;

void init_ISQRT_FACTOR_NiBSplineCompTransformInterpolator()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiBSplineCompTransformInterpolator = result;
}
