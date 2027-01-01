// Functions of shared/tesforms/world/TESObjectREFR in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESObjectREFR
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "types/bhkNPCollisionObject.h"
#include "TESObjectREFR.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_TESObjectREFR[16 * 4];

// @f4 0x14040c4f0  shared/tesforms/world/TESObjectREFR.cpp:14020
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("REFR_SLOT")
#pragma push_macro("REFR_TEN_SLOTS")

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_TESObjectREFR



namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8ce70
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

extern "C" const NiPoint3 NiPoint3_ZERO;


// src: PC_PDB_2019 0x14040c4f0
void TESObjectREFR::GetLinearVelocity(NiPoint3& arVelocity) const
{
    arVelocity.x = NiPoint3_ZERO.x;
    arVelocity.y = NiPoint3_ZERO.y;
    arVelocity.z = NiPoint3_ZERO.z;

    if (NiAVObject* p3D = Get3D()) {
        hkVector4f linVel = hkVector4f::getConstant<HK_QUADREAL_0>();
        bhkNPCollisionObject* pcollisionObject = bhkUtilFunctions::FindFirstCollisionObject(p3D);
        if (pcollisionObject && pcollisionObject->GetLinearVelocity(linVel)) {
            // Q14: Use the shared SIMD scale for each component conversion.
            const __m128 scale = _mm_set_ss(1.0f / 0.0142875f);
            _mm_store_ss(&arVelocity.x, _mm_mul_ss(linVel.getComponent(0).m_real, scale));
            arVelocity.y = linVel.getComponent(1).getReal() * _mm_cvtss_f32(scale);
            _mm_store_ss(&arVelocity.z, _mm_mul_ss(linVel.getComponent(2).m_real, scale));
        }
    }
}
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("REFR_SLOT")
#pragma pop_macro("REFR_TEN_SLOTS")
