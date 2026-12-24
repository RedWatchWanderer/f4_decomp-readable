// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141d6e3b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_bhkWorld_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

extern volatile long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects
extern unsigned int bhkWorld_iCount;    // live bhkWorld count

class NiRefObject {
public:
    NiRefObject();
    virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
    unsigned char pad_000c[0x4];
};

class NiObject : public NiRefObject {
public:
    virtual ~NiObject() {}
};

class hkTaskQueue : public hkReferencedObject {};
class hkbnpPhysicsInterface : public hkReferencedObject {};
class hclBSWorld : public hkReferencedObject {};

class hkSignal {
public:
    void unsubscribeAll(void* apObject);

    void* m_subscriptions;
};

class hknpBSWorld : public hkReferencedObject {
public:
    char pad10[0x4d8 - 0x10];
    hkSignal kSignal4d8;
    hkSignal kSignal4e0;
    char pad4e8[0x6d0 - 0x4e8];
    void* m_userData;
};

class bhkIWorldStepListener;

class BSReadWriteLock {
public:
    uint32_t uiWriterThread;
    volatile long iLock;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class bhkCharProxyManager {
public:
    virtual ~bhkCharProxyManager();
    char pad08[0x70 - 8];
};

class bhkCharRigidBodyManager {
public:
    virtual ~bhkCharRigidBodyManager();
    char pad08[0x70 - 8];
};

class bhkTrapListener;

class bhkWorld;
void bhkVisualDebugger_RemoveWorld(bhkWorld* apWorld);

class bhkWorld : public NiObject {
public:
    virtual ~bhkWorld();

    hkRefPtr<hkTaskQueue> spTaskQueue;                      // 0x10
    BSTArray<bhkIWorldStepListener*> StepListenerA;         // 0x18
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;    // 0x30
    BSReadWriteLock CharProxyManagerLock;                   // 0x38
    BSReadWriteLock CharRigidBodyManagerLock;               // 0x40
    BSReadWriteLock StepListenerALock;                      // 0x48
    float Origin[4];                                        // 0x50
    hkRefPtr<hknpBSWorld> spWorldNP;                        // 0x60
    bhkCharProxyManager CharProxyManager;                   // 0x68
    bhkCharRigidBodyManager CharRigidBodyManager;           // 0xd8
    hkRefPtr<hclBSWorld> spClothWorld;                      // 0x148
    char* pClothStepBuffer;                                 // 0x150
    int iClothStepBufferSize;                               // 0x158
    int eAdditionMode;                                      // 0x15c
    bhkTrapListener* pTrapListener;                         // 0x160
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d6e3b0
bhkWorld::~bhkWorld()
{
    --bhkWorld_iCount;
    MemoryContextScope kContext(0x33);
    bhkVisualDebugger_RemoveWorld(this);
    if (pTrapListener) {
        spWorldNP->kSignal4d8.unsubscribeAll(pTrapListener);
        spWorldNP->kSignal4e0.unsubscribeAll(pTrapListener);
    }
    hkRefPtr<hknpBSWorld> spWorld = spWorldNP;
    spWorldNP = 0;
    if (spWorld)
        spWorld->m_userData = 0;
    char* pBuffer = pClothStepBuffer;
    if (pBuffer)
        hkMemoryRouter::alignedFree(hkMemoryRouter::getInstance().heap(), pBuffer);
}
}   // namespace ns_bhkWorld_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x141d70240
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("ReleaseDefaultShape")
#pragma push_macro("SetMemorySystemInstance")
#pragma push_macro("TheadLocalColObjDeferredReleaseA")
#pragma push_macro("backfaceCollisionModifier")
#pragma push_macro("bipedOrientationController")
#pragma push_macro("clothJobs")
#pragma push_macro("collisionFilter")
#pragma push_macro("multithreadedSystem")
#pragma push_macro("pPersistentStreamAlloc")
#pragma push_macro("pStepLocalAlloc")
#pragma push_macro("pmemSysS")
#pragma push_macro("shapeCodec")
#pragma push_macro("spBodyQualityLibrary")
#pragma push_macro("threadMemoryContext")
#pragma push_macro("windListenerCount")
#pragma push_macro("windListeners")
namespace ns_bhkWorld_QuitSystem {
#define BSTARRAY_SPECIAL_MEMBERS

class bhkWorld {
public:
  static void QuitSystem();
};
class bhkNPCollisionObject : public NiRefObject {};
template <class T> class NiPointer {
public:
  T *m_pObject;
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  __forceinline void Clear() {
    T *items = static_cast<T *>(this->data);
    if (items) {
      for (unsigned i = 0, count = size; i < count; ++i, ++items)
        items->~T();
      this->Deallocate();
      size = 0;
    }
  }
  __forceinline ~BSTArray() { Clear(); }
};
class WindListener : public hkReferencedObject {};
class hknpBodyQualityLibrary : public hkReferencedObject {};
class hkBlockStreamAllocator : public hkReferencedObject {};
class bhkMultithreadedSystem {
public:
  ~bhkMultithreadedSystem();
};
class hknpBackfaceCollisionModifier {
public:
  virtual ~hknpBackfaceCollisionModifier();
};
class hknpBSShapeCodec {
public:
  virtual ~hknpBSShapeCodec();
};
class bhkBipedOrientationController {
public:
  virtual ~bhkBipedOrientationController();
};
class bhkCollisionFilter {
public:
  virtual ~bhkCollisionFilter();
};
class hkMemorySystem {
public:
  virtual ~hkMemorySystem();
  virtual void mainInit();
  virtual hkResult mainQuit(int flags);
};
struct ClothJob {
  char jobHeader[0x20];
  hkReferencedObject *cloth;
  char jobData[0x18];
};

#define windListeners bhkWorld_WindActionPoolA
#define windListenerCount bhkWorld_uiactionPoolSize
#define TheadLocalColObjDeferredReleaseA TheadLocalColObjDeferredReleaseA_2
#define spBodyQualityLibrary spBodyQualityLibrary_2
#define backfaceCollisionModifier BSTSingletonSDMBase_pinstanceS_67
#define shapeCodec BSTSingletonSDMBase_pinstanceS_352
#define bipedOrientationController BSTSingletonSDMBase_pinstanceS_351
#define multithreadedSystem BSTSingletonSDMBase_pinstanceS_90
#define collisionFilter BSTSingletonSDMBase_pinstanceS_53
#define clothJobs BSClothJobs_ClothJobA
#define pPersistentStreamAlloc pPersistentStreamAlloc_2
#define pStepLocalAlloc pStepLocalAlloc_2
#define pmemSysS pmemSysS_bhkWorld
#define threadMemoryContext etMemContextS_2

extern BSTArray<hkRefPtr<WindListener>> windListeners;
extern unsigned windListenerCount;
extern BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>>>
    TheadLocalColObjDeferredReleaseA;
extern hkRefPtr<hknpBodyQualityLibrary> spBodyQualityLibrary;
extern hknpBackfaceCollisionModifier *backfaceCollisionModifier;
extern hknpBSShapeCodec *shapeCodec;
extern bhkBipedOrientationController *bipedOrientationController;
extern bhkMultithreadedSystem *multithreadedSystem;
extern bhkCollisionFilter *collisionFilter;
extern hkArray<ClothJob> clothJobs;
extern hkBlockStreamAllocator *pPersistentStreamAlloc, *pStepLocalAlloc;
extern hkMemorySystem *pmemSysS;
extern __declspec(thread) unsigned threadMemoryContext;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned next) : previous(threadMemoryContext) {
    threadMemoryContext = next;
  }
  ~MemoryContext() { threadMemoryContext = previous; }
};
template <class T> void DestroySingleton(T *&instance) {
  if (instance) {
    instance->~T();
    instance = 0;
  }
}
namespace BSConnectPoint {
void UnregisterLoaders();
}
class bhkCharacterControllerCinfo {
public:
  static void ReleaseDefaultManager();
};
#define ReleaseDefaultShape bhkCharacterControllerCinfo_ReleaseDefaultShape
extern void ReleaseDefaultShape();
namespace bhkCollisionQuery {
void KillSDM();
}
class bhkCharacterController {
public:
  static void KillSDM();
};
extern void bhkVisualDebugger_KillSDM();
namespace hkBaseSystem {
hkResult quit();
}
#define SetMemorySystemInstance hkMemorySystem_replaceInstance
extern void SetMemorySystemInstance(hkMemorySystem *system);

