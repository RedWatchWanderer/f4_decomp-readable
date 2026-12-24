// Functions of shared/havok/LoadedAreaBound in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1406364b0
namespace ns_lambda_3917b636_operator_call_LoadedAreaBound {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_LoadedAreaBound(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_LoadedAreaBound

// @f4 0x140636500
namespace ns_lambda_4b841932_operator_call_LoadedAreaBound {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_LoadedAreaBound(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_LoadedAreaBound

// @f4 0x140636550
namespace ns_LoadedAreaBound_ctor {
// LoadedAreaBound default constructor.

// src: PDB 1.10.155
extern long NiRefObject_ms_uiObjects;
extern __m128 g_vectorfConstants_33_m128_f32_0;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_1;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_2;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_3;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_4;
extern uint64_t LoadedAreaBound_pBoundCollisionsAS_5;

class NiRefObject
{
public:
    NiRefObject() : refCount(0)
    {
        _InterlockedIncrement(&NiRefObject_ms_uiObjects);
    }
    virtual ~NiRefObject();

    uint32_t refCount;
};

class LoadedAreaBound : public NiRefObject
{
public:
    LoadedAreaBound();
    virtual ~LoadedAreaBound();

private:
    __m128 m_bound;
    __m128 m_negatedBound;
    void* m_unk30;
    void* m_unk38;
    uint8_t m_unk40;
};

// src: PDB 1.10.155
LoadedAreaBound::LoadedAreaBound()
    : m_unk30(0)
    , m_unk38(0)
    , m_unk40(0)
{
    LoadedAreaBound_pBoundCollisionsAS = 0;
    LoadedAreaBound_pBoundCollisionsAS_1 = 0;
    LoadedAreaBound_pBoundCollisionsAS_2 = 0;
    LoadedAreaBound_pBoundCollisionsAS_3 = 0;
    LoadedAreaBound_pBoundCollisionsAS_4 = 0;
    LoadedAreaBound_pBoundCollisionsAS_5 = 0;

    m_bound = g_vectorfConstants_33_m128_f32_0;

    __m128i sign = _mm_setzero_si128();
    sign = _mm_insert_epi16(sign, 0x8000, 1);
    __m128 mask = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));

    m_negatedBound = _mm_xor_ps(m_bound, mask);
}
}   // namespace ns_LoadedAreaBound_ctor

// @f4 0x1406365e0
namespace ns_LoadedAreaBound_dtor {
class LoadedAreaBound;
void LoadedAreaBound_dtor(uint8_t *self);
class LoadedAreaBound {
    friend void LoadedAreaBound_dtor(uint8_t *self);
protected:
    void ClearBound(unsigned int);
};

extern uint8_t NiRefObject_vftable;
extern uint8_t LoadedAreaBound_vftable;
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t LoadedAreaBound_HitListS_iSize;
extern uint8_t NiRefObject_ms_uiObjects;
extern __declspec(thread) uint32_t etMemContextS_2;

void BSTArrayHeapAllocator_Deallocate(uint8_t *);

void LoadedAreaBound_dtor(uint8_t *self)
{
    struct { uint32_t v; } w_v1;
    uint32_t v3;

    *(uint8_t ***)self = (uint8_t **)(&LoadedAreaBound_vftable);
    w_v1.v = etMemContextS_2;
    v3 = 0;
    etMemContextS_2 = 0x32;
    do {
        ((LoadedAreaBound *)(self))->ClearBound(v3);
        v3 = v3 + 1;
    } while (v3 < 6);
    if (LoadedAreaBound_HitListS != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)&LoadedAreaBound_HitListS);
        LoadedAreaBound_HitListS_iSize = 0;
    }
    etMemContextS_2 = w_v1.v;
    *(uint8_t ***)self = (uint8_t **)(&NiRefObject_vftable);
    _InterlockedDecrement((long *)&NiRefObject_ms_uiObjects);
    return;
}
}   // namespace ns_LoadedAreaBound_dtor

