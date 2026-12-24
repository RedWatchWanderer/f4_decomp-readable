// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x141d6d400
namespace ns_hknpBSWorld_clearBodyProperty {

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_pad_0000[8];
};

struct hknpBodyId
{
    unsigned int m_value;
};

class hknpBodyManager
{
public:
    void clearProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[16];
};

class hknpWorld
{
public:
    unsigned char m_pad_0000[0x010];                        // +0x000
    hknpBodyManager m_bodyManager;                          // +0x010
    unsigned char m_pad_0020[0x690 - 0x020];                // +0x020
    hknpThreadSafetyCheck m_threadSafetyCheck;              // +0x690
};

namespace
{
class WriteAccess
{
public:
    WriteAccess(hknpThreadSafetyCheck& rCheck) : m_rCheck(rCheck) { m_rCheck.acquireWriteAccess(); }
    ~WriteAccess() { m_rCheck.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_rCheck;
};
}

class hknpBSWorld : public hknpWorld
{
public:
    void clearBodyProperty(hknpBodyId bodyId, unsigned short key);

    unsigned char m_pad_0000[0x6D0];                        // +0x6D0
};

// src: PC_PDB_2019 0x141d6d400
void hknpBSWorld::clearBodyProperty(hknpBodyId bodyId, unsigned short key)
{
    WriteAccess kAccess(m_threadSafetyCheck);

    m_bodyManager.clearProperty(bodyId, key);
}
}   // namespace ns_hknpBSWorld_clearBodyProperty

// @f4 0x141d6d530
namespace ns_hknpBSWorld_setBodyStatic {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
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

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace ns_hknpBSWorld_setBodyStatic

// @f4 0x141d70b30
namespace ns_bhkWorld_AddObjectsAndMoveController {
extern "C" __declspec(thread) uint32_t etMemContextS_2;
extern "C" __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class NiObjectNET;
class NiAVObject;
class bhkWorld;
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char pad[0x18];
    int iFlags;
};

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

private:
    unsigned int uiOwner;
    unsigned int uiCount;
};

class hknpBSWorld
{
public:
    char pad[0x6d8];
    BSReadWriteLock WorldLock;
};

class bhkWorld
{
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot);

    char pad[0x60];
    hknpBSWorld* spWorldNP;
};

struct NPCollisionObjectVTable
{
    void* pInheritedMethods[46];
    void (*AddToWorld)(bhkNPCollisionObject*, bhkWorld&);
};

class bhkNPCollisionObject
{
public:
    void AddToWorld(bhkWorld& arWorld)
    {
        pVTable->AddToWorld(this, arWorld);
    }

private:
    const NPCollisionObjectVTable* pVTable;
};

class BSMemoryContextScope
{
public:
    explicit BSMemoryContextScope(uint32_t auiContext) : uiOldContext(etMemContextS_2)
    {
        etMemContextS_2 = auiContext;
    }

    ~BSMemoryContextScope() { etMemContextS_2 = uiOldContext; }

private:
    uint32_t uiOldContext;
};

class bhkWorldWriteLocker
{
public:
    explicit bhkWorldWriteLocker(hknpBSWorld* apWorld) : pWorld(apWorld), eMode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
                pWorld->WorldLock.LockForWrite();
        }
        else
        {
            pWorld = 0;
            eMode = None;
        }
    }

    ~bhkWorldWriteLocker()
    {
        if (pWorld)
        {
            if (eMode == Read)
                pWorld->WorldLock.UnlockRead();
            else
                pWorld->WorldLock.UnlockWrite();
        }
    }

private:
    enum Mode { Read, Write, None };
    hknpBSWorld* pWorld;
    Mode eMode;
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

private:
    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

