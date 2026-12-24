// Functions of Havok/behavior/custom/BSCustomUtils in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142008bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSCustomUtils_GetVectorRotation {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace BSCustomUtils {
void GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector);
}

// src: PC_PDB_2019 0x142008bc0
void BSCustomUtils::GetVectorRotation(const hkQuaternionf &arQuat, const hkVector4f &arInVector, hkVector4f &arOutVector) {
    arOutVector.setRotatedDir(arQuat, arInVector);
    arOutVector.normalize<3>();
}
}   // namespace ns_BSCustomUtils_GetVectorRotation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x142008d70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSCustomUtils_Slerp {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


namespace BSCustomUtils {
float Lerp(float aStart, float aEnd, float aPct);
void Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult);
}

// src: PC_PDB_2019 0x142008d70
void BSCustomUtils::Slerp(const hkQuaternionf &aQuat1C, const hkQuaternionf &aQuat2C, float aPct, hkQuaternionf &arResult) {
    arResult.m_vec(0) = Lerp(aQuat1C.m_vec(0), aQuat2C.m_vec(0), aPct);
    arResult.m_vec(1) = Lerp(aQuat1C.m_vec(1), aQuat2C.m_vec(1), aPct);
    arResult.m_vec(2) = Lerp(aQuat1C.m_vec(2), aQuat2C.m_vec(2), aPct);
    arResult.m_vec(3) = Lerp(aQuat1C.m_vec(3), aQuat2C.m_vec(3), aPct);
    arResult.normalize();
}
}   // namespace ns_BSCustomUtils_Slerp
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