// @f4 0x140637140
namespace ns_LoadedAreaBound_Clear {
extern uint64_t LoadedAreaBound_HitListS;
extern uint32_t LoadedAreaBound_HitListS_iSize;
extern float LoadedAreaBound_MaxExtent;
extern float LoadedAreaBound_MaxExtent_y;
extern float LoadedAreaBound_MaxExtent_z;
extern float LoadedAreaBound_MinExtent;
extern float LoadedAreaBound_MinExtent_y;
extern float LoadedAreaBound_MinExtent_z;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void LoadedAreaBound_ClearBound(uint64_t, uint32_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);

void LoadedAreaBound_Clear(int64_t argument1)

{
  uint32_t value1;

  *(uint64_t *)(argument1 + 0x30) = 0;
  value1 = 0;
  do {
    LoadedAreaBound_ClearBound((uint64_t)(argument1),(uint32_t)(value1));
    value1 = value1 + 1;
  } while (value1 < 6);
  LoadedAreaBound_MaxExtent = NiPoint3_ZERO_2;
  LoadedAreaBound_MaxExtent_y = NiPoint3_ZERO_y;
  LoadedAreaBound_MaxExtent_z = NiPoint3_ZERO_z;
  LoadedAreaBound_MinExtent = NiPoint3_ZERO_2;
  LoadedAreaBound_MinExtent_y = NiPoint3_ZERO_y;
  LoadedAreaBound_MinExtent_z = NiPoint3_ZERO_z;
  if (LoadedAreaBound_HitListS != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(&LoadedAreaBound_HitListS)));
    LoadedAreaBound_HitListS_iSize = 0;
  }
  return;
}
}   // namespace ns_LoadedAreaBound_Clear

// @f4 0x1406371f0
namespace ns_LoadedAreaBound_InitSDM {
// addr: 0x1406371f0
// src: reasoned, PC_PDB_2019 0x1406371f0 (LoadedAreaBound::InitSDM, local shapeBuildConfig)

extern __declspec(thread) int etMemContextS_2;

struct MemContextScope
{
    int saved;
    MemContextScope(int ctx) throw() : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemContextScope() throw() { etMemContextS_2 = saved; }
};

struct hkVector4f
{
    float v[4];
};

struct hkReferencedObject
{
    virtual void unk00() throw();
    virtual void unk08() throw();
    virtual void unk10() throw();
    virtual void deleteThis() throw();

    union
    {
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
        volatile long m_raw;
    };

    void removeReference() throw()
    {
        if (m_memSize == 0)
            return;
        long count;
        long next;
        do
        {
            count = m_raw;
            next = (((count - 1) ^ count) & 0xFFFF) ^ count;
        } while (_InterlockedCompareExchange(&m_raw, next, count) != count);
        if ((uint16_t)next == 0)
            deleteThis();
    }
};

struct hknpConvexShape_1406371f0 : hkReferencedObject
{
};

struct BuildConfig_1406371f0
{
    char pad00[0xc];
    bool m_buildFaces;
    bool m_buildMassProperties;
    char pad0e[0x32];
};

// hknpConvexShape::BuildConfig constructor
BuildConfig_1406371f0* hknpConvexShape_BuildConfig_ctor(BuildConfig_1406371f0* config) throw();
// hknpConvexShape::createFromHalfExtents
hknpConvexShape_1406371f0* hknpConvexShape_createFromHalfExtents(const hkVector4f& halfExtents, float radius, const BuildConfig_1406371f0& config) throw();

struct hkRefPtr
{
    hknpConvexShape_1406371f0* m_pntr;

    void operator=(hknpConvexShape_1406371f0* e) throw()
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
};

extern const float real_3c23d70a;
extern hkVector4f g_vectorfConstants_3_m128_f32_0;
extern hkRefPtr spUnitBoxShapeS_2;

struct LoadedAreaBound_1406371f0
{
    static void LoadedAreaBound_InitSDM();
};

void LoadedAreaBound_1406371f0::LoadedAreaBound_InitSDM()
{
    MemContextScope scope(0x32);
    BuildConfig_1406371f0 shapeBuildConfig;
    hknpConvexShape_BuildConfig_ctor(&shapeBuildConfig);
    shapeBuildConfig.m_buildFaces = true;
    shapeBuildConfig.m_buildMassProperties = false;
    spUnitBoxShapeS_2 = hknpConvexShape_createFromHalfExtents(g_vectorfConstants_3_m128_f32_0, real_3c23d70a, shapeBuildConfig);
}
}   // namespace ns_LoadedAreaBound_InitSDM