public:
    struct iterator
    {
        iterator(T* apCurrent, Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        iterator& operator++()
        {
            T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }

        T& operator*() const { return *pCurrent; }
        T* pCurrent;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pTail(0), pFree(0), pEnd(0), pBegin(0), uiSize(0) {}
    ~BSTObjectArena();

    __forceinline iterator end() const
    {
        T* p = pEnd;
        if (pTail && p >= pTail->aItems + N && pTail->pNext)
            p = pTail->pNext->aItems;
        return iterator(p, 0);
    }

    __forceinline iterator begin() const
    {
        return pBegin == pEnd ? end() : iterator(pHead ? pBegin : 0, pHead);
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pTail;
    Page* pFree;
    T* pEnd;
    T* pBegin;
    unsigned int uiSize;
};

typedef BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> CollisionObjectArena;

struct MoveControllerVisitor
{
    CollisionObjectArena& colObjA;
    bhkWorld* pWorld;
    unsigned int& objectGroup;
    bool& firstColObject;
    NiAVObject*& pRoot;
};

extern "C" int BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(NiAVObject* apRoot, const MoveControllerVisitor& arVisitor);

// src: PC_PDB_2019 0x141d70b30
bool bhkWorld::AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot)
{
    BSMemoryContextScope context(0x36);
    if (apObject && apRoot)
    {
        BSXFlags* pFlags = BSXFlags::Find(reinterpret_cast<NiObjectNET*>(apRoot));
        const int iAdd = pFlags ? pFlags->iFlags & 2 : 0;
        if (iAdd)
        {
            bhkWorldWriteLocker worldLock(spWorldNP);
            bool firstColObject = true;
            unsigned int objectGroup = 0;
            CollisionObjectArena colObjA;
            MoveControllerVisitor visitor = { colObjA, this, objectGroup, firstColObject, apRoot };
            BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(apRoot, visitor);

            for (bhkNPCollisionObject* pCollision : colObjA)
                pCollision->AddToWorld(*this);
        }
    }
    return false;
}
}   // namespace ns_bhkWorld_AddObjectsAndMoveController

// @f4 0x141d71c50
namespace ns_bhkWorld_AddObject {
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;  // set while this thread already holds the physics world
extern bool bhkWorld_bInitGroupDuringAdd;

class BSReadWriteLock {
public:
  void LockForWrite();
  void UnlockRead();
  void UnlockWrite();
  unsigned int uiWriterThread;
  volatile long iLock;
};

class CFilter {
public:
  ~CFilter() {}
  unsigned int GetSystemGroup() const { return filter >> 16; }
  unsigned int GetLayer() const { return filter & 0x7f; }
  void SetSystemGroup(unsigned int auiGroup) { filter = (auiGroup << 16) | (filter & 0xffff); }
  unsigned int filter;
};

class bhkCollisionFilter {
public:
  char pad00[0x1c];
  unsigned int uiNextFreeSystemGroup;
  char pad20[0xa0 - 0x20];
  unsigned int LayerSystemGroupA[128];
  unsigned int GetNewSystemGroup() {
    uiNextFreeSystemGroup = (uiNextFreeSystemGroup + 1) & 0xffff;
    if (uiNextFreeSystemGroup == 0)
      uiNextFreeSystemGroup = 10;
    return uiNextFreeSystemGroup;
  }
};
extern bhkCollisionFilter *BSTSingletonSDMBase_pinstanceS_53;

class hknpBSWorld {
public:
  char pad[0x6d8];
  BSReadWriteLock WorldLock;
};

class bhkWorld;
class bhkNPCollisionObject;

namespace bhkWorldNS {
class IObjectFilter {
public:
  virtual bool Accept(bhkNPCollisionObject *apCollision);
};
struct ObjectRecData {
  bhkWorld *pWorld;
  void *pUnk08;
  unsigned int bAdded : 1;
  unsigned int uiPad14;
  unsigned int uiSystemGroup;
  unsigned int uiPad1c;
  int iCount;
  unsigned int uiPad24;
  void *pUnk28;
  IObjectFilter *pFilter;
};
}

class bhkWorld : public NiObject {
public:
  char pad10[0x60 - 0x10];
  hknpBSWorld *spWorldNP;
  char pad68[0x180 - 0x68];
  static void AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData);
};

