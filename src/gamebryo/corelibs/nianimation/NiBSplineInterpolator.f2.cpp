// Functions of gamebryo/corelibs/nianimation/NiBSplineInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/NiBSplineData.h"

// @f4 0x141c55b80  gamebryo/corelibs/nianimation/NiBSplineInterpolator.cpp:177
namespace ns_NiBSplineInterpolator_IsEqual {
class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void v3();
    virtual void v4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual bool IsEqual(NiObject* other);
};

class NiInterpolator : public NiObject {
public:
    bool NiInterpolator_IsEqual(NiObject* other);
    char pad[0x18 - 8];
};


class NiBSplineInterpolator : public NiInterpolator {
public:
    virtual bool IsEqual(NiObject* other);

    float m_fStartTime;        // 0x18
    float m_fEndTime;          // 0x1c
    NiObject* m_spData;         // 0x20
    NiObject* m_spBasisData;        // 0x28
};

bool NiBSplineInterpolator::IsEqual(NiObject* pkOther)
{
    if (!NiInterpolator_IsEqual(pkOther))
        return false;
    NiBSplineInterpolator* o = (NiBSplineInterpolator*)pkOther;
    if (m_fStartTime == o->m_fStartTime && m_fEndTime == o->m_fEndTime)
        return true;
    if ((m_spData && !o->m_spData) || (!m_spData && o->m_spData))
        return false;
    if (m_spData && !m_spData->IsEqual(o->m_spData))
        return false;
    if ((m_spBasisData && !o->m_spBasisData) || (!m_spBasisData && o->m_spBasisData))
        return false;
    if (m_spBasisData && !m_spBasisData->IsEqual(o->m_spBasisData))
        return false;
    return false;
}
}   // namespace ns_NiBSplineInterpolator_IsEqual
