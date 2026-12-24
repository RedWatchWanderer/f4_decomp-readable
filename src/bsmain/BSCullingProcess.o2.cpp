// Functions of bsmain/BSCullingProcess in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x141ccb850
namespace ns_CullingJob_QBatchEnabled {
extern uint8_t CullingJob_INI_bBatchEnabled_uValue_str;

uint32_t CullingJob_QBatchEnabled()
{
    return CullingJob_INI_bBatchEnabled_uValue_str;
}
}   // namespace ns_CullingJob_QBatchEnabled

// @f4 0x141ccb860
namespace ns_CullingJob_BeginBatch {
struct Manager { char pad[0x40]; char sub[8]; };

extern Manager* BSTSingletonSDMBase_pinstanceS_347;

void BSJobs_JobList_Wait(void* sub);

void CullingJob_BeginBatch()
{
    BSJobs_JobList_Wait(BSTSingletonSDMBase_pinstanceS_347->sub);
}
}   // namespace ns_CullingJob_BeginBatch

// @f4 0x141ccb880
namespace ns_CullingJob_EndBatch {
extern void* BSTSingletonSDMBase_pinstanceS_347;
void CullingJob_BatchCull_EndBatch(void*);

void CullingJob_EndBatch()
{
    CullingJob_BatchCull_EndBatch(BSTSingletonSDMBase_pinstanceS_347);
}
}   // namespace ns_CullingJob_EndBatch

// @f4 0x141ccb8a0
namespace ns_CullingJob_WaitBatch {
extern void* BSTSingletonSDMBase_pinstanceS_347;
void CullingJob_BatchCull_WaitBatch(void*);

void CullingJob_WaitBatch()
{
    CullingJob_BatchCull_WaitBatch(BSTSingletonSDMBase_pinstanceS_347);
}
}   // namespace ns_CullingJob_WaitBatch

// @f4 0x141ccb8c0
namespace ns_CullingJob_AddGroupToBatch {
extern "C" void* BSTSingletonSDMBase_pinstanceS_347;
extern "C" void CullingJob_BatchCull_AddGroupToBatch(void* self, void* a2, uint8_t a3, uint8_t a4, void* a5, void* a6, void* a7);

extern "C" void CullingJob_AddGroupToBatch(void* a1, uint8_t a2, uint8_t a3, void* a4, void* a5, void* a6)
{
    CullingJob_BatchCull_AddGroupToBatch(BSTSingletonSDMBase_pinstanceS_347, a1, a2, a3, a4, a5, a6);
}
}   // namespace ns_CullingJob_AddGroupToBatch

// @f4 0x141ccb900
namespace ns_BSCuller_dtor {
// Does nothing (an empty override or callback).
void BSCuller_dtor()
{
}
}   // namespace ns_BSCuller_dtor

// @f4 0x141ccb910
namespace ns_BSCuller_SetClipPlanes {
// BSCuller_SetClipPlanes copies a fixed 96-byte block as six 16-byte chunks.
// Source may be unaligned; the destination is 16-byte aligned.
void BSCuller_SetClipPlanes(__m128* dst, const __m128* src) {
    // Byte distance from the advancing source pointer to the destination block.
    ptrdiff_t dstOffset = (char*)dst - (const char*)src;
    size_t remaining = 6;

    while (remaining--) {
        __m128 chunk = _mm_loadu_ps((const float*)src);
        ++src;
        *(__m128*)((char*)src + dstOffset - 16) = chunk;
    }
}
}   // namespace ns_BSCuller_SetClipPlanes

// @f4 0x141ccb940
namespace ns_BSCuller_Add {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
  bool flagged() const { return ((flags >> 11) & 1) != 0; }
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x158 - 0x110];
  unsigned char type;
};
struct BoundInstance {
  unsigned char transforms[0xc0];
  NiBound bound;
  unsigned char instanceState[0x20];
};
struct InstancedGeometry : BSGeometry {
  unsigned char instanceState[0x1c0 - 0x160];
  BoundInstance *instances;
  unsigned char storage[8];
  unsigned instanceCount;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct CullingWork {
  unsigned char state[0x60];
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  unsigned char batchState[8];
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void putBound(const NiBound &bound) {
    unsigned group = count / 4;
    unsigned lane = count - group * 4;
    float *row = bounds + static_cast<size_t>(group * 4) * 4 + lane;
    row[0] = bound.x;
    row[4] = bound.y;
    row[8] = bound.z;
    row[12] = bound.radius;
  }
  void finish(unsigned flagged) {
    entries[count].flagged = static_cast<unsigned char>(flagged);
    entries[count].first = first;
    entries[count].second = second;
    entries[count].third = third;
    ++count;
    first = 0;
    second = 0;
    third = 0;
  }
};
bool BSPreCulledObjects_QEnabled();
int BSCuller_Add(CullingWork *work, NiAVObject *object, const NiBound &bound,
                  int start) {
  int next = -1;
  bool skip = BSPreCulledObjects_QEnabled() && !work->skipOverride;
  if (start < 0) {
    work->objects[work->count] = object;
    work->putBound(bound);
    work->finish(object->flagged() || skip);
  }
  if (!skip && object->IsGeometry() && object->IsGeometry()->type == 15) {
    InstancedGeometry *geometry = static_cast<InstancedGeometry *>(object);
    unsigned i = start > 0 ? start : 0;
    for (; i < geometry->instanceCount; ++i) {
      if (work->count >= 512)
        break;
      const NiBound &instance = geometry->instances[i].bound;
      work->objects[work->count] = 0;
      work->putBound(instance);
      work->finish(object->flagged());
    }
    if (i < geometry->instanceCount)
      next = i;
  }
  return next;
}
}   // namespace ns_BSCuller_Add

// @f4 0x141ccbbf0
namespace ns_BSCuller_Process {
struct Object;
struct Type1_3a60;

struct Object
{
	char pad00[0x3a60];
	Type1_3a60* p3a60;
	unsigned int u3a68;
	char pad3a6c[0x3];
	unsigned char u3a6f;
};

struct Type1_3a60
{
	char pad00[0xc4];
	unsigned int uc4;
};

unsigned char BSPreCulledObjects_QEnabled();
void BSCuller_ProcessCompoundFrustum(Object*, unsigned int);
void BSCuller_ProcessVectorFrustum(Object*, unsigned int);

void BSCuller_Process(Object* apThis, unsigned char auiArg1)
{
	if (apThis->u3a68 > 0)
	{
	unsigned char r0 = BSPreCulledObjects_QEnabled();
	if (!(unsigned char)r0 || apThis->u3a6f)
	{
	Type1_3a60* v0 = apThis->p3a60;
	if (v0)
	{
	if (v0->uc4)
	{
	BSCuller_ProcessCompoundFrustum(apThis, (unsigned char)((unsigned char)auiArg1));
	return;
	}
	}
	BSCuller_ProcessVectorFrustum(apThis, (unsigned char)((unsigned char)auiArg1));
	}
	}
}
}   // namespace ns_BSCuller_Process

// @f4 0x141ccbc70
namespace ns_BSCuller_TestSingle {
// src: PC_PDB_2019 0x141ccbc70
// BSCuller::TestSingle (BSMain/BSCullingProcess.cpp): tests one object's world bound against the culler's six frustum
// planes, then against the compound frustum when one is set.

// src: PC_PDB_2019 (NiBound: center and radius)
class NiBound
{
public:
    NiPoint3 m_kCenter;   // 00
    float m_fRadius;      // 0c
};

// src: PC_PDB_2019 (DirectX::XMFLOAT4A)
namespace DirectX
{
struct __declspec(align(16)) XMFLOAT4A
{
    float x;
    float y;
    float z;
    float w;
};
}

// src: PC_PDB_2019 (NiAVObject, the world bound only)
class NiAVObject
{
public:
    char objectBase[0xb0];    // 00 NiObjectNET, parent, local and world transforms
    NiBound m_kWorldBound;    // b0
};

// src: PC_PDB_2019 (BSCompoundFrustum, the fields this function reads; reasoned field names)
class BSCompoundFrustum
{
public:
    bool Process(NiAVObject* apObject);

    char frustumData[0xc4];   // 00
    unsigned int uiNumOps;    // c4
    char pad[0xcc - 0xc8];    // c8
    bool bSkipViewFrustum;    // cc
};

// src: PC_PDB_2019 (BSCuller, the fields this function uses)
class BSCuller
{
public:
    bool TestSingle(NiAVObject& aObject);

    bool TestSphere(const DirectX::XMFLOAT4A& arSphere) const
    {
        bool bInside = true;
        for (unsigned int i = 0; i < 6 && bInside; ++i)
        {
            const DirectX::XMFLOAT4A& kPlane = kPlanes[i];
            bInside = kPlane.x * arSphere.x + kPlane.y * arSphere.y + kPlane.z * arSphere.z - kPlane.w + arSphere.w > 0.0f;
        }
        return bInside;
    }

