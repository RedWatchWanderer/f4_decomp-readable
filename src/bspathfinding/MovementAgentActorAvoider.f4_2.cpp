// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x142543b70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementAgentActorAvoider_ctor {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142543b70 (function name)
// src: PDB 1.10.155 (class, base, member and enumerator names, the members' constructors, layouts)

class BSPathingRequest;
class IMovementControllerRegisterInterface;
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, the default constructor)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (the size, 0x40; its members are not used here)
struct AvoidActorInfo
{
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (members, the default constructor as the game's own copy 0x140f266a0 does it)
class MovementAvoidancePriority
{
public:
    MovementAvoidancePriority() : iPriority(0xFFFFFFFF), iTieBreaker(0) {}

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// src: PDB 1.10.155 (the default constructor, the virtual destructor; the size, 0x18); a private stand-in until
// include/ has it
class MovementAgent
{
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    uint8_t unknown008[0x10];
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
struct IMovementPlannerAgent
{
    virtual ~IMovementPlannerAgent();
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
struct IMovementPathManagerAgent
{
    virtual ~IMovementPathManagerAgent();
};

// src: PDB 1.10.155 (the virtual destructor in slot 0); a private stand-in until include/ has it
class IMovementQueryActorAvoidance
{
public:
    virtual ~IMovementQueryActorAvoidance();
};

// src: PDB 1.10.155 (bases, members, states, the default constructor and the virtual destructor); a private stand-in
// until include/ has it
class MovementAgentActorAvoider : public MovementAgent,
                                  public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent,
                                  public IMovementQueryActorAvoidance
{
public:
    enum STATE
    {
        FULL_AVOIDANCE = 0,
        ADD_AVOID_NODES_ONLY = 1
    };

    MovementAgentActorAvoider();
    virtual ~MovementAgentActorAvoider();

private:
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTArray<AvoidActorInfo, BSTArrayHeapAllocator> AvoidActorsA;
    MovementAvoidancePriority Priority;
    STATE eState;
};

// An avoider with no id, no controller to register with, no request, no actors to avoid, the lowest priority and full
// avoidance.
MovementAgentActorAvoider::MovementAgentActorAvoider()
    : MyID(0), pRegisterInterface(0), eState(FULL_AVOIDANCE)
{
}
}   // namespace ns_MovementAgentActorAvoider_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1425459a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSTArray_CopyTo_BSTArray_AvoidActorInfo_BSScrapArrayAllocator {
#define BSTARRAY_SPECIAL_MEMBERS

struct AvoidActorData
{
    AvoidActorData& operator=(const AvoidActorData& arRHS)
    {
        fValue0 = arRHS.fValue0;
        fValue1 = arRHS.fValue1;
        fValue2 = arRHS.fValue2;
        fValue3 = arRHS.fValue3;
        fValue4 = arRHS.fValue4;
        fValue5 = arRHS.fValue5;
        fValue6 = arRHS.fValue6;
        fValue7 = arRHS.fValue7;
        fValue8 = arRHS.fValue8;
        fValue9 = arRHS.fValue9;
        fValue10 = arRHS.fValue10;
        fValue11 = arRHS.fValue11;
        return *this;
    }

    float fValue0;
    float fValue1;
    float fValue2;
    float fValue3;
    float fValue4;
    float fValue5;
    float fValue6;
    float fValue7;
    float fValue8;
    float fValue9;
    float fValue10;
    float fValue11;
};

// One actor that a mover is steering around.
struct AvoidActorInfo
{
    uint32_t uiActorHandle;
    float fRadius;
    float fHeight;
    AvoidActorData kData;
    bool bValid;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem)
    {
        const uint32_t uiCapacity = Allocator::capacity;
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiIndex, 1, arItem);
        return uiIndex;
    }

    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;

private:
    template <class Arg>
    void ConstructItems(uint32_t auiIndex, uint32_t auiCount, Arg aArg);
};

// src: PC_PDB_2019 0x1425459a0
template <>
template <>
bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::CopyTo<AvoidActorInfo, BSScrapArrayAllocator>(BSTArray<AvoidActorInfo, BSScrapArrayAllocator>& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        return true;
    }

    const uint32_t uiCapacity = arDestArray.capacity;
    if (uiCapacity < size) {
        if (!arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arDestArray), uiCapacity, size, sizeof(AvoidActorInfo)))
            return false;
    }

    uint32_t uiIndex = 0;
    const uint32_t uiDestSize = arDestArray.size;
    for (auto& rItem : *this) {
        if (uiIndex < uiDestSize)
            arDestArray[uiIndex++] = rItem;
        else
            arDestArray.Add(rItem);
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_AvoidActorInfo_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
