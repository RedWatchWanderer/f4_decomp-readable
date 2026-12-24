// Functions of bspathfinding/VelocityObstacle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <new>

// @f4 0x142563480
namespace ns_VelocityObstacle_Polygon_AddVertex {
template <unsigned N>
class BSTSmallArrayHeapAllocator { char storage[N]; };

template <class T, class Allocator>
class BSTArray
{
public:
    uint32_t Add(const T& item);
    char data[0x98 - 0x18];
};

namespace VelocityObstacle {

class Polygon
{
public:
    void AddVertex(const NiPoint3& arVertex);

    NiPoint3 BoundsMin;                                             // 0x00
    NiPoint3 BoundsMax;                                             // 0x0c
    BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120> > Vertices;  // 0x18
};

// src: PC_PDB_2019 0x142563480
void Polygon::AddVertex(const NiPoint3& arVertex)
{
    float minX = BoundsMin.x;
    BoundsMin.x = (arVertex.x < minX) ? arVertex.x : minX;
    float maxX = BoundsMax.x;
    BoundsMax.x = (arVertex.x > maxX) ? arVertex.x : maxX;
    BoundsMin.y = (arVertex.y < BoundsMin.y) ? arVertex.y : BoundsMin.y;
    BoundsMax.y = (arVertex.y > BoundsMax.y) ? arVertex.y : BoundsMax.y;
    BoundsMin.z = (arVertex.z < BoundsMin.z) ? arVertex.z : BoundsMin.z;
    BoundsMax.z = (arVertex.z > BoundsMax.z) ? arVertex.z : BoundsMax.z;
    Vertices.Add(arVertex);
}

}
}   // namespace ns_VelocityObstacle_Polygon_AddVertex

// @f4 0x142563520
namespace ns_VelocityObstacle_Polygon_GetSide {
// Closest polygon edge to a point, then which side of that edge the point lies on.
// src: PDB 1.10.155

class BSNavmeshMath
{
public:
    static float DistanceFromSegment(const NiPoint3& point, const NiPoint3& start, const NiPoint3& end,
                                     bool* outFlag, NiPoint3* outClosest);
    static bool IsPointLeft(const NiPoint3& start, const NiPoint3& end, const NiPoint3& point);
};

// The polygon's point array: the count keeps the top bit of the size as the inline-storage mark,
// and the block below it holds either the heap pointer or the first inline point.
class PolygonPoints
{
public:
    NiPoint3* data() const
    {
        if ((m_base.size >> 31) != 0)
            return reinterpret_cast<NiPoint3*>(const_cast<BSTArrayHeapAllocator*>(&m_alloc));
        return static_cast<NiPoint3*>(m_alloc.data);
    }

    NiPoint3& operator[](uint32_t index) const { return data()[index]; }

    BSTArrayBase m_base;
    BSTArrayHeapAllocator m_alloc;
};

class Polygon
{
public:
    uint64_t m_unknown00;
    uint64_t m_unknown08;
    uint64_t m_unknown10;
    PolygonPoints m_points;
    uint64_t m_unknown30;
    uint64_t m_unknown38;
    uint64_t m_unknown40;
    uint64_t m_unknown48;
    uint64_t m_unknown50;
    uint64_t m_unknown58;
    uint64_t m_unknown60;
    uint64_t m_unknown68;
    uint64_t m_unknown70;
    uint64_t m_unknown78;
    uint64_t m_unknown80;
    uint64_t m_unknown88;
    uint64_t m_unknown90;
    uint32_t m_numSides;
};

bool VelocityObstacle_Polygon_GetSide(Polygon* self, const NiPoint3& point)
{
    float bestDist = FLT_MAX;
    int best = -1;
    for (uint32_t i = 0; i < self->m_numSides - 1; ++i)
    {
        float dist = BSNavmeshMath::DistanceFromSegment(point, self->m_points[i], self->m_points[i + 1], 0, 0);
        if (dist < bestDist)
        {
            bestDist = dist;
            best = i;
        }
    }
    return BSNavmeshMath::IsPointLeft(self->m_points[best], self->m_points[best + 1], point);
}
}   // namespace ns_VelocityObstacle_Polygon_GetSide

// @f4 0x142563670
namespace ns_VelocityObstacle_Polygon_CheckRay_VelocityObstacle {
static const float s_kfDenomEpsilon = 0.001f;

// Private: the shared headers do not define the engine's small-array allocator or its 120-byte size yet.
class BSTSmallArrayHeapAllocatorCore
{
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <unsigned int BUFFER_SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[BUFFER_SIZE + 8];
    } ExtendedBuffer;
};

template <class T, unsigned int COUNT>
class BSTSmallArray : protected BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(BSTSmallArrayHeapAllocator<sizeof(T) * COUNT>::QBuffer())[index];
    }
};

namespace VelocityObstacle
{
    class Polygon
    {
    public:
        struct CheckRayResult
        {
            float fRetFirstIntersection;
            float fRetLastIntersection;
            unsigned int uiRetFirstIntersectionEdge;
            unsigned int uiRetLastIntersectionEdge;
            bool bRetFirstIntersectionSign;
            bool bRetLastIntersectionSign;
        };