    DirectX::XMFLOAT4A kPlanes[6];          // 0000
    char cullData[0x3a60 - 0x60];           // 0060 sphere bounds, objects, flags
    BSCompoundFrustum* pCompoundFrustum;    // 3a60
};

// src: PC_PDB_2019 0x141ccbc70
bool BSCuller::TestSingle(NiAVObject& aObject)
{
    DirectX::XMFLOAT4A kBound = reinterpret_cast<const DirectX::XMFLOAT4A&>(aObject.m_kWorldBound);
    if (pCompoundFrustum && pCompoundFrustum->uiNumOps)
    {
        if ((pCompoundFrustum->bSkipViewFrustum || TestSphere(kBound)) && pCompoundFrustum->Process(&aObject))
            return true;
        return false;
    }
    return TestSphere(kBound);
}
}   // namespace ns_BSCuller_TestSingle

// @f4 0x141ccc190
namespace ns_BSCuller_ProcessCompoundFrustum {
class NiBound {
  public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};
class BSCompoundFrustum {
  public:
    char frustumData[0xcc];
    bool bSkipViewFrustum;
    bool Process(const NiBound &);
};
class NiAVObject;
extern const __m128 DirectX_g_XMZero, DirectX_g_XMOne, DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4;
extern const __m128i DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4;
struct WidePlane {
    __m128 x, y, z, w;
};
struct Bounds4 {
    __m128 x, y, z, radius;

    explicit Bounds4(const __m128 *rows)
        : x(rows[0]), y(rows[1]), z(rows[2]), radius(rows[3]) {}
    Bounds4(__m128 a, __m128 b, __m128 c, __m128 d) : x(a), y(b), z(c), radius(d) {}
    void UnpackTo(NiBound (&bounds)[4]) const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        _mm_store_ps(&bounds[0].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0x88));
        _mm_store_ps(&bounds[1].m_kCenter.x, _mm_shuffle_ps(xyLow, zwLow, 0xdd));
        _mm_store_ps(&bounds[2].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0x88));
        _mm_store_ps(&bounds[3].m_kCenter.x, _mm_shuffle_ps(xyHigh, zwHigh, 0xdd));
    }
    void Store(NiBound (&out)[4]) const {
        _mm_store_ps(&out[0].m_kCenter.x, x);
        _mm_store_ps(&out[1].m_kCenter.x, y);
        _mm_store_ps(&out[2].m_kCenter.x, z);
        _mm_store_ps(&out[3].m_kCenter.x, radius);
    }
    Bounds4 Unpack() const {
        __m128 xyLow = _mm_shuffle_ps(x, y, 0x44);
        __m128 zwLow = _mm_shuffle_ps(z, radius, 0x44);
        __m128 xyHigh = _mm_shuffle_ps(x, y, 0xee);
        __m128 zwHigh = _mm_shuffle_ps(z, radius, 0xee);
        __m128 first = _mm_shuffle_ps(xyLow, zwLow, 0x88);
        __m128 second = _mm_shuffle_ps(xyLow, zwLow, 0xdd);
        __m128 third = _mm_shuffle_ps(xyHigh, zwHigh, 0x88);
        __m128 fourth = _mm_shuffle_ps(xyHigh, zwHigh, 0xdd);
        return Bounds4(first, second, third, fourth);
    }
};
struct Visibility4 {
    union {
        float packedVisibility;
        unsigned char lane[4];
    };
    void Store(__m128 v) {
        v = _mm_min_ps(_mm_max_ps(v, DirectX_g_XMZero), DirectX_g_XMOne);
        __m128i bits =
            _mm_and_si128(_mm_cvttps_epi32(_mm_mul_ps(v, DirectX_PackedVector_XMStoreUByteN4_ScaleUByteN4)), DirectX_PackedVector_XMStoreUByteN4_MaskUByteN4);
        __m128i pairs = _mm_or_si128(_mm_shuffle_epi32(bits, 0xee), bits);
        __m128i odds = _mm_shuffle_epi32(pairs, 0x55);
        __m128i packed = _mm_or_si128(_mm_add_epi32(odds, odds), pairs);
        _mm_store_ss(&packedVisibility, _mm_castsi128_ps(packed));
    }
};
class BSCuller {
    struct GeometryFlags {
        // Keep the full packed visibility byte when merging the previous result.
        unsigned char bCullResults;
        bool bAlwaysRender, bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas;
    };
    // Each aligned plane or sphere row contains four floats loaded together.
    __m128 kPlanes[6], fpSphereBounds[512];
    NiAVObject *pObject[512];
    GeometryFlags pFlags[512];
    BSCompoundFrustum *pCompoundFrustum;
    unsigned uiSize;
    bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas, bIgnorePrecull;

    unsigned NeedsTest(unsigned i) const {
        return !(pFlags[i].bCullResults | static_cast<unsigned char>(pFlags[i].bAlwaysRender));
    }
    // The low bit forces evaluation. The next four bits select individual bounds.
    __forceinline unsigned BatchMask(unsigned i, bool usePrevious) const {
        unsigned mask = NeedsTest(i + 3);
        mask = (mask << 1) | NeedsTest(i + 2);
        mask = (mask << 1) | NeedsTest(i + 1);
        mask = (mask << 1) | NeedsTest(i);
        return (mask << 1) | !usePrevious;
    }
    void ProcessCompoundFrustum(bool abUsePreviousResults);
};

// src: PC_PDB_2019 0x141ccc190
void BSCuller::ProcessCompoundFrustum(bool abUsePreviousResults) {
    if (pCompoundFrustum->bSkipViewFrustum) {
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                __declspec(align(16)) NiBound kbounds[4];
                Bounds4(fpSphereBounds + i).UnpackTo(kbounds);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if (mask & 1)
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults |=
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    } else {
        const __m128 zero = DirectX_g_XMZero, one = DirectX_g_XMOne;
        __m128 planes[6];
        for (unsigned p = 0; p < 6; ++p)
            planes[p] = kPlanes[p];
        WidePlane wideplanes[6];
        for (unsigned p = 0; p < 6; ++p) {
            __m128 plane = planes[p];
            wideplanes[p].x = _mm_shuffle_ps(plane, plane, 0x00);
            wideplanes[p].y = _mm_shuffle_ps(plane, plane, 0x55);
            wideplanes[p].z = _mm_shuffle_ps(plane, plane, 0xaa);
            wideplanes[p].w = _mm_shuffle_ps(plane, plane, 0xff);
        }
        for (unsigned i = 0; i < uiSize; i += 4) {
            unsigned mask = BatchMask(i, abUsePreviousResults);
            if (mask) {
                const Bounds4 group(fpSphereBounds + i);
                __m128 visible = one;
                for (unsigned p = 0; p < 6; ++p) {
                    __m128 x = wideplanes[p].x;
                    __m128 y = wideplanes[p].y;
                    __m128 z = wideplanes[p].z;
                    __m128 dist = _mm_mul_ps(group.y, y);
                    dist = _mm_add_ps(_mm_mul_ps(group.x, x), dist);
                    dist = _mm_add_ps(_mm_mul_ps(group.z, z), dist);
                    dist = _mm_add_ps(_mm_sub_ps(dist, wideplanes[p].w), group.radius);
                    __m128 inside = _mm_cmpge_ps(dist, zero);
                    visible = _mm_mul_ps(visible, _mm_or_ps(_mm_and_ps(inside, one),
                                                            _mm_andnot_ps(inside, zero)));
                }
                __declspec(align(16)) NiBound kbounds[4];
                group.Unpack().Store(kbounds);
                Visibility4 btempresult;
                btempresult.Store(visible);
                mask >>= 1;
                for (unsigned j = 0; j < 4; ++j, mask >>= 1) {
                    if ((mask & 1) && btempresult.lane[j])
                        pFlags[i + j].bCullResults = pCompoundFrustum->Process(kbounds[j]);
                    else
                        pFlags[i + j].bCullResults =
                            btempresult.lane[j] |
                            static_cast<unsigned char>(pFlags[i + j].bAlwaysRender);
                }
            }
        }
    }
}
}   // namespace ns_BSCuller_ProcessCompoundFrustum

// @f4 0x141ccc7d0
namespace ns_CullingJob_SubGroup_dtor {
void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(void*, unsigned char);

void CullingJob_SubGroup_dtor(void* first)
{
    BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(first, 1);
}
}   // namespace ns_CullingJob_SubGroup_dtor