class bhkWorldLock {
public:
  enum { READ, WRITE, NONE };
  bhkWorldLock(bhkWorld *apWorld) : pWorld(0), eType(WRITE) {
    if (!bhkAutoWorldMark_UseEmptyMarks) {
      if (apWorld) {
        pWorld = apWorld->spWorldNP;
        if (pWorld)
          pWorld->WorldLock.LockForWrite();
      }
    } else {
      eType = NONE;
    }
  }
  ~bhkWorldLock() {
    if (pWorld) {
      if (eType == READ)
        pWorld->WorldLock.UnlockRead();
      else
        pWorld->WorldLock.UnlockWrite();
    }
  }
  hknpBSWorld *pWorld;
  int eType;
};

template <class T, class Owner> class NiTFlags {
public:
  void SetBit(T aMask, bool abVal) {
    if (abVal)
      uFlags |= aMask;
    else
      uFlags &= ~aMask;
  }
  T uFlags;
};

class bhkNPCollisionObject {
public:
  virtual ~bhkNPCollisionObject();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual void v05();
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void v0a();
  virtual void v0b();
  virtual void v0c();
  virtual void v0d();
  virtual void v0e();
  virtual void v0f();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v1a();
  virtual void v1b();
  virtual void v1c();
  virtual void v1d();
  virtual void v1e();
  virtual void v1f();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v2a();
  virtual void v2b();
  virtual void LockMotionImpl();
  virtual void CreateInstance(bhkWorld &arWorld);
  virtual void AddToWorld(bhkWorld &arWorld);
  virtual void RemoveFromWorld();
  virtual bool SetCollisionFilterInfo(CFilter aFilterInfo);
  CFilter GetCollisionFilterInfo() const;
  unsigned int uiRefCount;
  char pad0c[0x18 - 0x0c];
  NiTFlags<unsigned short, bhkNPCollisionObject> flags;
  void SetKeyframed(bool abKeyframed) {
    flags.SetBit(4, abKeyframed);
    if (abKeyframed)
      flags.SetBit(8, true);
  }
};

// src: PC_PDB_2019 0x141d71c50
void bhkWorld::AddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
  apCollision->SetKeyframed(arData.bAdded);
  bool bnotify = !arData.pFilter || arData.pFilter->Accept(apCollision);
  if (bnotify) {
    hknpBSWorld *pworldNP = arData.pWorld ? arData.pWorld->spWorldNP : 0;
    bhkWorldLock lock(arData.pWorld);
    if (pworldNP) {
      apCollision->CreateInstance(*arData.pWorld);
      apCollision->AddToWorld(*arData.pWorld);
      if (bhkWorld_bInitGroupDuringAdd) {
        CFilter ifilter = apCollision->GetCollisionFilterInfo();
        unsigned int uiGroup = ifilter.GetSystemGroup();
        if (!arData.uiSystemGroup) {
          if (!uiGroup) {
            uiGroup = BSTSingletonSDMBase_pinstanceS_53->LayerSystemGroupA[ifilter.GetLayer()];
            if (!uiGroup)
              uiGroup = BSTSingletonSDMBase_pinstanceS_53->GetNewSystemGroup();
          }
          arData.uiSystemGroup = uiGroup;
        }
        ifilter.SetSystemGroup(arData.uiSystemGroup);
        apCollision->SetCollisionFilterInfo(ifilter);
      }
    }
  }
  arData.bAdded = 0;
  ++arData.iCount;
}
}   // namespace ns_bhkWorld_AddObject

