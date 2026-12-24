// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141cf8980
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_ctor

// @f4 0x141cf8a00
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add {
// A point in 3D space.  src: modding community (Buffout 4 PDB)
struct NiPoint3 {
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}

    float x;
    float y;
    float z;
};

// The zero point.  src: reasoned (.data, copied into new samples)
extern NiPoint3 NiPoint3_ZERO_2;

// BSBezierCurve::Sample  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BezierSample {
    BezierSample() : point(NiPoint3_ZERO_2), t(0) {}

    NiPoint3 point;  // src: reasoned (starts at the zero point)
    uint32_t t;  // src: reasoned (0)
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BezierSampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t BezierSampleArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BezierSample));
    if (index != (uint32_t)-1) {
        new (&static_cast<BezierSample*>(data)[index]) BezierSample;
    }
    return index;
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_Add

// @f4 0x141cf8a80
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_AddUninitialized {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSBezierCurve_SampleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BSBezierCurve::Sample) */);
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141cf8ac0
namespace ns_BSTArray_ConstructDefaultItems_BSBezierCurve {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// A point in space.  src: PDB 1.10.155
struct NiPoint3 {
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = NiPoint3_ZERO_2;
        y = NiPoint3_ZERO_y;
        z = NiPoint3_ZERO_z;
    }
};

// One key sample of a spline: its position and its approximate distance.  src: PDB 1.10.155
struct BSBezierCurveSample {
    NiPoint3 Position;
    float fApproximateDistance;
};

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>::ConstructDefaultItems  // src: PDB 1.10.155
// Fills the given range of the array with default samples.
void BSTArray_ConstructDefaultItems_BSBezierCurve(BSTArrayHeapAllocator* pArray, uint32_t aiStartIndex, uint32_t aiCount)
{
    BSBezierCurveSample* pItem = (BSBezierCurveSample*)pArray->data + aiStartIndex;

    if (aiCount != 0) {
        for (uint64_t i = aiCount; i != 0; --i) {
            if (pItem != nullptr) {
                pItem->Position.SetToZero();
                pItem->fApproximateDistance = 0.0f;
            }
            ++pItem;
        }
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSBezierCurve

// @f4 0x141cf8b10
namespace ns_BSBezierCurve_Sample_SetApproximateDistance {
// movss dword ptr [rcx + 0xc], xmm1. // src: reasoned name

void BSBezierCurve_Sample_SetApproximateDistance(void* self, float a1)
{
    *(float*)((char*)self + 0xc) = a1;
}
}   // namespace ns_BSBezierCurve_Sample_SetApproximateDistance

// @f4 0x141cf8b20
namespace ns_BSBezierCurve_Sample_SetPosition {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4And8To8(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}
}   // namespace ns_BSBezierCurve_Sample_SetPosition

// @f4 0x141cf8b40
namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_SetSize {
struct BSBezierCurve_Sample;  // BSBezierCurve::Sample
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator>
struct BSBezierCurve_SampleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_BSBezierCurve(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool BSBezierCurve_SampleArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 16  /* sizeof(BSBezierCurve::Sample) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 16  /* sizeof(BSBezierCurve::Sample) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_BSBezierCurve(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_BSBezierCurve(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_BSBezierCurve_Sample_BSTArrayHeapAllocator_SetSize