// src: PC_PDB_2019 0x141d70240
void bhkWorld::QuitSystem() {
  MemoryContext context(0x33);
  windListeners.Clear();
  windListenerCount = 0;
  TheadLocalColObjDeferredReleaseA.Clear();
  spBodyQualityLibrary = 0;
  BSConnectPoint::UnregisterLoaders();
  bhkCharacterControllerCinfo::ReleaseDefaultManager();
  ReleaseDefaultShape();
  DestroySingleton(backfaceCollisionModifier);
  DestroySingleton(shapeCodec);
  bhkCollisionQuery::KillSDM();
  bhkCharacterController::KillSDM();
  bhkVisualDebugger_KillSDM();
  DestroySingleton(bipedOrientationController);
  DestroySingleton(multithreadedSystem);
  DestroySingleton(collisionFilter);
  clothJobs.clearAndDeallocate();
  if (pPersistentStreamAlloc)
    pPersistentStreamAlloc->removeReference();
  if (pStepLocalAlloc)
    pStepLocalAlloc->removeReference();
  hkBaseSystem::quit();
  pmemSysS->mainQuit(3);
  pmemSysS->~hkMemorySystem();
  pmemSysS = 0;
  SetMemorySystemInstance(0);
}
}   // namespace ns_bhkWorld_QuitSystem
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("ReleaseDefaultShape")
#pragma pop_macro("SetMemorySystemInstance")
#pragma pop_macro("TheadLocalColObjDeferredReleaseA")
#pragma pop_macro("backfaceCollisionModifier")
#pragma pop_macro("bipedOrientationController")
#pragma pop_macro("clothJobs")
#pragma pop_macro("collisionFilter")
#pragma pop_macro("multithreadedSystem")
#pragma pop_macro("pPersistentStreamAlloc")
#pragma pop_macro("pStepLocalAlloc")
#pragma pop_macro("pmemSysS")
#pragma pop_macro("shapeCodec")
#pragma pop_macro("spBodyQualityLibrary")
#pragma pop_macro("threadMemoryContext")
#pragma pop_macro("windListenerCount")
#pragma pop_macro("windListeners")
