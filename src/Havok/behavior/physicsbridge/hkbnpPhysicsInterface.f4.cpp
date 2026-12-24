// Functions of Havok/behavior/physicsbridge/hkbnpPhysicsInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418d5830
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbnpPhysicsInterface_getNearbyRigidBodies {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
};

class hknpCollisionFilter;
struct hknpQueryFilterData {
  hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
  hknpQueryFilterData()
      : m_materialId(
            hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()),
        m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  hkUint8 m_levelOfDetail;
  hknpCollisionQuery() {
    m_filter = 0;
    m_levelOfDetail = 0;
  }
};
struct hknpCollisionResult {
  struct BodyInfo {
    hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
  };
  hkVector4f m_position;
  hkVector4f m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo;
  BodyInfo m_hitBodyInfo;
  unsigned m_queryType;
  hkPadSpu<unsigned> m_hitResult;
  hknpCollisionResult() { reset(); }
  void reset() {
    m_queryType = 0;
    m_position.setZero();
    m_normal = m_position;
    m_hitResult = 0;
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
    m_queryBodyInfo.m_shapeKey = ~0u;
    m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
    m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_queryBodyInfo.m_shapeUserData = 0;
    m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
    m_hitBodyInfo.m_shapeKey = ~0u;
    m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
    m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
    m_hitBodyInfo.m_shapeUserData = 0;
  }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
  hknpCollisionQueryCollector() : m_hints(0) {}
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
  hkInplaceArray<hknpCollisionResult, 10> m_hits;