// @f4 0x141ccc7e0
namespace ns_BSCullingGroup_SetClipPlanes {
struct FrustumPlanesRaw {
    float planes[6][4];
};

struct FrustumPlanes {
    __m128 planes[6];
};

__declspec(align(16)) struct RenderBatch {
    FrustumPlanes frustum;
    uint8_t batchData[0x3a70 - sizeof(FrustumPlanes)];
};

template <class T, size_t ChunkCapacity>
struct ChunkedList {
    struct Chunk {
        T items[ChunkCapacity];
        Chunk* next;
    };

    struct Iterator {
        T* cur;
        Chunk* chunk;

        Iterator() : cur(0), chunk(0) {}
        Iterator(Chunk* c, T* p) : cur(c ? p : 0), chunk(c) {}

        T* operator->() const { return cur; }

        Iterator& operator++() {
            ++cur;
            if (cur >= chunk->items + ChunkCapacity) {
                chunk = chunk->next;
                if (chunk) {
                    cur = chunk->items;
                }
            }
            return *this;
        }

        bool operator!=(const Iterator& rhs) const {
            return cur != rhs.cur;
        }
    };

    Chunk* firstChunk;
    uint64_t chunkCount;
    Chunk* lastChunk;
    uint64_t capacity;
    T* endPtr;
    T* beginPtr;
    uint64_t count;

    Iterator End() const {
        T* p = endPtr;
        if (lastChunk && p >= lastChunk->items + ChunkCapacity) {
            Chunk* next = lastChunk->next;
            if (next) {
                p = next->items;
            }
        }
        Iterator it;
        it.cur = p;
        it.chunk = 0;
        return it;
    }

    Iterator Begin() const {
        return (beginPtr == endPtr) ? End() : Iterator(firstChunk, beginPtr);
    }
};

struct BatchGroup {
    ChunkedList<RenderBatch, 1> batches;
    uint64_t userData;
};

struct FrustumBatchSet {
    FrustumPlanes frustum;
    ChunkedList<BatchGroup, 16> groups;
    BatchGroup primaryBatches;
    BatchGroup secondaryBatches;
    ChunkedList<RenderBatch, 1> tertiaryBatches;

    void BSCullingGroup_SetClipPlanes(const FrustumPlanesRaw* src);
};

void FrustumBatchSet::BSCullingGroup_SetClipPlanes(const FrustumPlanesRaw* src) {
    const float (*s)[4] = src->planes;
    __m128* d = frustum.planes;
    size_t n = 6;
    do {
        *d = _mm_loadu_ps(*s);
        ++s;
        ++d;
    } while (--n != 0);

    for (ChunkedList<RenderBatch, 1>::Iterator it = primaryBatches.batches.Begin(), end = primaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = secondaryBatches.batches.Begin(), end = secondaryBatches.batches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }

    for (ChunkedList<BatchGroup, 16>::Iterator group = groups.Begin(), groupEnd = groups.End();
         group != groupEnd; ++group) {
        for (ChunkedList<RenderBatch, 1>::Iterator it = group->batches.Begin(), end = group->batches.End();
             it != end; ++it) {
            const __m128* ps = frustum.planes;
            __m128* pd = it->frustum.planes;
            size_t count = 6;
            do {
                *pd = *ps;
                ++ps;
                ++pd;
            } while (--count != 0);
        }
    }

    for (ChunkedList<RenderBatch, 1>::Iterator it = tertiaryBatches.Begin(), end = tertiaryBatches.End();
         it != end; ++it) {
        const __m128* ps = frustum.planes;
        __m128* pd = it->frustum.planes;
        size_t count = 6;
        do {
            *pd = *ps;
            ++ps;
            ++pd;
        } while (--count != 0);
    }
}
}   // namespace ns_BSCullingGroup_SetClipPlanes

// @f4 0x141cccc30
namespace ns_BSCullingGroup_Add {
struct NiBound {
  float x, y, z, radius;
};
struct BSGeometry;
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual const void *GetRTTI() const;
  virtual const void *IsNode() const;
  virtual void *IsNode();
  virtual void *IsSwitchNode();
  virtual void *IsFadeNode();
  virtual void *IsMultiBoundNode();
  virtual BSGeometry *IsGeometry();
  unsigned char sceneState[0x100];
  unsigned __int64 flags;
};
struct BSGeometry : NiAVObject {
  unsigned char geometryData[0x138 - 0x110];
  void *geometry;
  unsigned char renderState[0x18];
  unsigned char type;
};
struct CullFlags {
  unsigned char result, flagged, first, second, third;
};
struct __declspec(align(16)) Plane {
  float cells[4];
  Plane &operator=(const Plane &p) {
    _mm_store_ps(cells, _mm_load_ps(p.cells));
    return *this;
  }
};
struct PlaneSet {
  Plane data[6];
};
struct CullingWork {
  PlaneSet planes;
  float bounds[2048];
  NiAVObject *objects[512];
  CullFlags entries[512];
  void *context;
  unsigned count;
  unsigned char first, second, third;
  bool skipOverride;
  void beginGroup(bool marked) {
    first = 1;
    third = marked;
  }
};

extern int BSCuller_Add(CullingWork *, NiAVObject *, const NiBound &, int);
struct BatchPool {
  char state[0x38];
};
extern CullingWork *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(BatchPool *);
struct WorkQueue {
  BatchPool pool;
  CullingWork *current;
};
struct CullManager {
  PlaneSet planes;
  unsigned char state[0x38];
  WorkQueue objects;
  unsigned char queueState[0x40];
  WorkQueue geometry;
  void *context;
  unsigned char options[10];
  bool skipOverride;
};

void BSCullingGroup_Add(CullManager *manager, NiAVObject *object,
                   const NiBound &bound, unsigned flags) {
  BSGeometry *geometry = object->IsGeometry();
  if (geometry) {
    bool start = (flags & 4) != 0;
    bool end = (flags & 8) != 0;
    bool marked = (flags & 16) != 0;
    if (!(flags & 1) && geometry->geometry) {
      if (manager->geometry.current->count >= 512) {
        manager->geometry.current = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&manager->geometry.pool);
        manager->geometry.current->skipOverride = manager->skipOverride;
        manager->geometry.current->planes = manager->planes;
        manager->geometry.current->context = manager->context;
      }
      if (start) {
        manager->geometry.current->beginGroup(marked);
      }
      BSCuller_Add(manager->geometry.current, object, bound, -1);
    } else if (start) {
      manager->geometry.current->beginGroup(marked);
    }
    if (end) {
      CullingWork *work = manager->geometry.current;
      if (work->first) {
        work->first = 0;
        work->third = 0;
      } else {
        work->second = 1;
      }
    }
  } else {
    if (manager->objects.current->count >= 512) {
      manager->objects.current = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&manager->objects.pool);
      manager->objects.current->skipOverride = manager->skipOverride;
      manager->objects.current->planes = manager->planes;
      manager->objects.current->context = manager->context;
    }
    BSCuller_Add(manager->objects.current, object, bound, -1);
  }
}
}   // namespace ns_BSCullingGroup_Add

// @f4 0x141ccce70
namespace ns_BSCullingGroup_Process {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};
class BSCompoundFrustum {
public:
  char pad[0xc4];
  uint32_t uiPlaneCount;
};
class BSCuller {
public:
  CullingPlanes kPlanes;
  char pad[0x3a60 - sizeof(CullingPlanes)];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  char pad2[3];
  bool bIgnorePrecull;
};
class BSCullingGroup;

struct CullerArenaAlloc {};
struct SubGroupAlloc {};

extern void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(void *self, bool abFreeMemory);
inline void Destroy(BSCuller *) {}
struct SubGroup;
inline void Destroy(SubGroup *);

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->items + N) {
        page = page->next;
        if (page)
          cur = page->items;
      }
    }
  };
  Page *head;
  Page **next;
  Page *tail;
  Page *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;

  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else {
      pBegin = n->items;
    }
    head->next = freePages;
    freePages = head;
    head = n;
  }
  T *EndCursor() {
    T *e = pEnd;
    if (tail && e >= tail->items + N) {
      Page *n = tail->next;
      if (n)
        e = n->items;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return pBegin == pEnd ? iterator(EndCursor(), 0) : iterator(head ? pBegin : 0, head);
  }
  __forceinline void Clear() {
    for (; size; --size) {
      Destroy(pBegin);
      ++pBegin;
      if (pBegin >= head->items + N)
        PopPage();
    }
    while (head)
      PopPage();
    next = &head;
    tail = 0;
    pEnd = 0;
    pBegin = 0;
  }
};

struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  char pad[8];
};

inline void Destroy(SubGroup *g) { BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(&g->kCullers, true); }
extern BSCuller *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(void *self);
extern bool BSPreCulledObjects_QEnabled();
extern void BSCuller_ProcessCompoundFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCuller_ProcessVectorFrustum(BSCuller *self, bool abUsePreviousResults);
extern void BSCullingGroup_ProcessNodeCuller(BSCullingGroup *self, BSCuller &arNodeCuller,
                          void *apSubGroup);

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void Process(bool abFirstStageOnly);
};

