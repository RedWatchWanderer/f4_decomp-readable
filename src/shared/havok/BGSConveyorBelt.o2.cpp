// Functions of shared/havok/BGSConveyorBelt in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateSwimming
#include "f4_common.h"
#include "BSFixedString.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "types/bhkNPCollisionObject.h"
#include "enums/BSVisit.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[64];

// @f4 0x140057570  shared/havok/BGSConveyorBelt.cpp:117
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace ns_BGSConveyorBelt_lambda_fc2cdbda_operator_call {
#define g_vectorfConstants g_vectorfConstants_2
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkCharacterStateSwimming

#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSurfaceVelocity : public hkReferencedObject {
public:
  enum Space { WORLD, LOCAL };
  unsigned char m_space;
};
class hknpLinearSurfaceVelocity : public hknpSurfaceVelocity {
public:
  enum ProjectMethod { SIMPLE };
  hknpLinearSurfaceVelocity(const hkVector4f &, Space, ProjectMethod);
  char m_projectionData[0x30 - sizeof(hknpSurfaceVelocity)];
  hkVector4f m_velocity;
};
class hknpMaterial {
public:
  hknpMaterial(const hknpMaterial &);
  hkStringPtr m_name;
  char m_contactProperties[0x28];
  hknpSurfaceVelocity *m_surfaceVelocity;
  char m_collisionProperties[0x18];
};
class hknpMaterialLibrary {
public:
  char m_signals[0x28];
  hknpMaterial *m_entries;
  hknpMaterialId addEntry(const hknpMaterial &);
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
  void acquireWriteAccess();
  void releaseWriteAccess();
};
class ReadAccess {
public:
  hknpThreadSafetyCheck *check;
  explicit ReadAccess(hknpThreadSafetyCheck &c) : check(&c) { check->acquireReadAccess(); }
  ~ReadAccess() { check->releaseReadAccess(); }
};
class WriteAccess {
public:
  hknpThreadSafetyCheck *check;
  explicit WriteAccess(hknpThreadSafetyCheck &c) : check(&c) { check->acquireWriteAccess(); }
  ~WriteAccess() { check->releaseWriteAccess(); }
};
class hknpWorld {
public:
  enum RebuildCachesMode { KEEP_CACHES };
  void setBodyMaterial(hknpBodyId, hknpMaterialId, RebuildCachesMode);
  char m_worldData[0x5c8];
  hknpMaterialLibrary *m_materialLibrary;
  char m_simulationData[0xc0];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hknpMaterialLibrary *getMaterialLibrary() {
    ReadAccess guard(m_threadSafetyCheck);
    return m_materialLibrary;
  }
  __forceinline hknpMaterialLibrary *accessMaterialLibrary() {
    WriteAccess write(m_threadSafetyCheck);
    {
      ReadAccess read(m_threadSafetyCheck);
    }
    return m_materialLibrary;
  }
};
class hknpBSWorld : public hknpWorld {};
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *);
namespace BGSConveyorBelt {
class ConveyorBelt {
public:
  char m_owner[0x10];
  hkRefPtr<hknpLinearSurfaceVelocity> spSurfVel;
  BSFixedString Target;
  hkVector4f LinVelLS;
  bool On, Reverse;
  void SetSurfaceVelocity(hknpBSWorld &, const bhkNPCollisionObject &, hknpSurfaceVelocity *);
};
}

enum ConveyorResult { kReady, kNoWorld = 3, kAlreadySet };
struct ConveyorVisitor {
  BGSConveyorBelt::ConveyorBelt *__this;
  ConveyorResult &res;
};

// src: PC_PDB_2019 0x140057570
unsigned BGSConveyorBelt_lambda_fc2cdbda_operator_call(const ConveyorVisitor *self, bhkNPCollisionObject *apColObj) throw() {
  hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(apColObj);
  if (world) {
    bool same;
    if (!self->__this->spSurfVel) {
      self->__this->spSurfVel.setAndDontIncrementRefCount(
          new hknpLinearSurfaceVelocity(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                        hknpSurfaceVelocity::LOCAL, hknpLinearSurfaceVelocity::SIMPLE));
      self->__this->spSurfVel->m_space = hknpSurfaceVelocity::WORLD;
      const hkVector4f &sign = self->__this->Reverse ? hkVector4f::getConstant<HK_QUADREAL_MINUS1>()
                                                   : hkVector4f::getConstant<HK_QUADREAL_1>();
      hkVector4f velocity = sign;
      velocity.mul(self->__this->LinVelLS);
      self->__this->spSurfVel->m_velocity = velocity;
    }
    hknpMaterialLibrary *materials = world->getMaterialLibrary();
    const hknpMaterial &material = materials->m_entries[apColObj->GetBody()->m_materialId.m_value];
    same = material.m_surfaceVelocity == self->__this->spSurfVel.val();
    if (!same) {
      hknpMaterial newMat(material);
      newMat.m_surfaceVelocity = self->__this->spSurfVel.val();
      hknpMaterialId newMatId = world->accessMaterialLibrary()->addEntry(newMat);
      world->setBodyMaterial(apColObj->GetBodyId(), newMatId, hknpWorld::KEEP_CACHES);
    }
    if (self->__this->On)
      self->__this->SetSurfaceVelocity(*world, *apColObj, self->__this->spSurfVel.val());
    else
      self->__this->SetSurfaceVelocity(*world, *apColObj, 0);
    self->res = same ? kAlreadySet : kReady;
    return BSVisit::Continue;
  }
  self->res = kNoWorld;
  return BSVisit::Continue;
}
}   // namespace ns_BGSConveyorBelt_lambda_fc2cdbda_operator_call
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
