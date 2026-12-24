// Functions of Havok/physics/physics/dynamics/simulation/deactivation/hknpDeactivationManager in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x141754ff0
namespace ns_hknpDeactivationManager_dtor {
extern "C" {
    __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
    extern uint32_t hkMemoryRouter_s_memoryRouter;
    extern char hkContainerHeapAllocator_s_alloc[];
}

class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter {
public:
    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;

    static __forceinline hkMemoryRouter& getInstance() {
        return *reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }
};

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline void clearAndDeallocate() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkPodArray() {
        clearAndDeallocate();
    }
};

template <class KEY>
struct hkMapOperations {};

template <class KEY, class VAL, class OPS>
class hkMapBase {
public:
    ~hkMapBase();
    void clearAndDeallocate(hkMemoryAllocator& alloc);
    uint8_t m_storage[0x10];
};

template <class KEY, class VAL, class OPS, class ALLOC>
class hkMap : public hkMapBase<KEY, VAL, OPS> {
public:
    __forceinline ~hkMap() {
        this->clearAndDeallocate(ALLOC::get());
    }
};

class hknpWorld;

class hknpDeactivatedIsland {
public:
    ~hknpDeactivatedIsland();
    uint8_t m_data[0x60];

    static __forceinline void operator delete(void* p) {
        hkMemoryRouter::getInstance().m_heap->blockFree(p, static_cast<int>(sizeof(hknpDeactivatedIsland)));
    }
};

struct hknpDeactivationState {
    uint8_t m_data[0x10];
};

struct hknpCollisionCacheRange {
    uint8_t m_data[0x10];
};

// src: PC_PDB_2019 0x141754ff0
class hknpDeactivationManager {
public:
    ~hknpDeactivationManager();

    hknpWorld* m_world;
    hkPodArray<hknpDeactivationState> m_deactivationStates;
    hkPodArray<hknpDeactivatedIsland*> m_deactivatedIslands;
    hkPodArray<uint16_t> m_freeIslandIds;
    hkMap<uint64_t, uint64_t, hkMapOperations<uint64_t>, hkContainerHeapAllocator> m_bodyLinks;
    hkPodArray<uint32_t> m_bodiesMarkedForDeactivation;
    hkPodArray<uint16_t> m_islandsMarkedForActivation;
    hkPodArray<hknpDeactivatedIsland*> m_newlyDeactivatedIslands;
    hkPodArray<uint16_t> m_inactiveIslands;
    int32_t m_totalGarbage;
    int32_t m_garbageIterator;
    int32_t m_garbageIteratorEnd;
    int32_t m_largeIslandSize;
    hkPodArray<uint32_t> m_newActivatedBodyIds;
    hkPodArray<uint64_t> m_activatedBodyPairsWithoutCache;
    hkPodArray<hknpCollisionCacheRange> m_newActivatedCacheRanges;
};

// src: PC_PDB_2019 0x141754ff0
hknpDeactivationManager::~hknpDeactivationManager() {
    for (int i = 0; i < m_deactivatedIslands.m_size; ++i) {
        delete m_deactivatedIslands.m_data[i];
    }
    m_deactivatedIslands.clearAndDeallocate();
}
}   // namespace ns_hknpDeactivationManager_dtor

