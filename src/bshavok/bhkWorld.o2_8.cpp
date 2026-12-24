// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSReadWriteLock.h"
#include "hkMultiMap.h"
#include <intrin.h>

// @f4 0x141d71050
namespace ns_bhkWorld_SetDismemberedLimb {
struct Localm48;

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned char u38;
};

extern unsigned __int64 bhkWorld_pRecFunctionA_10;
void bhkWorld_DoObjectRec(unsigned __int64, void*, unsigned __int64);

unsigned char bhkWorld_SetDismemberedLimb(unsigned __int64 auiArg0, unsigned char auiArg1, unsigned char auiArg2)
{
	Localm48 kLocalm48;
	if (auiArg0)
	{
	kLocalm48.u38 = (unsigned char)auiArg2;
	unsigned __int64 v0 = bhkWorld_pRecFunctionA_10;
	kLocalm48.u0 = 0;
	kLocalm48.u8 = 0xa;
	kLocalm48.u10 = (unsigned char)auiArg1;
	if (v0)
	{
	bhkWorld_DoObjectRec(auiArg0, &kLocalm48, v0);
	}
	return 1;
	}
	return 0;
}
}   // namespace ns_bhkWorld_SetDismemberedLimb

// @f4 0x141d710a0
namespace ns_bhkWorld_KillHavok {
struct NiRTTI;
class NiObjectNET : public NiObject {};
class NiCollisionObject;
class NiAVObject : public NiObjectNET {
public:
    void SetCollisionObject(NiCollisionObject* collision);
};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

namespace BSVisit { enum BSVisitControl { kContinue, kStop }; }
struct RemoveCollisionVisitor {
    BSVisit::BSVisitControl operator()(NiAVObject* object) const
    {
        object->SetCollisionObject(0);
        return BSVisit::kContinue;
    }
};
// Scene traversal specialized for removing each object's collision attachment.
extern "C" BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(NiAVObject* root, const RemoveCollisionVisitor& visitor);

class bhkWorld {
public:
    static bool KillHavok(NiAVObject* object, bool skipFlagsCheck);
};

// src: PC_PDB_2019 0x141d710a0
bool bhkWorld::KillHavok(NiAVObject* object, bool skipFlagsCheck)
{
    bool removed = false;
    if (object && (skipFlagsCheck || BSXFlags::GetFlags(object, BSXFlags::kHavok))) {
        removed = true;
        BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(object, RemoveCollisionVisitor());
    }
    return removed;
}
}   // namespace ns_bhkWorld_KillHavok

// @f4 0x141d710f0
namespace ns_bhkWorld_Activate {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own task0916 context/gate helper. Target flag8 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* bhkWorld_pRecFunctionA_8;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_Activate(Object* object,bool value,bool recurse,bool force){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=8;context.value=value;if(bhkWorld_pRecFunctionA_8)bhkWorld_DoObjectRec(object,&context,bhkWorld_pRecFunctionA_8);}return result;}
}   // namespace ns_bhkWorld_Activate

// @f4 0x141d71190
namespace ns_bhkWorld_IsActive {
extern unsigned char bhkWorld_pRecFunctionA_7[];
uint64_t BSXFlags_Find();
void* bhkWorld_DoObjectRec(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    volatile uint32_t m18; // +0x18
};

template<class T> inline T QLoad(const T& v) { return v; }

bool bhkWorld_IsActive(void* apObject, uint8_t abRecurse, uint8_t abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)BSXFlags_Find();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)7);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(zero));
        }
        if (*(void**)bhkWorld_pRecFunctionA_7 != nullptr)
        {
            auto t1 = *(uint64_t*)bhkWorld_pRecFunctionA_7;
            bhkWorld_DoObjectRec((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = *(int*)((char*)((__int64)&recData) + 0x10) != 0;
    }
done:
    return result;
}
}   // namespace ns_bhkWorld_IsActive

// @f4 0x141d71220
namespace ns_bhkWorld_EnableCollision {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own tasks0916/0937 context/gate helpers. Target flag9 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* bhkWorld_pRecFunctionA_9;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_EnableCollision(Object* object,bool value,bool recurse,bool force){bool result=false;if(object && (force || IsEnabled(object))){Context context;result=true;context.current=0;context.recurse=recurse;context.traversalFlags=9;context.value=value;if(bhkWorld_pRecFunctionA_9)bhkWorld_DoObjectRec(object,&context,bhkWorld_pRecFunctionA_9);}return result;}
}   // namespace ns_bhkWorld_EnableCollision