        unsigned int CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                              CheckRayResult& arResult) const;

    private:
        NiPoint3 BoundsMin;
        NiPoint3 BoundsMax;
        BSTSmallArray<NiPoint3, 10> Vertices;
    };

    // src: PC_PDB_2019 0x142563670
    unsigned int Polygon::CheckRay(const NiPoint3& arRayStart, const NiPoint3& arRayEnd, bool abPositiveOnly,
                                   CheckRayResult& arResult) const
    {
        unsigned int uiCrossings = 0;
        arResult.fRetFirstIntersection = FLT_MAX;
        arResult.bRetFirstIntersectionSign = true;
        arResult.bRetLastIntersectionSign = false;
        arResult.fRetLastIntersection = -FLT_MAX;

        for (unsigned int i = 0; i < Vertices.QSize() - 1; ++i)
        {
            const NiPoint3& arV0 = Vertices[i];
            const NiPoint3& arV1 = Vertices[i + 1];

            float fSide1 = (arRayStart.x - arV1.x) * (arRayEnd.y - arV1.y)
                         - (arRayEnd.x - arV1.x) * (arRayStart.y - arV1.y);
            float fSide0 = (arRayStart.x - arV0.x) * (arRayEnd.y - arV0.y)
                         - (arRayEnd.x - arV0.x) * (arRayStart.y - arV0.y);
            if (fSide0 * fSide1 <= 0.0f)
            {
                float fCross = (arV0.x - arRayStart.x) * (arV1.y - arRayStart.y)
                             - (arV1.x - arRayStart.x) * (arV0.y - arRayStart.y);
                if (fabsf(fCross - (fCross + fSide0 - fSide1)) > s_kfDenomEpsilon)
                {
                    float fT = fCross / (fCross - (fCross + fSide0 - fSide1));
                    if (!abPositiveOnly || fT >= 0.0f)
                    {
                        if (fT < arResult.fRetFirstIntersection)
                        {
                            arResult.fRetFirstIntersection = fT;
                            arResult.uiRetFirstIntersectionEdge = i;
                            arResult.bRetFirstIntersectionSign = fCross >= 0.0f;
                        }
                        if (fT > arResult.fRetLastIntersection)
                        {
                            arResult.fRetLastIntersection = fT;
                            arResult.uiRetLastIntersectionEdge = i;
                            arResult.bRetLastIntersectionSign = fCross >= 0.0f;
                        }
                        ++uiCrossings;
                    }
                }
            }
        }
        return uiCrossings;
    }
}
}   // namespace ns_VelocityObstacle_Polygon_CheckRay_VelocityObstacle

// @f4 0x1425655f0
namespace ns_VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges_VelocityObstacle_2 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
};
class ScrapHeap;
extern void ScrapHeap_Deallocate(ScrapHeap *, void *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(void *) throw();
struct Functor {
  const void *const *vtable;
  void *allocator;
};
extern const void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[],
    *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable[], *VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, Functor &, unsigned,
                          unsigned) throw();
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, Functor &, unsigned, unsigned,
                          unsigned) throw();
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, Functor &, unsigned,
                              unsigned) throw();
class BSScrapArrayAllocator {
public:
  ScrapHeap *heap;
  void *data;
  unsigned capacity;
  unsigned Capacity() const { return capacity; }
  void* Data() { return data; }
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
};
template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacityAndFlags;
  union {
    void *heap;
    unsigned char local[N];
  };
  BSTSmallArrayHeapAllocator() : capacityAndFlags(0x80000000u) {}
  unsigned Capacity() const { return capacityAndFlags & 0x7fffffff; }
  void *Data() { return capacityAndFlags & 0x80000000 ? local : heap; }
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  BSTArray() { BSTArrayBase_ctor(this); }
  void SetCapacity(unsigned n, const void *const *vtable) {
    Functor f = {vtable, this};
    BSTArrayBase_SetAllocSize(this, f, this->Capacity(), n, sizeof(T));
  }
  unsigned Grow(const void *const *vt) throw() {
    unsigned cap = this->Capacity();
    Functor f = {vt, this};
    unsigned idx = BSTArrayBase_AddUninitialized(this, f, cap, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    return idx;
  }
};
template <class T>
class ScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  ~ScrapArray() {
    if (this->data) {
      BSScrapArrayAllocator_Deallocate(this);
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned i) { return static_cast<T *>(this->data)[i]; }
  void Reserve(unsigned n) {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, f, n, sizeof(T));
  }
  static void operator delete(void *p) {
    ScrapHeap **block = static_cast<ScrapHeap **>(p) - 1;
    ScrapHeap_Deallocate(*block, block);
  }
};
struct VertHandle;
typedef ScrapArray<VertHandle> EdgeList;
struct Arena;
extern void BSTObjectArenaScrapAllocBase_ctor(void *) throw();
extern void BSTObjectArena_dtor_BGSProcedureRange(Arena *) throw();
struct Arena {
  void *heap, *head, **next, *tail, *free, *endValue, *firstValue;
  unsigned size;
  Arena() {
    BSTObjectArenaScrapAllocBase_ctor(this);
    head = 0;
    next = &head;
    tail = 0;
    free = 0;
    endValue = 0;
    firstValue = 0;
    size = 0;
  }
  ~Arena() { BSTObjectArena_dtor_BGSProcedureRange(this); }
};
struct EdgeVisitor;
extern void BSPathing_EdgeFoundVisitor_dtor(EdgeVisitor *) throw();
struct EdgeVisitor {
  const void *const *methods;
  ScrapArray<EdgeList *> *lists;
  Arena *meshes;
  NiPoint3 center;
  float radius;
  bool facingOnly;
  EdgeVisitor(ScrapArray<EdgeList *> &a, Arena &m, const NiPoint3 &p, float r)
      : methods(VelocityObstacle_Utilities_BuildOpenEdgeListsVisitor_vftable), lists(&a), meshes(&m), center(p), radius(r),
        facingOnly(true) {
    if (a.data)
      a.size = 0;
  }
  ~EdgeVisitor() { BSPathing_EdgeFoundVisitor_dtor(this); }
};
class BSPathing;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern void BSPathing_ForEachOpenEdgeWithinRadius(BSPathing *, BSPathingLocation &, float,
                          unsigned char, EdgeVisitor &) throw();
extern void VelocityObstacle_Utilities_OffsetEdgeList(const EdgeList &, float,
                          ScrapArray<NiPoint3> &) throw();
namespace VelocityObstacle {
static inline float Minimum(float a, float b) { return a < b ? a : b; }
static inline float Maximum(float a, float b) { return a > b ? a : b; }
class ObstaclePolygon {
public:
  NiPoint3 BoundsMin, BoundsMax;
  BSTArray<NiPoint3, BSTSmallArrayHeapAllocator<120>> Vertices;
  unsigned eType;
  __forceinline ObstaclePolygon() : BoundsMin(FLT_MAX, FLT_MAX, FLT_MAX),
      BoundsMax(-FLT_MAX, -FLT_MAX, -FLT_MAX), eType(1) {}
  __forceinline void AddVertex(const NiPoint3 &p) {
    BoundsMin.x = Minimum(p.x, BoundsMin.x);
    BoundsMax.x = Maximum(p.x, BoundsMax.x);
    BoundsMin.y = Minimum(p.y, BoundsMin.y);
    BoundsMax.y = Maximum(p.y, BoundsMax.y);
    BoundsMin.z = Minimum(p.z, BoundsMin.z);
    BoundsMax.z = Maximum(p.z, BoundsMax.z);
    unsigned idx = Vertices.Grow(BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_120_vftable);
    if (idx != ~0u)
      new (static_cast<NiPoint3 *>(Vertices.Data()) + idx) NiPoint3(p);
  }
};
} // namespace VelocityObstacle
namespace VelocityObstacle {
namespace Utilities {
template <class A>
bool DoBuildVOsFromNavmeshEdges(BSPathingLocation &, float, float,
                                BSTArray<ObstaclePolygon, A> &);
template <>
// src: PC_PDB_2019 0x1425655f0
bool DoBuildVOsFromNavmeshEdges<BSScrapArrayAllocator>(
    BSPathingLocation &arCenter, float afDist, float afOffset,
    BSTArray<ObstaclePolygon, BSScrapArrayAllocator>
        &arRetObstaclesA) {
  ScrapArray<EdgeList *> edgesA;
  edgesA.Reserve(32);
  Arena keepMeshesAroundA;
  EdgeVisitor buildEdgeListFunctor(edgesA, keepMeshesAroundA, arCenter.Location,
                                   afDist);
  BSPathing_ForEachOpenEdgeWithinRadius(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, arCenter, afDist, 3, buildEdgeListFunctor);
  arRetObstaclesA.SetCapacity(arRetObstaclesA.size + edgesA.size,
                              BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
  for (unsigned i = 0; i < edgesA.size; ++i) {
    ScrapArray<NiPoint3> verts;
    VelocityObstacle_Utilities_OffsetEdgeList(*edgesA[i], afOffset, verts);
    if (verts.size) {
      unsigned index = arRetObstaclesA.Grow(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
      if (index != ~0u)
        new (static_cast<ObstaclePolygon*>(arRetObstaclesA.Data()) + index) ObstaclePolygon;
      for (unsigned j = 0; j < verts.size; ++j) {
        const NiPoint3 &p = verts[j];
        static_cast<ObstaclePolygon*>(arRetObstaclesA.Data())[index].AddVertex(p);
      }
    }
  }
  bool found = edgesA.size != 0;
  for (unsigned i = 0; i < edgesA.size; ++i)
    delete edgesA[i];
  return found;
}
} // namespace Utilities
} // namespace VelocityObstacle
}   // namespace ns_VelocityObstacle_Utilities_DoBuildVOsFromNavmeshEdges_VelocityObstacle_2