// @f4 0x141755420
namespace ns_hknpDeactivationManager_deactivateIsland {
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
struct hknpEventDispatcher {
  struct Entry {
    unsigned short m_nextEntry, m_eventType;
    size_t m_signal;
  };
  char dispatchState[56];
  hkArray<Entry> m_entryPool;
  hkArray<unsigned short> m_bodyToEntryMap;
  bool hasActivationSignal(hknpBodyId id) const {
    if ((unsigned)id.m_value < (unsigned)m_bodyToEntryMap.getSize()) {
      unsigned short index = m_bodyToEntryMap[id.value()];
      while (index != 0xffff) {
        const Entry &entry = m_entryPool[index];
        if (entry.m_eventType == 11)
          return (entry.m_signal & ~size_t(3)) != 0;
        index = entry.m_nextEntry;
      }
    }
    return false;
  }
};
struct WorldWriteAccess {
  hknpThreadSafetyCheck &owner;
  WorldWriteAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireWriteAccess();
  }
  ~WorldWriteAccess() { owner.releaseWriteAccess(); }
};
struct WorldReadAccess {
  hknpThreadSafetyCheck &owner;
  WorldReadAccess(hknpThreadSafetyCheck &check) : owner(check) {
    owner.acquireReadAccess();
  }
  ~WorldReadAccess() { owner.releaseReadAccess(); }
};
struct hknpBodyActivationEvent {
  unsigned short m_sizePaddedTo16;
  unsigned char m_filterBits, m_primaryType;
  unsigned short m_secondaryType;
  hknpBodyId m_bodyId;
  bool m_activated;
  hknpBodyActivationEvent(hknpBodyId id)
      : m_sizePaddedTo16(16), m_filterBits(0), m_primaryType(3),
        m_secondaryType(11), m_bodyId(id), m_activated(false) {}
};
class hkBlockStreamCommandWriter : public hkReferencedObject {
public:
  virtual void exec(const hknpBodyActivationEvent &);
};
class hknpSimulationThreadContext {
public:
  char collisionState[624];
  class hkThreadLocalBlockStreamAllocator *m_tempAllocator, *m_heapAllocator;
  char commandState[928 - 640];
  hkBlockStreamCommandWriter *m_commandWriter;
};
struct __declspec(align(16)) hkAabb16 {
  union {
    struct {
      unsigned short m_min[3], m_key, m_max[3], m_key1;
    };
    hkIntVector m_packed;
  };
  void operator=(const hkAabb16 &other) { m_packed = other.m_packed; }
};
struct hknpMotionId
    : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
  hkTransformf m_transform;
  unsigned m_flags, m_collisionFilterInfo;
  void *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  int m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  unsigned short m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkHalf m_motionToBodyRotation[4];
  hkUlong m_userData;
};
class hknpBodyManager {
public:
  void *m_world, *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
  friend class hknpDeactivationManager;

protected:
  void removeActiveBodyGroup(hknpBodyId);
};
class hknpMotion {
public:
  hkVector4f centerAndOrientation[2];
  char inertiaAndIntegration[32];
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
class hknpBroadPhase {
public:
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
};
class hknpWorld {
public:
  char referenceState[16];
  hknpBodyManager m_bodyManager;
  void *motionManagerBodyManager;
  hkArray<hknpMotion> m_motions;
  char simulationState[376 - 240];
  hknpBroadPhase *m_broadPhase;
  char collisionAndEvents[1608 - 384];
  hknpEventDispatcher *m_eventDispatcher;
  char eventState[1680 - 1616];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpEventDispatcher *getEventDispatcher() {
    WorldReadAccess access(m_threadSafetyCheck);
    return m_eventDispatcher;
  }
  hkArray<hknpMotion> &getMotions() {
    WorldReadAccess read(m_threadSafetyCheck);
    return m_motions;
  }
  hknpMotion &accessMotion(hknpMotionId id) {
    WorldWriteAccess write(m_threadSafetyCheck);
    return getMotions()[int(id.value())];
  }
};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant>
    IslandId;
class hknpDeactivatedIsland {
public:
  char cacheRanges[32];
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<void *> m_activationListeners, m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;

public:
  void deactivateIsland(const hknpSimulationThreadContext &,
                        hknpDeactivatedIsland *);
};
// src: PC_PDB_2019 0x141755420
void hknpDeactivationManager::deactivateIsland(
    const hknpSimulationThreadContext &tl, hknpDeactivatedIsland *island) {
  if (!island)
    return;
  IslandId islandId;
  if (m_freeIslandIds.getSize()) {
    islandId = m_freeIslandIds.back();
    m_freeIslandIds.popBack();
    m_deactivatedIslands[islandId.value()] = island;
  } else {
    islandId = IslandId(m_deactivatedIslands.getSize());
    m_deactivatedIslands.pushBack(island);
  }
  island->m_islandId = islandId;
  island->m_headConnectedIslandId = islandId;
  const hkAabb16 *previous = m_world->m_bodyManager.m_previousAabbs.begin();
  hknpBodyId global;
  global.m_value = 0;
  bool all = m_world->getEventDispatcher()->hasActivationSignal(global);
  for (int i = 0; i < island->m_bodyIds.getSize(); ++i) {
    hknpBodyId id = island->m_bodyIds[i];
    hknpBody &body = m_world->m_bodyManager.m_bodies[id.value()];
    if (body.m_flags & 8) {
      hknpMotion &motion = m_world->accessMotion(body.m_motionId);
      _mm_prefetch(reinterpret_cast<const char *>(&motion), _MM_HINT_NTA);
      m_world->m_bodyManager.removeActiveBodyGroup(id);
      hknpDeactivationState &state =
          m_deactivationStates[body.m_motionId.value()];
      if (state.m_numDeactivationChecks != 255)
        state.m_numDeactivationChecks = 0;
      motion.m_angularVelocity.setZero();
      motion.m_linearVelocity.setZero();
    }
    body.m_indexIntoActiveListOrDeactivatedIslandId = islandId.value();
    body.m_aabb = previous[static_cast<unsigned>(id.m_value)];
    if (all || m_world->getEventDispatcher()->hasActivationSignal(id)) {
      hknpBodyActivationEvent event(id);
      tl.m_commandWriter->exec(event);
    }
  }
  m_world->m_broadPhase->markBodiesDirty(island->m_bodyIds.begin(),
                                         island->m_bodyIds.getSize());
}
}   // namespace ns_hknpDeactivationManager_deactivateIsland

// @f4 0x141756de0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationManager_addInactiveBody {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireWriteAccess();
  void releaseWriteAccess();
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
template <> struct hknpThreadSafetyCheck::Accessor<1> {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
  ~Accessor() { m_owner.releaseWriteAccess(); }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
public:
  hkTransformf m_transform;
  enum Flags {
    STATIC = 1,
    ACTIVE = 8,
    ACTIVE_OR_STATIC = STATIC | ACTIVE,
    ACTIVATE_ON_CONTACT = 16
  };
  hkFlags<Flags, unsigned> m_flags;
  bool testLowFlags(Flags mask) const {
    const Flags selected = static_cast<Flags>(m_flags.get() & mask);
    return (selected & static_cast<hkUint8>(selected)) != 0;
  }
  unsigned m_collisionFilterInfo;
  const hknpShape *m_shape;
  hkAabb16 m_aabb;
  hknpBodyId m_id, m_nextAttachedBodyId;
  hknpMotionId m_motionId;
  unsigned m_broadPhaseId;
  unsigned short m_materialId;
  unsigned char m_qualityId, m_timAngle;
  unsigned short m_maxTimDistance, m_maxContactDistance;
  unsigned m_indexIntoActiveListOrDeactivatedIslandId;
  hkHalf m_radiusOfComCenteredBoundingSphere;
  unsigned char m_spuFlags, m_shapeSizeDiv16;
  hkPackedUnitVector<4> m_motionToBodyRotation;
  hkUlong m_userData;
};
class hknpBodyManager {
public:
  class hknpWorld *m_world;
  class hknpMotionManager *m_motionManager;
  hkArray<hknpBody> m_bodies;
  hkBool m_bodyBufferIsUserOwned;
  hknpBodyId m_firstFreeBodyId;
  hkArray<hkAabb16> m_previousAabbs;
  char allocationAndActiveLists[144];
};
class hknpMotion {
public:
  hkVector4f m_centerOfMassAndMassFactor;
  hkQuaternionf m_orientation;
  hkHalf m_inverseInertia[4];
  hknpBodyId m_firstAttachedBodyId;
  hkHandle<unsigned, 0x7fffffff, struct hknpSolverIdDiscriminant> m_solverId;
  hkHalf m_linearVelocityCage[3], m_integrationFactor;
  hkHandle<unsigned short, 65535, struct hknpMotionPropertiesIdBaseDiscriminant>
      m_motionPropertiesId;
  hkHalf m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
  unsigned char m_cellIndex, m_spaceSplitterWeight;
  hkVector4f m_linearVelocity, m_angularVelocity;
  hkVector4f m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};