// @f4 0x140637b80
namespace ns_LoadedAreaBound_CheckForDynamicBodiesOutsideBound {
struct ResolvedSource {
    char pad0[0x60];
    void* target;
};

struct DeferredTargetLink {
    char pad0[0x10];
    char payload[0x20];
    void* sourceKey;
    void* target;
};

ResolvedSource* TESObjectCELL_GetbhkWorld(void* key);
void LoadedAreaBound_WarpBodiesNotOverlappingBound(DeferredTargetLink* link, void* payload);

// Resolves the target on first use and applies the payload to it
// src: reasoned name
void LoadedAreaBound_CheckForDynamicBodiesOutsideBound(DeferredTargetLink* link)
{
    if (!link->target) {
        ResolvedSource* source = TESObjectCELL_GetbhkWorld(link->sourceKey);
        link->target = source ? source->target : 0;
    }
    if (link->target) {
        LoadedAreaBound_WarpBodiesNotOverlappingBound(link, link->payload);
    }
}
}   // namespace ns_LoadedAreaBound_CheckForDynamicBodiesOutsideBound

// @f4 0x1406388a0
namespace ns_LoadedAreaBound_WarpActor {
struct Target {
    void** vtbl;
};
void LoadedAreaBound_FindWarpLocation(void* self, Target* target, void* field, void* output, void* value);
void* Actor_GetCharController(Target* target);
void LoadedAreaBound_WarpActor(void* self, Target* target, void* value)
{
    void* output[2];
    LoadedAreaBound_FindWarpLocation(self, target, reinterpret_cast<char*>(target) + 0xd0, output, value);
    typedef void (__fastcall *Function)(Target*, void*, bool);
    reinterpret_cast<Function>(target->vtbl[202])(target, output, true);
    void* result = Actor_GetCharController(target);
    if (result)
        *reinterpret_cast<int*>(reinterpret_cast<char*>(Actor_GetCharController(target)) + 0x300) &= ~0x20;
}
}   // namespace ns_LoadedAreaBound_WarpActor

// @f4 0x14063a070
namespace ns_hkRefPtr_hknpConvexShape_dtor_LoadedAreaBound {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_dtor_LoadedAreaBound

// @f4 0x14063a0e0
namespace ns_hknpScaledConvexShape_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpScaledConvexShape_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpScaledConvexShape_operator_new

// @f4 0x14063a110
namespace ns_LoadedAreaBound_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void LoadedAreaBound_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}
}   // namespace ns_LoadedAreaBound_operator_delete

// @f4 0x14063a150
namespace ns_hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_operator_assign_LoadedAreaBound