  ~hknpAllHitsCollector() { reset(); }
  void reset() {
    m_hits.clear();
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
  }
};
class hknpSphereShape : public hkReferencedObject {
public:
  static hknpSphereShape *createSphereShape(const hkVector4f &, float);
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
  hknpSphereShape *m_shape;
  float m_maxDistance;
  void *m_body;
  hknpClosestPointsQuery() : m_shape(0), m_maxDistance(0), m_body(0) {}
};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct ReadAccess {
  hknpThreadSafetyCheck &check;
  ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
  ~ReadAccess() { check.releaseReadAccess(); }
};
struct hknpModifierManager {
  char m_modifiers[1512];
  hknpCollisionFilter *m_collisionFilter;
};
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBody {
  char transformAndFlags[96];
  hknpBodyId m_id;
  char motionState[12];
  unsigned short m_materialId;
  char m_properties[30];
};
struct hknpMaterial {
  char m_flags[16];
  unsigned char m_triggerType;
  char m_properties[63];
};
struct hknpMaterialLibrary {
  char m_header[40];
  hknpMaterial *m_entries;
};
class hknpWorld {
public:
  char m_header[32];
  hknpBody *m_bodies;
  char m_managers[296];
  hknpModifierManager *m_modifierManager;
  char m_simulation[1136];
  hknpMaterialLibrary *m_materialLibrary;
  char m_threadState[192];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpCollisionFilter *getCollisionFilter() const {
    ReadAccess lock(m_threadSafetyCheck);
    hknpCollisionFilter *filter = m_modifierManager->m_collisionFilter;
    return filter;
  }
  const hknpBody &getBody(const hknpBodyId bodyId) const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[(int)bodyId.m_value];
    return body;
  }
  const hknpMaterialLibrary &getMaterialLibrary() const {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMaterialLibrary *lib = m_materialLibrary;
    return *lib;
  }
  void getClosestPoints(const hknpClosestPointsQuery &, const hkTransformf &,
                        hknpCollisionQueryCollector *) const;
};
class hkbSpatialQueryInterface {
public:
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const = 0;
};
template <class Id> struct hkbnpRefCountedId : hkReferencedObject {
  Id m_id;
};
class hkbnpPhysicsInterface : public hkReferencedObject,
                              public hkbSpatialQueryInterface {
public:
  hkRefPtr<hknpWorld> m_world;
  hkbnpRefCountedId<hknpBodyId> *createHandle(hknpBodyId) const;
  virtual void getNearbyRigidBodies(const hkVector4f &, float, unsigned,
                                    hkArray<hkReferencedObject *> &) const;
};
// src: PC_PDB_2019 0x1418d5830
void hkbnpPhysicsInterface::getNearbyRigidBodies(
    const hkVector4f &sensorPosWS, float maxDistance,
    unsigned collisionFilterInfo, hkArray<hkReferencedObject *> &rbsOut) const {
  rbsOut.clear();
  if (!m_world.val())
    return;
  hkMonitorStream::getInstance().timer("Ttget nearby bodies");
  hknpAllHitsCollector collector;
  collector.reset();
  hkTransformf sphereTransform;
  hknpClosestPointsQuery query;
  sphereTransform.setIdentity();
  sphereTransform.setTranslation(sensorPosWS);
  query.m_shape =
      hknpSphereShape::createSphereShape(hkVector4f::getZero(), 0.001f);
  query.m_filter = m_world->getCollisionFilter();
  query.m_filterData.m_collisionFilterInfo = collisionFilterInfo;
  query.m_maxDistance = maxDistance - 0.001f;
  m_world->getClosestPoints(query, sphereTransform, &collector);
  delete query.m_shape;
  const int count = collector.m_hits.getSize();
  const hknpCollisionResult *hits = collector.m_hits.begin();
  for (int i = 0; i < count; ++i) {
    const hknpCollisionResult &hit = hits[i];
    hknpBodyId bodyId = {hit.m_hitBodyInfo.m_bodyId.value()};
    const hknpBody &body = m_world->getBody(bodyId);
    if (!m_world->getMaterialLibrary()
             .m_entries[body.m_materialId]
             .m_triggerType)
      rbsOut.pushBack(createHandle(body.m_id));
  }
  hkMonitorStream::getInstance().timer(string_92);
}
}   // namespace ns_hkbnpPhysicsInterface_getNearbyRigidBodies
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d5bb0
namespace ns_hkbnpPhysicsInterface_isRigidBodyInWorld {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned int m_solverId;
    hkHalf m_linearVelocityCage[3];
    hkHalf m_integrationFactor;
    unsigned short m_motionPropertiesId;
    hkHalf m_maxLinearAccelerationDistancePerStep;
    hkHalf m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex;
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hknpSolverInfo
{
    float m_tau;
    float m_frictionTau;
    hkSimdFloat32 m_damping;
    hkSimdFloat32 m_deltaTime;
    hkSimdFloat32 m_invDeltaTime;
    hkSimdFloat32 m_subStepDeltaTime;
    hkSimdFloat32 m_subStepInvDeltaTime;
    hkSimdFloat32 m_distanceToLinearTim;
    hkSimdFloat32 m_linearTimToDistance;
    hkSimdFloat32 m_collisionTolerance;
    hkSimdFloat32 m_unitScale;
    hkSimdFloat32 m_collisionAccuracy;
    float m_maxApproachSpeedForHighQualitySolver;
    int m_numSteps;
    float m_invNumSteps;
    int m_numMicroSteps;
    float m_invNumMicroSteps;
    float m_nominalGravityLength;
    float m_expectedDeltaTime;
    unsigned int m_stepSolveCount;
    hkVector4f m_globalAccelerationPerSubStep;
    hkVector4f m_globalAccelerationPerStep;
    hkVector4f m_integrateVelocityFactor;
    hkVector4f m_invIntegrateVelocityFactor;
    hkSimdFloat32 m_rhsFactor;
    hkSimdFloat32 m_frictionRhsFactor;
    float m_dampDivTau;
    float m_tauDivDamp;
    float m_dampDivFrictionTau;
    float m_frictionTauDivDamp;
};

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return isBodyValid(bodyId) && (m_bodyManager.m_bodies[bodyId.value()].m_broadPhaseId + 1) != 0;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};


namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}

class hkaRaycastInterface { public: virtual ~hkaRaycastInterface(); };
class hkbSpatialQueryInterface : public hkaRaycastInterface {};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

template <class ID>
struct hkbnpRefCountedId : public hkReferencedObject { ID m_id; };