struct hknpQueryFilterData {
  unsigned short m_materialId;
  unsigned m_collisionFilterInfo;
  hkUint64 m_userData;

  hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
  void setFromBody(const hknpBody &body) {
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
  }
};
class hknpCollisionFilter : public hkReferencedObject {
public:
  virtual void filterBodyPairs();
  virtual void filterBodyPair();
  virtual bool isCollisionEnabled(int, const hknpQueryFilterData &, const hknpBody &) const;
  virtual bool isCollisionEnabled(int, unsigned char) const;
};
class hknpModifierManager {
public:
  char m_modifiersAndDetectors[0x5e8];
  hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
namespace hknpBSBroadPhaseConfigUtil {
unsigned char getBroadphaseLayer(const hknpBody &);
unsigned char getBroadphaseLayerAsActive(const hknpBody &);
bool isCollisionEnabled(int, int);
} // namespace hknpBSBroadPhaseConfigUtil
class hknpWorld;
class hknpSimulationContext;
class hknpSimulationThreadContext;
struct hknpBodyIdPair;
struct hkTaskGraph {
  struct TaskIdDiscriminant;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class hknpBroadPhase {
public:
  struct AabbQuery {
    union {
      hkAabb16 m_aabb16;
      hkIntVector m_packed;
    };
    const hknpCollisionFilter *m_collisionFilter;
    hknpQueryFilterData m_filterData;
    const hknpBody *m_bodies;
    explicit AabbQuery(const hkAabb16 &bounds)
        : m_packed(*reinterpret_cast<const hkIntVector *>(&bounds)), m_bodies(0) {
      m_collisionFilter = 0;
    }
  };
  enum UpdateMode {};
  virtual ~hknpBroadPhase();
  virtual void addBodies(const hknpBodyId *, int, hknpBody *);
  virtual void removeBodies(const hknpBodyId *, int, hknpBody *);
  virtual void markBodiesDirty(hknpBodyId *, int);
  virtual void update(hknpBody *, UpdateMode);
  virtual void optimize(hknpBody *);
  virtual hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>
  buildTaskGraph(hknpWorld *, hknpSimulationContext *, hkBlockStream<hknpBodyIdPair> *,
                 hkTaskGraph *);
  virtual void getExtents(hkAabb16 &) const;
  virtual void findAllPairs(const hknpSimulationThreadContext &,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void findNewPairs(const hknpSimulationThreadContext &, hknpBody *, const hkAabb16 *,
                            hkBlockStream<hknpBodyIdPair>::Writer *);
  virtual void queryAabb(const AabbQuery &query, hkArray<hknpBodyId> &hits) const;
};
class hknpMotionManager {
public:
  hknpBodyManager *m_bodyManager;
  hkArray<hknpMotion> m_motions;
  char allocationAndGrid[48];
};
class hknpWorld : public hkReferencedObject {
public:
  hknpBodyManager m_bodyManager;
  hknpMotionManager m_motionManager;
  char simulationState[336 - 288];
  hknpModifierManager *m_modifierManager;
  char spatialManagers[0x20];
  hknpBroadPhase *m_broadPhase;
  char otherManagers[1680 - 384];
  mutable hknpThreadSafetyCheck m_threadSafetyCheck;

  const hknpBody &getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpBody &body = m_bodyManager.m_bodies[id.value()];
    return body;
  }
  // The write guard is acquired before reading the caller's body ID.
  hknpBody &accessBody(const hknpBodyId &id) {
    hknpThreadSafetyCheck::Accessor<1> write(m_threadSafetyCheck);
    hknpBody *bodies = m_bodyManager.m_bodies.begin();
    return bodies[int(id.value())];
  }
  const hknpCollisionFilter *getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter.val();
  }
  const hknpMotion &getMotion(hknpMotionId id) const {
    hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
    const hknpMotion &motion = m_motionManager.m_motions[id.value()];
    return motion;
  }
};
struct hknpBodyIdPair {
  hknpBodyId m_bodyA, m_bodyB;
};
class hknpCollisionCacheRange {
  void *m_startBlock;
  unsigned short m_startByteLocation, m_startBlockNumElements;
  int m_numElements;
};
struct hknpDeactivationState {
  unsigned m_referencePosition, m_referenceOrientation;
  short m_accumVelocityDiff;
  unsigned char m_frameCounter, m_numDeactivationChecks;
  unsigned char m_velocityScaleSquared[2];
};
typedef hkHandle<unsigned short, 65535, struct hknpIslandIdDiscriminant> IslandId;
class hknpActivationListener;
class hknpDeactivatedIsland {
public:
  struct ActivationInfo {
    hknpActivationListener *m_activationListener;
    void *m_userData;
  };
  hknpCollisionCacheRange m_inactiveCaches, m_inactiveChildCaches;
  hkArray<hknpBodyId> m_bodyIds;
  hkArray<ActivationInfo> m_activationListeners;
  hkArray<hknpBodyIdPair> m_bodyPairsWithoutCache;
  IslandId m_islandId, m_nextConnectedIslandId, m_headConnectedIslandId;
  unsigned short m_garbageIndex;
  hkBool m_useExclusiveCacheRanges, m_isMarkedForActivation;
  hknpDeactivatedIsland();
  static void *operator new(size_t size) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(int(size));
  }
  static void operator delete(void *p, size_t size) {
    hkMemoryRouter::getInstance().heap().blockFree(p, int(size));
  }
};
class hknpDeactivationManager {
  hknpWorld *m_world;
  hkArray<hknpDeactivationState> m_deactivationStates;
  hkArray<hknpDeactivatedIsland *> m_deactivatedIslands;
  hkArray<IslandId> m_freeIslandIds;
  hkPointerMap<hkUlong, int> m_bodyLinks;
  hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;
  hkArray<IslandId> m_islandsMarkedForActivation;
  hkArray<hknpDeactivatedIsland *> m_newlyDeactivatedIslands;
  hkArray<IslandId> m_inactiveIslands;
  int m_totalGarbage, m_garbageIterator, m_garbageIteratorEnd, m_largeIslandSize;

  hknpDeactivatedIsland *getIsland(IslandId id) const { return m_deactivatedIslands[id.value()]; }

public:
  enum AddInactiveBodyResult { ACTIVATE, ADDED, ALREADY_ADDED };
  AddInactiveBodyResult addInactiveBody(hknpBodyId bodyId);
};

