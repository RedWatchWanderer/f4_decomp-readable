// Functions of shared/havok/HeightFieldCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x140064000
namespace ns_BSTScatterTableBase_SetAtImpl_HeightFieldCaster {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_HeightFieldCaster(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_HeightFieldCaster();  // grows the table
    void BSTScatterTableBase_SetAtImpl_HeightFieldCaster(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_HeightFieldCaster(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_HeightFieldCaster(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_HeightFieldCaster();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_HeightFieldCaster

// @f4 0x140064090
namespace ns_BSTScatterTableBase_SetAtImpl_HeightFieldCaster_2 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_HeightFieldCaster_2(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_HeightFieldCaster_2();  // grows the table
    void BSTScatterTableBase_SetAtImpl_HeightFieldCaster_2(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_HeightFieldCaster_2(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_HeightFieldCaster_2(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_HeightFieldCaster_2();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_HeightFieldCaster_2

// @f4 0x140064210
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster {
// src: PC_PDB_2019 0x140064210

class hkVector4f {
public:
    __m128 m_quad;
    hkVector4f() {}
    hkVector4f(const hkVector4f& o) : m_quad(o.m_quad) {}
    hkVector4f& operator=(const hkVector4f& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& o) : m_real(o.m_real) {}
    hkSimdFloat32& operator=(const hkSimdFloat32& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkMatrix3f m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    void* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape;
class hknpBody;
class hknpTriangleShape;

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody* m_body;
};

struct hknpShapeQueryInfo {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape_HeightFieldCaster(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_HeightFieldCaster

// @f4 0x140064450
namespace ns_hkAllocateStack_hkcdVertex {
// src: PC_PDB_2019 0x140064450

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
T* hkAllocateStack(int n, const char* what);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_cur;                     // 0x18
	char* m_end;                     // 0x20

protected:
	void* allocateFromNewSlab(int numBytes);

	friend hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
T* hkAllocateStack(int n, const char* what)
{
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int size = (n * sizeof(T) + 127) & ~127;
	char* p = allocator->m_cur;
	char* end = p + size;
	if (size <= allocator->m_slabSize && end <= allocator->m_end)
	{
		allocator->m_cur = end;
		return (T*)p;
	}
	return (T*)allocator->allocateFromNewSlab(size);
}

template hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
}   // namespace ns_hkAllocateStack_hkcdVertex

// @f4 0x1400644a0
namespace ns_hkDeallocateStack_hkcdVertex {
// src: PC_PDB_2019 0x1400644a0

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_top;                     // 0x18
	char* m_end;                     // 0x20
	char* m_first;                   // 0x28

protected:
	void slowBlockFree(void* p, int numBytes);

	friend void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
	int size = (n * sizeof(T) + 127) & ~127;
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int alignedSize = (size + 15) & ~15;
	if (size <= allocator->m_slabSize)
	{
		if ((char*)ptr + alignedSize == allocator->m_top && allocator->m_first != (char*)ptr)
		{
			allocator->m_top = (char*)ptr;
			return;
		}
	}
	allocator->slowBlockFree(ptr, alignedSize);
}

template void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
}   // namespace ns_hkDeallocateStack_hkcdVertex

// @f4 0x140064760
namespace ns_BSTBTree_ctor_HeightFieldCaster {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTree_ctor_HeightFieldCaster(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace ns_BSTBTree_ctor_HeightFieldCaster

// @f4 0x1400647b0
namespace ns_BSTBTreePolicy_ctor_HeightFieldCaster {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTreePolicy_ctor_HeightFieldCaster(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace ns_BSTBTreePolicy_ctor_HeightFieldCaster

// @f4 0x140064800
namespace ns_BSTHashMapBase_ctor_HeightFieldCaster {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTHashMapBase_ctor_HeightFieldCaster(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace ns_BSTHashMapBase_ctor_HeightFieldCaster

// @f4 0x140064940
namespace ns_BSTScrapSet_TESObjectREFR_ctor_void {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTScrapSet_TESObjectREFR_ctor_void(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace ns_BSTScrapSet_TESObjectREFR_ctor_void

// @f4 0x140064d40
namespace ns_bhkAutoWorldMark_ctor_bhkWorld_bhkAutoWorldMark_MarkType {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(void*, Object2*, int);
void hknpBSWorld_markForRead(void*, Object2*, int);

Object* bhkAutoWorldMark_ctor_bhkWorld_bhkAutoWorldMark_MarkType(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg1->m8 = apArg3;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        void* value;
        if (apArg2 != 0)
        {
            value = apArg2->m60;
        }
        else
        {
            value = 0;
        }
        apArg1->m0 = value;
        if (value == 0)
        {
            return apArg1;
        }
        if (apArg3 == 0)
        {
            hknpBSWorld_markForRead(value, apArg2, apArg3);
            return apArg1;
        }
        hknpBSWorld_markForWrite(value, apArg2, apArg3);
        return apArg1;
    }
    apArg1->m8 = 2;
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_bhkAutoWorldMark_ctor_bhkWorld_bhkAutoWorldMark_MarkType

// @f4 0x1400661b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HeightFieldCaster {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_HeightFieldCaster(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HeightFieldCaster

// @f4 0x140066200
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_HeightFieldCaster {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_HeightFieldCaster(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_HeightFieldCaster

// @f4 0x140066250
namespace ns_hknpAllHitsCollector_scalar_deleting_dtor {
// addr: 0x140066250
// src: RTTI, PC_PDB_2019 0x140066250


// hknpAllHitsCollector scalar deleting destructor: resets the early out fraction, releases the hit array,
// restores the base vtable, then optionally frees the object from the thread's Havok heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index
extern void* hknpAllHitsCollector_vftable[];      // hknpAllHitsCollector vftable
extern void* hkBaseObject_vftable[];      // hkBaseObject vftable
extern __m128 g_vectorfConstants_34_m128_f32_0;       // early out fraction reset value

struct hkMemoryAllocator
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void blockFree(void* p, int numBytes);
    virtual void Unk03();
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter_140066250
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator allocator

struct hknpCollisionResult
{
    uint8_t unk00[0x60];
};

struct hkArray
{
    hknpCollisionResult* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        for (int i = size - 1; i >= 0; --i)
            data[i].~hknpCollisionResult();
        size = 0;
    }

    void releaseMemory()
    {
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpCollisionResult));
    }
};

struct hknpAllHitsCollector_140066250
{
    void* vftable;
    uint8_t unk08[0x10 - 0x08];
    __m128 earlyOutHitFraction;
    hkArray hits;
    uint8_t unk30[0x3f0 - 0x30];

    void reset()
    {
        earlyOutHitFraction = g_vectorfConstants_34_m128_f32_0;
        hits.clear();
    }

    hknpAllHitsCollector_140066250* hknpAllHitsCollector_scalar_deleting_dtor(uint32_t flags);
};

hknpAllHitsCollector_140066250* hknpAllHitsCollector_140066250::hknpAllHitsCollector_scalar_deleting_dtor(uint32_t flags)
{
    vftable = hknpAllHitsCollector_vftable;
    reset();
    hits.releaseMemory();
    hits.data = 0;
    hits.capacityAndFlags = (int32_t)0x80000000;
    vftable = hkBaseObject_vftable;

    if (flags & 1)
    {
        hkMemoryRouter_140066250* router = (hkMemoryRouter_140066250*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(this, 0x3f0);
    }

    return this;
}
}   // namespace ns_hknpAllHitsCollector_scalar_deleting_dtor

// @f4 0x1400662f0
namespace ns_hknpBSCustomCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

// src: PC_PDB_2019 0x1400662f0
hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSCustomCollisionFilter_scalar_deleting_dtor

// @f4 0x140066350
namespace ns_hknpCollisionFilter_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpCollisionFilter_scalar_deleting_dtor

// @f4 0x1400663b0
namespace ns_hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkBaseObject_vftable[];

struct MemoryAllocator
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    MemoryAllocator* heap;
};

struct BaseObject
{
    void* vftable;
};

BaseObject* hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor(BaseObject* object, uint32_t flags)
{
    object->vftable = hkBaseObject_vftable;

    if (flags & 1)
    {
        MemoryRouter* router = (MemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace ns_hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_dtor

// @f4 0x140066410
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster {
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  memcpy_s((void *)(argument1), (size_t)(8), (const void *)(argument2 + (uint64_t)argument3 * 8), (size_t)(8));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 0x30 + (uint64_t)(argument3 + 1) * 8);
  return;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_HeightFieldCaster

// @f4 0x140066460
namespace ns_BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster(uint64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster

// @f4 0x1400664b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster_2 {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster_2(uint64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)argument2 << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HeightFieldCaster_2

// @f4 0x140066540
namespace ns_BSTBTreePolicy_ClearImpl_HeightFieldCaster {
// addr: 0x140066540
// src: reasoned; PC_PDB_2019 0x140066540 (BSTBTreePolicy ClearImpl, param abFreeMemory, local functor)

struct Node
{
    char pad[0x30];
    Node* pNext;               // +0x30
};

struct NoOpFunctor
{
};

struct Policy
{
    void* pad0;                // +0x00
    unsigned int uiSize;       // +0x08
    Node* pRoot;               // +0x10
    Node* pFreeList;           // +0x18
};

extern "C" void BSTBTreePolicy_ClearNode_HeightFieldCaster(Policy* self, Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy* self, void* apMem);

void BSTBTreePolicy_ClearImpl_HeightFieldCaster(Policy* self, bool abFreeMemory)
{
    NoOpFunctor functor;
    BSTBTreePolicy_ClearNode_HeightFieldCaster(self, &self->pRoot, functor, abFreeMemory);
    if (abFreeMemory) {
        Node* pNode = self->pFreeList;
        while (pNode) {
            Node* pDead = pNode;
            pNode = pNode->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(self, pDead);
        }
    }
    self->uiSize = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_HeightFieldCaster

// @f4 0x140066600
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster

// @f4 0x140066640
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster_2(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HeightFieldCaster_2

// @f4 0x140066680
namespace ns_BSTBTreePolicy_DeleteNode_HeightFieldCaster {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void*, void*);
void BSTBTreePolicy_DeleteNode_HeightFieldCaster(void* self, void* other, bool freeMem) {

    if (freeMem) {
        BSTObjectArenaScrapAlloc_Deallocate(self, other);
        *(int*)((char*)self + 0xc) -= 6;
        return;
    }
    void* n = *(void**)((char*)self + 0x18);
    *(unsigned int*)((char*)other + 0x68) = 0;
    *(void**)((char*)other + 0x30) = n;
    *(void**)((char*)self + 0x18) = other;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_HeightFieldCaster

// @f4 0x140066750
namespace ns_BSTScatterTableKernel_GetAt_HeightFieldCaster_2 {
// src: PC_PDB_2019 0x140066750
// Shared/Havok/HeightFieldCaster.cpp
// Bucket-chain lookup in the scatter-table kernel.

class TESObjectCELL;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, Key const& aKey) const;

    unsigned int m_unk00;      // +0x00
    unsigned int m_uiMask;     // +0x04
    unsigned int m_unk08;      // +0x08
    unsigned int m_unk0C;      // +0x0C
    const Entry* m_pSentinel;  // +0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> HeightFieldEntry;

typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<int>,
                              BSTScatterTableHeapAllocator<HeightFieldEntry>, 8>
    HeightFieldTraits;

typedef BSTScatterTableKernel<HeightFieldTraits> HeightFieldKernel;

template <>
const HeightFieldKernel::Entry* HeightFieldKernel::GetAt(
    const Entry* apTable, unsigned int aHashValue, int const& aKey) const
{
    const Entry* pResult = nullptr;
    const Entry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
    if (pEntry && pEntry->next)
    {
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != m_pSentinel);
    }
    return pResult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_HeightFieldCaster_2

// @f4 0x140066800
namespace ns_BSTScatterTableBase_GetAtImpl_int_TESObjectCELL {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_int_TESObjectCELL(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_int_TESObjectCELL

// @f4 0x140066890
namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_TESObjectCELL {
// src: PC_PDB_2019 0x140066890

class TESObjectCELL;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    const TESObjectCELL* key;   // +0x00
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, const TESObjectCELL* const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->key;
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_TESObjectCELL_TESObjectCELL

// @f4 0x140066950
namespace ns_TESWorldSpace_GetCellFromKey {
// addr: 0x140066950
// src: PC_PDB_2019 0x140066950
// src: public symbol name, PC_PDB_2019 0x140066950

// TESWorldSpace::GetCellFromKey

// per-thread flag at .tls + 0x6f9
extern __declspec(thread) unsigned char TESDataHandler_bSaveLoad;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned int auiKey, unsigned int auiSeed);
}

// TESObjectCELL
struct TESObjectCELL_140066950
{
    unsigned char pad00[0x10];
    unsigned int iFormFlags;  // +0x10
};

struct CellMapEntry
{
    int iKey;                               // +0x00
    unsigned char pad04[4];                 // +0x04
    TESObjectCELL_140066950* pValue;        // +0x08
    CellMapEntry* pNext;          // +0x10
};

struct CellMap
{
    unsigned char pad00[0x0c];
    unsigned int uiCapacity;                // +0x0c
    unsigned char pad10[0x08];
    CellMapEntry* pSentinel;      // +0x18
    unsigned char pad20[0x08];
    CellMapEntry* pEntries;       // +0x28
};

struct CellMapIterator
{
    CellMapEntry* pEntry;
};

// TESWorldSpace
struct TESWorldSpace_140066950
{
    unsigned char pad00[0x40];
    CellMap kCellMap;  // +0x40

    TESObjectCELL_140066950* TESWorldSpace_GetCellFromKey(unsigned int auiKey) const;
};

inline bool TestBit(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

inline CellMapIterator MakeIterator(CellMapEntry* apEntry)
{
    CellMapIterator kIt = { apEntry };
    return kIt;
}

inline CellMapIterator Find(const CellMap& arMap, const unsigned int& auiKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    CellMapEntry* pEntry = arMap.pEntries;
    if (pEntry == nullptr)
        return MakeIterator(nullptr);
    pEntry = &pEntry[uiHash & (arMap.uiCapacity - 1)];
    if (pEntry == nullptr || pEntry->pNext == nullptr)
        return MakeIterator(nullptr);
    do
    {
        if (pEntry->iKey == static_cast<int>(auiKey))
            return MakeIterator(pEntry);
        pEntry = pEntry->pNext;
    } while (pEntry != nullptr && pEntry != arMap.pSentinel);
    return MakeIterator(nullptr);
}

inline bool GetAt(const CellMap& arMap, unsigned int auiKey, TESObjectCELL_140066950*& arpValue)
{
    CellMapIterator kIt = Find(arMap, auiKey);
    if (kIt.pEntry == nullptr)
        return false;
    arpValue = kIt.pEntry->pValue;
    return true;
}

TESObjectCELL_140066950* TESWorldSpace_140066950::TESWorldSpace_GetCellFromKey(unsigned int auiKey) const
{
    TESObjectCELL_140066950* pCell = nullptr;
    GetAt(kCellMap, auiKey, pCell);
    if (pCell != nullptr && !TestBit(pCell->iFormFlags, 3) && TESDataHandler_bSaveLoad == 0)
        pCell = nullptr;
    return pCell;
}
}   // namespace ns_TESWorldSpace_GetCellFromKey

// @f4 0x140066a30
namespace ns_BSTSetBase_GetIsElement_TESObjectCELL {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140066a30(Owner* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_TESObjectCELL

// @f4 0x140066ae0
namespace ns_BSTScatterTableKernel_GetNewEntry_HeightFieldCaster {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_HeightFieldCaster(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HeightFieldCaster

// @f4 0x140066b40
namespace ns_BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HeightFieldCaster_2

// @f4 0x140066b90
namespace ns_NiAVObject_GetParent_HeightFieldCaster {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t NiAVObject_GetParent_HeightFieldCaster(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace ns_NiAVObject_GetParent_HeightFieldCaster

// @f4 0x140066ba0
namespace ns_BSTScatterTableDefaultHashPolicy_int_Hash {
// src: PC_PDB_2019 0x140066ba0

// The CRC helper the hash policies use is not part of the shared headers.
namespace BSCRC32
{

// Folds one value into a running CRC.
void GenerateCRC(unsigned int& auiResult, unsigned int auiData, unsigned int auiSeed);

}  // namespace BSCRC32

// The default hash policy of the scatter table: it hashes a key with the game's CRC.
template <class T>
class BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int Hash(const T& aKey) const;
};

template <class T>
unsigned int BSTScatterTableDefaultHashPolicy<T>::Hash(const T& aKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    return uiHash;
}

template class BSTScatterTableDefaultHashPolicy<int>;
}   // namespace ns_BSTScatterTableDefaultHashPolicy_int_Hash

// @f4 0x140066bc0
namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_HeightFieldCaster {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_HeightFieldCaster(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectREFR_Hash_HeightFieldCaster

// @f4 0x140066be0
namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_TESObjectCELL_Hash_HeightFieldCaster

// @f4 0x140066cf0
namespace ns_BSTBTreePolicy_MoveToNode_HeightFieldCaster {
void BSTBTreePolicy_MoveToNode_HeightFieldCaster(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)
{
  int64_t value1;

  if (argument5 != 0) {
    value1 = (uint64_t)argument5 << 3;
    memcpy_s((void *)(argument1 + (uint64_t)argument2 * 8), (size_t)(value1), (const void *)(argument3 + (argument4 & 0xffffffff) * 8), (size_t)(value1));
    memcpy_s((void *)(argument1 + ((uint64_t)argument2 + 7) * 8), (size_t)(value1), (const void *)(argument3 + ((argument4 & 0xffffffff) + 7) * 8), (size_t)(value1));
  }
  return;
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_HeightFieldCaster

// @f4 0x140066d70
namespace ns_BSTBTreePolicy_NewNode_HeightFieldCaster {
struct BSTObjectArenaScrapAlloc {
    void* Allocate(uint32_t auiSize) const;
    uint64_t unk00;
};
class TESObjectREFR;
template <class T> class BSTScrapSet { public: struct Entry { T key; }; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        uint64_t keys[6];
        Node* pChildren[7];   // 30
        uint32_t uiCount;     // 68
        uint32_t pad6c;
        uint64_t unk70, unk78;
    };
private:
    Node* NewNode();
public:
    uint32_t unk08;
    uint32_t uiAllocatedQwords;   // 0c
    uint64_t unk10;
    Node* pFreeNodes;             // 18
};
typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> RefTreePolicy;

// src: PC_PDB_2019 0x140066d70
template <>
RefTreePolicy::Node* RefTreePolicy::NewNode() {
    Node* pNode = pFreeNodes;
    if (pNode) {
        pFreeNodes = pNode->pChildren[0];
    } else {
        pNode = static_cast<Node*>(Allocate(sizeof(Node)));
        uiAllocatedQwords += 6;
    }
    pNode->pChildren[0] = 0;
    pNode->uiCount = 0;
    return pNode;
}
}   // namespace ns_BSTBTreePolicy_NewNode_HeightFieldCaster

// @f4 0x140066dc0
namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL {
class TESObjectCELL;

struct CellSetKernel
{
    static void BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL(const TESObjectCELL* const& __formal, const TESObjectCELL* const& __formal2);
};

void CellSetKernel::BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL(const TESObjectCELL* const&, const TESObjectCELL* const&)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_TESObjectCELL_TESObjectCELL

// @f4 0x140066dd0
namespace ns_HeightFieldCaster_QCastLen {
struct Obj
{
    char pad[64];
    float f;
    float HeightFieldCaster_QCastLen();
};

float Obj::HeightFieldCaster_QCastLen()
{
    return f;
}
}   // namespace ns_HeightFieldCaster_QCastLen

// @f4 0x140066de0
namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR {
extern "C" void BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(void* self);
// src: PC_PDB_2019 0x140066de0
void BSTHashMapBase_QContainsKey_TESObjectREFR(void* self) { BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(self); }
}   // namespace ns_BSTHashMapBase_QContainsKey_TESObjectREFR

// @f4 0x140066df0
namespace ns_BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR {
// addr: 0x140066df0
// src: reasoned PC_PDB_2019 0x140066df0
bool BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR(const uint8_t* self, const uint64_t* key)
{
    const uint8_t* node = *(const uint8_t* const*)(self + 0x10);
    bool result = false;
    if (node) {
        bool found = false;
        do {
        uint32_t n = *(const uint32_t*)(node + 0x68);
        uint32_t lo = 0, hi = n;
        while (lo < hi) {
            uint32_t mid = (lo + hi) >> 1;
            if (*key <= ((const uint64_t*)node)[mid]) hi = mid;
            else lo = mid + 1;
        }
        if (hi < n && ((const uint64_t*)node)[hi] == *key) { found = true; break; }
        node = *(const uint8_t* const*)(node + 0x30 + (uint64_t)hi * 8);
        } while (node);
        result = found;
    }
    return result;
}
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_TESObjectREFR

// @f4 0x140066fa0
namespace ns_BSTScatterTableBase_Rehash_HeightFieldCaster {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    T* object;
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage> RefrEntry;
typedef BSTScatterTableTraits<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>, BSTScatterTableHeapAllocator<RefrEntry>, 8> RefrTraits;

// src: PC_PDB_2019 0x140066fa0
template void BSTScatterTableBase<RefrTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_HeightFieldCaster
