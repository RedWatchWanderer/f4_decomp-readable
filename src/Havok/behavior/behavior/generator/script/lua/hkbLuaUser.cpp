// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaUser in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7eb90
namespace ns_hkMath_quadReciprocal_hkbLuaUser {
// One Newton-Raphson step refining an approximate reciprocal of four floats.
__m128 hkMath_quadReciprocal_hkbLuaUser(const __m128* values)
{
    const __m128 estimate = _mm_rcp_ps(*values);
    const __m128 product = _mm_mul_ps(*values, estimate);
    return _mm_mul_ps(_mm_sub_ps(_mm_set1_ps(2.0f), product), estimate);
}
}   // namespace ns_hkMath_quadReciprocal_hkbLuaUser

// @f4 0x141a7ebb0
namespace ns_hkbLuaUser_openLuaUser {
void hkbLuaBase_registerFunction(void*, const char*, void (*)());
void hkbLuaUser_hklua_hkbGetRagdollBalanceErrorModelSpace();

void hkbLuaUser_openLuaUser(void* apArg1)
{
    hkbLuaBase_registerFunction(apArg1, "hkbGetRagdollBalanceErrorModelSpace", hkbLuaUser_hklua_hkbGetRagdollBalanceErrorModelSpace);
}
}   // namespace ns_hkbLuaUser_openLuaUser