static_assert(sizeof(hknpDeactivatedIsland) == 0x60, "island size");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
static_assert(sizeof(hknpMotion) == 0x80, "motion stride");

// src: PC_PDB_2019 0x141756de0
hknpDeactivationManager::AddInactiveBodyResult
hknpDeactivationManager::addInactiveBody(hknpBodyId bodyId) {
  hknpBody &body = m_world->accessBody(bodyId);
  if (body.m_indexIntoActiveListOrDeactivatedIslandId != 0x7fffffff)
    return ALREADY_ADDED;

  hkInplaceArray<hknpBodyId, 32> hits;
  bool activate = false;
  IslandId islandId = IslandId::invalid();
  IslandId tailId = IslandId::invalid();
  hknpBodyId first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  hknpBodyId current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    hknpBroadPhase::AabbQuery aabbQuery(attached.m_aabb);
    aabbQuery.m_bodies = m_world->m_bodyManager.m_bodies.begin();
    m_world->m_broadPhase->queryAabb(aabbQuery, hits);

    hknpQueryFilterData queryFilterData;
    queryFilterData.setFromBody(attached);
    bool activateOnContact = attached.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT) != 0;
    for (int i = 0; i < hits.getSize(); ++i) {
      const hknpBody &other = m_world->getBody(hits[i]);
      bool needsActivation =
          activateOnContact || other.m_flags.anyIsSet(hknpBody::ACTIVATE_ON_CONTACT);
      bool enabled = hknpBSBroadPhaseConfigUtil::isCollisionEnabled(
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(attached),
          hknpBSBroadPhaseConfigUtil::getBroadphaseLayer(other));
      if (enabled && m_world->getCollisionFilter())
        enabled = m_world->getCollisionFilter()->isCollisionEnabled(5, queryFilterData, other);
      if (needsActivation && enabled) {
        activate = true;
      } else if (!other.m_flags.anyIsSet(hknpBody::STATIC)) {
        if (!other.testLowFlags(hknpBody::ACTIVE_OR_STATIC)) {
          IslandId hitId(other.m_indexIntoActiveListOrDeactivatedIslandId);
          IslandId headId = getIsland(hitId)->m_headConnectedIslandId;
          hknpDeactivatedIsland *head = getIsland(headId);
          if (head->m_isMarkedForActivation)
            activate = true;
          if (!islandId.isValid()) {
            islandId = head->m_headConnectedIslandId;
          } else if (headId != islandId) {
            // Find the tail only when a second chain has to be joined.
            if (!tailId.isValid()) {
              tailId = islandId;
              IslandId next = getIsland(tailId)->m_nextConnectedIslandId;
              while (next.isValid()) {
                tailId = next;
                next = getIsland(next)->m_nextConnectedIslandId;
              }
            }
            // All islands in the appended chain now share the first head.
            IslandId last = head->m_headConnectedIslandId;
            hknpDeactivatedIsland *linked = getIsland(last);
            getIsland(tailId)->m_nextConnectedIslandId = last;
            linked->m_headConnectedIslandId = islandId;
            while (linked->m_nextConnectedIslandId.isValid()) {
              last = linked->m_nextConnectedIslandId;
              linked = getIsland(last);
              linked->m_headConnectedIslandId = islandId;
            }
            tailId = last;
          }
        } else if (enabled) {
          activate = true;
        }
      }
    }
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  hknpDeactivatedIsland *island;
  if (islandId.isValid()) {
    island = getIsland(islandId);
  } else {
    if (activate)
      return ACTIVATE;
    island = new hknpDeactivatedIsland();
    if (m_freeIslandIds.getSize()) {
      islandId = m_freeIslandIds.back();
      m_freeIslandIds.popBack();
      m_deactivatedIslands[islandId.value()] = island;
    } else {
      islandId = IslandId(m_deactivatedIslands.getSize());
      m_deactivatedIslands.pushBack(island);
    }
    island->m_islandId = islandId;
    island->m_headConnectedIslandId = islandId;
    island->m_garbageIndex = hkUint16(m_inactiveIslands.getSize() - m_garbageIteratorEnd);
    m_inactiveIslands.pushBack(islandId);
  }

  first = m_world->getMotion(body.m_motionId).m_firstAttachedBodyId;
  current = first;
  do {
    hknpBody &attached = m_world->accessBody(current);
    attached.m_indexIntoActiveListOrDeactivatedIslandId = islandId.value();
    island->m_bodyIds.pushBack(current);
    current = attached.m_nextAttachedBodyId;
  } while (current != first);

  if (activate) {
    IslandId id = getIsland(islandId)->m_headConnectedIslandId;
    do {
      hknpDeactivatedIsland *linked = getIsland(id);
      if (!linked->m_isMarkedForActivation) {
        linked->m_isMarkedForActivation = true;
        m_islandsMarkedForActivation.pushBack(id);
      }
      id = linked->m_nextConnectedIslandId;
    } while (id.isValid());
  }
  return ADDED;
}
}   // namespace ns_hknpDeactivationManager_addInactiveBody
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417576c0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpDeactivationStepInfo_ctor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Gets a block for numElements objects from the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateChunk(int numElements)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numElements * (int)sizeof(T)));
}
// Gives back a block to the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE void hkDeallocateChunk(T* p, int numElements)
{
    hkMemoryRouter::getInstance().heap().blockFree(static_cast<void*>(p), numElements * (int)sizeof(T));
}
// An array whose size is fixed when it is made; the owner keeps the size.  src: modding community (Buffout 4
// PDB); fields src: reasoned
template <class T>
class hkFixedArray {
public:
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }
    HK_FORCE_INLINE hkFixedArray(T* data) : m_data(data) {}
    HK_FORCE_INLINE ~hkFixedArray() {}
    T* m_data;
    unsigned char pad08[0x8];
};
// Groups nodes that are joined by edges.  src: modding community (Buffout 4 PDB); fields src: reasoned
class hkUnionFind {
public:
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkUnionFind(hkFixedArray<int>& parents, int numNodes);
    HK_FORCE_INLINE ~hkUnionFind() {}
    unsigned char pad00[0x18];
};
// What one thread collects for deactivation.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpDeactivationThreadData {
    HK_FORCE_INLINE hknpDeactivationThreadData() : m_numLinks(0) {}
    hkArray<int> m_linkedBodies;    // +00
    int m_numLinks;                 // +10
    unsigned char pad14[0xc];
};
// The data deactivation works on during a step.  src: PC_PDB_2019 0x1417576c0 (class, fields)
class hknpDeactivationStepInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hknpDeactivationStepInfo(int numBodies, int numThreads);
    // src: PC_PDB_2019 (bound name)
    ~hknpDeactivationStepInfo();

    hkUnionFind* m_unionFind;                      // +00
    hkFixedArray<int>* m_buffer;                   // +08
    hknpDeactivationThreadData m_data[12];         // +10
    int m_numBodies;                               // +190
    int m_numThreads;                              // +194
    bool m_canAddEdges;                            // +198
};

