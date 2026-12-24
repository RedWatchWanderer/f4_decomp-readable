// Functions of bspathfinding/MovementControllerAI in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <type_traits>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1424ec480
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementControllerAI_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

class MovementAgent;
class MovementArbiter;
struct IMovementInterface;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerOutputDataLargeDelta;
struct MovementTweenerOutputData;

// src: PC_PDB_2019, controller base layout
struct BSIntrusiveRefCounted {
protected:
    BSIntrusiveRefCounted() : refCount(0) {}

private:
    unsigned int refCount;  // src: reasoned name for the intrusive reference count
};

// src: PC_PDB_2019, controller base and registration methods
class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const = 0;
    virtual void UnregisterInterface(const BSFixedString& name) = 0;
};

// src: PC_PDB_2019, inline-capacity controller arrays
template <unsigned int InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    BSTSmallArrayHeapAllocator() : capacity(kInlineStorage) {}

private:
    enum { kInlineStorage = 1u << 31 };

    unsigned int capacity;  // src: reasoned name for capacity with the inline-storage flag
    union {
        void* heapStorage;
        typename std::aligned_storage<InlineBytes, __alignof(void*)>::type inlineStorage;
    };
};

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {};

template <class T, unsigned int Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};

// src: PC_PDB_2019, controller interface table
template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

// src: PC_PDB_2019 0x141b10910
class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    volatile uint64_t lockState;  // src: reasoned name for the packed lock state
};

// src: PC_PDB_2019, controller data tracker field and singleton
class IMovementControllerDataTracker {
public:
    virtual ~IMovementControllerDataTracker();
};

class MovementControllerNullDataTracker : public IMovementControllerDataTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();  // src: PC_PDB_2019 0x1424f2bd0
};

// src: PC_PDB_2019, controller layout and virtual methods
class MovementControllerAI : public IMovementControllerRegisterInterface, public BSIntrusiveRefCounted {
public:
    MovementControllerAI(unsigned int aMyID);
    virtual ~MovementControllerAI();
    virtual const IMovementInterface* GetInterface(const BSFixedString& name) const;
    virtual void UnregisterInterface(const BSFixedString& name);
    virtual void UpdateSmallDelta(float delta, MovementHandlerOutputDataSmallDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);
    virtual void UpdateLargeDelta(float delta, MovementHandlerOutputDataLargeDelta& handlerOutput,
                                  MovementTweenerOutputData& tweenerOutput);

private:
    class ActiveArbiterSmartPtr {
        MovementArbiter* arbiter;
    };

    class ActiveAgentSmartPtr {
        MovementAgent* agent;
    };

    BSTSmallArray<ActiveArbiterSmartPtr, 2> spArbitersA;
    BSTSmallArray<ActiveAgentSmartPtr, 1> spAgentsA;
    BSTSmallArray<BSTTuple<BSFixedString, IMovementInterface*>, 11> Interfaces;
    BSReadWriteLock InterfacesLock;
    unsigned int MyID;
    IMovementControllerDataTracker* pDataTracker;
};

// src: PC_PDB_2019 0x1424ec480
MovementControllerAI::MovementControllerAI(unsigned int aMyID)
    : InterfacesLock(BSReadWriteLock()),
      MyID(aMyID),
      pDataTracker(&BSTSingletonImplicit<MovementControllerNullDataTracker>::QInstance())
{
}
}   // namespace ns_MovementControllerAI_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ef7e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_AppendTo_BSTArray_BSTTuple_u_int_u_int_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1424ef7e0
#define BSTARRAY_SPECIAL_MEMBERS

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& arSource) : first(arSource.first), second(arSource.second) {}

    T1 first;
    T2 second;
};

typedef BSTTuple<unsigned int, unsigned int> IndexPair;

template <class T>
class BSTArrayConstIterator {
public:
    __forceinline BSTArrayConstIterator(const T* apElement) : pElement(apElement) {}
    __forceinline bool operator!=(const BSTArrayConstIterator& arOther) const { return pElement != arOther.pElement; }
    __forceinline BSTArrayConstIterator& operator++()
    {
        ++pElement;
        return *this;
    }
    __forceinline const T& operator*() const { return *pElement; }

