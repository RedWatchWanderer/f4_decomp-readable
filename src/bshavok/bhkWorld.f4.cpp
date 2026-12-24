// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "Setting.h"
#include <new>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x141d6c590
namespace ns_hclBSWorld_AddClothInstances {
// hclBSWorld::AddClothInstances: adds every cloth instance the world does not hold yet, under the world's write lock.

class hclClothInstance;

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

class hclWorld : public hkReferencedObject
{
public:
    void addClothInstance(hclClothInstance* apInstance);

    hkArray<hclClothInstance*> m_clothInstances;     // 10
};

class hclBSWorld : public hclWorld
{
public:
    void AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA);

    BSReadWriteLock& QWorldLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0xa0); }
};

// src: PC_PDB_2019 0x141d6c590
void hclBSWorld::AddClothInstances(const BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>& arClothInstanceA)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLock(QWorldLock());
    typedef BSTArray<hkRefPtr<hclClothInstance>, BSTArrayHeapAllocator>::const_iterator It;
    for (It it = arClothInstanceA.begin(), itEnd = arClothInstanceA.end(); it != itEnd; ++it)
    {
        hclClothInstance* pInstance = *it;
        if (m_clothInstances.indexOf(pInstance) == -1)
            addClothInstance(pInstance);
    }
}
}   // namespace ns_hclBSWorld_AddClothInstances

// @f4 0x141d6c840
namespace ns_hknpBSWorld_ProcessDeferredCommands {
struct hknpBodyId {
    int value;
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
    unsigned char accessState[64];
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned char collisionAndMotionData[76];
};
namespace hknpActivationBehavior {
enum Enum : int;
}
class hknpWorld : public hkReferencedObject {
  public:
    hknpWorld *bodyManagerWorld;
    class hknpMotionManager *bodyManagerMotions;
    hkArray<hknpBody> m_bodies;
    unsigned char managersAndSimulation[0x660];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyTransform(hknpBodyId bodyId, const hkTransformf &transform,
                          hknpActivationBehavior::Enum activationBehavior);
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f &linearVelocity, const hkVector4f &angularVelocity);
    void setBodyMass(hknpBodyId bodyId, float massOrNegativeDensity);
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f &position,
                         hknpActivationBehavior::Enum activationBehavior);

    struct ReadAccess {
        hknpThreadSafetyCheck &check;
        ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
        ~ReadAccess() { check.releaseReadAccess(); }
    };
    __forceinline hkBool32 isBodyValid(hknpBodyId id) {
        ReadAccess access(m_threadSafetyCheck);
        hkBool32 valid = id.value != 0x7fffffff &&
                         static_cast<unsigned>(id.value) < static_cast<unsigned>(m_bodies.getCapacity()) &&
                         (m_bodies[id.value].m_flags & 3) != 0;
        return valid;
    }
};
class hknpBSWorld : public hknpWorld {
  public:
    void *m_userData;
    BSReadWriteLock WorldLock;
    static void ProcessDeferredCommands();
};