// Makes the union-find over the bodies, with its parent buffer.  src: PC_PDB_2019 0x1417576c0
hknpDeactivationStepInfo::hknpDeactivationStepInfo(int numBodies, int numThreads)
    : m_numBodies(numBodies), m_numThreads(numThreads)
{
    int* buffer = hkAllocateChunk<int>(numBodies);
    m_buffer = new hkFixedArray<int>(buffer);
    m_unionFind = new hkUnionFind(*m_buffer, numBodies);
    m_canAddEdges = true;
}
}   // namespace ns_hknpDeactivationStepInfo_ctor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1417577c0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpDeactivationStepInfo_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);

    // Takes a buffer for at least reqNumInOut elements and gives back how many fit.  src: modding community
    // (Havok headers)
    template <class T>
    HK_FORCE_INLINE T* _bufAlloc(int& reqNumInOut)
    {
        int n = reqNumInOut * (int)sizeof(T);
        T* p = static_cast<T*>(bufAlloc(n));
        reqNumInOut = n / (int)sizeof(T);
        return p;
    }
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
// The result of a Havok operation.  src: modding community (Buffout 4 PDB)
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult {
    hkResult(hkResultEnum b) : m_enum(b) {}
    hkResultEnum m_enum;
};
// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // src: PC_PDB_2019 (bound name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    // src: PC_PDB_2019 (bound name)
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
// Havok's stack-like allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator : public hkMemoryAllocator {
protected:
    // src: PC_PDB_2019 (bound name)
    void* allocateFromNewSlab(int nbytes);
    // src: PC_PDB_2019 (bound name)
    void slowBlockFree(void* p, int nbytes);
public:

    // Takes the next block of the current slab when it fits.  src: modding community (Havok headers)
    HK_FORCE_INLINE void* fastBlockAlloc(int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
    // Gives back the top block of the current slab by moving the top back.  src: modding community (Havok headers)
    HK_FORCE_INLINE void fastBlockFree(void* p, int numBytesIn)
    {
        const int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }

    void* m_impl;               // +08
    int m_slabSize;             // +10
    void* m_cur;                // +18
    void* m_end;                // +20
    void* m_firstNonLifoEnd;    // +28
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkMemoryAllocator& heap() { return *m_heap; }
    hkLifoAllocator m_stack;    // +00
    // The temp and solver allocators before the heap.  src: reasoned
    unsigned char pad30[0x28];
    hkMemoryAllocator* m_heap;  // +58
};
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// The root of Havok's classes with virtual functions.  src: modding community (Buffout 4 PDB)
class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject : public hkBaseObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject() {}
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject() const;

    // A new object holds one reference and has no size of its own until the heap gives one.  src: reasoned
    HK_FORCE_INLINE hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
        }
    }

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void removeReference() const
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    HK_FORCE_INLINE ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};


// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// Type tags that choose plain copies or constructor calls.  src: modding community (Havok headers)
struct hkTypeIsPod {};
struct hkTypeIsClass {};
template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };
template <> struct hkIsPodType<char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned char> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned short> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<unsigned int> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<float> { typedef hkTypeIsPod type; };
template <> struct hkIsPodType<double> { typedef hkTypeIsPod type; };
template <class T> struct hkIsPodType<T*> { typedef hkTypeIsPod type; };

// A typed integer id with a reserved invalid value.  src: modding community (Havok headers)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    HK_FORCE_INLINE bool isValid() const { return m_value != INVALID_VALUE; }
    TYPE m_value;
};
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