    const T* pElement;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

    __forceinline bool Reserve(unsigned int auiCount)
    {
        if (this->capacity < auiCount)
            return SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, auiCount, sizeof(T));
        return true;
    }

    __forceinline unsigned int Grow()
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        return AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }

    __forceinline void Add(const T& arValue)
    {
        unsigned int uiIndex = Grow();
        if (uiIndex != 0xffffffff)
            new (static_cast<T*>(this->Allocator::data) + uiIndex) T(arValue);
    }

    __forceinline const T* begin() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data);
    }
    __forceinline const T* end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->Allocator::data) + size;
    }
};

template <class T, class Allocator>
template <class U, class A>
bool BSTArray<T, Allocator>::AppendTo(BSTArray<U, A>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.Reserve(size + arDestArray.size)) {
        bResult = true;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
            arDestArray.Add(*it);
    }
    return bResult;
}

template bool BSTArray<IndexPair, BSScrapArrayAllocator>::AppendTo<IndexPair, BSScrapArrayAllocator>(
    BSTArray<IndexPair, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_AppendTo_BSTArray_BSTTuple_u_int_u_int_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424f0c70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementUpdateDataLargeDelta_ctor {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424f0c70 (function name, parameter name)
// src: PDB 1.10.155 (class, member, enumerator and parameter names, the members' constructors, layouts)

class BSFixedString;

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (members, the update types, the constructor); a private stand-in until include/ has it
struct MovementPathManagerUpdateData
{
    enum UPDATE_TYPE
    {
        SMALL_DELTA_UPDATE = 0,
        LARGE_DELTA_UPDATE = 1
    };

    MovementPathManagerUpdateData(float afTimeDelta, UPDATE_TYPE aeUpdateType)
        : fTimeDelta(afTimeDelta), eUpdateType(aeUpdateType)
    {
    }

    float fTimeDelta;
    UPDATE_TYPE eUpdateType;
};

// src: PDB 1.10.155 (member, the constructor); a private stand-in until include/ has it
struct MovementPlannerUpdateDataLargeDelta
{
    MovementPlannerUpdateDataLargeDelta(float afTimeDelta) : fTimeDelta(afTimeDelta) {}

    float fTimeDelta;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementHandlerUpdateDataLargeDelta
{
    MovementHandlerUpdateDataLargeDelta(float afTimeDelta)
        : fTimeDelta(afTimeDelta), fMaxAcceleration(0.0f), fMaxDeceleration(0.0f), fMaxRotationSpeed(0.0f)
    {
    }

    float fTimeDelta;
    float fMaxAcceleration;
    float fMaxDeceleration;
    float fMaxRotationSpeed;
};

// src: PDB 1.10.155 (member, the default constructor); a private stand-in until include/ has it
struct MovementHandlerOutputDataLargeDelta
{
    MovementHandlerOutputDataLargeDelta() {}

    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventsA;
};

// src: PDB 1.10.155 (members, the constructor); a private stand-in until include/ has it
struct MovementUpdateDataLargeDelta
{
    MovementUpdateDataLargeDelta(float afTimeDelta);

    MovementPathManagerUpdateData PathManagerUpdateData;
    MovementPlannerUpdateDataLargeDelta PlannerUpdateData;
    MovementHandlerUpdateDataLargeDelta HandlerUpdateData;
    MovementHandlerOutputDataLargeDelta HandlerOutputData;
};

// The update data of one large-delta step: the path manager, planner and handler all get the step's time, the path
// manager a large-delta update, the handler no limits yet, and the handler's output starts with no events.
MovementUpdateDataLargeDelta::MovementUpdateDataLargeDelta(float afTimeDelta)
    : PathManagerUpdateData(afTimeDelta, MovementPathManagerUpdateData::LARGE_DELTA_UPDATE),
      PlannerUpdateData(afTimeDelta),
      HandlerUpdateData(afTimeDelta)
{
}
}   // namespace ns_MovementUpdateDataLargeDelta_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
