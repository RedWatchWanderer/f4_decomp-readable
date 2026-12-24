// Functions of Havok/behavior/custom/modifier/bslookat/BSLookAtModifierBoneData in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f77d80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierBoneData_GetFwdAxisMS {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77d80
void BSLookAtModifierBoneData::GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisFwdLS);
    arOut.normalize<3>();
}
}   // namespace ns_BSLookAtModifierBoneData_GetFwdAxisMS
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierBoneData_GetUpAxisMS {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e00
void BSLookAtModifierBoneData::GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisUpLS);
    arOut.normalize<3>();
}
}   // namespace ns_BSLookAtModifierBoneData_GetUpAxisMS
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f77e80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_BSLookAtModifierBoneData_GetSideAxisMS {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2


struct BSLookAtModifierBoneData {
    short m_index;
    hkVector4f m_fwdAxisLS;
    hkVector4f m_upAxisLS;
    hkBool m_specifyAxesByColor;
    hkEnum<int, signed char> m_forwardAxisColor;
    hkEnum<int, signed char> m_upAxisColor;
    float m_limitAngleDegrees;
    float m_limitAngleDegreesLeft;
    float m_limitAngleDegreesRight;
    float m_limitAngleDegreesUp;
    float m_limitAngleDegreesDown;
    float m_onGain;
    float m_offGain;
    float m_onLeadIn;
    float m_offLeadIn;
    hkBool m_rotateAboutAxes;
    hkBool m_enabled;
    hkBool m_drawDebugInfo;
    hkVector4f m_axisFwdLS;
    hkVector4f m_axisUpLS;
    hkVector4f m_axisSideLS;
    void GetFwdAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetUpAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
    void GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const;
};

// src: PC_PDB_2019 0x141f77e80
void BSLookAtModifierBoneData::GetSideAxisMS(const hkQsTransformf &arBoneMS, hkVector4f &arOut) const {
    arOut.setRotatedDir(arBoneMS.m_rotation, m_axisSideLS);
    arOut.normalize<3>();
}
}   // namespace ns_BSLookAtModifierBoneData_GetSideAxisMS
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
