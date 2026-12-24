// Functions of game/ai/combat/CombatUtilities in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <DirectXMath.h>
#include "NiPoint3.h"
#include "NiPoint3A.h"

// @f4 0x1410b7720
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatUtilities_CalculateRelativeDistance {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// DirectX::g_XMInfinity (+inf in all four lanes), not bound by name in the shared symbol map.
static const DirectX::XMVECTORI32 DirectX_g_XMInfinity = { 0x7F800000, 0x7F800000, 0x7F800000, 0x7F800000 };

class CombatUtilities
{
public:
    static float CalculateRelativeDistance(NiPoint3 const& arLocation1, NiPoint3 const& arLocation2, NiPoint3 const& arReferenceLocation);
};

static inline float NiPoint3A_Dot(const NiPoint3A& a, const NiPoint3A& b)
{
    // Q14: _mm_load_ps (with 16-byte-aligned locals) matches the original stack slot order and movaps loads.
    DirectX::XMVECTOR va = _mm_load_ps(&a.x);
    DirectX::XMVECTOR vb = _mm_load_ps(&b.x);
    return DirectX::XMVectorGetX(DirectX::XMVector3Dot(va, vb));
}

static inline float NiPoint3A_Length(const NiPoint3A& v)
{
    DirectX::XMVECTOR len = DirectX::XMVector3Length(_mm_load_ps(&v.x));
    return DirectX::XMVectorGetX(DirectX::XMVectorAndInt(DirectX::XMVectorNotEqual(len, DirectX_g_XMInfinity), len));
}

// src: PC_PDB_2019 0x1410b7720
float CombatUtilities::CalculateRelativeDistance(NiPoint3 const& arLocation1, NiPoint3 const& arLocation2, NiPoint3 const& arReferenceLocation)
{
    // Q14: NiPoint3A.h omits __declspec(align(16)); aligning the locals here produces the original movaps loads.
    __declspec(align(16)) NiPoint3A vec1 = arLocation1 - arReferenceLocation;
    __declspec(align(16)) NiPoint3A vec2 = arLocation2 - arReferenceLocation;
    float fDot = NiPoint3A_Dot(vec1, vec2);
    float fLength = NiPoint3A_Length(vec1);
    if (fLength > 0.0f)
        return fDot / fLength - fLength;
    return NiPoint3A_Length(vec2);
}
}   // namespace ns_CombatUtilities_CalculateRelativeDistance
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
