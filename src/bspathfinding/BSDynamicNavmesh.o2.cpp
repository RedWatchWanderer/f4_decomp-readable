// Functions of bspathfinding/BSDynamicNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "shared/ArrayCount.h"
#include "shared/DatabaseHandles.h"
#include "shared/InitObject.h"
#include "shared/InitializedOwner.h"
#include "NiPointer.h"
#include "types/BSNavmeshObstacleData.h"
#include "types/ScrapHeap.h"
#include "types/TESObjectCELL.h"
#include "shared/Visitor.h"

// @f4 0x1424e21b0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_ConnectExternalPortals {
class ScrapHeap;
namespace DynamicNavmesh {
class BuildThread {
public:
    struct ValidPortalLink {
        struct Triangle {
            void* navmesh;
            unsigned short triangleIndex;
            Triangle(const Triangle& other)
                : navmesh(other.navmesh), triangleIndex(other.triangleIndex) {}
        };
        struct Edge {
            Triangle triangle;
            unsigned edgeIndex;
        };
        Edge injected, current;
        float distance;
        ValidPortalLink(const ValidPortalLink& link)
            : injected(link.injected), current(link.current), distance(link.distance) {}
    };
};
}
typedef DynamicNavmesh::BuildThread::ValidPortalLink ValidPortalLink;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1424e21b0
void BSTArray<ValidPortalLink, BSScrapArrayAllocator>::ConstructItems<const ValidPortalLink&>(
    unsigned aiStartIndex, unsigned aiCount, const ValidPortalLink& aP0)
{
    ValidPortalLink* ploc = static_cast<ValidPortalLink*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) ValidPortalLink(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_ConnectExternalPortals

// @f4 0x1424e2350  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_DynamicNavmesh {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown_Point {
    float x;
    float y;
    float z;
};

// A rotation, translation and scale.  src: PC_PDB_2019 (NiTransform)
struct Unknown_Transform {
    __m128 rotate[3];
    Unknown_Point translate;
    float scale;
};

// An oriented box.  src: PC_PDB_2019 (BSNavmeshMath::OrientedBoundingBox)
struct Unknown_OrientedBox {
    Unknown_Transform Transform;
    Unknown_Point MinLocalPos;
    Unknown_Point MaxLocalPos;
};

// An axis-aligned box.  src: PC_PDB_2019 (BSNavmeshMath::AxisAlignedBoundingBox)
struct Unknown_AlignedBox {
    Unknown_Point Min;
    Unknown_Point Max;
};

class Unknown_Navmesh;

// A BSTArray of obstacle pointers on the heap allocator.
struct Unknown_ObstacleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// One queued change of a dynamic navmesh.  src: PC_PDB_2019 (DynamicNavmesh::OperationRecord layout)
struct Unknown_Record {
    uint32_t uiParentID;
    uint8_t Layer;
    Unknown_OrientedBox Bounds;
    Unknown_Navmesh* spNavmeshToInject;
    Unknown_AlignedBox NavmeshBounds;
    Unknown_ObstacleArray spObstaclesA;
    Unknown_ObstacleArray spUndercutObstaclesA;
};

// DynamicNavmesh::OperationRecord::operator=.  src: f4decomp_symbols.json
void DynamicNavmesh_OperationRecord_operator_assign(Unknown_Record* record, const Unknown_Record& other);

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Record* item) : item(item) {}
    Unknown_Record& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Record* item;
};

class Unknown_Array;

// BSTArray<DynamicNavmesh::OperationRecord>::SetSize and ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);
void BSTArray_ConstructItems_DynamicNavmesh(Unknown_Array* array, uint32_t index, uint32_t count, const Unknown_Record& item);

// A BSTArray<DynamicNavmesh::OperationRecord> on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Record* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Record*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Record* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Record*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Record& operator[](uint32_t index) { return static_cast<Unknown_Record*>(data)[index]; }

    // Copies every record of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_DynamicNavmesh(Unknown_Array& arDestArray);
};

bool Unknown_Array::BSTArray_CopyTo_DynamicNavmesh(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            Unknown_Record& dest = arDestArray[index++];
            DynamicNavmesh_OperationRecord_operator_assign(&dest, item);
        }
        BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Record))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                Unknown_Record& dest = arDestArray[index++];
                DynamicNavmesh_OperationRecord_operator_assign(&dest, item);
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Record));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_DynamicNavmesh(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_DynamicNavmesh

// @f4 0x1424e24d0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BSNavmeshObstacleData {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A reference-counted object whose count sits at 0x08.
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t m_uiRefCount;
};

// Holds a reference to an Unknown_Object.
class Unknown_Ptr {
public:
    Unknown_Ptr(const Unknown_Ptr& other) : object(other.object)
    {
        NiRefObject* held = other.object;
        if (held) {
            held->IncRef();
        }
        object = held;
    }
    Unknown_Ptr& operator=(const Unknown_Ptr& other)
    {
        NiRefObject* old = object;
        NiRefObject* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRef();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    NiRefObject* object;
};

// A position in the array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Ptr* item) : item(item) {}
    Unknown_Ptr& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Ptr* item;
};

class Unknown_Array;

void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_SetSize(Unknown_Array* array, uint32_t size);

