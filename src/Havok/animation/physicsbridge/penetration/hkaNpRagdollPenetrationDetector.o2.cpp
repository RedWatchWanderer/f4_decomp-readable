// Functions of Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e19e00
namespace ns_hkaNpRagdollPenetrationDetector_Setup_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_Setup_ctor

// @f4 0x141e19e20
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_ctor {
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_ctor

// @f4 0x141e19e40
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_dtor {
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_dtor