struct hknpConstraintIdDiscriminant;
struct hknpBodyIdDiscriminant;
// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;
// src: modding community (Havok headers)
struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
// The storage of Havok's dynamic array.  src: modding community (Havok headers)
template <class T>
class hkArrayBase {
public:
    HK_FORCE_INLINE hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    HK_FORCE_INLINE hkArrayBase(T* buffer, int size, int capacityAndFlags) : m_data(buffer), m_size(size), m_capacityAndFlags(capacityAndFlags) {}
    // Adds n copies of the given elements, growing through the allocator.  src: PC_PDB_2019 (bound name)
    void _append(hkMemoryAllocator& alloc, const T* a, int numElems);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
    HK_FORCE_INLINE hkArray() {}
    // An array over a buffer it does not own.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(T* buffer, int size, int capacity)
        : hkArrayBase<T>(buffer, size, capacity | DONT_DEALLOCATE_FLAG) {}
    // An array of n elements.  src: modding community (Havok headers)
    HK_FORCE_INLINE explicit hkArray(int n)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        construct(this->m_data, n, typename hkIsPodType<T>::type());
    }
    // An array of n copies of fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(int n, const T& fill)
    {
        int cap = n;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
        this->m_data = n ? Allocator::get().template _bufAlloc<T>(cap) : 0;
        this->m_size = n;
        this->m_capacityAndFlags = cap ? cap : DONT_DEALLOCATE_FLAG;
        constructWithCopy(this->m_data, n, fill, typename hkIsPodType<T>::type());
    }
    // Default-constructs n elements.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsPod) {}
    static HK_FORCE_INLINE void construct(T* p, int n, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T;
    }
    // Grows the storage when needed, at least doubling it.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
    }
    // Grows to n elements, filling the new ones with fill.  src: modding community (Havok headers)
    HK_FORCE_INLINE void setSize(int n, const T& fill)
    {
        const int oldSize = this->m_size;
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
        this->m_size = n;
        for (int i = oldSize; i < n; i++)
            this->m_data[i] = fill;
    }
    // Adds n elements at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void append(const T* a, int numElems) { this->_append(Allocator::get(), a, numElems); }
    // A copy of another array.  src: modding community (Havok headers)
    HK_FORCE_INLINE hkArray(const hkArray& a) { this->_append(Allocator::get(), a.m_data, a.m_size); }
    // Makes room for n elements, at least doubling the storage.  src: modding community (Havok headers)
    HK_FORCE_INLINE void reserve(int n)
    {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = n < cap2 ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    // Adds one element at the end and returns it, without constructing it.  src: modding community (Havok headers)
    HK_FORCE_INLINE T& expandOne()
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        return this->m_data[this->m_size++];
    }
    // Adds an element at the end.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBack(const T& t)
    {
        if (this->m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::get(), this, sizeof(T));
        this->m_data[this->m_size] = t;
        this->m_size++;
    }
    HK_FORCE_INLINE ~hkArray() { clearAndDeallocate(); }
    HK_FORCE_INLINE int getCapacity() const { return this->m_capacityAndFlags & CAPACITY_MASK; }
    // Destroys the elements, last first.  src: modding community (Havok headers)
    HK_FORCE_INLINE void clear()
    {
        destruct(this->m_data, this->m_size);
        this->m_size = 0;
    }
    // Destroys n elements, last first.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void destruct(T* p, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    HK_FORCE_INLINE void clearAndDeallocate()
    {
        clear();
        if ((this->m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, getCapacity() * (int)sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
    HK_FORCE_INLINE int getSize() const { return this->m_size; }
    HK_FORCE_INLINE T* begin() { return this->m_data; }
    HK_FORCE_INLINE const T& operator[](int i) const { return this->m_data[i]; }
    HK_FORCE_INLINE T& operator[](int i) { return this->m_data[i]; }
    // Adds an element without growing.  src: modding community (Havok headers)
    HK_FORCE_INLINE void pushBackUnchecked(const T& t)
    {
        constructWithCopy(this->m_data + this->m_size, 1, t, typename hkIsPodType<T>::type());
        this->m_size++;
    }
    // Copies t into n places.  src: modding community (Havok headers)
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsPod)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }
    static HK_FORCE_INLINE void constructWithCopy(T* p, int n, const T& t, hkTypeIsClass)
    {
        for (int i = 0; i < n; ++i)
            new (p + i) T(t);
    }

};


// Havok's string pointer (the low bit marks an owned copy).  src: modding community (Buffout 4 PDB)
class hkStringPtr {
public:
    // src: PC_PDB_2019 (bound name)
    ~hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr();
    // src: PC_PDB_2019 (bound name)
    hkStringPtr& operator=(const char* s);
    const char* m_stringAndFlag;
};

// Havok's four-float vector.  src: modding community (Buffout 4 PDB)
class hkVector4f {
public:
    __m128 m_quad;
};

// A counted reference to any Havok object.  src: modding community (Buffout 4 PDB)
class hkRefVariant : public hkRefPtr<hkReferencedObject> {
};

// An enum kept in a smaller integer.  src: modding community (Havok headers)
template <typename ENUM, typename STORAGE>
class hkEnum {
public:
    HK_FORCE_INLINE hkEnum() {}
    HK_FORCE_INLINE hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    STORAGE m_storage;
};

// Havok's one-byte bool.  src: modding community (Buffout 4 PDB)
class hkBool {
public:
    HK_FORCE_INLINE hkBool() {}
    HK_FORCE_INLINE hkBool(bool b) { m_bool = static_cast<char>(b); }
    HK_FORCE_INLINE hkBool& operator=(bool e) { m_bool = static_cast<char>(e); return *this; }
    HK_FORCE_INLINE operator bool() const { return m_bool != 0; }
    char m_bool;
};
// Gets a block for numElements objects from the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateChunk(int numElements)
{
    return static_cast<T*>(hkMemoryRouter::getInstance().heap().blockAlloc(numElements * (int)sizeof(T)));
}
// Gives back a block to the thread's heap.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE void hkDeallocateChunk(T* p, int numElements)
{
    hkMemoryRouter::getInstance().heap().blockFree(static_cast<void*>(p), numElements * (int)sizeof(T));
}
// An array whose size is fixed when it is made; the owner keeps the size.  src: modding community (Buffout 4
// PDB); fields src: reasoned
template <class T>
class hkFixedArray {
public:
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }
    HK_FORCE_INLINE hkFixedArray(T* data) : m_data(data) {}
    HK_FORCE_INLINE ~hkFixedArray() {}
    T* m_data;
    unsigned char pad08[0x8];
};
// Groups nodes that are joined by edges.  src: modding community (Buffout 4 PDB); fields src: reasoned
class hkUnionFind {
public:
    HK_FORCE_INLINE void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }
    HK_FORCE_INLINE void operator delete(void* p, size_t numBytes) { hkMemoryRouter::getInstance().heap().blockFree(p, (int)numBytes); }
    // src: PC_PDB_2019 (bound name)
    hkUnionFind(hkFixedArray<int>& parents, int numNodes);
    HK_FORCE_INLINE ~hkUnionFind() {}
    unsigned char pad00[0x18];
};
// What one thread collects for deactivation.  src: PC_PDB_2019 (type name); fields src: reasoned
struct hknpDeactivationThreadData {
    hkArray<int> m_linkedBodies;    // +00
    int m_numLinks;                 // +10
    unsigned char pad14[0xc];
};
// The data deactivation works on during a step.  src: PC_PDB_2019 0x1417576c0 (class, fields)
class hknpDeactivationStepInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hknpDeactivationStepInfo(int numBodies, int numThreads);
    // src: PC_PDB_2019 (bound name)
    ~hknpDeactivationStepInfo();

    hkUnionFind* m_unionFind;                      // +00
    hkFixedArray<int>* m_buffer;                   // +08
    hknpDeactivationThreadData m_data[12];         // +10
    int m_numBodies;                               // +190
    int m_numThreads;                              // +194
    bool m_canAddEdges;                            // +198
};

