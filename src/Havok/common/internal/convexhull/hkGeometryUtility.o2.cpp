// Functions of Havok/common/internal/convexhull/hkGeometryUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <xmmintrin.h>
#include <limits.h>

// @f4 0x1416a1090
namespace ns_doSteepestDescent {
extern const hkReal real_38d1b717;
extern const hkReal real_3a83126f;

hkSimdReal getVolumeFromAxes_hkGeometryUtility(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes);
void getVolumeGradient_hkGeometryUtility(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                  hkSimdRealParameter FDstep, hkVector4* gradient);
void takeStepAxes_hkGeometryUtility(const hkMatrix3& axes, const hkVector4* gradient, hkSimdRealParameter stepSize,
                  hkMatrix3& axesOut);
hkSimdReal lineMinimize_hkGeometryUtility(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axes,
                       hkSimdRealParameter stepSize, const hkVector4* gradient, int maxIter);

// src: PC_PDB_2019 0x1416a1090
hkSimdReal doSteepestDescent(const void* vertexArray, int numVertices, int striding, const hkMatrix3& axesIn,
                            hkMatrix3& axesOut, int maxIter)
{
    hkSimdReal stepSize;
    hkSimdReal FDstep;
    const hkReal finiteDifferenceStep = real_38d1b717;
    FDstep.setFromFloat(finiteDifferenceStep);
    const hkReal initialStep = real_3a83126f;
    stepSize.setFromFloat(initialStep);
    hkSimdReal volume = getVolumeFromAxes_hkGeometryUtility(vertexArray, numVertices, striding, axesIn);
    axesOut = axesIn;

    hkVector4 gradient[2];
    for (int iteration = 0; iteration < maxIter; ++iteration)
    {
        const hkMatrix3 previousAxes = axesOut;
        getVolumeGradient_hkGeometryUtility(vertexArray, numVertices, striding, axesOut, FDstep, gradient);

        stepSize = lineMinimize_hkGeometryUtility(vertexArray, numVertices, striding, axesOut, stepSize, gradient, maxIter);
        const hkSimdReal acceptedStep = stepSize;
        if (acceptedStep.isLessZero())
            break;

        takeStepAxes_hkGeometryUtility(axesOut, gradient, stepSize, axesOut);
        const hkSimdReal previousVolume = volume;
        volume = getVolumeFromAxes_hkGeometryUtility(vertexArray, numVertices, striding, axesOut);
        if (previousVolume.isLess(volume))
        {
            volume = previousVolume;
            axesOut = previousAxes;
            break;
        }
        if (acceptedStep.isLess(hkSimdReal::fromFloat(10.0f * FLT_EPSILON)))
            break;
    }

    return volume;
}
}   // namespace ns_doSteepestDescent

// @f4 0x1416a12c0
namespace ns_MinBoundingSphereFinder_Find {
// Common/Base/Types/Geometry/Sphere/hkSphere.h: a center, with the radius in w.
class hkSphere {
public:
    hkSphere() {}
    hkSphere(const hkVector4& pt, hkReal radius) { m_pos = pt; m_pos(3) = radius; }

    hkVector4 m_pos;
};

extern const hkSimdReal epsilon_hkGeometryUtility;   // radius tolerance added to the result

namespace {

// Welzl's minimum bounding sphere search over a point set.
struct MinBoundingSphereFinder {
    // The sphere through up to four support points: center in xyz, squared radius in w. Only m_sphere is read
    // here; the other members are sized from the 0xb0 stride of m_simplex.
    struct SimplexBoundingSphere {
        hkVector4 m_sphere;
        hkVector4 m_support[4];
        hkVector4 m_basis[4];
        hkVector4 m_scratch;
        int m_numSupport;
    };

    void FindRecurse(hkVector4f* points, int numPoints, int numSupport);
    hkSphere Find();

    hkVector4f* m_points;
    int m_numPoints;
    int m_current;
    SimplexBoundingSphere m_simplex[5];
};

// src: PC_PDB_2019 0x1416a12c0
// The smallest sphere around the points, its radius widened by the tolerance; an empty set gives radius -1.
hkSphere MinBoundingSphereFinder::Find()
{
    hkSphere result;
    if (m_numPoints > 0) {
        FindRecurse(m_points, m_numPoints, 0);
        const hkVector4& sphere = m_simplex[m_current].m_sphere;
        hkSimdReal radius = sphere.getComponent<3>().sqrt() + epsilon_hkGeometryUtility;
        result.m_pos.setXYZ_W(sphere, radius);
    } else {
        result.m_pos.setZero();
        result.m_pos(3) = -1.0f;
    }
    return result;
}

}
}   // namespace ns_MinBoundingSphereFinder_Find