// @f4 0x141d712c0
namespace ns_bhkWorld_Init {
// Construction and teardown have no exception cleanup paths in this routine.
class hkTaskQueue : public hkReferencedObject {
  char queueState[0xe0 - sizeof(hkReferencedObject)];

public:
  hkTaskQueue(int) throw();
};
class hkThreadPool;
class hkBlockStreamAllocator;
class hknpWorld;
class hkbnpPhysicsInterface : public hkReferencedObject {
  char state[0xa0 - sizeof(hkReferencedObject)];

public:
  hkbnpPhysicsInterface(hknpWorld *, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *) throw();
};
class hknpBSBroadPhaseConfig : public hkReferencedObject {
  char config[0x48 - sizeof(hkReferencedObject)];

public:
  hknpBSBroadPhaseConfig() throw();
};
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {
  hknpBodyQualityId(int id)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant>(id) {}
};

extern int hkString_memCmp(void const *buf1, void const *buf2, int n) throw();
class hknpBodyQuality {
public:
  enum FlagsEnum : unsigned;
  int m_priority;
  hkFlags<FlagsEnum, unsigned> m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
template <class T, class I, unsigned Mask> class hkPtrAndInt {
  hkUlong m_ptrAndInt;

public:
  T *getPtr() const { return reinterpret_cast<T *>(m_ptrAndInt & ~hkUlong(Mask)); }
  I getInt() const { return I(m_ptrAndInt & Mask); }
  void setPtr(T *p) { m_ptrAndInt = hkUlong(p) | getInt(); }
  void setInt(I value) { m_ptrAndInt = hkUlong(getPtr()) | value; }
};
struct hkSlot {
  virtual ~hkSlot();
  virtual void unsubscribe();
  hkPtrAndInt<hkSlot, unsigned, 3> m_next;
  void *m_object;
};
struct hkSignal {
  hkPtrAndInt<hkSlot, unsigned, 3> m_slots;
};
template <class T> struct hkSignal1 : hkSignal {
  struct Slot : hkSlot {
    virtual void fire(T);
  };
  __forceinline void fire(T id) {
    m_slots.setInt(1);
    hkPtrAndInt<hkSlot, unsigned, 3> *previous = &m_slots;
    hkSlot *slot = m_slots.getPtr();
    while (slot) {
      hkSlot *next = slot->m_next.getPtr();
      if (slot->m_next.getInt()) {
        delete slot;
        previous->setPtr(next);
      } else {
        static_cast<Slot *>(slot)->fire(id);
        if (slot->m_next.getInt()) {
          delete slot;
          previous->setPtr(next);
        } else
          previous = &slot->m_next;
      }
      slot = next;
    }
    m_slots.setInt(0);
  }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
  struct QualityModifiedSignal : hkSignal1<hknpBodyQualityId> {
  } m_qualityModifiedSignal;
  __declspec(align(16)) hknpBodyQuality m_qualities[32];
  hknpBodyQualityLibrary() throw();
  const hknpBodyQuality &getQuality(hknpBodyQualityId id) const {
    return m_qualities[id.value()];
  }
  __forceinline void updateQuality(hknpBodyQualityId id, const hknpBodyQuality &quality) {
    if (hkString_memCmp(&m_qualities[id.value()], &quality, sizeof(quality)) != 0) {
      m_qualities[id.value()] = quality;
      m_qualityModifiedSignal.fire(id);
    }
  }
};

struct hknpBodyQualityLibraryCinfo {
  float m_unitScale;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects,
      m_enableContactCaching;
  hknpBodyQualityLibraryCinfo() throw();
};

struct hknpWorldCinfo {
  int m_bodyBufferCapacity;
  char buffers[0x2c];
  hkBlockStreamAllocator *m_persistentStreamAllocator;
  void *m_materialLibrary, *m_motionPropertiesLibrary;
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
  unsigned char m_simulationType;
  int m_numSplitterCells;
  hkVector4f m_gravity;
  hkBool m_enableContactCaching, m_mergeEventsBeforeDispatch;
  unsigned char m_leavingBroadPhaseBehavior;
  hkAabb m_broadPhaseAabb;
  hkRefPtr<hknpBSBroadPhaseConfig> m_broadPhaseConfig;
  hkRefPtr<hkReferencedObject> m_collisionFilter;
  void *m_shapeTagCodec;
  float m_collisionTolerance, m_relativeCollisionAccuracy;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects;
  char solverSettings[42];
  float m_unitScale;
  char scaleSettings[16];
  hknpWorldCinfo() throw();
  ~hknpWorldCinfo() throw();
};

struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdBaseDiscriminant> {
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant>(id) {}
};
class __declspec(align(16)) hknpMotionProperties {
public:
  enum FlagsEnum : unsigned;
  unsigned m_isExclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char deactivationAndSolverSettings[56];
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
  hkUlong m_entryAddedSignal, m_entryModifiedSignal, m_entryRemovedSignal;
  struct MotionEntries {
    hkArray<hknpMotionProperties> m_slots;
    const hknpMotionProperties &operator[](hknpMotionPropertiesId id) const {
      return m_slots[id.value()];
    }
  } m_entries;
};
class hknpThreadSafetyCheck {
public:
  char state[64];
};
class bhkMultithreadedSystem {
public:
  char state[48];
  hkThreadPool *pJobThreadPool;
};

class hknpBSWorld;
class hknpShapeTagCodec;
struct hknpEventSignal;
class bhkWorld;
extern void hknpBodyQualityLibrary_initialize(hknpBodyQualityLibrary *self,
                          struct hknpBodyQualityLibraryCinfo const &cinfo) throw();
extern void hknpWorld_setThreadSafetyAccessChecksEnabled(hknpWorld *self, bool enabled) throw();
extern void hknpWorld_setShapeTagCodec(hknpWorld *self, class hknpShapeTagCodec *shapeTagCodec) throw();
extern void *hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_void_hknpWorld_hknpMotionManager_char(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_void_hknpWorld_hknpConstraintManager_char(void *self, void *method, char const *name) throw();
extern struct hknpEventSignal &hknpWorld_getEventSignal_hknpEventType_Enum(hknpWorld *self, int eventType) throw();
extern void *hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(void *self, void *method, char const *name) throw();
extern void hknpBSWorld_registerForSignals(hknpBSWorld *self) throw();
// The caller passes the Boolean result to AcquireMTResources without setting up arguments.
extern bool bhkVisualDebugger_QIsActive() throw();
extern void bhkMultithreadedSystem_AcquireMTResources(bhkMultithreadedSystem *self, bool abLargerSPUBufferSize) throw();
extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpMotionPropertiesLibrary_updateEntry(hknpMotionPropertiesLibrary *self,
                          struct hknpMotionPropertiesId id,
                          class hknpMotionProperties const &motionProperties) throw();
extern void bhkVisualDebugger_AddWorld(class bhkWorld &arWorld) throw();

class __declspec(align(16)) hknpWorld : public hkReferencedObject {
public:
  char managers[0x4c0 - sizeof(hkReferencedObject)];
  char bodyBufferFull[0x30], motionBufferFull[0x50], constraintBufferFull[0x90];
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char dispatchState[0xb8];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpWorld(const hknpWorldCinfo &) throw();
  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    ReadAccess(hknpThreadSafetyCheck &c) : check(c) { hknpThreadSafetyCheck_acquireReadAccess(&check); }
    ~ReadAccess() { hknpThreadSafetyCheck_releaseReadAccess(&check); }
  };
  hknpMotionPropertiesLibrary *getMotionPropertiesLibrary() {
    ReadAccess read(m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    return lib;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    hknpThreadSafetyCheck_acquireWriteAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_acquireReadAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_releaseReadAccess(&m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    hknpThreadSafetyCheck_releaseWriteAccess(&m_threadSafetyCheck);
    return lib;
  }
};

// The constructor returns the lock address. The caller reads the full state
// through that address because the lock word is volatile.
extern volatile BSReadWriteLock &BSReadWriteLock_ctor(BSReadWriteLock *self) throw();
// The map constructor takes the address of the embedded map.
extern void hkMultiMap_ctor_bhkWorld(hkMultiMap<unsigned, unsigned> *self) throw();
extern char BSTScatterTableKernel_deadbeef_141;
struct hknpBodyId;
struct BSTScatterTableDefaultHashPolicy;
template <class Key, class HashPolicy> class BSTSet {
public:
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  const void *sentinel;
  void *heapState, *entries;
  void initialize() {
    capacity = 0;
    freeCount = 0;
    freeIndex = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_141;
    entries = 0;
  }
};
class hknpBSWorld : public hknpWorld {
public:
  void *m_userData;
  BSReadWriteLock WorldLock;
  BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> ActivateBodyPostCollideSet;
  BSSpinLock ActivateBodyPostCollideLock;
  hkMultiMap<unsigned, unsigned> ConstrainedBodyFromBody;
  virtual ~hknpBSWorld();
  hknpBSWorld(const hknpWorldCinfo &info) throw() : hknpWorld(info) {
    BSReadWriteLock_ctor(&WorldLock);
    ActivateBodyPostCollideSet.initialize();
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    // The volatile count requires a read of the initialized lock.
    ActivateBodyPostCollideLock;
    hkMultiMap_ctor_bhkWorld(&ConstrainedBodyFromBody);
    m_userData = 0;
  }
};

class bhkWorld {
public:
  virtual ~bhkWorld();
  unsigned refCount;
  hkRefPtr<hkTaskQueue> spTaskQueue;
  char StepListenerA[24];
  hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
  char managerLocks[24];
  hkVector4f Origin;
  hkRefPtr<hknpBSWorld> spWorldNP;
  // No exception cleanup runs during world construction.
  virtual void Init(const hknpWorldCinfo &) throw();
};

extern __declspec(thread) unsigned etMemContextS_2;
extern hkBlockStreamAllocator *pPersistentStreamAlloc_2, *pStepLocalAlloc_2;
extern hkReferencedObject *BSTSingletonSDMBase_pinstanceS_53;
extern hkRefPtr<hknpBodyQualityLibrary> spBodyQualityLibrary_2;
extern float fGravitySC;
extern hkBool bEnableContactCaching_uValue_str;
extern hknpBodyQualityId CharacterRigidBodyQualityId;
extern bool bEnableThreadSafetyChecks_uValue_str;
extern hknpShapeTagCodec *BSTSingletonSDMBase_pinstanceS_352;
extern bhkMultithreadedSystem *BSTSingletonSDMBase_pinstanceS_90;
extern void onBodyBufferFullSignal_hknpWorld_hknpBodyManager(), onMotionBufferFullSignal_hknpWorld_hknpMotionManager(), onConstarintBufferFullSignal_hknpWorld_hknpConstraintManager(), onBreakableConstraintForceExceeded_hknpEventHandlerInput_hknpEvent();
struct Monitor {
  virtual ~Monitor();
  virtual void begin();
  virtual void end();
  virtual void enter();
  virtual void leave();
  virtual void enable(unsigned, bool);
};
extern Monitor *hkSingleton_hkError_s_instance;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x33; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

// src: PC_PDB_2019 0x141d712c0
void bhkWorld::Init(const hknpWorldCinfo &arhknpWInfo) throw() {
  MemoryContext context;
  hknpWorldCinfo npCinfo;
  npCinfo.m_broadPhaseAabb = arhknpWInfo.m_broadPhaseAabb;
  npCinfo.m_simulationType = 1;
  npCinfo.m_persistentStreamAllocator = pPersistentStreamAlloc_2;
  npCinfo.m_bodyBufferCapacity = 0x5000;
  npCinfo.m_gravity.set(0.f, 0.f, fGravitySC, 0.f);
  npCinfo.m_collisionFilter = BSTSingletonSDMBase_pinstanceS_53;
  npCinfo.m_enableContactCaching = bEnableContactCaching_uValue_str;
  npCinfo.m_leavingBroadPhaseBehavior = arhknpWInfo.m_leavingBroadPhaseBehavior;
  npCinfo.m_broadPhaseConfig.setAndDontIncrementRefCount(new hknpBSBroadPhaseConfig);

  if (!spBodyQualityLibrary_2.val()) {
    spBodyQualityLibrary_2.setAndDontIncrementRefCount(new hknpBodyQualityLibrary);
    hknpBodyQualityLibraryCinfo bqtCinfo;
    bqtCinfo.m_unitScale = npCinfo.m_unitScale;
    bqtCinfo.m_enableContactCaching = npCinfo.m_enableContactCaching;
    bqtCinfo.m_enableWeldingForDefaultObjects = npCinfo.m_enableWeldingForDefaultObjects;
    bqtCinfo.m_enableWeldingForCriticalObjects = npCinfo.m_enableWeldingForCriticalObjects;
    hknpBodyQualityLibrary_initialize(spBodyQualityLibrary_2, bqtCinfo);
    hknpBodyQualityLibrary *library = spBodyQualityLibrary_2;
    hknpBodyQuality quality = library->getQuality(9);
    quality.m_requestedFlags.orWith(0x180);
    library->updateQuality(CharacterRigidBodyQualityId, quality);
  }

  npCinfo.m_qualityLibrary = spBodyQualityLibrary_2;
  hknpBSWorld *world = new hknpBSWorld(npCinfo);
  world->m_userData = this;
  hknpWorld_setThreadSafetyAccessChecksEnabled(world, bEnableThreadSafetyChecks_uValue_str);
  spWorldNP.setAndDontIncrementRefCount(world);
  hknpWorld_setShapeTagCodec(world, BSTSingletonSDMBase_pinstanceS_352);
  hkSignal2_subscribe_void_hknpWorld_hknpBodyManager_char(world->bodyBufferFull, &onBodyBufferFullSignal_hknpWorld_hknpBodyManager,
                "bhkWorld::AnonNS::onBodyBufferFullSignal");
  hkSignal2_subscribe_void_hknpWorld_hknpMotionManager_char(world->motionBufferFull, &onMotionBufferFullSignal_hknpWorld_hknpMotionManager,
                "bhkWorld::AnonNS::onMotionBufferFullSignal");
  hkSignal2_subscribe_void_hknpWorld_hknpConstraintManager_char(world->constraintBufferFull, &onConstarintBufferFullSignal_hknpWorld_hknpConstraintManager,
                "bhkWorld::AnonNS::onConstarintBufferFullSignal");
  hkSignal2_subscribe_void_hknpEventHandlerInput_hknpEvent_char(&hknpWorld_getEventSignal_hknpEventType_Enum(world, 22), &onBreakableConstraintForceExceeded_hknpEventHandlerInput_hknpEvent,
                "bhkWorld::AnonNS::onBreakableConstraintForceExceeded");
  hknpBSWorld_registerForSignals(world);

  spTaskQueue.setAndDontIncrementRefCount(new hkTaskQueue(0));
  bhkMultithreadedSystem *system = BSTSingletonSDMBase_pinstanceS_90;
  bhkMultithreadedSystem_AcquireMTResources(system, bhkVisualDebugger_QIsActive());
  hkThreadPool *pool = BSTSingletonSDMBase_pinstanceS_90->pJobThreadPool;
  spBehaviorInterface.setAndDontIncrementRefCount(
      new hkbnpPhysicsInterface(world, spTaskQueue, pool, pStepLocalAlloc_2));

  hkSingleton_hkError_s_instance->enable(0x49d11cab, false);
  hknpMotionProperties newKeyframe =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(2)];
  newKeyframe.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(2),
                newKeyframe);
  hknpMotionProperties newStatic =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(0)];
  newStatic.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(0),
                newStatic);
  hkSingleton_hkError_s_instance->enable(0x49d11cab, true);
  bhkVisualDebugger_AddWorld(*this);
}
}   // namespace ns_bhkWorld_Init

