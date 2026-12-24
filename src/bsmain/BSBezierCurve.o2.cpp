// Functions of bsmain/BSBezierCurve in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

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
namespace ns_BSBezierCurve_GenerateCurve_BSTArray_NiPoint3_BSTArrayHeapAllocator_u_int {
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

void BSBezierCurve_GenerateCurve_BSTArray_NiPoint3_BSTArrayHeapAllocator_u_int(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper_BSTArrayHeapAllocator(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSTArray_NiPoint3_BSTArrayHeapAllocator_u_int

// @f4 0x141cf7ae0
namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray_NiPoint3_u_int {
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

void BSBezierCurve_GenerateCurve_BSScrapArray_NiPoint3_u_int(Object* apThis, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	GenerateCurveHelper_BSScrapArrayAllocator(auiArg1, (unsigned int)auiArg2, apThis, &apThis->k18, apThis);
}
}   // namespace ns_BSBezierCurve_GenerateCurve_BSScrapArray_NiPoint3_u_int

// @f4 0x141cf7b10
namespace ns_BSBezierCurve_Clear {
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct ArrayPair { HeapArray first; HeapArray second; void Clear(); };
void ArrayPair::Clear() { first.Clear(); second.Clear(); }
}   // namespace ns_BSBezierCurve_Clear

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