// @f4 0x14063a280
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LoadedAreaBound {
// MemoryManager globals // src: PDB 1.10.155
struct MemoryManagerBuffer; // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager::Instance::`2'::cbuffer // src: PDB 1.10.155
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager::Instance::`2'::uiinitFence // src: PDB 1.10.155

void MemoryManager_UpdateInitState(unsigned char* pInitialized, unsigned int* puiinitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void MemoryManager_Deallocate(void* pBuffer, void* pObject, bool bUnknown); // MemoryManager::Deallocate // src: PDB 1.10.155

struct BSTScatterTableEntry // src: PDB 1.10.155
{
    void* pPrev;       // offset 0
    void* pNext;       // offset 8
};

BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_LoadedAreaBound(BSTScatterTableEntry* thisptr, char a2) // src: PDB 1.10.155
{
    thisptr->pNext = nullptr;
    if (a2 & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, thisptr, false);
    }
    return thisptr;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_LoadedAreaBound

// @f4 0x14063a2d0
namespace ns_LoadedAreaBound_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void LoadedAreaBound_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* LoadedAreaBound_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    LoadedAreaBound_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_LoadedAreaBound_scalar_deleting_dtor

// @f4 0x14063a330
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Add {
// BSTTuple<hknpBodyId,hknpBodyId>
struct BSTTupleHknpBodyIdHknpBodyId {
    BSTTupleHknpBodyIdHknpBodyId(const BSTTupleHknpBodyIdHknpBodyId& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTTupleHknpBodyIdHknpBodyId&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::Add(BSTTupleHknpBodyIdHknpBodyId&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleHknpBodyIdHknpBodyId));
    new (&static_cast<BSTTupleHknpBodyIdHknpBodyId*>(data)[index]) BSTTupleHknpBodyIdHknpBodyId(static_cast<BSTTupleHknpBodyIdHknpBodyId&&>(item));
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Add

// @f4 0x14063a3a0
namespace ns_BSTArray_AddUninitialized_LoadedAreaBound {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleHknpBodyIdHknpBodyIdArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<hknpBodyId,hknpBodyId>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_LoadedAreaBound

// @f4 0x14063a3e0
namespace ns_BSTScatterTableHeapAllocator_Allocate_LoadedAreaBound {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_LoadedAreaBound(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_LoadedAreaBound

// @f4 0x14063a470
namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Clear {
struct BSTTupleHknpBodyIdHknpBodyId;  // BSTTuple<hknpBodyId,hknpBodyId>

// BSTArray<BSTTuple<hknpBodyId,hknpBodyId>, BSTArrayHeapAllocator>
struct BSTTupleHknpBodyIdHknpBodyIdArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleHknpBodyIdHknpBodyIdArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_hknpBodyId_hknpBodyId_BSTArrayHeapAllocator_Clear

// @f4 0x14063a4f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_LoadedAreaBound {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_LoadedAreaBound(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_LoadedAreaBound

// @f4 0x14063a540
namespace ns_BSTArray_DestructItems_LoadedAreaBound {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_LoadedAreaBound()
{
}
}   // namespace ns_BSTArray_DestructItems_LoadedAreaBound

// @f4 0x14063a550
namespace ns_BSTScatterTableBase_EndImpl_LoadedAreaBound {
struct Item
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[0x4];
    uint32_t index;
    uint8_t unknown008[0x18];
    Item* items;
};

struct OutputRange
{
    void* begin;
    void* end;
};

OutputRange* BSTScatterTableBase_EndImpl_LoadedAreaBound(Object* object, OutputRange* result)
{
    if (object->items != nullptr)
    {
        Item* item = &object->items[object->index];
        result->begin = item;
        result->end = item;
        return result;
    }
    result->begin = nullptr;
    result->end = nullptr;
    return result;
}
}   // namespace ns_BSTScatterTableBase_EndImpl_LoadedAreaBound

// @f4 0x14063a580
namespace ns_Actor_GetEditorLocationCoord {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x2d8];
	unsigned int u2d8;
	unsigned int u2dc;
	unsigned int u2e0;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

Arg1* Actor_GetEditorLocationCoord(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u2d8;
	apArg1->u4 = apThis->u2dc;
	apArg1->u8 = apThis->u2e0;
	return apArg1;
}
}   // namespace ns_Actor_GetEditorLocationCoord

// @f4 0x14063a5a0
namespace ns_BSTScatterTableKernel_GetNewEntry_LoadedAreaBound {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_LoadedAreaBound(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_LoadedAreaBound

// @f4 0x14063a5f0
namespace ns_BSTScatterTableKernel_GetOccupied_LoadedAreaBound {
// One entry of the array.  src: reasoned name
struct Entry
{
    uint8_t m_auGap00[8];
    void* m_pField08;    // 0x08
};

// src: reasoned name — skips the entries whose 0x08 field is set.
Entry* BSTScatterTableKernel_GetOccupied_LoadedAreaBound(Entry* position, Entry* end)
{
    for (;;)
    {
        bool stop = position >= end || position->m_pField08 != NULL;
        if (stop)
            break;

        ++position;
    }

    return position;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_LoadedAreaBound

// @f4 0x14063a610
namespace ns_BSTScatterTableKernel_HashToEntry_LoadedAreaBound {
uint64_t BSTScatterTableKernel_HashToEntry_LoadedAreaBound(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x4);
    return (((static_cast<uint64_t>((value1 - 1)) & static_cast<uint64_t>(static_cast<uint32_t>(arg3))) << 4) + arg2);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_LoadedAreaBound

// @f4 0x14063a630
namespace ns_BSTScatterTableKernel_HashToIndex_LoadedAreaBound {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_LoadedAreaBound(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_LoadedAreaBound

// @f4 0x14063a640
namespace ns_BSTArray_InitialReserve_LoadedAreaBound {
// BSTArray_InitialReserve_LoadedAreaBound: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 8-byte items, with a functor
// that lets it grow or free the array's BSTArrayHeapAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_LoadedAreaBound(uint32_t a_count);

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;  // 10
};

void Array::BSTArray_InitialReserve_LoadedAreaBound(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 8);
}
}   // namespace ns_BSTArray_InitialReserve_LoadedAreaBound

// @f4 0x14063a6a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBodyId_hknpBodyId

// @f4 0x14063a6b0
namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey {
// Returns the object itself.
void* BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QKey

// @f4 0x14063a6c0
namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey {
// Returns the object itself.
void* BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey(void* self) { return self; }
}   // namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QKey

// @f4 0x14063a6d0
namespace ns_BSTSetBase_QSize_LoadedAreaBound {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTSetBase_QSize_LoadedAreaBound(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTSetBase_QSize_LoadedAreaBound

// @f4 0x14063a6e0
namespace ns_BSTScatterTableBase_QSizeImpl_LoadedAreaBound {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_LoadedAreaBound(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_LoadedAreaBound

// @f4 0x14063a6f0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_LoadedAreaBound {
extern void* BSTScatterTableKernel_deadbeef_141;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437187b8.
void* BSTScatterTableKernel_QTerminatorAddr_LoadedAreaBound()
{
    return &BSTScatterTableKernel_deadbeef_141;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_LoadedAreaBound

// @f4 0x14063a700
namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QValue {
// Returns the object itself.
void* BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QValue(void* self) { return self; }
}   // namespace ns_BSTScatterTableEntry_hknpBodyId_hknpBodyId_BSTSetKeyValuePolicy_QValue

// @f4 0x14063a710
namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue {
// Returns the object itself.
void* BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue(void* self) { return self; }
}   // namespace ns_BSTSetKeyValuePolicy_hknpBodyId_hknpBodyId_QValue

// @f4 0x14063a720
namespace ns_BSTScatterTableBase_Rehash_LoadedAreaBound {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_LoadedAreaBound
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* next;
};

struct Table_BSTScatterTableBase_Rehash_LoadedAreaBound
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* entries;
};

void BSTScatterTableKernel_SetAt_LoadedAreaBound_2(Table_BSTScatterTableBase_Rehash_LoadedAreaBound* table, Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* source);

void BSTScatterTableBase_Rehash_LoadedAreaBound(Table_BSTScatterTableBase_Rehash_LoadedAreaBound* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* entries = (Entry_BSTScatterTableBase_Rehash_LoadedAreaBound*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_LoadedAreaBound), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_LoadedAreaBound* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_LoadedAreaBound_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_LoadedAreaBound

// @f4 0x14063a840
namespace ns_BSTScatterTableKernel_SetAt_LoadedAreaBound_2 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_LoadedAreaBound_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_LoadedAreaBound_2

// @f4 0x14063a9d0
namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_hknpBodyId {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_LoadedAreaBound(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_LoadedAreaBound(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_hknpBodyId_hknpBodyId(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_LoadedAreaBound(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_LoadedAreaBound(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_hknpBodyId_hknpBodyId

// @f4 0x14063aa90
namespace ns_hkArrayBase_hknpBodyId_append {
// src: PDB 1.10.155

struct hkResult {
    int m_enum;
    hkResult(int e) : m_enum(e) {}
};

class hkMemoryAllocator;

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    __forceinline void _reserve(hkMemoryAllocator& alloc, int n) {
        int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int req = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, req, sizeof(T));
        }
    }
    void _append_14063aa90(hkMemoryAllocator& alloc, const T* t, int numtoinsert);
};

template <>
void hkArrayBase<hknpBodyId>::_append_14063aa90(hkMemoryAllocator& alloc, const hknpBodyId* t, int numtoinsert) {
    int newSize = m_size + numtoinsert;
    if (newSize > getCapacity()) {
        _reserve(alloc, newSize);
    }
    hknpBodyId* dst = m_data + m_size;
    for (int i = 0; i < numtoinsert; ++i) {
        ::new (dst + i) hknpBodyId(t[i]);
    }
    m_size = newSize;
}
}   // namespace ns_hkArrayBase_hknpBodyId_append

// @f4 0x14063ab30
namespace ns_hkArrayBase_hknpBodyId_reserve {
struct ArrayAllocator;

struct ReserveResult
{
    int32_t code;
};

struct IndexArray
{
    int32_t* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

ReserveResult* hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                           IndexArray* array, int32_t capacity, int32_t elementSize);

ReserveResult* hkArrayBase_hknpBodyId_reserve(IndexArray* array, ReserveResult* result,
                            ArrayAllocator* allocator, int32_t requested)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffffu;
    if (capacity < requested)
    {
        const int32_t doubled = capacity * 2;
        const int32_t grown = requested < doubled ? doubled : requested;
        hkArrayUtil_reserve(result, allocator, array, grown, sizeof(*array->entries));
    }
    else
    {
        result->code = 0;
    }
    return result;
}
}   // namespace ns_hkArrayBase_hknpBodyId_reserve

// @f4 0x14063ab90
namespace ns_hknpWorld_accessBody {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody {
    char pad[0x90];
};

struct hknpBodyId {
    int32_t value;
};

struct hknpThreadSafetyCheck {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck* check) throw();
}

struct ReadAccessGuard {
    hknpThreadSafetyCheck& check;

    ReadAccessGuard(hknpThreadSafetyCheck& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireWriteAccess(&check);
    }

    ~ReadAccessGuard()
    {
        hknpThreadSafetyCheck_releaseWriteAccess(&check);
    }

private:
    ReadAccessGuard& operator=(const ReadAccessGuard&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck safetyCheck;

    const hknpBody& hknpWorld_accessBody(hknpBodyId bodyId) const;
};

const hknpBody& hknpWorld_14005b500::hknpWorld_accessBody(hknpBodyId bodyId) const
{
    ReadAccessGuard guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace ns_hknpWorld_accessBody

// @f4 0x14063ae80
namespace ns_hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpConvexShape_setAndDontIncrementRefCount

// @f4 0x142b703f0
namespace ns_atexit_LoadedAreaBound_BroadphaseExitSet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LoadedAreaBound_BroadphaseExitSet_at_8;
void BSTScatterTableBase_dtor_LoadedAreaBound(void *object);

void atexit_LoadedAreaBound_BroadphaseExitSet() { BSTScatterTableBase_dtor_LoadedAreaBound(&LoadedAreaBound_BroadphaseExitSet_at_8); }
}   // namespace ns_atexit_LoadedAreaBound_BroadphaseExitSet

// @f4 0x142b70400
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_LoadedAreaBound

// @f4 0x142b70460
namespace ns_atexit_LoadedAreaBound_HitListS {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray LoadedAreaBound_HitListS;
void BSTArray_DestructItems_LoadedAreaBound(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_LoadedAreaBound_HitListS()
{
    if (LoadedAreaBound_HitListS.heap.data) {
        BSTArray_DestructItems_LoadedAreaBound(&LoadedAreaBound_HitListS, 0, LoadedAreaBound_HitListS.base.size);
        LoadedAreaBound_HitListS.heap.Deallocate();
        LoadedAreaBound_HitListS.base.size = 0;
    }
    BSTArrayBase_dtor(&LoadedAreaBound_HitListS.base);
    BSTArrayHeapAllocator_dtor(&LoadedAreaBound_HitListS.heap);
}
}   // namespace ns_atexit_LoadedAreaBound_HitListS

// @f4 0x142b704c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound

// @f4 0x142b704d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_2

// @f4 0x142b704e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_3

// @f4 0x142b704f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_4

// @f4 0x142b70500
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LoadedAreaBound_5

// @f4 0x142b70510
namespace ns_atexit_spUnitBoxShapeS {
class RefObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();  // slot 3

    // Drops one reference (the low 16 bits at +8), deleting the object on the last one; nothing when its size is 0.
    void RemoveReference()
    {
        if (size != 0) {
            long* word = reinterpret_cast<long*>(&references);
            uint32_t old;
            uint32_t next;
            do {
                old = *word;
                next = (((old - 1) ^ old) & 0xFFFF) ^ old;
            } while (static_cast<uint32_t>(_InterlockedCompareExchange(word, next, old)) != old);
            if (!static_cast<uint16_t>(next)) {
                DeleteThis();
            }
        }
    }

    uint16_t references;  // 08
    uint16_t size;        // 0A
};
extern RefObject* spUnitBoxShapeS_2;

// Releases the reference held at 0x1459db760 and clears it.
void atexit_spUnitBoxShapeS()
{
    if (spUnitBoxShapeS_2) {
        spUnitBoxShapeS_2->RemoveReference();
    }
    spUnitBoxShapeS_2 = 0;
}
}   // namespace ns_atexit_spUnitBoxShapeS