// @f4 0x1416a1b50
namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert {
extern hkSimdFloat32 g_vectorfConstants_33_m128_f32_0;

namespace {
struct MinBoundingSphereFinder {
    struct SimplexBoundingSphere {
        hkVector4f m_center;
        hkVector4f unk10;
        hkSimdFloat32 m_radiusSq;

        int GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const;
    };
};

// src: PC_PDB_2019 0x1416a1b50
int MinBoundingSphereFinder::SimplexBoundingSphere::GetFirstExternalVert(const hkArrayBase<hkVector4f>& verts, const hkVector4f& orientation) const
{
    hkSimdFloat32 best = g_vectorfConstants_33_m128_f32_0;
    int result = -1;
    for (int i = 0; i < verts.getSize(); i++) {
        hkVector4f d;
        d.setSub(verts[i], m_center);
        hkSimdFloat32 distSq = d.lengthSquared<3>();
        if (distSq.isGreaterEqual(m_radiusSq)) {
            hkSimdFloat32 score = verts[i].dot<3>(orientation);
            if (score.isLess(best)) {
                best = score;
                result = i;
            }
        }
    }
    return result;
}
}
}   // namespace ns_MinBoundingSphereFinder_SimplexBoundingSphere_GetFirstExternalVert

// @f4 0x1416a1c30
namespace ns_hkAlignedAllocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadContext {
    char unk00[0x58];
    void* allocator;  // 58
};

void* hkMemoryRouter_alignedAlloc(void* allocator, unsigned int size, unsigned int alignment);

// src: Windows import (TlsGetValue); allocates count 16-byte items with the alignment from this thread allocator. Name unknown.
void* hkAlignedAllocate_hkVector4f(unsigned int alignment, unsigned int count)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return hkMemoryRouter_alignedAlloc(context->allocator, count << 4, alignment);
}
}   // namespace ns_hkAlignedAllocate_hkVector4f

// @f4 0x1416a1c70
namespace ns_hkAlignedDeallocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    void* m_heap;
};

void hkAlignedDeallocate_hkVector4f(void* p) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, p);
}
}   // namespace ns_hkAlignedDeallocate_hkVector4f

// @f4 0x1416a1ca0
namespace ns_hkAllocateStack_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_hkVector4f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkVector4f

// @f4 0x1416a1cf0
namespace ns_hkDeallocateStack_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// src: reasoned name
struct Entry16 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_hkVector4f(Entry16* block, int count)
{
    int size = (count * (int)sizeof(Entry16) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace ns_hkDeallocateStack_hkVector4f

// @f4 0x1416a1e50
namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor {
// Reference: saved FNV Havok typed array allocation/copy helper; target initializes an inline four-element buffer before copying.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);template<class T>T* AllocateArray(int& count){int bytes=count*(int)sizeof(T);T* result=(T*)AllocBytes(&bytes);count=bytes/(int)sizeof(T);return result;}};extern Allocator hkContainerHeapAllocator_s_alloc;
struct SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor {__m128* data;int count,capacity;__m128 inlineData[4];SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor(const SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor&);};
SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor::SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor(const SmallArray_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor& other):data(inlineData),count(0),capacity(0x80000004){if(other.count>4){int n=other.count;data=hkContainerHeapAllocator_s_alloc.AllocateArray<__m128>(n);capacity=n;}int n=other.count;count=n;__m128* d=data;const __m128* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];}
}   // namespace ns_hkInplaceArray_hkVector4f_4_hkContainerHeapAllocator_ctor

// @f4 0x1416a1f10
namespace ns_hkLocalArray_hkVector4f_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct StackAllocator
{
    void* vtable;
    void* slabState;
    int32_t slabSize;
    char* cursor;
    char* end;
};

void* hkLifoAllocator_allocateFromNewSlab(StackAllocator* allocator, int32_t bytes);

struct ScratchEntry
{
    uint64_t first;
    uint64_t second;
};

inline void* AllocateStackEntries(int32_t count)
{
    StackAllocator* allocator = static_cast<StackAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    const int32_t bytes = (count * static_cast<int32_t>(sizeof(ScratchEntry)) + 127) & ~127;
    char* start = allocator->cursor;
    char* end = start + bytes;
    if (bytes > allocator->slabSize || end > allocator->end)
        return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
    allocator->cursor = end;
    return start;
}

struct ScratchArray
{
    ScratchEntry* entries;
    int32_t count;
    int32_t capacityAndFlags;
    ScratchEntry* localStorage;
    int32_t localCapacity;

    ScratchArray* hkLocalArray_hkVector4f_ctor(int32_t capacity);
};

ScratchArray* ScratchArray::hkLocalArray_hkVector4f_ctor(int32_t capacity)
{
    const int32_t kExternalStorage = INT_MIN;
    capacityAndFlags = kExternalStorage;
    localCapacity = capacity;
    entries = 0;
    count = 0;
    ScratchEntry* storage = capacity ? static_cast<ScratchEntry*>(AllocateStackEntries(capacity)) : 0;
    entries = storage;
    localStorage = storage;
    capacityAndFlags = capacity | kExternalStorage;
    return this;
}
}   // namespace ns_hkLocalArray_hkVector4f_ctor