// Frees the union-find, the buffer object and its parent block.  src: PC_PDB_2019 0x1417577c0
hknpDeactivationStepInfo::~hknpDeactivationStepInfo()
{
    int* buffer = m_buffer->m_data;
    delete m_unionFind;
    delete m_buffer;
    hkDeallocateChunk<int>(buffer, m_numBodies);
}
}   // namespace ns_hknpDeactivationStepInfo_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141758020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpDeactivationStepInfo_createDeactivatedIslands {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSimulationThreadContext;
class hknpDeactivatedIsland;
class hknpDeactivationManager;
class hknpWorld;

struct CompareIslands {};
extern "C" void hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(hknpDeactivatedIsland** pArr, int lo, int hi, CompareIslands cmp);
__forceinline void quickSortIslands(hknpDeactivatedIsland** pArr, int size, CompareIslands cmp) {
    if (size > 1) {
        hkAlgorithm_quickSortRecursive_hknpDeactivatedIsland_CompareIslands(pArr, 0, size - 1, cmp);
    }
}

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
    hknpBodyId() {}
    hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    bool operator!=(const hknpBodyId& o) const { return m_serialAndIndex != o.m_serialAndIndex; }
    int getIndex() const { return static_cast<int>(m_serialAndIndex); }
};

struct hknpMotionId {
    hkUint32 m_value;
    hknpMotionId() {}
    hknpMotionId(hkUint32 v) : m_value(v) {}
    int value() const { return static_cast<int>(m_value); }
};

class hkBitField {
public:
    hkUint32* m_words; // +0x00

    __forceinline bool get(int bitIndex) const {
        return ((m_words[bitIndex >> 5] >> (bitIndex & 0x1f)) & 1) != 0;
    }
};

struct hknpIdxRange {
    int m_start;       // +0x00
    int m_numElements; // +0x04
};

template<class T>
class hknpGrid {
public:
    T* m_cells;     // +0x00
    int m_numCells; // +0x08

    __forceinline int findCell(int globalIdx, int lo, int hi) const {
        --hi;
        while (lo <= hi) {
            int mid = (hi + lo) / 2;
            const hknpIdxRange& r = m_cells[mid];
            if (r.m_start > globalIdx) {
                hi = mid - 1;
            } else if (globalIdx < r.m_start + r.m_numElements) {
                return mid;
            } else {
                lo = mid + 1;
            }
        }
        return -1;
    }
};

class hkUnionFind {
public:
    int findRootOfNode(int i);
    hkResult assignGroups(hkArray<int, hkContainerHeapAllocator>& elementsPerGroup);
    hkResult sortByGroupId(const hkArray<int, hkContainerHeapAllocator>& elementsPerGroup,
                           hkArray<int, hkContainerHeapAllocator>& orderedElements) const;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    struct ReadLock {
        hknpThreadSafetyCheck& m_c;
        __forceinline ReadLock(hknpThreadSafetyCheck& c) : m_c(c) { m_c.acquireReadAccess(); }
        __forceinline ~ReadLock() { m_c.releaseReadAccess(); }
    };
};

class hknpBody {
public:
    char pad00[0x40];
    hkUint32 m_flags;                  // +0x40
    char pad44[0x64 - 0x44];
    hknpBodyId m_nextAttachedBodyId;   // +0x64
    hknpMotionId m_motionId;           // +0x68
    char pad6c[0x90 - 0x6c];
};

class hknpMotion {
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;  // +0x28
    int m_solverId;                    // +0x2c
    char pad30[0x3e - 0x30];
    hkUint8 m_cellIndex;               // +0x3e
    char pad3f[0x80 - 0x3f];
};

struct hknpDeactivationState {
    hkUint32 m_referencePosition;
    hkUint32 m_referenceOrientation;
    hkInt16 m_accumVelocityDiff;
    hkUint8 m_frameCounter;
    hkUint8 m_numDeactivationChecks;
    hkUint8 m_velocityScaleSquared[2];
    hkUint8 m_pad[2];
};

class hknpDeactivatedIsland {
public:
    __forceinline void* operator new(size_t nbytes) {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    __forceinline void operator delete(void* p) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpDeactivatedIsland));
    }

    char pad00[0x20];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds; // +0x20
    char pad30[0x58 - 0x30];
    hkBool m_useExclusiveCacheRanges;                        // +0x58
    hkBool m_isMarkedForActivation;                          // +0x59
    char pad5a[0x60 - 0x5a];

    hknpDeactivatedIsland();
};

class hknpDeactivationManager {
public:
    hknpWorld* m_world;                                                  // +0x00
    hkArray<hknpDeactivationState, hkContainerHeapAllocator> m_deactivationStates; // +0x08
    char pad18[0x48 - 0x18];
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesMarkedForDeactivation;   // +0x48
    char pad58[0x68 - 0x58];
    hkArray<hknpDeactivatedIsland*, hkContainerHeapAllocator> m_newlyDeactivatedIslands; // +0x68
    char pad78[0x94 - 0x78];
    int m_largeIslandSize;                                               // +0x94

    void deactivateIsland(const hknpSimulationThreadContext& tl, hknpDeactivatedIsland* island);
};

class hknpMotionManager {
public:
    void* m_bodyManager;                                  // +0x00
    const hknpMotion* m_motions;                          // +0x08
    char pad10[0x30 - 0x10];
    hkArray< hkArray<hknpMotionId> > m_activeMotionGrid;  // +0x30

    __forceinline hknpMotionId getMotionIdFromSolverId(int globalSolverId, const hknpGrid<hknpIdxRange>* grid, bool useIdxGrid) const {
        if (!useIdxGrid) {
            return m_activeMotionGrid[0][globalSolverId];
        }
        int cellIdx = grid->findCell(globalSolverId, 0, grid->m_numCells);
        int localIdx = globalSolverId - grid->m_cells[cellIdx].m_start;
        return m_activeMotionGrid[cellIdx][localIdx];
    }
};

