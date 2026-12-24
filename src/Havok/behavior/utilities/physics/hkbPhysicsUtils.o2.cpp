// Functions of Havok/behavior/utilities/physics/hkbPhysicsUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>

// @f4 0x1418a91e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkbPhysicsUtils_applyHardKeyFrame {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define g_vectorfConstants g_vectorfConstants_2

class hkbPhysicsInterface {
public:
  virtual void slot0();
  virtual void slot1();
  virtual void slot2();
  virtual void slot3();
  virtual void slot4();
  virtual void slot5();
  virtual void slot6();
  virtual void slot7();
  virtual void slot8();
  virtual void slot9();
  virtual void slot10();
  virtual void slot11();
  virtual void getCenterOfMassLocal(hkReferencedObject *, hkVector4f &) const;
  virtual void slot13();
  virtual void getRigidBodyTransform(hkReferencedObject *,
                                     hkQsTransformf &) const;
  virtual void slot15();
  virtual void slot16();
  virtual void setLinearVelocity(hkReferencedObject *, const hkVector4f &);
  virtual void slot18();
  virtual void setAngularVelocity(hkReferencedObject *, const hkVector4f &);
};
class hkbPhysicsUtils {
public:
  static void applyHardKeyFrame(hkbPhysicsInterface *, const hkVector4f &,
                                const hkQuaternionf &, float,
                                hkReferencedObject *);
};
// src: PC_PDB_2019 0x1418a91e0
void hkbPhysicsUtils::applyHardKeyFrame(hkbPhysicsInterface *physicsInterface,
                                        const hkVector4f &nextPosition,
                                        const hkQuaternionf &nextOrientation,
                                        float invDeltaTime,
                                        hkReferencedObject *rigidBody) {
  if (!rigidBody)
    return;
  hkSimdFloat32 step = hkSimdFloat32::fromFloat(invDeltaTime);
  hkQsTransformf transform;
  physicsInterface->getRigidBodyTransform(rigidBody, transform);
  {
    hkVector4f linearVelocity;
    hkVector4f oldCenterOfMassLocal, oldCenterOfMassWorld;
    physicsInterface->getCenterOfMassLocal(rigidBody, oldCenterOfMassLocal);
    oldCenterOfMassWorld.setTransformedPos(transform, oldCenterOfMassLocal);
    linearVelocity._setRotatedDir(nextOrientation, oldCenterOfMassLocal);
    linearVelocity.add(nextPosition);
    linearVelocity.sub(oldCenterOfMassWorld);
    linearVelocity.mul(step);
    physicsInterface->setLinearVelocity(rigidBody, linearVelocity);
  }
  {
    hkVector4f angularVelocity;
    hkQuaternionf quatDif;
    quatDif.setMulInverse(nextOrientation, transform.getRotation());
    quatDif.normalize();
    if (!quatDif.hasValidAxis()) {
      angularVelocity.setZero();
    } else {
      hkSimdFloat32 speed = hkSimdFloat32::fromFloat(quatDif.getAngle()) * step;
      hkVector4f axis;
      quatDif.getAxis(axis);
      angularVelocity.setMul(speed, axis);
    }
    physicsInterface->setAngularVelocity(rigidBody, angularVelocity);
  }
}
}   // namespace ns_hkbPhysicsUtils_applyHardKeyFrame
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
