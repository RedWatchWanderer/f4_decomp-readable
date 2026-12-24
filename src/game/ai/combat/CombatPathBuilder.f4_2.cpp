// Functions of game/ai/combat/CombatPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSPathingLocation.h"

// @f4 0x1411e2f40
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatRayCastPath_BuildPath_BSScrapArray_BSNavmeshEdgeLocation_BSPathingLocation {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingCell;
struct BSNavmeshEdgeLocation;

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
        {
            apObject->DeleteThis();
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCountPolicy>& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
        {
            RefCountPolicy::Acquire(pObject);
        }
    }

    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
    }

    template <class U>
    BSTSmartPointer& operator=(const BSTSmartPointer<U, RefCountPolicy>& arOther)
    {
        T* pNew = arOther.pObject;
        T* pOld = pObject;
        if (pNew)
        {
            RefCountPolicy::Acquire(pNew);
        }
        pObject = pNew;
        if (pOld)
        {
            RefCountPolicy::Release(pOld);
        }
        return *this;
    }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}

    ~BSTArray()
    {
        if (this->data)
        {
            T* pItems = static_cast<T*>(this->data);
            uint32_t uiCount = this->size;
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                pItems[i].~T();
            }
            Allocator::Deallocate();
            this->size = 0;
        }
    }

    template <class U, class DestAllocator>
    bool CopyTo(BSTArray<U, DestAllocator>& arDest) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

struct BSNavmeshEdgeLocation
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class BSPathingNode
{
public:
    ~BSPathingNode();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
};

class CombatPathingRequest : public BSPathingRequest
{
};

class BSPathingLocation
{
public:
    BSPathingLocation();
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0
};

struct BSRayCastPathRequest
{
    uint32_t eType;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> EdgeArray;
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPathManager;
extern uint32_t BSPathManager_QInstance_local_static_guard;
extern BSPathManager BSPathManager_QInstance_instance;
void __cdecl atexit_BSPathManager_QInstance_instance();

class BSPathManager
{
public:
    BSPathManager();

    static BSPathManager* QInstance()
    {
        if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
        {
            BSPathManager_QInstance_local_static_guard |= 1;
            new (&BSPathManager_QInstance_instance) BSPathManager();
            atexit(atexit_BSPathManager_QInstance_instance);
        }
        return &BSPathManager_QInstance_instance;
    }

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
        const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray,
        const BSPathingLocation& arEnd,
        BSScrapArray<BSPathingNode>& arNodes,
        bool abFlag);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

class CombatRayCastPath
{
public:
    bool BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd);

protected:
    void BuildPath(BSRayCastPathRequest& arRequest);

public:
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSPathingLocation StartLocation;
    BSPathingLocation EndLocation;
    RAYCASTPATH_RESULT eResult;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;
};

// src: PC_PDB_2019 0x1411e2f40
bool CombatRayCastPath::BuildPath(const BSScrapArray<BSNavmeshEdgeLocation>& arEdgeArray, const BSPathingLocation& arEnd)
{
    StartLocation.uiFlags |= 2;
    EndLocation = arEnd;

    if (BSPathManagerUtils::QIsTaskletThread())
    {
        BSScrapArray<BSPathingNode> nodeArray;
        eResult = BSPathManager::QInstance()->GetRayCastPathToNavMesh(spRequest, arEdgeArray, EndLocation, nodeArray, false);
        nodeArray.CopyTo(PathNodeArray);
    }
    else
    {
        BSRayCastPathRequest rayCastRequest;
        rayCastRequest.EndLocation = arEnd;
        rayCastRequest.eType = 1;
        rayCastRequest.spRequest = spRequest;
        arEdgeArray.CopyTo(rayCastRequest.EdgeArray);
        BuildPath(rayCastRequest);
    }

    return eResult != RAYCASTPATH_RESULT_NONE;
}
}   // namespace ns_CombatRayCastPath_BuildPath_BSScrapArray_BSNavmeshEdgeLocation_BSPathingLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1411e3160
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_CombatRayCastPath_GetResult_BSPathingLocation {
// The engine builds and destroys the array base out of line; its special members are opt-in in the shared header.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// The counted, polymorphic base of every pathing request.  // src: PC_PDB_2019
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();                         // releases the request through its vtable

    uint32_t uiRefCount;                                 // 0x08
};

// A pathing request issued by the combat path builder.  // src: PC_PDB_2019
class CombatPathingRequest : public BSPathingRequest
{
};