class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d5bb0
hkBool hkbnpPhysicsInterface::isRigidBodyInWorld(hkReferencedObject* handle) const
{
    hknpWorld* world = m_world;
    hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world && bodyId.isValid() && world->isBodyAdded(bodyId))
        return true;
    return false;
}
}   // namespace ns_hkbnpPhysicsInterface_isRigidBodyInWorld

// @f4 0x1418d7060
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkbnpPhysicsInterface_getRigidBodyPropertyImpl {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpBody {
  char transform[64];
  unsigned m_flags;
  char bodyState[36];
  hknpMotionId m_motionId;
  char motionState[36];
};
struct hknpMotion {
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  char solverState[23];
  unsigned char m_spaceSplitterWeight;
  hkVector4f m_velocities[4];
};
struct hkSimplePropertyValue {
  hkUint64 m_data;
  hkSimplePropertyValue() {}
  hkSimplePropertyValue(hkUint64 value) : m_data(value) {}
  void setReal(float value) {
    m_data = *reinterpret_cast<const unsigned *>(&value);
  }
};
class hknpBodyManager {
public:
  struct PropertyBuffer {
    int m_bufferSize, m_propertySize;
    unsigned *bits;
    char occupancyState[8];
    unsigned m_numBits;
    hkUint64 *m_properties;
  };
};
extern void *hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(void *, unsigned short, void *);
struct ReadAccess {
  hknpThreadSafetyCheck &owner;
  ReadAccess(hknpThreadSafetyCheck &c) : owner(c) { owner.acquireReadAccess(); }
  ~ReadAccess() { owner.releaseReadAccess(); }
};
class hknpWorld {
public:
  char worldHeader[32];
  hkArray<hknpBody> m_bodies;
  char bodyManager[40];
  char m_propertyMap[136];
  hkArray<hknpMotion> m_motions;
  char motionAllocation[20];
  unsigned m_peakMotionIndex;
  char simulationState[1416];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline hkBool32 valid(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    hkBool32 result = id.value() < unsigned(m_bodies.getCapacity()) &&
                      (m_bodies[int(id.value())].m_flags & 3) != 0;

    return result;
  }
  __forceinline const hknpBody &getBody(hknpBodyId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpBody &body = m_bodies[int(id.value())];

    return body;
  }
  __forceinline const hknpMotion &getMotion(hknpMotionId id) {
    ReadAccess lock(m_threadSafetyCheck);
    const hknpMotion &motion = m_motions[int(id.value())];

    return motion;
  }
  template <class T>
  __forceinline const T *getProperty(hknpBodyId id, unsigned short key) {
    ReadAccess lock(m_threadSafetyCheck);
    hknpBodyManager::PropertyBuffer *p =
        static_cast<hknpBodyManager::PropertyBuffer *>(
            hkMapBase_getWithDefault_u_short_hknpBodyManager_PropertyBuffer(m_propertyMap, key, 0));
    const T *result;
    if (p && p->m_numBits > id.value() &&
        ((p->bits[int(id.value()) >> 5] >> (id.value() & 31)) & 1))
      result = reinterpret_cast<const T *>(p->m_properties) + id.value();
    else
      result = 0;

    return result;
  }
};
template <class Id> class hkbnpRefCountedId : public hkReferencedObject {
public:
  Id m_id;
};
class hkbnpPhysicsInterface : public hkReferencedObject {
  void *m_spatialQueries;
  hknpWorld *m_world;

protected:
  virtual hkSimplePropertyValue getRigidBodyPropertyImpl(hkReferencedObject *,
                                                         unsigned short) const;
};
// src: PC_PDB_2019 0x1418d7060
hkSimplePropertyValue
hkbnpPhysicsInterface::getRigidBodyPropertyImpl(hkReferencedObject *handle,
                                                unsigned short key) const {
  if (!m_world)
    return hkSimplePropertyValue(0);
  hknpBodyId id = static_cast<hkbnpRefCountedId<hknpBodyId> *>(handle)->m_id;
  if (id.value() == 0x7fffffff || !m_world->valid(id))
    return hkSimplePropertyValue(0);
  if (key == 0x1403) {
    hknpMotionId motionId = m_world->getBody(id).m_motionId;
    if (motionId.value() <= m_world->m_peakMotionIndex &&
        m_world->m_motions[int(motionId.value())].m_spaceSplitterWeight) {
      hkVector4f inertia;
      inertia.load<4>(m_world->getMotion(motionId).m_inverseInertia);
      hkSimdFloat32 mass;
      mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(
          inertia.getComponent<3>());
      hkSimplePropertyValue result;
      result.setReal(mass.getReal());
      return result;
    }
  } else if (key == 0x1404) {
    const hkUint64 *value = m_world->getProperty<hkUint64>(id, key);
    return hkSimplePropertyValue(value ? *value : 0);
  }
  const hkSimplePropertyValue *value =
      m_world->getProperty<hkSimplePropertyValue>(id, key);
  return (!value ? hkSimplePropertyValue(0)
                 : hkSimplePropertyValue(value->m_data));
}
}   // namespace ns_hkbnpPhysicsInterface_getRigidBodyPropertyImpl
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1418d7300
namespace ns_hkbnpPhysicsInterface_setRigidBodyPropertyImpl {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hknpWriteAccessScope {
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_check;
};

struct hkSimplePropertyValue {
    hkUint64 m_data;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    template <typename T>
    void setProperty(hknpBodyId bodyId, hkUint16 key, const T& value);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    template <typename T>
    __forceinline void setBodyProperty(hknpBodyId bodyId, hkUint16 key, const T& value)
    {
        hknpWriteAccessScope scope(&m_threadSafetyCheck);
        m_bodyManager.setProperty<T>(bodyId, key, value);
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d7300
void hkbnpPhysicsInterface::setRigidBodyPropertyImpl(hkReferencedObject* handle, hkUint16 key, hkSimplePropertyValue value) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyProperty(bodyId, key, value);
    }
}
}   // namespace ns_hkbnpPhysicsInterface_setRigidBodyPropertyImpl