struct hknpApiCommand {
    unsigned header;
    unsigned short secondaryType, dispatchFlags;
};
struct hknpBodyCommand : hknpApiCommand {
    hknpBodyId bodyId;
};
struct hknpSetBodyTransformCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkTransformf transform;
};
struct hknpSetBodyVelocityCommand : hknpBodyCommand {
    hkVector4f linearVelocity, angularVelocity;
};
struct hknpSetBodyMassCommand : hknpBodyCommand {
    float mass;
};
struct hknpSetBodyPositionCommand : hknpBodyCommand {
    hknpActivationBehavior::Enum activationBehavior;
    hkVector4f position;
};
namespace DeferredPhysicsWorld {
struct hknpBSScaleConvexShapeCommand : hknpBodyCommand {
    hkVector4f scale;
    hkRefPtr<hkReferencedObject> shape;
    unsigned shapeKey;
    void executeCommand(hknpWorld *world) const;
};
template <class T> struct __declspec(align(16)) Command {
    T command;
    hknpBSWorld *world;
};

struct BSTArrayIteratorBase {
    ~BSTArrayIteratorBase() {}
};
template <class T, class Allocator> struct Queue : BSTArray<T, Allocator> {
    void *buffer() const { return this->pBuffer; }
    bool empty() const { return size == 0; }
    struct iterator : BSTArrayIteratorBase {
        T *ptr;
        iterator(T *value) : ptr(value) {}
        T &operator*() const { return *ptr; }
        bool operator!=(const iterator &rhs) const { return ptr != rhs.ptr; }
        iterator &operator++() {
            ++ptr;
            return *this;
        }
    };
    iterator begin() const { return empty() ? 0 : static_cast<T *>(buffer()); }
    iterator end() const { return empty() ? 0 : static_cast<T *>(buffer()) + size; }
    __forceinline void clear() {
        if (buffer()) {
            T *item = static_cast<T *>(buffer());
            for (unsigned i = 0, n = size; i < n; ++i)
                item[i].~T();
            size = 0;
        }
    }
};
extern void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld(hknpBSWorld *const &, hknpBSWorld *const &);
struct WorldKernel {
    struct Entry {
        hknpBSWorld *key;
        Entry *next;
    };
    unsigned kernelState, capacity, freeCount, freeIndex;
    unsigned char allocator[16];
    Entry *entries;
    struct Iterator {
        Entry *current, *limit;
        bool atEmpty() const { return current < limit && !current->next; }
        __forceinline void skip() {
            while (atEmpty())
                ++current;
        }
        Iterator &operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
        hknpBSWorld *operator*() const { return current->key; }
        bool operator!=(const Iterator &other) const { return current != other.current; }
    };
    Iterator begin() const {
        Iterator it = {0, 0};
        if (entries) {
            it.current = entries;
            it.limit = entries + capacity;
            it.skip();
        }
        return it;
    }
    Iterator end() const {
        Entry *limit = entries ? entries + capacity : 0;
        Iterator it = {limit, limit};
        return it;
    }
    void releaseEntries() {
        Entry *entry = entries;
        for (unsigned remaining = capacity; remaining--; ++entry) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_hknpBSWorld_hknpBSWorld(entry->key, entry->key);
                entry->next = 0;
            }
        }
    }
    void resetFreeList() {
        freeIndex = freeCount = capacity;
    }
};
struct ThreadLocalCommands {
    Queue<Command<hknpSetBodyTransformCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyTransformCmdA;
    Queue<Command<hknpSetBodyVelocityCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyVelocityCmdA;
    Queue<Command<hknpSetBodyMassCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyMassCmdA;
    Queue<Command<hknpSetBodyPositionCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        SetBodyPosCmdA;
    Queue<Command<hknpBSScaleConvexShapeCommand>,
          BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator>
        ScaleCvxShapeCmdA;
    unsigned __int64 tableState;
    WorldKernel CommandPhysicsWorldSet;
};
template <> inline void *Queue<ThreadLocalCommands, BSTArrayHeapAllocator>::buffer() const { return data; }
extern Queue<ThreadLocalCommands, BSTArrayHeapAllocator> DeferredPhysicsWorld_CommandA;
}
using namespace DeferredPhysicsWorld;

