// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdexcept>
#include <stdlib.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x1402745e0
namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility {
// src: reasoned (Shared/NVFlex/utility.cpp): out = A * B for a 3-column matrix A (three SSE columns) and four SSE
// columns of B, each output column the combination of A's columns by B's x, y and z.

void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility(const __m128* a, const __m128* b, __m128* out)
{
    const __m128 a0 = a[0], a1 = a[1], a2 = a[2];
    const __m128 b0 = b[0], b1 = b[1], b2 = b[2], b3 = b[3];
    out[0] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b0, b0, 0xaa), a2));
    out[1] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b1, b1, 0xaa), a2));
    out[2] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b2, b2, 0xaa), a2));
    out[3] = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x00), a0), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0x55), a1)), _mm_mul_ps(_mm_shuffle_ps(b3, b3, 0xaa), a2));
}
}   // namespace ns_hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateDirectionH_utility

// @f4 0x1402746e0
namespace ns_lambda_3917b636_operator_call_utility {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_utility(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_utility

// @f4 0x140274730
namespace ns_lambda_4b841932_operator_call_utility {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_utility(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_utility

// @f4 0x140274780
namespace ns_NVFlex_errorCallback {
extern "C" __declspec(dllimport) int __cdecl printf(const char*, ...);
extern const char string_119[];

void NVFlex_errorCallback()
{
    printf(string_119);
}
}   // namespace ns_NVFlex_errorCallback

// @f4 0x1402747a0
namespace ns_NVFlex_expandPredictedAabb {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &r) : x(r.x), y(r.y), z(r.z) {}
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }
template <class T> inline T Max(T a, T b) { return a > b ? a : b; }

namespace NVFlex {
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt);

// src: PC_PDB_2019 0x1402747a0
void expandPredictedAabb(NiPoint3 &lower, NiPoint3 &upper, float pad, const NiPoint3 &pos, const NiPoint3 &vel,
                         float dt) {
  NiPoint3 hi = pos;
  NiPoint3 lo = pos;
  hi.x += vel.x > 0.0f ? vel.x * dt + pad : pad;
  hi.y += vel.y > 0.0f ? vel.y * dt + pad : pad;
  hi.z += vel.z > 0.0f ? vel.z * dt + pad : pad;
  lo.x += !(vel.x >= 0.0f) ? vel.x * dt - pad : -pad;
  lo.y += !(vel.y >= 0.0f) ? vel.y * dt - pad : -pad;
  lo.z += !(vel.z >= 0.0f) ? vel.z * dt - pad : -pad;
  float lx = Min(lower.x, lo.x);
  float ly = Min(lower.y, lo.y);
  float lz = Min(lower.z, lo.z);
  lower.x = lx;
  lower.y = ly;
  lower.z = lz;
  float ux = Max(upper.x, hi.x);
  float uy = Max(upper.y, hi.y);
  float uz = Max(upper.z, hi.z);
  upper.x = ux;
  upper.y = uy;
  upper.z = uz;
}
} // namespace NVFlex
}   // namespace ns_NVFlex_expandPredictedAabb

// @f4 0x140274b10
namespace ns_NVFlex_getHavokWorld {
extern "C" void* TESObjectCELL_GetbhkWorld(void* self);
extern "C" void* pPlayer_2;

extern "C" void* NVFlex_getHavokWorld()
{
    void* global = pPlayer_2;
    if (global == nullptr) {
        return nullptr;
    }
    void* cell = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(global) + 0xB8);
    if (cell == nullptr) {
        return nullptr;
    }
    void* world = TESObjectCELL_GetbhkWorld(cell);
    if (world == nullptr) {
        return nullptr;
    }
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(world) + 0x60);
}
}   // namespace ns_NVFlex_getHavokWorld

// @f4 0x14027d060
namespace ns_lambda_c4e2bb52_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4e2bb52_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c4e2bb52_operator_call

// @f4 0x14027d0b0
namespace ns_lambda_c4e2bb52_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c4e2bb52_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_c4e2bb52_helper_func_cdecl

// @f4 0x14027d130
namespace ns_lambda_c96a1296_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_c96a1296_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_c96a1296_operator_call