// An intrusive counted pointer: copying takes a reference, destruction drops it.  // src: CommonLibF4
template <class T, template <class> class RefCount>
class BSTSmartPointer
{
public:
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefCount>& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr != 0)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    T* pPtr;                                             // 0x00
};

// The action a path node carries.  // src: PC_PDB_2019
class MovementMessage;

// One waypoint of a built path: where it is and how it leaves.  // src: PC_PDB_2019
class BSPathingNode
{
public:
    ~BSPathingNode();                                    // drops the location's cell and the action

    BSPathingLocation kLocation;                                                          // 0x00
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;    // 0x30
    NiPoint3 kTangent;                                                                    // 0x38
};

// A navmesh edge the ray cast walks.  // src: PC_PDB_2019
struct BSNavmeshEdgeLocation
{
    uint32_t uiHandle;                                   // 0x00
};

// The engine's dynamic array: the allocator and the element count are its bases.  // src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems != 0)
        {
            const uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i)
                pItems[i].~T();
            Deallocate();
            size = 0;
        }
    }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }

    template <class T2, class A2>
    bool CopyTo(BSTArray<T2, A2>& arDest) const;
};

// A BSTArray on the scrap heap.  // src: PC_PDB_2019
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// Outcome of a ray-cast path build.  // src: PC_PDB_2019
enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_RESULT_NONE = 0,
    RAYCASTPATH_RESULT_SUCCESS = 1
};

// Owns the navigation ray cast of the path builder.  // src: PC_PDB_2019
class BSPathManager
{
public:
    BSPathManager();

    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest,
                                               const BSScrapArray<BSNavmeshEdgeLocation>& arEdges,
                                               const BSPathingLocation& arStart,
                                               BSScrapArray<BSPathingNode>& arNodes,
                                               bool abAwayFromStart);
};

// BSPathingLocation::operator=
void BSPathingLocation_operator_assign(BSPathingLocation& arDest, const BSPathingLocation& arSource);

// The atexit destructor of the path manager singleton.
void atexit_BSPathManager_QInstance_instance();

extern unsigned char BSPathManager_QInstance_instance[];   // the path manager singleton's storage
extern unsigned int BSPathManager_QInstance_local_static_guard;      // its local static guard

inline BSPathManager& GetPathManager()
{
    if ((BSPathManager_QInstance_local_static_guard & 1) == 0)
    {
        BSPathManager_QInstance_local_static_guard |= 1;
        ::new (BSPathManager_QInstance_instance) BSPathManager();
        atexit(atexit_BSPathManager_QInstance_instance);
    }
    return *reinterpret_cast<BSPathManager*>(BSPathManager_QInstance_instance);
}

// A ray-cast path under construction by the combat path builder.  // src: PC_PDB_2019
class CombatRayCastPath
{
public:
    bool GetResult(BSPathingLocation& arLocation);

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;    // 0x00
    BSPathingLocation StartLocation;                                                      // 0x08
    BSPathingLocation EndLocation;                                                        // 0x38
    RAYCASTPATH_RESULT eResult;                                                           // 0x68
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathNodeArray;                          // 0x70
};

// src: PC_PDB_2019 0x1411e3160
bool CombatRayCastPath::GetResult(BSPathingLocation& arLocation)
{
    if (eResult == RAYCASTPATH_RESULT_NONE)
    {
        BSScrapArray<BSNavmeshEdgeLocation> kEdges;
        BSScrapArray<BSPathingNode> kNodes;

        const BSPathingLocation* pStart = &StartLocation;
        if ((pStart->uiFlags & 2u) > 0)
            pStart = &EndLocation;

        {
            BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spPathRequest(spRequest);
            bool bAwayFromStart = (StartLocation.uiFlags & 2u) > 0;

            eResult = GetPathManager().GetRayCastPathToNavMesh(spPathRequest, kEdges, *pStart, kNodes, !bAwayFromStart);
        }

        kNodes.CopyTo(PathNodeArray);

        if (eResult == RAYCASTPATH_RESULT_SUCCESS)
            BSPathingLocation_operator_assign(arLocation, PathNodeArray[PathNodeArray.size - 1].kLocation);
    }
    return eResult == RAYCASTPATH_RESULT_SUCCESS;

}
}   // namespace ns_CombatRayCastPath_GetResult_BSPathingLocation
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