// src: PC_PDB_2019 0x141d6c840
void hknpBSWorld::ProcessDeferredCommands() {
    for (auto &thread : DeferredPhysicsWorld_CommandA)
        for (auto world : thread.CommandPhysicsWorldSet)
            world->WorldLock.LockForWrite();

    for (auto &thread : DeferredPhysicsWorld_CommandA) {
        for (auto &item : thread.SetBodyTransformCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyTransform(item.command.bodyId, item.command.transform,
                                             item.command.activationBehavior);
        for (auto &item : thread.SetBodyVelocityCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyVelocity(item.command.bodyId, item.command.linearVelocity,
                                            item.command.angularVelocity);
        for (auto &item : thread.SetBodyMassCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyMass(item.command.bodyId, item.command.mass);
        for (auto &item : thread.SetBodyPosCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.world->setBodyPosition(item.command.bodyId, item.command.position,
                                            item.command.activationBehavior);
        for (auto &item : thread.ScaleCvxShapeCmdA)
            if (item.world->isBodyValid(item.command.bodyId))
                item.command.executeCommand(item.world);
        thread.SetBodyTransformCmdA.clear();
        thread.SetBodyVelocityCmdA.clear();
        thread.SetBodyMassCmdA.clear();
        thread.SetBodyPosCmdA.clear();
        thread.ScaleCvxShapeCmdA.clear();
    }
    auto it = DeferredPhysicsWorld_CommandA.begin();
    const auto last = DeferredPhysicsWorld_CommandA.end();
    while (it != last) {
        auto &thread = *it;
        WorldKernel &worlds = thread.CommandPhysicsWorldSet;
        for (auto world : worlds) {
            world->WorldLock.UnlockWrite();
            world->removeReference();
        }
        ThreadLocalCommands *next;
        if (worlds.entries) {
            worlds.releaseEntries();
            next = &thread + 1;
        } else {
            worlds.capacity = 0;
            next = &thread + 1;
        }
        worlds.resetFreeList();
        it = next;
    }
}
}   // namespace ns_hknpBSWorld_ProcessDeferredCommands

// @f4 0x141d72090
namespace ns_bhkWorld_AddPhysicsStepListener {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Holds a write lock for the length of a scope.
class BSAutoWriteLock {
public:
    explicit BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    int GetItemIndex(const T& aItem)
    {
        int iIndex = -1;
        for (uint32_t i = 0; i < this->size && iIndex == -1; ++i)
        {
            if (QData()[i] == aItem)
                iIndex = i;
        }
        return iIndex;
    }

    uint32_t Add(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        const uint32_t uiIndex = this->AddUninitialized(kFunctor, this->capacity, sizeof(T));
        new (&QData()[uiIndex]) T(aItem);
        return uiIndex;
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    void AddPhysicsStepListener(bhkIWorldStepListener& arListener);

    unsigned char unknown0[0x18];
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;   // 0x18
    unsigned char unknown30[0x18];
    BSReadWriteLock StepListenerALock;                                        // 0x48
};

// src: PC_PDB_2019 0x141d72090
// Adds a listener to the physics step, once, under the listener list's write lock (memory context 51).
void bhkWorld::AddPhysicsStepListener(bhkIWorldStepListener& arListener)
{
    MemoryContextScope kContext(51);
    BSAutoWriteLock kLock(StepListenerALock);
    bhkIWorldStepListener* pListener = &arListener;
    if (StepListenerA.GetItemIndex(pListener) == -1)
        StepListenerA.Add(pListener);
}
}   // namespace ns_bhkWorld_AddPhysicsStepListener

// @f4 0x141d72190
namespace ns_bhkWorld_RemovePhysicsStepListener {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum MEM_CONTEXT { kHavokContext = 0x33 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Find(const T& value) const
    {
        const uint32_t notFound = static_cast<uint32_t>(-1);
        uint32_t index = notFound;
        for (uint32_t i = 0; i < size && index == notFound; ++i) {
            if (static_cast<const T*>(data)[i] == value) {
                index = i;
            }
        }
        return index;
    }

    void Remove(uint32_t index)
    {
        if (size == 1) {
            if (data) {
                size = 0;
            }
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

class bhkIWorldStepListener;

class bhkWorld {
public:
    bool RemovePhysicsStepListener(bhkIWorldStepListener& listener);

private:
    unsigned char m_baseAndTaskQueue[0x18];
    BSTArray<bhkIWorldStepListener*> StepListenerA;
    void* spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
};

// src: PC_PDB_2019 0x141d72190
bool bhkWorld::RemovePhysicsStepListener(bhkIWorldStepListener& listener)
{
    AutoMemContext context(kHavokContext);
    bool removed = false;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(StepListenerALock);
    const uint32_t index = StepListenerA.Find(&listener);
    if (index != static_cast<uint32_t>(-1)) {
        StepListenerA.Remove(index);
        removed = true;
    }
    return removed;
}
}   // namespace ns_bhkWorld_RemovePhysicsStepListener

// @f4 0x141d72510
namespace ns_bhkWorld_AddPhysicsSystem {
// The thread is inside a Havok world step (the world is already locked for it).
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class BSReadWriteLock
{
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

class hknpWorld
{
public:
    enum AdditionMode { DO_NOT_ADD_BODIES, ADD_BODIES_NOW, ADD_BODIES_LATER };
    enum AdditionFlagsEnum { ADD_AS_ACTIVE = 1 };
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

template <typename BITS, typename STORAGE>
class hkFlags
{
public:
    hkFlags(STORAGE s) : m_storage(s) {}
    STORAGE m_storage;
};

class hknpPhysicsSystem
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> flags,
                    hknpActivationMode::Enum activationMode);
};

class hknpBSWorld : public hknpWorld
{
public:
    char unk00[0x6d8];
    BSReadWriteLock worldLock;   // 6d8
};

// Scoped lock on a Havok world; does nothing while the thread is inside the world's step.
struct hknpBSWorldLock
{
    enum { kRead, kWrite, kNone };

    hknpBSWorldLock(hknpBSWorld* w, int m) : world(w), mode(m)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == kRead)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            world = 0;
            mode = kNone;
        }
    }
    ~hknpBSWorldLock()
    {
        if (world)
        {
            if (mode == kRead)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

    hknpBSWorld* world;
    int mode;
};

class bhkWorld
{
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);

    char unk00[0x60];
    hknpBSWorld* pWorld;   // 60
    char unk68[0x15c - 0x68];
    hknpWorld::AdditionMode additionMode;   // 15c
};

// src: symbol map (?AddPhysicsSystem@bhkWorld@@QEAAXAEAVhknpPhysicsSystem@@_N@Z)
void bhkWorld::AddPhysicsSystem(hknpPhysicsSystem& system, bool activate)
{
    hknpBSWorldLock lock(pWorld, hknpBSWorldLock::kWrite);
    if (!activate)
        system.addToWorld(additionMode, hknpWorld::ADD_AS_ACTIVE, hknpActivationMode::KEEP_DEACTIVATED);
    else
        system.addToWorld(additionMode, 0, hknpActivationMode::ACTIVATE);
}
}   // namespace ns_bhkWorld_AddPhysicsSystem

// @f4 0x141d72770
namespace ns_bhkWorld_CreateRagdollInstance {
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

class hknpWorld {
public:
    enum AdditionMode { ADD_BODY_NOW = 0 };
    enum AdditionFlagsEnum { NO_ADDITION_FLAGS = 0 };
};

class hknpBSWorld : public hknpWorld {
public:
    BSReadWriteLock& GetWorldLock()
    {
        return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<char*>(this) + 0x6d8);
    }

    static bool IsLockingDisabled()
    {
        return bhkAutoWorldMark_UseEmptyMarks;
    }
};

class hknpRagdollData;
class hknpPhysicsSystem {
public:
    enum Flags { ADD_TO_WORLD_AND_ACTIVATE = 5 };
};

class hknpRagdoll {
public:
    hknpRagdoll(const hknpRagdollData* data, hknpWorld* world, const hkTransformf& transform,
                hknpWorld::AdditionMode mode, hkFlags<hknpWorld::AdditionFlagsEnum, unsigned char> additionFlags,
                hknpPhysicsSystem::Flags flags);

    static hknpRagdoll* Allocate()
    {
        const int objectSize = 88;
        return static_cast<hknpRagdoll*>(static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap().blockAlloc(objectSize));
    }
};

class bhkWorld {
    hknpBSWorld* GetWorldNP() const
    {
        return *reinterpret_cast<hknpBSWorld* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

public:
    hknpRagdoll* CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf);
};

// src: PC_PDB_2019 0x141d72770
hknpRagdoll* bhkWorld::CreateRagdollInstance(hknpRagdollData& arPhysicsSystem, const hkTransformf& arInitialTransf)
{
    hknpBSWorld* world = GetWorldNP();
    enum LockMode { kRead, kWrite, kNone };
    LockMode lockMode = kWrite;
    if (!hknpBSWorld::IsLockingDisabled()) {
        if (world)
            world->GetWorldLock().LockForWrite();
    } else {
        world = nullptr;
        lockMode = kNone;
    }

    hknpRagdoll* result = nullptr;
    if (hknpRagdoll* storage = hknpRagdoll::Allocate()) {
        result = ::new (storage) hknpRagdoll(&arPhysicsSystem, GetWorldNP(), arInitialTransf,
                                             hknpWorld::ADD_BODY_NOW, hknpWorld::NO_ADDITION_FLAGS,
                                             hknpPhysicsSystem::ADD_TO_WORLD_AND_ACTIVATE);
    }
    if (world) {
        if (lockMode == kRead)
            world->GetWorldLock().UnlockRead();
        else
            world->GetWorldLock().UnlockWrite();
    }
    return result;
}
}   // namespace ns_bhkWorld_CreateRagdollInstance

// @f4 0x141d732b0
namespace ns_BSClothJobs_SolveClothJob {
extern unsigned long hkMonitorStream_m_instance;
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class hkMonitorStream {
public:
  struct Command {
    const char *m_commandAndMonitor;
  };
  struct TimerCommand : Command {
    hkUint32 m_time0;
    hkUint32 m_time1;
    __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
  };
  struct TimerBeginObjectNameCommand : TimerCommand {
    const char *m_objectName;
  };
  __forceinline hkBool32 memoryAvailable() const {
    return m_end < m_capacityMinus16;
  }
  __forceinline char *getEnd() { return m_end; }
  __forceinline void setEnd(char *ptr) { m_end = ptr; }
  static __forceinline hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }
  static __forceinline hkMonitorStream *getInstancePtr() {
    return static_cast<hkMonitorStream *>(TlsGetValue(hkMonitorStream_m_instance));
  }

  char *m_start;
  char *m_end;
  char *m_capacity;
  char *m_capacityMinus16;
};

__forceinline void TimerIntern(hkMonitorStream &stream, const char *name) {
  if (stream.memoryAvailable()) {
    hkMonitorStream::TimerCommand *__restrict h =
        reinterpret_cast<hkMonitorStream::TimerCommand *>(stream.getEnd());
    h->m_commandAndMonitor = name;
    h->setTime();
    stream.setEnd(reinterpret_cast<char *>(h + 1));
  }
}
__forceinline void TimerBegin(const char *name) {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, name);
}
__forceinline void TimerEnd() {
  hkMonitorStream &mStream = hkMonitorStream::getInstance();
  TimerIntern(mStream, "Et");
}

class hkTimeFunctionHelper {
public:
  __forceinline hkTimeFunctionHelper(hkMonitorStream *stream, const char *name)
      : m_stream(stream) {
    TimerIntern(*stream, name);
  }
  __forceinline ~hkTimeFunctionHelper() { TimerIntern(*m_stream, "Et"); }
  hkMonitorStream *m_stream;
};

class hclOperator;
class hclWorld {
public:
  bool _reusingBuffers() const;
  void *_getNextAvailableBuffer();
};
class hclSimClothData {
public:
  struct OverridableSimulationInfo {
    char settings[0x1e];
    hkBool m_transferMotionEnabled;
  };
  struct TransferMotionData {
    int m_transformSetIndex;
    int m_transformIndex;
  };
  char simData[0x150];
  TransferMotionData m_transferMotionData;
};
class hclSimClothInstance : public hkReferencedObject {
public:
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
  const hclSimClothData *m_simClothData;
  hkArray<hkVector4f> m_particlePositions;
  hkArray<hkVector4f> m_previousPositions;
  char simulationState[0x120 - 0x38];
  hkTransformf m_worldFromModel;
};
class hclClothState {
public:
  char stateData[0x18];
  hkArray<int> m_operators;
};
class hclClothData : public hkReferencedObject {
public:
  hkStringPtr m_name;
  char simAndBufferData[0x48 - 0x18];
  hkArray<hclOperator *> m_operators;
  hkArray<hclClothState *> m_clothStateDatas;
};
class hclTransformSet : public hkReferencedObject {
public:
  hkArray<hkMatrix4f> m_transforms;
};
class hclOperatorExecutionData;
class hclClothInstance : public hkReferencedObject {
public:
  void setCurrentState(unsigned int state);
  void _preExecuteCloth(hclOperatorExecutionData &executionData);
  void _postExecuteCloth(hclOperatorExecutionData &executionData);
  const hclClothData *m_clothData;
  int m_currentState;
  hkArray<hclSimClothInstance *> m_simClothInstances;
  hkArray<void *> m_bufferSets;
  hkArray<hclTransformSet *> m_transformSets;
};
class hclOperatorExecutionData {
public:
  void *m_userData;
  hclWorld *m_world;
  hclClothInstance *m_clothInstance;
  void *m_buffer;
};
class hclOperatorDispatcher {
public:
  static void _dispatchCpu(const hclOperator *op,
                           const hclOperatorExecutionData &executionData);
};
class hclCharacterUtils {
public:
  static void resetPreviousTransferMotionTransform(
      hclClothInstance *clothInstance, hclSimClothInstance *simClothInstance);
  static void transferMotionPrevBufferOnly(
      hclSimClothInstance *simClothInstance, hkQsTransformf &previousLocation,
      hkQsTransformf &newLocation, float blendAmountTranslation,
      float blendAmountRotation);
};
extern void hkQsTransformf_setFromTransform_hkTransformf(hkQsTransformf *self, const hkTransformf &transform);
extern hkUint64 hkStopwatch_getTickCounter();
extern hkUint64 hkStopwatch_getTicksPerSecond();
extern float hkStopwatch_divide64(hkUint64 a, hkUint64 b);

namespace BSClothUtils {
class BSTransformSet : public hclTransformSet {
public:
  void BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder,
                  float afFrameDelta, float afStepLength,
                  unsigned int auiNumSteps);
  bool QClothSupportsLOD() const;
  void ResetPrediction();
  char boneAndPoseState[0x194 - 0x20];
  int eTargetLodLevel;
  int AnimateStateIndex;
  int SimulateStateIndex;
  int TransitionToSimulateStage;
  float fFrameDelta;
  float fStepLength;
  float fPreviousFrameRemainder;
  float fCurrentFrameRemainder;
  bool bFirstFrame;
  bool bFirstStep;
  bool bFirstStepInSimulate;
  bool bSettleOnTransitionToSim;
};
} // namespace BSClothUtils

struct ClothJobData {
  char jobState[0x10];
  hclOperatorExecutionData executionData;
  unsigned outputCount;
  float fElapsedTime;
  char rest[8];
};
extern ClothJobData *BSClothJobs_ClothJobA;
extern unsigned BSClothJobs_uNumSimSettleSteps_uValue_str;
extern float bhkWorld_fStepTimeS;

namespace BSClothJobs {
// src: PC_PDB_2019 0x141d732b0
void SolveClothJob(void *apData) {
  hkTimeFunctionHelper jobTimer(hkMonitorStream::getInstancePtr(),
                                "TtSolveClothJob");
  MemoryContext context(0x3a);
  ClothJobData &data = BSClothJobs_ClothJobA[static_cast<int>(reinterpret_cast<hkLong>(apData))];
  unsigned uiNumSteps = 1;
  const hclClothData *clothData = data.executionData.m_clothInstance->m_clothData;
  int state = data.executionData.m_clothInstance->m_currentState;
  const hclClothState *clothState = clothData->m_clothStateDatas[state];
  BSClothUtils::BSTransformSet *transformSet =
      static_cast<BSClothUtils::BSTransformSet *>(
          data.executionData.m_clothInstance->m_transformSets[0]);
  if (transformSet->bSettleOnTransitionToSim &&
      transformSet->eTargetLodLevel == 1 &&
      transformSet->TransitionToSimulateStage != 0 &&
      transformSet->bFirstFrame && transformSet->bFirstStep) {
    uiNumSteps = BSClothJobs_uNumSimSettleSteps_uValue_str;
    transformSet->BeginFrame(0.0f, 0.0f, uiNumSteps * bhkWorld_fStepTimeS,
                             bhkWorld_fStepTimeS, uiNumSteps);
  }
  for (unsigned step = 0; step < uiNumSteps; ++step) {
    {
      hkTimeFunctionHelper switchTimer(hkMonitorStream::getInstancePtr(),
                                       "TtSwitchClothState");
      int targetLod = transformSet->eTargetLodLevel;
      if (transformSet->QClothSupportsLOD()) {
        if (targetLod == 0) {
          if (state == transformSet->SimulateStateIndex) {
            state = transformSet->AnimateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->ResetPrediction();
          }
          transformSet->TransitionToSimulateStage = 0;
        } else if (state == transformSet->AnimateStateIndex) {
          if (transformSet->TransitionToSimulateStage == -1) {
            transformSet->TransitionToSimulateStage = 0;
          } else if (transformSet->TransitionToSimulateStage == 0) {
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              simCloth->m_previousPositions = simCloth->m_particlePositions;
              hclCharacterUtils::resetPreviousTransferMotionTransform(
                  clothInstance, simCloth);
            }
            transformSet->TransitionToSimulateStage = 1;
          } else {
            transformSet->bFirstStepInSimulate = true;
            hclClothInstance *clothInstance = data.executionData.m_clothInstance;
            for (hclSimClothInstance **it = clothInstance->m_simClothInstances.begin(),
                                     **itEnd = clothInstance->m_simClothInstances.end();
                 it != itEnd; ++it) {
              hclSimClothInstance *simCloth = *it;
              if (simCloth->getSimulationInfo().m_transferMotionEnabled) {
                const hclSimClothData *simClothData = simCloth->m_simClothData;
                hclTransformSet *set = clothInstance->m_transformSets
                    [simClothData->m_transferMotionData.m_transformSetIndex];
                hkQsTransformf currentWorldFromModel;
                currentWorldFromModel.set4x4ColumnMajor(
                    &set->m_transforms[simClothData->m_transferMotionData
                                           .m_transformIndex](0, 0));
                hkQsTransformf previousWorldFromModel;
                hkQsTransformf_setFromTransform_hkTransformf(&previousWorldFromModel,
                              simCloth->m_worldFromModel);
                hclCharacterUtils::transferMotionPrevBufferOnly(
                    simCloth, previousWorldFromModel, currentWorldFromModel,
                    1.0f, 1.0f);
              }
            }
            state = transformSet->SimulateStateIndex;
            data.executionData.m_clothInstance->setCurrentState(state);
            clothState = clothData->m_clothStateDatas[state];
            transformSet->TransitionToSimulateStage = 0;
          }
        }
      }
    }
    if (data.executionData.m_world->_reusingBuffers()) {
      data.executionData.m_buffer =
          data.executionData.m_world->_getNextAvailableBuffer();
      if (!data.executionData.m_buffer)
        continue;
    }
    hkUint64 startTicks = hkStopwatch_getTickCounter();
    if (hkMonitorStream::getInstance().memoryAvailable()) {
      hkMonitorStream::TimerBeginObjectNameCommand *__restrict h =
          reinterpret_cast<hkMonitorStream::TimerBeginObjectNameCommand *>(
              hkMonitorStream::getInstance().getEnd());
      h->m_commandAndMonitor = "Ot";
      h->m_objectName =
          data.executionData.m_clothInstance->m_clothData->m_name.cString();
      h->setTime();
      hkMonitorStream::getInstance().setEnd(reinterpret_cast<char *>(h + 1));
    }
    data.executionData.m_clothInstance->_preExecuteCloth(data.executionData);
    TimerBegin("TtExecute Operators");
    for (const int *it = clothState->m_operators.begin(),
                   *itEnd = clothState->m_operators.end();
         it != itEnd; ++it)
      hclOperatorDispatcher::_dispatchCpu(clothData->m_operators[*it],
                                          data.executionData);
    TimerEnd();
    hkUint64 elapsedTicks = hkStopwatch_getTickCounter() - startTicks;
    data.fElapsedTime = hkStopwatch_divide64(elapsedTicks, hkStopwatch_getTicksPerSecond());
    data.executionData.m_clothInstance->_postExecuteCloth(data.executionData);
    TimerEnd();
  }
}
} // namespace BSClothJobs
}   // namespace ns_BSClothJobs_SolveClothJob

// @f4 0x141d7e1c0
namespace ns_hknpWorld_setBodyKeyframed {
struct hknpBodyId {
    hkUint32 m_value;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_stateAndCriticalSection[0x38];
};

class hknpWorldWriteAccess {
public:
    explicit hknpWorldWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWorldWriteAccess() { m_check.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject {
public:
    enum RebuildCachesMode : int;

    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode rebuildCaches);

private:
    unsigned char precedingThreadSafetyCheck[0x690 - sizeof(hkReferencedObject)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d7e1c0
void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode)
{
    const hknpWorldWriteAccess writeAccess(m_threadSafetyCheck);
    setBodyMass(bodyId, 0.0f);
}
}   // namespace ns_hknpWorld_setBodyKeyframed

// @f4 0x141d7e210
namespace ns_hknpWorld_setBodyStatic {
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
    void hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::hknpWorld_setBodyStatic(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace ns_hknpWorld_setBodyStatic
