// Functions of shared/pathfinding/builders/PathBuilderCommonRequests in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"

// @f4 0x140799fe0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests_2 {
#define NIPOINT3_SPECIAL_MEMBERS

// The pathing request and solution types (PC_PDB_2019 layouts, not yet in include/). Both count their references
// themselves: the request keeps its vtable in front of the count, the solution keeps two node arrays behind it.
struct BSIntrusiveRefCounted
{
    void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&m_uiRefCount); }
    volatile long m_uiRefCount;   // 0x0
    unsigned int pad_0004;   // 0x4
};

template <class T0, template <class> class T1> class BSTSmartPointer;
template <class T0> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    inline static void Acquire(T* a_ptr) { if (a_ptr) a_ptr->IncRef(); }
    inline static void Release(T* a_ptr) { if (a_ptr && a_ptr->DecRef() == 0) delete a_ptr; }
};

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(nullptr) {}
    BSTSmartPointer(const BSTSmartPointer& a_other) : pPtr(a_other.pPtr) { RefCountPolicy<T>::Acquire(pPtr); }
    template <class U> BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& a_other) : pPtr(static_cast<T*>(a_other.pPtr)) { RefCountPolicy<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != nullptr; }

    T* pPtr;   // 0x0
};

// A pathing cell (the smart pointer inside a location holds it; its count is at +8 behind the vtable).
class BSPathingCell : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingCell();
};

// A point in the navmesh graph with the cell it belongs to. The copy constructor and the destructor are out of line.
class BSPathingLocation
{
public:
    BSPathingLocation(const BSPathingLocation& a_other);
    ~BSPathingLocation();

    NiPoint3 point;   // 0x0
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    BSTSmartPointer<BSPathingCell> spCell;   // 0x20
    uint16_t unk28;   // 0x28
    uint8_t unk2A;   // 0x2a
    uint8_t unk2B;   // 0x2b
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetClassType() const;

    BSPathingLocation location;   // 0x10
};

class PathingRequestRotate : public BSPathingRequest
{
public:
    static unsigned int GetClassType();   // 0x140798180 (the map binds no name to it: called as PathingRequestRotate_GetClassType below)
};

class BSVirtualPathingNode;
class BSPathingNode;
template <int N> class BSTSmallArrayHeapAllocator;
template <> class BSTSmallArrayHeapAllocator<1>
{
public:
    __declspec(align(8)) unsigned char ExtendedBuffer[0x80];   // 0x0: the array's own storage for a few items
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
    void SetLoadedVirtualNodeIndices(int a_first, int a_last);   // 0x14249cb80
    void operator delete(void* a_ptr) { MemoryManager::Instance().Deallocate(a_ptr, false); }

    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>> virtualNodes;   // 0x8
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> nodes;   // 0x90
};

// BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>>::Add(BSPathingLocation) and
// BSTArray<BSPathingNode, BSTArrayHeapAllocator>::Add(BSPathingLocation, NiPoint3): the arrays' own Add members.
unsigned int BSTArray_Add_QuestPathingRequest(BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<1>>* a_this, BSPathingLocation a_location);
unsigned int BSTArray_Add_PathBuilderClosePoint(BSTArray<BSPathingNode, BSTArrayHeapAllocator>* a_this, BSPathingLocation a_location, NiPoint3 a_point);

extern const NiPoint3 NiPoint3_ZERO_2;   // the point every node of a zero length path is placed at
unsigned int PathingRequestRotate_GetClassType();   // PathingRequestRotate::GetClassType

namespace
{
    // A path of zero length: the request's location twice in the solution's virtual nodes and twice in its nodes.
    bool BuildZeroLengthPath(const BSTSmartPointer<BSPathingRequest>& a_request, BSTSmartPointer<BSPathingSolution>& a_solution)
    {
        BSTArray_Add_QuestPathingRequest(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        BSTArray_Add_QuestPathingRequest(&a_solution.pPtr->virtualNodes, a_request.pPtr->location);
        a_solution.pPtr->SetLoadedVirtualNodeIndices(0, 1);
        NiPoint3 point = NiPoint3_ZERO_2;
        BSTArray_Add_PathBuilderClosePoint(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
        BSTArray_Add_PathBuilderClosePoint(&a_solution.pPtr->nodes, a_request.pPtr->location, point);
        return true;
    }

    class PathBuilderRotatePath
    {
    public:
        virtual bool BuildPath(const BSTSmartPointer<PathingRequestRotate>& a_request, BSTSmartPointer<BSPathingSolution>& a_solution) const
        {
            return BuildZeroLengthPath(a_request, a_solution);
        }
    };
}

class IPathBuilderFactoryBase
{
public:
    virtual ~IPathBuilderFactoryBase() {}
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const = 0;
};

// AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>: the builder's own BuildPath is inlined
class RotatePathBuilderFactory : public IPathBuilderFactoryBase, public PathBuilderRotatePath
{
public:
    virtual bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const;   // src: PC_PDB_2019 0x140799fe0 (AutoRegisterPathBuilderFactory<PathingRequestRotate, PathBuilderRotatePath>::BuildPath)
};

bool RotatePathBuilderFactory::AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests(const BSTSmartPointer<BSPathingRequest>& aspRequest, BSTSmartPointer<BSPathingSolution> aspRetSolution) const
{
    bool result;
    if (aspRequest && aspRequest->GetClassType() == PathingRequestRotate_GetClassType())   // PathingRequestRotate::GetClassType
    {
        BSTSmartPointer<PathingRequestRotate> spRequest(aspRequest);
        result = PathBuilderRotatePath::BuildPath(spRequest, aspRetSolution);
    }
    else
    {
        result = false;   // Q14: the result is assigned in both arms and returned once, as the game's single epilogue shows
    }
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderCommonRequests_2
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