// @f4 0x14027d150
namespace ns_lambda_c96a1296_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_c96a1296_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_c96a1296_helper_func_cdecl

// @f4 0x14027d3d0
namespace ns_ArrayQuickSortRecursive_utility {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_utility(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_utility(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_utility(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_utility(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_utility

// @f4 0x14027d460
namespace ns_BSCRC32_CRC_NiPoint3 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

struct Object;
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(Handle* handle, Object* object, int kind, uint32_t value);

// The kind-12 handle for the object and value.
uint32_t BSCRC32_CRC_NiPoint3(Object* object, uint32_t value)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&handle, object, 12, value);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_NiPoint3

// @f4 0x14027d490
namespace ns_BSCRC32_CRC_NiPoint3_BSIntToType_12 {
// src: modding community (Buffout 4 PDB)
template <uint32_t N>
struct BSIntToType {
};

// class key unknown (no RTTI)
class NiPoint3;

// CRC-32 checksums of objects.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, void*, uint, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t& result, void* data, uint32_t size, uint32_t seed);

    template <class T, uint32_t N>
    static uint32_t CRC(T& data, uint32_t seed, BSIntToType<N>);
};

// The checksum of the 12 bytes of data, continuing from seed.  src: modding community (Buffout 4 PDB)
template <>
uint32_t BSCRC32::CRC<NiPoint3, 12>(NiPoint3& data, uint32_t seed, BSIntToType<12>)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(result, &data, 12, seed);
    return result;
}
}   // namespace ns_BSCRC32_CRC_NiPoint3_BSIntToType_12

// @f4 0x14027d4f0
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ConstructItems_NiPoint3 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& other)
        : x(other.x), y(other.y), z(other.z) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template <class Arg>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template <>
template <>
// src: PC_PDB_2019 0x14027d4f0
void BSTArray<NiPoint3, BSTArrayHeapAllocator>::ConstructItems<const NiPoint3&>(
    unsigned aiStartIndex, unsigned aiCount, const NiPoint3& aP0)
{
    NiPoint3* next = static_cast<NiPoint3*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NiPoint3(aP0);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ConstructItems_NiPoint3

// @f4 0x14027d6d0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_void_NiPoint3_u_int_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_void_NiPoint3_u_int_bool(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 12);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_NiPoint3_u_int_bool
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14027d790
namespace ns_QuickSort_utility {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_utility(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_utility(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_utility(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_utility(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_utility(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_utility(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_utility

// @f4 0x14027d9c0
namespace ns_BSTScatterTableBase_SetAtImpl_utility {
struct A {
    uint8_t pad0[0x20];
    uint64_t x;
};

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void* dst, uint64_t src, uint32_t size, uint32_t flag);
uint8_t BSTScatterTableKernel_SetAt_utility(A* a, uint64_t x, uint32_t c, uint64_t d, uint64_t e, uint64_t f);
void BSTScatterTableBase_Rehash_utility(A* a);

void BSTScatterTableBase_SetAtImpl_utility(A* self, uint64_t b, uint64_t c, uint64_t d)
{
    uint32_t v;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&v, b, 0xc, 0);
    uint32_t n = v;
    while (!BSTScatterTableKernel_SetAt_utility(self, self->x, n, b, c, d))
    {
        BSTScatterTableBase_Rehash_utility(self);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_utility

// @f4 0x14027da50
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_char {
struct Allocator {
 virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void* allocate(int&);
 unsigned char* hkMemoryAllocator_bufAlloc_unsigned_char(int& count);
};
// Returns byte storage and the actual allocated capacity.
unsigned char* Allocator::hkMemoryAllocator_bufAlloc_unsigned_char(int& count) {
 int bytes=count; void* data=allocate(bytes); count=bytes; return static_cast<unsigned char*>(data);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_char

// @f4 0x14027da80
namespace ns_hkMemoryAllocator_bufAlloc_hkVector4f {
typedef __m128 Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_hkVector4f(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc_hkVector4f(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkVector4f

// @f4 0x14027dc30
namespace ns_hkMxVectorUtil_rotateDirection_4_hkMxVectorf_4_hkMxVectorf_4_hkMxVectorf_4 {
struct hkMxVectorf4 { __m128 m_vec[4]; };
namespace hkMxVectorUtil
{
// src: PC_PDB_2019 0x14027dc30
void rotateDirection(const hkMxVectorf4& mat, const hkMxVectorf4& vIn, hkMxVectorf4& vOut)
{
    __m128 m0 = mat.m_vec[0];
    __m128 m1 = mat.m_vec[1];
    __m128 m2 = mat.m_vec[2];
    __m128 v0 = vIn.m_vec[0];
    __m128 v1 = vIn.m_vec[1];
    __m128 v2 = vIn.m_vec[2];
    __m128 v3 = vIn.m_vec[3];
    {
        __m128 x = _mm_shuffle_ps(v0, v0, 0x00);
        __m128 y = _mm_shuffle_ps(v0, v0, 0x55);
        __m128 z = _mm_shuffle_ps(v0, v0, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[0] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v1, v1, 0x00);
        __m128 y = _mm_shuffle_ps(v1, v1, 0x55);
        __m128 z = _mm_shuffle_ps(v1, v1, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[1] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v2, v2, 0x00);
        __m128 y = _mm_shuffle_ps(v2, v2, 0x55);
        __m128 z = _mm_shuffle_ps(v2, v2, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[2] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
    {
        __m128 x = _mm_shuffle_ps(v3, v3, 0x00);
        __m128 y = _mm_shuffle_ps(v3, v3, 0x55);
        __m128 z = _mm_shuffle_ps(v3, v3, 0xaa);
        __m128 r = _mm_add_ps(_mm_mul_ps(y, m1), _mm_mul_ps(x, m0));
        vOut.m_vec[3] = _mm_add_ps(r, _mm_mul_ps(z, m2));
    }
}
}
}   // namespace ns_hkMxVectorUtil_rotateDirection_4_hkMxVectorf_4_hkMxVectorf_4_hkMxVectorf_4

// @f4 0x14027dd80
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ctor

// @f4 0x14027dda0
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_u_int_u_int {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" bool BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);

struct BSTArrayAllocatorFunctorVtbl {
    void* entry0;
};

extern "C" BSTArrayAllocatorFunctorVtbl BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct BSTArray_14027dda0 {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t size;
};

extern "C" BSTArray_14027dda0* BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_u_int_u_int(BSTArray_14027dda0* self, uint32_t capacity, uint32_t newSize)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);

    void* vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

    uint32_t count = (capacity > newSize) ? capacity : newSize;
    self->size = 0;

    struct {
        void* vtable;
        BSTArray_14027dda0* allocator;
    } functor;
    functor.vtable = vtable;
    functor.allocator = self;

    bool ok = BSTArrayBase_InitialReserve(&self->size, &functor, count, 0xc);

    if (ok && newSize != 0) {
        self->size = newSize;
    }
    return self;
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_ctor_u_int_u_int

// @f4 0x14027f010
namespace ns_BSTScatterTableBase_GetAtImpl_NiPoint3_u_int {
extern "C" void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void* out, void* a, uint32_t b, uint32_t c);
extern "C" void BSTScatterTableKernel_GetAt_utility(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl_NiPoint3_u_int(void* self, void* a, void* b)
{
    uint32_t local;
    void* saved = a;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&local, saved, 0xC, 0);
    BSTScatterTableKernel_GetAt_utility(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, saved, b);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPoint3_u_int

// @f4 0x14027f080
namespace ns_BSTScatterTableKernel_GetNewEntry_utility {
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

    Entry* BSTScatterTableKernel_GetNewEntry_utility(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_utility(Entry* entries)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_utility

// @f4 0x14027f180
namespace ns_BSTScatterTableDefaultHashPolicy_NiPoint3_Hash {
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(void* buffer, void* context, uint32_t count, uint32_t flags);

uint32_t BSTScatterTableDefaultHashPolicy_NiPoint3_Hash(void* object, void* context)
{
    uint32_t result;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&result, context, 12, 0);
    return result;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPoint3_Hash

// @f4 0x14027f1f0
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialReserve

// @f4 0x14027f230
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveHeapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_InitialSetup

// @f4 0x14027f3f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPoint3_u_int

// @f4 0x14027f690
namespace ns_BSTScatterTableBase_Rehash_utility {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_utility
{
    unsigned int key[3];
    unsigned int padkey[1];
    Entry_BSTScatterTableBase_Rehash_utility* next;
};

struct Table_BSTScatterTableBase_Rehash_utility
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_utility* entries;
};

void BSTScatterTableKernel_SetAt_utility_2(Table_BSTScatterTableBase_Rehash_utility* table, Entry_BSTScatterTableBase_Rehash_utility* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_utility* source);

void BSTScatterTableBase_Rehash_utility(Table_BSTScatterTableBase_Rehash_utility* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_utility* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_utility* entries = (Entry_BSTScatterTableBase_Rehash_utility*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_utility), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_utility* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&hash, e->key, sizeof(e->key), 0);
                BSTScatterTableKernel_SetAt_utility_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_utility

// @f4 0x14027f7d0
namespace ns_BSTScatterTableKernel_SetAt_utility_2 {
struct ScatterEntry {
    uint8_t payload[0x10];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_utility(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* outHash, const void* key, uint32_t keySize, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t hash, const ScatterEntry* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry* freeSlot = BSTScatterTableKernel_GetNewEntry_utility(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&existingHash, bucket, 0xc, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry), bucket, sizeof(ScatterEntry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_utility_2

// @f4 0x14027f930
namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_u_int {
// Object layout as used here: a pointer at +0x20 is passed on to the helper.
struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

extern void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(uint32_t* result, void* key, uint32_t size, void* extra);
extern void BSTScatterTableBase_Rehash_utility(Owner* owner);
extern bool BSTScatterTableKernel_SetAt_utility(Owner* owner, void* link, uint32_t checksum, void* key, void* buffer, void* out);

// Retries the keyed lookup until it succeeds, resetting the owner between attempts.
bool BSTScatterTableBase_SetAtImpl_NiPoint3_u_int(Owner* owner, void* key, void* buffer) {
    uint32_t checksum;
    BSCRC32_GenerateCRC_u_int_void_u_int_u_int(&checksum, key, 12, 0);
    uint32_t value = checksum;
    uint8_t result;
    bool done = BSTScatterTableKernel_SetAt_utility(owner, owner->field_20, value, key, buffer, &result);
    while (!done) {
        BSTScatterTableBase_Rehash_utility(owner);
        done = BSTScatterTableKernel_SetAt_utility(owner, owner->field_20, value, key, buffer, &result);
    }
    return done;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_NiPoint3_u_int

// @f4 0x14027f9c0
namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_SetSize {
struct NVFlex_Triangle;  // NVFlex::Triangle
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<NVFlex::Triangle, BSTArrayHeapAllocator>
struct NVFlex_TriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool NVFlex_TriangleArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 12  /* sizeof(NVFlex::Triangle) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 12  /* sizeof(NVFlex::Triangle) */);
        }
        if (result) {
            BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_NVFlex_Triangle_BSTArrayHeapAllocator_SetSize

// @f4 0x14027fad0
namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Swap {
struct TripleWordEntry {
  uint32_t first;
  uint32_t second;
  uint32_t third;
};
extern void BSTArrayInternal_SwapElements(void *first, void *second, void *temporary,
                         uint32_t itemSize);
// src: reasoned swapping of two twelve-byte entries through scratch storage.
void SwapTripleWordEntries(TripleWordEntry *const *owner, uint32_t first,
                           uint32_t second) {
  TripleWordEntry temporary;
  BSTArrayInternal_SwapElements(*owner + first, *owner + second, &temporary,
                sizeof(TripleWordEntry));
}
}   // namespace ns_BSTArray_NiPoint3_BSTArrayHeapAllocator_Swap

// @f4 0x14027fb10
namespace ns_BSTArrayInternal_SwapItems_NiPoint3_12_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_NiPoint3_12_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 12);
}
}   // namespace ns_BSTArrayInternal_SwapItems_NiPoint3_12_Swap

// @f4 0x14027fb30
namespace ns_DirectX_XMMatrixRotationAxis {
extern "C"
{
    extern const __m128 DirectX_g_XMInfinity;
    extern const __m128 DirectX_g_XMQNaN;
}

namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

extern "C" void DirectX_XMMatrixRotationNormal(XMMATRIX* result, __m128 const& Normal, float Angle);

// src: PC_PDB_2019 0x14027fb30
XMMATRIX XMMatrixRotationAxis(__m128 const& Axis, float Angle)
{
    XMMATRIX result;
    __m128 axis = Axis;
    __m128 mask = DirectX_g_XMInfinity;
    __m128 sq = _mm_mul_ps(axis, axis);
    __m128 t = _mm_shuffle_ps(sq, sq, 0x99);
    sq = _mm_add_ss(sq, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    sq = _mm_add_ss(sq, t);
    sq = _mm_shuffle_ps(sq, sq, 0);
    __m128 len = _mm_sqrt_ps(sq);
    mask = _mm_cmpneq_ps(mask, sq);
    __m128 Normal = _mm_div_ps(axis, len);
    __m128 zero = _mm_setzero_ps();
    __m128 nonzero = _mm_cmpneq_ps(len, zero);
    Normal = _mm_and_ps(Normal, nonzero);
    Normal = _mm_and_ps(Normal, mask);
    mask = _mm_andnot_ps(mask, DirectX_g_XMQNaN);
    Normal = _mm_or_ps(Normal, mask);
    DirectX_XMMatrixRotationNormal(&result, Normal, Angle);
    return result;
}
}
}   // namespace ns_DirectX_XMMatrixRotationAxis

// @f4 0x14027fba0
namespace ns_DirectX_XMMatrixRotationNormal {
namespace DirectX
{
struct XMMATRIX
{
    __m128 r[4];
};

void XMScalarSinCos(float* pSin, float* pCos, float Value);

extern const float real_3f800000;
extern const __m128 DirectX_g_XMMask3;
extern const __m128 DirectX_g_XMIdentityR3;

// src: PC_PDB_2019 0x14027fba0
XMMATRIX XMMatrixRotationNormal(const __m128& NormalAxis, float Angle)
{
    float fSinAngle;
    float fCosAngle;
    XMScalarSinCos(&fSinAngle, &fCosAngle, Angle);

    __m128 C2 = _mm_set_ps1(real_3f800000 - fCosAngle);
    __m128 C1 = _mm_set_ps1(fCosAngle);
    __m128 C0 = _mm_set_ps1(fSinAngle);

    __m128 N0 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 0, 2, 1));
    __m128 N1 = _mm_shuffle_ps(NormalAxis, NormalAxis, _MM_SHUFFLE(3, 1, 0, 2));

    __m128 V0 = _mm_mul_ps(C2, N0);
    V0 = _mm_mul_ps(V0, N1);

    __m128 R0 = _mm_mul_ps(C2, NormalAxis);
    R0 = _mm_mul_ps(R0, NormalAxis);
    R0 = _mm_add_ps(R0, C1);

    __m128 R1 = _mm_mul_ps(C0, NormalAxis);
    R1 = _mm_add_ps(R1, V0);
    __m128 R2 = _mm_mul_ps(C0, NormalAxis);
    R2 = _mm_sub_ps(V0, R2);

    V0 = _mm_and_ps(R0, DirectX_g_XMMask3);

    __m128 V1 = _mm_shuffle_ps(R1, R2, 0x98);
    V1 = _mm_shuffle_ps(V1, V1, 0x39);
    __m128 V2 = _mm_shuffle_ps(R1, R2, 0x05);
    V2 = _mm_shuffle_ps(V2, V2, 0x88);

    XMMATRIX M;
    M.r[0] = _mm_shuffle_ps(V0, V1, 0x4c);
    M.r[0] = _mm_shuffle_ps(M.r[0], M.r[0], 0x78);
    M.r[1] = _mm_shuffle_ps(V0, V1, 0xed);
    M.r[1] = _mm_shuffle_ps(M.r[1], M.r[1], 0x72);
    M.r[2] = _mm_shuffle_ps(V2, V0, 0xe4);
    M.r[3] = DirectX_g_XMIdentityR3;
    return M;
}
}
}   // namespace ns_DirectX_XMMatrixRotationNormal

// @f4 0x14027fc90
namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_utility {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct BufferArray
{
    void* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_unsigned_char_clearAndDeallocate_utility(BufferAllocator* allocator);
};

void BufferArray::hkArrayBase_unsigned_char_clearAndDeallocate_utility(BufferAllocator* allocator)
{
    int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
        allocator->FreeBuffer(data, capacity & 0x3fffffff);
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_unsigned_char_clearAndDeallocate_utility

// @f4 0x14027fcf0
namespace ns_hkArrayBase_int_clearAndDeallocate {
struct BufferAllocator
{
    virtual void* Allocate(int32_t bytes) = 0;
    virtual void* AllocateBuffer(int32_t& bytes) = 0;
    virtual void Free(void* buffer, int32_t bytes) = 0;
    virtual void* ResizeBuffer(void* buffer, int32_t oldBytes, int32_t& newBytes) = 0;
    virtual void FreeBuffer(void* buffer, int32_t bytes) = 0;
};

struct IndexArray
{
    uint32_t* data;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArrayBase_int_clearAndDeallocate(BufferAllocator* allocator);
};

void IndexArray::hkArrayBase_int_clearAndDeallocate(BufferAllocator* allocator)
{
    const int32_t capacity = capacityAndFlags;
    size = 0;
    if (capacity >= 0)
    {
        const uint32_t bytes = (capacity & 0x3fffffffu) * sizeof(*data);
        allocator->FreeBuffer(data, static_cast<int32_t>(bytes));
    }
    data = 0;
    capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArrayBase_int_clearAndDeallocate

// @f4 0x14027fd50
namespace ns_hkArrayBase_hkGeometry_Triangle_clearAndDeallocate {
// Empties an hkArray of 16-byte elements and gives its buffer back to the given allocator, unless the array does
// not own its buffer.


// src: CommonLibF4 (RE/Havok/hkMemoryAllocator.h); a private stand-in until include/ has the type.
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t numBytes);
    virtual void BlockFree(void* block, int32_t numBytes);
    virtual void* BufAlloc(int32_t& numBytes);
    virtual void BufFree(void* buffer, int32_t numBytes);
};

struct Element16
{
    uint64_t first;
    uint64_t second;
};

// src: CommonLibF4 (RE/Havok/hkArray.h); a private stand-in until include/ has the type.
class hkArray
{
public:
    enum
    {
        kCapacityMask = 0x3FFFFFFF,
        kDontDeallocate = (int32_t)0x80000000
    };

    void hkArrayBase_hkGeometry_Triangle_clearAndDeallocate(hkMemoryAllocator& allocator);

    Element16* _data;
    int32_t _size;
    int32_t _capacityAndFlags;
};

void hkArray::hkArrayBase_hkGeometry_Triangle_clearAndDeallocate(hkMemoryAllocator& allocator)
{
    _size = 0;
    if ((_capacityAndFlags & kDontDeallocate) == 0)
        allocator.BufFree(_data, (_capacityAndFlags & kCapacityMask) * sizeof(Element16));
    _data = 0;
    _capacityAndFlags = kDontDeallocate;
}
}   // namespace ns_hkArrayBase_hkGeometry_Triangle_clearAndDeallocate

// @f4 0x14027fdb0
namespace ns_hkArrayBase_hkVector4f_clearAndDeallocate {
// Empties a Havok array of 16-byte elements and gives its buffer back to the allocator (unless the buffer is not
// owned), leaving it with no storage.

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* a_data, int32_t a_numBytes);
};

struct hkVector4
{
	float x, y, z, w;
};

struct hkVector4Array
{
	void hkArrayBase_hkVector4f_clearAndDeallocate(hkMemoryAllocator* a_allocator);

	hkVector4* data;            // 00
	int32_t size;               // 08
	int32_t capacityAndFlags;   // 0C
};

void hkVector4Array::hkArrayBase_hkVector4f_clearAndDeallocate(hkMemoryAllocator* a_allocator)
{
	size = 0;
	if (capacityAndFlags >= 0)
		a_allocator->bufFree(data, (int32_t)((capacityAndFlags & 0x3FFFFFFF) * sizeof(hkVector4)));
	data = 0;
	capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArrayBase_hkVector4f_clearAndDeallocate

// @f4 0x14027fe10
namespace ns_hkArrayBase_int_pushBack {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef unsigned int Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_int_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_int_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace ns_hkArrayBase_int_pushBack