class hknpWorld {
public:
    char pad00[0x20];
    const hknpBody* m_bodies;                             // +0x20
    char pad28[0xd8 - 0x28];
    hknpMotionManager m_motionManager;                    // +0xd8
    char pad118[0x4a0 - 0x118];
    hknpDeactivationManager* m_deactivationManager;       // +0x4a0
    char pad4a8[0x690 - 0x4a8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;    // +0x690

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_bodies[id.getIndex()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const {
        hknpThreadSafetyCheck::ReadLock lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }
};

class hknpDeactivationStepInfo {
public:
    hkUnionFind* m_unionFind; // +0x00
    void* m_buffer;           // +0x08
    char m_data[384];         // +0x10
    int m_numBodies;          // +0x190
    int m_numThreads;         // +0x194
    bool m_canAddEdges;       // +0x198

    void createDeactivatedIslands(const hknpSimulationThreadContext& tl,
                                  const hknpWorld& world,
                                  const hkBitField& solverVelOkToDeactivate,
                                  hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
                                  bool useIdxGrid);
};

void hknpDeactivationStepInfo::createDeactivatedIslands(
    const hknpSimulationThreadContext& tl,
    const hknpWorld& world,
    const hkBitField& solverVelOkToDeactivate,
    hknpGrid<hknpIdxRange>* cellIdxToGlobalSolverId,
    bool useIdxGrid)
{
    const hknpWorld& w = world;
    const hkBitField& velOk = solverVelOkToDeactivate;
    hknpDeactivationManager* dm = w.m_deactivationManager;
    hkInplaceArray<int, 5> forcedDeactivationRoots;
    if (dm->m_bodiesMarkedForDeactivation.getSize() != 0) {
        int numMarked = dm->m_bodiesMarkedForDeactivation.getSize();
        for (int i = 0; i < numMarked; ++i) {
            hknpBodyId bodyId = dm->m_bodiesMarkedForDeactivation[i];
            const hknpBody& body = w.getBody(bodyId);
            if (!(body.m_flags & 8)) {
                dm->m_bodiesMarkedForDeactivation.popBack();
            } else {
                const hknpMotion& motion = w.getMotion(body.m_motionId);
                int globalSolverId = motion.m_solverId;
                if (useIdxGrid) {
                    globalSolverId += cellIdxToGlobalSolverId->m_cells[motion.m_cellIndex].m_start;
                }
                int root = m_unionFind->findRootOfNode(globalSolverId);
                forcedDeactivationRoots.pushBack(root);
            }
        }
        dm->m_bodiesMarkedForDeactivation.clear();
    }

    hkInplaceArray<int, 256> islandSizes;
    m_unionFind->assignGroups(islandSizes);
    hkInplaceArray<int, 256> orderedGroups;
    m_unionFind->sortByGroupId(islandSizes, orderedGroups);

    const hkArray<hknpDeactivationState>& deactivationStates = w.m_deactivationManager->m_deactivationStates;
    int islandIdx = 0;
    int startIdx = 0;
    for (; islandIdx < islandSizes.getSize(); ++islandIdx) {
        int islandSize = islandSizes[islandIdx];
        bool forcedDeactivation = false;
        int firstNode = orderedGroups[startIdx];
        int numForced = forcedDeactivationRoots.getSize();
        for (int k = 0; k < numForced; ++k) {
            if (forcedDeactivationRoots[k] == firstNode) {
                forcedDeactivation = true;
                break;
            }
        }

        if (!forcedDeactivation) {
            for (int j = 0; j < islandSize; ++j) {
                if (!velOk.get(orderedGroups[startIdx + j])) {
                    goto next_island;
                }
            }
        } else {
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                if (deactivationStates[motionId.value()].m_numDeactivationChecks == 0xff) {
                    goto next_island;
                }
            }
        }

        {
            hknpDeactivatedIsland* island = new hknpDeactivatedIsland();
            island->m_useExclusiveCacheRanges = (islandSize > w.m_deactivationManager->m_largeIslandSize);
            island->m_bodyIds.reserve(islandSize);
            for (int j = 0; j < islandSize; ++j) {
                hknpMotionId motionId = w.m_motionManager.getMotionIdFromSolverId(orderedGroups[startIdx + j], cellIdxToGlobalSolverId, useIdxGrid);
                const hknpMotion& motion = w.getMotion(motionId);
                hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
                hknpBodyId bodyId = firstBodyId;
                do {
                    const hknpBody& body = w.getBody(bodyId);
                    island->m_bodyIds.pushBack(bodyId);
                    bodyId = body.m_nextAttachedBodyId;
                } while (bodyId != firstBodyId);
            }
            w.m_deactivationManager->m_newlyDeactivatedIslands.pushBack(island);
        }
    next_island:
        startIdx += islandSizes[islandIdx];
    }

    int numNew = w.m_deactivationManager->m_newlyDeactivatedIslands.getSize();
    for (int i = 0; i < numNew; ++i) {
        hknpDeactivationManager* mgr = w.m_deactivationManager;
        mgr->deactivateIsland(tl, mgr->m_newlyDeactivatedIslands[i]);
    }
    hknpDeactivationManager* mgr = w.m_deactivationManager;
    quickSortIslands(mgr->m_newlyDeactivatedIslands.begin(), mgr->m_newlyDeactivatedIslands.getSize(), CompareIslands());
}
}   // namespace ns_hknpDeactivationStepInfo_createDeactivatedIslands
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14175a0d0
namespace ns_hknpWorld_accessMotion {
struct hknpMotionId
{
    int m_value;
};

struct hknpMotion
{
    unsigned char m_data[128];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpMotionManager
{
public:
    unsigned char m_padding00_08[0x08];
    hknpMotion* m_motions;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    unsigned char m_pad10_d8[0xd8 - 0x10];
    hknpMotionManager m_motionManager;
    unsigned char m_padE8_690[0x690 - 0xe8];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x14175a0d0
hknpMotion& hknpWorld::accessMotion(hknpMotionId motionId)
{
    hknpWriteAccessGuard writeGuard(m_threadSafetyCheck);
    {
        hknpReadAccessGuard readGuard(m_threadSafetyCheck);
    }
    return m_motionManager.m_motions[motionId.m_value];
}
}   // namespace ns_hknpWorld_accessMotion
