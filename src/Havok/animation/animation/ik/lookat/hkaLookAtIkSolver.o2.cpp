// Functions of Havok/animation/animation/ik/lookat/hkaLookAtIkSolver in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142036ed0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_pi")
#pragma push_macro("hkSse_piOver2")
#pragma push_macro("hkSse_signMask")
namespace ns_hkaLookAtIkSolver_sphericalFromCartesian {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_signMask hkMath_hkSse_signMask
#define hkSse_pi hkMath_hkSse_pi
#define hkSse_piOver2 hkMath_hkSse_piOver2
#define hkSse_floatOne hkMath_hkSse_floatOne
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hkaLookAtIkSolver {
public:
  static void sphericalFromCartesian(hkVector4f &cartesianInSphericalOut);
};

// src: PC_PDB_2019 0x142036ed0
void hkaLookAtIkSolver::sphericalFromCartesian(
    hkVector4f &cartesianInSphericalOut) {
  const hkSimdFloat32 epsilon = hkSimdFloat32::fromFloat(0.0001f);
  hkSimdFloat32 radius = cartesianInSphericalOut.length<3>();
  if (radius < epsilon) {
    cartesianInSphericalOut.setZero();
    return;
  }
  hkSimdFloat32 x = cartesianInSphericalOut.getComponent<0>();
  hkSimdFloat32 y = cartesianInSphericalOut.getComponent<1>();
  hkSimdFloat32 elevation = hkSimdFloat32::fromFloat(hkMath::asin(
      (cartesianInSphericalOut.getComponent<2>() / radius).getReal()));
  hkSimdFloat32 azimuth = hkVector4UtilImpl<hkFloat32>::atan2(y, x);
  cartesianInSphericalOut.set(radius, azimuth, elevation,
                              hkSimdFloat32::getConstant<HK_QUADREAL_0>());
}
}   // namespace ns_hkaLookAtIkSolver_sphericalFromCartesian
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_pi")
#pragma pop_macro("hkSse_piOver2")
#pragma pop_macro("hkSse_signMask")
