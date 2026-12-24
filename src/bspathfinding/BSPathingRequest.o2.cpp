// Functions of bspathfinding/BSPathingRequest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include <DirectXMath.h>
#include <xmmintrin.h>

// @f4 0x1424c4040
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSPathingAvoidNode {
struct Item {
    uint8_t unk00[0x24];
};

struct Arr {
    Item* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item** BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSPathingAvoidNode(Arr* arr, Item** out, Item** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_BSTArrayIterator_BSPathingAvoidNode

// @f4 0x1424c40f0
namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int {
struct Record;
struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

int BSTArrayBase_MoveItems(uint32_t* count, Record* buffer, uint32_t destinationIndex,
                    uint32_t sourceIndex, uint32_t moveCount, uint32_t elementSize);

void BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int(RecordArray* array, uint32_t first, uint32_t removeCount)
{
    const uint32_t count = array->count;
    const uint32_t trailing = count - first - removeCount;
    const uint32_t moveCount = trailing < removeCount ? trailing : removeCount;
    BSTArrayBase_MoveItems(&array->count, array->entries, first, count - moveCount, moveCount, 36);
    array->count -= removeCount;
}
}   // namespace ns_BSTArray_BSPathingAvoidNode_BSTArrayHeapAllocator_RemoveFast_u_int_u_int

// @f4 0x1424c4150
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 56);
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1424c41d0
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetSize {
// A place on the navmesh: 48 bytes with an out-of-line destructor (size and destructor from the PDB
// class facts). Its fields are left opaque here because their types are not in the shared headers.
// src: PC_PDB_2019 0x1424891c0
class BSPathingLocation {
public:
	~BSPathingLocation();

private:
	unsigned char pData[0x30];
};

// One start point of a path request: 56 bytes, a location at offset 0 followed by 8 more bytes (the
// element stride shows 56 bytes and that the location's destructor runs when an element is destroyed;
// what the last 8 bytes hold, and the member names, are inferred).
class BSPathingStart {
public:
	BSPathingLocation kLocation;
	unsigned char unknownTail[8];
};

// The heap allocator's grow functions (BSTArrayHeapAllocator::Allocate and ::Reallocate); the shared
// header does not declare them yet, so they are called as free functions taking the allocator.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
	uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x1424c41d0
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	bool SetSize(uint32_t aiNewSize);

private:
	void ConstructDefaultItems(uint32_t aiStartIndex, uint32_t aiCount);

	// DestructItems(aiStartIndex, aiCount): runs the destructor of aiCount elements from aiStartIndex.
	// Its code is shared with an identical copy whose name is bound elsewhere, so it is called by
	// its placeholder name.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount);
};

typedef BSTArray<BSPathingStart, BSTArrayHeapAllocator> BSPathingStartArray;

// Resizes the array to aiNewSize elements: growing allocates or reallocates the block and
// default-constructs the new elements, shrinking destroys the extra ones. Returns false
// only when the block could not grow.
// src: PC_PDB_2019 0x1424c41d0
template <>
bool BSPathingStartArray::SetSize(uint32_t aiNewSize)
{
	bool bResult = true;
	if (aiNewSize == 0) {
		BSPathingStart* pItems = static_cast<BSPathingStart*>(data);
		if (pItems) {
			const uint32_t uiCount = size;
			for (uint32_t i = 0; i < uiCount; ++i) {
				pItems[i].~BSPathingStart();
			}
			size = 0;
		}
	} else if (aiNewSize == size) {
		bResult = true;
	} else if (aiNewSize > capacity) {
		if (capacity == 0) {
			bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(BSPathingStart));
		} else {
			bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(BSPathingStart));
		}
		if (bResult) {
			ConstructDefaultItems(size, aiNewSize - size);
		}
	} else if (aiNewSize < size) {
		DestructItems(aiNewSize, size - aiNewSize);
	} else {
		ConstructDefaultItems(size, aiNewSize - size);
	}
	if (bResult) {
		size = aiNewSize;
	}
	return bResult;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_SetSize

// @f4 0x1424c42c0
namespace ns_BSTPathingFactoryManager_Write_BSPathingRequest {
class Listener;

class Source {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint32_t GetID();
    virtual void Attach(Listener* listener);
};

class Listener {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void SetID(uint32_t id);

    bool BSTPathingFactoryManager_Write_BSPathingRequest(Source** source);
};

// Binds to the source (or clears the id).
bool Listener::BSTPathingFactoryManager_Write_BSPathingRequest(Source** source) {
    if (*source) {
        uint32_t id = (*source)->GetID();
        SetID(id);
        (*source)->Attach(this);
    } else {
        SetID(0);
    }
    return true;
}
}   // namespace ns_BSTPathingFactoryManager_Write_BSPathingRequest