// @f4 0x141d71b20
namespace ns_bhkWorld_DoObjects {
struct NiRTTI;
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

class bhkNPCollisionObject;
namespace bhkWorldNS {
    struct ObjectRecData;
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

class bhkWorld {
public:
    static bool DoObjects(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                          bhkWorldNS::ObjectCallback callback);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d71b20
bool bhkWorld::DoObjects(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                         bhkWorldNS::ObjectCallback callback)
{
    if (object && BSXFlags::GetFlags(object, BSXFlags::kHavok)) {
        DoObjectRec(object, data, callback);
        return true;
    }
    return false;
}
}   // namespace ns_bhkWorld_DoObjects

// @f4 0x141d71b90
namespace ns_bhkWorld_DoObjectRec {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* node);

// The child array a node exposes.
// src: reasoned name
struct KidsArray {
    char pad0[0x128];
    void** items;  // +0x128
    char pad130[2];
    uint16_t count;  // +0x132
};

// One node of the tree.
// src: reasoned name
struct Node {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual KidsArray* Children();  // vtable slot 4 (+0x20)
    char pad8[0x100];
    volatile uint64_t flags;  // +0x108
};

// The argument passed down the walk.
// src: reasoned name
struct WalkArg {
    char pad0[8];
    uint32_t mode;  // +0x08
    char padc[0x38 - 0xc];
    uint8_t deep;  // +0x38
};

typedef void (*WalkCallback)(void* value, WalkArg* arg);

// Walks the node, its payload and its children recursively.
// src: reasoned name
void WalkTree(Node* node, WalkArg* arg, WalkCallback callback)
{
    if (node == NULL)
        return;
    void* value = bhkNPCollisionObject_GetbhkNPCollisionObject(node);
    if (arg->mode == 0) {
        uint64_t flags = node->flags;
        flags &= ~0x10ULL;
        flags |= 6;
        node->flags = flags;
    }
    if (value != NULL)
        callback(value, arg);
    if (arg->deep != 0) {
        KidsArray* kids = node->Children();
        if (kids != NULL) {
            for (uint32_t i = 0; i < kids->count; ++i)
                WalkTree(static_cast<Node*>(kids->items[i]), arg, callback);
        }
    }
}
}   // namespace ns_bhkWorld_DoObjectRec

// @f4 0x141d71de0
namespace ns_bhkWorld_RemoveObject {
class Node {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    void* unk08;
    void* unk10;
    unsigned short flags;  // 18
};

// src: reasoned; sets flag 0x80 and runs vtable slot 47, when there is a node. Name unknown.
void bhkWorld_RemoveObject(Node* node)
{
    if (node) {
        node->flags |= 0x80;
        node->Slot47();
    }
}
}   // namespace ns_bhkWorld_RemoveObject

// @f4 0x141d71e00
namespace ns_bhkWorld_NI2HKObject {
// Sets bit 0x40 of the 16-bit flag word at +0x18 of the object.
void bhkWorld_NI2HKObject(void *object)
{
    *(unsigned short *)((char *)object + 0x18) |= 0x40;
}
}   // namespace ns_bhkWorld_NI2HKObject

// @f4 0x141d71e10
namespace ns_bhkWorld_EnableObject {
// Does nothing (an empty override or callback).
void bhkWorld_EnableObject()
{
}
}   // namespace ns_bhkWorld_EnableObject

// @f4 0x141d71e20
namespace ns_bhkWorld_DismemberedLimbObject {
struct Node {
    char unk00[0x18];
    unsigned short flags;  // 18
};

struct Source {
    char unk00[0x10];
    int enabled;  // 10
};

// src: reasoned; copies the source enabled state into flag 0x800. Name unknown.
void bhkWorld_DismemberedLimbObject(Node* node, const Source* source)
{
    if (source->enabled) {
        node->flags |= 0x800;
        return;
    }
    node->flags &= 0xf7ff;
}
}   // namespace ns_bhkWorld_DismemberedLimbObject

// @f4 0x141d71e40
namespace ns_bhkWorld_KillHavokOnObject {
struct Cls {
    uint8_t unk00[0x10];
    void* ptr10;
};

struct Ref {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
    void* owner;
};

extern "C" void bhkWorld_KillHavokOnObject(Cls* self)
{
    void* p = self->ptr10;
    if (p == nullptr) {
        return;
    }
    Ref* r = *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r != nullptr) {
        *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100) = nullptr;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(__fastcall*)(Ref*)>(vt[1])(r);
        }
    }
    Ref* r2 = *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r2 == nullptr) {
        return;
    }
    if (r2->owner == p) {
        return;
    }
    void** vt2 = *reinterpret_cast<void***>(r2);
    reinterpret_cast<void(__fastcall*)(Ref*, void*)>(vt2[0x28])(r2, p);
}
}   // namespace ns_bhkWorld_KillHavokOnObject

// @f4 0x141d71eb0
namespace ns_bhkWorld_SetMotionOnObject {
// Argument block read by the forwarder; only the field at 0x10 is used here.
struct ForwardedParam {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
};

void bhkNPCollisionObject_SetMotionType(void* target, uint32_t value);

// Forwards the field at 0x10 of the second argument to the handler.
void bhkWorld_SetMotionOnObject(void* target, ForwardedParam* param) {
    bhkNPCollisionObject_SetMotionType(target, param->unk10);
}
}   // namespace ns_bhkWorld_SetMotionOnObject

// @f4 0x141d71ec0
namespace ns_bhkWorld_GroupObject {
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" void bhkWorld_GroupObject(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    uint32_t local;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &local);
    uint16_t lo = static_cast<uint16_t>(local);
    uint32_t hi = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arg) + 0x10);
    uint32_t value = (hi << 16) | lo;
    local = value;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, value);
}
}   // namespace ns_bhkWorld_GroupObject

// @f4 0x141d71f10
namespace ns_bhkWorld_QActiveObject {
bool bhkNPCollisionObject_IsActive(void* a, void* b);

struct State {
    char unk00[0x10];
    int count;      // 10
    char unk14[0x24];
    bool pending;   // 38
};

// src: reasoned; on bhkNPCollisionObject_IsActive success, counts the state and clears its pending flag. Name unknown.
void bhkWorld_QActiveObject(void* a, State* state)
{
    if (bhkNPCollisionObject_IsActive(a, state)) {
        ++state->count;
        state->pending = false;
    }
}
}   // namespace ns_bhkWorld_QActiveObject

