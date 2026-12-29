// Functions of Havok/behavior/behavior/modifier/computerotationtotarget/hkbComputeRotationToTargetModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141fcac40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbComputeRotationToTargetModifierUtils_modifyInternal {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

class hkbComputeRotationToTargetModifier {
public:
  char m_modifierData[0x60];
  hkQuaternionf m_rotationOut;
  hkVector4f m_targetPosition;
  hkVector4f m_currentPosition;
  hkQuaternionf m_currentRotation;
  hkVector4f m_localAxisOfRotation;
  hkVector4f m_localFacingDirection;
  hkBool m_resultIsDelta;
};

class hkbComputeRotationToTargetModifierUtils {
public:
  static void modifyInternal(hkbComputeRotationToTargetModifier &mod);
};

// src: PC_PDB_2019 0x141fcac40
void hkbComputeRotationToTargetModifierUtils::modifyInternal(hkbComputeRotationToTargetModifier &mod) {
  hkVector4f toTarget;
  toTarget.setSub(mod.m_targetPosition, mod.m_currentPosition);
  hkVector4f targetLocal;
  targetLocal.setRotatedInverseDir(mod.m_currentRotation, toTarget);
  const hkVector4f axis = mod.m_localAxisOfRotation;
  targetLocal.subMul(axis.dot<3>(targetLocal), axis);
  targetLocal.normalize<3>();
  if (targetLocal.isOk<3>()) {
    hkVector4f facing = mod.m_localFacingDirection;
    facing.subMul(facing.dot<3>(axis), axis);
    facing.normalize<3>();
    if (facing.isOk<3>()) {
      hkQuaternionf rotation;
      if (targetLocal.dot<3>(facing).getReal() >= -0.9999f) {
        hkQuaternionUtil::_computeShortestRotation(facing, targetLocal, rotation);
      } else {
        mod.m_localAxisOfRotation.normalize<3>();
        rotation.m_vec = mod.m_localAxisOfRotation;
      }
#ifdef __clang__
      if (mod.m_resultIsDelta) {
#else
      if (mod.m_resultIsDelta != nullptr) {
#endif
        mod.m_rotationOut = rotation;
      } else {
        auto t1 = mod.m_currentRotation;
        mod.m_rotationOut.setMul(t1, rotation);
      }
    }
  }
}
}   // namespace ns_hkbComputeRotationToTargetModifierUtils_modifyInternal
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
