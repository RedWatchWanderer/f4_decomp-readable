// Functions of gamebryo/corelibs/niparticle/NiPSysAirFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include "NiAVObject.h"

// @f4 0x141c686a0  gamebryo/corelibs/niparticle/NiPSysAirFieldModifier.cpp:35
namespace ns_NiPSysAirFieldModifier_ctor_char {

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

extern "C" const NiPoint3 NiPSysAirFieldModifier_m_ckUninitializePosition;

class NiPSysFieldModifier {
public:
    NiPSysFieldModifier(const char* name, NiAVObject* field, float magnitude, float attenuation,
                        bool useMaxDistance, float maxDistance);
    virtual ~NiPSysFieldModifier();

private:
    char m_modifierState[0x28];
    NiAVObject* m_fieldObject;
    float m_magnitude;
    float m_attenuation;
    bool m_useMaxDistance;
    float m_maxDistance;
    float m_maxDistanceSquared;
};

class NiPSysAirFieldModifier : public NiPSysFieldModifier {
public:
    NiPSysAirFieldModifier(const char* name, NiAVObject* field, float magnitude, float attenuation, bool useMaxDistance,
                           float maxDistance, NiPoint3 direction, float airFriction, float inheritedVelocity,
                           bool inheritRotation, bool componentOnly, bool enableSpread, float spread);
    virtual ~NiPSysAirFieldModifier();
    void SetDirection(const NiPoint3& direction);

private:
    NiPoint3 m_kLastFieldPosition;
    float m_fLastUpdateTime;
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
    float m_fAirFriction;
    float m_fInheritVelocity;
    bool m_bInheritRotation;
    bool m_bComponentOnly;
    bool m_bEnableSpread;
    float m_fSpread;
};

static inline float ClampUnit(float value, float upperBound)
{
    if (!(value >= 0.0f))
        value = 0.0f;
    else if (value > upperBound)
        value = upperBound;
    return value;
}

// src: PC_PDB_2019 0x141c686a0
NiPSysAirFieldModifier::NiPSysAirFieldModifier(const char* pcName, NiAVObject* pkFieldObj, float fMagnitude, float fAttenuation,
                                             bool bUseMaxDistance, float fMaxDistance, NiPoint3 kDirection,
                                             float fAirFriction, float fInheritVelocity, bool bInheritRotation,
                                             bool bComponentOnly, bool bEnableSpread, float fSpread)
    : NiPSysFieldModifier(pcName, pkFieldObj, fMagnitude, fAttenuation, bUseMaxDistance, fMaxDistance),
      m_bInheritRotation(bInheritRotation), m_bComponentOnly(bComponentOnly), m_bEnableSpread(bEnableSpread)
{
    SetDirection(kDirection);
    const float upperBound = 1.0f;
    m_fAirFriction = ClampUnit(fAirFriction, upperBound);
    m_fInheritVelocity = ClampUnit(fInheritVelocity, upperBound);
    m_fSpread = ClampUnit(fSpread, upperBound);
    m_kLastFieldPosition = NiPSysAirFieldModifier_m_ckUninitializePosition;
    m_fLastUpdateTime = FLT_MAX;
}
}   // namespace ns_NiPSysAirFieldModifier_ctor_char