inline void ProcessCuller(BSCuller &c) {
  if (c.uiCount > 0) {
    if (!BSPreCulledObjects_QEnabled() || c.bIgnorePrecull) {
      if (c.pCompoundFrustum && c.pCompoundFrustum->uiPlaneCount)
        BSCuller_ProcessCompoundFrustum(&c, false);
      else
        BSCuller_ProcessVectorFrustum(&c, false);
    }
  }
}

// src: PC_PDB_2019 0x141ccce70
void BSCullingGroup::Process(bool abFirstStageOnly) {
  if (!bUseExistingVis) {
    if (kP1GeomCuller.size) {
      kP1GeomCuller.Clear();
      pCurP1 = BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Allocate(&kP1GeomCuller);
      pCurP1->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCurP1->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCurP1->pCompoundFrustum = pCompoundFrustum;
    }
    kP1SubGroupA.Clear();
    for (BSCuller &c : kNodeCuller) {
      ProcessCuller(c);
      BSCullingGroup_ProcessNodeCuller(this, c, 0);
    }
  }
  if (!abFirstStageOnly) {
    for (BSCuller &c : kP2GeomCuller)
      ProcessCuller(c);
    for (BSCuller &c : kP1GeomCuller)
      ProcessCuller(c);
    for (SubGroup &g : kP1SubGroupA)
      for (BSCuller &c : g.kCullers)
        ProcessCuller(c);
  }
}
}   // namespace ns_BSCullingGroup_Process

// @f4 0x141ccd520
namespace ns_BSCullingGroup_AccumulatePasses {
class Unknown_Context {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual void UnkB8();
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual void UnkF8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
};

bool BSMTAManager_QEnabled();
void BSMTAManager_BeginAccumulation(Unknown_Context* context);
void BSMTAManager_EndAccumulation();
void BSRenderPass_EnableBatchAllocMode(bool enable);
bool BSShaderAccumulator_IsGroupingAlphas(Unknown_Context* context);

// One 0x40-byte entry of the block list.
class Unknown_Item {
public:
    void AccumulatePassesFromArena_BSCullingProcess_2(Unknown_Context* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

// Sixteen entries followed by the link to the next block.
struct Unknown_Block {
    Unknown_Item items[16];
    Unknown_Block* next;
};

struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Item* item, Unknown_Block* block) : item(item), block(block) {}
    Unknown_Iterator(const Unknown_Iterator& other) : item(other.item), block(other.block) {}

    Unknown_Iterator& operator++()
    {
        ++item;
        if (item >= block->items + 16) {
            block = block->next;
            if (block) {
                item = block->items;
            }
        }
        return *this;
    }

    Unknown_Item* item;
    Unknown_Block* block;
};

// A queue of entries kept in linked blocks.
struct Unknown_Queue {
    Unknown_Iterator begin() const
    {
        return head == tail ? end() : Unknown_Iterator(firstBlock ? head : nullptr, firstBlock);
    }

    Unknown_Iterator end() const
    {
        Unknown_Item* item = tail;
        if (lastBlock && item >= lastBlock->items + 16 && lastBlock->next) {
            item = lastBlock->next->items;
        }
        return Unknown_Iterator(item, nullptr);
    }

    Unknown_Block* firstBlock;
    uint64_t unk08;
    Unknown_Block* lastBlock;
    uint64_t unk18;
    Unknown_Item* tail;
    Unknown_Item* head;
};

class Unknown_List {
public:
    void AccumulatePassesFromArena_BSCullingProcess(Unknown_Context* context);

    uint64_t unk00;
};

class Unknown {
public:
    void BSCullingGroup_AccumulatePasses(Unknown_Context* context);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    Unknown_Queue unk60;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    Unknown_List unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    Unknown_List unk118;
};

static inline void Flush(Unknown_Context* context)
{
    if (BSShaderAccumulator_IsGroupingAlphas(context)) {
        context->Unk160();
    }
}

void Unknown::BSCullingGroup_AccumulatePasses(Unknown_Context* context)
{
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_BeginAccumulation(context);
    }
    BSRenderPass_EnableBatchAllocMode(true);
    unk118.AccumulatePassesFromArena_BSCullingProcess(context);
    Flush(context);
    unkD8.AccumulatePassesFromArena_BSCullingProcess(context);
    Flush(context);
    Unknown_Iterator it = unk60.begin();
    Unknown_Iterator last = unk60.end();
    for (; it.item != last.item; ++it) {
        it.item->AccumulatePassesFromArena_BSCullingProcess_2(context);
    }
    Flush(context);
    BSRenderPass_EnableBatchAllocMode(false);
    if (BSMTAManager_QEnabled()) {
        BSMTAManager_EndAccumulation();
    }
}
}   // namespace ns_BSCullingGroup_AccumulatePasses

// @f4 0x141ccd6b0
namespace ns_BSCullingGroup_Cleanup {
struct Object;

struct Member60_Object
{
	char data[0x38];
};

struct Member98_Object
{
	char data[0x38];
};

struct Memberd8_Object
{
	char data[0x38];
};

struct Member118_Object
{
	char data[0x38];
};

struct Object
{
	char pad00[0x60];
	Member60_Object k60;
	Member98_Object k98;
	unsigned __int64 ud0;
	Memberd8_Object kd8;
	unsigned __int64 u110;
	Member118_Object k118;
	unsigned __int64 u150;
};

void BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(void*, unsigned char);
void BSTObjectArena_Clear_Precipitation(void*, unsigned char);

void BSCullingGroup_Cleanup(Object* apThis, unsigned char auiArg1, unsigned char auiArg2)
{
	if ((unsigned char)auiArg1)
	{
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&apThis->k98, 1);
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&apThis->kd8, 1);
	apThis->u110 = 0;
	apThis->ud0 = 0;
	BSTObjectArena_Clear_Precipitation(&apThis->k60, 1);
	}
	if ((unsigned char)((unsigned char)auiArg2))
	{
	BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Clear(&apThis->k118, 1);
	apThis->u150 = 0;
	}
}
}   // namespace ns_BSCullingGroup_Cleanup

// @f4 0x141ccd740
namespace ns_BSCullingGroup_Reset {
struct CullingWork {
    unsigned char data[0x3a70];
};
struct CullingBatch {
    unsigned char data[0x40];
    void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(bool);
    ~CullingBatch() { BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear(true); }
};
template<class T, unsigned Capacity>
struct BlockQueue {
    struct Block { T items[Capacity]; Block* next; };
    Block* first;
    Block** appendLink;
    Block* last;
    Block* freeBlocks;
    T* write;
    T* read;
    unsigned count;

    void recycle() {
        Block* next = first->next;
        if (first == last) {
            write = 0;
            read = 0;
            appendLink = &first;
            last = 0;
        } else {
            read = reinterpret_cast<T*>(next);
        }
        first->next = freeBlocks;
        freeBlocks = first;
        first = next;
    }

    void pop() {
        read->~T();
        if (++read >= first->items + Capacity)
            recycle();
        --count;
    }

    void reset() {
        appendLink = &first;
        last = 0;
        write = 0;
        read = 0;
    }

};

struct WorkList {
    BlockQueue<CullingWork, 1> blocks;
    unsigned __int64 total;
};
struct CullingQueues {
    unsigned char state[0x60];
    BlockQueue<CullingBatch, 16> batches;
    WorkList lists[3];
};

void BSCullingGroup_Reset(CullingQueues* queues) {
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[0].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[1].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingWork, 1>& queue = queues->lists[2].blocks;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    {
        BlockQueue<CullingBatch, 16>& queue = queues->batches;
        while (queue.count)
            queue.pop();
        while (queue.first)
            queue.recycle();
        queue.reset();
    }
    queues->lists[0].total = 0;
    queues->lists[1].total = 0;
    queues->lists[2].total = 0;
}
}   // namespace ns_BSCullingGroup_Reset

// @f4 0x141ccda60
namespace ns_BSCullingGroup_InitSDM {
void CullingJob_InitSDM();

void BSCullingGroup_InitSDM(void)
{
    CullingJob_InitSDM();
    return;
}
}   // namespace ns_BSCullingGroup_InitSDM

// @f4 0x141ccda70
namespace ns_BSCullingGroup_KillSDM {
void CullingJob_KillSDM();

void BSCullingGroup_KillSDM(void)
{
    CullingJob_KillSDM();
    return;
}
}   // namespace ns_BSCullingGroup_KillSDM

// @f4 0x141ccda80
namespace ns_BSCullingGroup_CullerArenaAlloc_Allocate {
extern void* BSTSingletonSDMBase_pinstanceS_346;
void CullerArenaScrapHeap_Allocate(void*, int);

void BSCullingGroup_CullerArenaAlloc_Allocate(int apArg1)
{
    CullerArenaScrapHeap_Allocate(BSTSingletonSDMBase_pinstanceS_346, apArg1);
}
}   // namespace ns_BSCullingGroup_CullerArenaAlloc_Allocate

