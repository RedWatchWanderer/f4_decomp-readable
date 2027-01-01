// Functions of bshavok/bhkCharRigidBodyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "MemoryManager.h"

// @f4 0x141dca960  bshavok/bhkCharRigidBodyController.cpp:557
namespace ns_bhkCharRigidBodyController_InitPhysicsSystemImpl {
struct hknpBodyQualityIdDiscriminant;
struct hknpMotionIdDiscriminant;

enum hknpBodyFlags { CHARACTER_BODY_FLAG = 0x40 };

struct hknpBodyCinfo {
  hknpBodyCinfo() throw();

  const hknpShape *m_shape;
  hkUint32 m_reservedBodyId;
  hknpMotionId m_motionId;
  hknpBodyQualityId m_qualityId;
  hknpMaterialId m_materialId;
  hkUint32 m_collisionFilterInfo;
  hkFlags<hknpBodyFlags, hkUint32> m_flags;
  hkReal m_collisionLookAheadDistance;
  const char *m_name;
  hkUlong m_userData;
  hkVector4f m_position;
  hkVector4f m_orientation;
  hkUlong m_spuFlags;
  hkReferencedObject *m_localFrame;
};

struct hknpMaterial {
  hknpMaterial() throw();


  const char *m_name;
  hkUint32 m_isExclusive;
  hkInt32 m_flags;
  hkUint8 m_triggerType;
  unsigned char m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction, m_staticFriction, m_restitution;
  unsigned char m_frictionCombinePolicy, m_restitutionCombinePolicy;
  hkHalf m_weldingTolerance;
  float m_maxContactImpulse, m_fractionOfClippedImpulseToApply;
  unsigned char m_massChangerCategory;
  hkHalf m_massChangerHeavyObjectFactor;
  char contactSettings[0x28];
};

class hknpMotionCinfo {
public:
  hknpMotionPropertiesId m_motionPropertiesId;
  hkBool m_enableDeactivation;
  float m_inverseMass, m_massFactor, m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  hkVector4f m_inverseInertiaLocal, m_centerOfMassWorld;
  hkQuaternionf m_orientation;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hknpMotionCinfo() throw();
  void initializeWithMass(const hknpBodyCinfo *, int, float) throw();
};

class hknpMotionProperties {
public:
  unsigned m_flags;
  char properties[60];
  hknpMotionProperties() : m_flags(0) { setPreset(1, 9.81f, 1.0f); }
  void setPreset(int, float, float) throw();
};
extern void hknpMotionProperties_setPreset(hknpMotionProperties*, int, float, float) throw();
inline void hknpMotionProperties::setPreset(int p, float g, float u) throw() {
  hknpMotionProperties_setPreset(this,p,g,u);
}
class hknpPhysicsSystemData : public hkReferencedObject {
public:
  hknpPhysicsSystemData() throw();

  hkArray<hknpMaterial> m_materials;
  hkArray<hknpMotionProperties> m_motionProperties;
  hkArray<hknpMotionCinfo> m_motionCinfos;
  hkArray<hknpBodyCinfo> m_bodyCinfos;
  hkArray<char> m_constraintCinfos;
  hkArray<hkRefPtr<const hkReferencedObject>> m_referencedObjects;
  const char *m_name;
};


extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char*, unsigned*) throw();
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool) throw();
class bhkWorld;
class bhkPhysicsSystem {
public:
  virtual ~bhkPhysicsSystem();
  virtual void DeleteThis();
  long m_uiRefCount;
  void *spSystemData, *spSystemInstance;
  bool ActivateOnAdd;
  void* operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), size, 0, false);
  }
  bhkPhysicsSystem(hknpPhysicsSystemData&) throw();
  bool CreateInstance(bhkWorld&, const hkTransformf&) throw();
};
class bhkCharacterControllerCinfo {
public:
  char objectInfo[16];
  unsigned iColFilter;
  bhkWorld* pWorld;
  char shapeInfo[0x78];
  bool bImmobile;
};
class bhkCharRigidBodyControllerCinfo : public bhkCharacterControllerCinfo {
public:
  char controllerSettings[0xd0-sizeof(bhkCharacterControllerCinfo)];
  hkVector4f position, orientation;
  float mass, dynamicFriction, staticFriction, weldingTolerance;
};
class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  char collisionObject[0x18];
  bhkPhysicsSystem* spSystem;
  unsigned uiSystemBodyIdx;
  hknpShape* GetShape() const throw();
};
class bhkCharRigidBodyController : public bhkCharacterController {
  virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&) throw();
};
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;

// src: PC_PDB_2019 0x141dca960
void bhkCharRigidBodyController::InitPhysicsSystemImpl(const bhkCharacterControllerCinfo& arInfo) throw() {
  const bhkCharRigidBodyControllerCinfo& info = static_cast<const bhkCharRigidBodyControllerCinfo&>(arInfo);
  hknpPhysicsSystemData* pdata = new hknpPhysicsSystemData();
  hknpBodyCinfo& bodyCinfo = pdata->m_bodyCinfos.expandOne();
  bodyCinfo.m_shape = GetShape();
  bodyCinfo.m_materialId = hknpMaterialId(pdata->m_materials.getSize());
  bodyCinfo.m_collisionFilterInfo = info.iColFilter;
  bodyCinfo.m_flags.orWith(CHARACTER_BODY_FLAG);
  bodyCinfo.m_reservedBodyId = 0x7fffffff;
  bodyCinfo.m_qualityId = hknpBodyQualityId(16);
  bodyCinfo.m_position = info.position;
  bodyCinfo.m_orientation = info.orientation;
  bodyCinfo.m_motionId = hknpMotionId(pdata->m_motionCinfos.getSize());
  hknpMaterial& material = pdata->m_materials.expandOne();
  material.m_dynamicFriction.set<true>(info.dynamicFriction);
  material.m_staticFriction.set<true>(info.staticFriction);
  material.m_frictionCombinePolicy = 1;
  material.m_restitution.set<true>(0.0f);
  material.m_weldingTolerance.set<true>(info.weldingTolerance);
  material.m_massChangerCategory = 2;
  material.m_massChangerHeavyObjectFactor.setOne();
  hknpMotionCinfo& motionCinfo = pdata->m_motionCinfos.expandOne();
  motionCinfo.initializeWithMass(&bodyCinfo, 1, info.mass);
  motionCinfo.m_inverseInertiaLocal.setZero();
  motionCinfo.m_motionPropertiesId = hknpMotionPropertiesId(0xffff);
  if (info.bImmobile) {
    motionCinfo.m_motionPropertiesId = hknpMotionPropertiesId(0);
    hknpMotionProperties& motionProperties = pdata->m_motionProperties.expandOne();
    motionProperties.setPreset(0, 9.81f, 1.0f);
    motionProperties.m_flags = 0;
  }
  pdata->m_referencedObjects.pushBack(bodyCinfo.m_shape);
  bhkPhysicsSystem* system = new bhkPhysicsSystem(*pdata);
  bhkPhysicsSystem* previous = spSystem;
  if (previous != system) {
    if (system) _InterlockedIncrement(&system->m_uiRefCount);
    spSystem = system;
    if (previous && !_InterlockedDecrement(&previous->m_uiRefCount)) previous->DeleteThis();
  }
  spSystem->ActivateOnAdd = true;
  pdata->removeReference();
  uiSystemBodyIdx = 0;
  if (info.pWorld) spSystem->CreateInstance(*info.pWorld, g_vectorfConstants_29_m128_f32_0);
}
}   // namespace ns_bhkCharRigidBodyController_InitPhysicsSystemImpl