// @f4 0x1418d73d0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkbnpPhysicsInterface_createConstraintImpl {
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant> hknpConstraintId;
template<class Id> struct hkbnpRefCountedId : hkReferencedObject { Id m_id; };
class hkLocalFrame {
public:
    void getTransformToRoot(hkTransformf&) const;
    void getPositionInRoot(hkVector4f&) const;
};
struct hkbConstraintSetup {
    enum Type { BALL_AND_SOCKET, RAGDOLL };
    hkEnum<Type, hkInt8> m_type;
};
struct hkbConstraintInstanceSetup {
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* m_rigidBodyB;
    const hkLocalFrame* m_frame;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    char m_shapeProperties[40];
    unsigned m_addedToWorldFlags;
    char m_motionProperties[32];
};
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& check;
    ReadAccess(hknpThreadSafetyCheck& check) : check(check) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    hknpBodyId m_bodyA, m_bodyB;
    unsigned char m_flags;
    hknpConstraintCinfo() : m_flags(0) {}
};
class hknpWorld {
public:
    char m_header[32];
    hkArray<hknpBody> m_bodies;
    char m_simulationState[0x690-0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 valid = id.isValid() && id.m_value < unsigned(m_bodies.getCapacity()) &&
                     (m_bodies[int(id.m_value)].m_flags & 3);
        return valid;
    }
    __forceinline hkBool32 isBodyAdded(hknpBodyId id) {
        ReadAccess lock(m_threadSafetyCheck);
        hkBool32 added = isBodyValid(id) && m_bodies[int(id.m_value)].m_addedToWorldFlags + 1u;
        return added;
    }
    hknpConstraintId createConstraint(const hknpConstraintCinfo&);
};
class hkpRagdollConstraintData : public hkReferencedObject {
public:
    hkpRagdollConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&);
    char m_localAtoms[0x138-16];
    float m_twistMin, m_twistMax;
    char m_coneAtom[0x15c-0x140];
    float m_coneMax;
    char m_planeAtom[0x178-0x160];
    float m_planeMin, m_planeMax;
    char m_ballSocketAtom[0x20];
};
class hkpBallAndSocketConstraintData : public hkReferencedObject {
public:
    hkpBallAndSocketConstraintData();
    void setInBodySpace(const hkVector4f&, const hkVector4f&);
    char m_atoms[0x60];
};
class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    void* m_spatialInterface;
    hknpWorld* m_world;
    hkbnpRefCountedId<hknpConstraintId>* createHandle(hknpConstraintId) const;