// A BSTArray of references on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_Iterator begin()
    {
        Unknown_Ptr* first = nullptr;
        if (size) {
            first = static_cast<Unknown_Ptr*>(data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end()
    {
        Unknown_Ptr* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Ptr*>(data) + size;
        }
        return Unknown_Iterator(last);
    }

    Unknown_Ptr& operator[](uint32_t index) { return static_cast<Unknown_Ptr*>(data)[index]; }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(data) + index) Unknown_Ptr(item);
        }
    }

    // Copies every reference of this array into other; false when other cannot grow.
    bool BSTArray_CopyTo_BSNavmeshObstacleData(Unknown_Array& other);
};

bool Unknown_Array::BSTArray_CopyTo_BSNavmeshObstacleData(Unknown_Array& arDestArray)
{
    if (arDestArray.size >= size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_SetSize(&arDestArray, size);
        return true;
    } else {
        if (arDestArray.capacity < size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, size, sizeof(Unknown_Ptr))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t originalSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < originalSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_Ptr));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    new (&arDestArray[added]) Unknown_Ptr(item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BSNavmeshObstacleData

// @f4 0x1424e26b0  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_BSScrapArrayAllocator {
int32_t Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_BSScrapArrayAllocator(const void* arArray, const uint64_t* arValue, uint32_t aiStartIndex) {
    const uint32_t isize = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(arArray) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = aiStartIndex; i < isize && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(arArray) + 8);
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace ns_Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x1424e2700  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator {
// BSTArray<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator> // src: PDB 1.10.155
struct BSTArray_NavMesh_BSScrapArrayAllocator {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTSmartPointer<NavMesh> - single pointer member // src: PDB 1.10.155
struct BSTSmartPointer_NavMesh {
    void* pPtr;
};

// Find<BSTSmartPointer<NavMesh>,BSScrapArrayAllocator,BSTSmartPointer<NavMesh>> // src: PDB 1.10.155
int Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator(const BSTArray_NavMesh_BSScrapArrayAllocator* arArray, const BSTSmartPointer_NavMesh* arValue) {
    uint32_t iSize = arArray->base.size;
    int result = -1;
    uint32_t v4 = 0;
    __int64 index = 0;

    if (iSize != 0) {
        index = 0;
        do {
            if (result != -1)
                break;
            if (*(void**)((char*)arArray->allocator.data + index) == arValue->pPtr)
                result = v4;
            ++v4;
            index += 8;
        } while (v4 < iSize);
    }
    return result;
}
}   // namespace ns_Find_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_BSScrapArrayAllocator

// @f4 0x1424e2750  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_0ac9e295 {
// GridCellArray_ForEachAttachedCell_lambda_0ac9e295: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to BSDynamicNavmesh_lambda_0ac9e295_operator_call
// with the visitor, as long as it answers 1. When a start occupant is given, the walk begins at it (the occupants
// before it are passed over). Returns the last answer, 1 when the grid is empty. The grid, its occupants and the
// visitor are private stand-ins in own words.


struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
};


TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
uint32_t BSDynamicNavmesh_lambda_0ac9e295_operator_call(Visitor* visitor, TESObjectCELL* occupant);

uint32_t GridCellArray_ForEachAttachedCell_lambda_0ac9e295(GridCellArray* grid, Visitor* arFunctor, TESObjectCELL* apStartCell)
{
    uint32_t result = 1;
    for (uint32_t column = 0; column < grid->iDimension && result == 1; ++column)
    {
        for (uint32_t row = 0; row < grid->iDimension && result == 1; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(grid, column, row);
            if (occupant && occupant->cCellState == TESObjectCELL::CS_ATTACHED)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                result = BSDynamicNavmesh_lambda_0ac9e295_operator_call(arFunctor, occupant);
            }
        }
    }
    return result;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_0ac9e295

// @f4 0x1424e2800  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_0ac9e295 {
// addr: 0x140cf5760

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct LoadedCellLambda
{
    char pparentCell[8];
};

class TESObjectCELL
{
public:
    char pad00[0x44];
    uint8_t cCellState;
    bool IsAttached() const { return cCellState == ::TESObjectCELL::CS_ATTACHED; }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_0ac9e295(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult BSDynamicNavmesh_lambda_0ac9e295_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda operator()

class TES
{
public:
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_0ac9e295(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;
TESObjectCELL* TES_GetSkyCell(const TES* apTES);   // TES::GetSkyCell

// src: public PC_PDB_2019 0x140cf5760 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_0ac9e295(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = BSDynamicNavmesh_lambda_0ac9e295_operator_call(arFunc, cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_0ac9e295(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell(this);
            if (cell && cell->IsAttached())
                result = BSDynamicNavmesh_lambda_0ac9e295_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_0ac9e295

// @f4 0x1424e2900  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_InjectNewNavmeshes {
struct SortItem;
struct SortContext;

// Array of item pointers sorted in place.
struct SortArray
{
    void* pScrapHeap;
    SortItem** pBuffer;  // 0x08
    uint32_t uiAllocSize; // 0x10
    uint32_t pad14;
    uint32_t iSize;    // 0x18

    void HeapSort_InjectNewNavmeshes(SortContext* context);
};

void ArrayBuildHeap_InjectNewNavmeshes(SortArray* array, int index, uint32_t count, SortContext* context);

// Heap sort: builds the heap, then repeatedly moves the top item to the end and restores the heap.
void SortArray::HeapSort_InjectNewNavmeshes(SortContext* arFunctor)
{
    if (iSize <= 1)
        return;

    for (int i = (int)(iSize >> 1) - 1; i >= 0; --i)
        ArrayBuildHeap_InjectNewNavmeshes(this, i, iSize, arFunctor);

    for (int last = (int)iSize - 1; last > 0; --last)
    {
        SortItem*& first = pBuffer[0];
        SortItem*& end = pBuffer[last];
        SortItem* top = first;
        first = end;
        end = top;
        ArrayBuildHeap_InjectNewNavmeshes(this, 0, last, arFunctor);
    }
}
}   // namespace ns_HeapSort_InjectNewNavmeshes

// @f4 0x1424e29b0  bscore/bstarrayalg.inl:148
namespace ns_HeapSort_ConnectExternalPortals {
// src: PC_PDB_2019 0x1424e29b0

struct ValidPortalLink
{
	uint8_t data[0x38];
};

struct ValidPortalLinkArray
{
	void* pScrapHeap;   // 0x00
	ValidPortalLink* pBuffer;   // 0x08
	uint32_t uiAllocSize;       // 0x10
	uint32_t pad14;          // 0x14
	uint32_t iSize;           // 0x18
};

typedef int (*ValidPortalLinkCompare)(const ValidPortalLink&, const ValidPortalLink&);

void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t elementSize);
void ArrayBuildHeap_ConnectExternalPortals(ValidPortalLinkArray& array, uint32_t root, uint32_t count, ValidPortalLinkCompare& compare);

void HeapSort_ConnectExternalPortals(ValidPortalLinkArray& arArray, ValidPortalLinkCompare& arFunctor)
{
	uint32_t count = arArray.iSize;
	if (count > 1)
	{
		for (int32_t i = (int32_t)(count / 2) - 1; i >= 0; --i)
			ArrayBuildHeap_ConnectExternalPortals(arArray, i, arArray.iSize, arFunctor);

		for (int32_t last = (int32_t)arArray.iSize - 1; last > 0; --last)
		{
			ValidPortalLink scratch;
			BSTArrayInternal_SwapElements(arArray.pBuffer, &arArray.pBuffer[(uint32_t)last], &scratch, sizeof(ValidPortalLink));
			ArrayBuildHeap_ConnectExternalPortals(arArray, 0, last, arFunctor);
		}
	}
}
}   // namespace ns_HeapSort_ConnectExternalPortals

// @f4 0x1424e2a40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
// Element: 0x10 stride, clear-flag dword at +0x08.
struct Elem119 {
    char pad1[8];           // Q4 debt (0x00-0x07)
    uint64_t pNext;           // +0x08
};

typedef void (*Cb119)(Elem119*, void*);

extern void ScrapHeap_Deallocate(void*, void*);

// Stand-in (Q5 flagged until include/ has the class).
class BSTScatterTableBase {
public:
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t uiSize;           // +0x04 count
    uint32_t uiFree;           // +0x08 mirror
    uint32_t uiLastFree;           // +0x0c mirror
    char pad2[8];           // Q4 debt (0x10-0x17)
    void* pThreadScrapHeap;              // +0x18 allocator
    void* pTable;              // +0x20 data

    uint32_t BSTScatterTableBase_KillTable_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Cb119 cb, uint8_t flag);
};

uint32_t BSTScatterTableBase::BSTScatterTableBase_KillTable_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Cb119 aFunctor, uint8_t abFreeMemory)
{
    Elem119* pentry = (Elem119*)pTable;
    if (pentry) {
        uint32_t uisize = uiSize;
        while (uisize != 0) {
            --uisize;
            if (pentry->pNext != 0) {
                aFunctor(pentry, (char*)pentry + 2);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(pThreadScrapHeap, pTable);
            uiSize = 0;
            pTable = 0;
        }
    } else {
        uiSize = 0;
    }
    uint32_t r = uiSize;
    uiFree = r;
    uiLastFree = r;
    return r;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x1424e2ae0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSDynamicNavmesh {
struct BSTScatterTableEntry_unsigned_short_unsigned_short {
    uint16_t Key;
    uint16_t Value;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;

    void Set(const uint16_t& newKey, const uint16_t& newValue, BSTScatterTableEntry_unsigned_short_unsigned_short* nextEntry) {
        Key = newKey;
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_short_unsigned_short* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_ushort(ScatterTable* table, BSTScatterTableEntry_unsigned_short_unsigned_short* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_short_unsigned_short* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_short* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint16_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_short_unsigned_short* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_short_unsigned_short* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry_unsigned_short_unsigned_short* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_ushort(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_short_unsigned_short* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short), phead, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_short));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSDynamicNavmesh

// @f4 0x1424e2c70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" bool BSTScatterTableKernel_SetAt_BSDynamicNavmesh(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(void* self);

extern "C" void BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableScrapAllocator_BSTScatterTableKernel(void* self, void* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(aKey), 0);
    uint32_t r14d = local;
    while (!BSTScatterTableKernel_SetAt_BSDynamicNavmesh(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), r14d, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x1424e2d00  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_InjectNewNavmeshes {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_ctor_InjectNewNavmeshes(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_ctor_InjectNewNavmeshes

// @f4 0x1424e2d30  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_DynamicNavmesh_NavmeshPartition_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_DynamicNavmesh_NavmeshPartition_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_DynamicNavmesh_NavmeshPartition_ctor

// @f4 0x1424e2d60  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_ctor_ConnectExternalPortals {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_ctor_ConnectExternalPortals(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_ctor_ConnectExternalPortals

// @f4 0x1424e2d90  bscore/BSTArray.inl:43
namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NavMeshInfo_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NavMeshInfo_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1424e2db0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InjectedNavmeshRecord {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_InjectedNavmeshRecord: construct the array allocator and base, then return it.
void* BSTArray_ctor_InjectedNavmeshRecord(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_InjectedNavmeshRecord

// @f4 0x1424e2dd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_InjectNewNavmeshes {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_InjectNewNavmeshes(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_InjectNewNavmeshes

// @f4 0x1424e2e00  bscore/BSTArray.inl:43
namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_ctor

// @f4 0x1424e2e30  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NavmeshReplacementRecord {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_NavmeshReplacementRecord: construct the array allocator and base, then return it.
void* BSTArray_ctor_NavmeshReplacementRecord(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_NavmeshReplacementRecord

// @f4 0x1424e2e50  bscore/BSTArray.inl:43
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_ctor

// @f4 0x1424e2e70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PrecutActivationRecord {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_PrecutActivationRecord: construct the array allocator and base, then return it.
void* BSTArray_ctor_PrecutActivationRecord(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_PrecutActivationRecord

// @f4 0x1424e2e90  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ConnectExternalPortals {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_ConnectExternalPortals(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_ConnectExternalPortals

// @f4 0x1424e2ec0  bscore/BSTArray.inl:102
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve.
// src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);


// A NiPointer<BSNavmeshObstacleData>.  src: PC_PDB_2019 (class name)
class Unknown_Ptr {
public:
    Unknown_Ptr(const Unknown_Ptr& other) : pObject(other.pObject)
    {
        BSNavmeshObstacleData* held = other.pObject;
        if (held) {
            held->IncRefCount();
        }
        pObject = held;
    }

    BSNavmeshObstacleData* pObject;
};

// A BSTArray<NiPointer<BSNavmeshObstacleData> > on the heap allocator.  src: PC_PDB_2019 0x1424e2ec0
class Unknown {
public:
    const Unknown_Ptr* begin() const
    {
        const Unknown_Ptr* first;
        if (base.size == 0) {
            first = nullptr;
        } else {
            first = static_cast<const Unknown_Ptr*>(allocator.data);
        }
        return first;
    }
    const Unknown_Ptr* end() const
    {
        const Unknown_Ptr* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_Ptr*>(allocator.data) + base.size;
        }
        return last;
    }

    void Add(const Unknown_Ptr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown_Ptr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_Ptr*>(allocator.data) + index) Unknown_Ptr(item);
        }
    }

    // Builds the array as a copy of aCopy.  src: PC_PDB_2019 0x1424e2ec0 (copy constructor)
    Unknown* BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(const Unknown& aCopy);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Unknown* Unknown::BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(const Unknown& aCopy)
{
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&base);
    Unknown_Functor functor;
    functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = &allocator;
    BSTArrayBase_InitialReserve(&base, functor, aCopy.base.size, sizeof(Unknown_Ptr));
    const Unknown_Ptr* item = aCopy.begin();
    const Unknown_Ptr* last = aCopy.end();
    for (; item != last; ++item) {
        Add(*item);
    }
    return this;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh

// @f4 0x1424e30f0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_unsigned_short_unsigned_short_ctor {
extern const char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTDefaultScrapScatterTable_unsigned_short_unsigned_short {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTDefaultScrapScatterTable_unsigned_short_unsigned_short* BSTDefaultScrapScatterTable_unsigned_short_unsigned_short_ctor(BSTDefaultScrapScatterTable_unsigned_short_unsigned_short* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_unsigned_short_unsigned_short_ctor

// @f4 0x1424e3150  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ushort {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_ushort(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_ushort

// @f4 0x1424e31b0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_NavMesh {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_NavMesh(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_NavMesh

// @f4 0x1424e31f0  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
extern const char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t pThreadScrapHeap;
    uint64_t pTable;
};

struct BSTScatterTableBase {
    int field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    Handle handle;
};

BSTScatterTableBase* BSTScatterTableBase_ctor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(BSTScatterTableBase* entry)
{
    entry->pTerminator = BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
    entry->uiSize = 0;
    entry->uiFree = 0;
    entry->uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x1424e3270  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ushort {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ushort(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ushort

// @f4 0x1424e32b0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_unsigned_short_unsigned_short_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_unsigned_short_unsigned_short_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_unsigned_short_unsigned_short_ctor

// @f4 0x1424e3390
namespace ns_DynamicNavmesh_BuildTask_ctor {
struct ArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;

    ArrayStorage();
};

struct ArrayCount
{
    uint32_t iSize;

    ArrayCount();
};

struct Array
{
    ArrayStorage storage;
    ArrayCount length;
};

struct Collection
{
    uint32_t uiRefCount;
    Array BuildOperationsA;
    Array BuildPrecutTogglesA;
    Array BuildNewNavmeshesToPrecutA;

    Collection() : uiRefCount(0) {}
    Collection* DynamicNavmesh_BuildTask_ctor();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArrayCount* BSTArrayBase_ctor(ArrayCount* count);

inline ArrayStorage::ArrayStorage()
{
    BSTArrayHeapAllocator_ctor(this);
}

inline ArrayCount::ArrayCount()
{
    BSTArrayBase_ctor(this);
}

Collection* Collection::DynamicNavmesh_BuildTask_ctor()
{
    this->Collection::Collection();
    return this;
}
}   // namespace ns_DynamicNavmesh_BuildTask_ctor

// @f4 0x1424e3480
namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_ctor_BSDynamicNavmesh {
extern "C" void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(void* dst, void* src);

struct NavmeshReplacementRecord {
    void* pInfo;
    void* spNewNavmesh;
    void* spOriginalNavmesh;
    uint8_t unk18[0x18];
};

struct RefCounted {
    uint8_t unk00[0x30];
    volatile long refCount;
};

extern "C" NavmeshReplacementRecord* DynamicNavmesh_BuildThread_NavmeshReplacementRecord_ctor(NavmeshReplacementRecord* self, NavmeshReplacementRecord* src)
{
    self->pInfo = src->pInfo;
    self->spNewNavmesh = src->spNewNavmesh;
    void* p08 = src->spNewNavmesh;
    if (p08 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted*>(p08)->refCount);
    }
    self->spOriginalNavmesh = src->spOriginalNavmesh;
    void* p10 = src->spOriginalNavmesh;
    if (p10 != nullptr) {
        _InterlockedIncrement(&static_cast<RefCounted*>(p10)->refCount);
    }
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(reinterpret_cast<uint8_t*>(self) + 0x18, reinterpret_cast<uint8_t*>(src) + 0x18);
    return self;
}
}   // namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_ctor_BSDynamicNavmesh

// @f4 0x1424e34d0
namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_ctor_BSDynamicNavmesh_2 {
class NavMesh;
class BSNavmeshObstacleData;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy> class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer();

private:
    T* pointer;
};


// The shared array declarations do not yet expose these constructors.
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class DynamicNavmesh {
    class BuildThread {
        struct NavmeshReplacementRecord {
            NavmeshReplacementRecord();

            uint64_t navmeshKey;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> previousNavmesh;
            BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount> replacementNavmesh;
            BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> obstacles;
        };
    };
};

// src: PC_PDB_2019 0x1424e34d0
DynamicNavmesh::BuildThread::NavmeshReplacementRecord::NavmeshReplacementRecord() {}
}   // namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_ctor_BSDynamicNavmesh_2

// @f4 0x1424e3510
namespace ns_DynamicNavmesh_OperationRecord_ctor_BSDynamicNavmesh {
__declspec(align(16)) struct NiMatrix3 {
    float m_pEntry[3][4];

    void CopyFrom(const NiMatrix3& other)
    {
        _mm_store_ps(m_pEntry[0], _mm_load_ps(other.m_pEntry[0]));
        _mm_store_ps(m_pEntry[1], _mm_load_ps(other.m_pEntry[1]));
        _mm_store_ps(m_pEntry[2], _mm_load_ps(other.m_pEntry[2]));
    }
};

__declspec(align(16)) struct NiTransform {
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;

    void CopyFrom(const NiTransform& other)
    {
        m_Rotate.CopyFrom(other.m_Rotate);
        m_fScale = 1.0f;
        _mm_store_ps(&m_Translate.x, _mm_load_ps(&other.m_Translate.x));
    }
};

// Object counted by an intrusive reference count at +0x30.
struct CountedObject;

// BSTArray of counted pointers; BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh is its copy constructor.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    PointerArray* BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(const PointerArray& other);
};

struct OperationRecord {
    uint32_t uiParentID;
    uint8_t Layer;
    NiTransform Bounds_Transform;
    NiPoint3 Bounds_MinLocalPos;
    NiPoint3 Bounds_MaxLocalPos;
    uint64_t unk68;
    CountedObject* spNavmeshToInject;
    NiPoint3 NavmeshBounds_Min;
    NiPoint3 NavmeshBounds_Max;
    PointerArray spObstaclesA;
    PointerArray spUndercutObstaclesA;

    OperationRecord* DynamicNavmesh_OperationRecord_ctor(const OperationRecord& other);
};

// Copies every member of other into this entry, taking a reference on the counted object.
OperationRecord* OperationRecord::DynamicNavmesh_OperationRecord_ctor(const OperationRecord& other)
{
    uiParentID = other.uiParentID;
    Layer = other.Layer;
    Bounds_Transform.CopyFrom(other.Bounds_Transform);
    Bounds_MinLocalPos = other.Bounds_MinLocalPos;
    Bounds_MaxLocalPos = other.Bounds_MaxLocalPos;
    spNavmeshToInject = other.spNavmeshToInject;
    if (other.spNavmeshToInject)
        _InterlockedIncrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(other.spNavmeshToInject) + 0x30));
    NavmeshBounds_Min = other.NavmeshBounds_Min;
    NavmeshBounds_Max = other.NavmeshBounds_Max;
    spObstaclesA.BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(other.spObstaclesA);
    spUndercutObstaclesA.BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_ctor_BSDynamicNavmesh(other.spUndercutObstaclesA);
    return this;
}
}   // namespace ns_DynamicNavmesh_OperationRecord_ctor_BSDynamicNavmesh

// @f4 0x1424e35f0
namespace ns_DynamicNavmesh_OperationRecord_ctor_BSDynamicNavmesh_2 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace DynamicNavmesh {
// One change made to a navmesh at run time.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class OperationRecord {
public:
    OperationRecord();

    uint8_t unknown00[0x4c];
    float Bounds_Transform_m_fScale;
    uint8_t unknown50[0x20];
    void* spNavmeshToInject;
    uint8_t unknown78[0x18];
    BSTArray spObstaclesA;
    BSTArray spUndercutObstaclesA;
};

// src: modding community (Buffout 4 PDB)
OperationRecord::OperationRecord() : Bounds_Transform_m_fScale(1.0f), spNavmeshToInject(0)
{
}
}
}   // namespace ns_DynamicNavmesh_OperationRecord_ctor_BSDynamicNavmesh_2

// @f4 0x1424e3660
namespace ns_BSScrapArray_dtor_InjectNewNavmeshes {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_InjectNewNavmeshes();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_InjectNewNavmeshes()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_dtor_InjectNewNavmeshes

// @f4 0x1424e3690
namespace ns_BSScrapArray_DynamicNavmesh_NavmeshPartition_dtor {
struct BSScrapArray_DynamicNavmesh_NavmeshPartition {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_DynamicNavmesh_NavmeshPartition_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_DynamicNavmesh_NavmeshPartition* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_DynamicNavmesh_NavmeshPartition::BSScrapArray_DynamicNavmesh_NavmeshPartition_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_DynamicNavmesh_NavmeshPartition_dtor

// @f4 0x1424e36c0
namespace ns_BSScrapArray_dtor_ConnectExternalPortals {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_ConnectExternalPortals();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_ConnectExternalPortals()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_dtor_ConnectExternalPortals

// @f4 0x1424e36f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_dtor {
struct NavMeshInfo;  // NavMeshInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NavMeshInfo*, BSTArrayHeapAllocator>
struct NavMeshInfoPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NavMeshInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NavMeshInfoPtrArray::BSTArray_NavMeshInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NavMeshInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1424e3730  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InjectedNavmeshRecord {
struct RefA {
    void** vtable;
    volatile long refCount;
};

struct RefB {
    void** vtable;
    uint8_t body[0x28];
    volatile long refCount;
};

struct Entry {
    RefA* first;
    RefB* second;
    uint8_t tail[0x10];
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_dtor(void* p);

typedef void (*DtorFnA)(RefA*, int);
typedef void (*DtorFnB)(RefB*, int);

static inline void ReleaseA(RefA* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnA)obj->vtable[0])(obj, 1);
        }
    }
}

static inline void ReleaseB(RefB* obj)
{
    if (obj) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            ((DtorFnB)obj->vtable[0])(obj, 1);
        }
    }
}

void BSTArray_dtor_InjectedNavmeshRecord(EntryArray* arr)
{
    if (arr->data) {
        if (arr->size) {
            uint8_t* base = (uint8_t*)arr->data + 8;
            Entry* e = (Entry*)base;
            uint64_t count = arr->size;
            do {
                ReleaseB(*(RefB**)((uint8_t*)e + 0x10));
                ReleaseA(*(RefA**)e);
                e = (Entry*)((uint8_t*)e + 0x20);
                --count;
            } while (count != 0);
        }
        arr->Deallocate();
        arr->size = 0;
    }
    BSTArrayBase_dtor((uint8_t*)arr + 0x10);
    BSTArrayHeapAllocator_dtor(arr);
}
}   // namespace ns_BSTArray_dtor_InjectedNavmeshRecord

// @f4 0x1424e37c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_InjectNewNavmeshes {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_InjectNewNavmeshes();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_InjectNewNavmeshes()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_InjectNewNavmeshes

// @f4 0x1424e37f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_dtor {
struct BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator::BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_DynamicNavmesh_NavmeshPartition_BSScrapArrayAllocator_dtor

// @f4 0x1424e3820  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NavmeshReplacementRecord {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_BuildThread(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_NavmeshReplacementRecord(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_BuildThread(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_dtor_NavmeshReplacementRecord

// @f4 0x1424e3860  bscore/BSTArray.inl:155
namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_OperationRecord(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_dtor(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_OperationRecord(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_DynamicNavmesh_OperationRecord_BSTArrayHeapAllocator_dtor

// @f4 0x1424e38a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PrecutActivationRecord {
struct DynamicNavmesh_PrecutActivationRecord;  // DynamicNavmesh::PrecutActivationRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DynamicNavmesh::PrecutActivationRecord, BSTArrayHeapAllocator>
struct DynamicNavmesh_PrecutActivationRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_PrecutActivationRecord();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DynamicNavmesh_PrecutActivationRecordArray::BSTArray_dtor_PrecutActivationRecord()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_PrecutActivationRecord

// @f4 0x1424e38e0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ConnectExternalPortals {
struct AllocatorArray {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_ConnectExternalPortals();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_ConnectExternalPortals()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_ConnectExternalPortals

// @f4 0x1424e3a20  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_NavMesh {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);
struct NavMesh {
    virtual void ReleaseThis(uint32_t flags) = 0;
    uint8_t pad08[0x28];
    long uiRefCount;
};
struct SmartPtr {
    NavMesh* ptr;
    ~SmartPtr() {
        NavMesh* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) p->ReleaseThis(1);
    }
};
struct Page { SmartPtr cBuffer[32]; Page* pNext; };
// Releases remaining smart pointers and resets queue pages.
// src: reasoned name
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; SmartPtr* pCurrAddPos; SmartPtr* pCurrHeadPos; uint32_t Size;
    void PopFront() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        BSTObjectArenaScrapAlloc_Deallocate(this, pHead); pHead = next;
    }
    ~BSTObjectArena();
};
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) { pCurrHeadPos->~SmartPtr(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[32]) PopFront(); --Size; }
    while (pHead != NULL) { PopFront(); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    while (pAvail != NULL) { Page* next = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_NavMesh

// @f4 0x1424e3b50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t key;
    uint16_t Value;
    uint32_t unk04;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(uint16_t* key, uint16_t* value);


struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTable;

    void BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();
};

void BSTScatterTableBase::BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator()
{
    BSTScatterTableEntry_unsigned_short_unsigned_short* entry = pTable;
    if (entry)
    {
        uint32_t remaining = uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_ushort(&entry->key, &entry->Value);
                entry->pNext = 0;
            }
            ++entry;
        }
        pThreadScrapHeap->Deallocate(pTable);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
    }
    uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x1424e3c50  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_DynamicNavmesh {
struct MemoryManager;
struct BuildTask
{
    long uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void DynamicNavmesh_BuildTask_dtor(BuildTask* data);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* buffer, bool aligned);

struct BSTSmartPointer_DynamicNavmesh_BuildTask
{
    BuildTask* pPtr;

    void BSTSmartPointer_dtor_DynamicNavmesh();
};

void BSTSmartPointer_DynamicNavmesh_BuildTask::BSTSmartPointer_dtor_DynamicNavmesh()
{
    BuildTask* held = pPtr;
    if (held && !_InterlockedDecrement(&held->uiRefCount))
    {
        DynamicNavmesh_BuildTask_dtor(held);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_DynamicNavmesh

// @f4 0x1424e3cb0
namespace ns_DynamicNavmesh_BuildTask_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray of plain elements.
struct PlainArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// BSTArray whose elements have destructors.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_DestructItems_OperationRecord(uint32_t start, uint32_t count);

    void Destroy()
    {
        if (allocator.data)
        {
            BSTArray_DestructItems_OperationRecord(0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

struct BuildTask
{
    const void* const* vtable;
    ItemArray BuildOperationsA;
    PlainArray BuildPrecutTogglesA;
    PlainArray BuildNewNavmeshesToPrecutA;

    void DynamicNavmesh_BuildTask_dtor();
};

// Tears the three arrays down in reverse order.
void BuildTask::DynamicNavmesh_BuildTask_dtor()
{
    BuildNewNavmeshesToPrecutA.Destroy();
    BuildPrecutTogglesA.Destroy();
    BuildOperationsA.Destroy();
}
}   // namespace ns_DynamicNavmesh_BuildTask_dtor

// @f4 0x1424e3d60
namespace ns_DynamicNavmesh_BuildThread_dtor {
struct BuildThread;
struct BuildTask;

struct Member68_Object
{
	char data[0x18];
};

struct BuildThread
{
	char pad00[0x50];
	BSTArrayHeapAllocator k50;
	unsigned int CurrentNavmeshReplacementsA_iSize;
	char pad64[0x4];
	Member68_Object InjectedNavmeshesA;
	BSTArrayHeapAllocator k80;
	unsigned int PreviousInjectedNavmeshesA_iSize;
	char pad94[0x4];
	unsigned __int64 HasWork;
	unsigned __int64 WorkComplete;
	BuildTask* spBuildTask;
};

struct BuildTask
{
	volatile long uiRefCount;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void DynamicNavmesh_BuildTask_dtor(BuildTask*);
void MemoryManager_UpdateInitState(void*, void*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTArray_dtor_InjectedNavmeshRecord(void*);
void BSTArray_DestructItems_BuildThread(void*, unsigned int, unsigned int);
void BSThread_dtor(BuildThread*);

void DynamicNavmesh_BuildThread_dtor(BuildThread* apThis)
{
	BuildTask* pa82 = apThis->spBuildTask;
	if (pa82)
	{
	if (!_InterlockedDecrement(&pa82->uiRefCount))
	{
	DynamicNavmesh_BuildTask_dtor(pa82);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(pa82, false);
	}
	}
	CloseHandle((void*)apThis->WorkComplete);
	CloseHandle((void*)apThis->HasWork);
	if (apThis->k80.data)
	{
	apThis->k80.Deallocate();
	apThis->PreviousInjectedNavmeshesA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->PreviousInjectedNavmeshesA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k80);
	BSTArray_dtor_InjectedNavmeshRecord(&apThis->InjectedNavmeshesA);
	if (apThis->k50.data)
	{
	BSTArray_DestructItems_BuildThread(&apThis->k50, 0, apThis->CurrentNavmeshReplacementsA_iSize);
	apThis->k50.Deallocate();
	apThis->CurrentNavmeshReplacementsA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->CurrentNavmeshReplacementsA_iSize);
	BSTArrayHeapAllocator_dtor(&apThis->k50);
	BSThread_dtor(apThis);
}
}   // namespace ns_DynamicNavmesh_BuildThread_dtor

// @f4 0x1424e3e60
namespace ns_DynamicNavmesh_BuildThread_InjectedNavmeshRecord_dtor {
struct NavMesh {
    void* vtable;
    uint8_t unk08[0x28];
    volatile long uiRefCount;
};

struct BSPathingCell {
    void* vtable;
    volatile long uiRefCount;
};

struct InjectedNavmeshRecord {
    uint8_t unk00[0x8];
    BSPathingCell* spParentCell;
    uint8_t unk10[0x8];
    NavMesh* spNavmesh;
};

extern "C" void DynamicNavmesh_BuildThread_InjectedNavmeshRecord_dtor(InjectedNavmeshRecord* self)
{
    NavMesh* p18 = self->spNavmesh;
    if (p18 != nullptr) {
        if (_InterlockedDecrement(&p18->uiRefCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p18);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p18, 1);
        }
    }
    BSPathingCell* p08 = self->spParentCell;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->uiRefCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p08);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p08, 1);
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_InjectedNavmeshRecord_dtor

// @f4 0x1424e3eb0
namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_dtor {
extern "C" void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(void* self);

struct NavMesh {
    virtual ~NavMesh();
    uint8_t unk08[0x28];
    volatile long uiRefCount;
};

struct NavmeshReplacementRecord {
    uint8_t unk00[0x8];
    NavMesh* spNewNavmesh;
    NavMesh* spOriginalNavmesh;
    uint8_t unk18[0x8];
};

extern "C" void DynamicNavmesh_BuildThread_NavmeshReplacementRecord_dtor(NavmeshReplacementRecord* self)
{
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
    NavMesh* p10 = self->spOriginalNavmesh;
    if (p10 != nullptr) {
        if (_InterlockedDecrement(&p10->uiRefCount) == 0) {
            delete p10;
        }
    }
    NavMesh* p08 = self->spNewNavmesh;
    if (p08 != nullptr) {
        if (_InterlockedDecrement(&p08->uiRefCount) == 0) {
            delete p08;
        }
    }
}
}   // namespace ns_DynamicNavmesh_BuildThread_NavmeshReplacementRecord_dtor

// @f4 0x1424e3f10
namespace ns_DynamicNavmesh_OperationRecord_dtor {
extern "C" void BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(void* self);

struct NavMesh {
    virtual ~NavMesh();
    uint32_t unk08[10];
    volatile long uiRefCount;
};

struct OperationRecord {
    uint64_t unk00[14];
    NavMesh* spNavmeshToInject;
    uint64_t NavmeshBounds[3];
    uint64_t spObstaclesA[3];
    uint64_t spUndercutObstaclesA[3];
};

extern "C" void DynamicNavmesh_OperationRecord_dtor(OperationRecord* self)
{
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&self->spUndercutObstaclesA);
    BSTArray_NiPointer_BSNavmeshObstacleData_BSTArrayHeapAllocator_dtor(&self->spObstaclesA);
    NavMesh* obj = self->spNavmeshToInject;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->uiRefCount) == 0) {
            delete obj;
        }
    }
}
}   // namespace ns_DynamicNavmesh_OperationRecord_dtor

// @f4 0x1424e3f80  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSDynamicNavmesh {
struct DynamicNavmesh_BuildTask {
    uint32_t uiRefCount;
};

struct BSTSmartPointer_DynamicNavmesh_BuildTask {
    DynamicNavmesh_BuildTask* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void DynamicNavmesh_BuildTask_dtor(DynamicNavmesh_BuildTask* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
BSTSmartPointer_DynamicNavmesh_BuildTask* BSTSmartPointer_operator_assign_DynamicNavmesh(BSTSmartPointer_DynamicNavmesh_BuildTask* handle, BSTSmartPointer_DynamicNavmesh_BuildTask* aRhs)
{
    DynamicNavmesh_BuildTask* incoming = aRhs->pPtr;
    DynamicNavmesh_BuildTask* ptmp = handle->pPtr;
    if (incoming != ptmp) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->uiRefCount));
        handle->pPtr = incoming;
        if (ptmp && _InterlockedDecrement(reinterpret_cast<long*>(&ptmp->uiRefCount)) == 0) {
            DynamicNavmesh_BuildTask_dtor(ptmp);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(ptmp, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSDynamicNavmesh
