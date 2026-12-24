// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/raycast/hknpVehicleRayCastWheelCollide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <emmintrin.h>
#include "havok_base.h"

// @f4 0x141f9d2e0
namespace ns_hknpVehicleRayCastWheelCollide_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

void* hknpVehicleRayCastWheelCollide_dtor(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_dtor

// @f4 0x141f9d300
namespace ns_hknpVehicleRayCastWheelCollide_init {
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_init() {
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_init

// @f4 0x141f9d310
namespace ns_hknpVehicleRayCastWheelCollide_updateBeforeCollisionDetection {
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_updateBeforeCollisionDetection() {
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_updateBeforeCollisionDetection

// @f4 0x141f9d320
namespace ns_hknpVehicleRayCastWheelCollide_addToWorld {
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_addToWorld() {
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_addToWorld

// @f4 0x141f9d330
namespace ns_hknpVehicleRayCastWheelCollide_removeFromWorld {
// Empty stub: returns immediately without touching any state.
void hknpVehicleRayCastWheelCollide_removeFromWorld() {
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_removeFromWorld

// @f4 0x141f9d340
namespace ns_hknpVehicleRayCastWheelCollide_setCollisionFilterInfo {
// src: PC_PDB_2019 0x141f9d340
class hknpVehicleRayCastWheelCollide {
public:
    virtual void setCollisionFilterInfo(unsigned int);
};

void hknpVehicleRayCastWheelCollide::setCollisionFilterInfo(unsigned int value)
{
    *reinterpret_cast<unsigned int*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x14) = value;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_setCollisionFilterInfo

// @f4 0x141f9d500
namespace ns_hknpVehicleRayCastWheelCollide_calcWheelsAABB {
class hkVector4f {
public:
    void setMin(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_min_ps(a.m_quad, b.m_quad); }
    void setMax(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_max_ps(a.m_quad, b.m_quad); }
    __m128 m_quad;
};
class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};
struct hknpVehicleData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    signed char m_numWheels;   // 20
};
struct hknpVehicleWheelInfo {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    hkVector4f m_hardPointWs;     // 30
    hkVector4f m_rayEndPointWs;   // 40
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
};
class hknpVehicleInstance {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    hknpVehicleData* m_data;      // 28
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    hknpVehicleWheelInfo* m_wheelsInfo;   // 80 (hkArray data)
};
class hknpVehicleRayCastWheelCollide {
public:
    virtual void calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const;
};

// src: PC_PDB_2019 0x141f9d500
void hknpVehicleRayCastWheelCollide::calcWheelsAABB(const hknpVehicleInstance* vehicle, hkAabb& aabbOut) const {
    aabbOut.m_min.setMin(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    aabbOut.m_max.setMax(vehicle->m_wheelsInfo[0].m_hardPointWs, vehicle->m_wheelsInfo[0].m_rayEndPointWs);
    for (int i = 1; i < vehicle->m_data->m_numWheels; i++) {
        const hknpVehicleWheelInfo& wi = vehicle->m_wheelsInfo[i];
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_rayEndPointWs);
        aabbOut.m_min.setMin(aabbOut.m_min, wi.m_hardPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_rayEndPointWs);
        aabbOut.m_max.setMax(aabbOut.m_max, wi.m_hardPointWs);
    }
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_calcWheelsAABB

// @f4 0x141f9d710
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputFromCastResult {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2

struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  const void *m_shape;
  hkUint16 m_aabb[8];
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  hkUint16 m_materialId;
  unsigned char m_qualityAndMotionProperties[22];
  hkUlong m_userData;
};
struct hknpMotion {
  void getPointVelocity(const hkVector4f &, hkVector4f &) const;
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkUint16 m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  unsigned m_solverId;
  hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
  hkUint16 m_maxLinearAccelerationDistancePerStep,
      m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
      m_previousStepAngularVelocity;
};
struct hknpMaterial {
  char m_nameAndFlags[16];
  unsigned char m_triggerType, m_triggerManifoldTolerance;
  hkHalf m_dynamicFriction;
  char m_contactProperties[60];
};
struct hknpMaterialLibrary {
  char m_signals[40];
  hkArray<hknpMaterial> m_entries;
};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
  void *m_world;
  void *m_motionManager;
  hkArray<hknpBody> m_bodies;
  char m_state[168];
  const hknpBody &getBody(hknpBodyId id) const {
    return m_bodies[int(id.value())];
  }
};
struct hknpMotionManager {
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  const hknpMotion &getMotion(hknpMotionId id) const {
    return m_motions[int(id.value())];
  }
};
struct hknpWorld {
  char m_referenceObject[16];
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char m_simulationState[1240];
  hknpMaterialLibrary *m_materialLibrary;
  char m_worldSettings[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  __forceinline const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.getBody(id);
    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.getMotion(id);
    return motion;
  }
  __forceinline const hknpMotion &getBodyMotion(hknpBodyId id) const {
    return getMotion(getBody(id).m_motionId);
  }
  __forceinline const hknpMaterialLibrary &getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMaterialLibrary &props = *m_materialLibrary;
    return props;
  }
};

struct hknpVehicleData : hkReferencedObject {
  struct WheelComponentParams {
    float m_radius, m_mass, m_width, m_friction, m_viscosityFriction,
        m_maxFriction;
    float m_slipAngle, m_forceFeedbackMultiplier, m_maxContactBodyAcceleration;
    char m_axle;
  };
  hkVector4f m_gravity;
  char m_numWheels;
  hkRotationf m_chassisOrientation;
  float m_torqueRollFactor, m_torquePitchFactor, m_torqueYawFactor,
      m_extraTorqueFactor;
  float m_maxVelocityForPositionalFriction, m_chassisUnitInertiaYaw,
      m_chassisUnitInertiaRoll;
  float m_chassisUnitInertiaPitch, m_frictionEqualizer,
      m_normalClippingAngleCos, m_maxFrictionSolverMassRatio;
  hkArray<WheelComponentParams> m_wheelParams;
  hkArray<signed char> m_numWheelsPerAxle;
};
struct hkContactPoint {
  hkVector4f m_position, m_separatingNormal;
};

struct hknpVehicleSuspension : hkReferencedObject {
  struct SuspensionWheelParameters {
    hkVector4f m_hardpointChassisSpace, m_directionChassisSpace;
    float m_length;
  };
  hkArray<SuspensionWheelParameters> m_wheelParams;
};
class hknpAction : public hkReferencedObject {
  hkUlong m_userData;
};
class hknpUnaryAction : public hknpAction {
public:
  hknpBodyId m_bodyId;
};
class hknpVehicleInstance : public hknpUnaryAction {
public:
  struct WheelInfo {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    unsigned m_contactBodyId, m_contactShapeKey;
    hkVector4f m_hardPointWs, m_rayEndPointWs;
    float m_currentSuspensionLength;
    hkVector4f m_suspensionDirectionWs, m_spinAxisChassisSpace, m_spinAxisWs;
    hkQuaternionf m_steeringOrientationChassisSpace;
    float m_spinVelocity, m_noSlipIdealSpinVelocity, m_spinAngle,
        m_skidEnergyDensity;
    float m_sideForce, m_forwardSlipVelocity, m_sideSlipVelocity;
  };

  hknpWorld *m_world;
  hknpVehicleData *m_data;
  void *m_driverInput, *m_steering, *m_engine, *m_transmission, *m_brake;
  hknpVehicleSuspension *m_suspension;
  void *m_aerodynamics, *m_wheelCollide, *m_tyreMarks, *m_velocityDamper;
  hkArray<WheelInfo> m_wheelsInfo;
};

struct hknpCollisionResult {
  struct BodyInfo {
    hknpBodyId m_bodyId;
    unsigned short m_shapeMaterialId;
    unsigned m_shapeKey, m_shapeCollisionFilterInfo;
    hkUlong m_shapeUserData;
  };
  hkVector4f m_position, m_normal;
  float m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
};
class hknpVehicleWheelCollide : public hkReferencedObject {
public:
  struct CollisionDetectionWheelOutput {
    hkContactPoint m_contactPoint;
    float m_contactFriction;
    hknpBodyId m_contactBodyId;
    unsigned m_contactShapeKey;
    float m_currentSuspensionLength, m_suspensionClosingSpeed,
        m_suspensionScalingFactor;
  };
};
class hknpClosestHitCollector : public hkBaseObject {
public:
  virtual void reset();
  virtual void addHit(const hknpCollisionResult &);
  virtual bool hasHit() const;
  virtual int getNumHits() const;
  virtual const hknpCollisionResult *getHits() const;
};
class hknpVehicleRayCastWheelCollide : public hknpVehicleWheelCollide {
public:
  virtual void getCollisionOutputFromCastResult(
      const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
      const hknpClosestHitCollector &rayCastOutput,
      CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const;
};

// src: PC_PDB_2019 0x141f9d710
void hknpVehicleRayCastWheelCollide::getCollisionOutputFromCastResult(
    const hknpVehicleInstance *vehicle, unsigned char wheelInfoNum,
    const hknpClosestHitCollector &rayCastOutput,
    CollisionDetectionWheelOutput &cdInfo, hknpWorld *world) const {

  const hknpVehicleInstance::WheelInfo &wheel =
      vehicle->m_wheelsInfo[wheelInfoNum];
  float length = vehicle->m_suspension->m_wheelParams[wheelInfoNum].m_length;
  cdInfo.m_contactPoint.m_separatingNormal.setXYZ(
      rayCastOutput.getHits()->m_normal);
  const unsigned &shapeKey = rayCastOutput.getHits()->m_hitBodyInfo.m_shapeKey;
  cdInfo.m_contactShapeKey = shapeKey;
  cdInfo.m_contactBodyId = rayCastOutput.getHits()->m_hitBodyInfo.m_bodyId;

  float radius = vehicle->m_data->m_wheelParams[wheelInfoNum].m_radius;
  float hitDistance = rayCastOutput.getHits()->m_fraction * (radius + length);
  cdInfo.m_currentSuspensionLength = hitDistance - radius;
  cdInfo.m_contactPoint.m_position.setAddMul(
      wheel.m_hardPointWs, wheel.m_suspensionDirectionWs,
      hkSimdFloat32::fromFloat(hitDistance));
  cdInfo.m_contactPoint.m_separatingNormal(3) =
      cdInfo.m_currentSuspensionLength;

  const hknpBody &groundBody = world->getBody(cdInfo.m_contactBodyId);
  const hknpMaterial &material =
      world->getMaterialLibrary().m_entries[groundBody.m_materialId];
  cdInfo.m_contactFriction = material.m_dynamicFriction.getReal();

  hkSimdFloat32 cosAngle = wheel.m_suspensionDirectionWs.dot<3>(
      cdInfo.m_contactPoint.m_separatingNormal);
  if (cosAngle <
      -hkSimdFloat32::fromFloat(vehicle->m_data->m_normalClippingAngleCos)) {
    hkVector4f chassis_velocity_at_contactPoint, groundVelocityAtContactPoint;
    const hknpBody &chassis = vehicle->m_world->getBody(vehicle->m_bodyId);
    vehicle->m_world->getMotion(chassis.m_motionId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          chassis_velocity_at_contactPoint);
    world->getBodyMotion(cdInfo.m_contactBodyId)
        .getPointVelocity(cdInfo.m_contactPoint.m_position,
                          groundVelocityAtContactPoint);
    hkVector4f relativeVelocity;
    relativeVelocity.setSub(chassis_velocity_at_contactPoint,
                            groundVelocityAtContactPoint);
    hkSimdFloat32 projected =
        relativeVelocity.dot<3>(cdInfo.m_contactPoint.m_separatingNormal);
    hkSimdFloat32 inverse = -cosAngle.reciprocal();

    cdInfo.m_suspensionClosingSpeed = (projected * inverse).getReal();
    cdInfo.m_suspensionScalingFactor = inverse.getReal();
  } else {
    cdInfo.m_suspensionClosingSpeed = 0.0f;
    cdInfo.m_suspensionScalingFactor =
        1.0f / vehicle->m_data->m_normalClippingAngleCos;
  }
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputFromCastResult
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f9da10
namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputWithoutHit {
struct FloatEntry
{
    uint8_t unk00[0x20];
    float unk20;
    uint8_t unk24[0x0c];
};

struct TableHolder
{
    uint8_t unk00[0x10];
    FloatEntry* unk10;
};

struct BoneRecord
{
    uint8_t unk00[0x40];
    __m128 unk40;
    uint8_t unk50[0x10];
    __m128 unk60;
    uint8_t unk70[0x50];
};

struct Input
{
    uint8_t unk00[0x58];
    TableHolder* unk58;
    uint8_t unk60[0x20];
    BoneRecord* unk80;
};

struct Output
{
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    float unk2c;
    uint32_t unk30;
    float unk34;
};

void hknpVehicleRayCastWheelCollide_getCollisionOutputWithoutHit(void* unused, Input* input, uint8_t index, Output* out)
{
    float value = input->unk58->unk10[index].unk20;
    BoneRecord* bone = &input->unk80[index];

    out->unk24 = 0x7fffffff;
    out->unk2c = value;
    out->unk30 = 0;
    out->unk00 = bone->unk40;

    __m128 zero = _mm_setzero_ps();
    __m128i bits = _mm_insert_epi16(_mm_castps_si128(zero), 0x8000, 1);
    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(bits, 0));
    __m128 negated = _mm_xor_ps(signMask, bone->unk60);
    __m128 swapped = _mm_unpackhi_ps(negated, (&out->unk10)[0]);
    out->unk10 = _mm_shuffle_ps(negated, swapped, 0xC4);

    out->unk20 = 0;
    out->unk34 = 1.0f;
    out->unk10.m128_f32[3] = value;
}
}   // namespace ns_hknpVehicleRayCastWheelCollide_getCollisionOutputWithoutHit

// @f4 0x141f9daa0
namespace ns_getMotion_hknpVehicleRayCastWheelCollide {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// scoped read access on the world's thread-safety check (stand-in name)
struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 hknpBodyId
struct hknpBodyId { int m_serialAndIndex; };
// src: PC_PDB_2019 hknpMotionId
struct hknpMotionId { int m_value; };

struct hknpBody
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    hknpMotionId m_motionId;    // 0x68
    uint32_t unk06C;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
};

struct hknpMotion
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_bodies[id.m_serialAndIndex];
    }

    const hknpMotion& getMotion(hknpMotionId id) const
    {
        ReadAccessGuard guard(const_cast<hknpThreadSafetyCheck&>(m_threadSafetyCheck));
        return m_motions[id.m_value];
    }

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    hknpBody* m_bodies;                         // 0x20 (m_bodyManager.m_bodies)
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    hknpMotion* m_motions;                      // 0xe0 (m_motionManager.m_motions)
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 0x141f9daa0
const hknpMotion* _getMotion(const hknpWorld* world, hknpBodyId bodyId)
{
    const hknpBody& body = world->getBody(bodyId);
    return &world->getMotion(body.m_motionId);
}
}   // namespace ns_getMotion_hknpVehicleRayCastWheelCollide