// @f4 0x141d71f40
namespace ns_bhkWorld_ActivateObject {
extern "C" void* bhkNPCollisionObject_AccessWorld(void* self);
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" void hknpBSWorld_activateBody(void* self, uint32_t value);

extern "C" void bhkWorld_ActivateObject(void* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = bhkNPCollisionObject_AccessWorld(self);
    if (p == nullptr) {
        return;
    }
    void* out;
    void* r = bhkNPCollisionObject_GetBodyId(self, &out);
    void* q = bhkNPCollisionObject_AccessWorld(self);
    hknpBSWorld_activateBody(q, *reinterpret_cast<uint32_t*>(r));
}
}   // namespace ns_bhkWorld_ActivateObject

// @f4 0x141d71f90
namespace ns_bhkWorld_DoEnableCollision {
struct PhysicsObject;

struct PhysicsDispatch
{
    void* inheritedMethods[48];
    void (*setFlags)(PhysicsObject* object, uint32_t flags);
};

struct PhysicsObject
{
    PhysicsDispatch* dispatch;
};

struct ShapeState
{
    void* body;
    void* shape;
    uint32_t activeCount;
};

uint32_t* bhkNPCollisionObject_GetCollisionFilterInfo(PhysicsObject* object, uint32_t* flags);

void bhkWorld_DoEnableCollision(PhysicsObject* object, const ShapeState* shapeState)
{
    if (object)
    {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(object, &flags);
        const uint32_t inactiveFlag = 1u << 14;
        if (!shapeState->activeCount)
            flags |= inactiveFlag;
        else
            flags &= ~inactiveFlag;
        object->dispatch->setFlags(object, flags);
    }
}
}   // namespace ns_bhkWorld_DoEnableCollision

// @f4 0x141d71ff0
namespace ns_bhkWorld_SaveSnapshot {
struct Object;
struct Localm158;
struct Local8;
struct Result1;

struct Object
{
	char pad00[0x60];
	unsigned __int64 u60;
};

struct Localm158
{
	char pad00[0x150];
};

struct Local8
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

void hknpWorldSnapshot_ctor_hknpWorld(void*, unsigned __int64);
Result1* hknpWorldSnapshot_save_char(void*, void*, unsigned __int64);
void hknpWorldSnapshot_dtor(void*);

unsigned char bhkWorld_SaveSnapshot(Object* apThis, unsigned __int64 auiArg1)
{
	Localm158 kLocalm158;
	Local8 kLocal8;
	unsigned __int64 v0 = apThis->u60;
	if (v0)
	{
	hknpWorldSnapshot_ctor_hknpWorld(&kLocalm158, v0);
	Result1* r1 = hknpWorldSnapshot_save_char(&kLocalm158, &kLocal8, auiArg1);
	unsigned char v1 = !r1->u0;
	hknpWorldSnapshot_dtor(&kLocalm158);
	return (unsigned char)v1;
	}
	return 0;
}
}   // namespace ns_bhkWorld_SaveSnapshot