// @f4 0x141d78870
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor {
// Destroys the three deferred-command arrays of one thread: each array gives its block back to its allocator, then
// its base and its allocator are destroyed (the last of them called in tail position).

// The heap block of a BSTArray over a 16-byte aligned allocator.  src: PDB 1.10.155 (type and member layout)
class BSTAlignedHeapArrayAllocatorBase
{
public:
    void*    pBuffer;
    uint32_t iAllocSize;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(BSTAlignedHeapArrayAllocatorBase* allocator);   // BSTAlignedHeapArrayAllocatorBase::Deallocate (src: PDB 1.10.155)
void BSTAlignedHeapArrayAllocatorBase_dtor(BSTAlignedHeapArrayAllocatorBase* allocator);   // its destructor (src: PDB 1.10.155)
void BSTArrayBase_dtor(BSTArrayBase* base);                            // BSTArrayBase's destructor (src: PDB 1.10.155)

// A BSTArray over the aligned allocator; only its teardown is modelled.
struct AlignedHeapArray
{
    ~AlignedHeapArray()
    {
        if (allocator.pBuffer)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTAlignedHeapArrayAllocatorBase_dtor(&allocator);
    }

    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

// src: PDB 1.10.155 (class names, member names and layout)
class bhkCharRigidBodyManager
{
public:
    struct ThreadLocalCharRBDeferredCmds
    {
        ~ThreadLocalCharRBDeferredCmds();

        AlignedHeapArray SetCharRBLinVelCmdA;
        AlignedHeapArray AddConstraintImmCmdA;
        AlignedHeapArray HandleBumpedCharacterCmdA;
    };
};

// src: PDB 1.10.155 (function name)
bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds::~ThreadLocalCharRBDeferredCmds()
{
}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor

// @f4 0x141d7a2e0
namespace ns_BSTArray_Add_bhkWorld {
// src: PDB 1.10.155

extern "C" void DeferredPhysicsWorld_Command_ctor(void* dst, void* src);

struct DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand {};
    template <class T>
    struct Command {
        uint8_t unk00[0x40];
        __forceinline Command(Command&& o) { DeferredPhysicsWorld_Command_ctor(this, &o); }
    };
};

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator {
public:
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };
};

extern "C" void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
extern "C" void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct LocalFunctor {
    void* vftable;
    BSTAlignedHeapArrayAllocator<16>::Allocator* allocator;
    __forceinline LocalFunctor(BSTAlignedHeapArrayAllocator<16>::Allocator* a) : vftable(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable), allocator(a) {}
    __forceinline ~LocalFunctor() { vftable = BSTArrayBase_IAllocatorFunctor_vftable; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& item);
};

template <>
uint32_t BSTArray<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(
    DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&& item) {
    uint32_t idx;
    {
        LocalFunctor func(this);
        idx = AddUninitialized(*reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&func), capacity, sizeof(DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>));
    }
    ::new (static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>*>(data) + idx) DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>(
        static_cast<DeferredPhysicsWorld::Command<DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand>&&>(item));
    return idx;
}
}   // namespace ns_BSTArray_Add_bhkWorld

// @f4 0x142bffdb0
namespace ns_atexit_fHavokWindMultiplier {
// src: PC_PDB_2019 0x142af7720: fHavokWindMultiplier. One definition, two functions: its dynamic initializer 0x142af7720 and its atexit
// destructor 0x142bffdb0.
SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
}   // namespace ns_atexit_fHavokWindMultiplier

// @f4 0x142bffdf0
namespace ns_atexit_fMaxRandomDelay {
// src: PC_PDB_2019 0x142af7790: fMaxRandomDelay. One definition, two functions: its dynamic initializer 0x142af7790 and its atexit
// destructor 0x142bffdf0.
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);
}   // namespace ns_atexit_fMaxRandomDelay

// @f4 0x142bffe30
namespace ns_atexit_fMaxWindActionTimingDifference {
// src: PC_PDB_2019 0x142af7800: fMaxWindActionTimingDifference. One definition, two functions: its dynamic initializer 0x142af7800 and its atexit
// destructor 0x142bffe30.
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
}   // namespace ns_atexit_fMaxWindActionTimingDifference