// @f4 0x141ccdaa0
namespace ns_BSCullingGroup_CullerArenaAlloc_Deallocate {
extern void* BSTSingletonSDMBase_pinstanceS_346;
void CullerArenaScrapHeap_Deallocate(void*, void*);

void BSCullingGroup_CullerArenaAlloc_Deallocate(void* apArg1)
{
    CullerArenaScrapHeap_Deallocate(BSTSingletonSDMBase_pinstanceS_346, apArg1);
}
}   // namespace ns_BSCullingGroup_CullerArenaAlloc_Deallocate

// @f4 0x141ccdcc0
namespace ns_BSCullingGroup_AddP1 {
struct __declspec(align(16)) XMFLOAT4A {
  float x, y, z, w;
};
struct CullingPlanes {
  XMFLOAT4A planes[6];
};

class BSCompoundFrustum;
class BSGeometry;
class NiBound;
class NiAVObject;

struct CullState {
  bool planes[5];

  CullState() {
    planes[0] = false;
    planes[1] = false;
    planes[2] = false;
    planes[3] = false;
    planes[4] = false;
  }
};

class BSCuller {
public:
  CullingPlanes kPlanes;
  unsigned char frustumState[0x3060 - sizeof(CullingPlanes)];
  CullState states[512];
  BSCompoundFrustum *pCompoundFrustum;
  uint32_t uiCount;
  bool bAlphaStarted;
  bool bAlphaStopped;
  bool bNoSortAlpha;
  bool bIgnorePrecull;

  BSCuller()
      : pCompoundFrustum(0), uiCount(0), bAlphaStarted(false),
        bAlphaStopped(false), bNoSortAlpha(false), bIgnorePrecull(false) {}
};

extern int BSCuller_Add(BSCuller *self, NiAVObject *apObj, NiBound const &aBound, int aiCombinedStart);
extern void *BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(void *self);
extern void *BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(void *self);

struct CullerArenaAlloc {};

template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  void *head;
  void *next;
  void *tail;
  void *freePages;
  T *pEnd;
  T *pBegin;
  uint32_t size;
};

class CullingJob {
public:
  struct SubGroupAlloc {};
  struct SubGroup {
    BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
    BSCuller *pCurrent;
  };
};

class BSCullingGroup {
public:
  CullingPlanes pCullingPlanes;
  BSTObjectArena<CullingJob::SubGroup, CullerArenaAlloc, 16> kP1SubGroupA;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kNodeCuller;
  BSCuller *pCurN;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP1GeomCuller;
  BSCuller *pCurP1;
  BSTObjectArena<BSCuller, CullerArenaAlloc, 1> kP2GeomCuller;
  BSCuller *pCurP2;
  BSCompoundFrustum *pCompoundFrustum;
  const void *pCamera;
  bool bUseExistingVis;
  bool bCallFadeNodeOnVisible;
  bool bIgnorePrecull;

  void AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
             bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup);
};

__forceinline BSCuller *AllocateCuller(void *apStorage) {
  return apStorage ? new (apStorage) BSCuller : nullptr;
}

// src: PC_PDB_2019 0x141ccdcc0
void BSCullingGroup::AddP1(BSGeometry *apGeom, const NiBound &aBound, bool abStartAlpha,
                           bool abNoSortAlpha, bool abStopAlpha, CullingJob::SubGroup *apSubGroup) {
  int iStart = -1;
  BSCuller *pCuller = apSubGroup ? apSubGroup->pCurrent : pCurP1;
  do {
    if (pCuller->uiCount >= 512) {
      if (apSubGroup) {
        pCuller = AllocateCuller(BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Reserve(&apSubGroup->kCullers));
        apSubGroup->pCurrent = pCuller;
      } else {
        pCuller = AllocateCuller(BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Reserve(&kP1GeomCuller));
        pCurP1 = pCuller;
      }
      pCuller->bIgnorePrecull = bIgnorePrecull;
      XMFLOAT4A *dst = pCuller->kPlanes.planes;
      for (int i = 0; i < 6; i++)
        _mm_store_ps(&dst[i].x, _mm_load_ps(&pCullingPlanes.planes[i].x));
      pCuller->pCompoundFrustum = pCompoundFrustum;
    }
    if (abStartAlpha) {
      pCuller->bAlphaStarted = true;
      pCuller->bNoSortAlpha = abNoSortAlpha;
    }
    iStart = BSCuller_Add(pCuller, (NiAVObject *)apGeom, aBound, iStart);
    if (abStopAlpha) {
      if (pCuller->bAlphaStarted) {
        pCuller->bAlphaStarted = false;
        pCuller->bNoSortAlpha = false;
      } else {
        pCuller->bAlphaStopped = true;
      }
    }
  } while (iStart >= 0);
}
}   // namespace ns_BSCullingGroup_AddP1

// @f4 0x141ccde90
namespace ns_BSCullingProcess_ctor {
// src: PC_PDB_2019 0x141ccde90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class BSCompoundFrustum;
class BSPortalGraphEntry;
class NiVisibleArray;

extern char BSTScatterTableKernel_deadbeef_369[];

class NiCullingProcess
{
public:
    NiCullingProcess(NiVisibleArray*);
    virtual ~NiCullingProcess();
    uint8_t pad08[0x118];
};

struct BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41
{
    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41(void* aunk18) : unk0C(0), unk10(0), unk14(0), unk18(aunk18), unk28(0) {}

    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
};

struct BSCullingProcess_BSCPCullingType
{
    BSCullingProcess_BSCPCullingType() : unk00(0) {}

    uint32_t unk00;   // 00
};

struct NiPointer_NiAccumulator
{
    NiPointer_NiAccumulator() : unk00(0) {}

    uint64_t unk00;   // 00
};

class BSCullingProcess : public NiCullingProcess
{
public:
    BSCullingProcess(NiVisibleArray*);

    BSTHashMap_NiAVObject_bool_BSTDefaultScatterTabl_8c41 kRoomSharedMap;   // 120 BSTHashMap<NiAVObject *,bool,BSTDefaultScatterTable>
    BSPortalGraphEntry* pPortalGraphEntry;   // 150
    BSCullingProcess_BSCPCullingType kCullMode;   // 158 BSCullingProcess::BSCPCullingType
    uint8_t eTypeStackA[0x28];   // 15C BSCullingProcess::BSCPCullingType[40B]
    unsigned int iCTStackIndex;   // 184
    BSCompoundFrustum* pCompoundFrustum;   // 188
    NiPointer_NiAccumulator spAccumulator;   // 190 NiPointer<NiAccumulator>
    bool bRecurseToGeometry;   // 198
};

BSCullingProcess::BSCullingProcess(NiVisibleArray* apVisibleSet)
    : NiCullingProcess(apVisibleSet), kRoomSharedMap((void*)BSTScatterTableKernel_deadbeef_369), pPortalGraphEntry(0), kCullMode(), iCTStackIndex(0), pCompoundFrustum(0), spAccumulator(), bRecurseToGeometry(true)
{
}
}   // namespace ns_BSCullingProcess_ctor

// @f4 0x141ccdf10
namespace ns_BSCullingProcess_dtor {
// A polymorphic object owned by the culling process: the first virtual slot
// destroys it, the second releases the last reference.  src: reasoned name
class RefCountedObject {
public:
    virtual void DeleteThis(int flag);      // vtable +0x00
    virtual void Release();                 // vtable +0x08
    volatile long m_lRefCount;              // +0x08
};

// BSCullingProcess: the tracked frame is destroyed ahead of the base class.
// src: RTTI (??_7BSCullingProcess@@6B@)
struct BSCullingProcess {
    void* m_pVtable;            // 0x000
    uint8_t pad008[0x120];      // 0x008
    uint8_t m_member128[0x28];  // 0x128
    RefCountedObject* m_p150;   // 0x150
    uint8_t pad158[0x38];       // 0x158
    RefCountedObject* m_p190;   // 0x190
};

// Vtable of the class.  src: RTTI
extern "C" char BSCullingProcess_vftable[];

// Culling-process frame destructor and base-class destructor.  src: reasoned name
extern "C" void BSTScatterTableBase_dtor_BSCullingProcess(void* frame);
extern "C" void NiCullingProcess_dtor(void* self);

// Destroys the culling process: releases the tracked frame, both owned
// objects, then runs the base destructor.  src: RTTI
void BSCullingProcess_dtor(BSCullingProcess* self)
{
    self->m_pVtable = BSCullingProcess_vftable;

    RefCountedObject* tracked = self->m_p150;
    if (tracked)
        tracked->DeleteThis(1);

    RefCountedObject* shared = self->m_p190;
    if (shared && _InterlockedDecrement(&shared->m_lRefCount) == 0)
        shared->Release();

    BSTScatterTableBase_dtor_BSCullingProcess(self->m_member128);
    return NiCullingProcess_dtor(self);
}
}   // namespace ns_BSCullingProcess_dtor