protected:
    virtual hkReferencedObject* createConstraintImpl(const hkbConstraintSetup&, const hkbConstraintInstanceSetup&);
};
extern int hkError_messageWarning(int, const char*, const char*, int);
extern void hkReferencedObject_removeReference(const hkReferencedObject*);
extern const hkVector4f xmm_0000000000000000000000003f800000;
extern const hkVector4f xmm_000000003f8000000000000000000000;

// src: PC_PDB_2019 0x1418d73d0
hkReferencedObject* hkbnpPhysicsInterface::createConstraintImpl(const hkbConstraintSetup& setup, const hkbConstraintInstanceSetup& instanceSetup) {
    hkbnpRefCountedId<hknpBodyId>* bodyA = instanceSetup.m_rigidBodyA;
    hkbnpRefCountedId<hknpBodyId>* bodyB = instanceSetup.m_rigidBodyB;
    if (!m_world || !bodyA->m_id.isValid() || !bodyB->m_id.isValid() ||
        !m_world->isBodyAdded(bodyA->m_id) || !m_world->isBodyAdded(bodyB->m_id)) {
        char buffer[512];
        hkErrStream message(buffer, sizeof(buffer));
        message << "Stored rigid body is no longer valid.";
        hkError_messageWarning(0x22440081, buffer, "hkbnpPhysicsInterface.cpp", 1296);
        return 0;
    }
    hkReferencedObject* data;
    switch (setup.m_type) {
    case hkbConstraintSetup::RAGDOLL: {
        hkTransformf a, b;
        if (!instanceSetup.m_frame) a.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(a);
        if (!instanceSetup.m_frame) b.setIdentity();
        else instanceSetup.m_frame->getTransformToRoot(b);
        hkVector4f twist = xmm_0000000000000000000000003f800000, plane = xmm_000000003f8000000000000000000000;
        hkVector4f twistA, twistB, planeA, planeB;
        twistA.setRotatedDir(a.getRotation(), twist);
        twistB.setRotatedDir(b.getRotation(), twist);
        planeA.setRotatedDir(a.getRotation(), plane);
        planeB.setRotatedDir(b.getRotation(), plane);
        hkVector4f pivotA = a.getTranslation(), pivotB = b.getTranslation();
        hkpRagdollConstraintData* ragdoll = new hkpRagdollConstraintData;
        ragdoll->setInBodySpace(pivotA, pivotB, planeA, planeB, twistA, twistB);
        ragdoll->m_twistMin = ragdoll->m_twistMax = 0;
        ragdoll->m_planeMin = ragdoll->m_planeMax = 0;
        ragdoll->m_coneMax = 0;
        data = ragdoll;
        break;
    }
    case hkbConstraintSetup::BALL_AND_SOCKET: {
        hkVector4f pivotA, pivotB;
        if (!instanceSetup.m_frame) pivotA.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotA);
        if (!instanceSetup.m_frame) pivotB.setZero();
        else instanceSetup.m_frame->getPositionInRoot(pivotB);
        hkpBallAndSocketConstraintData* ball = new hkpBallAndSocketConstraintData;
        ball->setInBodySpace(pivotA, pivotB);
        data = ball;
        break;
    }
    default:
        return 0;
    }
    hknpConstraintCinfo info;
    info.m_constraintData = data;
    info.m_bodyA = bodyA->m_id;
    info.m_bodyB = bodyB->m_id;
    hknpConstraintId constraint = m_world->createConstraint(info);
    hkReferencedObject_removeReference(data);
    return createHandle(constraint);
}
}   // namespace ns_hkbnpPhysicsInterface_createConstraintImpl
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d7bb0
namespace ns_hkbnpPhysicsInterface_init {
class hkTaskQueue : public hkReferencedObject {};
class hkThreadPool : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class hkFixedBlockStreamAllocator : public hkBlockStreamAllocator {
  char m_blockStorage[96];

public:
  hkFixedBlockStreamAllocator(int);
};
class hkCriticalSection {
  void *m_section[5];

public:
  hkCriticalSection(int);
  void *operator new(hk_size_t n) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(n));
  }
  void operator delete(void *p, hk_size_t n) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(n));
  }
};
class hknpWorld;
struct hknpBodyId {
  unsigned m_value;
};
struct hknpBodyCinfo;
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
template <class A, class B> struct hkSignal2 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
template <class A, class B, class D> struct hkSignal3 {
  struct Slot;
  Slot *m_slots;
  template <class C, class Method> Slot *subscribe(C *, Method, const char *);
};
struct hknpWorldSignals {
  void *m_worldSignals[4];
  hkSignal3<hknpWorld *, const hknpBodyCinfo *, hknpBodyId> m_bodyCreated;
  void *m_bodySignals[2];
  hkSignal2<hknpWorld *, hknpBodyId> m_bodyDestroyed;
  void *m_motionAndConstraintSignals[13];
  hkSignal2<hknpWorld *, hknpConstraintId> m_constraintDestroyed;
};
class hknpWorld : public hkReferencedObject {
  char m_worldState[1184];

public:
  hknpWorldSignals m_signals;
};
class hkbSpatialQueryInterface {
public:
  virtual ~hkbSpatialQueryInterface();
};
class hkbPhysicsInterface : public hkReferencedObject,
                            public hkbSpatialQueryInterface {};
