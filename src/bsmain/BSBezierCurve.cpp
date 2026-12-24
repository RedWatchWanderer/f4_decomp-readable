// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x141cf7a60
namespace ns_BSBezierCurve_ctor {
// addr: 0x141cf7a60
// src: reasoned from BSTArray pair layout and callee store widths;
//      byte-identical twin of verified 0x140124340

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct PairedArrays
{
    ArrayPairMember first;
    ArrayPairMember second;

    PairedArrays* BSBezierCurve_ctor();
};

PairedArrays* PairedArrays::BSBezierCurve_ctor()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace ns_BSBezierCurve_ctor

// @f4 0x141cf7ab0
namespace ns_BSBezierCurve_GenerateCurve_BSTArray {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void GenerateCurveHelper_BSTArrayHeapAllocator(unsigned __int64, unsigned int, Object*, void*, Object*);

void BSBezierCurve_GenerateCurve_BSTArray(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper_BSTArrayHeapAllocator(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSTArray

// @f4 0x141cf7ae0
namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
};

void GenerateCurveHelper_BSScrapArrayAllocator(unsigned __int64, unsigned int, Object*, void*, Object*);

void BSBezierCurve_GenerateCurve_BSScrapArray(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper_BSScrapArrayAllocator(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray

// @f4 0x141cf7b10
namespace ns_BSBezierCurve_Clear {
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair { HeapArray first; HeapArray second; void Clear(); };
void ArrayPair::Clear() { first.Clear(); second.Clear(); }
}   // namespace ns_BSBezierCurve_Clear

// @f4 0x141cf7b50
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSBezierCurve_GetPosition {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS


class BSBezierCurve {
public:
    NiPoint3 GetPosition(float afTime) const;

protected:
    float GetBernsteinValue(unsigned int degree, unsigned int index, float time) const;
    struct Sample;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<Sample, BSTArrayHeapAllocator> SamplesA;
};

extern "C" const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x141cf7b50
NiPoint3 BSBezierCurve::GetPosition(float afTime) const
{
    unsigned int index = 0;
    const unsigned int count = PointsA.size;
    float y = NiPoint3_ZERO.y;
    float z = NiPoint3_ZERO.z;
    NiPoint3 result(NiPoint3_ZERO.x, y, z);
    if (index < count) {
        const NiPoint3* point = static_cast<const NiPoint3*>(PointsA.data);
        do {
            const float weight = GetBernsteinValue(count - 1, index, afTime);
            const NiPoint3& controlPoint = *point;
            const NiPoint3 contribution = weight * controlPoint;
            z += contribution.z;
            result.z = z;
            result.x += contribution.x;
            y += contribution.y;
            result.y = y;
            ++point;
        } while (++index < count);
    }
    return result;
}
}   // namespace ns_BSBezierCurve_GetPosition
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x141cf7e00
namespace ns_BSBezierCurve_GetTangentAtDistance {
struct Object2
{
    float x;
    float y;
    float z;
    float time;
};

struct Object
{
    uint8_t unk00[0x18];
    Object2* points;
    uint8_t unk20[0x8];
    uint32_t count;
};

struct Delta
{
    float x;
    float y;
    float z;
};

void BSBezierCurve_GetTangentAtDistance(Object* object, float value, Delta* out)
{
    uint32_t count = object->count;
    float limit = 0.0f;
    if (count != 0)
        limit = object->points[count - 1].time;

    if (value > limit)
        value = limit;
    else if (!(value >= 0.0f))
        value = 0.0f;

    uint32_t index = 1;
    if (count <= 1)
        return;

    Object2* point = &object->points[1];
    while (index < count)
    {
        if (value > point->time)
        {
            ++index;
            ++point;
            continue;
        }
        Delta delta;
        delta.x = point->x - object->points[index - 1].x;
        delta.y = point->y - object->points[index - 1].y;
        delta.z = point->z - object->points[index - 1].z;
        *out = delta;
        return;
    }
}
}   // namespace ns_BSBezierCurve_GetTangentAtDistance

// @f4 0x141cf7ea0
namespace ns_BSBezierCurve_QApproximateLength {
// src: PDB 1.10.155
struct BSBezierCurveSample
{
    NiPoint3 Position;
    float fApproximateDistance;
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSBezierCurve
{
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<BSBezierCurveSample, BSTArrayHeapAllocator> SamplesA;
};

// BSBezierCurve::QApproximateLength  // src: PDB 1.10.155
float BSBezierCurve_QApproximateLength(BSBezierCurve* curve)
{
    if (curve->SamplesA.size != 0)
        return ((BSBezierCurveSample*)curve->SamplesA.data)[curve->SamplesA.size - 1].fApproximateDistance;

    return 0.0f;
}
}   // namespace ns_BSBezierCurve_QApproximateLength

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
extern NiPoint3 NiPoint3_ZERO;

// BSBezierCurve::Sample  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct BezierSample {
    BezierSample() : point(NiPoint3_ZERO), t(0) {}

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
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

// A point in space.  src: PDB 1.10.155
struct NiPoint3 {
    float x;
    float y;
    float z;

    void SetToZero()
    {
        x = NiPoint3_ZERO;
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