// @f4 0x141ccdf70
namespace ns_BSCullingProcess_SetAccumulator {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x190.  src: reasoned name
struct Holder {
    char unknown000[0x190];
    RefObject* object;

    void BSCullingProcess_SetAccumulator(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSCullingProcess_SetAccumulator(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace ns_BSCullingProcess_SetAccumulator

// @f4 0x141ccdfb0
namespace ns_BSCullingProcess_Process_NiAVObject {
struct NiBound {
  float center[3];
  union {
    float radius;
    unsigned radiusBits;
  };
};
class BSCullingProcess;
class NiAVObject {
public:
  struct Methods {
    void *baseMethods[57];
    void (*OnVisible)(NiAVObject *, BSCullingProcess *);
  } *methods;
  char objectAndTransforms[168];
  NiBound m_kWorldBound;
  char m_kPreviousWorld[64];
  void *m_spCollisionObject;
  uint64_t m_uFlags;

  bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
  void accumulated(bool value) {
    if (value)
      m_uFlags |= uint64_t(1) << 42;
    else
      m_uFlags &= ~(uint64_t(1) << 42);
  }
};
struct NiFrustumPlanes {
  float m_akCullingPlanes[6][4];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
};
class NiCullingProcess {
public:
  struct Methods {
    void *baseMethods[31];
    bool (*TestBaseVisibility)(NiCullingProcess *, const NiBound &);
  };
  virtual void Process(NiAVObject *);
  const Methods *dispatchTable() const {
    return *reinterpret_cast<const Methods *const *>(this);
  }
  bool m_bUseVirtualAppend;
  void *m_pkVisibleSet;
  const void *m_pkCamera;
  float m_kFrustum[7];
  NiFrustumPlanes m_kPlanes, kCustomCullPlanes;
  bool m_bCameraRelatedUpdates, bUpdateAccumulateFlag, bIgnorePreprocess,
      bCustomCullPlanes;

protected:
  void DoCulling(NiAVObject *);
};
struct BSCompoundFrustum {
  char kPlanes[24], kFunctionOperators[24];
  NiFrustumPlanes kViewFrustum;
  float kViewPosition[3];
  void *pCamera;
  void *pCPUFeatures;
  int iFreePlane, iFreeOp, iFirstOp;
  bool bSkipViewFrustum;
};
extern void BSCompoundFrustum_GetActivePlaneState(BSCompoundFrustum *, int *__restrict, unsigned);
extern bool BSCompoundFrustum_Process_NiAVObject(BSCompoundFrustum *, NiAVObject *);
extern void BSCompoundFrustum_SetActivePlaneState(BSCompoundFrustum *, int *, unsigned);
class BSCullingProcess : public NiCullingProcess {
  char kRoomSharedMap[48];
  void *pPortalGraphEntry;
  unsigned kCullMode, eTypeStackA[10], iCTStackIndex;
  BSCompoundFrustum *pCompoundFrustum;

public:
  virtual void Process(NiAVObject *);
};

// src: PC_PDB_2019 0x141ccdfb0
void BSCullingProcess::Process(NiAVObject *apObject) {
  if (!apObject->m_kWorldBound.radiusBits && !apObject->flag(11))
    return;
  if (kCullMode == 1 || kCullMode == 2) {
    if (kCullMode == 1) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (apObject->flag(26) && !bIgnorePreprocess && kCullMode != 4) {
    if (!apObject->flag(39)) {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    } else if (bUpdateAccumulateFlag)
      apObject->accumulated(false);
  } else if (pCompoundFrustum && pCompoundFrustum->iFreeOp && kCullMode != 3) {
    if (!apObject->flag(11)) {
      int puisaveActive[256];
      BSCompoundFrustum_GetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      unsigned active = m_kPlanes.m_uiActivePlanes;
      if ((pCompoundFrustum->bSkipViewFrustum ||
           dispatchTable()->TestBaseVisibility(this,
                                               apObject->m_kWorldBound)) &&
          BSCompoundFrustum_Process_NiAVObject(pCompoundFrustum, apObject)) {
        apObject->methods->OnVisible(apObject, this);
        if (bUpdateAccumulateFlag)
          apObject->accumulated(true);
      } else if (bUpdateAccumulateFlag) {
        apObject->accumulated(false);
      }
      BSCompoundFrustum_SetActivePlaneState(pCompoundFrustum, puisaveActive, 256);
      m_kPlanes.m_uiActivePlanes = active;
    } else {
      apObject->methods->OnVisible(apObject, this);
      if (bUpdateAccumulateFlag)
        apObject->accumulated(true);
    }
  } else if (apObject->flag(11) || !m_kPlanes.m_uiActivePlanes) {
    apObject->methods->OnVisible(apObject, this);
    if (bUpdateAccumulateFlag)
      apObject->accumulated(true);
  } else {
    DoCulling(apObject);
  }
}
}   // namespace ns_BSCullingProcess_Process_NiAVObject

// @f4 0x141cd10c0
namespace ns_CullingJob_BatchCull_BatchProcessCuller {
// src: PC_PDB_2019 0x141cd10c0
//
// CullingJob::BatchCull::BatchProcessCuller
//
// Rebuilds the batch's camera frustum planes from the job context, copies them
// into the culler's plane array, optionally overwrites them from the batch's
// own frustum, then runs the culler over the batch.

class NiPlane {
public:
    NiPlane();
    float a, b, c, d;
};

class NiFrustum {
public:
    NiPlane planes[6];
};

class NiTransform {
public:
    uint8_t pad[0x70];
};

class NiFrustumPlanes {
public:
    void Set(const NiFrustum& frustum, const NiTransform& transform);
    NiPlane planes[6];       // 0x00
    uint32_t active;         // 0x60
    uint32_t active2;        // 0x64
};

class BSPreCulledObjects {
public:
    uint8_t pad[0xc4];
    uint32_t enabled;        // 0xc4
};

extern "C" bool BSPreCulledObjects_QEnabled();                        // BSPreCulledObjects::QEnabled
extern "C" void BSCuller_ProcessVectorFrustum(void* culler, bool full);  // BSCuller::ProcessVectorFrustum
extern "C" void BSCuller_ProcessCompoundFrustum(void* culler, bool full);  // BSCuller::ProcessCompoundFrustum

class BSCuller {
public:
    NiPlane planes[6];                    // 0x00
    uint8_t pad60[0x3a00];
    BSPreCulledObjects* preCulledObjects; // 0x3a60
    uint32_t count;                       // 0x3a68
    uint8_t pad3a6c[3];
    uint8_t flag;                         // 0x3a6f
};

class CullingJob {
public:
    class BatchCull {
    public:
        static void BatchProcessCuller(void* apData);
    };
};

// The job context the batch reads its camera transform and frustum from.
struct CullerContext {
    uint8_t pad000[0x70];
    NiTransform transform;   // 0x70
    uint8_t pad0e0[0x160 - 0x70 - 0x70];
    NiFrustum frustum;       // 0x160
};

// The per-batch argument block handed to the job function.
struct BatchArg {
    uint8_t pad00[0x8];
    BSCuller* culler;        // 0x08
    uint8_t pad10[0x8];
    CullerContext* context;  // 0x18
    NiFrustum* frustums;     // 0x20
};

void CullingJob::BatchCull::BatchProcessCuller(void* apData)
{
    BatchArg* self = (BatchArg*)apData;
    const size_t count = 6;

    if (self->context)
    {
        NiFrustumPlanes kcamplanes;
        kcamplanes.active = 0x3f;
        kcamplanes.active2 = 0x3f;
        kcamplanes.Set(self->context->frustum, self->context->transform);

        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)kcamplanes.planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    if (self->frustums)
    {
        __m128* dst = (__m128*)self->culler->planes;
        const __m128* src = (const __m128*)self->frustums->planes;
        ptrdiff_t delta = (ptrdiff_t)dst - (ptrdiff_t)src;
        size_t n = count;
        do
        {
            *(__m128*)((char*)src + delta) = _mm_loadu_ps((const float*)src);
            ++src;
        } while (--n);
    }

    BSCuller* culler = self->culler;
    if (culler->count > 0)
    {
        if (BSPreCulledObjects_QEnabled() && culler->flag == 0)
            return;

        if (culler->preCulledObjects && culler->preCulledObjects->enabled)
            return BSCuller_ProcessCompoundFrustum(culler, false);

        BSCuller_ProcessVectorFrustum(culler, false);
    }
}
}   // namespace ns_CullingJob_BatchCull_BatchProcessCuller

// @f4 0x141cd11f0
namespace ns_CullingJob_BatchCull_BatchProcessNodeCuller {
class NiPlane {
public:
  NiPlane();
  float normal[3], constant;
};
class NiFrustum {
public:
  float left, right, top, bottom, nearPlane, farPlane;
  bool ortho;
};
class __declspec(align(16)) NiTransform {
public:
  float rotate[3][4], translate[3], scale;
};
class NiFrustumPlanes {
public:
  NiPlane m_akCullingPlanes[6];
  unsigned m_uiActivePlanes, m_uiBasePlaneStates, m_Pad[2];
  NiFrustumPlanes() : m_uiActivePlanes(63), m_uiBasePlaneStates(63) {}
  void Set(const NiFrustum &, const NiTransform &);
};
class NiCamera {
public:
  char localAndParent[0x70];
  NiTransform worldTransform;
  char cameraData[0xb0];
  NiFrustum frustum;
};
class BSCompoundFrustum {
public:
  char frustumData[0xc4];
  unsigned planeCount;
};
struct GeometryFlags {
  unsigned char flags[4], state;
  GeometryFlags() {
    flags[0] = 0;
    flags[1] = 0;
    flags[2] = 0;
    flags[3] = 0;
    state = 0;
  }
};
struct __declspec(align(16)) PlaneVector {
  float a[4];
};
class BSCuller {
public:
  PlaneVector kPlanes[6];
  __m128 fpSphereBounds[512];
  void *pObject[512];
  GeometryFlags pFlags[512];
  BSCompoundFrustum *pCompoundFrustum;
  unsigned uiSize;
  bool bBeginGroupingAlphas, bEndGroupingAlphas, bNoSortGroupedAlphas,
      bIgnorePrecull;
  BSCuller()
      : pCompoundFrustum(0), uiSize(0), bBeginGroupingAlphas(false),
        bEndGroupingAlphas(false), bNoSortGroupedAlphas(false),
        bIgnorePrecull(false) {}
  void SetPlanes(const NiPlane *planes) {
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(kPlanes[i].a, _mm_loadu_ps(planes[i].normal));
  }
  void BSCuller_ProcessCompoundFrustum(bool);
  void BSCuller_ProcessVectorFrustum(bool);
};
namespace BSPreCulledObjects {
bool QEnabled();
}
namespace CullingJob {
class BatchCull;
struct SubGroupAlloc {};
struct SubGroup;
} // namespace CullingJob
template <class T, class Alloc, unsigned N> class BSTObjectArena {
public:
  struct Page {
    T items[N];
    Page *next;
  };
  Page *head, **next, *tail, *freePages;
  T *pEnd, *pBegin;
  unsigned size;
  void PopPage() {
    Page *n = head->next;
    if (head == tail) {
      pEnd = 0;
      pBegin = 0;
      next = &head;
      tail = 0;
    } else
      pBegin = n->items;
    head->next = freePages;
    freePages = head;
    head = n;
  }
  void *Reserve();
};
namespace CullingJob {
struct SubGroup {
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> kCullers;
  BSCuller *pCurrent;
};
} // namespace CullingJob
class BSCullingGroup {
public:
  PlaneVector pCullingPlanes[6];
  char cullingArenas[0xf8];
  BSCompoundFrustum *pCompoundFrustum;

protected:
  friend class CullingJob::BatchCull;
  void ProcessNodeCuller(BSCuller &, CullingJob::SubGroup *);
};
namespace CullingJob {
class BatchCull {
  struct BatchParam {
    SubGroup *pSubGroup;
    BSCuller *pCuller;
    BSCullingGroup *pGroup;
    NiCamera *pCamera;
    const NiPlane *pPlanes;
  };
  static void BatchProcessNodeCuller(void *);
};

// src: PC_PDB_2019 0x141cd11f0
void BatchCull::BatchProcessNodeCuller(void *apData) {
  BatchParam *batch = static_cast<BatchParam *>(apData);
  if (batch->pCamera) {
    NiFrustumPlanes kcamplanes;
    kcamplanes.Set(batch->pCamera->frustum, batch->pCamera->worldTransform);
    batch->pCuller->SetPlanes(kcamplanes.m_akCullingPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  if (batch->pPlanes) {
    batch->pCuller->SetPlanes(batch->pPlanes);
    for (int i = 0; i < 6; ++i)
      _mm_store_ps(batch->pGroup->pCullingPlanes[i].a,
                   _mm_load_ps(batch->pCuller->kPlanes[i].a));
  }
  BSCuller *c = batch->pCuller;
  if (c->uiSize > 0 && (!BSPreCulledObjects::QEnabled() || c->bIgnorePrecull)) {
    if (c->pCompoundFrustum && c->pCompoundFrustum->planeCount)
      c->BSCuller_ProcessCompoundFrustum(false);
    else
      c->BSCuller_ProcessVectorFrustum(false);
  }
  BSTObjectArena<BSCuller, SubGroupAlloc, 1> &arena =
      batch->pSubGroup->kCullers;
  for (; arena.size; --arena.size) {

    if (++arena.pBegin >= arena.head->items + 1)
      arena.PopPage();
  }
  while (arena.head)
    arena.PopPage();
  arena.next = &arena.head;
  arena.tail = 0;
  arena.pEnd = 0;
  arena.pBegin = 0;

  batch->pSubGroup->pCurrent =
      new (batch->pSubGroup->kCullers.Reserve()) BSCuller;
  BSCullingGroup *group = batch->pGroup;
  BSCuller *cur = batch->pSubGroup->pCurrent;
  for (int i = 0; i < 6; ++i)
    _mm_store_ps(cur->kPlanes[i].a, _mm_load_ps(group->pCullingPlanes[i].a));
  batch->pSubGroup->pCurrent->pCompoundFrustum =
      batch->pGroup->pCompoundFrustum;
  batch->pGroup->ProcessNodeCuller(*batch->pCuller, batch->pSubGroup);
}
} // namespace CullingJob
}   // namespace ns_CullingJob_BatchCull_BatchProcessNodeCuller

// @f4 0x141cd14e0
namespace ns_BSTObjectArena_Begin_BSCullingProcess {
struct Page
{
    unsigned char data[0x400];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

class PagedBuffer
{
public:
    unsigned char* StartPosition() const
    {
        unsigned char* where = start;
        if (page && where >= page->data + 0x400 && page->next)
            where = page->next->data;
        return where;
    }

    Position BSTObjectArena_Begin_BSCullingProcess() const;

    void* owner;
    uint8_t unknown008[0x8];
    Page* page;
    uint8_t unknown018[0x8];
    unsigned char* start;
    unsigned char* current;
};

Position PagedBuffer::BSTObjectArena_Begin_BSCullingProcess() const
{
    return current == start ? Position(StartPosition(), 0) : Position(owner ? current : 0, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BSCullingProcess

// @f4 0x141cd1550
namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin_void {
// A position in a block chain: the current pointer and the block it is in.
struct ChainPosition
{
    ChainPosition(char* current, void* block) : current(current), block(block) {}

    char* current;
    void* block;
};

// Owner of the chain: link to the next chain at 0x3a70.
struct ChainOwner
{
    uint8_t unk0000[0x3a70];
    char* next;  // 0x3a70
};

// Reader over a block chain.
struct ChainReader
{
    void* block;
    void* unk08;
    ChainOwner* owner;  // 0x10
    void* unk18;
    char* start;        // 0x20
    char* end;          // 0x28

    // The start pointer, moved on to the next chain when it has run past this one.
    char* ResolvedStart() const
    {
        char* current = start;
        if (owner && current >= reinterpret_cast<char*>(&owner->next) && owner->next)
            current = owner->next;
        return current;
    }

    ChainPosition BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin_void() const;
};

// Returns the reader's current position.
ChainPosition ChainReader::BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin_void() const
{
    return end == start ? ChainPosition(ResolvedStart(), 0) : ChainPosition(block ? end : 0, block);
}
}   // namespace ns_BSTObjectArena_BSCuller_BSCullingGroup_CullerArenaAlloc_1_Begin_void

// @f4 0x141cd15c0
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin_void {
struct Entry;
struct EntryBlock;

struct EntryCursor
{
    Entry* entry;
    EntryBlock* block;
    EntryCursor(Entry* position, EntryBlock* owner) : entry(position), block(owner) {}
};

struct EntryRange
{
    EntryBlock* block;
    EntryBlock* lastBlock;
    const unsigned char* storage;
    const unsigned char* storageEnd;
    Entry* first;
    Entry* last;

    Entry* EmptyPosition() const
    {
        Entry* position = first;
        if (storage)
        {
            Entry* const* next = reinterpret_cast<Entry* const*>(storage + 0x3a70);
            if (reinterpret_cast<uintptr_t>(position) >= reinterpret_cast<uintptr_t>(next))
            {
                Entry* successor = *next;
                if (successor)
                    position = successor;
            }
        }
        return position;
    }

    EntryCursor BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin_void() const;
};

EntryCursor EntryRange::BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin_void() const
{
    return last == first
        ? EntryCursor(EmptyPosition(), 0)
        : EntryCursor(block ? last : 0, block);
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Begin_void

// @f4 0x141cd1640
namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Clear {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class CullingJob
{
public:
    class BatchCull
    {
    public:
        // An element of the array; its fields are not identified yet.
        struct BatchParam
        {
            uint64_t unk00;
            uint64_t unk08;
            uint64_t unk10;
            NiPointer<NiRefObject> unk18;
            uint64_t unk20;
            uint64_t unk28;
            uint64_t unk30;
            uint64_t unk38;
            uint64_t unk40;
            uint64_t unk48;
            uint64_t unk50;
            uint64_t unk58;
            uint64_t unk60;
        };
    };
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

// Destroys every element, optionally frees the block, and empties the array.
// src: PC_PDB_2019 0x141cd1640
template <class T, class Allocator>
void BSTArray<T, Allocator>::Clear(bool freeMemory)
{
    T* items = static_cast<T*>(this->data);
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
        if (freeMemory) {
            this->Deallocate();
        }
        size = 0;
    }
}

template void BSTArray<CullingJob::BatchCull::BatchParam, BSTArrayHeapAllocator>::Clear(bool);
}   // namespace ns_BSTArray_CullingJob_BatchCull_BatchParam_BSTArrayHeapAllocator_Clear

// @f4 0x141cd16c0
namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Clear {
struct CullingJob_BatchCull_CullParam;  // CullingJob::BatchCull::CullParam

// BSTArray<CullingJob::BatchCull::CullParam, BSTArrayHeapAllocator>
struct CullingJob_BatchCull_CullParamArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CullingJob_BatchCull_CullParamArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CullingJob_BatchCull_CullParam_BSTArrayHeapAllocator_Clear

// @f4 0x141cd1710
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

class ScrapHeap
{
public:
    unsigned char state[0x90];
    void Deallocate(void* apMem);
};

struct SpinWait
{
    unsigned int count;
    SpinWait() : count(0) {}
    void Wait()
    {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

struct BSNonReentrantSpinLock
{
    volatile long lLock;

    void Lock()
    {
        SpinWait spin;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0)
            spin.Wait();
        _mm_mfence();
    }
    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }
};

template <class T>
struct BSAutoLock
{
    T* pLock;
    BSAutoLock(T& arLock) : pLock(&arLock) { pLock->Lock(); }
    void Release()
    {
        if (pLock)
            pLock->Unlock();
    }
};

class BSCuller
{
public:
    unsigned char data[0x3a70];
};

namespace CullingJob
{
    class SubGroupScrapHeap
    {
    public:
        virtual ~SubGroupScrapHeap();

        ScrapHeap kHeap;               // 08
        BSNonReentrantSpinLock kLock;  // 98 (shared between culling threads)

        void Deallocate(void* apMem)
        {
            BSAutoLock<BSNonReentrantSpinLock> lock(kLock);
            kHeap.Deallocate(apMem);
            lock.Release();
        }
    };

    // Allocator policy of the culling arenas: pages come from the SubGroupScrapHeap singleton.
    struct SubGroupAlloc
    {
    };
}

extern CullingJob::SubGroupScrapHeap* BSTSingletonSDMBase_pinstanceS_348;

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T items[N];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void FreeHeadPage(bool abFreeMemory)
    {
        Page* pNext = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(pNext);
        }
        if (abFreeMemory) {
            BSTSingletonSDMBase_pinstanceS_348->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = pNext;
    }

    void PopFront(bool abFreeMemory)
    {
        pCurrHeadPos += sizeof(T);
        if (pCurrHeadPos >= reinterpret_cast<char*>(pHead->items + N))
            FreeHeadPage(abFreeMemory);
        --Size;
    }

    void Clear(bool abFreeMemory);
};

// src: PC_PDB_2019 0x141cd1710
template <>
void BSTObjectArena<BSCuller, CullingJob::SubGroupAlloc, 1>::Clear(bool abFreeMemory)
{
    while (Size)
        PopFront(abFreeMemory);
    while (pHead)
        FreeHeadPage(abFreeMemory);
    ppTail = &pHead;
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pNext = pAvail->pNext;
            BSTSingletonSDMBase_pinstanceS_348->Deallocate(pAvail);
            pAvail = pNext;
        }
    }
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_Clear

// @f4 0x141cd1920
namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront {
extern "C" void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(void* self);

// A 0x3a70-byte block header; the fields below are the ones this unit touches.
struct Block {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

void BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront(Block* self) {
    uint64_t base = self->unk00;
    self->unk28 += 0x3a70;
    uint64_t limit = base + 0x3a70;
    if (self->unk28 >= limit) {
        BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_RemoveHeadPage(self);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_BSCuller_CullingJob_SubGroupAlloc_1_ClearFront

// @f4 0x141cd1a20
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create {
extern void* BSTSingletonSDMBase_pinstanceS_346;
extern unsigned char BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer[];
extern unsigned char cBuffer_8_BSCullingProcess[];
extern uint32_t cBuffer_152_BSCullingProcess;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create()
{
    BSTSingletonSDMBase_pinstanceS_346 = BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
    ScrapHeap_ctor(cBuffer_8_BSCullingProcess, ScrapHeap_QMaxMemory(), 0x40000);
    cBuffer_152_BSCullingProcess = 0;
    return BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_QBuffer_cBuffer;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Create

// @f4 0x141cd1a60
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create {
extern void* BSTSingletonSDMBase_pinstanceS_348;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_217[];
extern unsigned char cBuffer_8_BSCullingProcess_2[];
extern uint32_t cBuffer_152_BSCullingProcess_2;

uint32_t ScrapHeap_QMaxMemory();
void ScrapHeap_ctor(void*, uint32_t, uint32_t);

void* BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create()
{
    BSTSingletonSDMBase_pinstanceS_348 = BSTSingletonSDMOpStaticBuffer_cBuffer_217;
    ScrapHeap_ctor(cBuffer_8_BSCullingProcess_2, ScrapHeap_QMaxMemory(), 0x10000);
    cBuffer_152_BSCullingProcess_2 = 0;
    return BSTSingletonSDMOpStaticBuffer_cBuffer_217;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Create

// @f4 0x141cd1aa0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCullingProcess {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSCullingProcess(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSCullingProcess

// @f4 0x141cd1ae0
namespace ns_CullerArenaScrapHeap_Deallocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void Execute(void* value);
};

void Processor::Execute(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullerArenaScrapHeap_Deallocate

// @f4 0x141cd1b70
namespace ns_CullingJob_SubGroupScrapHeap_Deallocate {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);

extern "C" void ScrapHeap_Deallocate(void* a, void* b);

class Processor {
public:
    uint8_t pad0[0x8];
    uint8_t state;
    uint8_t pad9[0x8f];
    long lockWord;

    void CullingJob_SubGroupScrapHeap_Deallocate(void* value);
};

void Processor::CullingJob_SubGroupScrapHeap_Deallocate(void* value)
{
    long* lock = &lockWord;
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(lock, 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    ScrapHeap_Deallocate(&state, value);
    if (lock) {
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
}
}   // namespace ns_CullingJob_SubGroupScrapHeap_Deallocate

// @f4 0x141cd1c10
namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_346;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_346 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullerArenaScrapHeap_Destroy

// @f4 0x141cd1c30
namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy {
extern "C" void ScrapHeap_dtor(void* arg1);

extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_348;
}

extern "C" void BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy(void* self)
{

    ScrapHeap_dtor((uint8_t*)self + 8);
    BSTSingletonSDMBase_pinstanceS_348 = 0;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_CullingJob_SubGroupScrapHeap_Destroy

// @f4 0x141cd1c60
namespace ns_BSTArray_DestructItems_BSCullingProcess {
// Reference-counted base of the engine's shared objects.  src: Gamebryo naming
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// Counted pointer.  src: Gamebryo naming
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// A 104-byte element that holds one counted object.
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPointer<NiRefObject> object;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

// The storage of an array of the elements.
struct ItemArray {
    void BSTArray_DestructItems_BSCullingProcess(uint32_t index, uint32_t count);

    Item* data;
};

// Ends count elements starting at an index, dropping the objects they hold.
void ItemArray::BSTArray_DestructItems_BSCullingProcess(uint32_t index, uint32_t count)
{
    Item* item = &data[index];
    for (uint32_t i = 0; i < count; ++i) {
        item->~Item();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSCullingProcess
