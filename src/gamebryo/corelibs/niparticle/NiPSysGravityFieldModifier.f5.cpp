// Functions of gamebryo/corelibs/niparticle/NiPSysGravityFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141c72f70
namespace ns_NiPSysGravityFieldModifier_ctor_void {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3& operator=(const NiPoint3& r) { x = r.x; y = r.y; z = r.z; return *this; }
    NiPoint3 operator-() const { return NiPoint3(-x, -y, -z); }
    bool operator==(const NiPoint3& r) const { return x == r.x && y == r.y && z == r.z; }
    void Unitize();
};

class NiPSysFieldModifier {
protected:
    NiPSysFieldModifier();
    virtual ~NiPSysFieldModifier();
    unsigned long long uiUnknown08;   // meaning unknown
    unsigned long long uiUnknown10;   // meaning unknown
    unsigned long long uiUnknown18;   // meaning unknown
    unsigned long long uiUnknown20;   // meaning unknown
    unsigned long long uiUnknown28;   // meaning unknown
    unsigned long long uiUnknown30;   // meaning unknown
    unsigned long long uiUnknown38;   // meaning unknown
    unsigned long long uiUnknown40;   // meaning unknown
    unsigned long long uiUnknown48;   // meaning unknown
};

extern const NiPoint3 NiPoint3_UNIT_Y;
extern const NiPoint3 NiPoint3_ZERO_2;

class NiPSysGravityFieldModifier : public NiPSysFieldModifier {
protected:
    NiPSysGravityFieldModifier();
    NiPoint3 m_kDirection;
    NiPoint3 m_kUnitDirection;
};

// src: PC_PDB_2019 0x141c72f70
NiPSysGravityFieldModifier::NiPSysGravityFieldModifier()
{
    // default direction: negated constant vector (guess: unit axis)
    NiPoint3 kDown = -NiPoint3_UNIT_Y;
    m_kDirection = kDown;
    m_kUnitDirection = kDown;
    m_kUnitDirection.Unitize();
    if (m_kUnitDirection == NiPoint3_ZERO_2)
        m_kUnitDirection = -NiPoint3_UNIT_Y;
}
}   // namespace ns_NiPSysGravityFieldModifier_ctor_void
