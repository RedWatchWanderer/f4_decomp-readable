// Functions of game/ai/detection/ActorKnowledge in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"

// @f4 0x140f5d220
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorKnowledge_ctor_void {
#define BSTARRAY_SPECIAL_MEMBERS

struct Actor;
struct DetectionState;
struct DetectionListener;

class NiRefObject {
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&ms_uiObjects)); }
    virtual ~NiRefObject();
protected:
    virtual void DeleteThis();
public:
    static unsigned int ms_uiObjects;
    unsigned int m_uiRefCount;
    unsigned char pad_000c[4];
};

struct ActorHandle {
    unsigned int iBits;
    ActorHandle() : iBits(0) {}
};

template <class T>
struct NiPointer {
    T* ptr;
    NiPointer() : ptr(0) {}
};

struct ActorKnowledgeLock {
    uint32_t owningThread;
    volatile uint32_t lockCount;
    ActorKnowledgeLock() : owningThread(0), lockCount(0) {}
};

enum FIGHT_REACTION {
    FIGHT_REACTION_NEUTRAL = 4
};

typedef float AITimeStamp;

class DetectionListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

class ActorKnowledge : public NiRefObject {
public:
    ActorKnowledge();
    virtual ~ActorKnowledge();

    ActorHandle hOwner;
    ActorHandle hTarget;
    FIGHT_REACTION eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    float fDamagePerSecond;
    NiPointer<DetectionState> spDetectionState;
    DetectionListenerArray ListenerArray;
    int iFlags;
    AITimeStamp fDetectionQueuedTimeStamp;
    ActorKnowledgeLock Lock;
};

// src: PC_PDB_2019 0x140f5d220
ActorKnowledge::ActorKnowledge()
    : hOwner()
    , hTarget()
    , eFactionFightReaction(FIGHT_REACTION_NEUTRAL)
    , fShouldAttackTargetTimeStamp(-FLT_MAX)
    , fDamagePerSecond(-FLT_MAX)
    , spDetectionState()
    , ListenerArray()
    , iFlags(0)
    , fDetectionQueuedTimeStamp(-FLT_MAX)
    , Lock()
{
}
}   // namespace ns_ActorKnowledge_ctor_void
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f5d2b0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ActorKnowledge_ctor_Actor_Actor {
#define BSTARRAY_SPECIAL_MEMBERS

// The game builds its lock members with BSSpinLock() : owningThread(0), lockCount(0) {}, a constructor the shared
// header does not declare yet; this member type does the same.
struct InitializedSpinLock : BSSpinLock
{
    InitializedSpinLock()
    {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

extern long NiRefObject_ms_uiObjects;   // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();
    long m_uiRefCount;
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    unsigned int uiHandle;
};

class Actor;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& ahHandle) : kHandle(ahHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& ahHandle)
    {
        kHandle = ahHandle.kHandle;
        return *this;
    }
    Handle kHandle;
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the null handle

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor
{
public:
    char cUnk00[0x28];
    unsigned int uiRefCount;   // +0x28: BSHandleRefObject's count, the handle index above its low ten bits
};

// A handle for an object: the null handle for an object that is being destroyed (no references left).
inline BSPointerHandle<Actor> MakeActorHandle(Actor* apActor)
{
    if (apActor && !(apActor->uiRefCount & 0x3FF))
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

struct ActorKnowledgeEntry;

class ActorKnowledge : public NiRefObject
{
public:
    ActorKnowledge(Actor* apActor, Actor* apTarget);

    BSPointerHandle<Actor> hActor;          // +0x10
    BSPointerHandle<Actor> hTarget;         // +0x14
    unsigned int uiUnk18;
    float fUnk1C;
    float fUnk20;
    void* pUnk28;
    BSTArray<ActorKnowledgeEntry*, BSTArrayHeapAllocator> kEntries;   // +0x30
    unsigned int uiUnk48;
    float fUnk4C;
    InitializedSpinLock kLock;              // +0x50
};

// src: PC_PDB_2019 0x140f5d2b0
ActorKnowledge::ActorKnowledge(Actor* apActor, Actor* apTarget) :
    uiUnk18(4),
    fUnk1C(-FLT_MAX),
    fUnk20(-FLT_MAX),
    pUnk28(0),
    uiUnk48(0),
    fUnk4C(-FLT_MAX)
{
    hActor = MakeActorHandle(apActor);
    hTarget = MakeActorHandle(apTarget);
}
}   // namespace ns_ActorKnowledge_ctor_Actor_Actor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140f5e5c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_ConditionalRemove_lambda_9a28fc3d_bool {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    // The iterator to an index (null in an empty array).
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex)
    {
        if (!arArray.size)
            pEntry = 0;
        else
            pEntry = static_cast<T*>(arArray.data) + auiIndex;
    }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount);

    // Removes items by moving as many of the last ones into their place.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t uiMoveCount = auiCount;
        const uint32_t uiAvailable = size - auiIndex - auiCount;
        if (uiAvailable < uiMoveCount)
            uiMoveCount = uiAvailable;
        DestructItems(auiIndex, auiCount);
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const uint32_t uiIndex = static_cast<uint32_t>(aIter.pEntry - static_cast<T*>(this->data));
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }

private:
    void DestructItems(uint32_t auiIndex, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(this->data)[auiIndex + i].~T();
    }
};

class ActorKnowledge;

// src: PC_PDB_2019 (DETECTION_PRIORITY)
enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_NONE = 0
};

// src: PC_PDB_2019 (DetectionListener; vtable 0x142d42200, reference counted)
class DetectionListener : public NiRefObject
{
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge* apKnowledge);   // slot 2
    virtual void Unknown03();                                                   // slot 3 (not called here)
    virtual void DetectionListenerRemoved(ActorKnowledge* apKnowledge);         // slot 4
};

// src: PC_PDB_2019 (NiPointer<DetectionListener>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The closure of the lambda in ActorKnowledge::UpdateDetectionListeners (0x140f5dbc0): it asks each listener for its
// priority, keeps the highest, and removes the listeners that are done (or all of them when bclearAll is set).
// src: PC_PDB_2019 (<lambda_9a28fc3d2bfe9d49e552d8df59f24232>; captures in order of use)
struct lambda_9a28fc3d2bfe9d49e552d8df59f24232
{
    BSContainer::ForEachResult operator()(NiPointer<DetectionListener>& aspListener, bool& abShouldDelete) const
    {
        const DETECTION_PRIORITY ePriority = aspListener->DetectionUpdated(spthis);
        if (ePriority == DETECTION_PRIORITY_NONE || bclearAll)
        {
            aspListener->DetectionListenerRemoved(pthis);
            abShouldDelete = true;
        }
        else if (ePriority > eHighestPriority)
        {
            eHighestPriority = ePriority;
        }
        return BSContainer::kContinue;
    }

    NiPointer<ActorKnowledge>& spthis;
    bool& bclearAll;
    ActorKnowledge* const pthis;
    DETECTION_PRIORITY& eHighestPriority;
};

// src: PC_PDB_2019 0x140f5e5c0
template void BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator>::ConditionalRemove<lambda_9a28fc3d2bfe9d49e552d8df59f24232>(
    const lambda_9a28fc3d2bfe9d49e552d8df59f24232& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_9a28fc3d_bool
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