class __multiple_inheritance hkbnpPhysicsInterface;
class hkbnpPhysicsInterface : public hkbPhysicsInterface {
  hkRefPtr<hknpWorld> m_world;
  hkRefPtr<hkTaskQueue> m_taskQueue;
  hkRefPtr<hkThreadPool> m_threadPool;
  hkRefPtr<hkBlockStreamAllocator> m_stepLocalAllocator;
  char m_multiThreadCheck[16];
  hkCriticalSection *m_criticalSection;

protected:
  void init(hknpWorld *, hkTaskQueue *, hkThreadPool *,
            hkBlockStreamAllocator *);

public:
  void onBodyDestroyedSignal(hknpWorld *, hknpBodyId);
  void onConstraintDestroyedSignal(hknpWorld *, hknpConstraintId);
  void onBodyCreatedSignal(hknpWorld *, const hknpBodyCinfo *, hknpBodyId);
};
// src: PC_PDB_2019 0x1418d7bb0
void hkbnpPhysicsInterface::init(
    hknpWorld *world, hkTaskQueue *taskQueue, hkThreadPool *threadPool,
    hkBlockStreamAllocator *stepLocalStreamAllocator) {
  m_world = world;
  m_taskQueue = taskQueue;
  m_threadPool = threadPool;
  m_criticalSection = 0;
  if (m_world) {
    m_criticalSection = new hkCriticalSection(0);
    if (!stepLocalStreamAllocator)
      m_stepLocalAllocator.setAndDontIncrementRefCount(
          new hkFixedBlockStreamAllocator(2 * 1024 * 1024));
    else
      m_stepLocalAllocator = stepLocalStreamAllocator;
    m_world->m_signals.m_bodyDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::onBodyDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_constraintDestroyed.subscribe(
        this, &hkbnpPhysicsInterface::onConstraintDestroyedSignal, "hkbnpPhysicsInterface");
    m_world->m_signals.m_bodyCreated.subscribe(
        this, &hkbnpPhysicsInterface::onBodyCreatedSignal,
        "hkbnpPhysicsInterface");
  }
}
}   // namespace ns_hkbnpPhysicsInterface_init
